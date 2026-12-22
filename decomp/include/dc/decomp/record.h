// The native blocks (decomp/README.md, "Native state"): whole blocks of guest RAM the game reaches through pointers,
// whose bytes cannot move field by field as the gp words did: the save record (CSaveData, save_data at 0x1CD4140,
// 0x131C0 bytes: the play time, the flags, the party, the items and weapons, the towns), the town's villagers
// (EdVillager at 0x1D25B90, 0xCE40 bytes) and eight more of the main program's .bss (record.cpp's list: the bones,
// the messages, the anime data, the parts, the map build, the script arguments, the monster texture animations, the
// dungeon's weapon frames). Each moves whole into a native array, which at() (guest.h) and home() reach
// instead of guest RAM: its whole host pages (guest RAM is not page-aligned on the host), so the bytes on a partial
// page at either end stay in guest RAM. The save record takes its first page whole (its other bytes, SystemMesBuffer's
// last, are never touched in a run); its last 0 to 4 KB stay (the page after is the sound driver's, touched all the
// time).
//
// Guest code, or native code reading guest RAM directly, may still touch a block: its host pages are taken away
// (PAGE_NOACCESS), and a touch faults into a vectored handler. The handler evicts that block (copies it back into its
// guest pages, gives them back: at() reaches guest RAM again) and lets the access run on. The block comes home (copied
// back into the array, the pages taken away) as soon as the decompiled routine's call that took it out returns, else
// at a decompiled routine's entry in a later host frame. Nothing can read a stale copy, whatever reaches the block;
// "[dc:record]" at exit says what took each out.
//
// DC_DECOMP=on (the check copies all of RAM around each routine it checks), Windows only; DC_RECORD=0 keeps them in
// guest RAM; off with DC_WATCH (its census).
#pragma once

#include <cstdint>
#include <functional>
#include <string>

namespace dc::decomp::record
{
    // Moves the blocks into their native homes (ram: the 32 MB guest RAM). `pc` gives the running guest code's pc, and
    // its ra in the high half.
    void start(uint8_t *ram, std::function<uint64_t()> pc);
    // At a decompiled routine's entry (the EE thread, no guest code half-way through an instruction): reclaims the
    // blocks evicted in an earlier host frame.
    void reclaim();
    // Before a decompiled routine's call of the engine's memcpy, memset, strcpy, strcmp or strlen (native services,
    // which read and write guest RAM directly) whose bytes reach a native block: does the work itself, through at(),
    // and says so (true), `args` (a0, a1, a2) then what the library runs with (memcpy and memset with 0 bytes, the
    // string functions on an empty string in guest RAM: one the call reached, else a zero byte of the game's text) and
    // `v0` the library's result (dst; strcmp's -1, 0 or 1; strlen's length). The caller puts a0..a2 back afterwards
    // and sets v0, so the block stays home.
    bool libc(uint8_t *ram, uint32_t callee, uint32_t (&args)[3], int32_t &v0);
    // The libraries' memcpy, memset, strcpy, strcmp and strlen (native services: they read and write guest RAM).
    constexpr uint32_t kMemcpy = 0x1033B0u, kMemset = 0x103568u, kStrcpy = 0x105568u, kStrcmp = 0x105420u,
                       kStrlen = 0x105680u;
    // Whether libc() can take that call (asked inline at every call: most are not).
    inline bool libcCallee(uint32_t callee)
    {
        return callee == kMemcpy || callee == kMemset || callee == kStrcpy || callee == kStrcmp || callee == kStrlen;
    }
    // The blocks in their native homes now (a bit each).
    uint64_t native();
    // After a decompiled routine's call of guest or native code (Call::callGuest), `before` the blocks native before
    // it: brings home at once those the call took out (a touch of their guest pages: the libraries' memcpy and memset
    // and the memory card's services copy guest RAM directly), and counts the callee.
    void returned(uint32_t callee, uint64_t before);
    // The host frame (host.onFrame): an evicted block waits for the next one.
    void frame(uint64_t f);
    // Back into guest RAM for good (before the RAM is dumped: a write from protected pages fails without a fault).
    void stop();
    // "[dc:record]" lines, by block: the callees that took it out, the evictions and reclaims, the guest code and the
    // native instructions that evicted it.
    void report(const std::function<std::string(uint32_t)> &name);
}
