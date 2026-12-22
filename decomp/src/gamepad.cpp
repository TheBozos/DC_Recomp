// CGamePad: a pad's state as the game reads it each frame (methods at 0x12b230-0x12b9bc in SCUS_971.11), and the
// analog sticks' calibration; pad_button_read, its last buttons native (world.h: padLastButtons).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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
    DC_FUNCTION(0x12b810, "On__8CGamePadFi", int, CGamePad_On, (Pointer<CGamePad> self, int buttons))
    {
        return !self->keyLock && self->held & buttons;
    }
    DC_FUNCTION(0x12b840, "On2__8CGamePadFi", int, CGamePad_On2, (Pointer<CGamePad> self, int a1))
    {
        return !self->keyLock && self->held2 & a1;
    }

    // int CGamePad::Down(int buttons): any of them pressed this frame (down now, not the frame before).
    DC_FUNCTION(0x12b870, "Down__8CGamePadFi", int, CGamePad_Down, (Pointer<CGamePad> self, int buttons))
    {
        return !self->keyLock && self->held & ~self->heldBefore & buttons;
    }
    DC_FUNCTION(0x12b8b0, "Down2__8CGamePadFi", int, CGamePad_Down2, (Pointer<CGamePad> self, int a1))
    {
        return !self->keyLock && self->held2 & ~self->held2Before & a1;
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
        int i = int(AddressOf(self, pads[0]).address);
        int i2 = int(AddressOf(self, padsBefore[0]).address);
        int i3 = 19;
        do
        {
            int n = *Pointer<uint32_t>(i);
            i += 4;
            i3--;
            *Pointer<uint32_t>(i2) = n;
            i2 += 4;
        } while (turn(i3 > 0));
        read_pad(AddressOf(self, pads[0]), 0, 0);
        int i4 = int(AddressOf(self, pads[1]).address);
        int i5 = int(AddressOf(self, padsBefore[1]).address);
        int i6 = 19;
        do
        {
            int n = *Pointer<uint32_t>(i4);
            i4 += 4;
            i6--;
            *Pointer<uint32_t>(i5) = n;
            i5 += 4;
        } while (turn(i6 > 0));
        read_pad(AddressOf(self, pads[1]), 1, 0);
        for (int i7 = 0; turn(i7 < 2); i7++)
        {
            int menuMode = Pointer<decomp::CGamePad>(i7 * 4 + self.address)->menuMode;
            if (menuMode < 0)
                menuMode = 0;
            if (menuMode > 0)
            {
                if (menuMode < CGamePad_GetLX(self))
                    self->pads[i7].buttons |= 8192;
                int lX = CGamePad_GetLX(self);
                int n = 0 - menuMode;
                if (lX < n)
                    self->pads[i7].buttons |= 32768;
                if (menuMode < CGamePad_GetLY(self))
                    self->pads[i7].buttons |= 16384;
                if (CGamePad_GetLY(self) < n)
                    self->pads[i7].buttons |= 4096;
            }
        }
        int n = 1;
        int i7 = 0;
        while (turn(i7 < 32))
        {
            int mask = self->repeats[0].mask;
            if (mask & n)
            {
                if (!(n & (self->pads[0].buttons & mask)))
                {
                    self->repeats[0].counts[i7] = 0;
                    self->repeats[0].repeating &= ~n;
                }
                else
                {
                    self->repeats[0].counts[i7]++;
                    if (self->repeats[0].counts[i7] >= self->repeats[0].delays[i7])
                        self->repeats[0].repeating |= n;
                }
                if (self->repeats[0].counts[i7] < self->repeats[0].intervals[i7] ^ 1 && self->repeats[0].repeating & n)
                {
                    self->pads[0].buttons &= ~n;
                    self->repeats[0].counts[i7] = 0;
                }
            }
            i7++;
            n = n << 1;
        }
        for (int i8 = 0; turn(i8 < 2); i8++)
        {
            int buttons = self->pads[i8].buttons;
            if (buttons & 4096 && buttons & 16384)
                self->pads[i8].buttons &= -20481;
            int buttons2 = self->pads[i8].buttons;
            if (buttons2 & 8192 && buttons2 & 32768)
                self->pads[i8].buttons = buttons2 & -40961;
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
        for (int i = 0; turn(i < 2); i++)
        {
            self->pads[i].phase = 0;
            self->pads[i].buttons = 0;
            self->pads[i].rightY = 0;
            self->pads[i].rightX = 0;
            self->pads[i].leftY = 0;
            self->pads[i].leftX = 0;
            for (int i2 = 0; turn(i2 < 6); i2++)
            {
                self->pads[i].motors[i2] = 0;
                self->pads[i].motorTimers[i] = 0;
            }
            Pointer<decomp::CGamePad>(i * 4 + self.address)->menuMode = 0;
            self->repeats[i].mask = 0;
            self->repeats[i].repeating = 0;
            for (int i2 = 0; turn(i2 < 32); i2++)
            {
                self->repeats[i].counts[i2] = 0;
                self->repeats[i].intervals[i2] = 0;
                self->repeats[i].delays[i2] = 0;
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
    DC_FUNCTION(0x12b4f0, "CancelAutoRepeat__8CGamePadFi", void, CGamePad_CancelAutoRepeat, (Pointer<decomp::CGamePad> self, int a1))
    {
        int n = 1;
        int i = 0;
        while (turn(i < 32))
        {
            if (a1 & n)
            {
                uint64_t n2 = ~uint64_t(n);
                self->repeats[0].mask &= int(n2);
                self->repeats[0].repeating &= int(n2);
                self->repeats[0].counts[i] = 0;
                self->repeats[0].delays[i] = 0;
                self->repeats[0].intervals[i] = 0;
            }
            i++;
            n = n << 1;
        }
    }

    // CGamePad::SetAutoRepeat(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x12b560, "SetAutoRepeat__8CGamePadFiii", void, CGamePad_SetAutoRepeat, (Pointer<decomp::CGamePad> self, int a1, int a2, int a3))
    {
        int n = 1;
        int i = 0;
        while (turn(i < 32))
        {
            int mask = self->repeats[0].mask;
            if (!(mask & n) && a1 & n)
            {
                self->repeats[0].mask = mask | n;
                self->repeats[0].repeating &= ~n;
                self->repeats[0].counts[i] = 0;
                self->repeats[0].delays[i] = a2;
                self->repeats[0].intervals[i] = a3;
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
        self->pads[0].motorTimers[a1] = a3;
        if (!a1)
            a2 = a2 != 0;
        self->pads[0].motors[a1] = a2;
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
        int count2 = self->count;
        if (a4 >= count2)
            a4 = count2 - 1;
        Pointer<SpriteTableEntry> tails = self->tails[a4];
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
            tails->x -= tails->width;
        if (a5 & 2)
            tails->y -= tails->height;
        if (a5 & 4)
            tails->x -= int16_t(tails->width >> 1);
        if (a5 & 8)
            tails->y -= int16_t(tails->height >> 1);
        tails->next = Pointer<SpriteTableEntry>(CSpriteTable_GetNext(self));
        self->tails[a4] = tails->next;
    }

    // CSpriteTable::AddTable(int, int, sceGsTex0 *, RECT *, int, int): it calls CSpriteTable::AddTable.
    DC_FUNCTION(0x12bff0, "AddTable__12CSpriteTableFiiP9sceGsTex0P4RECTii", void, CSpriteTable_AddTable2, (int self, int a1, int a2, Pointer<GsTex0Reg> a3, Pointer<ScreenRect> a4, int a5, int a6))
    {
        Frame<0x40> frame;
        Pointer<MgSprite> mgSprite(frame + 0x10);
        mgSprite->tex0 = a3->value;
        Float y4 = asFloat(a4->y);
        Float width = asFloat(a4->width);
        Float height = asFloat(a4->height);
        mgSprite->u = a4->x;
        mgSprite->v = y4.bits;
        mgSprite->width = width.bits;
        mgSprite->height = height.bits;
        mgSprite->red = 128;
        mgSprite->green = 128;
        mgSprite->blue = 128;
        mgSprite->alpha = 128;
        CSpriteTable_AddTable(self, a1, a2, mgSprite, a5, a6);
    }

    // CSpriteTable::Initialize(SPRITE_TABLE *, int, int): it calls CSpriteTable::ClearPointer.
    DC_FUNCTION(0x12c060, "Initialize__12CSpriteTableFP12SPRITE_TABLEii", void, CSpriteTable_Initialize, (Pointer<CSpriteTable> self, int a1, int a2, int a3))
    {
        self->count = a3;
        if (self->count >= 17)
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
        for (int i = 0; turn(i < self->count); i++)
        {
            self->heads[i] = Pointer<SpriteTableEntry>(CSpriteTable_GetNext(self));
            self->heads[i]->next = nullptr;
            self->tails[i] = self->heads[i];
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
        *DBuffID = 0;
        w.mgWaitVSync = 0;
        *DmaCH1 = 0x10009000;
        w.dmaCh2 = 0x1000a000;
        w.dmaCh8 = 0x1000d000;
        *g_GiftagAD.as<Quad>() = Quad{};
        giftagAD().eopByte = (giftagAD().eopByte & -129) | 128;
        giftagAD().nregByte = (giftagAD().nregByte & -241) | 16;
        giftagAD().regsByte = (giftagAD().regsByte & -16) | 14;
        at_1122b0(0, 1, 2, 1);
        mgWindowRect().x = 0;
        mgWindowRect().y = 0;
        mgWindowRect().width = 640;
        mgWindowRect().height = 224;
        mgBackColor().red = 0.0f;
        mgBackColor().green = 0.0f;
        mgBackColor().blue = 0.0f;
        mgBackColor().alpha = 128.0f;
        w.mgClearBackFlag = 1;
        Float red = mgBackColor().red;
        mgDBuff().clearR0 = fptosi(red);
        Float green = mgBackColor().green;
        mgDBuff().clearG0 = fptosi(green);
        Float blue = mgBackColor().blue;
        mgDBuff().clearB0 = fptosi(blue);
        Float alpha = mgBackColor().alpha;
        mgDBuff().clearA0 = fptosi(alpha);
        mgDBuff().clearR1 = fptosi(red);
        mgDBuff().clearG1 = fptosi(green);
        mgDBuff().clearB1 = fptosi(blue);
        mgDBuff().clearA1 = fptosi(alpha);
        *mgTEX1Env = (*mgTEX1Env & -2) | 1;
        *mgTEX1Env &= -29;
        *mgTEX1Env = (*mgTEX1Env & -33) | 32;
        *mgTEX1Env.as<uint16_t>() = (*mgTEX1Env.as<uint16_t>() & -449) | 64;
        mgTEX1Env[1] = (mgTEX1Env[1] & -3) | 2;
        mgTEX1Env[2] &= -25;
        *(mgTEX1Env + 4).as<uint16_t>() &= -4096;
        *mgPixelTest = portSite64(0x12c510, {}, 6);
        *mgPixelTest.as<uint8_t>() = (*mgPixelTest.as<uint8_t>() & -2) | 1;
        *mgPixelTest.as<uint8_t>() = (*mgPixelTest.as<uint8_t>() & -15) | 10;
        *mgPixelTest.as<uint16_t>() &= -4081;
        *Pointer<uint8_t>(0x2a23d9) &= -49;
        *mgZBuffer = portSite64(0x12c57c, {}, 4);
        *mgAlpha.as<uint8_t>() &= -4;
        *mgAlpha.as<uint8_t>() = (*mgAlpha.as<uint8_t>() & -13) | 4;
        *mgAlpha.as<uint8_t>() &= -49;
        *mgAlpha.as<uint8_t>() = (*mgAlpha.as<uint8_t>() & -193) | 64;
        *Pointer<uint8_t>(0x2a23ec) = 0;
        *mgTexa.as<uint8_t>() = 0;
        *Pointer<uint8_t>(0x2a23f4) = 0;
        *Pointer<uint8_t>(0x2a23f1) = (*Pointer<uint8_t>(0x2a23f1) & -129) | 128;
        mgZeroVector().x = 0.0f;
        mgZeroVector().y = 0.0f;
        mgZeroVector().z = 0.0f;
        mgZeroVector().w = 0.0f;
        mgUnitVector().x = 1.0f;
        mgUnitVector().y = 1.0f;
        mgUnitVector().z = 1.0f;
        mgUnitVector().w = 1.0f;
        sceVu0CopyVector(g_mgZeroVector2.address, g_mgZeroVector.address);
        sceVu0CopyVector(g_mgUnitVector2.address, g_mgUnitVector.address);
        mgZeroVector2().w = 1.0f;
        mgUnitVector2().w = 0.0f;
        sceVu0UnitMatrix(mgUnitMatrix.address);
        sceVu0UnitMatrix(g_mgZeroMatrix.address);
        mgZeroMatrix().m00 = 0.0f;
        mgZeroMatrix().m11 = 0.0f;
        mgZeroMatrix().m22 = 0.0f;
        mgZeroMatrix().m33 = 0.0f;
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
        *VSyncField = (portSite(0x12c19c, {}, 2) & 1 ^ 1) & 255;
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
        a0->padState = scePadGetState(a1, a2);
        if (!a0->padState)
            a0->phase = 0;
        int n = 0;
        int phase = a0->phase;
        if (phase == 71)
        {
            if (scePadGetState(a1, a2) != 5)
                a0->phase = 99;
        }
        else if (phase == 70)
        {
            if (!scePadInfoAct(a1, a2, -1, 0))
                a0->phase = 99;
            a0->actAlign0 = 0;
            a0->actAlign1 = 1;
            for (int i = 2; turn(i < 6); i++)
                *Pointer<uint8_t>(i + a0.address + 46) = 255;
            if (scePadSetActAlign(a1, a2, int(AddressOf(a0, actAlign0).address)))
                a0->phase++;
        }
        else if (phase == 42)
        {
            if (scePadGetState(a1, a2) != 5)
                a0->phase = 0;
        }
        else
        {
            if (phase != 41)
            {
                if (phase != 40)
                {
                    if (phase)
                    {
                        int padState = a0->padState;
                        if (padState != 6 && padState != 2)
                            goto L1;
                        int pad_button_read2 = pad_button_read(a0, a1, a2);
                        a0->readMode = pad_button_read2;
                        if (!pad_button_read2)
                            goto L1;
                        int lastReadMode = a0->lastReadMode;
                        if (lastReadMode && a0->readMode != lastReadMode)
                        {
                            a0->lastReadMode = 0;
                            a0->phase = 0;
                        }
                        else
                            n = 1;
                        a0->lastReadMode = a0->readMode;
                        goto L1;
                    }
                    int padState = a0->padState;
                    if (padState != 6 && padState != 2)
                        goto L1;
                    int scePadInfoMode2 = scePadInfoMode(a1, a2, 1, 0);
                    if (!scePadInfoMode2)
                        goto L1;
                    a0->padId = scePadInfoMode(a1, a2, 2, 0);
                    int padId = a0->padId;
                    if (padId > 0)
                        scePadInfoMode2 = padId;
                    if (scePadInfoMode2 == 768)
                    {
                        a0->phase = 99;
                        goto L1;
                    }
                    if (scePadInfoMode2 == 256)
                    {
                        a0->phase = 99;
                        goto L1;
                    }
                    if (scePadInfoMode2 == 7)
                    {
                        a0->phase = 70;
                        goto L1;
                    }
                    if (scePadInfoMode2 == 6)
                    {
                        a0->phase = 99;
                        goto L1;
                    }
                    if (scePadInfoMode2 == 5)
                    {
                        a0->phase = 99;
                        goto L1;
                    }
                    if (scePadInfoMode2 != 4)
                    {
                        a0->phase = 99;
                        goto L1;
                    }
                    a0->phase = 40;
                    goto L1;
                }
                if (!scePadInfoMode(a1, a2, 2, 0))
                {
                    a0->phase = 99;
                    goto L1;
                }
                a0->phase++;
            }
            if (scePadSetMainMode(a1, a2, 1, 3) == 1)
                a0->phase++;
        }
    L1:
        if (!n)
        {
            a0->buttons = 0;
            a0->leftY = 128;
            a0->leftX = 128;
            a0->rightY = 128;
            a0->rightX = 128;
        }
        if (a0->readMode != 4)
            return;
        a0->leftY = 128;
        a0->leftX = 128;
        a0->rightY = 128;
        a0->rightX = 128;
    }
    DC_REPLACED(0x12a900);

    // CGamePad::Step(): it calls scePadSetActDirect.
    DC_FUNCTION(0x12b140, "Step__8CGamePadFv", void, CGamePad_Step, (Pointer<PadStatus> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 2)
            {
                scePadSetActDirect(0, 0, int(AddressOf(self, gap02A[2]).address));
                return;
            }
            loopTurned();
            if (!Pointer<decomp::CGamePad>(self.address)->vibration)
            {
                self[i].motors[4] = 0;
                self[i].motors[5] = 0;
            }
            if (self->motorTimers[i * 19 + 1] > 0)
                self->motorTimers[i * 19 + 1]--;
            else
            {
                self->motorTimers[i * 19 + 1] = 0;
                self[i].motors[4] = 0;
            }
            if (self->motorTimers[i * 19 + 2] > 0)
                self->motorTimers[i * 19 + 2]--;
            else
            {
                self->motorTimers[i * 19 + 2] = 0;
                self[i].motors[5] = 0;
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
        Pointer<GsTestFields> gsTestFields(frame + 0xc8);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xd0);
        int i = 0;
        int vif1Packet = GetVif1Packet();
        *Pointer<uint64_t>(frame + 0xc0) = *mgAlpha;
        *Pointer<uint64_t>(gsTestFields.address) = *mgPixelTest;
        gsTestFields->alphaTest &= -2;
        gsTestFields->alphaFail &= -65;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        *Pointer<uint64_t>(gsZbufFields.address) = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 66, *Pointer<uint64_t>(frame + 0xc0));
        sceVif1PkAddGsAD(vif1Packet, 71, *Pointer<uint64_t>(gsTestFields.address));
        sceVif1PkAddGsAD(vif1Packet, 78, *Pointer<uint64_t>(gsZbufFields.address));
        sceVif1PkAddGsAD(vif1Packet, 20, 1);
        sceVif1PkAddGsAD(vif1Packet, 0, 342);
        int i2 = 0;
        for (int i3 = self->count - 1; turn(i3 >= 0); i3--)
        {
            Pointer<SpriteTableEntry> heads = self->heads[i3];
            while (turn(heads.address != self->tails[i3].address))
            {
                *Pointer<uint32_t>(frame + 0xdc) = 0x3f800000;
                sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(*Pointer<uint32_t>(frame + 0xdc)) << 32) | ((uint64_t(int16_t(heads->alpha)) << 24) | ((uint64_t(int16_t(heads->blue)) << 16) | (uint64_t(int16_t(heads->red)) | (uint64_t(int16_t(heads->green)) << 8)))));
                sceVif1PkAddGsAD(vif1Packet, 6, heads->tex0);
                int x4 = heads->x;
                int y4 = heads->y;
                int n = ((x4 + heads->width) << 4) + 27647;
                int n2 = (((y4 + heads->height) << 4) >> 1) + 30975;
                sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(heads->u << 4) | (uint64_t(heads->v << 4) << 16));
                sceVif1PkAddGsAD(vif1Packet, 12, uint64_t((x4 << 4) + 27648) | (uint64_t(((y4 << 4) >> 1) + 30976) << 16));
                sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((heads->u + heads->texWidth) << 4) | (uint64_t((heads->v + heads->texHeight) << 4) << 16));
                sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(n) | (uint64_t(n2) << 16));
                sceVif1PkAddGsAD(vif1Packet, 63, 0);
                heads = heads->next;
                i++;
                i2++;
                if (i >= 129)
                {
                    i = 0;
                    sceVif1PkCloseGifTag(vif1Packet);
                    sceVif1PkCloseDirectCode(vif1Packet);
                    sceVif1PkCnt(vif1Packet, 0);
                    sceVif1PkOpenDirectCode(vif1Packet, 0);
                    sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
                    sceVif1PkAddGsAD(vif1Packet, 0, 342);
                }
            }
        }
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 66, *mgAlpha);
        sceVif1PkAddGsAD(vif1Packet, 71, *mgPixelTest);
        sceVif1PkAddGsAD(vif1Packet, 78, *mgZBuffer);
        sceVif1PkCloseGifTag(vif1Packet);
        sceVif1PkCloseDirectCode(vif1Packet);
    }
    DC_REPLACED(0x12ba20);

    // MGInitVif1Packet(...): it calls sceVif1PkInit, sceVif1PkReset.
    DC_FUNCTION(0x12c720, "MGInitVif1Packet__FP1P1", void, MGInitVif1Packet, (int a0, int a1))
    {
        *packetbuf = a0;
        packetbuf[1] = a1;
        int n = *packetbuf;
        int i = n & 3;
        if (n < 0 && i)
            i -= 4;
        if (i)
            *packetbuf += (4 - i) << 2;
        int n2 = packetbuf[1];
        int i2 = n2 & 3;
        if (n2 < 0 && i2)
            i2 -= 4;
        if (!i2)
            return;
        packetbuf[1] += (4 - i2) << 2;
    }
    DC_REPLACED(0x12c720);

    // StoreImage(): it calls printf, strcpy, sprintf, sceOpen, sceGsSetHalfOffset, FlushCache, sceGsSwapDBuff,
    // sceGsSyncPath and others.
    DC_FUNCTION(0x12c800, "StoreImage__Fv", void, StoreImage, ())
    {
        Frame<0x140> frame;
        if (!*init_4)
        {
            *image_num = 0;
            *init_4 = 1;
        }
        *movie_count = 1;
        int n = *DBuffID;
        printf(int(0x298e08 /* "%d %d %d\n" */), int(*image_num), n, int(*VSyncField));
        int n2 = *movie_count;
        int i = n2 & 1;
        if (n2 < 0 && i)
            i -= 2;
        int sceOpen2 = 0;
        if (i)
        {
            strcpy(frame + 0xc0, 0x298e20 /* "host0:y:/ps2/capture/" */);
            int n3 = *image_num;
            *image_num = n3 + 1;
            sprintf(int(frame + 0x40), int(0x298e38 /* "%si%5d.tga" */), int(frame + 0xc0), n3);
            int i2 = frame + 0x40;
            for (;;)
            {
                int n4 = int8_t(*Pointer<uint8_t>(i2));
                if (!n4)
                    break;
                loopTurned();
                if (int8_t(n4) == 32)
                    *Pointer<uint8_t>(i2) = 48;
                i2++;
            }
            sceOpen2 = sceOpen(int(frame + 0x40), 1538);
        }
        sceGsSetHalfOffset(0x1c75330, 2048, 2048, 0);
        sceGsSetHalfOffset(0x1c75420, 2048, 2048, 0);
        FlushCache();
        sceGsSwapDBuff(g_mgDBuff.address, *DBuffID);
        FlushCache();
        sceGsSyncPath(0);
        int n3 = *DmaCH1;
        *Pointer<uint8_t>(n3) = (*Pointer<uint8_t>(n3) & -65) | 64;
        sceDmaSend(*DmaCH1, *(vifpacket + (n * 32 + 4)).as<uint32_t>());
        sceGsSyncPath(0);
        int n4 = (*DBuffID != 0 ^ 1) & 255;
        int n5 = n4 * 7;
        sceGsSetDefStoreImage(gs_simage.address, int16_t(n5 * 320), 10, 0, 0, 0, 640, 224);
        FlushCache();
        int n6 = *movie_count;
        int i2 = n6 & 1;
        if (n6 < 0 && i2)
            i2 -= 2;
        if (i2)
            sceGsExecStoreImage(gs_simage.address, 0x2100000);
        else
            sceGsExecStoreImage(gs_simage.address, 0x2300000);
        sceGsSyncPath(0);
        sceGsSetHalfOffset(0x1c75330, 2048, 2048, 1);
        sceGsSetHalfOffset(0x1c75420, 2048, 2048, 1);
        FlushCache();
        sceGsSyncPath(0);
        sceGsSwapDBuff(g_mgDBuff.address, *DBuffID);
        FlushCache();
        sceGsSyncPath(0);
        int n7 = *DmaCH1;
        *Pointer<uint8_t>(n7) = (*Pointer<uint8_t>(n7) & -65) | 64;
        sceDmaSend(*DmaCH1, *(vifpacket + (n * 32 + 4)).as<uint32_t>());
        sceGsSyncPath(0);
        int n8 = (*DBuffID != 0 ^ 1) & 255;
        int n9 = n8 * 7;
        sceGsSetDefStoreImage(gs_simage.address, int16_t(n9 * 320), 10, 0, 0, 0, 640, 224);
        FlushCache();
        int n10 = *movie_count;
        int i3 = n10 & 1;
        if (n10 < 0 && i3)
            i3 -= 2;
        if (i3)
            sceGsExecStoreImage(gs_simage.address, 0x2200000);
        else
            sceGsExecStoreImage(gs_simage.address, 0x2400000);
        sceGsSyncPath(0);
        int n11 = *movie_count;
        int i4 = n11 & 1;
        if (n11 < 0 && i4)
            i4 -= 2;
        if (i4)
        {
            sceWrite(sceOpen2, tga_head.address, 18);
            for (int i5 = 0; turn(i5 < 224); i5++)
            {
                int n12 = 223 - i5;
                int n13 = ((n12 * 640) >> 2) << 4;
                int i6 = 0;
                for (int i7 = 0; turn(i7 < 2560); i7 += 4)
                {
                    int n14 = *Pointer<uint8_t>(n13 + 0x2100000 + i7);
                    *Pointer<uint8_t>(n13 + 0x2100000 + i7) = *Pointer<uint8_t>(n13 + 0x2100000 + i7 + 2);
                    *Pointer<uint8_t>(n13 + 0x2100000 + i7 + 2) = n14;
                    int n15 = *Pointer<uint8_t>(n13 + 0x2200000 + i7);
                    *Pointer<uint8_t>(n13 + 0x2200000 + i7) = *Pointer<uint8_t>(n13 + 0x2200000 + i7 + 2);
                    *Pointer<uint8_t>(n13 + 0x2200000 + i7 + 2) = n15;
                    *Pointer<uint8_t>(n13 + 0x2100000 + i6) = *Pointer<uint8_t>(n13 + 0x2100000 + i7);
                    *Pointer<uint8_t>(n13 + 0x2100000 + i6 + 1) = *Pointer<uint8_t>(n13 + 0x2100000 + i7 + 1);
                    *Pointer<uint8_t>(n13 + 0x2100000 + i6 + 2) = *Pointer<uint8_t>(n13 + 0x2100000 + i7 + 2);
                    *Pointer<uint8_t>(n13 + 0x2200000 + i6) = *Pointer<uint8_t>(n13 + 0x2200000 + i7);
                    *Pointer<uint8_t>(n13 + 0x2200000 + i6 + 1) = *Pointer<uint8_t>(n13 + 0x2200000 + i7 + 1);
                    *Pointer<uint8_t>(n13 + 0x2200000 + i6 + 2) = *Pointer<uint8_t>(n13 + 0x2200000 + i7 + 2);
                    i6 += 3;
                }
                sceWrite(sceOpen2, n13 + 0x2200000, 1920);
                sceWrite(sceOpen2, n13 + 0x2100000, 1920);
            }
        }
        int n12 = *movie_count;
        int i5 = n12 & 1;
        if (n12 < 0 && i5)
            i5 -= 2;
        if (i5)
            sceClose(sceOpen2);
        ++*movie_count;
    }
    DC_REPLACED(0x12c800);

    // MGBeginFrame(): it calls fptosi, sceVu0CopyVector, sceVu0UnitMatrix, MGClearScreen, MGClearZBuffer.
    DC_FUNCTION(0x12cd90, "MGBeginFrame__Fv", void, MGBeginFrame, ())
    {
        World &w = world();
        w.hCount = 0;
        Float red = mgBackColor().red;
        mgDBuff().clearR0 = fptosi(red);
        Float green = mgBackColor().green;
        mgDBuff().clearG0 = fptosi(green);
        Float blue = mgBackColor().blue;
        mgDBuff().clearB0 = fptosi(blue);
        Float alpha = mgBackColor().alpha;
        mgDBuff().clearA0 = fptosi(alpha);
        mgDBuff().clearR1 = fptosi(red);
        mgDBuff().clearG1 = fptosi(green);
        mgDBuff().clearB1 = fptosi(blue);
        mgDBuff().clearA1 = fptosi(alpha);
        if (*DBuffID)
            *ActiveData = ActiveData0.address;
        else
            *ActiveData = ActiveData1.address;
        *Pointer<uint32_t>(*ActiveData + 8) = 0;
        w.workBuffer->used = 0;
        *g_GiftagAD.as<Quad>() = Quad{};
        giftagAD().eopByte = (giftagAD().eopByte & -129) | 128;
        giftagAD().nregByte = (giftagAD().nregByte & -241) | 16;
        giftagAD().regsByte = (giftagAD().regsByte & -16) | 14;
        mgZeroVector().x = 0.0f;
        mgZeroVector().y = 0.0f;
        mgZeroVector().z = 0.0f;
        mgZeroVector().w = 0.0f;
        mgUnitVector().x = 1.0f;
        mgUnitVector().y = 1.0f;
        mgUnitVector().z = 1.0f;
        mgUnitVector().w = 1.0f;
        sceVu0CopyVector(g_mgZeroVector2.address, g_mgZeroVector.address);
        sceVu0CopyVector(g_mgUnitVector2.address, g_mgUnitVector.address);
        mgZeroVector2().w = 1.0f;
        mgUnitVector2().w = 0.0f;
        sceVu0UnitMatrix(mgUnitMatrix.address);
        sceVu0UnitMatrix(g_mgZeroMatrix.address);
        mgZeroMatrix().m00 = 0.0f;
        mgZeroMatrix().m11 = 0.0f;
        mgZeroMatrix().m22 = 0.0f;
        mgZeroMatrix().m33 = 0.0f;
        if (w.mgClearBackFlag)
            MGClearScreen(mgDBuff().clearR0, mgDBuff().clearG0, mgDBuff().clearB0, mgDBuff().clearA0);
        else
            MGClearZBuffer(0);
    }
}
