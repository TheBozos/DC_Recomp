// CCamera and CCameraFollow: the game's cameras (methods at 0x123f30-0x124cf0 in SCUS_971.11). The dungeon's follow
// camera is a CCameraFollow at 0x01DC45E0 (runtime/dc_camera.cpp).
#pragma once

#include "dc/decomp/guest.h"

#include <cstddef>
#include <cstdint>

namespace dc::game
{
    using decomp::Vec4;

    struct CCamera
    {
        uint8_t unknown000[0x260];
        Vec4 position;      // + 0x260: the eye
        Vec4 ref;           // + 0x270: the point looked at
        Vec4 nextPosition;  // + 0x280: where Step moves the eye to
        Vec4 nextRef;       // + 0x290: where Step moves the point looked at to
        float roll;         // + 0x2A0
        uint32_t unknown2a4;
        float speed;        // + 0x2A8
        float angleH;       // + 0x2AC: the horizontal angle Step works out
        uint8_t unknown2b0[0x20];
    };
    static_assert(offsetof(CCamera, position) == 0x260);
    static_assert(offsetof(CCamera, roll) == 0x2A0);
    static_assert(offsetof(CCamera, angleH) == 0x2AC);
    static_assert(sizeof(CCamera) == 0x2D0);

    struct CCameraFollow
    {
        CCamera camera;
        float distance;     // + 0x2D0: from the point followed
        float height;       // + 0x2D4: above it
        float angleTarget;  // + 0x2D8: the angle around it Step turns to (SetAngle, AddAngle)
        float angle;        // + 0x2DC: the angle it is at (SetAngleSoon sets both)
        uint32_t following;  // + 0x2E0: FollowOn / FollowOff
    };
    static_assert(offsetof(CCameraFollow, distance) == 0x2D0);
    static_assert(offsetof(CCameraFollow, following) == 0x2E0);
}
