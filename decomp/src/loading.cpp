// The loading screen's flags (0x153f40.. in SCUS_971.11), read every frame by the town's loop.
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

namespace dc::game
{
    using namespace decomp;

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
        } while (turn(!check_now_loading_vsync_end()));
    }
    DC_WAITS(0x153f70);
}
