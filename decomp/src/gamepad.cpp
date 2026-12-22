// CGamePad: a pad's state as the game reads it each frame (methods at 0x12b230-0x12b9bc in SCUS_971.11), and the
// analog sticks' calibration; pad_button_read, its last buttons native (world.h: padLastButtons).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    DC_FUNCTION(0x12ad70, "UpDate__8CGamePadFv", void, CGamePad_UpDate, (Pointer<decomp::CGamePad> self))
    {
        World &w = world();
        if (!w.padCountSet)
        {
            w.padRepeatCount = 0;
            w.padCountSet = 1;
        }
        int i = self.address + 4;
        int i2 = self.address + 156;
        int i3 = 19;
        do
        {
            int n = *Pointer<uint32_t>(i);
            i += 4;
            i3--;
            *Pointer<uint32_t>(i2) = n;
            i2 += 4;
        } while (turn(i3 > 0));
        read_pad(self.address + 4, 0, 0);
        int i4 = self.address + 80;
        int i5 = self.address + 232;
        int i6 = 19;
        do
        {
            int n2 = *Pointer<uint32_t>(i4);
            i4 += 4;
            i6--;
            *Pointer<uint32_t>(i5) = n2;
            i5 += 4;
        } while (turn(i6 > 0));
        read_pad(self.address + 80, 1, 0);
        for (int i7 = 0; turn(i7 < 2); i7++)
        {
            int menuMode = Pointer<decomp::CGamePad>((i7 << 2) + self.address)->menuMode;
            if (menuMode < 0)
                menuMode = 0;
            if (menuMode > 0)
            {
                if (menuMode < CGamePad_GetLX(self))
                {
                    int n3 = (((((i7 << 3) + i7) << 1) + i7) << 2) + self.address;
                    Pointer<PadStatus>(n3 + 4)->buttons |= 8192;
                }
                int lX = CGamePad_GetLX(self);
                int n4 = 0 - menuMode;
                if (lX < n4)
                {
                    int n5 = (((((i7 << 3) + i7) << 1) + i7) << 2) + self.address;
                    Pointer<PadStatus>(n5 + 4)->buttons |= 32768;
                }
                if (menuMode < CGamePad_GetLY(self))
                {
                    int n6 = (((((i7 << 3) + i7) << 1) + i7) << 2) + self.address;
                    Pointer<PadStatus>(n6 + 4)->buttons |= 16384;
                }
                if (CGamePad_GetLY(self) < n4)
                {
                    int n7 = (((((i7 << 3) + i7) << 1) + i7) << 2) + self.address;
                    Pointer<PadStatus>(n7 + 4)->buttons |= 4096;
                }
            }
        }
        int n8 = 1;
        Pointer<AutoRepeat> autoRepeat(self.address + 324);
        int i8 = 0;
        while (turn(i8 < 32))
        {
            int mask = Member(CGamePad, repeats[0].mask, uint32_t(autoRepeat.address));
            if (mask & n8)
            {
                if (!(n8 & (self->pads[0].buttons & mask)))
                {
                    autoRepeat->counts[i8] = 0;
                    Member(CGamePad, repeats[0].repeating, uint32_t(autoRepeat.address + 4)) &= ~n8;
                }
                else
                {
                    Pointer<AutoRepeat> autoRepeat2((i8 << 2) + autoRepeat.address);
                    autoRepeat2->counts[0]++;
                    if (int(autoRepeat2->counts[0]) >= int(autoRepeat2->delays[0]))
                        Member(CGamePad, repeats[0].repeating, uint32_t(autoRepeat.address + 4)) |= n8;
                }
                Pointer<AutoRepeat> autoRepeat3((i8 << 2) + autoRepeat.address);
                int n9 = autoRepeat3.address + 8;
                if (int(autoRepeat3->counts[0]) < int(autoRepeat3->intervals[0]) ^ 1 && Member(CGamePad, repeats[0].repeating, uint32_t(autoRepeat.address + 4)) & n8)
                {
                    self->pads[0].buttons &= ~n8;
                    Element(AutoRepeat, counts, uint32_t(n9)) = 0;
                }
            }
            i8++;
            n8 = n8 << 1;
        }
        for (int i9 = 0; turn(i9 < 2); i9++)
        {
            int n10 = (((((i9 << 3) + i9) << 1) + i9) << 2) + self.address;
            Pointer<PadStatus> padStatus(n10 + 4);
            int buttons = Pointer<PadStatus>(n10 + 4)->buttons;
            if (buttons & 4096 && buttons & 16384)
                padStatus->buttons &= -20481;
            int buttons2 = padStatus->buttons;
            if (buttons2 & 8192 && buttons2 & 32768)
                padStatus->buttons = buttons2 & -40961;
        }
        self->keyLock2 = 1;
        self->pads[1].buttons = 0;
        self->pads[1].rightX = 128;
        self->pads[1].rightY = 128;
        self->pads[1].leftX = 128;
        self->pads[1].leftY = 128;
        if (self->keyLock2)
        {
            self->pads[1].buttons = 0;
            self->pads[1].rightX = 128;
            self->pads[1].rightY = 128;
            self->pads[1].leftX = 128;
            self->pads[1].leftY = 128;
        }
        w.padRepeatCount = (w.padRepeatCount ^ 1) & 255;
    }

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
    DC_FUNCTION(0x12b370, "GetRX2__8CGamePadFv", int, CGamePad_GetRX2, (Pointer<decomp::CGamePad> self))
    {
        return AxisCalibration(self->pads[1].rightX);
    }

    // CGamePad::GetRY2(): it calls AxisCalibration.
    DC_FUNCTION(0x12b3a0, "GetRY2__8CGamePadFv", int, CGamePad_GetRY2, (Pointer<decomp::CGamePad> self))
    {
        return AxisCalibration(self->pads[1].rightY);
    }

    // CGamePad::GetLX2(): it calls AxisCalibration.
    DC_FUNCTION(0x12b3d0, "GetLX2__8CGamePadFv", int, CGamePad_GetLX2, (Pointer<decomp::CGamePad> self))
    {
        return AxisCalibration(self->pads[1].leftX);
    }

    // CGamePad::GetLY2(): it calls AxisCalibration.
    DC_FUNCTION(0x12b400, "GetLY2__8CGamePadFv", int, CGamePad_GetLY2, (Pointer<decomp::CGamePad> self))
    {
        return AxisCalibration(self->pads[1].leftY);
    }

    // CGamePad::AllOn(): it calls CGamePad::GetRX, CGamePad::GetRY, CGamePad::GetLX, CGamePad::GetLY, CGamePad::GetRX2,
    // CGamePad::GetRY2, CGamePad::GetLX2, CGamePad::GetLY2.
    DC_FUNCTION(0x12b430, "AllOn__8CGamePadFv", int, CGamePad_AllOn, (Pointer<decomp::CGamePad> self))
    {
        int n = self->pads[1].buttons | self->pads[0].buttons | CGamePad_GetRX(self);
        int n2 = n | CGamePad_GetRY(self);
        int n3 = CGamePad_GetLX(self) | n2;
        int n4 = CGamePad_GetLY(self) | n3;
        int n5 = CGamePad_GetRX2(self) | n4;
        int n6 = CGamePad_GetRY2(self) | n5;
        int n7 = CGamePad_GetLX2(self) | n6;
        return CGamePad_GetLY2(self) | n7;
    }

    // CGamePad::CancelAutoRepeat(int): a leaf (no calls).
    DC_FUNCTION(0x12b4f0, "CancelAutoRepeat__8CGamePadFi", void, CGamePad_CancelAutoRepeat, (int self, int a1))
    {
        int n = 1;
        int n2 = self + 324;
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            if (a1 & n)
            {
                uint64_t n3 = ~uint64_t(n);
                Member(CGamePad, repeats[0].mask, uint32_t(n2)) &= int(n3);
                Member(CGamePad, repeats[0].repeating, uint32_t(n2 + 4)) &= int(n3);
                int n4 = (i << 2) + n2;
                *Pointer<uint32_t>(n4 + 8) = 0;
                *Pointer<uint32_t>(n4 + 136) = 0;
                *Pointer<uint32_t>(n4 + 264) = 0;
            }
            i++;
            n = n << 1;
        }
    }

    // CGamePad::SetAutoRepeat(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x12b560, "SetAutoRepeat__8CGamePadFiii", void, CGamePad_SetAutoRepeat, (int self, int a1, int a2, int a3))
    {
        int n = 1;
        int n2 = self + 324;
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            int mask = Member(CGamePad, repeats[0].mask, uint32_t(n2));
            if (!(mask & n) && a1 & n)
            {
                Member(CGamePad, repeats[0].mask, uint32_t(n2)) = mask | n;
                Member(CGamePad, repeats[0].repeating, uint32_t(n2 + 4)) &= ~n;
                int n3 = (i << 2) + n2;
                *Pointer<uint32_t>(n3 + 8) = 0;
                *Pointer<uint32_t>(n3 + 136) = a2;
                *Pointer<uint32_t>(n3 + 264) = a3;
            }
            i++;
            n = n << 1;
        }
    }

    // CGamePad::KeyLock(int): a leaf (no calls).
    DC_FUNCTION(0x12b5e0, "KeyLock__8CGamePadFi", void, CGamePad_KeyLock, (Pointer<decomp::CGamePad> self, int a1))
    {
        self->keyLock = a1;
    }

    // CGamePad::KeyLock2(int): a leaf (no calls).
    DC_FUNCTION(0x12b5f0, "KeyLock2__8CGamePadFi", void, CGamePad_KeyLock2, (Pointer<decomp::CGamePad> self, int a1))
    {
        self->keyLock2 = a1;
    }

    // CGamePad::GetPadOn(): a leaf (no calls).
    DC_FUNCTION(0x12b600, "GetPadOn__8CGamePadFv", int, CGamePad_GetPadOn, (Pointer<decomp::CGamePad> self))
    {
        if (self->keyLock)
            return 0;
        return self->pads[0].buttons;
    }

    // CGamePad::GetPadDown(): a leaf (no calls).
    DC_FUNCTION(0x12b630, "GetPadDown__8CGamePadFv", int, CGamePad_GetPadDown, (Pointer<decomp::CGamePad> self))
    {
        if (self->keyLock)
            return 0;
        return self->pads[0].buttons & ~int(self->padsBefore[0].buttons);
    }

    // CGamePad::GetPadUp(): a leaf (no calls).
    DC_FUNCTION(0x12b660, "GetPadUp__8CGamePadFv", int, CGamePad_GetPadUp, (Pointer<decomp::CGamePad> self))
    {
        if (self->keyLock)
            return 0;
        return ~int(self->pads[0].buttons) & self->padsBefore[0].buttons;
    }

    // CGamePad::GetLXf2(): it calls CGamePad::GetLX2.
    DC_FUNCTION(0x12b790, "GetLXf2__8CGamePadFv", int, CGamePad_GetLXf2, (int self))
    {
        return 0x43000000;
    }

    // CGamePad::GetLYf2(): it calls CGamePad::GetLY2.
    DC_FUNCTION(0x12b7d0, "GetLYf2__8CGamePadFv", int, CGamePad_GetLYf2, (int self))
    {
        return 0x43000000;
    }

    // CGamePad::AutoRepeatOff(): it calls CGamePad::CancelAutoRepeat.
    DC_FUNCTION(0x12b8f0, "AutoRepeatOff__8CGamePadFv", void, CGamePad_AutoRepeatOff, (int self))
    {
        CGamePad_CancelAutoRepeat(self, -1);
    }

    // CGamePad::MenuModeOn(int): a leaf (no calls).
    DC_FUNCTION(0x12b920, "MenuModeOn__8CGamePadFi", void, CGamePad_MenuModeOn, (Pointer<decomp::CGamePad> self, int a1))
    {
        self->menuMode = a1;
    }

    // CGamePad::MenuModeOff(): a leaf (no calls).
    DC_FUNCTION(0x12b930, "MenuModeOff__8CGamePadFv", void, CGamePad_MenuModeOff, (Pointer<decomp::CGamePad> self))
    {
        self->menuMode = 0;
    }

    // CGamePad::SetVibration(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x12b940, "SetVibration__8CGamePadFiii", void, CGamePad_SetVibration, (Pointer<decomp::CGamePad> self, int a1, int a2, int a3))
    {
        if (!self->vibration)
            return;
        if (a1 < 0)
            return;
        if (a1 >= 2)
            return;
        if (a3 < 0)
            return;
        if (a3 >= 1201)
            return;
        *Pointer<uint32_t>((a1 << 2) + self.address + 56) = a3;
        if (!a1)
            a2 = a2;
        *Pointer<uint8_t>(a1 + self.address + 44) = a2;
    }

    // CGamePad::StopVibration(): it calls CGamePad::SetVibration, CGamePad::Step.
    DC_FUNCTION(0x12b9c0, "StopVibration__8CGamePadFv", int, CGamePad_StopVibration, (int self))
    {
        CGamePad_SetVibration(self, 0, 0, 0);
        CGamePad_SetVibration(self, 1, 0, 0);
        return CGamePad_Step(self);
    }

    // CSpriteTable::AddTable(int, int, MG_SPRITE *, int, int): it calls CSpriteTable::GetNext.
    DC_FUNCTION(0x12be90, "AddTable__12CSpriteTableFiiP9MG_SPRITEii", void, CSpriteTable_AddTable, (Pointer<CSpriteTable> self, int a1, int a2, Pointer<MgSprite> a3, int a4, int a5))
    {
        if (a4 < 0)
            a4 = 0;
        int count = self->count;
        if (a4 >= count)
            a4 = count - 1;
        Pointer<CSpriteTable> spriteTable2((a4 << 2) + self.address);
        int n = spriteTable2.address + 76;
        Pointer<SpriteTableEntry> tails(spriteTable2->tails[0]);
        if (!tails)
            return;
        tails->tex0 = a3->tex0;
        tails->x = a1;
        tails->y = a2;
        tails->width = a3->width;
        tails->height = a3->height;
        tails->u = a3->u;
        tails->v = a3->v;
        tails->texWidth = a3->width;
        tails->texHeight = a3->height;
        tails->red = a3->red;
        tails->green = a3->green;
        tails->blue = a3->blue;
        tails->alpha = a3->alpha;
        if (a5 & 1)
            tails->x -= int16_t(tails->width);
        if (a5 & 2)
            tails->y -= int16_t(tails->height);
        if (a5 & 4)
            tails->x -= int16_t(int16_t(tails->width) >> 1);
        if (a5 & 8)
            tails->y -= int16_t(int16_t(tails->height) >> 1);
        tails->next = CSpriteTable_GetNext(self);
        Element(CSpriteTable, tails, uint32_t(n)) = tails->next;
    }

    // CSpriteTable::AddTable(int, int, sceGsTex0 *, RECT *, int, int): it calls CSpriteTable::AddTable.
    DC_FUNCTION(0x12bff0, "AddTable__12CSpriteTableFiiP9sceGsTex0P4RECTii", void, CSpriteTable_AddTable2, (int self, int a1, int a2, Pointer<GsTex0Reg> a3, Pointer<ScreenRect> a4, int a5, int a6))
    {
        Frame<0x40> frame;
        Pointer<MgSprite> mgSprite(frame + 0x10);
        mgSprite->tex0 = a3->value;
        int n = frame + 0x18;
        Float y = asFloat(a4->y);
        Float width = asFloat(a4->width);
        Float height = asFloat(a4->height);
        Member(MgSprite, u, uint32_t(n)) = a4->x;
        Member(MgSprite, v, uint32_t(n + 4)) = y.bits;
        Member(MgSprite, width, uint32_t(n + 8)) = width.bits;
        Member(MgSprite, height, uint32_t(n + 12)) = height.bits;
        Member(MgSprite, red, frame + 0x28) = 128;
        Member(MgSprite, green, frame + 0x29) = 128;
        Member(MgSprite, blue, frame + 0x2a) = 128;
        Member(MgSprite, alpha, frame + 0x2b) = 128;
        CSpriteTable_AddTable(self, a1, a2, mgSprite, a5, a6);
    }

    // CSpriteTable::Initialize(SPRITE_TABLE *, int, int): it calls CSpriteTable::ClearPointer.
    DC_FUNCTION(0x12c060, "Initialize__12CSpriteTableFP12SPRITE_TABLEii", void, CSpriteTable_Initialize, (Pointer<CSpriteTable> self, int a1, int a2, int a3))
    {
        self->count = a3;
        if (int(self->count) >= 17)
            self->count = 16;
        self->entries = a1;
        self->entryCount = a2;
        self->entriesEnd = a1 + (((a2 << 3) - a2) << 3);
        CSpriteTable_ClearPointer(self);
    }

    // CSpriteTable::GetNext(): a leaf (no calls).
    DC_FUNCTION(0x12c0c0, "GetNext__12CSpriteTableFv", int, CSpriteTable_GetNext, (Pointer<CSpriteTable> self))
    {
        int nextFree = self->nextFree;
        if (uint32_t(nextFree) >= self->entriesEnd)
            return 0;
        self->nextFree = nextFree + 56;
        return nextFree;
    }

    // CSpriteTable::ClearPointer(): it calls CSpriteTable::GetNext.
    DC_FUNCTION(0x12c0f0, "ClearPointer__12CSpriteTableFv", void, CSpriteTable_ClearPointer, (Pointer<CSpriteTable> self))
    {
        self->nextFree = self->entries;
        int i = 0;
        for (;;)
        {
            if (i >= int(self->count))
                return;
            loopTurned();
            int next = CSpriteTable_GetNext(self);
            Pointer<CSpriteTable> spriteTable2((i << 2) + self.address);
            spriteTable2->heads[0] = next;
            *Pointer<uint32_t>(spriteTable2->heads[0] + 48) = 0;
            spriteTable2->tails[0] = spriteTable2->heads[0];
            i++;
        }
    }

    // MGGetVSyncCount(): a leaf (no calls).
    DC_FUNCTION(0x12c210, "MGGetVSyncCount__Fv", int, MGGetVSyncCount, ())
    {
        return world().vcount;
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
    DC_FUNCTION(0x12a900, "read_pad__FP10PAD_STATUSii", int, read_pad, (Pointer<PadStatus> a0, int a1, int a2))
    {
        int n, n2, n3, n4, n5, n6, phase, i, padState, pad_button_read2;
        int lastReadMode, padState2, at_11ff402, padId;
        n = a0.address + 20;
        n2 = a0.address + 24;
        n3 = a0.address + 28;
        n4 = a0.address + 32;
        n5 = a0.address + 36;
        Member(PadStatus, padState, uint32_t(n2)) = at_11fb60(a1, a2);
        if (!Member(PadStatus, padState, uint32_t(n2)))
            Member(PadStatus, phase, uint32_t(n)) = 0;
        n6 = 0;
        phase = Member(PadStatus, phase, uint32_t(n));
        if (phase == 71)
        {
            if (at_11fb60(a1, a2) != 5)
                Member(PadStatus, phase, uint32_t(n)) = 99;
        }
        else if (phase == 70)
        {
            if (!at_11fd00(a1, a2, -1, 0))
                Member(PadStatus, phase, uint32_t(n)) = 99;
            a0->actAlign0 = 0;
            a0->actAlign1 = 1;
            for (i = 2; turn(i < 6); i++)
                *Pointer<uint8_t>(i + a0.address + 46) = 255;
            if (at_120190(a1, a2, a0.address + 46))
                Member(PadStatus, phase, uint32_t(n))++;
        }
        else if (phase == 42)
        {
            if (at_11fb60(a1, a2) != 5)
                Member(PadStatus, phase, uint32_t(n)) = 0;
        }
        else
        {
            if (phase != 41)
            {
                if (phase != 40)
                {
                    if (phase)
                    {
                        padState = Member(PadStatus, padState, uint32_t(n2));
                        if (padState != 6 && padState != 2)
                            goto L1;
                        pad_button_read2 = pad_button_read(a0, a1, a2);
                        Member(PadStatus, readMode, uint32_t(n4)) = pad_button_read2;
                        if (!pad_button_read2)
                            goto L1;
                        lastReadMode = Member(PadStatus, lastReadMode, uint32_t(n5));
                        if (lastReadMode && Member(PadStatus, readMode, uint32_t(n4)) != lastReadMode)
                        {
                            Member(PadStatus, lastReadMode, uint32_t(n5)) = 0;
                            Member(PadStatus, phase, uint32_t(n)) = 0;
                        }
                        else
                            n6 = 1;
                        Member(PadStatus, lastReadMode, uint32_t(n5)) = Member(PadStatus, readMode, uint32_t(n4));
                        goto L1;
                    }
                    padState2 = Member(PadStatus, padState, uint32_t(n2));
                    if (padState2 != 6 && padState2 != 2)
                        goto L1;
                    at_11ff402 = at_11ff40(a1, a2, 1, 0);
                    if (!at_11ff402)
                        goto L1;
                    Member(PadStatus, padId, uint32_t(n3)) = at_11ff40(a1, a2, 2, 0);
                    padId = Member(PadStatus, padId, uint32_t(n3));
                    if (padId > 0)
                        at_11ff402 = padId;
                    if (at_11ff402 == 768)
                    {
                        Member(PadStatus, phase, uint32_t(n)) = 99;
                        goto L1;
                    }
                    if (at_11ff402 == 256)
                    {
                        Member(PadStatus, phase, uint32_t(n)) = 99;
                        goto L1;
                    }
                    if (at_11ff402 == 7)
                    {
                        Member(PadStatus, phase, uint32_t(n)) = 70;
                        goto L1;
                    }
                    if (at_11ff402 == 6)
                    {
                        Member(PadStatus, phase, uint32_t(n)) = 99;
                        goto L1;
                    }
                    if (at_11ff402 == 5)
                    {
                        Member(PadStatus, phase, uint32_t(n)) = 99;
                        goto L1;
                    }
                    if (at_11ff402 != 4)
                    {
                        Member(PadStatus, phase, uint32_t(n)) = 99;
                        goto L1;
                    }
                    Member(PadStatus, phase, uint32_t(n)) = 40;
                    goto L1;
                }
                if (!at_11ff40(a1, a2, 2, 0))
                {
                    Member(PadStatus, phase, uint32_t(n)) = 99;
                    goto L1;
                }
                Member(PadStatus, phase, uint32_t(n))++;
            }
            if (at_120078(a1, a2, 1, 3) == 1)
                Member(PadStatus, phase, uint32_t(n))++;
        }
    L1:
        if (!n6)
        {
            a0->buttons = 0;
            a0->leftY = 128;
            a0->leftX = 128;
            a0->rightY = 128;
            a0->rightX = 128;
        }
        if (Member(PadStatus, readMode, uint32_t(n4)) != 4)
            return 0;
        a0->leftY = 128;
        a0->leftX = 128;
        a0->rightY = 128;
        a0->rightX = 128;
        return 0;
    }
    DC_REPLACED(0x12a900);

    // CGamePad::Step(): it calls scePadSetActDirect.
    DC_FUNCTION(0x12b140, "Step__8CGamePadFv", int, CGamePad_Step, (Pointer<decomp::CGamePad> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 2)
                return at_120130(0, 0, self.address + 44);
            loopTurned();
            if (!self->vibration)
            {
                Pointer<PadStatus> padStatus((((((i << 3) + i) << 1) + i) << 2) + self.address);
                padStatus->motors[4] = 0;
                padStatus->motors[5] = 0;
            }
            int n = ((((i << 3) + i) << 1) + i) << 2;
            Pointer<PadStatus> padStatus2(n + self.address);
            int n2 = padStatus2.address + 56;
            if (int(padStatus2->motorTimers[1]) > 0)
                Member(PadStatus, motorTimers[0], uint32_t(n2))--;
            else
            {
                Member(PadStatus, motorTimers[0], uint32_t(n2)) = 0;
                padStatus2->motors[4] = 0;
            }
            Pointer<PadStatus> padStatus3(n + self.address);
            int n3 = padStatus3.address + 60;
            if (int(padStatus3->motorTimers[2]) > 0)
                Member(PadStatus, motorTimers[1], uint32_t(n3))--;
            else
            {
                Member(PadStatus, motorTimers[1], uint32_t(n3)) = 0;
                padStatus3->motors[5] = 0;
            }
            i++;
        }
    }
    DC_REPLACED(0x12b140);

    // CSpriteTable::DrawTable(): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12ba20, "DrawTable__12CSpriteTableFv", int, CSpriteTable_DrawTable, (Pointer<CSpriteTable> self))
    {
        Frame<0xe0> frame;
        int i = 0;
        int vif1Packet = GetVif1Packet();
        *Pointer<uint64_t>(frame + 0xc0) = *Pointer<uint64_t>(0x2a23e8);
        *Pointer<uint64_t>(frame + 0xc8) = *Pointer<uint64_t>(0x2a23d8);
        Pointer<GsTestFields>(frame + 0xc8)->alphaTest &= -2;
        Member(GsTestFields, alphaFail, frame + 0xc9) &= -65;
        int n = frame + 0xca;
        Member(GsTestFields, depthTest, uint32_t(n)) = (Member(GsTestFields, depthTest, uint32_t(n)) & -2) | 1;
        Member(GsTestFields, depthTest, uint32_t(n)) = (Member(GsTestFields, depthTest, uint32_t(n)) & -7) | 2;
        *Pointer<uint64_t>(frame + 0xd0) = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0xd4) = (Member(GsZbufFields, mask, frame + 0xd4) & -2) | 1;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *Pointer<Quad>(0x1c752c0));
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 66, *Pointer<uint64_t>(frame + 0xc0));
        sceVif1PkAddGsAD(vif1Packet, 71, *Pointer<uint64_t>(frame + 0xc8));
        sceVif1PkAddGsAD(vif1Packet, 78, *Pointer<uint64_t>(frame + 0xd0));
        sceVif1PkAddGsAD(vif1Packet, 20, 1);
        sceVif1PkAddGsAD(vif1Packet, 0, 342);
        int i2 = 0;
        int x;
        int y;
        int n3;
        int n4;
        for (int i3 = self->count - 1; turn(i3 >= 0); i3--)
        {
            int n2 = i3 << 2;
            Pointer<SpriteTableEntry> heads(Pointer<CSpriteTable>(n2 + self.address)->heads[0]);
            while (turn(heads.address != Pointer<CSpriteTable>(n2 + self.address)->tails[0]))
            {
                *Pointer<uint32_t>(frame + 0xdc) = 0x3f800000;
                sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xdc)) << 32) | ((uint64_t(int16_t(heads->alpha)) << 24) | ((uint64_t(int16_t(heads->blue)) << 16) | (uint64_t(int16_t(heads->red)) | (uint64_t(int16_t(heads->green)) << 8)))));
                sceVif1PkAddGsAD(vif1Packet, 6, heads->tex0);
                x = int16_t(heads->x);
                y = int16_t(heads->y);
                n3 = ((x + int16_t(heads->width)) << 4) + 27647;
                n4 = (((y + int16_t(heads->height)) << 4) >> 1) + 30975;
                sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(int16_t(heads->u) << 4) | (uint64_t(int16_t(heads->v) << 4) << 16));
                sceVif1PkAddGsAD(vif1Packet, 12, uint64_t((x << 4) + 27648) | (uint64_t(((y << 4) >> 1) + 30976) << 16));
                sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((int16_t(heads->u) + int16_t(heads->texWidth)) << 4) | (uint64_t((int16_t(heads->v) + int16_t(heads->texHeight)) << 4) << 16));
                sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(n3) | (uint64_t(n4) << 16));
                sceVif1PkAddGsAD(vif1Packet, 63, 0);
                heads = Pointer<SpriteTableEntry>(heads->next);
                i++;
                i2++;
                if (i >= 129)
                {
                    i = 0;
                    sceVif1PkCloseGifTag(vif1Packet);
                    sceVif1PkCloseDirectCode(vif1Packet);
                    sceVif1PkCnt(vif1Packet, 0);
                    sceVif1PkOpenDirectCode(vif1Packet, 0);
                    sceVif1PkOpenGifTag(vif1Packet, *Pointer<Quad>(0x1c752c0));
                    sceVif1PkAddGsAD(vif1Packet, 0, 342);
                }
            }
        }
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 66, *Pointer<uint64_t>(0x2a23e8));
        sceVif1PkAddGsAD(vif1Packet, 71, *Pointer<uint64_t>(0x2a23d8));
        sceVif1PkAddGsAD(vif1Packet, 78, *Pointer<uint64_t>(0x2a23e0));
        sceVif1PkCloseGifTag(vif1Packet);
        return sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12ba20);

    // MGInitVif1Packet(...): it calls sceVif1PkInit, sceVif1PkReset.
    DC_FUNCTION(0x12c720, "MGInitVif1Packet__FP1P1", int, MGInitVif1Packet, (int a0, int a1))
    {
        *Pointer<uint32_t>(0x2a23f8) = a0;
        *Pointer<uint32_t>(0x2a23fc) = a1;
        int n = *Pointer<uint32_t>(0x2a23f8);
        int i = n & 3;
        if (n < 0 && i)
            i -= 4;
        if (i)
            *Pointer<uint32_t>(0x2a23f8) += (4 - i) << 2;
        int n2 = *Pointer<uint32_t>(0x2a23fc);
        int i2 = n2 & 3;
        if (n2 < 0 && i2)
            i2 -= 4;
        if (!i2)
            return n2;
        int n3 = *Pointer<uint32_t>(0x2a23fc) + ((4 - i2) << 2);
        *Pointer<uint32_t>(0x2a23fc) = n3;
        return n3;
    }
    DC_REPLACED(0x12c720);

    // StoreImage(): it calls printf, strcpy, sprintf, sceOpen, sceGsSetHalfOffset, FlushCache, sceGsSwapDBuff,
    // sceGsSyncPath and others.
    DC_FUNCTION(0x12c800, "StoreImage__Fv", int, StoreImage, ())
    {
        Frame<0x140> frame;
        if (!*Pointer<uint8_t>(0x2a2418))
        {
            *Pointer<uint32_t>(0x2a2414) = 0;
            *Pointer<uint8_t>(0x2a2418) = 1;
        }
        *Pointer<uint32_t>(0x2a2410) = 1;
        int n = (*Pointer<uint32_t>(0x2a23b0) << 5) + 0x1c7a780;
        at_104698(0x298e08);
        int n2 = *Pointer<uint32_t>(0x2a2410);
        int i = n2 & 1;
        if (n2 < 0 && i)
            i -= 2;
        int at_117e182 = 0;
        if (i)
        {
            at_105568(frame + 0xc0);
            ++*Pointer<uint32_t>(0x2a2414);
            at_105058(frame + 0x40, 0x298e38);
            int i2 = frame + 0x40;
            for (;;)
            {
                int n3 = int8_t(*Pointer<uint8_t>(i2));
                if (!n3)
                    break;
                loopTurned();
                if (int8_t(n3) == 32)
                    *Pointer<uint8_t>(i2) = 48;
                i2++;
            }
            at_117e182 = at_117e18(frame + 0x40, 1538);
        }
        sceGsSetHalfOffset(0x1c75330, 2048, 2048, 0);
        sceGsSetHalfOffset(0x1c75420, 2048, 2048, 0);
        at_1145a0(0);
        sceGsSwapDBuff(0x1c752d0, *Pointer<uint32_t>(0x2a23b0));
        at_1145a0(0);
        at_112f98(0, 0);
        int n4 = *Pointer<uint32_t>(0x2a23b8);
        *Pointer<uint8_t>(n4) = (*Pointer<uint8_t>(n4) & -65) | 64;
        at_10c6f8(*Pointer<uint32_t>(0x2a23b8), *Pointer<uint32_t>(n + 4));
        at_112f98(0, 0);
        int n5 = (*Pointer<uint32_t>(0x2a23b0) ^ 1) & 255;
        int n6 = (n5 << 3) - n5;
        at_113498(0x1c7a7c0, int16_t((n6 + (n6 << 2)) << 6), 10, 0, 0, 0, 640, 224);
        at_1145a0(0);
        int n7 = *Pointer<uint32_t>(0x2a2410);
        int i3 = n7 & 1;
        if (n7 < 0 && i3)
            i3 -= 2;
        if (i3)
            at_113758(0x1c7a7c0, 0x2100000);
        else
            at_113758(0x1c7a7c0, 0x2300000);
        at_112f98(0, 0);
        sceGsSetHalfOffset(0x1c75330, 2048, 2048, 1);
        sceGsSetHalfOffset(0x1c75420, 2048, 2048, 1);
        at_1145a0(0);
        at_112f98(0, 0);
        sceGsSwapDBuff(0x1c752d0, *Pointer<uint32_t>(0x2a23b0));
        at_1145a0(0);
        at_112f98(0, 0);
        int n8 = *Pointer<uint32_t>(0x2a23b8);
        *Pointer<uint8_t>(n8) = (*Pointer<uint8_t>(n8) & -65) | 64;
        at_10c6f8(*Pointer<uint32_t>(0x2a23b8), *Pointer<uint32_t>(n + 4));
        at_112f98(0, 0);
        int n9 = (*Pointer<uint32_t>(0x2a23b0) ^ 1) & 255;
        int n10 = (n9 << 3) - n9;
        at_113498(0x1c7a7c0, int16_t((n10 + (n10 << 2)) << 6), 10, 0, 0, 0, 640, 224);
        at_1145a0(0);
        int n11 = *Pointer<uint32_t>(0x2a2410);
        int i4 = n11 & 1;
        if (n11 < 0 && i4)
            i4 -= 2;
        if (i4)
            at_113758(0x1c7a7c0, 0x2200000);
        else
            at_113758(0x1c7a7c0, 0x2400000);
        int at_112f982 = at_112f98(0, 0);
        int n12 = *Pointer<uint32_t>(0x2a2410);
        int i5 = n12 & 1;
        if (n12 < 0 && i5)
            i5 -= 2;
        if (i5)
        {
            at_112f982 = at_118460(at_117e182, 0x250b40, 18);
            int n17;
            int n18;
            int n19;
            int n20;
            int n21;
            int n22;
            for (int i6 = 0; turn(i6 < 224); i6++)
            {
                int n13 = 223 - i6;
                int n14 = ((((n13 << 2) + n13) << 7) >> 2) << 4;
                int n15 = n14 + 0x2100000;
                int n16 = n14 + 0x2200000;
                int i7 = 0;
                for (int i8 = 0; turn(i8 < 2560); i8 += 4)
                {
                    n17 = n15 + i8;
                    n18 = *Pointer<uint8_t>(n17);
                    *Pointer<uint8_t>(n17) = *Pointer<uint8_t>(n17 + 2);
                    *Pointer<uint8_t>(n17 + 2) = n18;
                    n19 = n16 + i8;
                    n20 = *Pointer<uint8_t>(n19);
                    *Pointer<uint8_t>(n19) = *Pointer<uint8_t>(n19 + 2);
                    *Pointer<uint8_t>(n19 + 2) = n20;
                    n21 = n15 + i7;
                    *Pointer<uint8_t>(n21) = *Pointer<uint8_t>(n17);
                    *Pointer<uint8_t>(n21 + 1) = *Pointer<uint8_t>(n17 + 1);
                    *Pointer<uint8_t>(n21 + 2) = *Pointer<uint8_t>(n17 + 2);
                    n22 = n16 + i7;
                    *Pointer<uint8_t>(n22) = *Pointer<uint8_t>(n19);
                    *Pointer<uint8_t>(n22 + 1) = *Pointer<uint8_t>(n19 + 1);
                    *Pointer<uint8_t>(n22 + 2) = *Pointer<uint8_t>(n19 + 2);
                    i7 += 3;
                }
                at_118460(at_117e182, n16, 1920);
                at_112f982 = at_118460(at_117e182, n15, 1920);
            }
        }
        int n23 = *Pointer<uint32_t>(0x2a2410);
        int i9 = n23 & 1;
        if (n23 < 0 && i9)
            i9 -= 2;
        if (i9)
            at_112f982 = at_117fd8(at_117e182);
        ++*Pointer<uint32_t>(0x2a2410);
        return at_112f982;
    }
    DC_REPLACED(0x12c800);

    // MGBeginFrame(): it calls fptosi, sceVu0CopyVector, sceVu0UnitMatrix, MGClearScreen, MGClearZBuffer.
    DC_FUNCTION(0x12cd90, "MGBeginFrame__Fv", int, MGBeginFrame, ())
    {
        World &w = world();
        w.hCount = 0;
        Float red = asFloat(mgBackColor().red);
        mgDBuff().clearR0 = fptosi(red);
        Float green = asFloat(mgBackColor().green);
        mgDBuff().clearG0 = fptosi(green);
        Float blue = asFloat(mgBackColor().blue);
        mgDBuff().clearB0 = fptosi(blue);
        Float alpha = asFloat(mgBackColor().alpha);
        mgDBuff().clearA0 = fptosi(alpha);
        mgDBuff().clearR1 = fptosi(red);
        mgDBuff().clearG1 = fptosi(green);
        mgDBuff().clearB1 = fptosi(blue);
        mgDBuff().clearA1 = fptosi(alpha);
        if (*Pointer<uint32_t>(0x2a23b0))
            *Pointer<uint32_t>(0x2a238c) = 0x2ab060;
        else
            *Pointer<uint32_t>(0x2a238c) = 0x2ab070;
        *Pointer<uint32_t>(*Pointer<uint32_t>(0x2a238c) + 8) = 0;
        Pointer<CDataAlloc2>(w.workBuffer)->used = 0;
        *Pointer<Quad>(0x1c752c0) = Quad{};
        giftagAD().eopByte = (giftagAD().eopByte & -129) | 128;
        giftagAD().nregByte = (giftagAD().nregByte & -241) | 16;
        giftagAD().regsByte = (giftagAD().regsByte & -16) | 14;
        mgZeroVector().x = 0;
        mgZeroVector().y = 0;
        mgZeroVector().z = 0;
        mgZeroVector().w = 0;
        mgUnitVector().x = Float(1.0f).bits;
        mgUnitVector().y = Float(1.0f).bits;
        mgUnitVector().z = Float(1.0f).bits;
        mgUnitVector().w = Float(1.0f).bits;
        sceVu0CopyVector(0x1c7a6f0, 0x1c7a6c0);
        sceVu0CopyVector(0x1c7a6e0, 0x1c7a6d0);
        mgZeroVector2().w = Float(1.0f).bits;
        mgUnitVector2().w = 0;
        sceVu0UnitMatrix(0x1c7a700);
        sceVu0UnitMatrix(0x1c7a740);
        mgZeroMatrix().m00 = 0;
        mgZeroMatrix().m11 = 0;
        mgZeroMatrix().m22 = 0;
        mgZeroMatrix().m33 = 0;
        int mGClearScreen;
        if (w.mgClearBackFlag)
            mGClearScreen = MGClearScreen(mgDBuff().clearR0, mgDBuff().clearG0, mgDBuff().clearB0, mgDBuff().clearA0);
        else
            mGClearScreen = MGClearZBuffer(0);
        return mGClearScreen;
    }
}
