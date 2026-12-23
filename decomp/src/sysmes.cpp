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
        w.systemMesEntry = AddressOf(g_SystemMesBuffer, blocks[systemMesBuffer().used][0]).address;
        copyBlock(text, "meswin/system", 64, 16);
        if (w.languageCode > 0)
            sprintf(text, "meswin/system_%d", w.languageCode);
        strcat(text, ".mes");
        if (!LoadFile2(text, w.systemMesEntry, fileSize, 0))
            LoadFile("meswin/systeme.bin", w.systemMesEntry, fileSize);
        CDataAlloc_1_6000_Alloc(g_SystemMesBuffer, (fileSize->size >> 4) + 1);
        InitSystemMes();
    }

    // void InitSystemMes(): the system message's entry set (systemMesEntry) and its buffer.
    DC_FUNCTION(0x15ff50, "InitSystemMes__Fv", void, InitSystemMes, ())
    {
        Frame<0x70> frame;
        Pointer<char> text(frame + 0x20);
        Pointer<int> size2(frame + 0x6c);
        World &w = world();
        copyBlock(text, "meswin/system_a", 64, 16);
        if (w.languageCode > 0)
            sprintf(text, "meswin/system_a_%d", w.languageCode);
        strcat(text, 0x29a078 /* ".mes" */);
        if (!LoadFile2(text, mes_data, size2, 0))
            LoadFile("meswin/system_ae.bin", mes_data, size2);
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
        setAll(a, {-1, -1, -1, -1, 0, 0, 0, 0});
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
                printf("item_no: %d  is NULL\n", item, frames, wait);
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
        setAll(a, {-1, -1, -1, -1});
        a[0] = GetAtraMsgNo(chara2, btAtraShortMes);
        SetSystemMes(40, frames, 8, 1, a, 0);
    }

    // TecGetMes(int, int): it calls SetSystemMes.
    DC_FUNCTION(0x160440, "TecGetMes__Fii", void, TecGetMes, (int a0, int frames))
    {
        Frame<0x20> frame;
        Pointer<int> a(frame + 0x10);
        setAll(a, {-1, -1, -1, -1});
        a[0] = a0 + 500;
        SetSystemMes(50, frames, 8, 1, a, 0);
    }

    // MaxUpMes(int, int): it calls SetSystemMes.
    DC_FUNCTION(0x160490, "MaxUpMes__Fii", void, MaxUpMes, (int edAddMaxItem, int frames))
    {
        Frame<0x20> frame;
        Pointer<int> b(frame + 0x10);
        setAll(b, {0, -1, -1, -1});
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
        setAll(a, {0, -1, -1, -1});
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
        setAll(a, {0, -1, -1, -1});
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
        Pointer<Float> values(frame + 0x0);
        Pointer<uint32_t> values2(frame + 0x80);
        Pointer<uint32_t> values3(frame + 0xd0);
        Pointer<FVector> vector(frame + 0xe0);
        Pointer<FMatrix> lWMatrix(frame + 0xf0);
        Pointer<FMatrix> product(frame + 0x130);
        Pointer<FVector> vector2(frame + 0x20170);
        Float f;
        if (self->red >= 0)
            f = Float(self->red);
        else
        {
            Float f2 = Float(int((uint32_t(self->red) >> 1) | (self->red & 1)));
            f = f2 + f2;
        }
        values[28] = f;
        if (self->green >= 0)
            f = Float(self->green);
        else
        {
            Float f2 = Float(int((uint32_t(self->green) >> 1) | (self->green & 1)));
            f = f2 + f2;
        }
        values[29] = f;
        if (self->blue >= 0)
            f = Float(self->blue);
        else
        {
            Float f2 = Float(int((uint32_t(self->blue) >> 1) | (self->blue & 1)));
            f = f2 + f2;
        }
        values[30] = f;
        if (self->alpha >= 0)
            f = Float(self->alpha);
        else
        {
            Float f2 = Float(int((uint32_t(self->alpha) >> 1) | (self->alpha & 1)));
            f = f2 + f2;
        }
        values[31] = f;
        copyBytes(values2, 0x2668c0, 80);
        self->visual.vuData = visualVuData;
        CFrame_GetLWMatrix(AddressOf(self, frame), lWMatrix);
        sceVu0MulMatrix(product, a2 + 208, lWMatrix);
        for (int i = 0; turn(i < 3); i++)
        {
            f = AddressOf(self, corners[0]).as<Float>()[i];
            values3[i] = ((AddressOf(self, corners[1]).as<Float>()[i] - f) / Float(self->rows - 1)).bits;
            values3[i + 4] = ((AddressOf(self, corners[2]).as<Float>()[i] - f) / Float(self->columns - 1)).bits;
        }
        vector->w = 0.0f;
        values3[3] = 0;
        vector->y = 0.0f;
        values3[1] = 0;
        pretest(product, vector);
        int flag = 0;
        vector2->w = 1.0f;
        int rows = 0;
        f = 0.0f;
        for (; turn(rows < self->rows); rows++, f += 1.0f)
        {
            vector2->x = self->corners[0].x + f * asFloat(values3[0]);
            vector2->y = self->corners[0].y + f * asFloat(values3[1]);
            vector2->z = self->corners[0].z + f * asFloat(values3[2]);
            Pointer<Float> values4 = self->heights + rows * self->columns;
            Pointer<Float> values5(values4.address - (self->columns << 2));
            if (!rows)
                values5 = values4;
            int address = (rows << 10) + values.address;
            int n = address + 368;
            Pointer<Float> values6(address + 0x10170);
            for (int columns = 0; turn(columns < self->columns); columns++)
            {
                address = n;
                n = address + 16;
                Trans_AddCell(address, vector2);
                vector2->y = *values4 * self->heightScale;
                *values6 = asFloat(values2[4]) + self->slopeScale * (*values5 - *values4);
                values6[1] = asFloat(values2[5]) + self->slopeScale * (*values4 - values4[1]);
                values6 += 4;
                values4++;
                values5++;
            }
        }
        Pointer<CTexture> texture = CTextureManager_GetTexture(TexManager, CTextureManager_GetTextureHandle(TexManager, "work", -1));
        *Pointer<uint64_t>(frame + 0x68) = texture->tex0;
        *Pointer<uint8_t>(frame + 0x6c) &= -5;
        int setTEX;
        if (self->vuDataBuilt)
            setTEX = 16;
        else
            setTEX = SetTEX0(visualVuData, *Pointer<uint64_t>(frame + 0x68), 0);
        int count = 0;
        f = 0.0f;
        int n;
        for (;;)
        {
            if (count >= self->rows - 1)
            {
                self->visual.vuDataSize = setTEX >> 2;
                return self->visual.vuDataSize;
            }
            loopTurned();
            int columns = self->columns;
            int address = int((self->heights + count * columns).address);
            int n2 = columns << 2;
            int i3 = address + n2;
            int i4 = address - n2;
            if (!count)
                i4 = address;
            n2 = (count << 10) + values.address;
            int address2 = n2 + 368;
            int address3 = ((count + 1) << 10) + values.address;
            int address4 = address3 + 368;
            int address5 = n2 + 0x10170;
            int address6 = address3 + 0x10170;
            for (; turn(columns > 0); columns -= 27)
            {
                n2 = 27;
                if (columns < 27)
                    n2 = columns;
                address3 = n2 << 1;
                if (!self->vuDataBuilt)
                    *(visualVuData + setTEX).as<Quad>() = *Pointer<Quad>(frame + 0xc0);
                if (self->vuDataBuilt)
                    n = setTEX + 8;
                else
                {
                    visualVuData[setTEX + 4] = address3 | 32768;
                    visualVuData[setTEX + 4 + 1] = 0x309e4000;
                    visualVuData[setTEX + 4 + 2] = 1043;
                    visualVuData[setTEX + 4 + 3] = 0;
                    n = setTEX + 8;
                }
                if (!self->vuDataBuilt)
                    visualVuData[n] = address3;
                int address7 = int((visualVuData + (n + 4)).address);
                int n3 = address3 << 4;
                int address8 = address7 + n3;
                int address9 = address8 + n3;
                for (int i12 = 0; turn(i12 < n2); i12++)
                {
                    *Pointer<Quad>(address7) = *Pointer<Quad>(address2);
                    address2 += 16;
                    *Pointer<Quad>(address7 + 16) = *Pointer<Quad>(address4);
                    address4 += 16;
                    address7 += 32;
                    *Pointer<Quad>(address8) = *Pointer<Quad>(frame + 0x70);
                    *Pointer<Quad>(address8 + 16) = *Pointer<Quad>(frame + 0x70);
                    address8 += 32;
                    *Pointer<Quad>(address9) = *Pointer<Quad>(address5);
                    address5 += 16;
                    *Pointer<Quad>(address9 + 16) = *Pointer<Quad>(address6);
                    address6 += 16;
                    address9 += 32;
                }
                address -= 4;
                i3 -= 4;
                i4 -= 4;
                address2 -= 16;
                address4 -= 16;
                address5 -= 16;
                address6 -= 16;
                if (self->vuDataBuilt)
                    setTEX = n + 4 + n2 * 24 + 4;
                else
                {
                    visualVuData[setTEX + 3] |= (n2 * 6 + 2) << 16;
                    if (!flag)
                    {
                        *Pointer<Quad>(int((visualVuData + (n + 4 + n2 * 24)).address)) = *Pointer<Quad>(frame + 0xa0);
                        flag = 1;
                    }
                    else
                        *Pointer<Quad>(int((visualVuData + (n + 4 + n2 * 24)).address)) = *Pointer<Quad>(frame + 0xb0);
                    setTEX = n + 4 + n2 * 24 + 4;
                }
            }
            if (self->vuDataBuilt)
                setTEX += 4;
            else
            {
                *(visualVuData + setTEX).as<Quad>() = *values2.as<Quad>();
                setTEX += 4;
            }
            count++;
            f += 1.0f;
        }
    }
    DC_REPLACED(0x1607e0);
}
