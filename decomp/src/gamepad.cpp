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
    DC_FUNCTION(0x12b230, "AxisCalibration__Fi", int, AxisCalibration, (int a0))
    {
        int n = a0 - 128;
        int n2;
        if (n >= 50)
            n2 = (n - 49) * 128 / 78;
        else if (n < -49)
            n2 = (n + 50) * 128 / 78;
        else
            n2 = 0;
        int n3 = n2;
        int n4 = a0 - 128;
        return n3;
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
    DC_FUNCTION(0x12b2b0, "GetRX__8CGamePadFv", int, CGamePad_GetRX, (Pointer<CGamePad> self))
    {
        return AxisCalibration(self->rx);
    }
    DC_FUNCTION(0x12b2e0, "GetRY__8CGamePadFv", int, CGamePad_GetRY, (Pointer<CGamePad> self))
    {
        return AxisCalibration(self->ry);
    }
    DC_FUNCTION(0x12b310, "GetLX__8CGamePadFv", int, CGamePad_GetLX, (Pointer<CGamePad> self))
    {
        return AxisCalibration(self->lx);
    }
    DC_FUNCTION(0x12b340, "GetLY__8CGamePadFv", int, CGamePad_GetLY, (Pointer<CGamePad> self))
    {
        return AxisCalibration(self->ly);
    }
    DC_FUNCTION(0x12b690, "GetRXf__8CGamePadFv", Float, CGamePad_GetRXf, (int self))
    {
        return Float(CGamePad_GetRX(self)) / 128.0f;
    }
    DC_FUNCTION(0x12b6d0, "GetRYf__8CGamePadFv", Float, CGamePad_GetRYf, (int self))
    {
        return Float(CGamePad_GetRY(self)) / 128.0f;
    }
    DC_FUNCTION(0x12b710, "GetLXf__8CGamePadFv", Float, CGamePad_GetLXf, (int self))
    {
        return Float(CGamePad_GetLX(self)) / 128.0f;
    }
    DC_FUNCTION(0x12b750, "GetLYf__8CGamePadFv", Float, CGamePad_GetLYf, (int self))
    {
        return Float(CGamePad_GetLY(self)) / 128.0f;
    }

    // int CGamePad::On(int buttons): any of them down.
    DC_FUNCTION(0x12b810, "On__8CGamePadFi", int, CGamePad_On, (int self, int buttons))
    {
        uint32_t n = self;
        return !Pointer<CGamePad>(n)->keyLock && Pointer<CGamePad>(n)->held & buttons;
    }
    DC_FUNCTION(0x12b840, "On2__8CGamePadFi", int, CGamePad_On2, (int self, int a1))
    {
        uint32_t n = self;
        return !Pointer<CGamePad>(n)->keyLock && Pointer<CGamePad>(n)->held2 & a1;
    }

    // int CGamePad::Down(int buttons): any of them pressed this frame (down now, not the frame before).
    DC_FUNCTION(0x12b870, "Down__8CGamePadFi", int, CGamePad_Down, (int self, int buttons))
    {
        uint32_t n = self;
        int n2 = !Pointer<CGamePad>(n)->keyLock && Pointer<CGamePad>(n)->held & ~Pointer<CGamePad>(n)->heldBefore & buttons;
        return n2;
    }
    DC_FUNCTION(0x12b8b0, "Down2__8CGamePadFi", int, CGamePad_Down2, (int self, int a1))
    {
        uint32_t n = self;
        int n2 = !Pointer<CGamePad>(n)->keyLock && Pointer<CGamePad>(n)->held2 & ~Pointer<CGamePad>(n)->held2Before & a1;
        return n2;
    }

    DC_FUNCTION(0x12b9b0, "VibrationEnable__8CGamePadFi", void, CGamePad_VibrationEnable, (Pointer<CGamePad> self, int a1))
    {
        self->vibration = a1;
    }

    // int pad_button_read(PAD_STATUS *status, int port, int slot): scePadRead into sp + 0x30; 0 when it reads
    // nothing or its first byte (the result) is not 0. Else the buttons (bytes 2, 3, active low) inverted into
    // status + 0 and kept (world.h: padLastButtons), the sticks (bytes 4..7) into + 0x10, + 0xC, + 8, + 4, and the
    // mode (byte 1's upper four bits) returned.
    DC_FUNCTION(0x12a830, "pad_button_read__FP10PAD_STATUSii", int, pad_button_read, (int status, int port, int slot))
    {
        Frame<0x50> frame;
        World &w = world();
        if (!w.padLastStarted)
        {
            w.padLastButtons = 0;
            w.padLastStarted = 1;
        }
        int n = 0;
        if (!scePadRead(port, slot, frame + 0x30))
            return 0;
        if (!*Pointer<uint8_t>(frame + 0x30))
        {
            int n2 = ((*Pointer<uint8_t>(frame + 0x32) << 8) | *Pointer<uint8_t>(frame + 0x33)) ^ 65535;
            *Pointer<uint32_t>(status) = n2 & 65535;
            *Pointer<uint32_t>(status + 16) = *Pointer<uint8_t>(frame + 0x34);
            *Pointer<uint32_t>(status + 12) = *Pointer<uint8_t>(frame + 0x35);
            *Pointer<uint32_t>(status + 8) = *Pointer<uint8_t>(frame + 0x36);
            *Pointer<uint32_t>(status + 4) = *Pointer<uint8_t>(frame + 0x37);
            w.padLastButtons = n2;
            n = *Pointer<uint8_t>(frame + 0x31) >> 4;
        }
        return n;
    }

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
                    int n3 = i7 * 76 + self.address;
                    Pointer<PadStatus>(n3 + 4)->buttons |= 8192;
                }
                int lX = CGamePad_GetLX(self);
                int n4 = 0 - menuMode;
                if (lX < n4)
                {
                    int n5 = i7 * 76 + self.address;
                    Pointer<PadStatus>(n5 + 4)->buttons |= 32768;
                }
                if (menuMode < CGamePad_GetLY(self))
                {
                    int n6 = i7 * 76 + self.address;
                    Pointer<PadStatus>(n6 + 4)->buttons |= 16384;
                }
                if (CGamePad_GetLY(self) < n4)
                {
                    int n7 = i7 * 76 + self.address;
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
            int n10 = i9 * 76 + self.address;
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
        w.padRepeatCount = (w.padRepeatCount != 0 ^ 1) & 255;
    }

    // CGamePad::Init(): it calls sceGsSyncV, printf.
    DC_FUNCTION(0x12a610, "Init__8CGamePadFv", void, CGamePad_Init, (Pointer<decomp::CGamePad> self))
    {
        self->keyLock = 0;
        self->keyLock2 = 0;
        self->vibration = 1;
        do
        {
        } while (turn(!sceGsSyncV()));
        self->word134 = 0;
        self->word138 = 0;
        self->word13C = 0;
        self->word140 = 0;
        Pointer<PadStatus> padStatus;
        Pointer<AutoRepeat> autoRepeat;
        for (int i = 0; turn(i < 2); i++)
        {
            int n = i * 76;
            int n2 = n + self.address;
            Member(PadStatus, phase, uint32_t(n2 + 24)) = 0;
            Pointer<PadStatus>(n2 + 4)->buttons = 0;
            Member(PadStatus, rightY, uint32_t(n2 + 16)) = 0;
            Member(PadStatus, rightX, uint32_t(n2 + 20)) = 0;
            Member(PadStatus, leftY, uint32_t(n2 + 8)) = 0;
            Member(PadStatus, leftX, uint32_t(n2 + 12)) = 0;
            for (int i2 = 0; turn(i2 < 6); i2++)
            {
                padStatus = Pointer<PadStatus>(n + self.address);
                *Pointer<uint8_t>(i2 + padStatus.address + 44) = 0;
                padStatus->motorTimers[i + 1] = 0;
            }
            Pointer<decomp::CGamePad>((i << 2) + self.address)->menuMode = 0;
            int n3 = i * 7;
            int n4 = n3 * 56;
            int n5 = n4 + self.address;
            Pointer<AutoRepeat>(n5 + 324)->mask = 0;
            Member(AutoRepeat, repeating, uint32_t(n5 + 328)) = 0;
            for (int i3 = 0; turn(i3 < 32); i3++)
            {
                autoRepeat = Pointer<AutoRepeat>((i3 << 2) + (n4 + self.address));
                autoRepeat->counts[81] = 0;
                autoRepeat->intervals[81] = 0;
                autoRepeat->delays[81] = 0;
            }
        }
        sceGsSyncV();
        sceGsSyncV();
        sceGsSyncV();
        sceGsSyncV();
        sceGsSyncV();
        sceGsSyncV();
        sceGsSyncV();
        sceGsSyncV();
    }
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
    DC_FUNCTION(0x12b790, "GetLXf2__8CGamePadFv", Float, CGamePad_GetLXf2, (int self))
    {
        return Float(CGamePad_GetLX2(self)) / 128.0f;
    }

    // CGamePad::GetLYf2(): it calls CGamePad::GetLY2.
    DC_FUNCTION(0x12b7d0, "GetLYf2__8CGamePadFv", Float, CGamePad_GetLYf2, (int self))
    {
        return Float(CGamePad_GetLY2(self)) / 128.0f;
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
            a2 = a2 != 0;
        *Pointer<uint8_t>(a1 + self.address + 44) = a2;
    }

    // CGamePad::StopVibration(): it calls CGamePad::SetVibration, CGamePad::Step.
    DC_FUNCTION(0x12b9c0, "StopVibration__8CGamePadFv", void, CGamePad_StopVibration, (int self))
    {
        CGamePad_SetVibration(self, 0, 0, 0);
        CGamePad_SetVibration(self, 1, 0, 0);
        CGamePad_Step(self);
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
        self->entriesEnd = a1 + a2 * 56;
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
    DC_FUNCTION(0x12c220, "MGInit__Fv", void, MGInit, ())
    {
        World &w = world();
        *Pointer<uint32_t>(0x2a23b0) = 0;
        w.mgWaitVSync = 0;
        *Pointer<uint32_t>(0x2a23b8) = 0x10009000;
        w.dmaCh2 = 0x1000a000;
        w.dmaCh8 = 0x1000d000;
        *Pointer<Quad>(0x1c752c0) = Quad{};
        giftagAD().eopByte = (giftagAD().eopByte & -129) | 128;
        giftagAD().nregByte = (giftagAD().nregByte & -241) | 16;
        giftagAD().regsByte = (giftagAD().regsByte & -16) | 14;
        at_1122b0(0, 1, 2, 1);
        mgWindowRect().x = 0;
        mgWindowRect().y = 0;
        mgWindowRect().width = 640;
        mgWindowRect().height = 224;
        mgBackColor().red = 0;
        mgBackColor().green = 0;
        mgBackColor().blue = 0;
        mgBackColor().alpha = Float(128.0f).bits;
        w.mgClearBackFlag = 1;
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
        *Pointer<uint8_t>(0x2a23d0) = (*Pointer<uint8_t>(0x2a23d0) & -2) | 1;
        *Pointer<uint8_t>(0x2a23d0) &= -29;
        *Pointer<uint8_t>(0x2a23d0) = (*Pointer<uint8_t>(0x2a23d0) & -33) | 32;
        *Pointer<uint16_t>(0x2a23d0) = (*Pointer<uint16_t>(0x2a23d0) & -449) | 64;
        *Pointer<uint8_t>(0x2a23d1) = (*Pointer<uint8_t>(0x2a23d1) & -3) | 2;
        *Pointer<uint8_t>(0x2a23d2) &= -25;
        *Pointer<uint16_t>(0x2a23d4) &= -4096;
        *Pointer<uint64_t>(0x2a23d8) = portSite64(0x12c510, {}, 6);
        *Pointer<uint8_t>(0x2a23d8) = (*Pointer<uint8_t>(0x2a23d8) & -2) | 1;
        *Pointer<uint8_t>(0x2a23d8) = (*Pointer<uint8_t>(0x2a23d8) & -15) | 10;
        *Pointer<uint16_t>(0x2a23d8) &= -4081;
        *Pointer<uint8_t>(0x2a23d9) &= -49;
        *Pointer<uint64_t>(0x2a23e0) = portSite64(0x12c57c, {}, 4);
        *Pointer<uint8_t>(0x2a23e8) &= -4;
        *Pointer<uint8_t>(0x2a23e8) = (*Pointer<uint8_t>(0x2a23e8) & -13) | 4;
        *Pointer<uint8_t>(0x2a23e8) &= -49;
        *Pointer<uint8_t>(0x2a23e8) = (*Pointer<uint8_t>(0x2a23e8) & -193) | 64;
        *Pointer<uint8_t>(0x2a23ec) = 0;
        *Pointer<uint8_t>(0x2a23f0) = 0;
        *Pointer<uint8_t>(0x2a23f4) = 0;
        *Pointer<uint8_t>(0x2a23f1) = (*Pointer<uint8_t>(0x2a23f1) & -129) | 128;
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
        CreateSinTable();
        at_113de8(0x12c170);
        w.vsyncCallback = 0;
        w.vcount = 0;
    }

    // MGInitVSyncCallBack(void (*)() *): a leaf (no calls). It spins while the VSync callback runs (gp - 0x73e4), then
    // sets the callback; its spin's checkpoint is its own entry (a thread let go there comes back as a new call).
    // It waits: DC_WAITS.
    DC_FUNCTION(0x12c700, "MGInitVSyncCallBack__FPFi_i", void, MGInitVSyncCallBack, (int a0))
    {
        World &w = world();
        do
        {
            if (!w.vsyncCallbackActive)
            {
                w.vsyncCallback = a0;
                return;
            }
        } while (turn(true));
    }
    DC_WAITS(0x12c700);

    // VSyncCallBack(int): the vblank interrupt's handler (MGInit's AddIntcHandler). Inside it (gp - 0x73e4 set), the
    // field from the GS CSR (0x12001000, which the port answers natively at its native site) to gp - 0x7428, the
    // game's callback (gp - 0x73e8, MGInitVSyncCallBack's) called, the vblank count (gp - 0x73f0) up; interrupts
    // enabled again (ei, as the original). It calls iFlushCache. An interrupt handler that enables interrupts: the
    // check cannot run it twice (the main loop then waits for ever), so it runs as in the on mode: DC_WAITS.
    DC_FUNCTION(0x12c170, "VSyncCallBack__Fi", int, VSyncCallBack, (int a0))
    {
        World &w = world();
        iFlushCache();
        w.vsyncCallbackActive = 1;
        *Pointer<uint32_t>(0x2a23c8) = (portSite(0x12c19c, {}, 2) & 1 ^ 1) & 255;
        int vsyncCallback = w.vsyncCallback;
        if (vsyncCallback)
            callAt<void>(uint32_t(vsyncCallback), a0);
        w.vcount++;
        w.vsyncCallbackActive = 0;
        enableInterrupts();
        iFlushCache();
        return 0;
    }
    DC_WAITS(0x12c170);

    // read_pad(PAD_STATUS *, int, int): it calls scePadGetState, scePadInfoMode, scePadSetMainMode, scePadInfoAct,
    // scePadSetActAlign, pad_button_read.
    DC_FUNCTION(0x12a900, "read_pad__FP10PAD_STATUSii", void, read_pad, (Pointer<PadStatus> a0, int a1, int a2))
    {
        int n, n2, n3, n4, n5, n6, phase, i, padState, pad_button_read2;
        int lastReadMode, padState2, scePadInfoMode2, padId;
        n = a0.address + 20;
        n2 = a0.address + 24;
        n3 = a0.address + 28;
        n4 = a0.address + 32;
        n5 = a0.address + 36;
        Member(PadStatus, padState, uint32_t(n2)) = scePadGetState(a1, a2);
        if (!Member(PadStatus, padState, uint32_t(n2)))
            Member(PadStatus, phase, uint32_t(n)) = 0;
        n6 = 0;
        phase = Member(PadStatus, phase, uint32_t(n));
        if (phase == 71)
        {
            if (scePadGetState(a1, a2) != 5)
                Member(PadStatus, phase, uint32_t(n)) = 99;
        }
        else if (phase == 70)
        {
            if (!scePadInfoAct(a1, a2, -1, 0))
                Member(PadStatus, phase, uint32_t(n)) = 99;
            a0->actAlign0 = 0;
            a0->actAlign1 = 1;
            for (i = 2; turn(i < 6); i++)
                *Pointer<uint8_t>(i + a0.address + 46) = 255;
            if (scePadSetActAlign(a1, a2, a0.address + 46))
                Member(PadStatus, phase, uint32_t(n))++;
        }
        else if (phase == 42)
        {
            if (scePadGetState(a1, a2) != 5)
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
                    scePadInfoMode2 = scePadInfoMode(a1, a2, 1, 0);
                    if (!scePadInfoMode2)
                        goto L1;
                    Member(PadStatus, padId, uint32_t(n3)) = scePadInfoMode(a1, a2, 2, 0);
                    padId = Member(PadStatus, padId, uint32_t(n3));
                    if (padId > 0)
                        scePadInfoMode2 = padId;
                    if (scePadInfoMode2 == 768)
                    {
                        Member(PadStatus, phase, uint32_t(n)) = 99;
                        goto L1;
                    }
                    if (scePadInfoMode2 == 256)
                    {
                        Member(PadStatus, phase, uint32_t(n)) = 99;
                        goto L1;
                    }
                    if (scePadInfoMode2 == 7)
                    {
                        Member(PadStatus, phase, uint32_t(n)) = 70;
                        goto L1;
                    }
                    if (scePadInfoMode2 == 6)
                    {
                        Member(PadStatus, phase, uint32_t(n)) = 99;
                        goto L1;
                    }
                    if (scePadInfoMode2 == 5)
                    {
                        Member(PadStatus, phase, uint32_t(n)) = 99;
                        goto L1;
                    }
                    if (scePadInfoMode2 != 4)
                    {
                        Member(PadStatus, phase, uint32_t(n)) = 99;
                        goto L1;
                    }
                    Member(PadStatus, phase, uint32_t(n)) = 40;
                    goto L1;
                }
                if (!scePadInfoMode(a1, a2, 2, 0))
                {
                    Member(PadStatus, phase, uint32_t(n)) = 99;
                    goto L1;
                }
                Member(PadStatus, phase, uint32_t(n))++;
            }
            if (scePadSetMainMode(a1, a2, 1, 3) == 1)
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
            return;
        a0->leftY = 128;
        a0->leftX = 128;
        a0->rightY = 128;
        a0->rightX = 128;
    }
    DC_REPLACED(0x12a900);

    // CGamePad::Step(): it calls scePadSetActDirect.
    DC_FUNCTION(0x12b140, "Step__8CGamePadFv", void, CGamePad_Step, (Pointer<decomp::CGamePad> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 2)
            {
                scePadSetActDirect(0, 0, self.address + 44);
                return;
            }
            loopTurned();
            if (!self->vibration)
            {
                Pointer<PadStatus> padStatus(i * 76 + self.address);
                padStatus->motors[4] = 0;
                padStatus->motors[5] = 0;
            }
            int n = i * 76;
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
    DC_FUNCTION(0x12ba20, "DrawTable__12CSpriteTableFv", void, CSpriteTable_DrawTable, (Pointer<CSpriteTable> self))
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
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12ba20);

    // MGInitVif1Packet(...): it calls sceVif1PkInit, sceVif1PkReset.
    DC_FUNCTION(0x12c720, "MGInitVif1Packet__FP1P1", void, MGInitVif1Packet, (int a0, int a1))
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
            return;
        *Pointer<uint32_t>(0x2a23fc) += (4 - i2) << 2;
    }
    DC_REPLACED(0x12c720);

    // StoreImage(): it calls printf, strcpy, sprintf, sceOpen, sceGsSetHalfOffset, FlushCache, sceGsSwapDBuff,
    // sceGsSyncPath and others.
    DC_FUNCTION(0x12c800, "StoreImage__Fv", void, StoreImage, ())
    {
        Frame<0x140> frame;
        if (!*Pointer<uint8_t>(0x2a2418))
        {
            *Pointer<uint32_t>(0x2a2414) = 0;
            *Pointer<uint8_t>(0x2a2418) = 1;
        }
        *Pointer<uint32_t>(0x2a2410) = 1;
        int n = *Pointer<uint32_t>(0x2a23b0);
        int n2 = (n << 5) + 0x1c7a780;
        printf(int(0x298e08), int(*Pointer<uint32_t>(0x2a2414)), n, int(*Pointer<uint32_t>(0x2a23c8)));
        int n3 = *Pointer<uint32_t>(0x2a2410);
        int i = n3 & 1;
        if (n3 < 0 && i)
            i -= 2;
        int sceOpen2 = 0;
        if (i)
        {
            strcpy(frame + 0xc0, 0x298e20);
            int n4 = *Pointer<uint32_t>(0x2a2414);
            *Pointer<uint32_t>(0x2a2414) = n4 + 1;
            sprintf(int(frame + 0x40), int(0x298e38), int(frame + 0xc0), n4);
            int i2 = frame + 0x40;
            for (;;)
            {
                int n5 = int8_t(*Pointer<uint8_t>(i2));
                if (!n5)
                    break;
                loopTurned();
                if (int8_t(n5) == 32)
                    *Pointer<uint8_t>(i2) = 48;
                i2++;
            }
            sceOpen2 = sceOpen(int(frame + 0x40), 1538);
        }
        sceGsSetHalfOffset(0x1c75330, 2048, 2048, 0);
        sceGsSetHalfOffset(0x1c75420, 2048, 2048, 0);
        FlushCache();
        sceGsSwapDBuff(0x1c752d0, *Pointer<uint32_t>(0x2a23b0));
        FlushCache();
        sceGsSyncPath(0);
        int n6 = *Pointer<uint32_t>(0x2a23b8);
        *Pointer<uint8_t>(n6) = (*Pointer<uint8_t>(n6) & -65) | 64;
        sceDmaSend(*Pointer<uint32_t>(0x2a23b8), *Pointer<uint32_t>(n2 + 4));
        sceGsSyncPath(0);
        int n7 = (*Pointer<uint32_t>(0x2a23b0) != 0 ^ 1) & 255;
        int n8 = n7 * 7;
        sceGsSetDefStoreImage(0x1c7a7c0, int16_t(n8 * 320), 10, 0, 0, 0, 640, 224);
        FlushCache();
        int n9 = *Pointer<uint32_t>(0x2a2410);
        int i3 = n9 & 1;
        if (n9 < 0 && i3)
            i3 -= 2;
        if (i3)
            sceGsExecStoreImage(0x1c7a7c0, 0x2100000);
        else
            sceGsExecStoreImage(0x1c7a7c0, 0x2300000);
        sceGsSyncPath(0);
        sceGsSetHalfOffset(0x1c75330, 2048, 2048, 1);
        sceGsSetHalfOffset(0x1c75420, 2048, 2048, 1);
        FlushCache();
        sceGsSyncPath(0);
        sceGsSwapDBuff(0x1c752d0, *Pointer<uint32_t>(0x2a23b0));
        FlushCache();
        sceGsSyncPath(0);
        int n10 = *Pointer<uint32_t>(0x2a23b8);
        *Pointer<uint8_t>(n10) = (*Pointer<uint8_t>(n10) & -65) | 64;
        sceDmaSend(*Pointer<uint32_t>(0x2a23b8), *Pointer<uint32_t>(n2 + 4));
        sceGsSyncPath(0);
        int n11 = (*Pointer<uint32_t>(0x2a23b0) != 0 ^ 1) & 255;
        int n12 = n11 * 7;
        sceGsSetDefStoreImage(0x1c7a7c0, int16_t(n12 * 320), 10, 0, 0, 0, 640, 224);
        FlushCache();
        int n13 = *Pointer<uint32_t>(0x2a2410);
        int i4 = n13 & 1;
        if (n13 < 0 && i4)
            i4 -= 2;
        if (i4)
            sceGsExecStoreImage(0x1c7a7c0, 0x2200000);
        else
            sceGsExecStoreImage(0x1c7a7c0, 0x2400000);
        sceGsSyncPath(0);
        int n14 = *Pointer<uint32_t>(0x2a2410);
        int i5 = n14 & 1;
        if (n14 < 0 && i5)
            i5 -= 2;
        if (i5)
        {
            sceWrite(sceOpen2, 0x250b40, 18);
            int n19;
            int n20;
            int n21;
            int n22;
            int n23;
            int n24;
            for (int i6 = 0; turn(i6 < 224); i6++)
            {
                int n15 = 223 - i6;
                int n16 = ((n15 * 640) >> 2) << 4;
                int n17 = n16 + 0x2100000;
                int n18 = n16 + 0x2200000;
                int i7 = 0;
                for (int i8 = 0; turn(i8 < 2560); i8 += 4)
                {
                    n19 = n17 + i8;
                    n20 = *Pointer<uint8_t>(n19);
                    *Pointer<uint8_t>(n19) = *Pointer<uint8_t>(n19 + 2);
                    *Pointer<uint8_t>(n19 + 2) = n20;
                    n21 = n18 + i8;
                    n22 = *Pointer<uint8_t>(n21);
                    *Pointer<uint8_t>(n21) = *Pointer<uint8_t>(n21 + 2);
                    *Pointer<uint8_t>(n21 + 2) = n22;
                    n23 = n17 + i7;
                    *Pointer<uint8_t>(n23) = *Pointer<uint8_t>(n19);
                    *Pointer<uint8_t>(n23 + 1) = *Pointer<uint8_t>(n19 + 1);
                    *Pointer<uint8_t>(n23 + 2) = *Pointer<uint8_t>(n19 + 2);
                    n24 = n18 + i7;
                    *Pointer<uint8_t>(n24) = *Pointer<uint8_t>(n21);
                    *Pointer<uint8_t>(n24 + 1) = *Pointer<uint8_t>(n21 + 1);
                    *Pointer<uint8_t>(n24 + 2) = *Pointer<uint8_t>(n21 + 2);
                    i7 += 3;
                }
                sceWrite(sceOpen2, n18, 1920);
                sceWrite(sceOpen2, n17, 1920);
            }
        }
        int n25 = *Pointer<uint32_t>(0x2a2410);
        int i9 = n25 & 1;
        if (n25 < 0 && i9)
            i9 -= 2;
        if (i9)
            sceClose(sceOpen2);
        ++*Pointer<uint32_t>(0x2a2410);
    }
    DC_REPLACED(0x12c800);

    // MGBeginFrame(): it calls fptosi, sceVu0CopyVector, sceVu0UnitMatrix, MGClearScreen, MGClearZBuffer.
    DC_FUNCTION(0x12cd90, "MGBeginFrame__Fv", void, MGBeginFrame, ())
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
        if (w.mgClearBackFlag)
            MGClearScreen(mgDBuff().clearR0, mgDBuff().clearG0, mgDBuff().clearB0, mgDBuff().clearA0);
        else
            MGClearZBuffer(0);
    }
}
