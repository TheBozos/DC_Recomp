// CSaveData: the game's save record (0x01CD4140, methods at 0x157b30.. in SCUS_971.11): accessors.
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kDngStatus = 0x540c;   // CDngStatusData, inside the record
        constexpr uint32_t kMapFlags = 0x106e8;   // [80 maps][16 words] of flag bits
        constexpr int32_t kMaps = 80, kFlagWords = 16;

        // int CSaveData::GetMapFlag(int map, int flag): bit `flag` of the map's flags; 0 out of range. The registers
        // as the original leaves them on each path (v0 cleared whole when out of range).
        uint32_t mapFlag(const Call &call, uint32_t self, int32_t map, int32_t flag)
        {
            if (map < 0 || map >= kMaps || flag < 0)
            {
                call.ctx->r[2] = {};
                return 0;
            }
            const int32_t word = flag >> 5;
            call.leave(7, static_cast<uint32_t>(word));
            if (word >= kFlagWords)
            {
                call.ctx->r[2] = {};
                return 0;
            }
            const uint32_t bit = 1u << (flag & 31);
            const uint32_t at = static_cast<uint32_t>(word) * 4 + static_cast<uint32_t>(map) * 64 + self;
            call.leave(3, static_cast<uint32_t>(map) * 64 + self);
            call.leave(6, bit);
            call.leave(1, at + 0x10000);
            const uint32_t set = (*Ptr<uint32_t>{call.ram, at + kMapFlags} & bit) != 0;
            call.ret(set);
            return set;
        }
    }

    DC_FUNCTION(0x1581e0, "GetDngStatus__9CSaveDataFv", int, CSaveData_GetDngStatus, (int self))
    {
        return self + kDngStatus;
    }

    // CConfigData *CSaveData::GetConfigData(): the record itself (the config is its first member).
    DC_FUNCTION(0x157b30, "GetConfigData__9CSaveDataFv", int, CSaveData_GetConfigData, (int self))
    {
        return self;
    }

    DC_FUNCTION(0x1583a0, "GetMapFlag__9CSaveDataFii", int, CSaveData_GetMapFlag, (int self, int a1, int a2))
    {
        uint32_t n = self;
        if (a1 < 0 || a1 >= kMaps || a2 < 0)
            return 0;
        int n2 = a2 >> 5;
        if (n2 >= kFlagWords)
            return 0;
        return *Pointer<uint32_t>(n2 * 4 + a1 * 64 + n + kMapFlags) & (1 << (a2 & 31));
    }

    // int EdGetMapFlag(int flag): the current map's flag (flag > 0), from the save record.
    DC_ROUTINE(0x178050, "EdGetMapFlag__Fi", calls, v0)
    {
        if (call.from == 0x178080) // run on after GetMapFlag
            return call.close(0x10, {{31, 0}});
        const int32_t flag = static_cast<int32_t>(call.arg(0));
        call.open(0x10, {{31, 0}});
        call.leaveCopy(6, 4);
        if (flag <= 0)
            call.ctx->r[2] = {};
        else
        {
            const uint32_t save = world().saveDataPtr;
            const uint32_t map = static_cast<uint32_t>(world().mapNo);
            call.leave(4, save), call.leave(5, map);
            if (call.callSite(8, 0x1583a0, 0x178080))
                return;
            mapFlag(call, save, static_cast<int32_t>(map), flag);
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x178050, 0x178080);
}
