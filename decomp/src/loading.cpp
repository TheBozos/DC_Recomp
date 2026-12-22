// The loading screen's flags (0x153f40.. in SCUS_971.11), read every frame by the town's loop.
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
    }

    // int check_now_loading(): 47 million calls in the town walk (a busy wait on it).
    DC_FUNCTION(0x153f40, "check_now_loading__Fv", int, check_now_loading, ())
    {
        return world().loadingEnd;
    }
    DC_FUNCTION(0x153f60, "check_now_loading_vsync_end__Fv", int, check_now_loading_vsync_end, ())
    {
        return world().loadingVSyncEnd;
    }

    // clear_now_loading_vsync_end(): a leaf (no calls).
    DC_FUNCTION(0x153f50, "clear_now_loading_vsync_end__Fv", void, clear_now_loading_vsync_end, ())
    {
        world().loadingVSyncEnd = 0;
    }

    // wait_now_loading_vsync(): it calls clear_now_loading_vsync_end, check_now_loading_vsync_end.
    DC_FUNCTION(0x153f70, "wait_now_loading_vsync__Fv", void, wait_now_loading_vsync, ())
    {
        if (world().loadingEnd)
            return;
        clear_now_loading_vsync_end();
        do
        {
            if (check_now_loading_vsync_end())
                return;
        } while (turn(true));
    }
    DC_WAITS(0x153f70);
}
