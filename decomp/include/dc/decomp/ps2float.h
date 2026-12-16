// Dark Cloud decompilation: the PS2's float arithmetic for decompiled routines (decomp/README.md).
//
// PS2 singles are not IEEE (no infinities or NaNs, no denormals; the FPU's add and sub truncate). Values are kept as
// plain `float` in the views (a copy keeps the bits), but every operation goes through BozoEngine's bit-exact
// arithmetic (bozo/ops_fpu.h), never the host's float unit.
#pragma once

#include "bozo/ops_fpu.h"

#include <cstdint>
#include <cstring>

namespace dc::decomp::ps2
{
    inline uint32_t bits(float f)
    {
        uint32_t u;
        std::memcpy(&u, &f, 4);
        return u;
    }
    inline float value(uint32_t u)
    {
        float f;
        std::memcpy(&f, &u, 4);
        return f;
    }

    // The FPU (COP1: add.s, sub.s, mul.s). Its flags are not kept (the recompiled code drops them too).
    inline float add(float a, float b)
    {
        uint32_t flags = 0;
        return value(bozo::ps2f::add(bits(a), bits(b), flags));
    }
    inline float sub(float a, float b)
    {
        uint32_t flags = 0;
        return value(bozo::ps2f::sub(bits(a), bits(b), flags));
    }
    inline float mul(float a, float b)
    {
        uint32_t flags = 0;
        return value(bozo::ps2f::mul(bits(a), bits(b), flags));
    }

    // VU0's MAX and MINI, a field: the larger / smaller in the PS2's order (sign and magnitude).
    inline float max(float a, float b) { return value(bozo::ps2f::max(bits(a), bits(b))); }
    inline float min(float a, float b) { return value(bozo::ps2f::min(bits(a), bits(b))); }
}
