// CObject: the physical state every moving thing of Dark Cloud derives from (characters, map objects, effects).
// Its methods are at 0x143..., 0x156ba0-0x157b24 in SCUS_971.11.
#pragma once

#include "dc/decomp/guest.h"

#include <cstddef>
#include <cstdint>

namespace dc::game
{
    using decomp::Vec4;

    struct CObject
    {
        float mass;               // + 0x00
        uint32_t pad04[3];
        Vec4 position;            // + 0x10 (the setters write x, y, z; operator= copies w too)
        Vec4 velocity;            // + 0x20
        Vec4 acceleration;        // + 0x30
        Vec4 gravity;             // + 0x40
        Vec4 moment;              // + 0x50
        Vec4 rotation;            // + 0x60 (Euler angles, radians)
        Vec4 rotVelocity;         // + 0x70
        Vec4 rotAcceleration;     // + 0x80
        Vec4 scale;               // + 0x90
        uint32_t vtable;          // + 0xA0 (CodeWarrior keeps the vtable pointer after the members)
    };
    static_assert(offsetof(CObject, position) == 0x10);
    static_assert(offsetof(CObject, rotation) == 0x60);
    static_assert(offsetof(CObject, scale) == 0x90);
    static_assert(offsetof(CObject, vtable) == 0xA0);

    constexpr uint32_t kCObjectVtable = 0x002A15D0u;
}
