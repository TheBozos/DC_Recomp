// CSaveData: the game's save record (0x01CD4140, methods at 0x157b30.. in SCUS_971.11): accessors.
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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
        if (a1 < 0 || a1 >= kMaps || a2 < 0)
            return 0;
        int n = a2 >> 5;
        if (n >= kFlagWords)
            return 0;
        return (*Pointer<uint32_t>(n * 4 + a1 * 64 + self + kMapFlags) & (1 << (a2 & 31))) != 0;
    }

    // int EdGetMapFlag(int flag): the current map's flag (flag > 0), from the save record.
    DC_FUNCTION(0x178050, "EdGetMapFlag__Fi", int, EdGetMapFlag, (int flag2))
    {
        World &w = world();
        if (flag2 <= 0)
            return 0;
        return CSaveData_GetMapFlag(w.saveDataPtr, w.mapNo, flag2);
    }
}
