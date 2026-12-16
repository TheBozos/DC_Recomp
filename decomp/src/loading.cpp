// The loading screen's flags (0x153f40.. in SCUS_971.11), read every frame by the town's loop.
#include "dc/decomp/routine.h"

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        // Globals in the small-data area (gp-relative): set while a map loads, and when its vsync wait has ended.
        constexpr int16_t kNowLoading = -0x7920, kNowLoadingVsyncEnd = -0x7218;
        uint32_t global(const Call &call, int16_t offset) { return *Ptr<uint32_t>{call.ram, call.gpRelative(offset)}; }
    }

    // int check_now_loading(): 47 million calls in the town walk (a busy wait on it).
    DC_ROUTINE(0x153f40, "check_now_loading__Fv", leaf, v0) { call.ret(global(call, kNowLoading)); }
    DC_ROUTINE(0x153f60, "check_now_loading_vsync_end__Fv", leaf, v0) { call.ret(global(call, kNowLoadingVsyncEnd)); }
}
