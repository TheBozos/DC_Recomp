#pragma once
// Co-op: up to three more players in the dungeon, each with their own pad (the same pad on every machine of an online
// session); see dc_coop.cpp. On with DC_COOP=1, or in an online session.
#include "bozo/port.h"
#include "bozo/runtime.h"

namespace dc::coop
{
    bool enabled();
    void install(Runtime &runtime, bozo::port::Registry &registry);
    // Online, each PC's picture follows its own player (the session's pad slot this PC plays, -1 outside a session):
    // asked once a frame. DC_OWN_VIEW=0: the shared view; 1-4: that player's view (also offline, for tests).
    void setLocalPlayer(int (*localPlayer)());
}
