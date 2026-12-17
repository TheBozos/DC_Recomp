// The loading screen's flags (0x153f40.. in SCUS_971.11), read every frame by the town's loop.
#include "dc/decomp/routine.h"

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        // Globals in the small-data area (gp-relative): set while a map loads, and when its vsync wait has ended.
        constexpr int16_t kNowLoading = -0x7920, kNowLoadingVsyncEnd = -0x7218;
        uint32_t global(const Call &call, int16_t offset) { return *Ptr<uint32_t>{call.ram, call.gpRelative(offset)}; }
    }

    // int check_now_loading(): 47 million calls in the town walk (a busy wait on it).
    DC_ROUTINE(0x153f40, "check_now_loading__Fv", leaf, v0) { call.ret(global(call, kNowLoading)); }
    DC_ROUTINE(0x153f60, "check_now_loading_vsync_end__Fv", leaf, v0) { call.ret(global(call, kNowLoadingVsyncEnd)); }

    // clear_now_loading_vsync_end(): a leaf (no calls).
    DC_ROUTINE(0x153f50, "clear_now_loading_vsync_end__Fv", leaf, v0)
    {
        gpWord(call, -0x7218) = 0;
        return;
    }

    // wait_now_loading_vsync(): it calls clear_now_loading_vsync_end, check_now_loading_vsync_end.
    DC_ROUTINE(0x153f70, "wait_now_loading_vsync__Fv", calls, v0)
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
        r[3].ud[0] = sx(gpWord(call, -0x7920));
        if (r[3].ud[0] != 0)
            goto L153f9c;
        if (call.callGuest(8, 0x153f50, 0x153f8c)) // clear_now_loading_vsync_end
            return;
    L153f8c:
        if (call.callGuest(8, 0x153f60, 0x153f94)) // check_now_loading_vsync_end
            return;
    L153f94:
        if (r[2].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x153f8c))
                return;
            goto L153f8c;
        }
    L153f9c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x153f70, 0x153f8c, 0x153f94);
    DC_WAITS(0x153f70);
}
