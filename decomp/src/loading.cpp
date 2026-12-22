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
    DC_ROUTINE(0x153f70, "wait_now_loading_vsync__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x153f8c: goto L153f8c;
        case 0x153f94: goto L153f94;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(world().loadingEnd);
        if (r[3].ud[0] == 0)
        {
            if (call.callGuest(8, 0x153f50, 0x153f8c)) // clear_now_loading_vsync_end
                return;
            for (;;)
            {
            L153f8c:
                if (call.callGuest(8, 0x153f60, 0x153f94)) // check_now_loading_vsync_end
                    return;
            L153f94:
                if (r[2].ud[0] != 0)
                    break;
                if (call.checkpoint(32, 0x153f8c))
                    return;
            }
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x153f70, 0x153f8c, 0x153f94);
    DC_WAITS(0x153f70);
}
