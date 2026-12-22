// The system message: the one-line window the game shows over everything (a ClsMes at 0x1CFB630), its message, where
// it is drawn, how long it stays and whether it waits for a button. All of its state left guest RAM for the native
// world (world.h: systemMes...), so every routine that reads or writes it is here, resumable at every label after
// which it touches it.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
    {
        constexpr uint32_t kWindow = 0x1cfb630;          // ClsMes: the window
        constexpr uint32_t kMakeMesWin = 0x150550;       // ClsMes::MakeMesWin(int message)
        constexpr uint32_t kMesStep = 0x14dd90;          // ClsMes::Step()
        constexpr uint32_t kPadDown = 0x12b870, kPad = 0x1cbc540; // CGamePad::Down(button), the first pad
        constexpr uint32_t kButton = 0x40;               // the button a waiting message waits for

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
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
        ClsMes_MakeMesWin(kWindow, -1);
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
            ClsMes_Step(kWindow);
        if (w.systemMesWait && w.systemMesLeft == 2 && !CGamePad_Down(kPad, kButton))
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
        CTextureManager_ReloadTexture(0x1c75870, 0, systemMessage().fontTexture);
        int n = *Pointer<uint32_t>(0x1cfb648);
        setbilinear(0);
        *Pointer<uint32_t>(kWindow) = 320 - int(int64_t(uint64_t(n * 7) << 33) >> 33);
        *Pointer<uint32_t>(0x1cfb634) = 345;
        *Pointer<uint32_t>(0x1cfb684) = w.systemMesPos;
        ClsMes_DrawMesWin(kWindow);
    }

    // void SetSystemMes(int message, int frames, int pos, int wait, int *a, int *b): a message up: its two lists of 4
    // values copied (to 0x1CFCD10 and 0x1CFCD38, -1 for a negative one, when given), the window made, the state set.
    // s2 message, s1 frames, s0 pos; a1 the index, t0/t1 the lists; the loops' heads 0x160688 and 0x1606D8.
    DC_FUNCTION(0x160650, "SetSystemMes__FiiiiPiPi", void, SetSystemMes, (int message, int frames, int pos, int wait, int a, int b))
    {
        World &w = world();
        w.systemMesWait = wait;
        if (a)
        {
            for (int i = 0; turn(i < 4); i++)
            {
                int n = (i << 2) + 0x1cfcd10;
                *Pointer<uint32_t>(n) = -1;
                int n2 = *Pointer<uint32_t>(a);
                if (n2 >= 0)
                    *Pointer<uint32_t>(n) = n2;
                a += 4;
            }
        }
        if (b)
        {
            for (int i2 = 0; turn(i2 < 4); i2++)
            {
                int n3 = (i2 << 2) + 0x1cfcd38;
                *Pointer<uint32_t>(n3) = -1;
                int n4 = *Pointer<uint32_t>(b);
                if (n4 >= 0)
                    *Pointer<uint32_t>(n3) = n4;
                b += 4;
            }
        }
        ClsMes_MakeMesWin(kWindow, message);
        w.systemMes = message;
        w.systemMesLeft = frames;
        w.systemMesPos = pos;
    }

    // void LoadSystemMessage(): the system messages loaded (by the language) and set (InitSystemMes).
    DC_FUNCTION(0x140f70, "LoadSystemMessage__Fv", void, LoadSystemMessage, ())
    {
        Frame<0x60> frame;
        World &w = world();
        systemMesBuffer().used = 0;
        CDataAlloc_1_6000_Align64(0x1cbca00);
        w.systemMesEntry = (systemMesBuffer().used << 4) + 0x1cbca00;
        int i = 0x251c10;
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
            sprintf(int(frame + 0x10), int(0x2993a0), languageCode);
        strcat(frame + 0x10, 0x2993b8);
        if (!LoadFile2(frame + 0x10, w.systemMesEntry, frame + 0x5c, 0))
            LoadFile(0x2993c0, w.systemMesEntry, frame + 0x5c);
        CDataAlloc_1_6000_Alloc(0x1cbca00, (int(Pointer<FileSize>(frame + 0x5c)->size) >> 4) + 1);
        InitSystemMes();
    }

    // void InitSystemMes(): the system message's entry set (systemMesEntry) and its buffer.
    DC_FUNCTION(0x15ff50, "InitSystemMes__Fv", void, InitSystemMes, ())
    {
        Frame<0x70> frame;
        World &w = world();
        int i = 0x266810;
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
            sprintf(int(frame + 0x20), int(0x29a060), languageCode);
        strcat(frame + 0x20, 0x29a078);
        if (!LoadFile2(frame + 0x20, 0x1cfce00, frame + 0x6c, 0))
            LoadFile(0x29a080, 0x1cfce00, frame + 0x6c);
        ClsMes_Preset(0x1cfb630, 1);
        systemMessage().balloon = 0;
        systemMessage().fitToText = 1;
        systemMessage().textSpeed = 0;
        systemMessage().textSpeedNormal = 0;
        systemMessage().frameStyle = 0;
        systemMessage().endCursor = 0;
        systemMessage().fadeStep = Float(1.0f).bits;
        systemMessage().maxCols = 26;
        systemMessage().maxRows = 1;
        systemMessage().centerText = 0;
        systemMessage().frameStyle = 2;
        systemMessage().glyphBuf = 0x1d08980;
        systemMessage().fontTexture = 26;
        ClsMes_SetBuff(0x1cfb630, 0x1cfce00);
        ClsMes_SetBuff_system(0x1cfb630, w.systemMesEntry);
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
        int n = frame + 0x70;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x266860);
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
                printf(int(0x29a0a0), a0, a2, a3);
            else
                *Pointer<uint32_t>(frame + 0x60) = int16_t(commonItemInfo->message) + 100;
        }
        SetSystemMes(i, a2, 8, a3, frame + 0x60, n);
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
        int n = frame + 0x10;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x266880);
        *Pointer<uint32_t>(frame + 0x10) = a0 + 500;
        SetSystemMes(50, a1, 8, 1, n, 0);
    }

    // MaxUpMes(int, int): it calls SetSystemMes.
    DC_FUNCTION(0x160490, "MaxUpMes__Fii", void, MaxUpMes, (int a0, int a1))
    {
        Frame<0x20> frame;
        int n = frame + 0x10;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x266890);
        *Pointer<uint32_t>(frame + 0x10) = a0;
        SetSystemMes(51, a1, 8, 1, 0, n);
    }

    // DeadMes(int, int): it calls SetSystemMes.
    DC_FUNCTION(0x1604e0, "DeadMes__Fii", void, DeadMes, (int a0, int a1))
    {
        Frame<0x20> frame;
        if (a0 < 0 || a0 >= 6)
            a0 = 0;
        int n = frame + 0x10;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x2668a0);
        *Pointer<uint32_t>(frame + 0x10) = a0 + 50;
        SetSystemMes(60, a1, 8, 1, n, 0);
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
        int n = frame + 0x10;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x2668b0);
        *Pointer<uint32_t>(frame + 0x10) = a0 + 50;
        SetSystemMes(70, a1, 8, 0, n, 0);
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
    DC_ROUTINE(0x160750, "pretest__FPA4_fPf", leaf, none)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &r = call.ctx->r;
        lq(call.ram, r[4].uw[0], &vf[10]);
        lq(call.ram, (r[4].uw[0] + 0x10), &vf[11]);
        lq(call.ram, (r[4].uw[0] + 0x20), &vf[12]);
        lq(call.ram, (r[4].uw[0] + 0x30), &vf[13]);
        lq(call.ram, r[5].uw[0], &vf[14]);
        return;
    }

    // Trans_AddCell(float *, float *): a leaf (no calls).
    DC_ROUTINE(0x160770, "Trans_AddCell__FPfPf", leaf, none)
    {
        auto &vf = call.ctx->vu0_vf;
        auto &acc = call.ctx->vu0_acc;
        auto &r = call.ctx->r;
        lq(call.ram, r[5].uw[0], &vf[16]);
        bozo::vu0::mul(call.ctx, acc, vf[10], bozo::vu0::bc(vf[16], 0), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[11], bozo::vu0::bc(vf[16], 1), 15);
        bozo::vu0::madd(call.ctx, acc, acc, vf[12], bozo::vu0::bc(vf[16], 2), 15);
        bozo::vu0::madd(call.ctx, vf[17], acc, vf[13], bozo::vu0::bc(vf[16], 3), 15);
        bozo::vu0::add(call.ctx, vf[16], vf[16], vf[14], 10);
        sq(call.ram, r[4].uw[0], &vf[17]);
        sq(call.ram, r[5].uw[0], &vf[16]);
        return;
    }

    // CWater::SetParam(float, float, float, float): a leaf (no calls).
    DC_FUNCTION(0x1607a0, "SetParam__6CWaterFffff", void, CWater_SetParam, (Pointer<CWater> self, Float a1, Float a2, Float a3, Float a4))
    {
        self->ripple = a1.bits;
        self->damping = a2.bits;
        self->heightScale = a3.bits;
        self->slopeScale = a4.bits;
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
        int red = self->red;
        Float f;
        if (red >= 0)
            f = Float(red);
        else
        {
            Float f2 = Float(int((uint32_t(red) >> 1) | (red & 1)));
            f = f2 + f2;
        }
        *Pointer<uint32_t>(frame + 0x70) = f.bits;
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
        Float f5;
        if (blue >= 0)
            f5 = Float(blue);
        else
        {
            Float f6 = Float(int((uint32_t(blue) >> 1) | (blue & 1)));
            f5 = f6 + f6;
        }
        *Pointer<uint32_t>(frame + 0x78) = f5.bits;
        int alpha = self->alpha;
        Float f7;
        if (alpha >= 0)
            f7 = Float(alpha);
        else
        {
            Float f8 = Float(int((uint32_t(alpha) >> 1) | (alpha & 1)));
            f7 = f8 + f8;
        }
        *Pointer<uint32_t>(frame + 0x7c) = f7.bits;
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
            int n = i << 2;
            int n2 = n + self.address;
            Float f9 = asFloat(*Pointer<uint32_t>(n2 + 32));
            int n3 = n + (frame + 0);
            *Pointer<uint32_t>(n3 + 208) = ((asFloat(*Pointer<uint32_t>(n2 + 48)) - f9) / Float(int(self->rows - 1))).bits;
            *Pointer<uint32_t>(n3 + 224) = ((asFloat(*Pointer<uint32_t>(n2 + 64)) - f9) / Float(int(self->columns - 1))).bits;
        }
        Member(FVector, w, frame + 0xec) = 0;
        *Pointer<uint32_t>(frame + 0xdc) = 0;
        Member(FVector, y, frame + 0xe4) = 0;
        int n4 = frame + 0xd4;
        *Pointer<uint32_t>(n4) = 0;
        pretest(frame + 0x130, frame + 0xe0);
        int n5 = 0;
        *Pointer<uint32_t>(frame + 0x20000 + 380) = 0x3f800000;
        int i2 = 0;
        Float f10 = 0.0f;
        int n9;
        while (turn(i2 < int(self->rows)))
        {
            *Pointer<uint32_t>(frame + 0x20000 + 368) = (asFloat(self->cornerX) + f10 * asFloat(*Pointer<uint32_t>(frame + 0xd0))).bits;
            int n6 = frame + 0x20174;
            *Pointer<uint32_t>(n6) = (asFloat(self->cornerY) + f10 * asFloat(*Pointer<uint32_t>(n4))).bits;
            *Pointer<uint32_t>(frame + 0x20000 + 376) = (asFloat(self->cornerZ) + f10 * asFloat(*Pointer<uint32_t>(frame + 0xd8))).bits;
            int columns = self->columns;
            int i3 = self->heights + ((i2 * columns) << 2);
            int i4 = i3 - (columns << 2);
            if (!i2)
                i4 = i3;
            int n7 = (i2 << 10) + (frame + 0);
            int n8 = n7 + 368;
            int i5 = n7 + 0x10170;
            for (int i6 = 0; turn(i6 < int(self->columns)); i6++)
            {
                n9 = n8;
                n8 = n9 + 16;
                Trans_AddCell(n9, frame + 0x20170);
                *Pointer<uint32_t>(n6) = (asFloat(*Pointer<uint32_t>(i3)) * asFloat(self->heightScale)).bits;
                *Pointer<uint32_t>(i5) = (asFloat(*Pointer<uint32_t>(frame + 0x90)) + asFloat(self->slopeScale) * (asFloat(*Pointer<uint32_t>(i4)) - asFloat(*Pointer<uint32_t>(i3)))).bits;
                *Pointer<uint32_t>(i5 + 4) = (asFloat(*Pointer<uint32_t>(frame + 0x94)) + asFloat(self->slopeScale) * (asFloat(*Pointer<uint32_t>(i3)) - asFloat(*Pointer<uint32_t>(i3 + 4)))).bits;
                i5 += 16;
                i3 += 4;
                i4 += 4;
            }
            i2++;
            f10 += 1.0f;
        }
        Pointer<CTexture> texture(CTextureManager_GetTexture(0x1c75870, CTextureManager_GetTextureHandle(0x1c75870, 0x29a0b8, -1)));
        int n10 = frame + 0x68;
        *Pointer<uint64_t>(n10) = texture->tex0;
        *Pointer<uint8_t>(frame + 0x6c) &= -5;
        int setTEX0;
        if (self->vuDataBuilt)
            setTEX0 = 16;
        else
            setTEX0 = SetTEX0(a1, *Pointer<uint64_t>(n10), 0);
        int i7 = 0;
        Float f11 = 0.0f;
        int n14;
        int n15;
        int n16;
        int n17;
        int n18;
        int n19;
        int i15;
        int n20;
        int i16;
        int i17;
        int i18;
        int n21;
        int n22;
        int n23;
        int n24;
        int n25;
        for (;;)
        {
            if (i7 >= int(self->rows - 1))
            {
                self->visualVuDataSize = setTEX0 >> 2;
                return self->visualVuDataSize;
            }
            loopTurned();
            int columns2 = self->columns;
            int i8 = self->heights + ((i7 * columns2) << 2);
            int n11 = columns2 << 2;
            int i9 = i8 + n11;
            int i10 = i8 - n11;
            if (!i7)
                i10 = i8;
            int n12 = (i7 << 10) + (frame + 0);
            int i11 = n12 + 368;
            int n13 = ((i7 + 1) << 10) + (frame + 0);
            int i12 = n13 + 368;
            int i13 = n12 + 0x10170;
            int i14 = n13 + 0x10170;
            while (turn(columns2 > 0))
            {
                n14 = 27;
                if (columns2 < 27)
                    n14 = columns2;
                n15 = n14 << 1;
                if (!self->vuDataBuilt)
                    *Pointer<Quad>(a1 + (setTEX0 << 2)) = *Pointer<Quad>(frame + 0xc0);
                n16 = setTEX0 + 3;
                if (self->vuDataBuilt)
                    n17 = setTEX0 + 8;
                else
                {
                    n18 = a1 + ((setTEX0 + 4) << 2);
                    *Pointer<uint32_t>(n18) = n15 | 32768;
                    *Pointer<uint32_t>(n18 + 4) = 0x309e4000;
                    *Pointer<uint32_t>(n18 + 8) = 1043;
                    *Pointer<uint32_t>(n18 + 12) = 0;
                    n17 = setTEX0 + 8;
                }
                if (!self->vuDataBuilt)
                    *Pointer<uint32_t>(a1 + (n17 << 2)) = n15;
                n19 = n17 + 4;
                i15 = a1 + (n19 << 2);
                n20 = n15 << 4;
                i16 = i15 + n20;
                i17 = i16 + n20;
                for (i18 = 0; turn(i18 < n14); i18++)
                {
                    *Pointer<Quad>(i15) = *Pointer<Quad>(i11);
                    i11 += 16;
                    *Pointer<Quad>(i15 + 16) = *Pointer<Quad>(i12);
                    i12 += 16;
                    i15 += 32;
                    n21 = frame + 0x70;
                    *Pointer<Quad>(i16) = *Pointer<Quad>(n21);
                    *Pointer<Quad>(i16 + 16) = *Pointer<Quad>(n21);
                    i16 += 32;
                    *Pointer<Quad>(i17) = *Pointer<Quad>(i13);
                    i13 += 16;
                    *Pointer<Quad>(i17 + 16) = *Pointer<Quad>(i14);
                    i14 += 16;
                    i17 += 32;
                }
                i8 -= 4;
                i9 -= 4;
                i10 -= 4;
                i11 -= 16;
                i12 -= 16;
                i13 -= 16;
                i14 -= 16;
                n22 = n14 * 3;
                n23 = n19 + (n22 << 3);
                n24 = (n22 << 1) + 2;
                if (self->vuDataBuilt)
                    setTEX0 = n23 + 4;
                else
                {
                    n25 = a1 + (n16 << 2);
                    *Pointer<uint32_t>(n25) |= n24 << 16;
                    if (!n5)
                    {
                        *Pointer<Quad>(a1 + (n23 << 2)) = *Pointer<Quad>(frame + 0xa0);
                        n5 = 1;
                    }
                    else
                        *Pointer<Quad>(a1 + (n23 << 2)) = *Pointer<Quad>(frame + 0xb0);
                    setTEX0 = n23 + 4;
                }
                columns2 -= 27;
            }
            if (self->vuDataBuilt)
                setTEX0 += 4;
            else
            {
                *Pointer<Quad>(a1 + (setTEX0 << 2)) = *Pointer<Quad>(frame + 0x80);
                setTEX0 += 4;
            }
            i7++;
            f11 += 1.0f;
        }
    }
    DC_REPLACED(0x1607e0);
}
