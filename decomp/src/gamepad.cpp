// CGamePad: a pad's state as the game reads it each frame (methods at 0x12b230-0x12b9bc in SCUS_971.11), and the
// analog sticks' calibration.
#include "dc/decomp/ps2float.h"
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
    int32_t axisCalibration(int32_t raw)
    {
        const int32_t centred = raw - 128;
        if (centred >= 50)
            return (centred - 49) * 128 / 78;
        if (centred < -49)
            return (centred + 50) * 128 / 78;
        return 0;
    }
    namespace
    {
        // As AxisCalibration leaves them: at (the comparisons), v1 and HI/LO (the division by 78), or v0's 128 bits
        // zeroed in the dead zone.
        int32_t calibrate(const Call &call, int32_t raw)
        {
            const int32_t value = axisCalibration(raw), centred = raw - 128;
            if (centred >= 50 || centred < -49)
            {
                const int32_t scaled = (centred >= 50 ? centred - 49 : centred + 50) * 128;
                call.leave(1, centred < 50); // slt at, v0, 50; then slti at, v0, -49 (1 again when < -49)
                call.leave(3, static_cast<uint32_t>(scaled));
                call.ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(scaled / 78));
                call.ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(scaled % 78));
            }
            else
            {
                call.leave(1, 0);
                call.ctx->r[2].ud[1] = 0;
            }
            return value;
        }
    }
    DC_ROUTINE(0x12b230, "AxisCalibration__Fi", leaf, v0)
    {
        call.ret(static_cast<uint32_t>(calibrate(call, static_cast<int32_t>(call.arg(0)))));
    }

    // int CGamePad::GetLX() ...: a stick, calibrated (AxisCalibration, its call returning to `site`).
    namespace
    {
        constexpr uint32_t kAxisCalibration = 0x12b230;
        void axis(const Call &call, int32_t CGamePad::*stick, uint32_t site, uint32_t from)
        {
            if (from == site) // run on after AxisCalibration (its result in v0)
                return call.close(0x10, {{31, 0}});
            const int32_t raw = (*call.ptr<CGamePad>(0)).*stick;
            call.open(0x10, {{31, 0}});
            call.leave(4, static_cast<uint32_t>(raw)); // AxisCalibration's argument
            if (call.callSite(8, kAxisCalibration, site))
                return;
            call.ret(static_cast<uint32_t>(calibrate(call, raw)));
            call.close(0x10, {{31, 0}});
        }
        // float CGamePad::GetLXf() ...: the stick (GetLX ..., `getter`, its call returning to `site`), / 128 (-1..1).
        void axisf(const Call &call, int32_t CGamePad::*stick, uint32_t getter, uint32_t site, uint32_t getterSite)
        {
            if (call.from != site)
            {
                call.open(0x10, {{31, 0}});
                if (call.callSite(8, getter, site))
                    return;
                axis(call, stick, getterSite, 0);
                if (call.left())
                    return;
            }
            const float value = ps2::fromInt(static_cast<int32_t>(call.ctx->r[2].uw[0]));
            call.leaveF(1, value);
            call.leave(2, 0x43000000u); // 128.0f, moved to f0 to divide
            call.retFloat(ps2::div(value, 128.0f));
            call.close(0x10, {{31, 0}});
        }
    }
    DC_ROUTINE(0x12b2b0, "GetRX__8CGamePadFv", calls, v0) { axis(call, &CGamePad::rx, 0x12b2c4, call.from); }
    DC_RESUMES(0x12b2b0, 0x12b2c4);
    DC_ROUTINE(0x12b2e0, "GetRY__8CGamePadFv", calls, v0) { axis(call, &CGamePad::ry, 0x12b2f4, call.from); }
    DC_RESUMES(0x12b2e0, 0x12b2f4);
    DC_ROUTINE(0x12b310, "GetLX__8CGamePadFv", calls, v0) { axis(call, &CGamePad::lx, 0x12b324, call.from); }
    DC_RESUMES(0x12b310, 0x12b324);
    DC_ROUTINE(0x12b340, "GetLY__8CGamePadFv", calls, v0) { axis(call, &CGamePad::ly, 0x12b354, call.from); }
    DC_RESUMES(0x12b340, 0x12b354);
    DC_ROUTINE(0x12b690, "GetRXf__8CGamePadFv", calls, f0) { axisf(call, &CGamePad::rx, 0x12b2b0, 0x12b6a0, 0x12b2c4); }
    DC_RESUMES(0x12b690, 0x12b6a0);
    DC_ROUTINE(0x12b6d0, "GetRYf__8CGamePadFv", calls, f0) { axisf(call, &CGamePad::ry, 0x12b2e0, 0x12b6e0, 0x12b2f4); }
    DC_RESUMES(0x12b6d0, 0x12b6e0);
    DC_ROUTINE(0x12b710, "GetLXf__8CGamePadFv", calls, f0) { axisf(call, &CGamePad::lx, 0x12b310, 0x12b720, 0x12b324); }
    DC_RESUMES(0x12b710, 0x12b720);
    DC_ROUTINE(0x12b750, "GetLYf__8CGamePadFv", calls, f0) { axisf(call, &CGamePad::ly, 0x12b340, 0x12b760, 0x12b354); }
    DC_RESUMES(0x12b750, 0x12b760);

    // int CGamePad::On(int buttons): any of them down.
    DC_ROUTINE(0x12b810, "On__8CGamePadFi", leaf, v0)
    {
        const CGamePad &pad = *call.ptr<CGamePad>(0);
        call.ret(pad.keyLock == 0 && (pad.held & call.arg(1)) != 0);
        if (pad.keyLock != 0)
            call.ctx->r[2].ud[1] = 0; // as the original leaves it: v0 cleared whole (por v0, zero, zero)
    }
    DC_ROUTINE(0x12b840, "On2__8CGamePadFi", leaf, v0)
    {
        const CGamePad &pad = *call.ptr<CGamePad>(0);
        call.ret(pad.keyLock == 0 && (pad.held2 & call.arg(1)) != 0);
        if (pad.keyLock != 0)
            call.ctx->r[2].ud[1] = 0;
    }

    // int CGamePad::Down(int buttons): any of them pressed this frame (down now, not the frame before).
    DC_ROUTINE(0x12b870, "Down__8CGamePadFi", leaf, v0)
    {
        const CGamePad &pad = *call.ptr<CGamePad>(0);
        call.ret(pad.keyLock == 0 && (pad.held & ~pad.heldBefore & call.arg(1)) != 0);
        if (pad.keyLock != 0)
            call.ctx->r[2].ud[1] = 0;
        else
            call.leave(3, ~pad.heldBefore);
    }
    DC_ROUTINE(0x12b8b0, "Down2__8CGamePadFi", leaf, v0)
    {
        const CGamePad &pad = *call.ptr<CGamePad>(0);
        call.ret(pad.keyLock == 0 && (pad.held2 & ~pad.held2Before & call.arg(1)) != 0);
        if (pad.keyLock != 0)
            call.ctx->r[2].ud[1] = 0;
        else
            call.leave(3, ~pad.held2Before);
    }

    DC_ROUTINE(0x12b9b0, "VibrationEnable__8CGamePadFi", leaf, none) { call.ptr<CGamePad>(0)->vibration = call.arg(1); }
}
