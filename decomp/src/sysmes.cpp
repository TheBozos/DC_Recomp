// The system message: the one-line window the game shows over everything (a ClsMes at 0x1CFB630), its message, where
// it is drawn, how long it stays and whether it waits for a button. All of its state left guest RAM for the native
// world (world.h: systemMes...), so every routine that reads or writes it is here, resumable at every label after
// which it touches it.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    { // CGamePad::Down(button), the first pad
        constexpr uint32_t kButton = 0x40;               // the button a waiting message waits for

    }

    // int SystemMesCheck(): whether a system message is up (frames left > 0).
    DC_FUNCTION(0x160110, "SystemMesCheck__Fv", int, SystemMesCheck, ())
    {
        return world().systemMesLeft > 0;
    }

    // void ClearSystemMes(): the window emptied (MakeMesWin(-1)), the message none, the timing cleared. v1 -1.
    DC_FUNCTION(0x1600d0, "ClearSystemMes__Fv", void, ClearSystemMes, ())
    {
        World &w = world();
        ClsMes_MakeMesWin(SystemMessage, -1);
        w.systemMes = -1;
        w.systemMesLeft = 0;
        w.systemMesWait = 0;
        w.systemMesDelay = 0;
    }

    // void SystemMesStep(): a frame of the message. While delayed, the delay counts down and nothing else. Else: a
    // message at its last frame is cleared; the window steps (when there is a message); the frames left count down,
    // except a waiting message's last two, held until the button is pressed. v1 as the original leaves it.
    DC_FUNCTION(0x160120, "SystemMesStep__Fv", void, SystemMesStep, ())
    {
        World &w = world();
        if (w.systemMesDelay > 0)
        {
            w.systemMesDelay--;
            return;
        }
        if (w.systemMesLeft == 1)
            ClearSystemMes();
        if (w.systemMes > 0)
            ClsMes_Step(SystemMessage);
        if (w.systemMesWait && w.systemMesLeft == 2 && !CGamePad_Down(GamePad, kButton))
            return;
        if (w.systemMesLeft <= 0)
            return;
        w.systemMesLeft--;
    }

    // void SystemMesDraw(): the window drawn once its delay is over and while there is a message: the font texture
    // (0x133070 with the menu's texture list at 0x1C75870 and the font at 0x1CFCD7C), the filter off (setbilinear),
    // the window placed (x = 0x140 - 7 * its width (+ 0x18) halved... as the original's shifts, y 0x159, its
    // position), drawn (0x153310). s0 the x; at 0x1D00000 as the original leaves it.
    DC_FUNCTION(0x1601e0, "SystemMesDraw__Fv", void, SystemMesDraw, ())
    {
        World &w = world();
        if (w.systemMesDelay > 0)
            return;
        if (w.systemMes <= 0)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, systemMessage().fontTexture);
        int n = SystemMessage->cols;
        setbilinear(0);
        SystemMessage->x = 320 - int(int64_t(uint64_t(n * 7) << 33) >> 33);
        SystemMessage->y = 345;
        SystemMessage->anchorMode = w.systemMesPos;
        ClsMes_DrawMesWin(SystemMessage);
    }

    // void SetSystemMes(int message, int frames, int pos, int wait, int *a, int *b): a message up: its two lists of 4
    // values copied (to 0x1CFCD10 and 0x1CFCD38, -1 for a negative one, when given), the window made, the state set.
    // s2 message, s1 frames, s0 pos; a1 the index, t0/t1 the lists; the loops' heads 0x160688 and 0x1606D8.
    DC_FUNCTION(0x160650, "SetSystemMes__FiiiiPiPi", void, SetSystemMes, (int message, int frames, int pos3, int wait2, int a2, int b))
    {
        World &w = world();
        w.systemMesWait = wait2;
        if (a2)
        {
            for (int i = 0; turn(i < 4); i++)
            {
                SystemMessage->textVars[i] = -1;
                int n = *Pointer<uint32_t>(a2);
                if (n >= 0)
                    SystemMessage->textVars[i] = n;
                a2 += 4;
            }
        }
        if (b)
        {
            for (int i = 0; turn(i < 4); i++)
            {
                SystemMessage->numbers[i] = -1;
                int n = *Pointer<uint32_t>(b);
                if (n >= 0)
                    SystemMessage->numbers[i] = n;
                b += 4;
            }
        }
        ClsMes_MakeMesWin(SystemMessage, message);
        w.systemMes = message;
        w.systemMesLeft = frames;
        w.systemMesPos = pos3;
    }

    // void LoadSystemMessage(): the system messages loaded (by the language) and set (InitSystemMes).
    DC_FUNCTION(0x140f70, "LoadSystemMessage__Fv", void, LoadSystemMessage, ())
    {
        Frame<0x60> frame;
        Pointer<FileSize> fileSize(frame + 0x5c);
        World &w = world();
        systemMesBuffer().used = 0;
        CDataAlloc_1_6000_Align64(g_SystemMesBuffer);
        w.systemMesEntry = AddressOf(g_SystemMesBuffer, gap000[systemMesBuffer().used * 16]).address;
        int i = 0x251c10 /* "meswin/system" */;
        int i2 = frame + 0x10;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int languageCode = w.languageCode;
        if (languageCode > 0)
            sprintf(int(frame + 0x10), int(0x2993a0 /* "meswin/system_%d" */), languageCode);
        strcat(frame + 0x10, 0x2993b8 /* ".mes" */);
        if (!LoadFile2(frame + 0x10, w.systemMesEntry, fileSize, 0))
            LoadFile(0x2993c0 /* "meswin/systeme.bin" */, w.systemMesEntry, fileSize);
        CDataAlloc_1_6000_Alloc(g_SystemMesBuffer, (fileSize->size >> 4) + 1);
        InitSystemMes();
    }

    // void InitSystemMes(): the system message's entry set (systemMesEntry) and its buffer.
    DC_FUNCTION(0x15ff50, "InitSystemMes__Fv", void, InitSystemMes, ())
    {
        Frame<0x70> frame;
        World &w = world();
        int i = 0x266810 /* "meswin/system_a" */;
        int i2 = frame + 0x20;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int languageCode = w.languageCode;
        if (languageCode > 0)
            sprintf(int(frame + 0x20), int(0x29a060 /* "meswin/system_a_%d" */), languageCode);
        strcat(frame + 0x20, 0x29a078 /* ".mes" */);
        if (!LoadFile2(frame + 0x20, mes_data, frame + 0x6c, 0))
            LoadFile(0x29a080 /* "meswin/system_ae.bin" */, mes_data, frame + 0x6c);
        ClsMes_Preset(SystemMessage, 1);
        systemMessage().balloon = 0;
        systemMessage().fitToText = 1;
        systemMessage().textSpeed = 0.0f;
        systemMessage().textSpeedNormal = 0.0f;
        systemMessage().frameStyle = 0;
        systemMessage().endCursor = 0;
        systemMessage().fadeStep = 1.0f;
        systemMessage().maxCols = 26;
        systemMessage().maxRows = 1;
        systemMessage().centerText = 0;
        systemMessage().frameStyle = 2;
        systemMessage().glyphBuf = mes_buff.address;
        systemMessage().fontTexture = 26;
        ClsMes_SetBuff(SystemMessage, mes_data);
        ClsMes_SetBuff_system(SystemMessage, w.systemMesEntry);
    }

    // void ClsMes::SetBuff(short *): a message object's buffer set.
    DC_FUNCTION(0x14da00, "SetBuff__6ClsMesFPs", void, ClsMes_SetBuff, (Pointer<ClsMes> self, int a1))
    {
        self->textBuf = a1;
        self->messageData = self->textBuf;
        self->messageData += *Pointer<uint16_t>(self->textBuf + 2);
    }

    // ItemGetMes(int, int, int, int): it calls GetCommonItemInfo, printf, SetSystemMes.
    DC_FUNCTION(0x160290, "ItemGetMes__Fiiii", void, ItemGetMes, (int a0, int a1, int a2, int a3))
    {
        Frame<0x80> frame;
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x266850);
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x266860);
        *Pointer<uint32_t>(frame + 0x70) = a1;
        systemMessage().numberZero = 0;
        systemMessage().numberSigned = 1;
        if (a1 < 0)
        {
            *Pointer<uint32_t>(frame + 0x70) = 0;
            systemMessage().numberSigned = 0;
        }
        *Pointer<uint32_t>(frame + 0x60) = a0 + 100;
        int i = 10;
        if (a0 >= 81)
            i = 20;
        if (a0 >= 145)
            i += 10;
        if (a0 >= 257)
        {
            i = 10;
            Pointer<ItemInfo> commonItemInfo(GetCommonItemInfo(a0));
            if (!commonItemInfo)
                printf(int(0x29a0a0 /* "item_no: %d  is NULL\n" */), a0, a2, a3);
            else
                *Pointer<uint32_t>(frame + 0x60) = commonItemInfo->message + 100;
        }
        SetSystemMes(i, a2, 8, a3, frame + 0x60, frame + 0x70);
    }

    // AtraGetMes(int, int, int): it calls GetAtraMsgNo, SetSystemMes.
    DC_FUNCTION(0x1603d0, "AtraGetMes__Fiii", void, AtraGetMes, (int a0, int a1, int a2))
    {
        Frame<0x30> frame;
        *Pointer<Quad>(frame + 0x20) = *Pointer<Quad>(0x266870);
        *Pointer<uint32_t>(frame + 0x20) = GetAtraMsgNo(a0, a1);
        SetSystemMes(40, a2, 8, 1, frame + 0x20, 0);
    }

    // TecGetMes(int, int): it calls SetSystemMes.
    DC_FUNCTION(0x160440, "TecGetMes__Fii", void, TecGetMes, (int a0, int a1))
    {
        Frame<0x20> frame;
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(0x266880);
        *Pointer<uint32_t>(frame + 0x10) = a0 + 500;
        SetSystemMes(50, a1, 8, 1, frame + 0x10, 0);
    }

    // MaxUpMes(int, int): it calls SetSystemMes.
    DC_FUNCTION(0x160490, "MaxUpMes__Fii", void, MaxUpMes, (int a0, int a1))
    {
        Frame<0x20> frame;
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(0x266890);
        *Pointer<uint32_t>(frame + 0x10) = a0;
        SetSystemMes(51, a1, 8, 1, 0, frame + 0x10);
    }

    // DeadMes(int, int): it calls SetSystemMes.
    DC_FUNCTION(0x1604e0, "DeadMes__Fii", void, DeadMes, (int a0, int a1))
    {
        Frame<0x20> frame;
        if (a0 < 0 || a0 >= 6)
            a0 = 0;
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(0x2668a0);
        *Pointer<uint32_t>(frame + 0x10) = a0 + 50;
        SetSystemMes(60, a1, 8, 1, frame + 0x10, 0);
    }

    // AllDeadMes(int): it calls SetSystemMes.
    DC_FUNCTION(0x160550, "AllDeadMes__Fi", void, AllDeadMes, (int a0))
    {
        SetSystemMes(61, a0, 8, 1, 0, 0);
    }

    // NotGetAtraMes(int, int): it calls SetSystemMes.
    DC_FUNCTION(0x160590, "NotGetAtraMes__Fii", void, NotGetAtraMes, (int a0, int a1))
    {
        Frame<0x20> frame;
        if (a0 < 0 || a0 >= 6)
            a0 = 1;
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(0x2668b0);
        *Pointer<uint32_t>(frame + 0x10) = a0 + 50;
        SetSystemMes(70, a1, 8, 0, frame + 0x10, 0);
    }

    // DontGetItemMes(int): it calls SetSystemMes.
    DC_FUNCTION(0x160600, "DontGetItemMes__Fi", void, DontGetItemMes, (int a0))
    {
        int n = 72;
        if (a0 == 2)
            n = 81;
        SetSystemMes(n, 40, 8, 1, 0, 0);
    }

    // pretest(float (*)[4], float *): a leaf (no calls).
    DC_FUNCTION(0x160750, "pretest__FPA4_fPf", void, pretest, (int a0, int a1))
    {
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        loadVector(vf[10], uint32_t(a0));
        loadVector(vf[11], uint32_t(a0 + 16));
        loadVector(vf[12], uint32_t(a0 + 32));
        loadVector(vf[13], uint32_t(a0 + 48));
        loadVector(vf[14], uint32_t(a1));
    }

    // Trans_AddCell(float *, float *): a leaf (no calls).
    DC_FUNCTION(0x160770, "Trans_AddCell__FPfPf", void, Trans_AddCell, (int a0, int a1))
    {
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        loadVector(vf[16], uint32_t(a1));
        vu0::mul(ctx, acc, vf[10], vu0::bc(vf[16], 0), 15);
        vu0::madd(ctx, acc, acc, vf[11], vu0::bc(vf[16], 1), 15);
        vu0::madd(ctx, acc, acc, vf[12], vu0::bc(vf[16], 2), 15);
        vu0::madd(ctx, vf[17], acc, vf[13], vu0::bc(vf[16], 3), 15);
        vu0::add(ctx, vf[16], vf[16], vf[14], 10);
        storeVector(vf[17], uint32_t(a0));
        storeVector(vf[16], uint32_t(a1));
    }

    // CWater::SetParam(float, float, float, float): a leaf (no calls).
    DC_FUNCTION(0x1607a0, "SetParam__6CWaterFffff", void, CWater_SetParam, (Pointer<CWater> self, Float a1, Float a2, Float a3, Float a4))
    {
        self->ripple = a1;
        self->damping = a2;
        self->heightScale = a3;
        self->slopeScale = a4;
    }

    // CWater::SetColor(unsigned char, unsigned char, unsigned char, unsigned char): a leaf (no calls).
    DC_FUNCTION(0x1607c0, "SetColor__6CWaterFUcUcUcUc", void, CWater_SetColor, (Pointer<CWater> self, int a1, int a2, int a3, int a4))
    {
        self->red = a1;
        self->green = a2;
        self->blue = a3;
        self->alpha = a4;
    }

    // CWater::CreateVUData(unsigned int *, RenderInfo *): it calls CFrame::GetLWMatrix, sceVu0MulMatrix, pretest,
    // Trans_AddCell, CTextureManager::GetTextureHandle, CTextureManager::GetTexture, SetTEX0.
    DC_FUNCTION(0x1607e0, "CreateVUData__6CWaterFPUiP10RenderInfo", int, CWater_CreateVUData, (Pointer<CWater> self, int a1, int a2))
    {
        Frame<0x20180> frame;
        Pointer<FVector> vector(frame + 0xe0);
        int red = self->red;
        Float f2;
        if (red >= 0)
            f2 = Float(red);
        else
        {
            Float f3 = Float(int((uint32_t(red) >> 1) | (red & 1)));
            f2 = f3 + f3;
        }
        *Pointer<uint32_t>(frame + 0x70) = f2.bits;
        int green = self->green;
        Float f3;
        if (green >= 0)
            f3 = Float(green);
        else
        {
            Float f4 = Float(int((uint32_t(green) >> 1) | (green & 1)));
            f3 = f4 + f4;
        }
        *Pointer<uint32_t>(frame + 0x74) = f3.bits;
        int blue = self->blue;
        Float f4;
        if (blue >= 0)
            f4 = Float(blue);
        else
        {
            Float f5 = Float(int((uint32_t(blue) >> 1) | (blue & 1)));
            f4 = f5 + f5;
        }
        *Pointer<uint32_t>(frame + 0x78) = f4.bits;
        int alpha = self->alpha;
        Float f5;
        if (alpha >= 0)
            f5 = Float(alpha);
        else
        {
            Float f6 = Float(int((uint32_t(alpha) >> 1) | (alpha & 1)));
            f5 = f6 + f6;
        }
        *Pointer<uint32_t>(frame + 0x7c) = f5.bits;
        *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x2668c0);
        *Pointer<Quad>(frame + 0x90) = *Pointer<Quad>(0x2668d0);
        *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x2668e0);
        *Pointer<Quad>(frame + 0xb0) = *Pointer<Quad>(0x2668f0);
        *Pointer<Quad>(frame + 0xc0) = *Pointer<Quad>(0x266900);
        self->visualVuData = a1;
        CFrame_GetLWMatrix(self.address + 176, frame + 0xf0);
        sceVu0MulMatrix(frame + 0x130, a2 + 208, frame + 0xf0);
        for (int i = 0; turn(i < 3); i++)
        {
            Float f6 = asFloat(*Pointer<uint32_t>(i * 4 + self.address + 32));
            *Pointer<uint32_t>(i * 4 + (frame + 0) + 208) = ((asFloat(*Pointer<uint32_t>(int(AddressOf(self, gap02C[i * 4 + 4]).address))) - f6) / Float(self->rows - 1)).bits;
            *Pointer<uint32_t>(i * 4 + (frame + 0) + 224) = ((asFloat(*Pointer<uint32_t>(int(AddressOf(self, gap02C[i * 4 + 20]).address))) - f6) / Float(self->columns - 1)).bits;
        }
        vector->w = 0.0f;
        *Pointer<uint32_t>(frame + 0xdc) = 0;
        vector->y = 0.0f;
        *Pointer<uint32_t>(frame + 0xd4) = 0;
        pretest(frame + 0x130, vector);
        int n = 0;
        *Pointer<uint32_t>(frame + 0x20000 + 380) = 0x3f800000;
        int i = 0;
        Float f6 = 0.0f;
        while (turn(i < self->rows))
        {
            *Pointer<uint32_t>(frame + 0x20000 + 368) = (self->cornerX + f6 * asFloat(*Pointer<uint32_t>(frame + 0xd0))).bits;
            *Pointer<uint32_t>(frame + 0x20174) = (self->cornerY + f6 * asFloat(*Pointer<uint32_t>(frame + 0xd4))).bits;
            *Pointer<uint32_t>(frame + 0x20000 + 376) = (self->cornerZ + f6 * asFloat(*Pointer<uint32_t>(frame + 0xd8))).bits;
            int columns = self->columns;
            int i2 = self->heights + ((i * columns) << 2);
            int i3 = i2 - (columns << 2);
            if (!i)
                i3 = i2;
            int n2 = (i << 10) + (frame + 0);
            int n3 = n2 + 368;
            int i4 = n2 + 0x10170;
            for (int i5 = 0; turn(i5 < self->columns); i5++)
            {
                int n4 = n3;
                n3 = n4 + 16;
                Trans_AddCell(n4, frame + 0x20170);
                *Pointer<uint32_t>(frame + 0x20174) = (asFloat(*Pointer<uint32_t>(i2)) * self->heightScale).bits;
                *Pointer<uint32_t>(i4) = (asFloat(*Pointer<uint32_t>(frame + 0x90)) + self->slopeScale * (asFloat(*Pointer<uint32_t>(i3)) - asFloat(*Pointer<uint32_t>(i2)))).bits;
                *Pointer<uint32_t>(i4 + 4) = (asFloat(*Pointer<uint32_t>(frame + 0x94)) + self->slopeScale * (asFloat(*Pointer<uint32_t>(i2)) - asFloat(*Pointer<uint32_t>(i2 + 4)))).bits;
                i4 += 16;
                i2 += 4;
                i3 += 4;
            }
            i++;
            f6 += 1.0f;
        }
        Pointer<CTexture> texture(CTextureManager_GetTexture(TexManager, CTextureManager_GetTextureHandle(TexManager, 0x29a0b8 /* "work" */, -1)));
        *Pointer<uint64_t>(frame + 0x68) = texture->tex0;
        *Pointer<uint8_t>(frame + 0x6c) &= -5;
        int setTEX0;
        if (self->vuDataBuilt)
            setTEX0 = 16;
        else
            setTEX0 = SetTEX0(a1, *Pointer<uint64_t>(frame + 0x68), 0);
        int i2 = 0;
        Float f7 = 0.0f;
        int n2;
        for (;;)
        {
            if (i2 >= self->rows - 1)
            {
                self->visualVuDataSize = setTEX0 >> 2;
                return self->visualVuDataSize;
            }
            loopTurned();
            int columns = self->columns;
            int i3 = self->heights + ((i2 * columns) << 2);
            int n3 = columns << 2;
            int i4 = i3 + n3;
            int i5 = i3 - n3;
            if (!i2)
                i5 = i3;
            int n4 = (i2 << 10) + (frame + 0);
            int i6 = n4 + 368;
            int n5 = ((i2 + 1) << 10) + (frame + 0);
            int i7 = n5 + 368;
            int i8 = n4 + 0x10170;
            int i9 = n5 + 0x10170;
            while (turn(columns > 0))
            {
                int n6 = 27;
                if (columns < 27)
                    n6 = columns;
                int n7 = n6 << 1;
                if (!self->vuDataBuilt)
                    *Pointer<Quad>(a1 + setTEX0 * 4) = *Pointer<Quad>(frame + 0xc0);
                if (self->vuDataBuilt)
                    n2 = setTEX0 + 8;
                else
                {
                    *Pointer<uint32_t>(a1 + ((setTEX0 + 4) << 2)) = n7 | 32768;
                    *Pointer<uint32_t>(a1 + ((setTEX0 + 4) << 2) + 4) = 0x309e4000;
                    *Pointer<uint32_t>(a1 + ((setTEX0 + 4) << 2) + 8) = 1043;
                    *Pointer<uint32_t>(a1 + ((setTEX0 + 4) << 2) + 12) = 0;
                    n2 = setTEX0 + 8;
                }
                if (!self->vuDataBuilt)
                    *Pointer<uint32_t>(a1 + n2 * 4) = n7;
                int i10 = a1 + ((n2 + 4) << 2);
                int n8 = n7 << 4;
                int i11 = i10 + n8;
                int i12 = i11 + n8;
                for (int i13 = 0; turn(i13 < n6); i13++)
                {
                    *Pointer<Quad>(i10) = *Pointer<Quad>(i6);
                    i6 += 16;
                    *Pointer<Quad>(i10 + 16) = *Pointer<Quad>(i7);
                    i7 += 16;
                    i10 += 32;
                    *Pointer<Quad>(i11) = *Pointer<Quad>(frame + 0x70);
                    *Pointer<Quad>(i11 + 16) = *Pointer<Quad>(frame + 0x70);
                    i11 += 32;
                    *Pointer<Quad>(i12) = *Pointer<Quad>(i8);
                    i8 += 16;
                    *Pointer<Quad>(i12 + 16) = *Pointer<Quad>(i9);
                    i9 += 16;
                    i12 += 32;
                }
                i3 -= 4;
                i4 -= 4;
                i5 -= 4;
                i6 -= 16;
                i7 -= 16;
                i8 -= 16;
                i9 -= 16;
                int n9 = n6 * 6 + 2;
                if (self->vuDataBuilt)
                    setTEX0 = n2 + 4 + n6 * 24 + 4;
                else
                {
                    *Pointer<uint32_t>(a1 + ((setTEX0 + 3) << 2)) |= n9 << 16;
                    if (!n)
                    {
                        *Pointer<Quad>(a1 + ((n2 + 4 + n6 * 24) << 2)) = *Pointer<Quad>(frame + 0xa0);
                        n = 1;
                    }
                    else
                        *Pointer<Quad>(a1 + ((n2 + 4 + n6 * 24) << 2)) = *Pointer<Quad>(frame + 0xb0);
                    setTEX0 = n2 + 4 + n6 * 24 + 4;
                }
                columns -= 27;
            }
            if (self->vuDataBuilt)
                setTEX0 += 4;
            else
            {
                *Pointer<Quad>(a1 + setTEX0 * 4) = *Pointer<Quad>(frame + 0x80);
                setTEX0 += 4;
            }
            i2++;
            f7 += 1.0f;
        }
    }
    DC_REPLACED(0x1607e0);
}
