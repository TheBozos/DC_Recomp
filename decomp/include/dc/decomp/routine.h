// Dark Cloud decompilation: a decompiled routine, bound to the guest address of the recompiled one it replaces
// (decomp/README.md).
//
//   DC_ROUTINE(0x156cd0, "SetPosition__7CObjectFfff", leaf, none)
//   {
//       call.ptr<CObject>(0)->position = ...;
//   }
//
// The body sees `call` (dc::decomp::Call: the arguments, the results; `from`, where it starts). Returning to the caller
// is done for it. The
// address is what tools/dc_bozo_externals.py reads to make the routine an external of the generated code, so it must
// be written as a literal in the macro.
#pragma once

#include "dc/decomp/guest.h"
#include "bozo/runtime_api.h"

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <string>

struct Runtime;
namespace bozo::port
{
    class Registry;
}
namespace bozo::decomp
{
    struct Binding;
}

namespace dc::decomp
{
    // What the routine does besides RAM and its results, for the differential check (decomp/core/install.cpp).
    enum class Kind
    {
        leaf,  // touches only RAM/scratchpad and registers; calls nothing (its loops may have checkpoints)
        calls, // calls other routines (natively, or guest code through Call::callGuest), at the original's call sites
        probe, // no C++ yet: bound to count its calls (DC_PROBE), the recompiled original runs
    };
    // What the routine returns: the result registers a caller reads after it (the others are temporaries).
    enum class Result
    {
        none, // void
        v0,   // an int or a pointer (v0; v1 stays a temporary)
        f0,   // a float
    };

    struct Routine
    {
        uint32_t address;
        const char *symbol;
        Kind kind;
        Result result;
        void (*body)(const Call &call);
        Routine *next;
        // The labels the routine runs on from after a stop inside it (DC_RESUMES): call.from is one of them.
        const uint32_t *resumes = nullptr;
        uint32_t resumeCount = 0;
        // An overlay's routine (DC_OVERLAY_ROUTINE): the module it is in (dc_main.cpp's "title", "dun"); null for the
        // resident ELF's.
        const char *module = nullptr;
        // It waits for a frame (DC_WAITS): never checked, its check's side can make no stop to let one come.
        bool waits = false;
        // It waits for a frame when called on this object (DC_WAITS_FOR: a0): a script runner on the script that waits.
        uint32_t waitsFor = 0;
        // The port replaces it outright (DC_REPLACED: its native renderer's sprite and packet routines), or BozoEngine
        // answers it by name (its kernel calls, its libm and libc): never bound, the original's code written out all
        // the same.
        bool replaced = false;
        // One of BozoEngine's shared library routines bound here (DC_SHARED, install.cpp): it runs in place of `body`.
        const bozo::decomp::Binding *shared = nullptr;
        // In the native form (DC_FUNCTION, game.h): no labels; a stop inside it sets its C++ stack aside.
        bool native = false;
    };

    // A library function BozoEngine's shared routine binds (decomp/src/shared.cpp: DC's own copy left the tree; its
    // docs/specs/shared-decomp.md): install.cpp binds the engine's routine there (bindShared on the ELF's original
    // image), which must find exactly these.
    struct SharedExpect
    {
        uint32_t address;
        const char *symbol;
        const char *routine; // the shared routine's name (SHARED_ROUTINE)
        SharedExpect *next = nullptr;
        // Its labels (DC_SHARED_RESUMES: the entry plus the shared routine's SHARED_RESUMES offsets), externals of the
        // generated code as DC_RESUMES are (tools/dc_bozo_externals.py); install.cpp checks them against the binding.
        const uint32_t *resumes = nullptr;
        uint32_t resumeCount = 0;
    };
    struct AddSharedExpect
    {
        explicit AddSharedExpect(SharedExpect &expect);
    };
    struct AddSharedResumes
    {
        template <size_t N>
        AddSharedResumes(SharedExpect &expect, const uint32_t (&labels)[N])
        {
            expect.resumes = labels;
            expect.resumeCount = static_cast<uint32_t>(N);
        }
    };
    // The generated code's sites the binder needs (decomp/core/shared_sites.cpp, decomp/tools/shared_sites.py): its
    // tail calls through the dispatcher (bozo_tail_call: the function's entry, the target) and its patched
    // instructions (bozo_native_instruction).
    struct SharedSite
    {
        uint32_t at;
        uint32_t target;
    };
    extern const SharedSite kSharedTailCalls[];
    extern const size_t kSharedTailCallCount;
    extern const uint32_t kSharedPatched[];
    extern const size_t kSharedPatchedCount;

    // Every DC_ROUTINE adds itself here before main().
    struct Add
    {
        explicit Add(Routine &routine, bool native = false);
    };
    struct MarkWaits
    {
        explicit MarkWaits(Routine &routine) { routine.waits = true; }
        MarkWaits(Routine &routine, uint32_t object) { routine.waitsFor = object; }
    };
    struct MarkReplaced
    {
        explicit MarkReplaced(Routine &routine) { routine.replaced = true; }
    };
    struct AddResumes
    {
        template <size_t N>
        AddResumes(Routine &routine, const uint32_t (&labels)[N])
        {
            routine.resumes = labels;
            routine.resumeCount = static_cast<uint32_t>(N);
        }
    };

    // Binds every decompiled routine (dc_main.cpp calls it after the port's own overrides).
    // DC_DECOMP=off leaves the recompiled routines in place (the externals stay: a check that the binding itself
    // changes nothing); DC_DECOMP=check runs both on the same state at sampled calls and compares (check.cpp).
    // The overlays (BozoEngine modules sharing 0x1DABD00..0x1F00000) whose routines can be bound: each one's
    // generated tables, as dc_main.cpp registers them with the runtime.
    struct Module
    {
        const char *name;
        const BozoFunctionEntry *functions;
        size_t count;
        const BozoResumeEntry *resume;
        size_t resumeCount;
    };
    // `elf`: the game's executable, whose original bytes BozoEngine's shared routines are bound from (none bound when
    // it cannot be read: the generated code runs there).
    void install(Runtime &rt, bozo::port::Registry &registry, std::initializer_list<Module> modules = {},
                 const std::string &elf = {});
    // The addresses a native routine's calls return to (install binds them; externals of the host's as the overlays' are).
    inline constexpr uint32_t kNativeSites[2] = {0x000A0000, 0x000A0010};
    // Why no state can be saved now (a native routine's C++ stack is set aside: a state holds the game's memory only),
    // or empty. A state loaded: the stacks set aside are the old game's, and go.
    std::string stacksUnsaveable();
    void dropStacks();

    // DC_DECOMP=on or check: the decompiled routines run (and the world lives natively).
    bool running();

    // For a port override that runs the routine at address as its original (the in-game cheats' Options key and draw
    // handlers), asked before install: what it then calls, the decompiled routine once bound (by install, which then
    // leaves the override in place), else the recompiled one. Null when there is no recompiled function there. The
    // override calls it with ctx->pc still at address, as the dispatcher entered it.
    RecompiledFunction portOriginal(Runtime &rt, uint32_t address);
    // For a routine the port only calls (the cheats' item and weapon lookups), with no override of its own there: the
    // decompiled routine once bound, else the recompiled one; install binds it as usual. Null when there is no
    // recompiled function there.
    RecompiledFunction portRoutine(Runtime &rt, uint32_t address);
}

#define DC_DECOMP_CAT2(a, b) a##b
#define DC_DECOMP_CAT(a, b) DC_DECOMP_CAT2(a, b)
#define DC_ROUTINE(address, symbol, kind, result)                                                                      \
    static void DC_DECOMP_CAT(dc_routine_, address)(const ::dc::decomp::Call &call);                                   \
    static ::dc::decomp::Routine DC_DECOMP_CAT(dc_routine_entry_, address){                                            \
        address, symbol, ::dc::decomp::Kind::kind, ::dc::decomp::Result::result, &DC_DECOMP_CAT(dc_routine_, address), \
        nullptr};                                                                                                      \
    static ::dc::decomp::Add DC_DECOMP_CAT(dc_routine_add_, address){DC_DECOMP_CAT(dc_routine_entry_, address)};      \
    static void DC_DECOMP_CAT(dc_routine_, address)([[maybe_unused]] const ::dc::decomp::Call &call)

// The labels inside a routine where the thread runs on after a stop inside it, each one bound (as an override at that
// pc, which the dispatcher prefers to the original's resume entry) to the routine again with call.from = the label:
// the return address of each of its calls, and the head of each loop whose back edge has a checkpoint. Written after
// the routine's body, on one line (tools/dc_bozo_externals.py reads the addresses).
#define DC_RESUMES(address, ...)                                                                                       \
    static const uint32_t DC_DECOMP_CAT(dc_resumes_, address)[] = {__VA_ARGS__};                                       \
    static ::dc::decomp::AddResumes DC_DECOMP_CAT(dc_resumes_add_, address){DC_DECOMP_CAT(dc_routine_entry_, address), \
                                                                           DC_DECOMP_CAT(dc_resumes_, address)}

// A routine that waits for a frame (a call that spins until a vsync handler ends it, wait_now_loading_vsync's): the
// check runs it as the on mode does (its decompiled side runs with no stops, where the wait could never end) and counts
// it skipped. Written after the routine, like its labels.
#define DC_WAITS(address)                                                                                              \
    static ::dc::decomp::MarkWaits DC_DECOMP_CAT(dc_waits_, address){DC_DECOMP_CAT(dc_routine_entry_, address)}
// A routine that waits only on one object (its a0): the script runner on the event script, whose _LOAD_SYNC and
// _LOAD_SND_SYNC loops end when a vsync lets the background read go on; the monsters' scripts stay checked. Run on from
// one of its labels, where a0 is no longer the object, it is taken to wait.
#define DC_WAITS_FOR(address, object)                                                                                  \
    static ::dc::decomp::MarkWaits DC_DECOMP_CAT(dc_waits_, address){DC_DECOMP_CAT(dc_routine_entry_, address), object}
#define DC_OVERLAY_WAITS(module, address)                                                                              \
    static ::dc::decomp::MarkWaits DC_DECOMP_CAT(dc_waits_##module##_, address){                                      \
        DC_DECOMP_CAT(dc_routine_entry_##module##_, address)}

// A routine the port replaces with its own override (one that never runs the original: the native renderer's sprites,
// packets and GS state), or one BozoEngine answers itself by its name (a kernel call such as SyncDCache, a library
// function such as __kernel_sinf): the original's code all the same, never bound. The install stops on a routine the
// port or the engine answers that has no such mark, and on a mark neither answers (each a mistake in the address).
#define DC_REPLACED(address)                                                                                           \
    static ::dc::decomp::MarkReplaced DC_DECOMP_CAT(dc_replaced_, address){DC_DECOMP_CAT(dc_routine_entry_, address)}

// An overlay's routine: bound at its address while its module is the one resident there (the runtime's identity
// check, FunctionTable::generated); another module's function at that address runs as if nothing were bound. `module`
// is the module's name as an identifier (title, dun). Its labels: DC_OVERLAY_RESUMES(module, address, ...).
#define DC_OVERLAY_ROUTINE(module, address, symbol, kind, result)                                                      \
    static void DC_DECOMP_CAT(dc_routine_##module##_, address)(const ::dc::decomp::Call &call);                        \
    static ::dc::decomp::Routine DC_DECOMP_CAT(dc_routine_entry_##module##_, address){                                 \
        address, symbol, ::dc::decomp::Kind::kind, ::dc::decomp::Result::result,                                       \
        &DC_DECOMP_CAT(dc_routine_##module##_, address), nullptr, nullptr, 0, #module};                                \
    static ::dc::decomp::Add DC_DECOMP_CAT(dc_routine_add_##module##_, address){                                       \
        DC_DECOMP_CAT(dc_routine_entry_##module##_, address)};                                                          \
    static void DC_DECOMP_CAT(dc_routine_##module##_, address)([[maybe_unused]] const ::dc::decomp::Call &call)
#define DC_OVERLAY_RESUMES(module, address, ...)                                                                       \
    static const uint32_t DC_DECOMP_CAT(dc_resumes_##module##_, address)[] = {__VA_ARGS__};                            \
    static ::dc::decomp::AddResumes DC_DECOMP_CAT(dc_resumes_add_##module##_, address){                                \
        DC_DECOMP_CAT(dc_routine_entry_##module##_, address), DC_DECOMP_CAT(dc_resumes_##module##_, address)}

// A routine not decompiled yet, bound only to count its calls in a check run (what a reference covers).
#define DC_PROBE(address, symbol)                                                                                      \
    static ::dc::decomp::Routine DC_DECOMP_CAT(dc_routine_entry_, address){                                            \
        address, symbol, ::dc::decomp::Kind::probe, ::dc::decomp::Result::none, nullptr, nullptr};                     \
    static ::dc::decomp::Add DC_DECOMP_CAT(dc_routine_add_, address){DC_DECOMP_CAT(dc_routine_entry_, address)}

// A library function BozoEngine's shared routine `routine` binds (decomp/src/shared.cpp): its entry, its symbol. Its
// entry and its labels (DC_SHARED_RESUMES, after it) are externals of the generated code, so that every call reaches it.
#define DC_SHARED(address, symbol, routine)                                                                            \
    static ::dc::decomp::SharedExpect DC_DECOMP_CAT(dc_shared_, address){address, symbol, routine};                    \
    static ::dc::decomp::AddSharedExpect DC_DECOMP_CAT(dc_shared_add_, address){DC_DECOMP_CAT(dc_shared_, address)}
#define DC_SHARED_RESUMES(address, ...)                                                                                \
    static const uint32_t DC_DECOMP_CAT(dc_shared_resumes_, address)[] = {__VA_ARGS__};                                \
    static ::dc::decomp::AddSharedResumes DC_DECOMP_CAT(dc_shared_resumes_add_, address){                             \
        DC_DECOMP_CAT(dc_shared_, address), DC_DECOMP_CAT(dc_shared_resumes_, address)}
