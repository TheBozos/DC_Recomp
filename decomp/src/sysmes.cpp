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
        *Pointer<uint32_t>(kWindow) = 320 - int(int64_t(uint64_t(n * 8 - n) << 33) >> 33);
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
        if (int(w.languageCode) > 0)
            at_105058(frame + 0x10, 0x2993a0);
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
        if (int(w.languageCode) > 0)
            at_105058(frame + 0x20, 0x29a060);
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
                at_104698(0x29a0a0);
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
    DC_ROUTINE(0x160750, "pretest__FPA4_fPf", leaf, v0)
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
    DC_ROUTINE(0x160770, "Trans_AddCell__FPfPf", leaf, v0)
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
    DC_ROUTINE(0x1607e0, "CreateVUData__6CWaterFPUiP10RenderInfo", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x16098c: goto L16098c;
        case 0x1609a0: goto L1609a0;
        case 0x1609ac: goto L1609ac;
        case 0x160a38: goto L160a38;
        case 0x160b1c: goto L160b1c;
        case 0x160b00: goto L160b00;
        case 0x160a5c: goto L160a5c;
        case 0x160bcc: goto L160bcc;
        case 0x160be0: goto L160be0;
        case 0x160c34: goto L160c34;
        case 0x160d80: goto L160d80;
        case 0x160cb0: goto L160cb0;
        case 0x160c48: goto L160c48;
        default: break;
        }
        r[1].ud[0] = 0xfffffffffffd0000ull;
        r[1].ud[0] = r[1].ud[0] | 0xfe80;
        r[29].ud[0] = sx(call.sp() + r[1].uw[0]);
        sq(call.ram, (call.sp() + 0x50), &r[31]);
        sq(call.ram, (call.sp() + 0x40), &r[20]);
        sq(call.ram, (call.sp() + 0x30), &r[19]);
        sq(call.ram, (call.sp() + 0x20), &r[18]);
        sq(call.ram, (call.sp() + 0x10), &r[17]);
        sq(call.ram, call.sp(), &r[16]);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[19] = {};
        r[2].ud[0] = static_cast<uint8_t>(DC_FIELD(CWater, red, call.ram, r[4].uw[0]));
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        word(call, call.sp() + 0x70) = f[0];
        r[2].ud[0] = DC_FIELD(CWater, green, call.ram, r[18].uw[0]);
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        word(call, call.sp() + 0x74) = f[0];
        r[2].ud[0] = DC_FIELD(CWater, blue, call.ram, r[18].uw[0]);
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        word(call, call.sp() + 0x78) = f[0];
        r[2].ud[0] = DC_FIELD(CWater, alpha, call.ram, r[18].uw[0]);
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        word(call, call.sp() + 0x7c) = f[0];
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x2668c0;
        r[3].ud[0] = sx(call.sp() + 0x80);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x2668d0;
        r[3].ud[0] = sx(call.sp() + 0x90);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x2668e0;
        r[3].ud[0] = sx(call.sp() + 0xa0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x2668f0;
        r[3].ud[0] = sx(call.sp() + 0xb0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x266900;
        r[3].ud[0] = sx(call.sp() + 0xc0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        DC_FIELD(CWater, visualVuData, call.ram, r[18].uw[0]) = r[17].uw[0];
        r[4].ud[0] = sx(r[18].uw[0] + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x1281b0, 0x16098c)) // CFrame::GetLWMatrix
            return;
    L16098c:
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[5].ud[0] = sx(r[16].uw[0] + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x1215b8, 0x1609a0)) // sceVu0MulMatrix
            return;
    L1609a0:
        r[2] = {};
        goto L160a08;
        for (;;)
        {
        L1609ac:
            r[4].ud[0] = sx(r[2].uw[0] << 2);
            r[5].ud[0] = sx(r[4].uw[0] + r[18].uw[0]);
            f[2] = word(call, r[5].uw[0] + 0x20);
            f[0] = bozo::ps2f::fromInt(DC_FIELD(CWater, rows, call.ram, r[18].uw[0]) - 0x1);
            r[4].ud[0] = sx(r[4].uw[0] + call.sp());
            word(call, r[4].uw[0] + 0xd0) = bozo::fdiv(call.ctx, bozo::fsub(call.ctx, word(call, r[5].uw[0] + 0x30), f[2]), f[0]);
            f[1] = bozo::fsub(call.ctx, word(call, r[5].uw[0] + 0x40), f[2]);
            r[3].ud[0] = sx(DC_FIELD(CWater, columns, call.ram, r[18].uw[0]) - 0x1);
            f[0] = bozo::fdiv(call.ctx, f[1], bozo::ps2f::fromInt(r[3].uw[0]));
            word(call, r[4].uw[0] + 0xe0) = f[0];
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L160a08:
            r[3].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1609ac))
                return;
        }
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0xec) = 0;
        word(call, call.sp() + 0xdc) = 0;
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4) = 0;
        r[10].ud[0] = sx(call.sp() + 0xd4);
        word(call, r[10].uw[0]) = 0;
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x160750, 0x160a38)) // pretest
            return;
    L160a38:
        r[16] = {};
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = sx(call.sp() + 0x20000u);
        word(call, r[1].uw[0] + 0x17c) = r[2].uw[0];
        r[2] = {};
        f[2] = 0;
        goto L160ba0;
        for (;;)
        {
        L160a5c:
            f[0] = bozo::fmul(call.ctx, f[2], word(call, call.sp() + 0xd0));
            r[1].ud[0] = sx(call.sp() + 0x20000u);
            word(call, r[1].uw[0] + 0x170) = bozo::fadd(call.ctx, DC_FIELD(CWater, cornerX, call.ram, r[18].uw[0]), f[0]);
            f[0] = bozo::fadd(call.ctx, DC_FIELD(CWater, cornerY, call.ram, r[18].uw[0]), bozo::fmul(call.ctx, f[2], word(call, r[10].uw[0])));
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = r[1].ud[0] | 0x174;
            r[11].ud[0] = sx(call.sp() + r[1].uw[0]);
            word(call, r[11].uw[0]) = f[0];
            f[1] = DC_FIELD(CWater, cornerZ, call.ram, r[18].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[1], bozo::fmul(call.ctx, f[2], word(call, call.sp() + 0xd8)));
            r[1].ud[0] = sx(call.sp() + 0x20000u);
            word(call, r[1].uw[0] + 0x178) = f[0];
            r[5].ud[0] = sx(DC_FIELD(CWater, columns, call.ram, r[18].uw[0]));
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[5].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 2);
            r[7].ud[0] = sx(DC_FIELD(CWater, heights, call.ram, r[18].uw[0]) + r[4].uw[0]);
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[6].ud[0] = sx(r[7].uw[0] - r[3].uw[0]);
            if (r[2].ud[0] == 0)
            {
                r[6] = r[7];
            }
            r[3].ud[0] = sx((r[2].uw[0] << 10) + call.sp());
            r[8].ud[0] = sx(r[3].uw[0] + 0x170);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x170;
            r[9].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[25] = {};
            goto L160b7c;
            for (;;)
            {
            L160b00:
                r[4] = r[8];
                r[8].ud[0] = sx(r[4].uw[0] + 0x10);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = r[1].ud[0] | 0x170;
                r[5].ud[0] = sx(call.sp() + r[1].uw[0]);
                if (call.callGuest(8, 0x160770, 0x160b1c)) // Trans_AddCell
                    return;
            L160b1c:
                word(call, r[11].uw[0]) = bozo::fmul(call.ctx, word(call, r[7].uw[0]), DC_FIELD(CWater, heightScale, call.ram, r[18].uw[0]));
                f[0] = DC_FIELD(CWater, slopeScale, call.ram, r[18].uw[0]);
                f[1] = bozo::fmul(call.ctx, f[0], bozo::fsub(call.ctx, word(call, r[6].uw[0]), word(call, r[7].uw[0])));
                word(call, r[9].uw[0]) = bozo::fadd(call.ctx, word(call, call.sp() + 0x90), f[1]);
                f[0] = DC_FIELD(CWater, slopeScale, call.ram, r[18].uw[0]);
                f[1] = bozo::fmul(call.ctx, f[0], bozo::fsub(call.ctx, word(call, r[7].uw[0]), word(call, r[7].uw[0] + 0x4)));
                f[0] = bozo::fadd(call.ctx, word(call, call.sp() + 0x94), f[1]);
                word(call, r[9].uw[0] + 0x4) = f[0];
                r[9].ud[0] = sx(r[9].uw[0] + 0x10);
                r[7].ud[0] = sx(r[7].uw[0] + 0x4);
                r[6].ud[0] = sx(r[6].uw[0] + 0x4);
                r[25].ud[0] = sx(r[25].uw[0] + 0x1);
            L160b7c:
                r[3].ud[0] = sd(r[25].ud[0]) < sd(sx(DC_FIELD(CWater, columns, call.ram, r[18].uw[0]))) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x160b00))
                    return;
            }
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[2] = bozo::fadd(call.ctx, f[2], f[0]);
        L160ba0:
            r[3].ud[0] = sd(r[2].ud[0]) < sd(sx(DC_FIELD(CWater, rows, call.ram, r[18].uw[0]))) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x160a5c))
                return;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a0b8;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x131250, 0x160bcc)) // CTextureManager::GetTextureHandle
            return;
    L160bcc:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[2];
        if (call.callGuest(8, 0x131290, 0x160be0)) // CTextureManager::GetTexture
            return;
    L160be0:
        r[5].ud[0] = sx(call.sp() + 0x68);
        dword(call, r[5].uw[0]) = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x6c);
        r[2].ud[0] = 0 & 0x1;
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = (r[4].ud[0] & sx(0xfffffffb)) | r[3].ud[0];
        byte(call, call.sp() + 0x6c) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(CWater, vuDataBuilt, call.ram, r[18].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[19].ud[0] = sx(r[19].uw[0] + 0x10);
        }
        else
        {
            r[4] = r[17];
            r[5].ud[0] = dword(call, r[5].uw[0]);
            r[6] = {};
            if (call.callGuest(8, 0x134dc0, 0x160c34)) // SetTEX0
                return;
        L160c34:
            r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        }
        r[2] = {};
        f[2] = 0;
        goto L160ed4;
        for (;;)
        {
        L160c48:
            r[25].ud[0] = sx(DC_FIELD(CWater, columns, call.ram, r[18].uw[0]));
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[25].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] << 2);
            r[6].ud[0] = sx(DC_FIELD(CWater, heights, call.ram, r[18].uw[0]) + r[4].uw[0]);
            r[3].ud[0] = sx(r[25].uw[0] << 2);
            r[4].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
            r[5].ud[0] = sx(r[6].uw[0] - r[3].uw[0]);
            if (r[2].ud[0] == 0)
            {
                r[5] = r[6];
            }
            r[7].ud[0] = sx((r[2].uw[0] << 10) + call.sp());
            r[8].ud[0] = sx(r[7].uw[0] + 0x170);
            r[3].ud[0] = sx(((r[2].uw[0] + 0x1) << 10) + call.sp());
            r[9].ud[0] = sx(r[3].uw[0] + 0x170);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x170;
            r[10].ud[0] = sx(r[7].uw[0] + r[1].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x170;
            r[11].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            goto L160e88;
            for (;;)
            {
            L160cb0:
                r[7].ud[0] = 0x1b;
                r[1].ud[0] = sd(r[25].ud[0]) < 27 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[7] = r[25];
                }
                r[3].ud[0] = sx(r[7].uw[0] << 1);
                r[12] = {};
                r[13].ud[0] = sx(DC_FIELD(CWater, vuDataBuilt, call.ram, r[18].uw[0]));
                if (r[13].ud[0] == 0)
                {
                    r[13].ud[0] = sx(call.sp() + 0xc0);
                    lq(call.ram, r[13].uw[0], &r[14]);
                    r[13].ud[0] = sx(r[17].uw[0] + (r[19].uw[0] << 2));
                    sq(call.ram, r[13].uw[0], &r[14]);
                }
                r[13].ud[0] = sx(r[19].uw[0] + 0x3);
                r[14].ud[0] = sx(DC_FIELD(CWater, vuDataBuilt, call.ram, r[18].uw[0]));
                if (r[14].ud[0] != 0)
                {
                    r[19].ud[0] = sx(r[19].uw[0] + 0x8);
                    r[12].ud[0] = sx(r[12].uw[0] + 0x1);
                }
                else
                {
                    r[20].ud[0] = r[3].ud[0] | 0x8000;
                    r[15].ud[0] = sx(r[17].uw[0] + ((r[19].uw[0] + 0x4) << 2));
                    word(call, r[15].uw[0]) = r[20].uw[0];
                    r[14].ud[0] = 0x309e0000;
                    r[14].ud[0] = r[14].ud[0] | 0x4000;
                    word(call, r[15].uw[0] + 0x4) = r[14].uw[0];
                    r[14].ud[0] = 0x413;
                    word(call, r[15].uw[0] + 0x8) = r[14].uw[0];
                    word(call, r[15].uw[0] + 0xc) = 0;
                    r[19].ud[0] = sx(r[19].uw[0] + 0x8);
                    r[12].ud[0] = sx(r[12].uw[0] + 0x1);
                }
                r[14].ud[0] = sx(DC_FIELD(CWater, vuDataBuilt, call.ram, r[18].uw[0]));
                if (r[14].ud[0] == 0)
                {
                    r[14].ud[0] = sx(r[17].uw[0] + (r[19].uw[0] << 2));
                    word(call, r[14].uw[0]) = r[3].uw[0];
                }
                r[19].ud[0] = sx(r[19].uw[0] + 0x4);
                r[12].ud[0] = sx(r[12].uw[0] + 0x1);
                r[14].ud[0] = sx(r[17].uw[0] + (r[19].uw[0] << 2));
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[15].ud[0] = sx(r[14].uw[0] + r[3].uw[0]);
                r[24].ud[0] = sx(r[15].uw[0] + r[3].uw[0]);
                r[3] = {};
                goto L160dd4;
                for (;;)
                {
                L160d80:
                    lq(call.ram, r[8].uw[0], &r[20]);
                    sq(call.ram, r[14].uw[0], &r[20]);
                    r[8].ud[0] = sx(r[8].uw[0] + 0x10);
                    lq(call.ram, r[9].uw[0], &r[20]);
                    sq(call.ram, (r[14].uw[0] + 0x10), &r[20]);
                    r[9].ud[0] = sx(r[9].uw[0] + 0x10);
                    r[14].ud[0] = sx(r[14].uw[0] + 0x20);
                    r[20].ud[0] = sx(call.sp() + 0x70);
                    lq(call.ram, r[20].uw[0], &r[31]);
                    sq(call.ram, r[15].uw[0], &r[31]);
                    lq(call.ram, r[20].uw[0], &r[31]);
                    sq(call.ram, (r[15].uw[0] + 0x10), &r[31]);
                    r[15].ud[0] = sx(r[15].uw[0] + 0x20);
                    lq(call.ram, r[10].uw[0], &r[31]);
                    sq(call.ram, r[24].uw[0], &r[31]);
                    r[10].ud[0] = sx(r[10].uw[0] + 0x10);
                    lq(call.ram, r[11].uw[0], &r[31]);
                    sq(call.ram, (r[24].uw[0] + 0x10), &r[31]);
                    r[11].ud[0] = sx(r[11].uw[0] + 0x10);
                    r[24].ud[0] = sx(r[24].uw[0] + 0x20);
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                L160dd4:
                    r[31].ud[0] = sd(r[3].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
                    if (r[31].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x160d80))
                        return;
                }
                r[6].ud[0] = sx(r[6].uw[0] - 0x4);
                r[4].ud[0] = sx(r[4].uw[0] - 0x4);
                r[5].ud[0] = sx(r[5].uw[0] - 0x4);
                r[8].ud[0] = sx(r[8].uw[0] - 0x10);
                r[9].ud[0] = sx(r[9].uw[0] - 0x10);
                r[10].ud[0] = sx(r[10].uw[0] - 0x10);
                r[11].ud[0] = sx(r[11].uw[0] - 0x10);
                r[7].ud[0] = sx((r[7].uw[0] << 1) + r[7].uw[0]);
                r[19].ud[0] = sx(r[19].uw[0] + (r[7].uw[0] << 3));
                r[12].ud[0] = sx(r[12].uw[0] + (r[7].uw[0] << 1));
                r[3].ud[0] = sx(DC_FIELD(CWater, vuDataBuilt, call.ram, r[18].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[19].ud[0] = sx(r[19].uw[0] + 0x4);
                }
                else
                {
                    r[12].ud[0] = sx(r[12].uw[0] << 16);
                    r[7].ud[0] = sx(r[17].uw[0] + (r[13].uw[0] << 2));
                    r[3].ud[0] = sx(word(call, r[7].uw[0])) | r[12].ud[0];
                    word(call, r[7].uw[0]) = r[3].uw[0];
                    if (r[16].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(call.sp() + 0xa0);
                        lq(call.ram, r[3].uw[0], &r[7]);
                        r[3].ud[0] = sx(r[17].uw[0] + (r[19].uw[0] << 2));
                        sq(call.ram, r[3].uw[0], &r[7]);
                        r[16].ud[0] = 1;
                    }
                    else
                    {
                        r[3].ud[0] = sx(call.sp() + 0xb0);
                        lq(call.ram, r[3].uw[0], &r[7]);
                        r[3].ud[0] = sx(r[17].uw[0] + (r[19].uw[0] << 2));
                        sq(call.ram, r[3].uw[0], &r[7]);
                    }
                    r[19].ud[0] = sx(r[19].uw[0] + 0x4);
                }
                r[25].ud[0] = sx(r[25].uw[0] - 0x1b);
            L160e88:
                if (sd(r[25].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x160cb0))
                    return;
            }
            r[3].ud[0] = sx(DC_FIELD(CWater, vuDataBuilt, call.ram, r[18].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[19].ud[0] = sx(r[19].uw[0] + 0x4);
            }
            else
            {
                r[3].ud[0] = sx(call.sp() + 0x80);
                lq(call.ram, r[3].uw[0], &r[4]);
                r[3].ud[0] = sx(r[17].uw[0] + (r[19].uw[0] << 2));
                sq(call.ram, r[3].uw[0], &r[4]);
                r[19].ud[0] = sx(r[19].uw[0] + 0x4);
            }
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[2] = bozo::fadd(call.ctx, f[2], f[0]);
        L160ed4:
            r[3].ud[0] = sd(r[2].ud[0]) < sd(sx(DC_FIELD(CWater, rows, call.ram, r[18].uw[0]) - 0x1)) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x160c48))
                return;
        }
        DC_FIELD(CWater, visualVuDataSize, call.ram, r[18].uw[0]) = static_cast<uint32_t>(static_cast<int32_t>(r[19].uw[0]) >> 2);
        r[2].ud[0] = sx(DC_FIELD(CWater, visualVuDataSize, call.ram, r[18].uw[0]));
        lq(call.ram, (call.sp() + 0x50), &r[31]);
        lq(call.ram, (call.sp() + 0x40), &r[20]);
        lq(call.ram, (call.sp() + 0x30), &r[19]);
        lq(call.ram, (call.sp() + 0x20), &r[18]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = r[1].ud[0] | 0x180;
        r[29].ud[0] = sx(call.sp() + r[1].uw[0]);
        return;
    }
    DC_RESUMES(0x1607e0, 0x16098c, 0x1609a0, 0x1609ac, 0x160a38, 0x160b1c, 0x160b00, 0x160a5c, 0x160bcc, 0x160be0,
               0x160c34, 0x160d80, 0x160cb0, 0x160c48);
    DC_REPLACED(0x1607e0);
}
