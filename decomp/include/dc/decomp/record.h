// The save record's native home (decomp/README.md, "Native state"): CSaveData, save_data at 0x1CD4140, 0x131C0 bytes
// (the play time, the flags, the party, the items and weapons, the towns). The game reaches it through pointers, so its
// bytes cannot move field by field as the gp words did. The block moves whole: the host pages it covers whole (about 72
// KB of its 76.5 KB: guest RAM is not page-aligned on the host; the two partial pages at its ends are shared with other
// data and stay in guest RAM) live in a native array, and at() (guest.h) and home() reach that array instead.
//
// Guest code, or native code reading guest RAM directly, may still touch the block: its guest pages are taken away
// (PAGE_NOACCESS), and a touch faults into a vectored handler. The handler evicts the block (copies it back into its
// guest pages, gives them back, at() reaches guest RAM again) and lets the access run on. A decompiled routine entered
// in a later host frame reclaims it (copies it back into the array, takes the pages away). Nothing can read a stale
// copy, whatever reaches the block; the evictions say what still touches it ("[dc:record]" at exit).
// DC_DECOMP=on (the check copies all of RAM around each routine it checks), Windows only; DC_RECORD=0 keeps it in
// guest RAM; off with DC_WATCH (its census).
#pragma once

#include <cstdint>
#include <functional>
#include <string>

namespace dc::decomp::record
{
    // Moves the block into its native home (ram: the 32 MB guest RAM). `pc` gives the running guest code's pc.
    void start(uint8_t *ram, std::function<uint32_t()> pc);
    // At a decompiled routine's entry (the EE thread, no guest code half-way through an instruction): reclaims the
    // block if it was evicted in an earlier host frame.
    void reclaim();
    // The host frame (host.onFrame): an evicted block waits for the next one.
    void frame(uint64_t f);
    // Back into guest RAM for good (before the RAM is dumped: a write from protected pages fails without a fault).
    void stop();
    // "[dc:record]" lines: the evictions and reclaims, the guest code and the native instructions that evicted it.
    void report(const std::function<std::string(uint32_t)> &name);
}
