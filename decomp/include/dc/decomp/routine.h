// Dark Cloud decompilation: a decompiled routine, bound to the guest address of the recompiled one it replaces
// (decomp/README.md).
//
//   DC_ROUTINE(0x156cd0, "SetPosition__7CObjectFfff", leaf, none)
//   {
//       call.ptr<CObject>(0)->position = ...;
//   }
//
// The body sees `call` (dc::decomp::Call: the arguments, the results). Returning to the caller is done for it. The
// address is what tools/dc_bozo_externals.py reads to make the routine an external of the generated code, so it must
// be written as a literal in the macro.
#pragma once

#include "dc/decomp/guest.h"

#include <cstdint>

struct Runtime;
namespace bozo::port
{
    class Registry;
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
    };

    // Every DC_ROUTINE adds itself here before main().
    struct Add
    {
        explicit Add(Routine &routine);
    };

    // Binds every decompiled routine (dc_main.cpp calls it after the port's own overrides).
    // DC_DECOMP=off leaves the recompiled routines in place (the externals stay: a check that the binding itself
    // changes nothing); DC_DECOMP=check runs both on the same state at sampled calls and compares (check.cpp).
    void install(Runtime &rt, bozo::port::Registry &registry);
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

// A routine not decompiled yet, bound only to count its calls in a check run (what a reference covers).
#define DC_PROBE(address, symbol)                                                                                      \
    static ::dc::decomp::Routine DC_DECOMP_CAT(dc_routine_entry_, address){                                            \
        address, symbol, ::dc::decomp::Kind::probe, ::dc::decomp::Result::none, nullptr, nullptr};                     \
    static ::dc::decomp::Add DC_DECOMP_CAT(dc_routine_add_, address){DC_DECOMP_CAT(dc_routine_entry_, address)}
