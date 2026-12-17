// The access watch (DC_WATCH=lo-hi[,lo-hi...], hex guest addresses): before a block of guest RAM can leave for native
// state, every reader and writer of it must be known, and a block the game reaches through pointers cannot be
// listed from the generated code alone. The watch takes the block's host pages away (PAGE_NOACCESS); each touch
// faults into a vectored handler, which counts it by the guest code running (its context's pc: the function's entry,
// a checkpoint or a call's return address, so always inside the function) and the native instruction (the port's
// own code reads guest RAM too), gives the page back for one single-stepped instruction, then takes it away again.
// Slow (two exceptions a touch): a census tool, never on in a check or a bench run.
#pragma once

#include <cstdint>
#include <functional>
#include <string>

namespace dc::decomp::watch
{
    // Arms the watch on `ram` (the 32 MB guest RAM) if DC_WATCH is set. `pc` gives the running guest code's pc.
    void start(uint8_t *ram, std::function<uint32_t()> pc);
    // Gives the pages back (before the RAM is dumped: a write from protected pages fails without a fault).
    void stop();
    // Prints the census ("[dc:watch] ..." lines): by guest function (`name`), then by native instruction.
    void report(const std::function<std::string(uint32_t)> &name);
}
