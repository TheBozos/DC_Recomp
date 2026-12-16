// CGamePad: a pad's state as the game reads it each frame (methods at 0x12b230-0x12b9bc in SCUS_971.11), and the
// analog sticks' calibration.
#include "dc/decomp/routine.h"

#include <cstddef>
#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    struct CGamePad
    {
        uint32_t unknown000;
        uint32_t held;          // + 0x04: the buttons down (1 bit each)
        int32_t ly, lx, ry, rx; // + 0x08 .. + 0x14: the sticks, raw (0..255, 128 centred)
        uint8_t unknown018[0x50 - 0x18];
        uint32_t held2;         // + 0x50: the buttons down, as On2/Down2 read them
        uint8_t unknown054[0x9C - 0x54];
        uint32_t heldBefore;    // + 0x9C: `held` the frame before
        uint8_t unknown0a0[0xE8 - 0xA0];
        uint32_t held2Before;   // + 0xE8: `held2` the frame before
        uint8_t unknown0ec[0x454 - 0xEC];
        uint32_t menuMode;      // + 0x454: MenuModeOn
        uint32_t unknown458;
        uint32_t keyLock;       // + 0x45C: KeyLock: while set, no button reads as down
        uint32_t unknown460;
        uint32_t vibration;     // + 0x464: VibrationEnable
    };
    static_assert(offsetof(CGamePad, held2) == 0x50);
    static_assert(offsetof(CGamePad, heldBefore) == 0x9C);
    static_assert(offsetof(CGamePad, held2Before) == 0xE8);
    static_assert(offsetof(CGamePad, keyLock) == 0x45C);
    static_assert(offsetof(CGamePad, vibration) == 0x464);

    // int AxisCalibration(int raw): a stick's raw 0..255 to -128..128, with a dead zone of +-49 around the centre
    // (128): the rest scaled from 50..127 (or -128..-50) to 0..128 (C's division, toward zero).
    DC_ROUTINE(0x12b230, "AxisCalibration__Fi", leaf, v0)
    {
        const int32_t centred = static_cast<int32_t>(call.arg(0)) - 128;
        int32_t value = 0;
        if (centred >= 50)
            value = (centred - 49) * 128 / 78;
        else if (centred < -49)
            value = (centred + 50) * 128 / 78;
        call.ret(static_cast<uint32_t>(value));
    }

    // int CGamePad::On(int buttons): any of them down.
    DC_ROUTINE(0x12b810, "On__8CGamePadFi", leaf, v0)
    {
        const CGamePad &pad = *call.ptr<CGamePad>(0);
        call.ret(pad.keyLock == 0 && (pad.held & call.arg(1)) != 0);
    }
    DC_ROUTINE(0x12b840, "On2__8CGamePadFi", leaf, v0)
    {
        const CGamePad &pad = *call.ptr<CGamePad>(0);
        call.ret(pad.keyLock == 0 && (pad.held2 & call.arg(1)) != 0);
    }

    // int CGamePad::Down(int buttons): any of them pressed this frame (down now, not the frame before).
    DC_ROUTINE(0x12b870, "Down__8CGamePadFi", leaf, v0)
    {
        const CGamePad &pad = *call.ptr<CGamePad>(0);
        call.ret(pad.keyLock == 0 && (pad.held & ~pad.heldBefore & call.arg(1)) != 0);
    }
    DC_ROUTINE(0x12b8b0, "Down2__8CGamePadFi", leaf, v0)
    {
        const CGamePad &pad = *call.ptr<CGamePad>(0);
        call.ret(pad.keyLock == 0 && (pad.held2 & ~pad.held2Before & call.arg(1)) != 0);
    }

    DC_ROUTINE(0x12b9b0, "VibrationEnable__8CGamePadFi", leaf, none) { call.ptr<CGamePad>(0)->vibration = call.arg(1); }
}
