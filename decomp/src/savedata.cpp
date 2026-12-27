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
    {   // [80 maps][16 words] of flag bits
        constexpr int32_t kMaps = 80, kFlagWords = 16;

    }

    DC_FUNCTION(0x1581e0, "GetDngStatus__9CSaveDataFv", Pointer<CDngStatusData>, CSaveData_GetDngStatus, (Pointer<CSaveData> self))
    {
        return AddressOf(self, dngStatus);
    }

    // CConfigData *CSaveData::GetConfigData(): the record itself (the config is its first member).
    DC_FUNCTION(0x157b30, "GetConfigData__9CSaveDataFv", Pointer<CSaveData>, CSaveData_GetConfigData, (Pointer<CSaveData> self))
    {
        return self;
    }

    DC_FUNCTION(0x1583a0, "GetMapFlag__9CSaveDataFii", int, CSaveData_GetMapFlag, (Pointer<CSaveData> self, int mapNo, int mapFlag))
    {
        if (mapNo < 0 || mapNo >= kMaps || mapFlag < 0)
            return 0;
        int wordNo = mapFlag >> 5;
        if (wordNo >= kFlagWords)
            return 0;
        return (self->mapFlags[wordNo + mapNo * 16] & (1 << (mapFlag & 31))) != 0;
    }

    // int EdGetMapFlag(int flag): the current map's flag (flag > 0), from the save record.
    DC_FUNCTION(0x178050, "EdGetMapFlag__Fi", int, EdGetMapFlag, (int flag))
    {
        World &w = world();
        if (flag <= 0)
            return 0;
        return CSaveData_GetMapFlag(w.saveDataPtr, w.mapNo, flag);
    }
}
