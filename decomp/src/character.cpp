// CCharacter (0x1390b0..): accessors.
#include "dc/decomp/routine.h"

#include "vector.h"

namespace dc::game
{
    using namespace decomp;

    // void CCharacter::GetPosition(float *out): + 0x10, as sceVu0CopyVector.
    DC_ROUTINE(0x1390b0, "GetPosition__10CCharacterFPf", calls, none)
    {
        const uint32_t self = call.arg(0), out = call.arg(1);
        call.open(0x10, {{31, 0}});
        call.leaveCopy(2, 4), call.leaveCopy(4, 5);
        call.leave(5, self + 0x10);
        if (call.callSite(8, 0x121830, 0x1390cc))
            return;
        copyVector(call, out, self + 0x10);
        call.close(0x10, {{31, 0}});
    }
}
