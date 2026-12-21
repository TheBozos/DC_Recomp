// CGamePad: a pad's state as the game reads it each frame (methods at 0x12b230-0x12b9bc in SCUS_971.11), and the
// analog sticks' calibration; pad_button_read, its last buttons native (world.h: padLastButtons).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstddef>
#include <cstdint>
#include <initializer_list>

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

    // int pad_button_read(PAD_STATUS *status, int port, int slot): scePadRead into sp + 0x30; 0 when it reads
    // nothing or its first byte (the result) is not 0. Else the buttons (bytes 2, 3, active low) inverted into
    // status + 0 and kept (world.h: padLastButtons), the sticks (bytes 4..7) into + 0x10, + 0xC, + 8, + 4, and the
    // mode (byte 1's upper four bits) returned.
    DC_ROUTINE(0x12a830, "pad_button_read__FP10PAD_STATUSii", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        const auto byte = [&](uint32_t off) -> uint64_t { return *Ptr<uint8_t>{call.ram, call.sp() + off}; };
        const auto word = [&](uint32_t a) -> uint32_t & { return *Ptr<uint32_t>{call.ram, a}; };
        if (call.from != 0x12a874)
        {
            call.open(0x50, saves);
            r[16] = r[4];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.padLastStarted)));
            if (r[2].ud[0] == 0)
            {
                w.padLastButtons = 0;
                r[2].ud[0] = 1;
                w.padLastStarted = 1;
            }
            r[17] = {};
            r[4] = r[5];
            r[5] = r[6];
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(call.sp() + 0x30)));
            if (call.callGuest(8, 0x11fae0, 0x12a874)) // scePadRead
                return;
        }
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto out;
        }
        r[2].ud[0] = byte(0x30);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = byte(0x32);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(r[2].uw[0] << 8)));
            r[2].ud[0] = byte(0x33);
            r[3].ud[0] = (r[3].ud[0] | r[2].ud[0]) ^ 0xffff;
            r[2].ud[0] = r[3].ud[0] & 0xffff;
            word(r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = byte(0x34);
            word(r[16].uw[0] + 0x10) = r[2].uw[0];
            r[2].ud[0] = byte(0x35);
            word(r[16].uw[0] + 0xc) = r[2].uw[0];
            r[2].ud[0] = byte(0x36);
            word(r[16].uw[0] + 8) = r[2].uw[0];
            r[2].ud[0] = byte(0x37);
            word(r[16].uw[0] + 4) = r[2].uw[0];
            w.padLastButtons = static_cast<uint16_t>(r[3].uw[0]);
            r[2].ud[0] = byte(0x31);
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        }
        r[2] = r[17];
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x12a830, 0x12a874);

    namespace
    {
        // CGamePad::UpDate's accessors (transliterated: guest registers and words).
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CGamePad::UpDate(): the pad read for the frame (its buttons, their presses and repeats, the sticks; the
    // warp's hook wraps it).
    DC_ROUTINE(0x12ad70, "UpDate__8CGamePadFv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x12adb0: goto L12adb0;
        case 0x12ade0: goto L12ade0;
        case 0x12adec: goto L12adec;
        case 0x12ae1c: goto L12ae1c;
        case 0x12ae54: goto L12ae54;
        case 0x12ae90: goto L12ae90;
        case 0x12aed0: goto L12aed0;
        case 0x12af0c: goto L12af0c;
        case 0x12ae28: goto L12ae28;
        case 0x12af60: goto L12af60;
        case 0x12b044: goto L12b044;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().padCountSet));
        if (r[2].ud[0] == 0)
        {
            world().padRepeatCount = 0;
            r[2].ud[0] = 1;
            world().padCountSet = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[5].ud[0] = sx(r[19].uw[0] + 0x4);
        r[4].ud[0] = sx(r[19].uw[0] + 0x9c);
        r[3].ud[0] = 0x13;
        for (;;)
        {
        L12adb0:
            r[2].ud[0] = sx(word(call, r[5].uw[0]));
            r[5].ud[0] = sx(r[5].uw[0] + 0x4);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            word(call, r[4].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x4);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x12adb0))
                return;
        }
        r[4].ud[0] = sx(r[19].uw[0] + 0x4);
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x12a900, 0x12ade0)) // read_pad
            return;
    L12ade0:
        r[5].ud[0] = sx(r[19].uw[0] + 0x50);
        r[4].ud[0] = sx(r[19].uw[0] + 0xe8);
        r[3].ud[0] = 0x13;
        for (;;)
        {
        L12adec:
            r[2].ud[0] = sx(word(call, r[5].uw[0]));
            r[5].ud[0] = sx(r[5].uw[0] + 0x4);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            word(call, r[4].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x4);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x12adec))
                return;
        }
        r[4].ud[0] = sx(r[19].uw[0] + 0x50);
        r[5].ud[0] = 1;
        r[6] = {};
        if (call.callGuest(8, 0x12a900, 0x12ae1c)) // read_pad
            return;
    L12ae1c:
        r[16] = {};
        goto L12af40;
        for (;;)
        {
        L12ae28:
            r[3].ud[0] = sx((r[16].uw[0] << 2) + r[19].uw[0]);
            r[17].ud[0] = sx(DC_MEMBER(CGamePad, menuMode, call.ram, r[3].uw[0] + 0x454));
            if (sd(r[17].ud[0]) < 0)
            {
                r[17] = {};
            }
            if (sd(r[17].ud[0]) > 0)
            {
                r[4] = r[19];
                if (call.callGuest(8, 0x12b310, 0x12ae54)) // CGamePad::GetLX
                    return;
            L12ae54:
                r[1].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx((((((r[16].uw[0] << 3) + r[16].uw[0]) << 1) + r[16].uw[0]) << 2) + r[19].uw[0]);
                    r[2].ud[0] = sx(DC_MEMBER(PadStatus, buttons, call.ram, r[3].uw[0] + 0x4)) | 0x2000;
                    DC_MEMBER(PadStatus, buttons, call.ram, r[3].uw[0] + 0x4) = r[2].uw[0];
                }
                r[4] = r[19];
                if (call.callGuest(8, 0x12b310, 0x12ae90)) // CGamePad::GetLX
                    return;
            L12ae90:
                r[18].ud[0] = sx(0 - r[17].uw[0]);
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx((((((r[16].uw[0] << 3) + r[16].uw[0]) << 1) + r[16].uw[0]) << 2) + r[19].uw[0]);
                    r[2].ud[0] = sx(DC_MEMBER(PadStatus, buttons, call.ram, r[3].uw[0] + 0x4)) | 0x8000;
                    DC_MEMBER(PadStatus, buttons, call.ram, r[3].uw[0] + 0x4) = r[2].uw[0];
                }
                r[4] = r[19];
                if (call.callGuest(8, 0x12b340, 0x12aed0)) // CGamePad::GetLY
                    return;
            L12aed0:
                r[1].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx((((((r[16].uw[0] << 3) + r[16].uw[0]) << 1) + r[16].uw[0]) << 2) + r[19].uw[0]);
                    r[2].ud[0] = sx(DC_MEMBER(PadStatus, buttons, call.ram, r[3].uw[0] + 0x4)) | 0x4000;
                    DC_MEMBER(PadStatus, buttons, call.ram, r[3].uw[0] + 0x4) = r[2].uw[0];
                }
                r[4] = r[19];
                if (call.callGuest(8, 0x12b340, 0x12af0c)) // CGamePad::GetLY
                    return;
            L12af0c:
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx((((((r[16].uw[0] << 3) + r[16].uw[0]) << 1) + r[16].uw[0]) << 2) + r[19].uw[0]);
                    r[3].ud[0] = sx(DC_MEMBER(PadStatus, buttons, call.ram, r[4].uw[0] + 0x4)) | 0x1000;
                    DC_MEMBER(PadStatus, buttons, call.ram, r[4].uw[0] + 0x4) = r[3].uw[0];
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L12af40:
            r[3].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x12ae28))
                return;
        }
        r[3].ud[0] = 1;
        r[4].ud[0] = sx(r[19].uw[0] + 0x144);
        r[16] = {};
        goto L12b02c;
        for (;;)
        {
        L12af60:
            r[6].ud[0] = sx(DC_MEMBER(CGamePad, repeats[0].mask, call.ram, r[4].uw[0]));
            r[5].ud[0] = r[6].ud[0] & r[3].ud[0];
            if (r[5].ud[0] != 0)
            {
                r[5].ud[0] = r[3].ud[0] & (sx(DC_FIELD(CGamePad, pads[0].buttons, call.ram, r[19].uw[0])) & r[6].ud[0]);
                if (r[5].ud[0] == 0)
                    goto L12afc0;
                r[7].ud[0] = sx((r[16].uw[0] << 2) + r[4].uw[0]);
                DC_ELEMENT(AutoRepeat, counts, call.ram, r[7].uw[0] + 0x8) = DC_ELEMENT(AutoRepeat, counts, call.ram, r[7].uw[0] + 0x8) + 0x1;
                r[6].ud[0] = sx(DC_ELEMENT(AutoRepeat, counts, call.ram, r[7].uw[0] + 0x8));
                r[5].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_ELEMENT(AutoRepeat, delays, call.ram, r[7].uw[0] + 0x88))) ? 1 : 0;
                if (r[5].ud[0] == 0)
                {
                    r[5].ud[0] = sx(DC_MEMBER(CGamePad, repeats[0].repeating, call.ram, r[4].uw[0] + 0x4)) | r[3].ud[0];
                    DC_MEMBER(CGamePad, repeats[0].repeating, call.ram, r[4].uw[0] + 0x4) = r[5].uw[0];
                    goto L12afdc;
                L12afc0:
                    DC_ELEMENT(AutoRepeat, counts, call.ram, ((r[16].uw[0] << 2) + r[4].uw[0]) + 0x8) = 0;
                    r[6].ud[0] = ~(r[3].ud[0] | 0);
                    r[5].ud[0] = sx(DC_MEMBER(CGamePad, repeats[0].repeating, call.ram, r[4].uw[0] + 0x4)) & r[6].ud[0];
                    DC_MEMBER(CGamePad, repeats[0].repeating, call.ram, r[4].uw[0] + 0x4) = r[5].uw[0];
                }
            L12afdc:
                r[5].ud[0] = sx((r[16].uw[0] << 2) + r[4].uw[0]);
                r[7].ud[0] = sx(r[5].uw[0] + 0x8);
                r[6].ud[0] = sx(DC_ELEMENT(AutoRepeat, counts, call.ram, r[5].uw[0] + 0x8));
                r[5].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_ELEMENT(AutoRepeat, intervals, call.ram, r[5].uw[0] + 0x108))) ? 1 : 0;
                r[5].ud[0] = r[5].ud[0] ^ 0x1;
                if (r[5].ud[0] != 0)
                {
                    r[5].ud[0] = sx(DC_MEMBER(CGamePad, repeats[0].repeating, call.ram, r[4].uw[0] + 0x4)) & r[3].ud[0];
                    if (r[5].ud[0] != 0)
                    {
                        r[6].ud[0] = ~(r[3].ud[0] | 0);
                        r[5].ud[0] = sx(DC_FIELD(CGamePad, pads[0].buttons, call.ram, r[19].uw[0])) & r[6].ud[0];
                        DC_FIELD(CGamePad, pads[0].buttons, call.ram, r[19].uw[0]) = r[5].uw[0];
                        DC_ELEMENT(AutoRepeat, counts, call.ram, r[7].uw[0]) = 0;
                    }
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
        L12b02c:
            r[5].ud[0] = sd(r[16].ud[0]) < 32 ? 1 : 0;
            if (r[5].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x12af60))
                return;
        }
        r[16] = {};
        goto L12b0bc;
        for (;;)
        {
        L12b044:
            r[3].ud[0] = sx((((((r[16].uw[0] << 3) + r[16].uw[0]) << 1) + r[16].uw[0]) << 2) + r[19].uw[0]);
            r[5].ud[0] = sx(r[3].uw[0] + 0x4);
            r[4].ud[0] = sx(DC_MEMBER(PadStatus, buttons, call.ram, r[3].uw[0] + 0x4));
            r[3].ud[0] = r[4].ud[0] & 0x1000;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = r[4].ud[0] & 0x4000;
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = sx(DC_MEMBER(PadStatus, buttons, call.ram, r[5].uw[0]));
                    r[3].ud[0] = r[4].ud[0] & sx(0xffffafff);
                    DC_MEMBER(PadStatus, buttons, call.ram, r[5].uw[0]) = r[3].uw[0];
                }
            }
            r[4].ud[0] = sx(DC_MEMBER(PadStatus, buttons, call.ram, r[5].uw[0]));
            r[3].ud[0] = r[4].ud[0] & 0x2000;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = r[4].ud[0] & 0x8000;
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 0xffffffffffff0000ull;
                    r[3].ud[0] = r[4].ud[0] & (r[3].ud[0] | 0x5fff);
                    DC_MEMBER(PadStatus, buttons, call.ram, r[5].uw[0]) = r[3].uw[0];
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L12b0bc:
            r[3].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x12b044))
                return;
        }
        DC_FIELD(CGamePad, keyLock2, call.ram, r[19].uw[0]) = 1;
        DC_FIELD(CGamePad, pads[1].buttons, call.ram, r[19].uw[0]) = 0;
        r[4].ud[0] = 0x80;
        DC_FIELD(CGamePad, pads[1].rightX, call.ram, r[19].uw[0]) = r[4].uw[0];
        DC_FIELD(CGamePad, pads[1].rightY, call.ram, r[19].uw[0]) = r[4].uw[0];
        DC_FIELD(CGamePad, pads[1].leftX, call.ram, r[19].uw[0]) = r[4].uw[0];
        DC_FIELD(CGamePad, pads[1].leftY, call.ram, r[19].uw[0]) = r[4].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CGamePad, keyLock2, call.ram, r[19].uw[0]));
        if (r[3].ud[0] != 0)
        {
            DC_FIELD(CGamePad, pads[1].buttons, call.ram, r[19].uw[0]) = 0;
            DC_FIELD(CGamePad, pads[1].rightX, call.ram, r[19].uw[0]) = r[4].uw[0];
            DC_FIELD(CGamePad, pads[1].rightY, call.ram, r[19].uw[0]) = r[4].uw[0];
            DC_FIELD(CGamePad, pads[1].leftX, call.ram, r[19].uw[0]) = r[4].uw[0];
            DC_FIELD(CGamePad, pads[1].leftY, call.ram, r[19].uw[0]) = r[4].uw[0];
        }
        r[3].ud[0] = 0 < sx(world().padRepeatCount) ? 1 : 0;
        r[3].ud[0] = (r[3].ud[0] ^ 0x1) & 0xff;
        world().padRepeatCount = r[3].uw[0];
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x12ad70, 0x12adb0, 0x12ade0, 0x12adec, 0x12ae1c, 0x12ae54, 0x12ae90, 0x12aed0, 0x12af0c, 0x12ae28,
               0x12af60, 0x12b044);

    // CGamePad::Init(): it calls sceGsSyncV, printf.
    DC_ROUTINE(0x12a610, "Init__8CGamePadFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12a63c: goto L12a63c;
        case 0x12a630: goto L12a630;
        case 0x12a6a8: goto L12a6a8;
        case 0x12a708: goto L12a708;
        case 0x12a66c: goto L12a66c;
        case 0x12a770: goto L12a770;
        case 0x12a784: goto L12a784;
        case 0x12a790: goto L12a790;
        case 0x12a79c: goto L12a79c;
        case 0x12a7a8: goto L12a7a8;
        case 0x12a7d8: goto L12a7d8;
        case 0x12a7ec: goto L12a7ec;
        case 0x12a7f8: goto L12a7f8;
        case 0x12a804: goto L12a804;
        case 0x12a810: goto L12a810;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        DC_FIELD(CGamePad, keyLock, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CGamePad, keyLock2, call.ram, r[4].uw[0]) = 0;
        r[2].ud[0] = 1;
        DC_FIELD(CGamePad, vibration, call.ram, r[4].uw[0]) = r[2].uw[0];
        for (;;)
        {
        L12a630:
            r[4] = {};
            if (call.callGuest(8, 0x112f00, 0x12a63c)) // sceGsSyncV
                return;
        L12a63c:
            if (r[2].ud[0] != 0)
                break;
            if (call.checkpoint(32, 0x12a630))
                return;
        }
        r[4] = {};
        DC_FIELD(CGamePad, word134, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CGamePad, word138, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CGamePad, word13C, call.ram, r[16].uw[0]) = 0;
        DC_FIELD(CGamePad, word140, call.ram, r[16].uw[0]) = 0;
        r[4] = {};
        goto L12a734;
        for (;;)
        {
        L12a66c:
            r[6].ud[0] = sx(((((r[4].uw[0] << 3) + r[4].uw[0]) << 1) + r[4].uw[0]) << 2);
            r[2].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
            DC_MEMBER(PadStatus, phase, call.ram, r[2].uw[0] + 0x18) = 0;
            DC_MEMBER(PadStatus, buttons, call.ram, r[2].uw[0] + 0x4) = 0;
            DC_MEMBER(PadStatus, rightY, call.ram, r[2].uw[0] + 0x10) = 0;
            DC_MEMBER(PadStatus, rightX, call.ram, r[2].uw[0] + 0x14) = 0;
            DC_MEMBER(PadStatus, leftY, call.ram, r[2].uw[0] + 0x8) = 0;
            DC_MEMBER(PadStatus, leftX, call.ram, r[2].uw[0] + 0xc) = 0;
            r[5] = {};
            goto L12a6c4;
            for (;;)
            {
            L12a6a8:
                r[3].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
                byte(call, (r[5].uw[0] + r[3].uw[0]) + 0x2c) = static_cast<uint8_t>(0);
                r[2].ud[0] = sx((r[4].uw[0] << 2) + r[3].uw[0]);
                DC_ELEMENT(PadStatus, motorTimers, call.ram, r[2].uw[0] + 0x38) = 0;
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L12a6c4:
                r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x12a6a8))
                    return;
            }
            DC_MEMBER(CGamePad, menuMode, call.ram, ((r[4].uw[0] << 2) + r[16].uw[0]) + 0x454) = 0;
            r[3].ud[0] = sx((r[4].uw[0] << 3) - r[4].uw[0]);
            r[5].ud[0] = sx(((r[3].uw[0] << 3) - r[3].uw[0]) << 3);
            r[2].ud[0] = sx(r[5].uw[0] + r[16].uw[0]);
            DC_MEMBER(AutoRepeat, mask, call.ram, r[2].uw[0] + 0x144) = 0;
            DC_MEMBER(AutoRepeat, repeating, call.ram, r[2].uw[0] + 0x148) = 0;
            r[3] = {};
            goto L12a724;
            for (;;)
            {
            L12a708:
                r[6].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[6].uw[0] + (r[5].uw[0] + r[16].uw[0]));
                DC_MEMBER(AutoRepeat, counts[0], call.ram, r[2].uw[0] + 0x14c) = 0;
                DC_MEMBER(AutoRepeat, intervals[0], call.ram, r[2].uw[0] + 0x24c) = 0;
                DC_MEMBER(AutoRepeat, delays[0], call.ram, r[2].uw[0] + 0x1cc) = 0;
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L12a724:
                r[2].ud[0] = sd(r[3].ud[0]) < 32 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x12a708))
                    return;
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L12a734:
            r[2].ud[0] = sd(r[4].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x12a66c))
                return;
        }
        r[4] = {};
        r[5] = {};
        r[2].ud[0] = 0x1c70000;
        r[6].ud[0] = 0x1c749c0;
        r[2].ud[0] = 1;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x298df0;
            if (call.callGuest(8, 0x104698, 0x12a770)) // printf
                return;
        L12a770:
        }
        else
        {
            r[4] = {};
            if (call.callGuest(8, 0x112f00, 0x12a784)) // sceGsSyncV
                return;
        L12a784:
            r[4] = {};
            if (call.callGuest(8, 0x112f00, 0x12a790)) // sceGsSyncV
                return;
        L12a790:
            r[4] = {};
            if (call.callGuest(8, 0x112f00, 0x12a79c)) // sceGsSyncV
                return;
        L12a79c:
            r[4] = {};
            if (call.callGuest(8, 0x112f00, 0x12a7a8)) // sceGsSyncV
                return;
        L12a7a8:
            r[4].ud[0] = 1;
            r[5] = {};
            r[2].ud[0] = 0x1c70000;
            r[6].ud[0] = 0x1c74dc0;
            r[2].ud[0] = 1;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x298df0;
                if (call.callGuest(8, 0x104698, 0x12a7d8)) // printf
                    return;
            L12a7d8:
                goto L12a810;
            }
            r[4] = {};
            if (call.callGuest(8, 0x112f00, 0x12a7ec)) // sceGsSyncV
                return;
        L12a7ec:
            r[4] = {};
            if (call.callGuest(8, 0x112f00, 0x12a7f8)) // sceGsSyncV
                return;
        L12a7f8:
            r[4] = {};
            if (call.callGuest(8, 0x112f00, 0x12a804)) // sceGsSyncV
                return;
        L12a804:
            r[4] = {};
            if (call.callGuest(8, 0x112f00, 0x12a810)) // sceGsSyncV
                return;
        }
    L12a810:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x12a610, 0x12a63c, 0x12a630, 0x12a6a8, 0x12a708, 0x12a66c, 0x12a770, 0x12a784, 0x12a790, 0x12a79c,
               0x12a7a8, 0x12a7d8, 0x12a7ec, 0x12a7f8, 0x12a804, 0x12a810);
    // It spins on sceGsSyncV until the pad is ready: the check runs it as the on mode does.
    DC_WAITS(0x12a610);

    // CGamePad::GetRX2(): it calls AxisCalibration.
    DC_ROUTINE(0x12b370, "GetRX2__8CGamePadFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12b384: goto L12b384;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(DC_FIELD(CGamePad, pads[1].rightX, call.ram, r[4].uw[0]));
        if (call.callGuest(8, 0x12b230, 0x12b384)) // AxisCalibration
            return;
    L12b384:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12b370, 0x12b384);

    // CGamePad::GetRY2(): it calls AxisCalibration.
    DC_ROUTINE(0x12b3a0, "GetRY2__8CGamePadFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12b3b4: goto L12b3b4;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(DC_FIELD(CGamePad, pads[1].rightY, call.ram, r[4].uw[0]));
        if (call.callGuest(8, 0x12b230, 0x12b3b4)) // AxisCalibration
            return;
    L12b3b4:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12b3a0, 0x12b3b4);

    // CGamePad::GetLX2(): it calls AxisCalibration.
    DC_ROUTINE(0x12b3d0, "GetLX2__8CGamePadFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12b3e4: goto L12b3e4;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(DC_FIELD(CGamePad, pads[1].leftX, call.ram, r[4].uw[0]));
        if (call.callGuest(8, 0x12b230, 0x12b3e4)) // AxisCalibration
            return;
    L12b3e4:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12b3d0, 0x12b3e4);

    // CGamePad::GetLY2(): it calls AxisCalibration.
    DC_ROUTINE(0x12b400, "GetLY2__8CGamePadFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12b414: goto L12b414;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(DC_FIELD(CGamePad, pads[1].leftY, call.ram, r[4].uw[0]));
        if (call.callGuest(8, 0x12b230, 0x12b414)) // AxisCalibration
            return;
    L12b414:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12b400, 0x12b414);

    // CGamePad::AllOn(): it calls CGamePad::GetRX, CGamePad::GetRY, CGamePad::GetLX, CGamePad::GetLY, CGamePad::GetRX2,
    // CGamePad::GetRY2, CGamePad::GetLX2, CGamePad::GetLY2.
    DC_ROUTINE(0x12b430, "AllOn__8CGamePadFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12b458: goto L12b458;
        case 0x12b468: goto L12b468;
        case 0x12b478: goto L12b478;
        case 0x12b488: goto L12b488;
        case 0x12b498: goto L12b498;
        case 0x12b4a8: goto L12b4a8;
        case 0x12b4b8: goto L12b4b8;
        case 0x12b4c8: goto L12b4c8;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CGamePad, pads[1].buttons, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(CGamePad, pads[0].buttons, call.ram, r[4].uw[0]));
        r[17].ud[0] = r[3].ud[0] | r[2].ud[0];
        if (call.callGuest(8, 0x12b2b0, 0x12b458)) // CGamePad::GetRX
            return;
    L12b458:
        r[17].ud[0] = r[17].ud[0] | r[2].ud[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x12b2e0, 0x12b468)) // CGamePad::GetRY
            return;
    L12b468:
        r[17].ud[0] = r[17].ud[0] | r[2].ud[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x12b310, 0x12b478)) // CGamePad::GetLX
            return;
    L12b478:
        r[17].ud[0] = r[2].ud[0] | r[17].ud[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x12b340, 0x12b488)) // CGamePad::GetLY
            return;
    L12b488:
        r[17].ud[0] = r[2].ud[0] | r[17].ud[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x12b370, 0x12b498)) // CGamePad::GetRX2
            return;
    L12b498:
        r[17].ud[0] = r[2].ud[0] | r[17].ud[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x12b3a0, 0x12b4a8)) // CGamePad::GetRY2
            return;
    L12b4a8:
        r[17].ud[0] = r[2].ud[0] | r[17].ud[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x12b3d0, 0x12b4b8)) // CGamePad::GetLX2
            return;
    L12b4b8:
        r[17].ud[0] = r[2].ud[0] | r[17].ud[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x12b400, 0x12b4c8)) // CGamePad::GetLY2
            return;
    L12b4c8:
        r[2].ud[0] = r[2].ud[0] | r[17].ud[0];
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x12b430, 0x12b458, 0x12b468, 0x12b478, 0x12b488, 0x12b498, 0x12b4a8, 0x12b4b8, 0x12b4c8);

    // CGamePad::CancelAutoRepeat(int): a leaf (no calls).
    DC_ROUTINE(0x12b4f0, "CancelAutoRepeat__8CGamePadFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x12b504: goto L12b504;
        default: break;
        }
        r[6].ud[0] = 1;
        r[7].ud[0] = sx(r[4].uw[0] + 0x144);
        r[4] = {};
        goto L12b548;
        for (;;)
        {
        L12b504:
            r[3].ud[0] = r[5].ud[0] & r[6].ud[0];
            if (r[3].ud[0] != 0)
            {
                r[8].ud[0] = ~(r[6].ud[0] | 0);
                r[3].ud[0] = sx(DC_MEMBER(CGamePad, repeats[0].mask, call.ram, r[7].uw[0])) & r[8].ud[0];
                DC_MEMBER(CGamePad, repeats[0].mask, call.ram, r[7].uw[0]) = r[3].uw[0];
                r[3].ud[0] = sx(DC_MEMBER(CGamePad, repeats[0].repeating, call.ram, r[7].uw[0] + 0x4)) & r[8].ud[0];
                DC_MEMBER(CGamePad, repeats[0].repeating, call.ram, r[7].uw[0] + 0x4) = r[3].uw[0];
                r[3].ud[0] = sx((r[4].uw[0] << 2) + r[7].uw[0]);
                word(call, r[3].uw[0] + 0x8) = 0;
                word(call, r[3].uw[0] + 0x88) = 0;
                word(call, r[3].uw[0] + 0x108) = 0;
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            r[6].ud[0] = sx(r[6].uw[0] << 1);
        L12b548:
            r[3].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x12b504))
                return;
        }
        return;
    }
    DC_RESUMES(0x12b4f0, 0x12b504);

    // CGamePad::SetAutoRepeat(int, int, int): a leaf (no calls).
    DC_ROUTINE(0x12b560, "SetAutoRepeat__8CGamePadFiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x12b574: goto L12b574;
        default: break;
        }
        r[9].ud[0] = 1;
        r[10].ud[0] = sx(r[4].uw[0] + 0x144);
        r[8] = {};
        goto L12b5c4;
        for (;;)
        {
        L12b574:
            r[4].ud[0] = sx(DC_MEMBER(CGamePad, repeats[0].mask, call.ram, r[10].uw[0]));
            r[3].ud[0] = r[4].ud[0] & r[9].ud[0];
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = r[5].ud[0] & r[9].ud[0];
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = r[4].ud[0] | r[9].ud[0];
                    DC_MEMBER(CGamePad, repeats[0].mask, call.ram, r[10].uw[0]) = r[3].uw[0];
                    r[4].ud[0] = ~(r[9].ud[0] | 0);
                    r[3].ud[0] = sx(DC_MEMBER(CGamePad, repeats[0].repeating, call.ram, r[10].uw[0] + 0x4)) & r[4].ud[0];
                    DC_MEMBER(CGamePad, repeats[0].repeating, call.ram, r[10].uw[0] + 0x4) = r[3].uw[0];
                    r[3].ud[0] = sx((r[8].uw[0] << 2) + r[10].uw[0]);
                    word(call, r[3].uw[0] + 0x8) = 0;
                    word(call, r[3].uw[0] + 0x88) = r[6].uw[0];
                    word(call, r[3].uw[0] + 0x108) = r[7].uw[0];
                }
            }
            r[8].ud[0] = sx(r[8].uw[0] + 0x1);
            r[9].ud[0] = sx(r[9].uw[0] << 1);
        L12b5c4:
            r[3].ud[0] = sd(r[8].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x12b574))
                return;
        }
        return;
    }
    DC_RESUMES(0x12b560, 0x12b574);

    // CGamePad::KeyLock(int): a leaf (no calls).
    DC_ROUTINE(0x12b5e0, "KeyLock__8CGamePadFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CGamePad, keyLock, call.ram, r[4].uw[0]) = r[5].uw[0];
        return;
    }

    // CGamePad::KeyLock2(int): a leaf (no calls).
    DC_ROUTINE(0x12b5f0, "KeyLock2__8CGamePadFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CGamePad, keyLock2, call.ram, r[4].uw[0]) = r[5].uw[0];
        return;
    }

    // CGamePad::GetPadOn(): a leaf (no calls).
    DC_ROUTINE(0x12b600, "GetPadOn__8CGamePadFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CGamePad, keyLock, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(DC_FIELD(CGamePad, pads[0].buttons, call.ram, r[4].uw[0]));
        }
        return;
    }

    // CGamePad::GetPadDown(): a leaf (no calls).
    DC_ROUTINE(0x12b630, "GetPadDown__8CGamePadFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CGamePad, keyLock, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = ~(sx(DC_FIELD(CGamePad, padsBefore[0].buttons, call.ram, r[4].uw[0])) | 0);
            r[2].ud[0] = sx(DC_FIELD(CGamePad, pads[0].buttons, call.ram, r[4].uw[0])) & r[3].ud[0];
        }
        return;
    }

    // CGamePad::GetPadUp(): a leaf (no calls).
    DC_ROUTINE(0x12b660, "GetPadUp__8CGamePadFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CGamePad, keyLock, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = ~(sx(DC_FIELD(CGamePad, pads[0].buttons, call.ram, r[4].uw[0])) | 0);
            r[2].ud[0] = r[3].ud[0] & sx(DC_FIELD(CGamePad, padsBefore[0].buttons, call.ram, r[4].uw[0]));
        }
        return;
    }

    // CGamePad::GetLXf2(): it calls CGamePad::GetLX2.
    DC_ROUTINE(0x12b790, "GetLXf2__8CGamePadFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12b7a0: goto L12b7a0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x12b3d0, 0x12b7a0)) // CGamePad::GetLX2
            return;
    L12b7a0:
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[2].ud[0] = 0x43000000;
        f[0] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12b790, 0x12b7a0);

    // CGamePad::GetLYf2(): it calls CGamePad::GetLY2.
    DC_ROUTINE(0x12b7d0, "GetLYf2__8CGamePadFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12b7e0: goto L12b7e0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x12b400, 0x12b7e0)) // CGamePad::GetLY2
            return;
    L12b7e0:
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[2].ud[0] = 0x43000000;
        f[0] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12b7d0, 0x12b7e0);

    // CGamePad::AutoRepeatOff(): it calls CGamePad::CancelAutoRepeat.
    DC_ROUTINE(0x12b8f0, "AutoRepeatOff__8CGamePadFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12b904: goto L12b904;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x12b4f0, 0x12b904)) // CGamePad::CancelAutoRepeat
            return;
    L12b904:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12b8f0, 0x12b904);

    // CGamePad::MenuModeOn(int): a leaf (no calls).
    DC_ROUTINE(0x12b920, "MenuModeOn__8CGamePadFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CGamePad, menuMode, call.ram, r[4].uw[0]) = r[5].uw[0];
        return;
    }

    // CGamePad::MenuModeOff(): a leaf (no calls).
    DC_ROUTINE(0x12b930, "MenuModeOff__8CGamePadFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CGamePad, menuMode, call.ram, r[4].uw[0]) = 0;
        return;
    }

    // CGamePad::SetVibration(int, int, int): a leaf (no calls).
    DC_ROUTINE(0x12b940, "SetVibration__8CGamePadFiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(DC_FIELD(CGamePad, vibration, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            if (sd(r[5].ud[0]) < 0)
                goto L12b974;
            r[1].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto L12b974;
            if (sd(r[7].ud[0]) < 0)
                goto L12b974;
            r[1].ud[0] = sd(r[7].ud[0]) < 1201 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
            L12b974:
                goto L12b99c;
            }
            r[3].ud[0] = sx((r[5].uw[0] << 2) + r[4].uw[0]);
            word(call, r[3].uw[0] + 0x38) = r[7].uw[0];
            if (r[5].ud[0] == 0)
            {
                r[6].ud[0] = 0 < r[6].ud[0] ? 1 : 0;
            }
            r[3].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
            byte(call, r[3].uw[0] + 0x2c) = static_cast<uint8_t>(r[6].uw[0]);
        }
    L12b99c:
        return;
    }

    // CGamePad::StopVibration(): it calls CGamePad::SetVibration, CGamePad::Step.
    DC_ROUTINE(0x12b9c0, "StopVibration__8CGamePadFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12b9e4: goto L12b9e4;
        case 0x12b9fc: goto L12b9fc;
        case 0x12ba08: goto L12ba08;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[5] = {};
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x12b940, 0x12b9e4)) // CGamePad::SetVibration
            return;
    L12b9e4:
        r[4] = r[16];
        r[5].ud[0] = 1;
        r[6] = {};
        r[7] = {};
        if (call.callGuest(8, 0x12b940, 0x12b9fc)) // CGamePad::SetVibration
            return;
    L12b9fc:
        r[4] = r[16];
        if (call.callGuest(8, 0x12b140, 0x12ba08)) // CGamePad::Step
            return;
    L12ba08:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x12b9c0, 0x12b9e4, 0x12b9fc, 0x12ba08);

    // CSpriteTable::AddTable(int, int, MG_SPRITE *, int, int): it calls CSpriteTable::GetNext.
    DC_ROUTINE(0x12be90, "AddTable__12CSpriteTableFiiP9MG_SPRITEii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12bfc8: goto L12bfc8;
        default: break;
        }
        call.open(0x30, saves);
        if (sd(r[8].ud[0]) < 0)
        {
            r[8] = {};
        }
        r[10].ud[0] = sx(DC_FIELD(CSpriteTable, count, call.ram, r[4].uw[0]));
        r[3].ud[0] = sd(r[8].ud[0]) < sd(r[10].ud[0]) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[8].ud[0] = sx(r[10].uw[0] - 0x1);
        }
        r[3].ud[0] = sx((r[8].uw[0] << 2) + r[4].uw[0]);
        r[17].ud[0] = sx(r[3].uw[0] + 0x4c);
        r[16].ud[0] = sx(DC_ELEMENT(CSpriteTable, tails, call.ram, r[3].uw[0] + 0x4c));
        if (r[16].ud[0] != 0)
        {
            DC_FIELD(SpriteTableEntry, tex0, call.ram, r[16].uw[0]) = DC_FIELD(MgSprite, tex0, call.ram, r[7].uw[0]);
            DC_FIELD(SpriteTableEntry, x, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[5].uw[0]);
            DC_FIELD(SpriteTableEntry, y, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_FIELD(MgSprite, width, call.ram, r[7].uw[0]))));
            DC_FIELD(SpriteTableEntry, width, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_FIELD(MgSprite, height, call.ram, r[7].uw[0]))));
            DC_FIELD(SpriteTableEntry, height, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_FIELD(MgSprite, u, call.ram, r[7].uw[0]))));
            DC_FIELD(SpriteTableEntry, u, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_FIELD(MgSprite, v, call.ram, r[7].uw[0]))));
            DC_FIELD(SpriteTableEntry, v, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_FIELD(MgSprite, width, call.ram, r[7].uw[0]))));
            DC_FIELD(SpriteTableEntry, texWidth, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_FIELD(MgSprite, height, call.ram, r[7].uw[0]))));
            DC_FIELD(SpriteTableEntry, texHeight, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = DC_FIELD(MgSprite, red, call.ram, r[7].uw[0]);
            DC_FIELD(SpriteTableEntry, red, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = DC_FIELD(MgSprite, green, call.ram, r[7].uw[0]);
            DC_FIELD(SpriteTableEntry, green, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = DC_FIELD(MgSprite, blue, call.ram, r[7].uw[0]);
            DC_FIELD(SpriteTableEntry, blue, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = DC_FIELD(MgSprite, alpha, call.ram, r[7].uw[0]);
            DC_FIELD(SpriteTableEntry, alpha, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = r[9].ud[0] & 0x1;
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, width, call.ram, r[16].uw[0])));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, x, call.ram, r[16].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                DC_FIELD(SpriteTableEntry, x, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = r[9].ud[0] & 0x2;
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, height, call.ram, r[16].uw[0])));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, y, call.ram, r[16].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                DC_FIELD(SpriteTableEntry, y, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = r[9].ud[0] & 0x4;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, width, call.ram, r[16].uw[0])));
                r[3].ud[0] = static_cast<uint64_t>(sd(sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1)) << 48) >> 48);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, x, call.ram, r[16].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                DC_FIELD(SpriteTableEntry, x, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = r[9].ud[0] & 0x8;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, height, call.ram, r[16].uw[0])));
                r[3].ud[0] = static_cast<uint64_t>(sd(sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1)) << 48) >> 48);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, y, call.ram, r[16].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                DC_FIELD(SpriteTableEntry, y, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            if (call.callGuest(8, 0x12c0c0, 0x12bfc8)) // CSpriteTable::GetNext
                return;
        L12bfc8:
            DC_FIELD(SpriteTableEntry, next, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(SpriteTableEntry, next, call.ram, r[16].uw[0]));
            DC_ELEMENT(CSpriteTable, tails, call.ram, r[17].uw[0]) = r[3].uw[0];
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x12be90, 0x12bfc8);

    // CSpriteTable::AddTable(int, int, sceGsTex0 *, RECT *, int, int): it calls CSpriteTable::AddTable.
    DC_ROUTINE(0x12bff0, "AddTable__12CSpriteTableFiiP9sceGsTex0P4RECTii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12c050: goto L12c050;
        default: break;
        }
        call.open(0x40, saves);
        r[3].ud[0] = sx(call.sp() + 0x10);
        DC_FIELD(MgSprite, tex0, call.ram, r[3].uw[0]) = DC_FIELD(GsTex0Reg, value, call.ram, r[7].uw[0]);
        r[2].ud[0] = sx(call.sp() + 0x18);
        f[3] = DC_FIELD(ScreenRect, x, call.ram, r[8].uw[0]);
        f[2] = DC_FIELD(ScreenRect, y, call.ram, r[8].uw[0]);
        f[1] = DC_FIELD(ScreenRect, width, call.ram, r[8].uw[0]);
        f[0] = DC_FIELD(ScreenRect, height, call.ram, r[8].uw[0]);
        DC_MEMBER(MgSprite, u, call.ram, r[2].uw[0]) = f[3];
        DC_MEMBER(MgSprite, v, call.ram, r[2].uw[0] + 0x4) = f[2];
        DC_MEMBER(MgSprite, width, call.ram, r[2].uw[0] + 0x8) = f[1];
        DC_MEMBER(MgSprite, height, call.ram, r[2].uw[0] + 0xc) = f[0];
        r[2].ud[0] = 0x80;
        DC_MEMBER(MgSprite, red, call.ram, call.sp() + 0x28) = static_cast<uint8_t>(r[2].uw[0]);
        DC_MEMBER(MgSprite, green, call.ram, call.sp() + 0x29) = static_cast<uint8_t>(r[2].uw[0]);
        DC_MEMBER(MgSprite, blue, call.ram, call.sp() + 0x2a) = static_cast<uint8_t>(r[2].uw[0]);
        DC_MEMBER(MgSprite, alpha, call.ram, call.sp() + 0x2b) = static_cast<uint8_t>(r[2].uw[0]);
        r[7] = r[3];
        r[8] = r[9];
        r[9] = r[10];
        if (call.callGuest(8, 0x12be90, 0x12c050)) // CSpriteTable::AddTable
            return;
    L12c050:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x12bff0, 0x12c050);

    // CSpriteTable::Initialize(SPRITE_TABLE *, int, int): it calls CSpriteTable::ClearPointer.
    DC_ROUTINE(0x12c060, "Initialize__12CSpriteTableFP12SPRITE_TABLEii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12c0a8: goto L12c0a8;
        default: break;
        }
        call.open(0x10, saves);
        DC_FIELD(CSpriteTable, count, call.ram, r[4].uw[0]) = r[7].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CSpriteTable, count, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < 17 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x10;
            DC_FIELD(CSpriteTable, count, call.ram, r[4].uw[0]) = r[2].uw[0];
        }
        DC_FIELD(CSpriteTable, entries, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CSpriteTable, entryCount, call.ram, r[4].uw[0]) = r[6].uw[0];
        r[2].ud[0] = sx(r[5].uw[0] + (((r[6].uw[0] << 3) - r[6].uw[0]) << 3));
        DC_FIELD(CSpriteTable, entriesEnd, call.ram, r[4].uw[0]) = r[2].uw[0];
        if (call.callGuest(8, 0x12c0f0, 0x12c0a8)) // CSpriteTable::ClearPointer
            return;
    L12c0a8:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12c060, 0x12c0a8);

    // CSpriteTable::GetNext(): a leaf (no calls).
    DC_ROUTINE(0x12c0c0, "GetNext__12CSpriteTableFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        r[5].ud[0] = sx(DC_FIELD(CSpriteTable, nextFree, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(DC_FIELD(CSpriteTable, entriesEnd, call.ram, r[4].uw[0]));
        r[1].ud[0] = r[5].ud[0] < r[3].ud[0] ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = r[5];
            r[3].ud[0] = sx(r[5].uw[0] + 0x38);
            DC_FIELD(CSpriteTable, nextFree, call.ram, r[4].uw[0]) = r[3].uw[0];
        }
        return;
    }

    // CSpriteTable::ClearPointer(): it calls CSpriteTable::GetNext.
    DC_ROUTINE(0x12c0f0, "ClearPointer__12CSpriteTableFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12c124: goto L12c124;
        case 0x12c118: goto L12c118;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CSpriteTable, entries, call.ram, r[4].uw[0]));
        DC_FIELD(CSpriteTable, nextFree, call.ram, r[4].uw[0]) = r[3].uw[0];
        r[17] = {};
        goto L12c144;
        for (;;)
        {
        L12c118:
            r[4] = r[16];
            if (call.callGuest(8, 0x12c0c0, 0x12c124)) // CSpriteTable::GetNext
                return;
        L12c124:
            r[4].ud[0] = sx((r[17].uw[0] << 2) + r[16].uw[0]);
            DC_ELEMENT(CSpriteTable, heads, call.ram, r[4].uw[0] + 0xc) = r[2].uw[0];
            word(call, DC_ELEMENT(CSpriteTable, heads, call.ram, r[4].uw[0] + 0xc) + 0x30) = 0;
            r[3].ud[0] = sx(DC_ELEMENT(CSpriteTable, heads, call.ram, r[4].uw[0] + 0xc));
            DC_ELEMENT(CSpriteTable, tails, call.ram, r[4].uw[0] + 0x4c) = r[3].uw[0];
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L12c144:
            r[3].ud[0] = sd(r[17].ud[0]) < sd(sx(DC_FIELD(CSpriteTable, count, call.ram, r[16].uw[0]))) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x12c118))
                return;
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x12c0f0, 0x12c124, 0x12c118);

    // MGGetVSyncCount(): a leaf (no calls).
    DC_ROUTINE(0x12c210, "MGGetVSyncCount__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(world().vcount);
        return;
    }

    // MGInit(): it calls fptosi, sceVu0CopyVector, sceVu0UnitMatrix.
    DC_ROUTINE(0x12c220, "MGInit__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x12c31c: goto L12c31c;
        case 0x12c3ac: goto L12c3ac;
        case 0x12c3c8: goto L12c3c8;
        case 0x12c3e4: goto L12c3e4;
        case 0x12c400: goto L12c400;
        case 0x12c414: goto L12c414;
        case 0x12c428: goto L12c428;
        case 0x12c43c: goto L12c43c;
        case 0x12c450: goto L12c450;
        case 0x12c654: goto L12c654;
        case 0x12c66c: goto L12c66c;
        case 0x12c690: goto L12c690;
        case 0x12c6a0: goto L12c6a0;
        case 0x12c6c8: goto L12c6c8;
        case 0x12c6d8: goto L12c6d8;
        default: break;
        }
        call.open(0x20, saves);
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        gpWord(call, -0x7440) = 0;
        world().mgWaitVSync = 0;
        r[2].ud[0] = 0x1c80000;
        r[2].ud[0] = 0x1c7a780;
        r[4].ud[0] = 1;
        r[2].ud[0] = 0x10000000;
        r[2].ud[0] = r[2].ud[0] | 0x9000;
        gpWord(call, -0x7438) = r[2].uw[0];
        r[4].ud[0] = 2;
        r[2].ud[0] = 0x10000000;
        r[2].ud[0] = r[2].ud[0] | 0xa000;
        world().dmaCh2 = r[2].uw[0];
        r[4].ud[0] = 8;
        r[2].ud[0] = 0x10000000;
        r[2].ud[0] = r[2].ud[0] | 0xd000;
        world().dmaCh8 = r[2].uw[0];
        r[5].ud[0] = sx(gpWord(call, -0x7438));
        r[4].ud[0] = 0;
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffffbf)) | r[3].ud[0];
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        sq(call.ram, r[2].uw[0], &r[0]); // the zero register
        r[1].ud[0] = 0x1c70000;
        r[4].ud[0] = giftagAD(call.ram).eopByte;
        r[3].ud[0] = 0 + 0x80;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffff7f)) | r[3].ud[0];
        r[1].ud[0] = 0x1c70000;
        giftagAD(call.ram).eopByte = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        r[4].ud[0] = giftagAD(call.ram).nregByte;
        r[3].ud[0] = 0 + 0x10;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffff0f)) | r[3].ud[0];
        r[1].ud[0] = 0x1c70000;
        giftagAD(call.ram).nregByte = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        r[4].ud[0] = giftagAD(call.ram).regsByte;
        r[3].ud[0] = 0 + 0xe;
        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffff0)) | r[3].ud[0];
        r[1].ud[0] = 0x1c70000;
        giftagAD(call.ram).regsByte = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = {};
        r[5].ud[0] = 1;
        r[6].ud[0] = 2;
        r[7] = r[5];
        if (call.callGuest(8, 0x1122b0, 0x12c31c))
            return;
    L12c31c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c752d0;
        r[5] = {};
        r[6].ud[0] = 0x280;
        r[7].ud[0] = 0xe0;
        r[8].ud[0] = 2;
        r[9].ud[0] = 0x31;
        r[10] = {};
        r[1].ud[0] = 0x1c70000;
        mgWindowRect(call.ram).x = 0;
        r[1].ud[0] = 0x1c70000;
        mgWindowRect(call.ram).y = 0;
        r[1].ud[0] = 0x1c70000;
        mgWindowRect(call.ram).width = 0x280u;
        r[1].ud[0] = 0x1c70000;
        mgWindowRect(call.ram).height = 0xe0u;
        r[1].ud[0] = 0x1c70000;
        mgBackColor(call.ram).red = 0;
        r[1].ud[0] = 0x1c70000;
        mgBackColor(call.ram).green = 0;
        r[1].ud[0] = 0x1c70000;
        mgBackColor(call.ram).blue = 0;
        r[1].ud[0] = 0x1c70000;
        mgBackColor(call.ram).alpha = 0x43000000u;
        r[2].ud[0] = 1;
        world().mgClearBackFlag = r[2].uw[0];
        r[1].ud[0] = 0x1c70000;
        f[20] = mgBackColor(call.ram).red;
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x12c3ac)) // fptosi
            return;
    L12c3ac:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearR0 = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[21] = mgBackColor(call.ram).green;
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x12c3c8)) // fptosi
            return;
    L12c3c8:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearG0 = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[22] = mgBackColor(call.ram).blue;
        f[12] = f[22];
        if (call.callGuest(8, 0x1110b0, 0x12c3e4)) // fptosi
            return;
    L12c3e4:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearB0 = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[23] = mgBackColor(call.ram).alpha;
        f[12] = f[23];
        if (call.callGuest(8, 0x1110b0, 0x12c400)) // fptosi
            return;
    L12c400:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearA0 = static_cast<uint8_t>(r[2].uw[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x12c414)) // fptosi
            return;
    L12c414:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearR1 = static_cast<uint8_t>(r[2].uw[0]);
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x12c428)) // fptosi
            return;
    L12c428:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearG1 = static_cast<uint8_t>(r[2].uw[0]);
        f[12] = f[22];
        if (call.callGuest(8, 0x1110b0, 0x12c43c)) // fptosi
            return;
    L12c43c:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearB1 = static_cast<uint8_t>(r[2].uw[0]);
        f[12] = f[23];
        if (call.callGuest(8, 0x1110b0, 0x12c450)) // fptosi
            return;
    L12c450:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearA1 = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = byte(call, call.gpRelative(-0x7420));
        r[5].ud[0] = 0 + 0x1;
        r[4].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = (r[2].ud[0] & r[4].ud[0]) | r[5].ud[0];
        byte(call, call.gpRelative(-0x7420)) = static_cast<uint8_t>(r[2].uw[0]);
        r[6].ud[0] = byte(call, call.gpRelative(-0x7420));
        r[2].ud[0] = 0 & 0x7;
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = (r[6].ud[0] & sx(0xffffffe3)) | r[3].ud[0];
        byte(call, call.gpRelative(-0x7420)) = static_cast<uint8_t>(r[2].uw[0]);
        r[6].ud[0] = byte(call, call.gpRelative(-0x7420));
        r[3].ud[0] = 0 + 0x20;
        r[2].ud[0] = (r[6].ud[0] & sx(0xffffffdf)) | r[3].ud[0];
        byte(call, call.gpRelative(-0x7420)) = static_cast<uint8_t>(r[2].uw[0]);
        r[6].ud[0] = half(call, call.gpRelative(-0x7420));
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = (r[6].ud[0] & sx(0xfffffe3f)) | r[3].ud[0];
        half(call, call.gpRelative(-0x7420)) = static_cast<uint16_t>(r[2].uw[0]);
        r[7].ud[0] = byte(call, call.gpRelative(-0x741f));
        r[6].ud[0] = 0 + 0x2;
        r[2].ud[0] = (r[7].ud[0] & sx(0xfffffffd)) | r[6].ud[0];
        byte(call, call.gpRelative(-0x741f)) = static_cast<uint8_t>(r[2].uw[0]);
        r[8].ud[0] = byte(call, call.gpRelative(-0x741e));
        r[2].ud[0] = 0 & 0x3;
        r[6].ud[0] = (r[8].ud[0] & sx(0xffffffe7)) | sx(r[2].uw[0] << 3);
        byte(call, call.gpRelative(-0x741e)) = static_cast<uint8_t>(r[6].uw[0]);
        r[8].ud[0] = half(call, call.gpRelative(-0x741c));
        r[7].ud[0] = 0 & 0xfff;
        r[6].ud[0] = (r[8].ud[0] & sx(0xfffff000)) | r[7].ud[0];
        half(call, call.gpRelative(-0x741c)) = static_cast<uint16_t>(r[6].uw[0]);
        r[6].ud[0] = 0x1c70000;
        r[6].ud[0] = 0x1c753a0;
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x12c510)) // the port's native site
            r[6].ud[0] = dword(call, r[6].uw[0]);
        dword(call, call.gpRelative(-0x7418)) = r[6].ud[0];
        r[6].ud[0] = byte(call, call.gpRelative(-0x7418));
        r[4].ud[0] = (r[6].ud[0] & r[4].ud[0]) | r[5].ud[0];
        byte(call, call.gpRelative(-0x7418)) = static_cast<uint8_t>(r[4].uw[0]);
        r[6].ud[0] = byte(call, call.gpRelative(-0x7418));
        r[5].ud[0] = 0 + 0xa;
        r[4].ud[0] = (r[6].ud[0] & sx(0xfffffff1)) | r[5].ud[0];
        byte(call, call.gpRelative(-0x7418)) = static_cast<uint8_t>(r[4].uw[0]);
        r[6].ud[0] = half(call, call.gpRelative(-0x7418));
        r[4].ud[0] = 0 & 0xff;
        r[5].ud[0] = sx(r[4].uw[0] << 4);
        r[4].ud[0] = (r[6].ud[0] & sx(0xfffff00f)) | r[5].ud[0];
        half(call, call.gpRelative(-0x7418)) = static_cast<uint16_t>(r[4].uw[0]);
        r[4].ud[0] = byte(call, call.gpRelative(-0x7417));
        r[7].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = sx(0xffffffcf);
        r[4].ud[0] = (r[4].ud[0] & r[6].ud[0]) | r[7].ud[0];
        byte(call, call.gpRelative(-0x7417)) = static_cast<uint8_t>(r[4].uw[0]);
        r[4].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75340;
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x12c57c)) // the port's native site
            r[4].ud[0] = dword(call, r[4].uw[0]);
        dword(call, call.gpRelative(-0x7410)) = r[4].ud[0];
        r[5].ud[0] = byte(call, call.gpRelative(-0x7408));
        r[2].ud[0] = (r[5].ud[0] & sx(0xfffffffc)) | r[2].ud[0];
        byte(call, call.gpRelative(-0x7408)) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.gpRelative(-0x7408));
        r[4].ud[0] = 0 + 0x4;
        r[2].ud[0] = (r[5].ud[0] & sx(0xfffffff3)) | r[4].ud[0];
        byte(call, call.gpRelative(-0x7408)) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = byte(call, call.gpRelative(-0x7408));
        r[2].ud[0] = (r[2].ud[0] & r[6].ud[0]) | r[7].ud[0];
        byte(call, call.gpRelative(-0x7408)) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.gpRelative(-0x7408));
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffff3f)) | r[3].ud[0];
        byte(call, call.gpRelative(-0x7408)) = static_cast<uint8_t>(r[2].uw[0]);
        byte(call, call.gpRelative(-0x7404)) = static_cast<uint8_t>(0);
        byte(call, call.gpRelative(-0x7400)) = static_cast<uint8_t>(0);
        byte(call, call.gpRelative(-0x73fc)) = static_cast<uint8_t>(0);
        r[4].ud[0] = byte(call, call.gpRelative(-0x73ff));
        r[3].ud[0] = 0 + 0x80;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffff7f)) | r[3].ud[0];
        byte(call, call.gpRelative(-0x73ff)) = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c80000;
        mgZeroVector(call.ram).x = 0;
        r[1].ud[0] = 0x1c80000;
        mgZeroVector(call.ram).y = 0;
        r[1].ud[0] = 0x1c80000;
        mgZeroVector(call.ram).z = 0;
        r[1].ud[0] = 0x1c80000;
        mgZeroVector(call.ram).w = 0;
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1c80000;
        mgUnitVector(call.ram).x = r[2].uw[0];
        r[1].ud[0] = 0x1c80000;
        mgUnitVector(call.ram).y = r[2].uw[0];
        r[1].ud[0] = 0x1c80000;
        mgUnitVector(call.ram).z = r[2].uw[0];
        r[1].ud[0] = 0x1c80000;
        mgUnitVector(call.ram).w = r[2].uw[0];
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = 0x1c7a6f0;
        r[2].ud[0] = 0x1c80000;
        r[5].ud[0] = 0x1c7a6c0;
        if (call.callGuest(8, 0x121830, 0x12c654)) // sceVu0CopyVector
            return;
    L12c654:
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = 0x1c7a6e0;
        r[2].ud[0] = 0x1c80000;
        r[5].ud[0] = 0x1c7a6d0;
        if (call.callGuest(8, 0x121830, 0x12c66c)) // sceVu0CopyVector
            return;
    L12c66c:
        r[1].ud[0] = 0x1c80000;
        mgZeroVector2(call.ram).w = 0x3f800000;
        r[1].ud[0] = 0x1c80000;
        mgUnitVector2(call.ram).w = 0;
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = 0x1c7a700;
        if (call.callGuest(8, 0x1218a8, 0x12c690)) // sceVu0UnitMatrix
            return;
    L12c690:
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = 0x1c7a740;
        if (call.callGuest(8, 0x1218a8, 0x12c6a0)) // sceVu0UnitMatrix
            return;
    L12c6a0:
        r[1].ud[0] = 0x1c80000;
        mgZeroMatrix(call.ram).m00 = 0;
        r[1].ud[0] = 0x1c80000;
        mgZeroMatrix(call.ram).m11 = 0;
        r[1].ud[0] = 0x1c80000;
        mgZeroMatrix(call.ram).m22 = 0;
        r[1].ud[0] = 0x1c80000;
        mgZeroMatrix(call.ram).m33 = 0;
        if (call.callGuest(8, 0x123db0, 0x12c6c8))
            return;
    L12c6c8:
        r[2].ud[0] = 0x130000;
        r[4].ud[0] = 0x12c170;
        if (call.callGuest(8, 0x113de8, 0x12c6d8))
            return;
    L12c6d8:
        world().vsyncCallback = 0;
        world().vcount = 0;
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x12c220, 0x12c31c, 0x12c3ac, 0x12c3c8, 0x12c3e4, 0x12c400, 0x12c414, 0x12c428, 0x12c43c, 0x12c450,
               0x12c654, 0x12c66c, 0x12c690, 0x12c6a0, 0x12c6c8, 0x12c6d8);

    // MGInitVSyncCallBack(void (*)() *): a leaf (no calls). It spins while the VSync callback runs (gp - 0x73e4), then
    // sets the callback; its spin's checkpoint is its own entry (a thread let go there comes back as a new call).
    // It waits: DC_WAITS.
    DC_ROUTINE(0x12c700, "MGInitVSyncCallBack__FPFi_i", leaf, v0)
    {
        auto &r = call.ctx->r;
        for (;;)
        {
            r[3].ud[0] = sx(world().vsyncCallbackActive);
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x12c700))
                return;
        }
        world().vsyncCallback = r[4].uw[0];
        return;
    }
    DC_WAITS(0x12c700);

    // VSyncCallBack(int): the vblank interrupt's handler (MGInit's AddIntcHandler). Inside it (gp - 0x73e4 set), the
    // field from the GS CSR (0x12001000, which the port answers natively at its native site) to gp - 0x7428, the
    // game's callback (gp - 0x73e8, MGInitVSyncCallBack's) called, the vblank count (gp - 0x73f0) up; interrupts
    // enabled again (ei, as the original). It calls iFlushCache. An interrupt handler that enables interrupts: the
    // check cannot run it twice (the main loop then waits for ever), so it runs as in the on mode: DC_WAITS.
    DC_ROUTINE(0x12c170, "VSyncCallBack__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12c18c: goto L12c18c;
        case 0x12c1d0: goto L12c1d0;
        case 0x12c1f4: goto L12c1f4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4] = {};
        if (call.callGuest(8, 0x1145d0, 0x12c18c)) // iFlushCache
            return;
    L12c18c:
        world().vsyncCallbackActive = 1;
        r[2].ud[0] = 0x12000000;
        r[2].ud[0] = r[2].ud[0] | 0x1000;
        if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x12c19c)) // the port's native site (the GS CSR)
            r[2].ud[0] = dword(call, r[2].uw[0]);
        r[2].ud[0] = 0 < (r[2].ud[0] & 0x1) ? 1 : 0;
        r[2].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
        gpWord(call, -0x7428) = r[2].uw[0];
        r[2].ud[0] = sx(world().vsyncCallback);
        if (r[2].ud[0] != 0)
        {
            r[4] = r[16];
            if (call.callGuest(8, r[2].uw[0], 0x12c1d0))
                return;
        }
    L12c1d0:
        r[2].ud[0] = sx(world().vcount + 0x1);
        world().vcount = r[2].uw[0];
        world().vsyncCallbackActive = 0;
        /* no caches, no pipeline to drain */
        call.ctx->pc = 0x12c1e4; bozo_set_interrupts(call.ram, call.ctx, call.rt, true);
        r[4] = {};
        if (call.callGuest(8, 0x1145d0, 0x12c1f4)) // iFlushCache
            return;
    L12c1f4:
        r[2] = {};
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x12c170, 0x12c18c, 0x12c1d0, 0x12c1f4);
    DC_WAITS(0x12c170);

    // read_pad(PAD_STATUS *, int, int): it calls scePadGetState, scePadInfoMode, scePadSetMainMode, scePadInfoAct,
    // scePadSetActAlign, pad_button_read.
    DC_ROUTINE(0x12a900, "read_pad__FP10PAD_STATUSii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12a95c: goto L12a95c;
        case 0x12a9f8: goto L12a9f8;
        case 0x12aa1c: goto L12aa1c;
        case 0x12ab40: goto L12ab40;
        case 0x12ab7c: goto L12ab7c;
        case 0x12abac: goto L12abac;
        case 0x12abdc: goto L12abdc;
        case 0x12ac04: goto L12ac04;
        case 0x12ac34: goto L12ac34;
        case 0x12ac60: goto L12ac60;
        case 0x12acac: goto L12acac;
        default: break;
        }
        call.open(0xa0, saves);
        r[23] = r[4];
        r[22] = r[5];
        r[21] = r[6];
        r[16].ud[0] = sx(r[23].uw[0] + 0x14);
        r[17].ud[0] = sx(r[23].uw[0] + 0x18);
        r[30].ud[0] = sx(r[23].uw[0] + 0x1c);
        r[18].ud[0] = sx(r[23].uw[0] + 0x20);
        r[19].ud[0] = sx(r[23].uw[0] + 0x24);
        r[4] = r[22];
        r[5] = r[21];
        if (call.callGuest(8, 0x11fb60, 0x12a95c)) // scePadGetState
            return;
    L12a95c:
        DC_MEMBER(PadStatus, padState, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_MEMBER(PadStatus, padState, call.ram, r[17].uw[0]));
        if (r[2].ud[0] == 0)
        {
            DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = 0;
        }
        r[20] = {};
        r[3].ud[0] = sx(DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]));
        r[2].ud[0] = 0x47;
        if (r[3].ud[0] == r[2].ud[0])
            goto L12ac50;
        r[2].ud[0] = 0x46;
        if (r[3].ud[0] == r[2].ud[0])
            goto L12abc4;
        r[2].ud[0] = 0x2a;
        if (r[3].ud[0] == r[2].ud[0])
            goto L12ab9c;
        r[2].ud[0] = 0x29;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 0x28;
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (r[3].ud[0] != 0)
                {
                    goto L12ac7c;
                }
                r[3].ud[0] = sx(DC_MEMBER(PadStatus, padState, call.ram, r[17].uw[0]));
                r[2].ud[0] = 6;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L12acec;
                }
                r[4] = r[22];
                r[5] = r[21];
                r[6].ud[0] = 1;
                r[7] = {};
                if (call.callGuest(8, 0x11ff40, 0x12a9f8)) // scePadInfoMode
                    return;
            L12a9f8:
                r[17] = r[2];
                if (r[17].ud[0] == 0)
                    goto L12acec;
                r[4] = r[22];
                r[5] = r[21];
                r[6].ud[0] = 2;
                r[7] = {};
                if (call.callGuest(8, 0x11ff40, 0x12aa1c)) // scePadInfoMode
                    return;
            L12aa1c:
                DC_MEMBER(PadStatus, padId, call.ram, r[30].uw[0]) = r[2].uw[0];
                r[2].ud[0] = sx(DC_MEMBER(PadStatus, padId, call.ram, r[30].uw[0]));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[17] = r[2];
                }
                r[2].ud[0] = 0x300;
                if (r[17].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x100;
                    if (r[17].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 7;
                        if (r[17].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 6;
                            if (r[17].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 5;
                                if (r[17].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 4;
                                    if (r[17].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 3;
                                        if (r[17].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 2;
                                            if (r[17].ud[0] != r[2].ud[0])
                                            {
                                                goto L12ab18;
                                            }
                                            r[2].ud[0] = 0x63;
                                            DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
                                            goto L12acec;
                                        }
                                        r[2].ud[0] = 0x63;
                                        DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
                                        goto L12acec;
                                    }
                                    r[2].ud[0] = 0x28;
                                    DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
                                    goto L12acec;
                                }
                                r[2].ud[0] = 0x63;
                                DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
                                goto L12acec;
                            }
                            r[2].ud[0] = 0x63;
                            DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
                            goto L12acec;
                        }
                        r[2].ud[0] = 0x46;
                        DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
                        goto L12acec;
                    }
                    r[2].ud[0] = 0x63;
                    DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
                    goto L12acec;
                }
                r[2].ud[0] = 0x63;
                DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
                goto L12acec;
            L12ab18:
                r[2].ud[0] = 0x63;
                DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
                goto L12acec;
            }
            r[4] = r[22];
            r[5] = r[21];
            r[6].ud[0] = 2;
            r[7] = {};
            if (call.callGuest(8, 0x11ff40, 0x12ab40)) // scePadInfoMode
                return;
        L12ab40:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x63;
                DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
                goto L12acec;
            }
            r[2].ud[0] = sx(DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) + 0x1);
            DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        r[4] = r[22];
        r[5] = r[21];
        r[6].ud[0] = 1;
        r[7].ud[0] = 3;
        if (call.callGuest(8, 0x120078, 0x12ab7c)) // scePadSetMainMode
            return;
    L12ab7c:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = sx(DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) + 0x1);
            DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
            goto L12acec;
        L12ab9c:
            r[4] = r[22];
            r[5] = r[21];
            if (call.callGuest(8, 0x11fb60, 0x12abac)) // scePadGetState
                return;
        L12abac:
            r[3].ud[0] = 5;
            if (r[2].ud[0] != r[3].ud[0])
            {
                DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = 0;
                goto L12acec;
            L12abc4:
                r[4] = r[22];
                r[5] = r[21];
                r[6].ud[0] = sx(0xffffffff);
                r[7] = {};
                if (call.callGuest(8, 0x11fd00, 0x12abdc)) // scePadInfoAct
                    return;
            L12abdc:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x63;
                    DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
                }
                DC_FIELD(PadStatus, actAlign0, call.ram, r[23].uw[0]) = static_cast<uint8_t>(0);
                r[2].ud[0] = 1;
                DC_FIELD(PadStatus, actAlign1, call.ram, r[23].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                r[4].ud[0] = 2;
                goto L12ac14;
                for (;;)
                {
                L12ac04:
                    r[3].ud[0] = 0xff;
                    r[2].ud[0] = sx(r[4].uw[0] + r[23].uw[0]);
                    byte(call, r[2].uw[0] + 0x2e) = static_cast<uint8_t>(r[3].uw[0]);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L12ac14:
                    r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x12ac04))
                        return;
                }
                r[4] = r[22];
                r[5] = r[21];
                r[6].ud[0] = sx(r[23].uw[0] + 0x2e);
                if (call.callGuest(8, 0x120190, 0x12ac34)) // scePadSetActAlign
                    return;
            L12ac34:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) + 0x1);
                    DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
                    goto L12acec;
                L12ac50:
                    r[4] = r[22];
                    r[5] = r[21];
                    if (call.callGuest(8, 0x11fb60, 0x12ac60)) // scePadGetState
                        return;
                L12ac60:
                    r[3].ud[0] = 5;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        r[2].ud[0] = 0x63;
                        DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = r[2].uw[0];
                        goto L12acec;
                    L12ac7c:
                        r[3].ud[0] = sx(DC_MEMBER(PadStatus, padState, call.ram, r[17].uw[0]));
                        r[2].ud[0] = 6;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 2;
                            if (r[3].ud[0] != r[2].ud[0])
                                goto L12acec;
                        }
                        r[4] = r[23];
                        r[5] = r[22];
                        r[6] = r[21];
                        if (call.callGuest(8, 0x12a830, 0x12acac)) // pad_button_read
                            return;
                    L12acac:
                        DC_MEMBER(PadStatus, readMode, call.ram, r[18].uw[0]) = r[2].uw[0];
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(DC_MEMBER(PadStatus, lastReadMode, call.ram, r[19].uw[0]));
                            if (r[3].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(DC_MEMBER(PadStatus, readMode, call.ram, r[18].uw[0]));
                                if (r[2].ud[0] != r[3].ud[0])
                                {
                                    DC_MEMBER(PadStatus, lastReadMode, call.ram, r[19].uw[0]) = 0;
                                    DC_MEMBER(PadStatus, phase, call.ram, r[16].uw[0]) = 0;
                                    goto L12ace4;
                                }
                            }
                            r[20].ud[0] = 1;
                        L12ace4:
                            r[2].ud[0] = sx(DC_MEMBER(PadStatus, readMode, call.ram, r[18].uw[0]));
                            DC_MEMBER(PadStatus, lastReadMode, call.ram, r[19].uw[0]) = r[2].uw[0];
                        }
                    }
                }
            }
        }
    L12acec:
        if (r[20].ud[0] == 0)
        {
            DC_FIELD(PadStatus, buttons, call.ram, r[23].uw[0]) = 0;
            r[2].ud[0] = 0x80;
            DC_FIELD(PadStatus, leftY, call.ram, r[23].uw[0]) = r[2].uw[0];
            DC_FIELD(PadStatus, leftX, call.ram, r[23].uw[0]) = r[2].uw[0];
            DC_FIELD(PadStatus, rightY, call.ram, r[23].uw[0]) = r[2].uw[0];
            DC_FIELD(PadStatus, rightX, call.ram, r[23].uw[0]) = r[2].uw[0];
        }
        r[3].ud[0] = sx(DC_MEMBER(PadStatus, readMode, call.ram, r[18].uw[0]));
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x80;
            DC_FIELD(PadStatus, leftY, call.ram, r[23].uw[0]) = r[2].uw[0];
            DC_FIELD(PadStatus, leftX, call.ram, r[23].uw[0]) = r[2].uw[0];
            DC_FIELD(PadStatus, rightY, call.ram, r[23].uw[0]) = r[2].uw[0];
            DC_FIELD(PadStatus, rightX, call.ram, r[23].uw[0]) = r[2].uw[0];
        }
        r[2] = {};
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x12a900, 0x12a95c, 0x12a9f8, 0x12aa1c, 0x12ab40, 0x12ab7c, 0x12abac, 0x12abdc, 0x12ac04, 0x12ac34,
               0x12ac60, 0x12acac);
    DC_REPLACED(0x12a900);

    // CGamePad::Step(): it calls scePadSetActDirect.
    DC_ROUTINE(0x12b140, "Step__8CGamePadFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12b158: goto L12b158;
        case 0x12b21c: goto L12b21c;
        default: break;
        }
        call.open(0x10, saves);
        r[2] = r[4];
        r[5] = {};
        goto L12b1fc;
        for (;;)
        {
        L12b158:
            r[3].ud[0] = sx(DC_FIELD(CGamePad, vibration, call.ram, r[2].uw[0]));
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sx((((((r[5].uw[0] << 3) + r[5].uw[0]) << 1) + r[5].uw[0]) << 2) + r[2].uw[0]);
                DC_MEMBER(PadStatus, motors[0], call.ram, r[3].uw[0] + 0x2c) = static_cast<uint8_t>(0);
                DC_MEMBER(PadStatus, motors[1], call.ram, r[3].uw[0] + 0x2d) = static_cast<uint8_t>(0);
            }
            r[7].ud[0] = sx(((((r[5].uw[0] << 3) + r[5].uw[0]) << 1) + r[5].uw[0]) << 2);
            r[4].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
            r[6].ud[0] = sx(r[4].uw[0] + 0x38);
            r[3].ud[0] = sx(DC_MEMBER(PadStatus, motorTimers[0], call.ram, r[4].uw[0] + 0x38));
            if (sd(r[3].ud[0]) > 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(PadStatus, motorTimers[0], call.ram, r[6].uw[0]) - 0x1);
                DC_MEMBER(PadStatus, motorTimers[0], call.ram, r[6].uw[0]) = r[3].uw[0];
            }
            else
            {
                DC_MEMBER(PadStatus, motorTimers[0], call.ram, r[6].uw[0]) = 0;
                DC_MEMBER(PadStatus, motors[0], call.ram, r[4].uw[0] + 0x2c) = static_cast<uint8_t>(0);
            }
            r[4].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
            r[6].ud[0] = sx(r[4].uw[0] + 0x3c);
            r[3].ud[0] = sx(DC_MEMBER(PadStatus, motorTimers[1], call.ram, r[4].uw[0] + 0x3c));
            if (sd(r[3].ud[0]) > 0)
            {
                r[3].ud[0] = sx(DC_MEMBER(PadStatus, motorTimers[1], call.ram, r[6].uw[0]) - 0x1);
                DC_MEMBER(PadStatus, motorTimers[1], call.ram, r[6].uw[0]) = r[3].uw[0];
            }
            else
            {
                DC_MEMBER(PadStatus, motorTimers[1], call.ram, r[6].uw[0]) = 0;
                DC_MEMBER(PadStatus, motors[1], call.ram, r[4].uw[0] + 0x2d) = static_cast<uint8_t>(0);
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L12b1fc:
            r[3].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x12b158))
                return;
        }
        r[4] = {};
        r[5] = {};
        r[6].ud[0] = sx(r[2].uw[0] + 0x2c);
        if (call.callGuest(8, 0x120130, 0x12b21c)) // scePadSetActDirect
            return;
    L12b21c:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12b140, 0x12b158, 0x12b21c);
    DC_REPLACED(0x12b140);

    // CSpriteTable::DrawTable(): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x12ba20, "DrawTable__12CSpriteTableFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12ba5c: goto L12ba5c;
        case 0x12bb04: goto L12bb04;
        case 0x12bb14: goto L12bb14;
        case 0x12bb2c: goto L12bb2c;
        case 0x12bb40: goto L12bb40;
        case 0x12bb58: goto L12bb58;
        case 0x12bb70: goto L12bb70;
        case 0x12bb88: goto L12bb88;
        case 0x12bb9c: goto L12bb9c;
        case 0x12bbb0: goto L12bbb0;
        case 0x12bc28: goto L12bc28;
        case 0x12bc3c: goto L12bc3c;
        case 0x12bcac: goto L12bcac;
        case 0x12bcd4: goto L12bcd4;
        case 0x12bd0c: goto L12bd0c;
        case 0x12bd34: goto L12bd34;
        case 0x12bd48: goto L12bd48;
        case 0x12bd70: goto L12bd70;
        case 0x12bd7c: goto L12bd7c;
        case 0x12bd8c: goto L12bd8c;
        case 0x12bd9c: goto L12bd9c;
        case 0x12bdb4: goto L12bdb4;
        case 0x12bdc8: goto L12bdc8;
        case 0x12bbd8: goto L12bbd8;
        case 0x12bbc4: goto L12bbc4;
        case 0x12bdf8: goto L12bdf8;
        case 0x12be10: goto L12be10;
        case 0x12be28: goto L12be28;
        case 0x12be40: goto L12be40;
        case 0x12be4c: goto L12be4c;
        case 0x12be58: goto L12be58;
        default: break;
        }
        call.open(0xe0, saves);
        r[21] = r[4];
        r[16] = {};
        if (call.callGuest(8, 0x12e280, 0x12ba5c)) // GetVif1Packet
            return;
    L12ba5c:
        r[17] = r[2];
        dword(call, call.sp() + 0xc0) = dword(call, call.gpRelative(-0x7408));
        dword(call, call.sp() + 0xc8) = dword(call, call.gpRelative(-0x7418));
        r[2].ud[0] = DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0xc8);
        r[3].ud[0] = 0 & 0x1;
        r[6].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = (r[2].ud[0] & r[6].ud[0]) | r[3].ud[0];
        DC_MEMBER(GsTestFields, alphaTest, call.ram, call.sp() + 0xc8) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = DC_MEMBER(GsTestFields, alphaFail, call.ram, call.sp() + 0xc9);
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffffbf)) | sx(r[3].uw[0] << 6);
        DC_MEMBER(GsTestFields, alphaFail, call.ram, call.sp() + 0xc9) = static_cast<uint8_t>(r[2].uw[0]);
        r[7].ud[0] = sx(call.sp() + 0xca);
        r[2].ud[0] = DC_MEMBER(GsTestFields, depthTest, call.ram, r[7].uw[0]);
        r[5].ud[0] = 0 + 0x1;
        r[2].ud[0] = (r[2].ud[0] & r[6].ud[0]) | r[5].ud[0];
        DC_MEMBER(GsTestFields, depthTest, call.ram, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = DC_MEMBER(GsTestFields, depthTest, call.ram, r[7].uw[0]);
        r[3].ud[0] = 0 + 0x2;
        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffff9)) | r[3].ud[0];
        DC_MEMBER(GsTestFields, depthTest, call.ram, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[3].ud[0] = sx(call.sp() + 0xd0);
        dword(call, r[3].uw[0]) = dword(call, call.gpRelative(-0x7410));
        r[2].ud[0] = DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0xd4);
        r[2].ud[0] = (r[2].ud[0] & r[6].ud[0]) | r[5].ud[0];
        DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0xd4) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = r[17];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x12bb04)) // sceVif1PkCnt
            return;
    L12bb04:
        r[4] = r[17];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x12bb14)) // sceVif1PkOpenDirectCode
            return;
    L12bb14:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[17];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x12bb2c)) // sceVif1PkOpenGifTag
            return;
    L12bb2c:
        r[4] = r[17];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x12bb40)) // sceVif1PkAddGsAD
            return;
    L12bb40:
        r[2].ud[0] = sx(call.sp() + 0xc0);
        r[4] = r[17];
        r[5].ud[0] = 0x42;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12bb58)) // sceVif1PkAddGsAD
            return;
    L12bb58:
        r[2].ud[0] = sx(call.sp() + 0xc8);
        r[4] = r[17];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12bb70)) // sceVif1PkAddGsAD
            return;
    L12bb70:
        r[2].ud[0] = sx(call.sp() + 0xd0);
        r[4] = r[17];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12bb88)) // sceVif1PkAddGsAD
            return;
    L12bb88:
        r[4] = r[17];
        r[5].ud[0] = 0x14;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x12bb9c)) // sceVif1PkAddGsAD
            return;
    L12bb9c:
        r[4] = r[17];
        r[5] = {};
        r[6].ud[0] = 0x156;
        if (call.callGuest(8, 0x121028, 0x12bbb0)) // sceVif1PkAddGsAD
            return;
    L12bbb0:
        r[22] = {};
        r[2].ud[0] = sx(DC_FIELD(CSpriteTable, count, call.ram, r[21].uw[0]));
        r[18].ud[0] = sx(r[2].uw[0] - 0x1);
        goto L12bddc;
        for (;;)
        {
        L12bbc4:
            r[20].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
            r[19].ud[0] = sx(DC_ELEMENT(CSpriteTable, heads, call.ram, r[2].uw[0] + 0xc));
            goto L12bdc8;
            for (;;)
            {
            L12bbd8:
                word(call, call.sp() + 0xdc) = 0x3f800000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, green, call.ram, r[19].uw[0]))) << 8;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, red, call.ram, r[19].uw[0]))) | r[2].ud[0];
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, alpha, call.ram, r[19].uw[0]))) << 24;
                r[3].ud[0] = r[2].ud[0] | ((static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, blue, call.ram, r[19].uw[0]))) << 16) | r[3].ud[0]);
                r[2].ud[0] = word(call, call.sp() + 0xdc);
                r[2].ud[0] = r[2].ud[0] << 32;
                r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
                r[4] = r[17];
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x121028, 0x12bc28)) // sceVif1PkAddGsAD
                    return;
            L12bc28:
                r[4] = r[17];
                r[5].ud[0] = 6;
                r[6].ud[0] = DC_FIELD(SpriteTableEntry, tex0, call.ram, r[19].uw[0]);
                if (call.callGuest(8, 0x121028, 0x12bc3c)) // sceVif1PkAddGsAD
                    return;
            L12bc3c:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, x, call.ram, r[19].uw[0])));
                word(call, call.sp() + 0xa0) = (r[4].uw[0] << 4) + 0x6c00;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, y, call.ram, r[19].uw[0])));
                word(call, call.sp() + 0xb0) = static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0] << 4) >> 1) + 0x7900;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, width, call.ram, r[19].uw[0])));
                r[30].ud[0] = sx(((r[4].uw[0] + r[2].uw[0]) << 4) + 0x6bff);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, height, call.ram, r[19].uw[0])));
                r[23].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>((r[3].uw[0] + r[2].uw[0]) << 4) >> 1) + 0x78ff);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, u, call.ram, r[19].uw[0])));
                r[3].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, v, call.ram, r[19].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] << 4) << 16;
                r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
                r[4] = r[17];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x12bcac)) // sceVif1PkAddGsAD
                    return;
            L12bcac:
                r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
                r[3] = r[2];
                r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
                r[2] = r[2];
                r[2].ud[0] = r[2].ud[0] << 16;
                r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
                r[4] = r[17];
                r[5].ud[0] = 0xc;
                if (call.callGuest(8, 0x121028, 0x12bcd4)) // sceVif1PkAddGsAD
                    return;
            L12bcd4:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, u, call.ram, r[19].uw[0])));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, texWidth, call.ram, r[19].uw[0])));
                r[4].ud[0] = sx((r[3].uw[0] + r[2].uw[0]) << 4);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, v, call.ram, r[19].uw[0])));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SpriteTableEntry, texHeight, call.ram, r[19].uw[0])));
                r[2].ud[0] = sx((r[3].uw[0] + r[2].uw[0]) << 4) << 16;
                r[6].ud[0] = r[4].ud[0] | r[2].ud[0];
                r[4] = r[17];
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x121028, 0x12bd0c)) // sceVif1PkAddGsAD
                    return;
            L12bd0c:
                r[3].ud[0] = static_cast<uint64_t>(sd(r[30].ud[0] << 32) >> 32);
                r[2].ud[0] = static_cast<uint64_t>(sd(r[23].ud[0] << 32) >> 32) << 16;
                r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
                r[4] = r[17];
                r[5].ud[0] = 4;
                if (call.callGuest(8, 0x121028, 0x12bd34)) // sceVif1PkAddGsAD
                    return;
            L12bd34:
                r[4] = r[17];
                r[5].ud[0] = 0x3f;
                r[6] = {};
                if (call.callGuest(8, 0x121028, 0x12bd48)) // sceVif1PkAddGsAD
                    return;
            L12bd48:
                r[19].ud[0] = sx(DC_FIELD(SpriteTableEntry, next, call.ram, r[19].uw[0]));
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                r[22].ud[0] = sx(r[22].uw[0] + 0x1);
                r[1].ud[0] = sd(r[16].ud[0]) < 129 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[16] = {};
                    r[4] = r[17];
                    if (call.callGuest(8, 0x120ed8, 0x12bd70)) // sceVif1PkCloseGifTag
                        return;
                L12bd70:
                    r[4] = r[17];
                    if (call.callGuest(8, 0x120e90, 0x12bd7c)) // sceVif1PkCloseDirectCode
                        return;
                L12bd7c:
                    r[4] = r[17];
                    r[5] = {};
                    if (call.callGuest(8, 0x120c80, 0x12bd8c)) // sceVif1PkCnt
                        return;
                L12bd8c:
                    r[4] = r[17];
                    r[5] = {};
                    if (call.callGuest(8, 0x120e38, 0x12bd9c)) // sceVif1PkOpenDirectCode
                        return;
                L12bd9c:
                    r[2].ud[0] = 0x1c70000;
                    r[2].ud[0] = 0x1c752c0;
                    r[4] = r[17];
                    lq(call.ram, r[2].uw[0], &r[5]);
                    if (call.callGuest(8, 0x120ec0, 0x12bdb4)) // sceVif1PkOpenGifTag
                        return;
                L12bdb4:
                    r[4] = r[17];
                    r[5] = {};
                    r[6].ud[0] = 0x156;
                    if (call.callGuest(8, 0x121028, 0x12bdc8)) // sceVif1PkAddGsAD
                        return;
                }
            L12bdc8:
                r[2].ud[0] = sx(DC_ELEMENT(CSpriteTable, tails, call.ram, (r[20].uw[0] + r[21].uw[0]) + 0x4c));
                if (r[19].ud[0] == r[2].ud[0])
                    break;
                if (call.checkpoint(32, 0x12bbd8))
                    return;
            }
            r[18].ud[0] = sx(r[18].uw[0] - 0x1);
        L12bddc:
            if (sd(r[18].ud[0]) < 0)
                break;
            if (call.checkpoint(32, 0x12bbc4))
                return;
        }
        r[4] = r[17];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x12bdf8)) // sceVif1PkAddGsAD
            return;
    L12bdf8:
        r[2].ud[0] = sx(call.gpRelative(-0x7408));
        r[4] = r[17];
        r[5].ud[0] = 0x42;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12be10)) // sceVif1PkAddGsAD
            return;
    L12be10:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4] = r[17];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12be28)) // sceVif1PkAddGsAD
            return;
    L12be28:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4] = r[17];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x12be40)) // sceVif1PkAddGsAD
            return;
    L12be40:
        r[4] = r[17];
        if (call.callGuest(8, 0x120ed8, 0x12be4c)) // sceVif1PkCloseGifTag
            return;
    L12be4c:
        r[4] = r[17];
        if (call.callGuest(8, 0x120e90, 0x12be58)) // sceVif1PkCloseDirectCode
            return;
    L12be58:
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x12ba20, 0x12ba5c, 0x12bb04, 0x12bb14, 0x12bb2c, 0x12bb40, 0x12bb58, 0x12bb70, 0x12bb88, 0x12bb9c,
               0x12bbb0, 0x12bc28, 0x12bc3c, 0x12bcac, 0x12bcd4, 0x12bd0c, 0x12bd34, 0x12bd48, 0x12bd70, 0x12bd7c,
               0x12bd8c, 0x12bd9c, 0x12bdb4, 0x12bdc8, 0x12bbd8, 0x12bbc4, 0x12bdf8, 0x12be10, 0x12be28, 0x12be40,
               0x12be4c, 0x12be58);
    DC_REPLACED(0x12ba20);

    // MGInitVif1Packet(...): it calls sceVif1PkInit, sceVif1PkReset.
    DC_ROUTINE(0x12c720, "MGInitVif1Packet__FP1P1", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x12c7bc: goto L12c7bc;
        case 0x12c7d0: goto L12c7d0;
        case 0x12c7e0: goto L12c7e0;
        case 0x12c7f0: goto L12c7f0;
        default: break;
        }
        call.open(0x10, saves);
        gpWord(call, -0x73f8) = r[4].uw[0];
        gpWord(call, -0x73f4) = r[5].uw[0];
        r[2].ud[0] = sx(gpWord(call, -0x73f8));
        r[3].ud[0] = r[2].ud[0] & 0x3;
        if (sd(r[2].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x4);
            }
        }
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(4u - r[3].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(gpWord(call, -0x73f8) + r[3].uw[0]);
            gpWord(call, -0x73f8) = r[2].uw[0];
        }
        r[2].ud[0] = sx(gpWord(call, -0x73f4));
        r[3].ud[0] = r[2].ud[0] & 0x3;
        if (sd(r[2].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x4);
            }
        }
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(4u - r[3].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(gpWord(call, -0x73f4) + r[3].uw[0]);
            gpWord(call, -0x73f4) = r[2].uw[0];
        }
        goto L12c7f0;
        r[4].ud[0] = sx(r[2].uw[0] - 0x5880);
        if (call.callGuest(8, 0x120c08, 0x12c7bc)) // sceVif1PkInit
            return;
    L12c7bc:
        r[5].ud[0] = sx(gpWord(call, -0x73f4));
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = 0x1c7a7a0;
        if (call.callGuest(8, 0x120c08, 0x12c7d0)) // sceVif1PkInit
            return;
    L12c7d0:
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = 0x1c7a780;
        if (call.callGuest(8, 0x120c18, 0x12c7e0)) // sceVif1PkReset
            return;
    L12c7e0:
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = 0x1c7a7a0;
        if (call.callGuest(8, 0x120c18, 0x12c7f0)) // sceVif1PkReset
            return;
    L12c7f0:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x12c720, 0x12c7bc, 0x12c7d0, 0x12c7e0, 0x12c7f0);
    DC_REPLACED(0x12c720);

    // StoreImage(): it calls printf, strcpy, sprintf, sceOpen, sceGsSetHalfOffset, FlushCache, sceGsSwapDBuff,
    // sceGsSyncPath and others.
    DC_ROUTINE(0x12c800, "StoreImage__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x12c860: goto L12c860;
        case 0x12c898: goto L12c898;
        case 0x12c8bc: goto L12c8bc;
        case 0x12c8c8: goto L12c8c8;
        case 0x12c904: goto L12c904;
        case 0x12c924: goto L12c924;
        case 0x12c940: goto L12c940;
        case 0x12c94c: goto L12c94c;
        case 0x12c960: goto L12c960;
        case 0x12c96c: goto L12c96c;
        case 0x12c97c: goto L12c97c;
        case 0x12c9a8: goto L12c9a8;
        case 0x12c9b8: goto L12c9b8;
        case 0x12ca0c: goto L12ca0c;
        case 0x12ca18: goto L12ca18;
        case 0x12ca50: goto L12ca50;
        case 0x12ca6c: goto L12ca6c;
        case 0x12ca7c: goto L12ca7c;
        case 0x12ca98: goto L12ca98;
        case 0x12cab4: goto L12cab4;
        case 0x12cac0: goto L12cac0;
        case 0x12cad0: goto L12cad0;
        case 0x12cae4: goto L12cae4;
        case 0x12caf0: goto L12caf0;
        case 0x12cb00: goto L12cb00;
        case 0x12cb2c: goto L12cb2c;
        case 0x12cb3c: goto L12cb3c;
        case 0x12cb90: goto L12cb90;
        case 0x12cb9c: goto L12cb9c;
        case 0x12cbd4: goto L12cbd4;
        case 0x12cbf0: goto L12cbf0;
        case 0x12cc00: goto L12cc00;
        case 0x12cc3c: goto L12cc3c;
        case 0x12cc84: goto L12cc84;
        case 0x12cd08: goto L12cd08;
        case 0x12cd1c: goto L12cd1c;
        case 0x12cc48: goto L12cc48;
        case 0x12cd5c: goto L12cd5c;
        default: break;
        }
        call.open(0x140, saves);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.gpRelative(-0x73d8))));
        if (r[2].ud[0] == 0)
        {
            gpWord(call, -0x73dc) = 0;
            r[2].ud[0] = 1;
            byte(call, call.gpRelative(-0x73d8)) = static_cast<uint8_t>(r[2].uw[0]);
        }
        gpWord(call, -0x73e0) = 1;
        r[6].ud[0] = sx(gpWord(call, -0x7440));
        r[3].ud[0] = sx(r[6].uw[0] << 5);
        r[2].ud[0] = 0x1c80000;
        r[17].ud[0] = sx(0x1c7a780u + r[3].uw[0]);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x298e08;
        r[5].ud[0] = sx(gpWord(call, -0x73dc));
        r[7].ud[0] = sx(gpWord(call, -0x7428));
        if (call.callGuest(8, 0x104698, 0x12c860)) // printf
            return;
    L12c860:
        r[3].ud[0] = sx(gpWord(call, -0x73e0));
        r[2].ud[0] = r[3].ud[0] & 0x1;
        if (sd(r[3].ud[0]) < 0)
        {
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x2);
            }
        }
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x298e20;
            if (call.callGuest(8, 0x105568, 0x12c898)) // strcpy
                return;
        L12c898:
            r[7].ud[0] = sx(gpWord(call, -0x73dc));
            gpWord(call, -0x73dc) = r[7].uw[0] + 0x1;
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x298e38;
            r[6].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x105058, 0x12c8bc)) // sprintf
                return;
        L12c8bc:
            r[4].ud[0] = sx(call.sp() + 0x40);
            goto L12c8e8;
            for (;;)
            {
            L12c8c8:
                r[3].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 56) >> 56);
                r[2].ud[0] = 0x20;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 0x30;
                    byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L12c8e8:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x12c8c8))
                    return;
            }
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[5].ud[0] = 0x602;
            if (call.callGuest(8, 0x117e18, 0x12c904)) // sceOpen
                return;
        L12c904:
            r[16] = r[2];
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75330;
        r[5].ud[0] = 0x800;
        r[6] = r[5];
        r[7] = {};
        if (call.callGuest(8, 0x113e48, 0x12c924)) // sceGsSetHalfOffset
            return;
    L12c924:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75420;
        r[5].ud[0] = 0x800;
        r[6] = r[5];
        r[7] = {};
        if (call.callGuest(8, 0x113e48, 0x12c940)) // sceGsSetHalfOffset
            return;
    L12c940:
        r[4] = {};
        if (call.callGuest(8, 0x1145a0, 0x12c94c)) // FlushCache
            return;
    L12c94c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c752d0;
        r[5].ud[0] = sx(gpWord(call, -0x7440));
        if (call.callGuest(8, 0x112ea0, 0x12c960)) // sceGsSwapDBuff
            return;
    L12c960:
        r[4] = {};
        if (call.callGuest(8, 0x1145a0, 0x12c96c)) // FlushCache
            return;
    L12c96c:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x112f98, 0x12c97c)) // sceGsSyncPath
            return;
    L12c97c:
        r[5].ud[0] = sx(gpWord(call, -0x7438));
        r[4].ud[0] = byte(call, r[5].uw[0]);
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffffbf)) | r[3].ud[0];
        byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(gpWord(call, -0x7438));
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        if (call.callGuest(8, 0x10c6f8, 0x12c9a8)) // sceDmaSend
            return;
    L12c9a8:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x112f98, 0x12c9b8)) // sceGsSyncPath
            return;
    L12c9b8:
        r[2].ud[0] = 0 < sx(gpWord(call, -0x7440)) ? 1 : 0;
        r[3].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
        r[3].ud[0] = sx((r[3].uw[0] << 3) - r[3].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(sd(sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 6) << 48) >> 48);
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = 0x1c7a7c0;
        r[6].ud[0] = 0xa;
        r[7] = {};
        r[8] = {};
        r[9] = {};
        r[10].ud[0] = 0x280;
        r[11].ud[0] = 0xe0;
        if (call.callGuest(8, 0x113498, 0x12ca0c)) // sceGsSetDefStoreImage
            return;
    L12ca0c:
        r[4] = {};
        if (call.callGuest(8, 0x1145a0, 0x12ca18)) // FlushCache
            return;
    L12ca18:
        r[3].ud[0] = sx(gpWord(call, -0x73e0));
        r[2].ud[0] = r[3].ud[0] & 0x1;
        if (sd(r[3].ud[0]) < 0)
        {
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x2);
            }
        }
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c80000;
            r[4].ud[0] = 0x1c7a7c0;
            r[5].ud[0] = 0x2100000;
            if (call.callGuest(8, 0x113758, 0x12ca50)) // sceGsExecStoreImage
                return;
        L12ca50:
        }
        else
        {
            r[2].ud[0] = 0x1c80000;
            r[4].ud[0] = 0x1c7a7c0;
            r[5].ud[0] = 0x2300000;
            if (call.callGuest(8, 0x113758, 0x12ca6c)) // sceGsExecStoreImage
                return;
        }
    L12ca6c:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x112f98, 0x12ca7c)) // sceGsSyncPath
            return;
    L12ca7c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75330;
        r[5].ud[0] = 0x800;
        r[6] = r[5];
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x113e48, 0x12ca98)) // sceGsSetHalfOffset
            return;
    L12ca98:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75420;
        r[5].ud[0] = 0x800;
        r[6] = r[5];
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x113e48, 0x12cab4)) // sceGsSetHalfOffset
            return;
    L12cab4:
        r[4] = {};
        if (call.callGuest(8, 0x1145a0, 0x12cac0)) // FlushCache
            return;
    L12cac0:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x112f98, 0x12cad0)) // sceGsSyncPath
            return;
    L12cad0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c752d0;
        r[5].ud[0] = sx(gpWord(call, -0x7440));
        if (call.callGuest(8, 0x112ea0, 0x12cae4)) // sceGsSwapDBuff
            return;
    L12cae4:
        r[4] = {};
        if (call.callGuest(8, 0x1145a0, 0x12caf0)) // FlushCache
            return;
    L12caf0:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x112f98, 0x12cb00)) // sceGsSyncPath
            return;
    L12cb00:
        r[5].ud[0] = sx(gpWord(call, -0x7438));
        r[4].ud[0] = byte(call, r[5].uw[0]);
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffffbf)) | r[3].ud[0];
        byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(gpWord(call, -0x7438));
        r[5].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        if (call.callGuest(8, 0x10c6f8, 0x12cb2c)) // sceDmaSend
            return;
    L12cb2c:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x112f98, 0x12cb3c)) // sceGsSyncPath
            return;
    L12cb3c:
        r[2].ud[0] = 0 < sx(gpWord(call, -0x7440)) ? 1 : 0;
        r[3].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
        r[3].ud[0] = sx((r[3].uw[0] << 3) - r[3].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(sd(sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 6) << 48) >> 48);
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = 0x1c7a7c0;
        r[6].ud[0] = 0xa;
        r[7] = {};
        r[8] = {};
        r[9] = {};
        r[10].ud[0] = 0x280;
        r[11].ud[0] = 0xe0;
        if (call.callGuest(8, 0x113498, 0x12cb90)) // sceGsSetDefStoreImage
            return;
    L12cb90:
        r[4] = {};
        if (call.callGuest(8, 0x1145a0, 0x12cb9c)) // FlushCache
            return;
    L12cb9c:
        r[3].ud[0] = sx(gpWord(call, -0x73e0));
        r[2].ud[0] = r[3].ud[0] & 0x1;
        if (sd(r[3].ud[0]) < 0)
        {
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x2);
            }
        }
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c80000;
            r[4].ud[0] = 0x1c7a7c0;
            r[5].ud[0] = 0x2200000;
            if (call.callGuest(8, 0x113758, 0x12cbd4)) // sceGsExecStoreImage
                return;
        L12cbd4:
        }
        else
        {
            r[2].ud[0] = 0x1c80000;
            r[4].ud[0] = 0x1c7a7c0;
            r[5].ud[0] = 0x2400000;
            if (call.callGuest(8, 0x113758, 0x12cbf0)) // sceGsExecStoreImage
                return;
        }
    L12cbf0:
        r[4] = {};
        r[5] = {};
        if (call.callGuest(8, 0x112f98, 0x12cc00)) // sceGsSyncPath
            return;
    L12cc00:
        r[4].ud[0] = sx(gpWord(call, -0x73e0));
        r[3].ud[0] = r[4].ud[0] & 0x1;
        if (sd(r[4].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x2);
            }
        }
        if (r[3].ud[0] != 0)
        {
            r[4] = r[16];
            r[2].ud[0] = 0x250000;
            r[5].ud[0] = 0x250b40;
            r[6].ud[0] = 0x12;
            if (call.callGuest(8, 0x118460, 0x12cc3c)) // sceWrite
                return;
        L12cc3c:
            r[17] = {};
            goto L12cd20;
            for (;;)
            {
            L12cc48:
                r[3].ud[0] = sx(0xdfu - r[17].uw[0]);
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(((r[3].uw[0] << 2) + r[3].uw[0]) << 7) >> 2) << 4);
                r[18].ud[0] = sx(r[2].uw[0] + 0x2100000u);
                r[1].ud[0] = 0x2200000;
                r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[4] = {};
                r[6] = {};
                goto L12ccec;
                for (;;)
                {
                L12cc84:
                    r[7].ud[0] = sx(r[18].uw[0] + r[6].uw[0]);
                    r[3].ud[0] = byte(call, r[7].uw[0]);
                    r[2].ud[0] = byte(call, r[7].uw[0] + 0x2);
                    byte(call, r[7].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                    byte(call, r[7].uw[0] + 0x2) = static_cast<uint8_t>(r[3].uw[0]);
                    r[8].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
                    r[3].ud[0] = byte(call, r[8].uw[0]);
                    r[2].ud[0] = byte(call, r[8].uw[0] + 0x2);
                    byte(call, r[8].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                    byte(call, r[8].uw[0] + 0x2) = static_cast<uint8_t>(r[3].uw[0]);
                    r[2].ud[0] = byte(call, r[7].uw[0]);
                    r[3].ud[0] = sx(r[18].uw[0] + r[4].uw[0]);
                    byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                    r[2].ud[0] = byte(call, r[7].uw[0] + 0x1);
                    byte(call, r[3].uw[0] + 0x1) = static_cast<uint8_t>(r[2].uw[0]);
                    r[2].ud[0] = byte(call, r[7].uw[0] + 0x2);
                    byte(call, r[3].uw[0] + 0x2) = static_cast<uint8_t>(r[2].uw[0]);
                    r[2].ud[0] = byte(call, r[8].uw[0]);
                    r[3].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                    byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                    r[2].ud[0] = byte(call, r[8].uw[0] + 0x1);
                    byte(call, r[3].uw[0] + 0x1) = static_cast<uint8_t>(r[2].uw[0]);
                    r[2].ud[0] = byte(call, r[8].uw[0] + 0x2);
                    byte(call, r[3].uw[0] + 0x2) = static_cast<uint8_t>(r[2].uw[0]);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x3);
                    r[6].ud[0] = sx(r[6].uw[0] + 0x4);
                L12ccec:
                    r[2].ud[0] = sd(r[6].ud[0]) < 2560 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x12cc84))
                        return;
                }
                r[4] = r[16];
                r[6].ud[0] = 0x780;
                if (call.callGuest(8, 0x118460, 0x12cd08)) // sceWrite
                    return;
            L12cd08:
                r[4] = r[16];
                r[5] = r[18];
                r[6].ud[0] = 0x780;
                if (call.callGuest(8, 0x118460, 0x12cd1c)) // sceWrite
                    return;
            L12cd1c:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L12cd20:
                r[3].ud[0] = sd(r[17].ud[0]) < 224 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x12cc48))
                    return;
            }
        }
        r[4].ud[0] = sx(gpWord(call, -0x73e0));
        r[3].ud[0] = r[4].ud[0] & 0x1;
        if (sd(r[4].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x2);
            }
        }
        if (r[3].ud[0] != 0)
        {
            r[4] = r[16];
            if (call.callGuest(8, 0x117fd8, 0x12cd5c)) // sceClose
                return;
        }
    L12cd5c:
        r[3].ud[0] = sx(gpWord(call, -0x73e0) + 0x1);
        gpWord(call, -0x73e0) = r[3].uw[0];
    out:
        call.close(0x140, saves);
    }
    DC_RESUMES(0x12c800, 0x12c860, 0x12c898, 0x12c8bc, 0x12c8c8, 0x12c904, 0x12c924, 0x12c940, 0x12c94c, 0x12c960,
               0x12c96c, 0x12c97c, 0x12c9a8, 0x12c9b8, 0x12ca0c, 0x12ca18, 0x12ca50, 0x12ca6c, 0x12ca7c, 0x12ca98,
               0x12cab4, 0x12cac0, 0x12cad0, 0x12cae4, 0x12caf0, 0x12cb00, 0x12cb2c, 0x12cb3c, 0x12cb90, 0x12cb9c,
               0x12cbd4, 0x12cbf0, 0x12cc00, 0x12cc3c, 0x12cc84, 0x12cd08, 0x12cd1c, 0x12cc48, 0x12cd5c);
    DC_REPLACED(0x12c800);

    // MGBeginFrame(): it calls fptosi, sceVu0CopyVector, sceVu0UnitMatrix, MGClearScreen, MGClearZBuffer.
    DC_ROUTINE(0x12cd90, "MGBeginFrame__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x12cdc8: goto L12cdc8;
        case 0x12cde4: goto L12cde4;
        case 0x12ce00: goto L12ce00;
        case 0x12ce1c: goto L12ce1c;
        case 0x12ce30: goto L12ce30;
        case 0x12ce44: goto L12ce44;
        case 0x12ce58: goto L12ce58;
        case 0x12ce6c: goto L12ce6c;
        case 0x12cf9c: goto L12cf9c;
        case 0x12cfb4: goto L12cfb4;
        case 0x12cfd8: goto L12cfd8;
        case 0x12cfe8: goto L12cfe8;
        case 0x12d03c: goto L12d03c;
        case 0x12d050: goto L12d050;
        default: break;
        }
        call.open(0x20, saves);
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[1].ud[0] = 0x10000000;
        r[2].ud[0] = 0;
        world().hCount = r[2].uw[0];
        r[1].ud[0] = 0x1c70000;
        f[20] = mgBackColor(call.ram).red;
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x12cdc8)) // fptosi
            return;
    L12cdc8:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearR0 = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[21] = mgBackColor(call.ram).green;
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x12cde4)) // fptosi
            return;
    L12cde4:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearG0 = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[22] = mgBackColor(call.ram).blue;
        f[12] = f[22];
        if (call.callGuest(8, 0x1110b0, 0x12ce00)) // fptosi
            return;
    L12ce00:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearB0 = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        f[23] = mgBackColor(call.ram).alpha;
        f[12] = f[23];
        if (call.callGuest(8, 0x1110b0, 0x12ce1c)) // fptosi
            return;
    L12ce1c:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearA0 = static_cast<uint8_t>(r[2].uw[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x12ce30)) // fptosi
            return;
    L12ce30:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearR1 = static_cast<uint8_t>(r[2].uw[0]);
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x12ce44)) // fptosi
            return;
    L12ce44:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearG1 = static_cast<uint8_t>(r[2].uw[0]);
        f[12] = f[22];
        if (call.callGuest(8, 0x1110b0, 0x12ce58)) // fptosi
            return;
    L12ce58:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearB1 = static_cast<uint8_t>(r[2].uw[0]);
        f[12] = f[23];
        if (call.callGuest(8, 0x1110b0, 0x12ce6c)) // fptosi
            return;
    L12ce6c:
        r[1].ud[0] = 0x1c70000;
        mgDBuff(call.ram).clearA1 = static_cast<uint8_t>(r[2].uw[0]);
        goto L12ce98;
        r[2].ud[0] = 0x1c80000;
        r[2].ud[0] = sx(0x1c7a780u + r[3].uw[0]);
        gpWord(call, -0x742c) = r[2].uw[0];
        r[4].ud[0] = sx(gpWord(call, -0x742c));
    L12ce98:
        r[2].ud[0] = sx(gpWord(call, -0x7440));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x2b0000;
            r[2].ud[0] = 0x2ab060;
            gpWord(call, -0x7464) = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = 0x2b0000;
            r[2].ud[0] = 0x2ab070;
            gpWord(call, -0x7464) = r[2].uw[0];
        }
        word(call, gpWord(call, -0x7464) + 0x8) = 0;
        DC_FIELD(CDataAlloc2, used, call.ram, world().workBuffer) = 0;
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        sq(call.ram, r[2].uw[0], &r[0]); // the zero register
        r[1].ud[0] = 0x1c70000;
        r[4].ud[0] = giftagAD(call.ram).eopByte;
        r[3].ud[0] = 0 + 0x80;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffff7f)) | r[3].ud[0];
        r[1].ud[0] = 0x1c70000;
        giftagAD(call.ram).eopByte = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        r[4].ud[0] = giftagAD(call.ram).nregByte;
        r[3].ud[0] = 0 + 0x10;
        r[2].ud[0] = (r[4].ud[0] & sx(0xffffff0f)) | r[3].ud[0];
        r[1].ud[0] = 0x1c70000;
        giftagAD(call.ram).nregByte = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c70000;
        r[4].ud[0] = giftagAD(call.ram).regsByte;
        r[3].ud[0] = 0 + 0xe;
        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffff0)) | r[3].ud[0];
        r[1].ud[0] = 0x1c70000;
        giftagAD(call.ram).regsByte = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1c80000;
        mgZeroVector(call.ram).x = 0;
        r[1].ud[0] = 0x1c80000;
        mgZeroVector(call.ram).y = 0;
        r[1].ud[0] = 0x1c80000;
        mgZeroVector(call.ram).z = 0;
        r[1].ud[0] = 0x1c80000;
        mgZeroVector(call.ram).w = 0;
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1c80000;
        mgUnitVector(call.ram).x = r[2].uw[0];
        r[1].ud[0] = 0x1c80000;
        mgUnitVector(call.ram).y = r[2].uw[0];
        r[1].ud[0] = 0x1c80000;
        mgUnitVector(call.ram).z = r[2].uw[0];
        r[1].ud[0] = 0x1c80000;
        mgUnitVector(call.ram).w = r[2].uw[0];
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = 0x1c7a6f0;
        r[2].ud[0] = 0x1c80000;
        r[5].ud[0] = 0x1c7a6c0;
        if (call.callGuest(8, 0x121830, 0x12cf9c)) // sceVu0CopyVector
            return;
    L12cf9c:
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = 0x1c7a6e0;
        r[2].ud[0] = 0x1c80000;
        r[5].ud[0] = 0x1c7a6d0;
        if (call.callGuest(8, 0x121830, 0x12cfb4)) // sceVu0CopyVector
            return;
    L12cfb4:
        r[1].ud[0] = 0x1c80000;
        mgZeroVector2(call.ram).w = 0x3f800000;
        r[1].ud[0] = 0x1c80000;
        mgUnitVector2(call.ram).w = 0;
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = 0x1c7a700;
        if (call.callGuest(8, 0x1218a8, 0x12cfd8)) // sceVu0UnitMatrix
            return;
    L12cfd8:
        r[2].ud[0] = 0x1c80000;
        r[4].ud[0] = 0x1c7a740;
        if (call.callGuest(8, 0x1218a8, 0x12cfe8)) // sceVu0UnitMatrix
            return;
    L12cfe8:
        r[1].ud[0] = 0x1c80000;
        mgZeroMatrix(call.ram).m00 = 0;
        r[1].ud[0] = 0x1c80000;
        mgZeroMatrix(call.ram).m11 = 0;
        r[1].ud[0] = 0x1c80000;
        mgZeroMatrix(call.ram).m22 = 0;
        r[1].ud[0] = 0x1c80000;
        mgZeroMatrix(call.ram).m33 = 0;
        r[2].ud[0] = sx(world().mgClearBackFlag);
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1c70000;
            r[4].ud[0] = mgDBuff(call.ram).clearR0;
            r[1].ud[0] = 0x1c70000;
            r[5].ud[0] = mgDBuff(call.ram).clearG0;
            r[1].ud[0] = 0x1c70000;
            r[6].ud[0] = mgDBuff(call.ram).clearB0;
            r[1].ud[0] = 0x1c70000;
            r[7].ud[0] = mgDBuff(call.ram).clearA0;
            if (call.callGuest(8, 0x130000, 0x12d03c)) // MGClearScreen
                return;
        L12d03c:
        }
        else
        {
            r[4] = {};
            if (call.callGuest(8, 0x12fd30, 0x12d050)) // MGClearZBuffer
                return;
        }
    L12d050:
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x12cd90, 0x12cdc8, 0x12cde4, 0x12ce00, 0x12ce1c, 0x12ce30, 0x12ce44, 0x12ce58, 0x12ce6c, 0x12cf9c,
               0x12cfb4, 0x12cfd8, 0x12cfe8, 0x12d03c, 0x12d050);
}
