// The game's vector helpers (0x122ff0-0x123800 in SCUS_971.11): VU0 macro code on 4-float vectors. The bounding-box
// helpers here take the field-wise largest and smallest of their vectors (all four fields, w included).
#include "vector.h"

#include "dc/decomp/routine.h"

namespace dc::game
{
    using namespace decomp;

    // void sceVu0CopyVector(float *to, float *from) (libvu0): 16 bytes.
    DC_ROUTINE(0x121830, "sceVu0CopyVector", leaf, none) { copyVector(call, call.arg(0), call.arg(1)); }

    // void sceVu0SubVector(float *out, float *a, float *b) (libvu0): a - b, all four fields.
    DC_ROUTINE(0x1217b8, "sceVu0SubVector", leaf, none) { *call.quad(0) = sub(*call.quad(1), *call.quad(2)); }

    // float DistVector(float *v): the length of v (x, y, z).
    DC_ROUTINE(0x123560, "DistVector__FPf", leaf, f0) { retThroughV0(call, length(*call.quad(0))); }

    // float DistVector(float *a, float *b): the distance from a to b.
    DC_ROUTINE(0x123590, "DistVector__FPfPf", leaf, f0) { retThroughV0(call, distance(*call.quad(0), *call.quad(1))); }

    // float vuabs(float *v): the same as DistVector(v), a second copy of the code.
    DC_ROUTINE(0x13b450, "vuabs__FPf", leaf, f0) { retThroughV0(call, length(*call.quad(0))); }

    // void VectorMax(float *out, float *a, float *b, float *c, float *d).
    DC_ROUTINE(0x122ff0, "VectorMax__FPfPfPfPfPf", leaf, none)
    {
        *call.quad(0) = max(max(max(*call.quad(1), *call.quad(2)), *call.quad(3)), *call.quad(4));
    }

    // void VectorMin(float *out, float *a, float *b, float *c, float *d).
    DC_ROUTINE(0x123040, "VectorMin__FPfPfPfPfPf", leaf, none)
    {
        *call.quad(0) = min(min(min(*call.quad(1), *call.quad(2)), *call.quad(3)), *call.quad(4));
    }

    // void VectorMaxMin(float *max, float *min, float *a, float *b).
    DC_ROUTINE(0x123070, "VectorMaxMin__FPfPfPfPf", leaf, none)
    {
        const Vec4 a = *call.quad(2), b = *call.quad(3);
        *call.quad(0) = max(a, b);
        *call.quad(1) = min(a, b);
    }

    // void VectorMaxMin(float *max, float *min, float *a, float *b, float *c).
    DC_ROUTINE(0x123090, "VectorMaxMin__FPfPfPfPfPf", leaf, none)
    {
        const Vec4 a = *call.quad(2), b = *call.quad(3), c = *call.quad(4);
        *call.quad(0) = max(max(a, b), c);
        *call.quad(1) = min(min(a, b), c);
    }

    // void VectorMaxMin(float *max, float *min, float *a, float *b, float *c, float *d).
    DC_ROUTINE(0x1230c0, "VectorMaxMin__FPfPfPfPfPfPf", leaf, none)
    {
        const Vec4 a = *call.quad(2), b = *call.quad(3), c = *call.quad(4), d = *call.quad(5);
        *call.quad(0) = max(max(max(a, b), c), d);
        *call.quad(1) = min(min(min(a, b), c), d);
    }
}
