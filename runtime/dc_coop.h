#pragma once
// Co-op: up to three more players in the dungeon, each with their own pad (the same pad on every machine of an online
// session); see dc_coop.cpp. On with DC_COOP=1, or in an online session.
#include "bozo/port.h"
#include "bozo/runtime.h"

namespace dc::coop
{
    bool enabled();
    // original: a hooked routine's original (decomp's portOriginal; null: the recompiled one).
    void install(Runtime &runtime, bozo::port::Registry &registry,
                 RecompiledFunction (*original)(Runtime &, uint32_t) = nullptr);
    // Where the game's bytes live: a word (dc::decomp::home), a range in one piece (dc::decomp::nativeAt; null: not in one
    // native piece). Unset: guest RAM.
    void setHome(uint8_t *(*home)(uint8_t *ram, uint32_t address), uint8_t *(*span)(uint32_t address, uint32_t size));
    // Online, each PC's picture follows its own player (the session's pad slot this PC plays, -1 outside a session):
    // asked once a frame. DC_OWN_VIEW=0: the shared view; 1-4: that player's view (also offline, for tests).
    void setLocalPlayer(int (*localPlayer)());
}
