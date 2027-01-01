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

    DC_FUNCTION(0x12b230, "AxisCalibration__Fi", int, AxisCalibration, (int stick))
    {
        int centered = stick - 128;
        int result;
        if (centered >= 50)
            result = (centered - 49) * 128 / 78;
        else if (centered < -49)
            result = (centered + 50) * 128 / 78;
        else
            result = 0;
        centered = stick - 128;
        return result;
    }

    // int CGamePad::GetLX() ...: a stick, calibrated (AxisCalibration, its call returning to `site`).
    DC_FUNCTION(0x12b2b0, "GetRX__8CGamePadFv", int, CGamePad_GetRX, (Pointer<CGamePad> self))
    {
        return AxisCalibration(self->pads[0].rightX);
    }
    DC_FUNCTION(0x12b2e0, "GetRY__8CGamePadFv", int, CGamePad_GetRY, (Pointer<CGamePad> self))
    {
        return AxisCalibration(self->pads[0].rightY);
    }
    DC_FUNCTION(0x12b310, "GetLX__8CGamePadFv", int, CGamePad_GetLX, (Pointer<CGamePad> self))
    {
        return AxisCalibration(self->pads[0].leftX);
    }
    DC_FUNCTION(0x12b340, "GetLY__8CGamePadFv", int, CGamePad_GetLY, (Pointer<CGamePad> self))
    {
        return AxisCalibration(self->pads[0].leftY);
    }
    DC_FUNCTION(0x12b690, "GetRXf__8CGamePadFv", Float, CGamePad_GetRXf, (Pointer<CGamePad> self))
    {
        return Float(CGamePad_GetRX(self)) / 128.0f;
    }
    DC_FUNCTION(0x12b6d0, "GetRYf__8CGamePadFv", Float, CGamePad_GetRYf, (Pointer<CGamePad> self))
    {
        return Float(CGamePad_GetRY(self)) / 128.0f;
    }
    DC_FUNCTION(0x12b710, "GetLXf__8CGamePadFv", Float, CGamePad_GetLXf, (Pointer<CGamePad> self))
    {
        return Float(CGamePad_GetLX(self)) / 128.0f;
    }
    DC_FUNCTION(0x12b750, "GetLYf__8CGamePadFv", Float, CGamePad_GetLYf, (Pointer<CGamePad> self))
    {
        return Float(CGamePad_GetLY(self)) / 128.0f;
    }

    // int CGamePad::On(int buttons): any of them down.
    DC_FUNCTION(0x12b810, "On__8CGamePadFi", int, CGamePad_On, (Pointer<CGamePad> self, int buttons))
    {
        return !self->keyLock && self->pads[0].buttons & buttons;
    }
    DC_FUNCTION(0x12b840, "On2__8CGamePadFi", int, CGamePad_On2, (Pointer<CGamePad> self, int buttons))
    {
        return !self->keyLock && self->pads[1].buttons & buttons;
    }

    // int CGamePad::Down(int buttons): any of them pressed this frame (down now, not the frame before).
    DC_FUNCTION(0x12b870, "Down__8CGamePadFi", int, CGamePad_Down, (Pointer<CGamePad> self, int buttons))
    {
        return !self->keyLock && self->pads[0].buttons & ~self->padsBefore[0].buttons & buttons;
    }
    DC_FUNCTION(0x12b8b0, "Down2__8CGamePadFi", int, CGamePad_Down2, (Pointer<CGamePad> self, int buttons))
    {
        return !self->keyLock && self->pads[1].buttons & ~self->padsBefore[1].buttons & buttons;
    }

    DC_FUNCTION(0x12b9b0, "VibrationEnable__8CGamePadFi", void, CGamePad_VibrationEnable, (Pointer<CGamePad> self, int vibration))
    {
        self->vibration = vibration;
    }

    // int pad_button_read(PAD_STATUS *status, int port, int slot): scePadRead into sp + 0x30; 0 when it reads
    // nothing or its first byte (the result) is not 0. Else the buttons (bytes 2, 3, active low) inverted into
    // status + 0 and kept (world.h: padLastButtons), the sticks (bytes 4..7) into + 0x10, + 0xC, + 8, + 4, and the
    // mode (byte 1's upper four bits) returned.
    DC_FUNCTION(0x12a830, "pad_button_read__FP10PAD_STATUSii", int, pad_button_read, (Pointer<PadStatus> status, int port, int slot))
    {
        Frame<0x50> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        World &w = world();
        if (!w.padLastStarted)
        {
            w.padLastButtons = 0;
            w.padLastStarted = 1;
        }
        int result = 0;
        if (!scePadRead(port, slot, bytes))
            return 0;
        if (!bytes[0])
        {
            int padLastButtons = ((bytes[2] << 8) | bytes[3]) ^ 65535;
            status->buttons = padLastButtons & 65535;
            status->rightX = bytes[4];
            status->rightY = bytes[5];
            status->leftX = bytes[6];
            status->leftY = bytes[7];
            w.padLastButtons = padLastButtons;
            result = bytes[1] >> 4;
        }
        return result;
    }

    // void CGamePad::UpDate(): the pad read for the frame (its buttons, their presses and repeats, the sticks; the
    // warp's hook wraps it).
    DC_FUNCTION(0x12ad70, "UpDate__8CGamePadFv", void, CGamePad_UpDate, (Pointer<CGamePad> self))
    {
        World &w = world();
        if (!w.padCountSet)
        {
            w.padRepeatCount = 0;
            w.padCountSet = 1;
        }
        copyBlock(AddressOf(self, padsBefore[0]), AddressOf(self, pads[0]), 76, 4);
        read_pad(AddressOf(self, pads[0]), 0, 0);
        copyBlock(AddressOf(self, padsBefore[1]), AddressOf(self, pads[1]), 76, 4);
        read_pad(AddressOf(self, pads[1]), 1, 0);
        for (int i = 0; turn(i < 2); i++)
        {
            int menuMode = AddressOf(self, menuMode)[i];
            if (menuMode < 0)
                menuMode = 0;
            if (menuMode > 0)
            {
                if (menuMode < CGamePad_GetLX(self))
                    self->pads[i].buttons |= 8192;
                int lX = CGamePad_GetLX(self);
                int upLimit = 0 - menuMode;
                if (lX < upLimit)
                    self->pads[i].buttons |= 32768;
                if (menuMode < CGamePad_GetLY(self))
                    self->pads[i].buttons |= 16384;
                if (CGamePad_GetLY(self) < upLimit)
                    self->pads[i].buttons |= 4096;
            }
        }
        int button = 1;
        int count = 0;
        while (turn(count < 32))
        {
            if (self->repeats[0].mask & button)
            {
                if (!(button & (self->pads[0].buttons & self->repeats[0].mask)))
                {
                    self->repeats[0].counts[count] = 0;
                    self->repeats[0].repeating &= ~button;
                }
                else
                {
                    self->repeats[0].counts[count]++;
                    if (self->repeats[0].counts[count] >= self->repeats[0].delays[count])
                        self->repeats[0].repeating |= button;
                }
                if (self->repeats[0].counts[count] >= self->repeats[0].intervals[count] && self->repeats[0].repeating & button)
                {
                    self->pads[0].buttons &= ~button;
                    self->repeats[0].counts[count] = 0;
                }
            }
            count++;
            button = button << 1;
        }
        for (int i = 0; turn(i < 2); i++)
        {
            if (self->pads[i].buttons & 4096 && self->pads[i].buttons & 16384)
                self->pads[i].buttons &= -20481;
            if (self->pads[i].buttons & 8192 && self->pads[i].buttons & 32768)
                self->pads[i].buttons = self->pads[i].buttons & -40961;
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
        w.padRepeatCount = !w.padRepeatCount;
    }

    // CGamePad::Init(): it calls sceGsSyncV, printf.
    DC_FUNCTION(0x12a610, "Init__8CGamePadFv", void, CGamePad_Init, (Pointer<CGamePad> self))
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
        for (int repeat = 0; turn(repeat < 2); repeat++)
        {
            self->pads[repeat].phase = 0;
            self->pads[repeat].buttons = 0;
            self->pads[repeat].rightY = 0;
            self->pads[repeat].rightX = 0;
            self->pads[repeat].leftY = 0;
            self->pads[repeat].leftX = 0;
            for (int motor = 0; turn(motor < 6); motor++)
            {
                self->pads[repeat].motors[motor] = 0;
                self->pads[repeat].motorTimers[repeat] = 0;
            }
            AddressOf(self, menuMode)[repeat] = 0;
            self->repeats[repeat].mask = 0;
            self->repeats[repeat].repeating = 0;
            for (int count = 0; turn(count < 32); count++)
            {
                self->repeats[repeat].counts[count] = 0;
                self->repeats[repeat].intervals[count] = 0;
                self->repeats[repeat].delays[count] = 0;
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
    DC_FUNCTION(0x12b370, "GetRX2__8CGamePadFv", int, CGamePad_GetRX2, (Pointer<CGamePad> self))
    {
        return AxisCalibration(self->pads[1].rightX);
    }

    // CGamePad::GetRY2(): it calls AxisCalibration.
    DC_FUNCTION(0x12b3a0, "GetRY2__8CGamePadFv", int, CGamePad_GetRY2, (Pointer<CGamePad> self))
    {
        return AxisCalibration(self->pads[1].rightY);
    }

    // CGamePad::GetLX2(): it calls AxisCalibration.
    DC_FUNCTION(0x12b3d0, "GetLX2__8CGamePadFv", int, CGamePad_GetLX2, (Pointer<CGamePad> self))
    {
        return AxisCalibration(self->pads[1].leftX);
    }

    // CGamePad::GetLY2(): it calls AxisCalibration.
    DC_FUNCTION(0x12b400, "GetLY2__8CGamePadFv", int, CGamePad_GetLY2, (Pointer<CGamePad> self))
    {
        return AxisCalibration(self->pads[1].leftY);
    }

    // CGamePad::AllOn(): it calls CGamePad::GetRX, CGamePad::GetRY, CGamePad::GetLX, CGamePad::GetLY, CGamePad::GetRX2,
    // CGamePad::GetRY2, CGamePad::GetLX2, CGamePad::GetLY2.
    DC_FUNCTION(0x12b430, "AllOn__8CGamePadFv", int, CGamePad_AllOn, (Pointer<CGamePad> self))
    {
        int held = ((self->pads[1].buttons | self->pads[0].buttons) & 65535) | // (the port's action bits are above: dc_actions.h)
                    CGamePad_GetRX(self);
        int rY = held | CGamePad_GetRY(self);
        int lX = CGamePad_GetLX(self) | rY;
        int lY = CGamePad_GetLY(self) | lX;
        int rX = CGamePad_GetRX2(self) | lY;
        rY = CGamePad_GetRY2(self) | rX;
        lX = CGamePad_GetLX2(self) | rY;
        return CGamePad_GetLY2(self) | lX;
    }

    // CGamePad::CancelAutoRepeat(int): a leaf (no calls).
    DC_FUNCTION(0x12b4f0, "CancelAutoRepeat__8CGamePadFi", void, CGamePad_CancelAutoRepeat, (Pointer<CGamePad> self, int buttons))
    {
        int button = 1;
        int count = 0;
        while (turn(count < 32))
        {
            if (buttons & button)
            {
                uint64_t keep = ~uint64_t(button);
                self->repeats[0].mask &= int(keep);
                self->repeats[0].repeating &= int(keep);
                self->repeats[0].counts[count] = 0;
                self->repeats[0].delays[count] = 0;
                self->repeats[0].intervals[count] = 0;
            }
            count++;
            button = button << 1;
        }
    }

    // CGamePad::SetAutoRepeat(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x12b560, "SetAutoRepeat__8CGamePadFiii", void, CGamePad_SetAutoRepeat, (Pointer<CGamePad> self, int buttons, int delays, int intervals))
    {
        int button = 1;
        int count = 0;
        while (turn(count < 32))
        {
            if (!(self->repeats[0].mask & button) && buttons & button)
            {
                self->repeats[0].mask |= button;
                self->repeats[0].repeating &= ~button;
                self->repeats[0].counts[count] = 0;
                self->repeats[0].delays[count] = delays;
                self->repeats[0].intervals[count] = intervals;
            }
            count++;
            button = button << 1;
        }
    }

    // CGamePad::KeyLock(int): a leaf (no calls).
    DC_FUNCTION(0x12b5e0, "KeyLock__8CGamePadFi", void, CGamePad_KeyLock, (Pointer<CGamePad> self, int keyLock))
    {
        self->keyLock = keyLock;
    }

    // CGamePad::KeyLock2(int): a leaf (no calls).
    DC_FUNCTION(0x12b5f0, "KeyLock2__8CGamePadFi", void, CGamePad_KeyLock2, (Pointer<CGamePad> self, int keyLock2))
    {
        self->keyLock2 = keyLock2;
    }

    // CGamePad::GetPadOn(): a leaf (no calls).
    DC_FUNCTION(0x12b600, "GetPadOn__8CGamePadFv", int, CGamePad_GetPadOn, (Pointer<CGamePad> self))
    {
        if (self->keyLock)
            return 0;
        return self->pads[0].buttons & 65535;
    }

    // CGamePad::GetPadDown(): a leaf (no calls).
    DC_FUNCTION(0x12b630, "GetPadDown__8CGamePadFv", int, CGamePad_GetPadDown, (Pointer<CGamePad> self))
    {
        if (self->keyLock)
            return 0;
        return self->pads[0].buttons & ~int(self->padsBefore[0].buttons) & 65535;
    }

    // CGamePad::GetPadUp(): a leaf (no calls).
    DC_FUNCTION(0x12b660, "GetPadUp__8CGamePadFv", int, CGamePad_GetPadUp, (Pointer<CGamePad> self))
    {
        if (self->keyLock)
            return 0;
        return ~int(self->pads[0].buttons) & self->padsBefore[0].buttons & 65535;
    }

    // CGamePad::GetLXf2(): it calls CGamePad::GetLX2.
    DC_FUNCTION(0x12b790, "GetLXf2__8CGamePadFv", Float, CGamePad_GetLXf2, (Pointer<CGamePad> self))
    {
        return Float(CGamePad_GetLX2(self)) / 128.0f;
    }

    // CGamePad::GetLYf2(): it calls CGamePad::GetLY2.
    DC_FUNCTION(0x12b7d0, "GetLYf2__8CGamePadFv", Float, CGamePad_GetLYf2, (Pointer<CGamePad> self))
    {
        return Float(CGamePad_GetLY2(self)) / 128.0f;
    }

    // CGamePad::AutoRepeatOff(): it calls CGamePad::CancelAutoRepeat.
    DC_FUNCTION(0x12b8f0, "AutoRepeatOff__8CGamePadFv", void, CGamePad_AutoRepeatOff, (Pointer<CGamePad> self))
    {
        CGamePad_CancelAutoRepeat(self, -1);
    }

    // CGamePad::MenuModeOn(int): a leaf (no calls).
    DC_FUNCTION(0x12b920, "MenuModeOn__8CGamePadFi", void, CGamePad_MenuModeOn, (Pointer<CGamePad> self, int menuMode))
    {
        self->menuMode = menuMode;
    }

    // CGamePad::MenuModeOff(): a leaf (no calls).
    DC_FUNCTION(0x12b930, "MenuModeOff__8CGamePadFv", void, CGamePad_MenuModeOff, (Pointer<CGamePad> self))
    {
        self->menuMode = 0;
    }

    // CGamePad::SetVibration(int, int, int): a leaf (no calls).
    DC_FUNCTION(0x12b940, "SetVibration__8CGamePadFiii", void, CGamePad_SetVibration, (Pointer<CGamePad> self, int motor, int motors, int motorTimers))
    {
        if (!self->vibration)
            return;
        if (motor < 0)
            return;
        if (motor >= 2)
            return;
        if (motorTimers < 0)
            return;
        if (motorTimers >= 1201)
            return;
        self->pads[0].motorTimers[motor] = motorTimers;
        if (!motor)
            motors = motors != 0;
        self->pads[0].motors[motor] = motors;
    }

    // CGamePad::StopVibration(): it calls CGamePad::SetVibration, CGamePad::Step.
    DC_FUNCTION(0x12b9c0, "StopVibration__8CGamePadFv", void, CGamePad_StopVibration, (Pointer<CGamePad> self))
    {
        CGamePad_SetVibration(self, 0, 0, 0);
        CGamePad_SetVibration(self, 1, 0, 0);
        CGamePad_Step(self);
    }

    // CSpriteTable::AddTable(int, int, MG_SPRITE *, int, int): it calls CSpriteTable::GetNext.
    DC_FUNCTION(0x12be90, "AddTable__12CSpriteTableFiiP9MG_SPRITEii", void, CSpriteTable_AddTable, (Pointer<CSpriteTable> self, int x, int y, Pointer<MgSprite> mgSprite, int tail, int alignment))
    {
        if (tail < 0)
            tail = 0;
        if (tail >= self->count)
            tail = self->count - 1;
        Pointer<SpriteTableEntry> tails = self->tails[tail];
        if (!tails)
            return;
        tails->tex0 = mgSprite->tex0;
        tails->x = x;
        tails->y = y;
        tails->width = mgSprite->width;
        tails->height = mgSprite->height;
        tails->u = mgSprite->u;
        tails->v = mgSprite->v;
        tails->texWidth = mgSprite->width;
        tails->texHeight = mgSprite->height;
        tails->red = mgSprite->red;
        tails->green = mgSprite->green;
        tails->blue = mgSprite->blue;
        tails->alpha = mgSprite->alpha;
        if (alignment & 1)
            tails->x -= tails->width;
        if (alignment & 2)
            tails->y -= tails->height;
        if (alignment & 4)
            tails->x -= int16_t(tails->width >> 1);
        if (alignment & 8)
            tails->y -= int16_t(tails->height >> 1);
        tails->next = Pointer<SpriteTableEntry>(CSpriteTable_GetNext(self));
        self->tails[tail] = tails->next;
    }

    // CSpriteTable::AddTable(int, int, sceGsTex0 *, RECT *, int, int): it calls CSpriteTable::AddTable.
    DC_FUNCTION(0x12bff0, "AddTable__12CSpriteTableFiiP9sceGsTex0P4RECTii", void, CSpriteTable_AddTable2, (Pointer<CSpriteTable> self, int x, int y, Pointer<GsTex0Reg> gsTex0Reg, Pointer<ScreenRect> screenRect, int tail, int alignment))
    {
        Frame<0x40> frame;
        Pointer<MgSprite> mgSprite(frame + 0x10);
        mgSprite->tex0 = gsTex0Reg->value;
        uint32_t y2 = screenRect->y;
        uint32_t width = screenRect->width;
        uint32_t height = screenRect->height;
        mgSprite->u = screenRect->x;
        mgSprite->v = y2;
        mgSprite->width = width;
        mgSprite->height = height;
        mgSprite->red = 128;
        mgSprite->green = 128;
        mgSprite->blue = 128;
        mgSprite->alpha = 128;
        CSpriteTable_AddTable(self, x, y, mgSprite, tail, alignment);
    }

    // CSpriteTable::Initialize(SPRITE_TABLE *, int, int): it calls CSpriteTable::ClearPointer.
    DC_FUNCTION(0x12c060, "Initialize__12CSpriteTableFP12SPRITE_TABLEii", void, CSpriteTable_Initialize, (Pointer<CSpriteTable> self, Pointer<CSpriteTable> entries, int entryCount, int count2))
    {
        self->count = count2;
        if (self->count >= 17)
            self->count = 16;
        self->entries = entries;
        self->entryCount = entryCount;
        self->entriesEnd = entries.address + entryCount * 56;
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
        self->nextFree = self->entries.address;
        for (int head = 0; turn(head < self->count); head++)
        {
            self->heads[head] = Pointer<SpriteTableEntry>(CSpriteTable_GetNext(self));
            self->heads[head]->next = nullptr;
            self->tails[head] = self->heads[head];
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
        sceVu0CopyVector(g_mgZeroVector2, g_mgZeroVector);
        sceVu0CopyVector(g_mgUnitVector2, g_mgUnitVector);
        mgZeroVector2().w = 1.0f;
        mgUnitVector2().w = 0.0f;
        sceVu0UnitMatrix(mgUnitMatrix);
        sceVu0UnitMatrix(g_mgZeroMatrix);
        mgZeroMatrix().m00 = 0.0f;
        mgZeroMatrix().m11 = 0.0f;
        mgZeroMatrix().m22 = 0.0f;
        mgZeroMatrix().m33 = 0.0f;
        CreateSinTable();
        at_113de8(VSyncCallBack.address);
        w.vsyncCallback = 0;
        w.vcount = 0;
    }

    // MGInitVSyncCallBack(void (*)() *): a leaf (no calls). It spins while the VSync callback runs (gp - 0x73e4), then
    // sets the callback; its spin's checkpoint is its own entry (a thread let go there comes back as a new call).
    // It waits: DC_WAITS.
    DC_FUNCTION(0x12c700, "MGInitVSyncCallBack__FPFi_i", void, MGInitVSyncCallBack, (int vsyncCallback))
    {
        World &w = world();
        for (;; loopTurned())
        {
            if (!w.vsyncCallbackActive)
            {
                w.vsyncCallback = vsyncCallback;
                return;
            }
        }
    }
    DC_WAITS(0x12c700);

    // VSyncCallBack(int): the vblank interrupt's handler (MGInit's AddIntcHandler). Inside it (gp - 0x73e4 set), the
    // field from the GS CSR (0x12001000, which the port answers natively at its native site) to gp - 0x7428, the
    // game's callback (gp - 0x73e8, MGInitVSyncCallBack's) called, the vblank count (gp - 0x73f0) up; interrupts
    // enabled again (ei, as the original). It calls iFlushCache. An interrupt handler that enables interrupts: the
    // check cannot run it twice (the main loop then waits for ever), so it runs as in the on mode: DC_WAITS.
    DC_FUNCTION(0x12c170, "VSyncCallBack__Fi", int, VSyncCallBack, (int cause))
    {
        World &w = world();
        iFlushCache();
        w.vsyncCallbackActive = 1;
        *VSyncField = !(portSite(0x12c19c, {}, 2) & 1);
        if (w.vsyncCallback)
            callAt<void>(uint32_t(w.vsyncCallback), cause);
        w.vcount++;
        w.vsyncCallbackActive = 0;
        enableInterrupts();
        iFlushCache();
        return 0;
    }
    DC_WAITS(0x12c170);

    // read_pad(PAD_STATUS *, int, int): it calls scePadGetState, scePadInfoMode, scePadSetMainMode, scePadInfoAct,
    // scePadSetActAlign, pad_button_read.
    DC_FUNCTION(0x12a900, "read_pad__FP10PAD_STATUSii", void, read_pad, (Pointer<PadStatus> status, int port, int slot))
    {
        status->padState = scePadGetState(port, slot);
        if (!status->padState)
            status->phase = 0;
        int flag = 0;
        switch (status->phase)
        {
        case 42:
            if (scePadGetState(port, slot) != 5)
                status->phase = 0;
            break;
        case 70:
            if (!scePadInfoAct(port, slot, -1, 0))
                status->phase = 99;
            status->actAlign0 = 0;
            status->actAlign1 = 1;
            for (int i = 2; turn(i < 6); i++)
                AddressOf(status, actAlign0)[i] = 255;
            if (scePadSetActAlign(port, slot, int(AddressOf(status, actAlign0).address)))
                status->phase++;
            break;
        case 71:
            if (scePadGetState(port, slot) != 5)
                status->phase = 99;
            break;
        default:
            switch (status->phase)
            {
            case 0:
            {
                if (status->padState != 6 && status->padState != 2)
                    break;
                int scePadInfoMode2 = scePadInfoMode(port, slot, 1, 0);
                if (!scePadInfoMode2)
                    break;
                status->padId = scePadInfoMode(port, slot, 2, 0);
                int padId = status->padId;
                if (padId > 0)
                    scePadInfoMode2 = padId;
                if (scePadInfoMode2 == 768)
                {
                    status->phase = 99;
                    break;
                }
                if (scePadInfoMode2 == 256)
                {
                    status->phase = 99;
                    break;
                }
                if (scePadInfoMode2 == 7)
                {
                    status->phase = 70;
                    break;
                }
                if (scePadInfoMode2 == 6)
                {
                    status->phase = 99;
                    break;
                }
                if (scePadInfoMode2 == 5)
                {
                    status->phase = 99;
                    break;
                }
                if (scePadInfoMode2 != 4)
                {
                    status->phase = 99;
                    break;
                }
                status->phase = 40;
                break;
            }
            default:
            {
                if (status->padState != 6 && status->padState != 2)
                    break;
                int pad_button_read2 = pad_button_read(status, port, slot);
                status->readMode = pad_button_read2;
                if (!pad_button_read2)
                    break;
                if (status->lastReadMode && status->readMode != status->lastReadMode)
                {
                    status->lastReadMode = 0;
                    status->phase = 0;
                }
                else
                    flag = 1;
                status->lastReadMode = status->readMode;
                break;
            }
            case 40:
                if (!scePadInfoMode(port, slot, 2, 0))
                {
                    status->phase = 99;
                    break;
                }
                status->phase++;
                [[fallthrough]];
            case 41:
                if (scePadSetMainMode(port, slot, 1, 3) == 1)
                    status->phase++;
                break;
            }
            break;
        }
        if (!flag)
        {
            status->buttons = 0;
            status->leftY = 128;
            status->leftX = 128;
            status->rightY = 128;
            status->rightX = 128;
        }
        if (status->readMode != 4)
            return;
        status->leftY = 128;
        status->leftX = 128;
        status->rightY = 128;
        status->rightX = 128;
    }
    DC_REPLACED(0x12a900);

    // CGamePad::Step(): it calls scePadSetActDirect.
    DC_FUNCTION(0x12b140, "Step__8CGamePadFv", void, CGamePad_Step, (Pointer<CGamePad> self))
    {
        for (int i = 0; turn(i < 2); i++)
        {
            if (!self->vibration)
            {
                self->pads[i].motors[0] = 0;
                self->pads[i].motors[1] = 0;
            }
            if (self->pads[i].motorTimers[0] > 0)
                self->pads[i].motorTimers[0]--;
            else
            {
                self->pads[i].motorTimers[0] = 0;
                self->pads[i].motors[0] = 0;
            }
            if (self->pads[i].motorTimers[1] > 0)
                self->pads[i].motorTimers[1]--;
            else
            {
                self->pads[i].motorTimers[1] = 0;
                self->pads[i].motors[1] = 0;
            }
        }
        scePadSetActDirect(0, 0, int(AddressOf(self, pads[0].motors[0]).address));
    }
    DC_REPLACED(0x12b140);

    // CSpriteTable::DrawTable(): it calls GetVif1Packet, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_FUNCTION(0x12ba20, "DrawTable__12CSpriteTableFv", void, CSpriteTable_DrawTable, (Pointer<CSpriteTable> self))
    {
        Frame<0xe0> frame;
        Pointer<uint64_t> values(frame + 0xc0);
        Pointer<GsTestFields> gsTestFields(frame + 0xc8);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xd0);
        Pointer<uint64_t> values2(frame + 0xd0);
        Pointer<Float> q(frame + 0xdc);
        int i = 0;
        int vif1Packet = GetVif1Packet();
        copyBytes(values, mgAlpha, 8);
        copyBytes(gsTestFields, mgPixelTest, 8);
        gsTestFields->alphaTest &= -2;
        gsTestFields->alphaFail &= -65;
        gsTestFields->depthTest = (gsTestFields->depthTest & -2) | 1;
        gsTestFields->depthTest = (gsTestFields->depthTest & -7) | 2;
        copyBytes(values2, mgZBuffer, 8);
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        sceVif1PkCnt(vif1Packet, 0);
        sceVif1PkOpenDirectCode(vif1Packet, 0);
        sceVif1PkOpenGifTag(vif1Packet, *g_GiftagAD.as<Quad>());
        sceVif1PkAddGsAD(vif1Packet, 63, 0);
        sceVif1PkAddGsAD(vif1Packet, 66, values[0]);
        sceVif1PkAddGsAD(vif1Packet, 71, *gsTestFields.as<uint64_t>());
        sceVif1PkAddGsAD(vif1Packet, 78, values2[0]);
        sceVif1PkAddGsAD(vif1Packet, 20, 1);
        sceVif1PkAddGsAD(vif1Packet, 0, 342);
        int count = 0;
        for (int head = self->count - 1; turn(head >= 0); head--)
        {
            Pointer<SpriteTableEntry> heads = self->heads[head];
            while (turn(heads.address != self->tails[head].address))
            {
                *q = 1.0f;
                sceVif1PkAddGsAD(vif1Packet, 1, (uint64_t(q->bits) << 32) | ((uint64_t(int16_t(heads->alpha)) << 24) | ((uint64_t(int16_t(heads->blue)) << 16) | (uint64_t(int16_t(heads->red)) | (uint64_t(int16_t(heads->green)) << 8)))));
                sceVif1PkAddGsAD(vif1Packet, 6, heads->tex0);
                int x = heads->x;
                int y = heads->y;
                int width = ((x + heads->width) << 4) + 27647;
                int height = (((y + heads->height) << 4) >> 1) + 30975;
                sceVif1PkAddGsAD(vif1Packet, 3, uint64_t(heads->u << 4) | (uint64_t(heads->v << 4) << 16));
                sceVif1PkAddGsAD(vif1Packet, 12, uint64_t((x << 4) + 27648) | (uint64_t(((y << 4) >> 1) + 30976) << 16));
                sceVif1PkAddGsAD(vif1Packet, 3, uint64_t((heads->u + heads->texWidth) << 4) | (uint64_t((heads->v + heads->texHeight) << 4) << 16));
                sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(width) | (uint64_t(height) << 16));
                sceVif1PkAddGsAD(vif1Packet, 63, 0);
                heads = heads->next;
                i++;
                count++;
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
    DC_FUNCTION(0x12c720, "MGInitVif1Packet__FP1P1", void, MGInitVif1Packet, (int bufferA, int bufferB))
    {
        *packetbuf = bufferA;
        packetbuf[1] = bufferB;
        int alignment = *packetbuf;
        int i = alignment & 3;
        if (alignment < 0 && i)
            i -= 4;
        if (i)
            *packetbuf += (4 - i) << 2;
        alignment = packetbuf[1];
        i = alignment & 3;
        if (alignment < 0 && i)
            i -= 4;
        if (!i)
            return;
        packetbuf[1] += (4 - i) << 2;
    }
    DC_REPLACED(0x12c720);

    // StoreImage(): it calls printf, strcpy, sprintf, sceOpen, sceGsSetHalfOffset, FlushCache, sceGsSwapDBuff,
    // sceGsSyncPath and others.
    DC_FUNCTION(0x12c800, "StoreImage__Fv", void, StoreImage, ())
    {
        Frame<0x140> frame;
        Pointer<uint8_t> text(frame + 0x40);
        Pointer<uint8_t> bytes(frame + 0xc0);
        if (!*init_4)
        {
            *image_num = 0;
            *init_4 = 1;
        }
        *movie_count = 1;
        int bufferNo = *DBuffID;
        printf("%d %d %d\n", *image_num, bufferNo, *VSyncField);
        int movieNo = *movie_count;
        int i = movieNo & 1;
        if (movieNo < 0 && i)
            i -= 2;
        int sceOpen2 = 0;
        if (i)
        {
            strcpy(bytes, "host0:y:/ps2/capture/");
            movieNo = *image_num;
            *image_num = movieNo + 1;
            sprintf(text, "%si%5d.tga", bytes, movieNo);
            bytes = text.as<uint8_t>();
            for (;;)
            {
                movieNo = int8_t(*bytes);
                if (!movieNo)
                    break;
                loopTurned();
                if (int8_t(movieNo) == 32)
                    *bytes = 48;
                bytes++;
            }
            sceOpen2 = sceOpen(text, 1538);
        }
        sceGsSetHalfOffset(AddressOf(g_mgDBuff, drawEnv0), 2048, 2048, 0);
        sceGsSetHalfOffset(AddressOf(g_mgDBuff, drawEnv1), 2048, 2048, 0);
        FlushCache();
        sceGsSwapDBuff(g_mgDBuff, *DBuffID);
        FlushCache();
        sceGsSyncPath(0);
        text = Pointer<uint8_t>(*DmaCH1);
        *text = (*text & -65) | 64;
        sceDmaSend(*DmaCH1, *(vifpacket + (bufferNo * 32 + 4)).as<uint32_t>());
        sceGsSyncPath(0);
        sceGsSetDefStoreImage(gs_simage, int16_t(!*DBuffID * 7 * 320), 10, 0, 0, 0, 640, 224);
        FlushCache();
        movieNo = *movie_count;
        i = movieNo & 1;
        if (movieNo < 0 && i)
            i -= 2;
        if (i)
            sceGsExecStoreImage(gs_simage, 0x2100000);
        else
            sceGsExecStoreImage(gs_simage, 0x2300000);
        sceGsSyncPath(0);
        sceGsSetHalfOffset(AddressOf(g_mgDBuff, drawEnv0), 2048, 2048, 1);
        sceGsSetHalfOffset(AddressOf(g_mgDBuff, drawEnv1), 2048, 2048, 1);
        FlushCache();
        sceGsSyncPath(0);
        sceGsSwapDBuff(g_mgDBuff, *DBuffID);
        FlushCache();
        sceGsSyncPath(0);
        text = Pointer<uint8_t>(*DmaCH1);
        *text = (*text & -65) | 64;
        sceDmaSend(*DmaCH1, *(vifpacket + (bufferNo * 32 + 4)).as<uint32_t>());
        sceGsSyncPath(0);
        sceGsSetDefStoreImage(gs_simage, int16_t(!*DBuffID * 7 * 320), 10, 0, 0, 0, 640, 224);
        FlushCache();
        bufferNo = *movie_count;
        i = bufferNo & 1;
        if (bufferNo < 0 && i)
            i -= 2;
        if (i)
            sceGsExecStoreImage(gs_simage, 0x2200000);
        else
            sceGsExecStoreImage(gs_simage, 0x2400000);
        sceGsSyncPath(0);
        bufferNo = *movie_count;
        i = bufferNo & 1;
        if (bufferNo < 0 && i)
            i -= 2;
        if (i)
        {
            sceWrite(sceOpen2, tga_head.address, 18);
            for (int i2 = 0; turn(i2 < 224); i2++)
            {
                bufferNo = ((223 - i2) * 640) >> 2;
                i = 0;
                for (int i3 = 0; turn(i3 < 2560); i3 += 4)
                {
                    movieNo = *Pointer<uint8_t>(bufferNo * 16 + 0x2100000 + i3);
                    *Pointer<uint8_t>(bufferNo * 16 + 0x2100000 + i3) = *Pointer<uint8_t>(bufferNo * 16 + 0x2100000 + i3 + 2);
                    *Pointer<uint8_t>(bufferNo * 16 + 0x2100000 + i3 + 2) = movieNo;
                    int pixel = *Pointer<uint8_t>(bufferNo * 16 + 0x2200000 + i3);
                    *Pointer<uint8_t>(bufferNo * 16 + 0x2200000 + i3) = *Pointer<uint8_t>(bufferNo * 16 + 0x2200000 + i3 + 2);
                    *Pointer<uint8_t>(bufferNo * 16 + 0x2200000 + i3 + 2) = pixel;
                    *Pointer<uint8_t>(bufferNo * 16 + 0x2100000 + i) = *Pointer<uint8_t>(bufferNo * 16 + 0x2100000 + i3);
                    *Pointer<uint8_t>(bufferNo * 16 + 0x2100000 + i + 1) = *Pointer<uint8_t>(bufferNo * 16 + 0x2100000 + i3 + 1);
                    *Pointer<uint8_t>(bufferNo * 16 + 0x2100000 + i + 2) = *Pointer<uint8_t>(bufferNo * 16 + 0x2100000 + i3 + 2);
                    *Pointer<uint8_t>(bufferNo * 16 + 0x2200000 + i) = *Pointer<uint8_t>(bufferNo * 16 + 0x2200000 + i3);
                    *Pointer<uint8_t>(bufferNo * 16 + 0x2200000 + i + 1) = *Pointer<uint8_t>(bufferNo * 16 + 0x2200000 + i3 + 1);
                    *Pointer<uint8_t>(bufferNo * 16 + 0x2200000 + i + 2) = *Pointer<uint8_t>(bufferNo * 16 + 0x2200000 + i3 + 2);
                    i += 3;
                }
                sceWrite(sceOpen2, bufferNo * 16 + 0x2200000, 1920);
                sceWrite(sceOpen2, bufferNo * 16 + 0x2100000, 1920);
            }
        }
        bufferNo = *movie_count;
        i = bufferNo & 1;
        if (bufferNo < 0 && i)
            i -= 2;
        if (i)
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
        sceVu0CopyVector(g_mgZeroVector2, g_mgZeroVector);
        sceVu0CopyVector(g_mgUnitVector2, g_mgUnitVector);
        mgZeroVector2().w = 1.0f;
        mgUnitVector2().w = 0.0f;
        sceVu0UnitMatrix(mgUnitMatrix);
        sceVu0UnitMatrix(g_mgZeroMatrix);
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
