// The game's C library (newlib's, linked into the ELF): what is left of it here. BozoEngine's shared library routines
// answer the rest (decomp/src/shared.cpp: the string routines, stdio, strtod and strtol, libm, libgcc's soft float and
// 64-bit division, the CodeWarrior exception runtime, the start-up code), and the engine itself the functions it takes
// by name (memcpy, malloc...). These two, the float kernels of sinf and cosf, are the engine's too (DC_REPLACED): written
// out all the same, never bound.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
    }

    // __kernel_cosf(): a leaf (no calls).
    DC_FUNCTION(0x11bd78, "__kernel_cosf", void, __kernel_cosf, (Float a0, Float a1))
    {
        int n = a0.bits & 0x7fffffff;
    }
    DC_REPLACED(0x11bd78); // the engine answers it by name

    // __kernel_sinf(): a leaf (no calls).
    DC_FUNCTION(0x11c820, "__kernel_sinf", void, __kernel_sinf, (int a0, Float a1, Float a2))
    {

    }
    DC_REPLACED(0x11c820); // the engine answers it by name

}
