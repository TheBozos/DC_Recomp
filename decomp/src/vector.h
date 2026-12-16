// The game's 4-float vector math as plain C++ (vector.cpp binds the game's routines to it): VU0 macro mode
// arithmetic, PS2 rounding (dc/decomp/ps2float.h).
#pragma once

#include "dc/decomp/guest.h"
#include "dc/decomp/ps2float.h"

namespace dc::game
{
    using decomp::Vec4;
    namespace vu = decomp::ps2::vu;

    // Field by field, all four fields.
    inline Vec4 max(const Vec4 &a, const Vec4 &b)
    {
        using decomp::ps2::max;
        return {max(a.x, b.x), max(a.y, b.y), max(a.z, b.z), max(a.w, b.w)};
    }
    inline Vec4 min(const Vec4 &a, const Vec4 &b)
    {
        using decomp::ps2::min;
        return {min(a.x, b.x), min(a.y, b.y), min(a.z, b.z), min(a.w, b.w)};
    }
    inline Vec4 sub(const Vec4 &a, const Vec4 &b)
    {
        return {vu::sub(a.x, b.x), vu::sub(a.y, b.y), vu::sub(a.z, b.z), vu::sub(a.w, b.w)};
    }

    // The length of x, y, z (w ignored): sqrt(z² + (x² + y²)), summed in that order as the game's VU0 code does.
    inline float length(const Vec4 &v)
    {
        const float xx = vu::mul(v.x, v.x), yy = vu::mul(v.y, v.y), zz = vu::mul(v.z, v.z);
        return vu::sqrt(vu::add(zz, vu::add(xx, yy)));
    }
    // sceVu0CopyVector(to, from): 16 bytes, through a2 (left holding them).
    inline void copyVector(const decomp::Call &call, uint32_t to, uint32_t from)
    {
        const Vec4 v = *decomp::Ptr<Vec4>{call.ram, from & ~15u};
        *decomp::Ptr<Vec4>{call.ram, to & ~15u} = v;
        call.leaveQuad(6, &v);
    }
    // A float result the VU0 code moves to f0 through v0 (cfc2 v0, Q; mtc1 v0, f0).
    inline void retThroughV0(const decomp::Call &call, float f)
    {
        call.retFloat(f);
        call.leave(2, decomp::ps2::bits(f));
    }

    // From a to b, x, y, z.
    inline float distance(const Vec4 &a, const Vec4 &b)
    {
        return length({vu::sub(b.x, a.x), vu::sub(b.y, a.y), vu::sub(b.z, a.z), 0.0f});
    }
}
