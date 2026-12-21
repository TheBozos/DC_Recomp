// The pages of guest RAM written since a point (Windows: write-protected pages, freed at their first write), for the
// differential check (install.cpp): what a check copies, puts back and compares is what the routine wrote, not the
// 32 MB. DC_DECOMP_FULL=1 compares all of RAM too, and stops the run if a page changed without being seen.
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace dc::decomp::pages
{
    // The pieces are the host's pages: RAM need not start on one, so its first and last piece may be partial (these
    // are always taken as written).
    constexpr uint32_t kPage = 0x1000u;

    // Watches [ram, ram + size); every page counts as written until the first clear(). False: not here (no Windows, or
    // DC_WATCH, which protects pages itself): every page is always taken as written.
    bool start(uint8_t *ram, uint32_t size);
    uint32_t count();             // the pieces
    uint32_t pieceAt(uint32_t at); // the piece a RAM offset is in
    uint32_t begin(uint32_t piece); // its first offset, and the one past its last
    uint32_t end(uint32_t piece);
    // The pieces written since the last clear(), in order.
    const std::vector<uint32_t> &written();
    // None written from here on: they are protected again.
    void clear();
}
