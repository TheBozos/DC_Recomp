// Game state that left guest RAM (decomp/README.md, "Native state"): fields whose every reader and writer is decompiled,
// so no recompiled code reads or writes their old guest home any more. One live copy: here. The guest words are dead
// (zeroed when a state written before the move is loaded; whatever they held otherwise).
//
// Original code still runs now and then: DC_DECOMP=off or _SKIP, and the check's reference side. While it does, the
// world lives in its old guest home (copied there before, back after, the guest words then put back as they were):
// see GuestHome in core/install.cpp.
#pragma once

#include <cstddef>
#include <cstdint>

namespace bozo::state
{
    class Archive;
}

namespace dc::decomp
{
    struct World
    {
        int16_t escapeDungeon = 0;     // was 0x2A2D54 (gp - 0x6A9C, .sbss): leaving the dungeon by an escape item
        int16_t interiorOut = 0;       // was 0x2A2D58 (gp - 0x6A98, .sbss): leaving an interior to the town
        uint32_t keyMode = 0xffff;     // was 0x2A1F14 (gp - 0x78DC, .sdata = 0xFFFF): the town's enabled buttons
        uint32_t playTimeCounting = 1; // was 0x2A1E94 (gp - 0x795C, .sdata = 1): PlayTimeCount adds frames while set
    };
    World &world();

    // Each field's old guest home.
    struct Home
    {
        uint32_t guest;
        uint32_t size;
        size_t field; // offsetof(World, ...)
    };
    extern const Home kHomes[];
    extern const size_t kHomeCount;

    void toGuest(uint8_t *ram);   // the world into its guest home
    void fromGuest(uint8_t *ram); // the world from its guest home

    // The save-state section "dc-world" (optional: a state written before it existed takes the world from guest RAM,
    // then zeroes the guest words).
    void serializeWorld(bozo::state::Archive &a);
    void adoptWorld(uint8_t *ram);
}
