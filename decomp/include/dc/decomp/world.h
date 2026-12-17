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
        int16_t menuCharaEffectRead = 0; // was 0x2A2DD0 (gp - 0x6A20, .sbss): the menu's character effect is loaded
        int16_t oldEffectKind = 0;       // was 0x2A2DD4 (gp - 0x6A1C, .sbss): written, never read
        int32_t nowTestNo = 1;           // was 0x2A20D8 (gp - 0x7718, .sdata = 1): GetNowTestNo's answer, never written
        int32_t saveFrameImage = 0;      // was 0x2A27AC (gp - 0x7044, .sbss): the editor's frame image waits to be saved
        // The system message (src/sysmes.cpp): the window's message and where it is drawn, and its timing.
        int32_t systemMes = -1;     // was 0x2A1EF0 (gp - 0x7900, .sdata = -1): the message shown, none when <= 0
        int32_t systemMesPos = 8;   // was 0x2A1EF4 (gp - 0x78FC, .sdata = 8): the window's position (+ 0x54)
        int32_t systemMesLeft = 0;  // was 0x2A265C (gp - 0x7194, .sbss): frames left (1: cleared at the next step)
        int32_t systemMesDelay = 0; // was 0x2A2660 (gp - 0x7190, .sbss): frames before it shows
        int32_t systemMesWait = 0;  // was 0x2A2664 (gp - 0x718C, .sbss): 2 frames left wait for the button
        // The sine table's (src/trig.cpp), as float bits.
        uint32_t sinSize = 0x44800000;  // was 0x2A1E80 (gp - 0x7970, .sdata = 1024.0): its steps
        uint32_t sinSteps = 0x4322f983; // was 0x2A1E84 (gp - 0x796C, .sdata = 1024 / 2pi): steps per radian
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
    // then zeroes the guest words). It holds the number of fields, then each field (its guest size): a state written
    // with fewer takes the later ones from guest RAM the same way.
    void serializeWorld(bozo::state::Archive &a, uint8_t *ram);
    void adoptWorld(uint8_t *ram);
}
