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
        int cols = SystemMessage->cols;
        setbilinear(0);
        SystemMessage->x = 320 - int(int64_t(uint64_t(cols * 7) << 33) >> 33);
        SystemMessage->y = 345;
        SystemMessage->anchorMode = w.systemMesPos;
        ClsMes_DrawMesWin(SystemMessage);
    }

    // void SetSystemMes(int message, int frames, int pos, int wait, int *a, int *b): a message up: its two lists of 4
    // values copied (to 0x1CFCD10 and 0x1CFCD38, -1 for a negative one, when given), the window made, the state set.
    // s2 message, s1 frames, s0 pos; a1 the index, t0/t1 the lists; the loops' heads 0x160688 and 0x1606D8.
    DC_FUNCTION(0x160650, "SetSystemMes__FiiiiPiPi", void, SetSystemMes, (int message, int frames, int pos, int wait, Pointer<int> a, Pointer<int> b))
    {
        World &w = world();
        w.systemMesWait = wait;
        if (a)
        {
            for (int i = 0; turn(i < 4); i++)
            {
                SystemMessage->textVars[i] = -1;
                int textVars = *a;
                if (textVars >= 0)
                    SystemMessage->textVars[i] = textVars;
                a++;
            }
        }
        if (b)
        {
            for (int number = 0; turn(number < 4); number++)
            {
                SystemMessage->numbers[number] = -1;
                int numbers = *b;
                if (numbers >= 0)
                    SystemMessage->numbers[number] = numbers;
                b++;
            }
        }
        ClsMes_MakeMesWin(SystemMessage, message);
        w.systemMes = message;
        w.systemMesLeft = frames;
        w.systemMesPos = pos;
    }

    // void LoadSystemMessage(): the system messages loaded (by the language) and set (InitSystemMes).
    DC_FUNCTION(0x140f70, "LoadSystemMessage__Fv", void, LoadSystemMessage, ())
    {
        Frame<0x60> frame;
        Pointer<char> text(frame + 0x10);
        Pointer<FileSize> fileSize(frame + 0x5c);
        World &w = world();
        systemMesBuffer().used = 0;
        CDataAlloc_1_6000_Align64(g_SystemMesBuffer);
        w.systemMesEntry = AddressOf(g_SystemMesBuffer, gap000[systemMesBuffer().used * 16]).address;
        copyBlock(text, 0x251c10 /* "meswin/system" */, 64, 16);
        int languageCode = w.languageCode;
        if (languageCode > 0)
            sprintf(text, 0x2993a0 /* "meswin/system_%d" */, languageCode);
        strcat(text, 0x2993b8 /* ".mes" */);
        if (!LoadFile2(text, w.systemMesEntry, fileSize, 0))
            LoadFile(0x2993c0 /* "meswin/systeme.bin" */, w.systemMesEntry, fileSize);
        CDataAlloc_1_6000_Alloc(g_SystemMesBuffer, (fileSize->size >> 4) + 1);
        InitSystemMes();
    }

    // void InitSystemMes(): the system message's entry set (systemMesEntry) and its buffer.
    DC_FUNCTION(0x15ff50, "InitSystemMes__Fv", void, InitSystemMes, ())
    {
        Frame<0x70> frame;
        Pointer<char> text(frame + 0x20);
        Pointer<int> value(frame + 0x6c);
        World &w = world();
        copyBlock(text, 0x266810 /* "meswin/system_a" */, 64, 16);
        int languageCode = w.languageCode;
        if (languageCode > 0)
            sprintf(text, 0x29a060 /* "meswin/system_a_%d" */, languageCode);
        strcat(text, 0x29a078 /* ".mes" */);
        if (!LoadFile2(text, mes_data, value, 0))
            LoadFile(0x29a080 /* "meswin/system_ae.bin" */, mes_data, value);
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
        systemMessage().glyphBuf = mes_buff.as<char>();
        systemMessage().fontTexture = 26;
        ClsMes_SetBuff(SystemMessage, mes_data);
        ClsMes_SetBuff_system(SystemMessage, w.systemMesEntry);
    }

    // void ClsMes::SetBuff(short *): a message object's buffer set.
    DC_FUNCTION(0x14da00, "SetBuff__6ClsMesFPs", void, ClsMes_SetBuff, (Pointer<ClsMes> self, Pointer<int16_t> textBuf))
    {
        self->textBuf = textBuf.address;
        self->messageData = Pointer<int16_t>(self->textBuf);
        self->messageData = Pointer<int16_t>(self->messageData.address + *Pointer<uint16_t>(self->textBuf + 2));
    }

    // ItemGetMes(int, int, int, int): it calls GetCommonItemInfo, printf, SetSystemMes.
    DC_FUNCTION(0x160290, "ItemGetMes__Fiiii", void, ItemGetMes, (int item, int btItemCount, int frames, int wait))
    {
        Frame<0x80> frame;
        Pointer<int> a(frame + 0x60);
        Pointer<int> b(frame + 0x70);
        copyBytes(a, 0x266850, 32);
        *b = btItemCount;
        systemMessage().numberZero = 0;
        systemMessage().numberSigned = 1;
        if (btItemCount < 0)
        {
            *b = 0;
            systemMessage().numberSigned = 0;
        }
        a[0] = item + 100;
        int message = 10;
        if (item >= 81)
            message = 20;
        if (item >= 145)
            message += 10;
        if (item >= 257)
        {
            message = 10;
            Pointer<ItemInfo> commonItemInfo = GetCommonItemInfo(item);
            if (!commonItemInfo)
                printf(0x29a0a0 /* "item_no: %d  is NULL\n" */, item, frames, wait);
            else
                a[0] = commonItemInfo->message + 100;
        }
        SetSystemMes(message, frames, 8, wait, a, b);
    }

    // AtraGetMes(int, int, int): it calls GetAtraMsgNo, SetSystemMes.
    DC_FUNCTION(0x1603d0, "AtraGetMes__Fiii", void, AtraGetMes, (int chara2, int btAtraShortMes, int frames))
    {
        Frame<0x30> frame;
        Pointer<int> a(frame + 0x20);
        copyBytes(a, 0x266870, 16);
        a[0] = GetAtraMsgNo(chara2, btAtraShortMes);
        SetSystemMes(40, frames, 8, 1, a, 0);
    }

    // TecGetMes(int, int): it calls SetSystemMes.
    DC_FUNCTION(0x160440, "TecGetMes__Fii", void, TecGetMes, (int a0, int frames))
    {
        Frame<0x20> frame;
        Pointer<int> a(frame + 0x10);
        copyBytes(a, 0x266880, 16);
        a[0] = a0 + 500;
        SetSystemMes(50, frames, 8, 1, a, 0);
    }

    // MaxUpMes(int, int): it calls SetSystemMes.
    DC_FUNCTION(0x160490, "MaxUpMes__Fii", void, MaxUpMes, (int edAddMaxItem, int frames))
    {
        Frame<0x20> frame;
        Pointer<int> b(frame + 0x10);
        copyBytes(b, 0x266890, 16);
        b[0] = edAddMaxItem;
        SetSystemMes(51, frames, 8, 1, 0, b);
    }

    // DeadMes(int, int): it calls SetSystemMes.
    DC_FUNCTION(0x1604e0, "DeadMes__Fii", void, DeadMes, (int chara2, int frames))
    {
        Frame<0x20> frame;
        Pointer<int> a(frame + 0x10);
        if (chara2 < 0 || chara2 >= 6)
            chara2 = 0;
        copyBytes(a, 0x2668a0, 16);
        a[0] = chara2 + 50;
        SetSystemMes(60, frames, 8, 1, a, 0);
    }

    // AllDeadMes(int): it calls SetSystemMes.
    DC_FUNCTION(0x160550, "AllDeadMes__Fi", void, AllDeadMes, (int frames))
    {
        SetSystemMes(61, frames, 8, 1, 0, 0);
    }

    // NotGetAtraMes(int, int): it calls SetSystemMes.
    DC_FUNCTION(0x160590, "NotGetAtraMes__Fii", void, NotGetAtraMes, (int chara2, int frames))
    {
        Frame<0x20> frame;
        Pointer<int> a(frame + 0x10);
        if (chara2 < 0 || chara2 >= 6)
            chara2 = 1;
        copyBytes(a, 0x2668b0, 16);
        a[0] = chara2 + 50;
        SetSystemMes(70, frames, 8, 0, a, 0);
    }

    // DontGetItemMes(int): it calls SetSystemMes.
    DC_FUNCTION(0x160600, "DontGetItemMes__Fi", void, DontGetItemMes, (int edCheckGetItem))
    {
        int message = 72;
        if (edCheckGetItem == 2)
            message = 81;
        SetSystemMes(message, 40, 8, 1, 0, 0);
    }

    // pretest(float (*)[4], float *): a leaf (no calls).
    DC_FUNCTION(0x160750, "pretest__FPA4_fPf", void, pretest, (Pointer<FMatrix> matrix, Pointer<Float> a1))
    {
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        loadVector(vf[10], matrix.address);
        loadVector(vf[11], int(AddressOf(matrix, m10).address));
        loadVector(vf[12], int(AddressOf(matrix, m20).address));
        loadVector(vf[13], int(AddressOf(matrix, m30).address));
        loadVector(vf[14], a1.address);
    }

    // Trans_AddCell(float *, float *): a leaf (no calls).
    DC_FUNCTION(0x160770, "Trans_AddCell__FPfPf", void, Trans_AddCell, (Pointer<Float> a0, Pointer<Float> a1))
    {
        R5900Context *ctx = g_machine.ctx;
        auto &vf = ctx->vu0_vf;
        auto &acc = ctx->vu0_acc;
        loadVector(vf[16], a1.address);
        vu0::mul(ctx, acc, vf[10], vu0::bc(vf[16], 0), 15);
        vu0::madd(ctx, acc, acc, vf[11], vu0::bc(vf[16], 1), 15);
        vu0::madd(ctx, acc, acc, vf[12], vu0::bc(vf[16], 2), 15);
        vu0::madd(ctx, vf[17], acc, vf[13], vu0::bc(vf[16], 3), 15);
        vu0::add(ctx, vf[16], vf[16], vf[14], 10);
        storeVector(vf[17], a0.address);
        storeVector(vf[16], a1.address);
    }

    // CWater::SetParam(float, float, float, float): a leaf (no calls).
    DC_FUNCTION(0x1607a0, "SetParam__6CWaterFffff", void, CWater_SetParam, (Pointer<CWater> self, Float ripple, Float damping, Float heightScale, Float slopeScale))
    {
        self->ripple = ripple;
        self->damping = damping;
        self->heightScale = heightScale;
        self->slopeScale = slopeScale;
    }

    // CWater::SetColor(unsigned char, unsigned char, unsigned char, unsigned char): a leaf (no calls).
    DC_FUNCTION(0x1607c0, "SetColor__6CWaterFUcUcUcUc", void, CWater_SetColor, (Pointer<CWater> self, int red, int green, int blue, int alpha))
    {
        self->red = red;
        self->green = green;
        self->blue = blue;
        self->alpha = alpha;
    }

    // CWater::CreateVUData(unsigned int *, RenderInfo *): it calls CFrame::GetLWMatrix, sceVu0MulMatrix, pretest,
    // Trans_AddCell, CTextureManager::GetTextureHandle, CTextureManager::GetTexture, SetTEX0.
    DC_FUNCTION(0x1607e0, "CreateVUData__6CWaterFPUiP10RenderInfo", int, CWater_CreateVUData, (Pointer<CWater> self, Pointer<int> visualVuData, int a2))
    {
        Frame<0x20180> frame;
        Pointer<uint32_t> values4(frame + 0x0);
        Pointer<uint32_t> values5(frame + 0x80);
        Pointer<uint32_t> values6(frame + 0xd0);
        Pointer<FVector> vector(frame + 0xe0);
        Pointer<FMatrix> lWMatrix(frame + 0xf0);
        Pointer<FMatrix> matrix(frame + 0x130);
        Pointer<FVector> vector2(frame + 0x20170);
        int red = self->red;
        Float f;
        if (red >= 0)
            f = Float(red);
        else
        {
            Float f2 = Float(int((uint32_t(red) >> 1) | (red & 1)));
            f = f2 + f2;
        }
        values4[28] = f.bits;
        int green = self->green;
        Float f2;
        if (green >= 0)
            f2 = Float(green);
        else
        {
            Float f3 = Float(int((uint32_t(green) >> 1) | (green & 1)));
            f2 = f3 + f3;
        }
        values4[29] = f2.bits;
        int blue = self->blue;
        Float f3;
        if (blue >= 0)
            f3 = Float(blue);
        else
        {
            Float f4 = Float(int((uint32_t(blue) >> 1) | (blue & 1)));
            f3 = f4 + f4;
        }
        values4[30] = f3.bits;
        int alpha = self->alpha;
        Float f4;
        if (alpha >= 0)
            f4 = Float(alpha);
        else
        {
            Float f5 = Float(int((uint32_t(alpha) >> 1) | (alpha & 1)));
            f4 = f5 + f5;
        }
        values4[31] = f4.bits;
        copyBytes(values5, 0x2668c0, 80);
        self->visualVuData = visualVuData;
        CFrame_GetLWMatrix(self.address + 176, lWMatrix);
        sceVu0MulMatrix(matrix, a2 + 208, lWMatrix);
        for (int i = 0; turn(i < 3); i++)
        {
            Float f5 = asFloat(*Pointer<uint32_t>(i * 4 + self.address + 32));
            values6[i] = ((asFloat(*AddressOf(self, gap02C[i * 4 + 4]).as<uint32_t>()) - f5) / Float(self->rows - 1)).bits;
            values6[i + 4] = ((asFloat(*AddressOf(self, gap02C[i * 4 + 20]).as<uint32_t>()) - f5) / Float(self->columns - 1)).bits;
        }
        vector->w = 0.0f;
        values6[3] = 0;
        vector->y = 0.0f;
        values6[1] = 0;
        pretest(matrix, vector);
        int flag = 0;
        vector2->w = 1.0f;
        int rows = 0;
        Float f5 = 0.0f;
        while (turn(rows < self->rows))
        {
            vector2->x = self->cornerX + f5 * asFloat(values6[0]);
            vector2->y = self->cornerY + f5 * asFloat(values6[1]);
            vector2->z = self->cornerZ + f5 * asFloat(values6[2]);
            int columns = self->columns;
            Pointer<Float> values = self->heights + rows * columns;
            Pointer<Float> values2(values.address - (columns << 2));
            if (!rows)
                values2 = values;
            int n = (rows << 10) + values4.address;
            int n2 = n + 368;
            Pointer<Float> values3(n + 0x10170);
            for (int columns2 = 0; turn(columns2 < self->columns); columns2++)
            {
                int n3 = n2;
                n2 = n3 + 16;
                Trans_AddCell(n3, vector2);
                vector2->y = *values * self->heightScale;
                *values3 = asFloat(values5[4]) + self->slopeScale * (*values2 - *values);
                values3[1] = asFloat(values5[5]) + self->slopeScale * (*values - values[1]);
                values3 += 4;
                values++;
                values2++;
            }
            rows++;
            f5 += 1.0f;
        }
        Pointer<CTexture> texture = CTextureManager_GetTexture(TexManager, CTextureManager_GetTextureHandle(TexManager, 0x29a0b8 /* "work" */, -1));
        *Pointer<uint64_t>(frame + 0x68) = texture->tex0;
        *Pointer<uint8_t>(frame + 0x6c) &= -5;
        int setTEX0;
        if (self->vuDataBuilt)
            setTEX0 = 16;
        else
            setTEX0 = SetTEX0(visualVuData, *Pointer<uint64_t>(frame + 0x68), 0);
        int i = 0;
        Float f6 = 0.0f;
        int n;
        for (;;)
        {
            if (i >= self->rows - 1)
            {
                self->visualVuDataSize = setTEX0 >> 2;
                return self->visualVuDataSize;
            }
            loopTurned();
            int columns = self->columns;
            int i2 = int((self->heights + i * columns).address);
            int n2 = columns << 2;
            int i3 = i2 + n2;
            int i4 = i2 - n2;
            if (!i)
                i4 = i2;
            int n3 = (i << 10) + values4.address;
            int i5 = n3 + 368;
            int n4 = ((i + 1) << 10) + values4.address;
            int i6 = n4 + 368;
            int i7 = n3 + 0x10170;
            int i8 = n4 + 0x10170;
            while (turn(columns > 0))
            {
                int n5 = 27;
                if (columns < 27)
                    n5 = columns;
                int n6 = n5 << 1;
                if (!self->vuDataBuilt)
                    *(visualVuData + setTEX0).as<Quad>() = *Pointer<Quad>(frame + 0xc0);
                if (self->vuDataBuilt)
                    n = setTEX0 + 8;
                else
                {
                    visualVuData[setTEX0 + 4] = n6 | 32768;
                    visualVuData[setTEX0 + 4 + 1] = 0x309e4000;
                    visualVuData[setTEX0 + 4 + 2] = 1043;
                    visualVuData[setTEX0 + 4 + 3] = 0;
                    n = setTEX0 + 8;
                }
                if (!self->vuDataBuilt)
                    visualVuData[n] = n6;
                int i9 = int((visualVuData + (n + 4)).address);
                int n7 = n6 << 4;
                int i10 = i9 + n7;
                int i11 = i10 + n7;
                for (int i12 = 0; turn(i12 < n5); i12++)
                {
                    *Pointer<Quad>(i9) = *Pointer<Quad>(i5);
                    i5 += 16;
                    *Pointer<Quad>(i9 + 16) = *Pointer<Quad>(i6);
                    i6 += 16;
                    i9 += 32;
                    *Pointer<Quad>(i10) = *Pointer<Quad>(frame + 0x70);
                    *Pointer<Quad>(i10 + 16) = *Pointer<Quad>(frame + 0x70);
                    i10 += 32;
                    *Pointer<Quad>(i11) = *Pointer<Quad>(i7);
                    i7 += 16;
                    *Pointer<Quad>(i11 + 16) = *Pointer<Quad>(i8);
                    i8 += 16;
                    i11 += 32;
                }
                i2 -= 4;
                i3 -= 4;
                i4 -= 4;
                i5 -= 16;
                i6 -= 16;
                i7 -= 16;
                i8 -= 16;
                int n8 = n5 * 6 + 2;
                if (self->vuDataBuilt)
                    setTEX0 = n + 4 + n5 * 24 + 4;
                else
                {
                    visualVuData[setTEX0 + 3] |= n8 << 16;
                    if (!flag)
                    {
                        *Pointer<Quad>(int((visualVuData + (n + 4 + n5 * 24)).address)) = *Pointer<Quad>(frame + 0xa0);
                        flag = 1;
                    }
                    else
                        *Pointer<Quad>(int((visualVuData + (n + 4 + n5 * 24)).address)) = *Pointer<Quad>(frame + 0xb0);
                    setTEX0 = n + 4 + n5 * 24 + 4;
                }
                columns -= 27;
            }
            if (self->vuDataBuilt)
                setTEX0 += 4;
            else
            {
                *(visualVuData + setTEX0).as<Quad>() = *values5.as<Quad>();
                setTEX0 += 4;
            }
            i++;
            f6 += 1.0f;
        }
    }
    DC_REPLACED(0x1607e0);
}
