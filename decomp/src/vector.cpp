// The game's vector helpers (0x122ff0-0x123800 in SCUS_971.11): VU0 macro code on 4-float vectors. The bounding-box
// helpers here take the field-wise largest and smallest of their vectors (all four fields, w included).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        Vec4 max(const Vec4 &a, const Vec4 &b)
        {
            return {ps2::max(a.x, b.x), ps2::max(a.y, b.y), ps2::max(a.z, b.z), ps2::max(a.w, b.w)};
        }
        Vec4 min(const Vec4 &a, const Vec4 &b)
        {
            return {ps2::min(a.x, b.x), ps2::min(a.y, b.y), ps2::min(a.z, b.z), ps2::min(a.w, b.w)};
        }
    }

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
