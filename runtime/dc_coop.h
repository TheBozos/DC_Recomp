#pragma once
// Co-op (online play's step 2), a probe for now: in a dungeon a second player walks with pad 2 (player 2's controller:
// the same pad on every machine of an online session), and Toan is drawn a second time where that player stands.
// The second figure shares Toan's model, so also his pose (a model's motion state lives in its data, see dc_coop.cpp).
// It does not fight, collide or take damage yet. On with DC_COOP=1, or in an online session.
#include "bozo/port.h"
#include "bozo/runtime.h"

namespace dc::coop
{
    bool enabled();
    void install(Runtime &runtime, bozo::port::Registry &registry);
}
