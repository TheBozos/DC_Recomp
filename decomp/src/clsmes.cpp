// ClsMes, the message window (6080 bytes an object: the town editor's, the common menus', the system message's and the
// others in the .bss, two of them inside native blocks): its buffer, its text lines' widths and lengths, the window's
// size table, its textures made from the font (the gaiji, the special glyphs, included), its frame and balloon, its
// step, its pages and its draw (DrawMesWin: the window, its text and its cursor as sprites; the port draws those
// natively from its set2DSprite hooks, and the VIF/GS packets built here are the ones the original writes in RAM).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void ClsMes::SetBuff_system(short *): the system text's buffer set.
    DC_FUNCTION(0x14da30, "SetBuff_system__6ClsMesFPs", void, ClsMes_SetBuff_system, (Pointer<ClsMes> self, int a1))
    {
        self->systemText = a1;
        self->systemTextData = self->systemText;
        self->systemTextData += *Pointer<uint16_t>(self->systemText + 2);
    }

    // void ClsMes::Preset(int): a window set up for a message.
    DC_FUNCTION(0x14da60, "Preset__6ClsMesFi", void, ClsMes_Preset, (Pointer<ClsMes> self, int a1))
    {
        if (a1 == 3)
            return;
        if (a1 == 4)
        {
            self->balloon = 0;
            self->textSpeed = 0;
            self->textSpeedNormal = 0;
            self->clutNow = Color2Clut(0x8066cee7) & 255;
            self->clutDefault = self->clutNow;
            self->frameStyle = 3;
            self->endCursor = 0;
            self->word16D0 = 0;
            return;
        }
        if (a1 == 2)
        {
            self->frameStyle = 0;
            self->endCursor = 0;
            self->centerText = 1;
            self->autoPage = 1;
            return;
        }
        if (!a1)
        {
            self->balloon = 1;
            self->clutNow = Color2Clut(0x80304045) & 255;
            self->clutDefault = self->clutNow;
            self->frameStyle = 1;
            self->endCursor = 1;
            self->centerText = 1;
            self->word16D0 = 1;
            return;
        }
        if (a1 != 1)
            return;
        self->balloon = 0;
        self->textSpeed = 0;
        self->textSpeedNormal = 0;
        self->clutNow = Color2Clut(0x80bfbfbf) & 255;
        self->clutDefault = self->clutNow;
        self->frameStyle = 2;
        self->endCursor = 0;
        self->centerText = 1;
        self->word16D0 = 0;
    }

    // void ClsMes::InitMesWinTbl(): the window size table cleared.
    DC_FUNCTION(0x14f590, "InitMesWinTbl__6ClsMesFv", void, ClsMes_InitMesWinTbl, (Pointer<ClsMes> self))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 700)
            {
                self->winTblCount = 0;
                return;
            }
            loopTurned();
            int n = (i << 3) + self.address;
            Pointer<MesWinEntry>(n + 196)->code = 0;
            Member(MesWinEntry, offsetX, uint32_t(n + 198)) = 0;
            Member(MesWinEntry, offsetY, uint32_t(n + 200)) = 0;
            Member(MesWinEntry, colour, uint32_t(n + 202)) = 0;
            Member(MesWinEntry, wait, uint32_t(n + 203)) = 0;
            i++;
        }
    }

    // int ClsMes::SetMesWinTbl(int, int, short, short): an entry of the window size table set.
    DC_FUNCTION(0x14f5e0, "SetMesWinTbl__6ClsMesFiiss", int, ClsMes_SetMesWinTbl, (Pointer<ClsMes> self, int a1, int a2, int a3, int a4))
    {
        if (a1 >= -512 && a1 < -256)
        {
            int winTblCount = self->winTblCount;
            if (winTblCount > 0)
            {
                int n = (winTblCount << 3) + self.address;
                *Pointer<uint8_t>(n + 195) += a1 + 512;
            }
            return 0;
        }
        if (a1 >= -1024 && a1 < -768)
        {
            if (!(a1 + 1024))
                self->clutDefault = self->clutNow;
            else if (a1 == -769)
                self->clutDefault = 255;
            else
                self->clutDefault = a1 + 1025;
            return 0;
        }
        if (a1 >= -2560 && a1 < -2304)
        {
            self->balloonShape = a1 + 2560;
            return 0;
        }
        if (a2 == 1)
        {
            Pointer<MesWinEntry>((self->winTblCount << 3) + self.address + 196)->code = a1 + 4096;
            Member(MesWinEntry, offsetX, uint32_t((self->winTblCount << 3) + self.address + 198)) = a3;
            Member(MesWinEntry, offsetY, uint32_t((self->winTblCount << 3) + self.address + 200)) = a4;
            Member(MesWinEntry, colour, uint32_t((self->winTblCount << 3) + self.address + 202)) = self->clutDefault;
            self->winTblCount++;
        }
        else
        {
            Pointer<MesWinEntry>((self->winTblCount << 3) + self.address + 196)->code = a1;
            Member(MesWinEntry, offsetX, uint32_t((self->winTblCount << 3) + self.address + 198)) = a3;
            Member(MesWinEntry, offsetY, uint32_t((self->winTblCount << 3) + self.address + 200)) = a4;
            Member(MesWinEntry, colour, uint32_t((self->winTblCount << 3) + self.address + 202)) = self->clutDefault;
            self->winTblCount++;
        }
        return 1;
    }

    // int ClsMes::MakeMesWinTbl(int): the window size table made from a message.
    DC_FUNCTION(0x14f8d0, "MakeMesWinTbl__6ClsMesFi", int, ClsMes_MakeMesWinTbl, (Pointer<ClsMes> self, int a1))
    {
        Frame<0x50> frame;
        int textLineDataTop, n, gaijiW, setAndGetNameRegistTbl, n2;
        if (!self->textBuf)
            return 0;
        textLineDataTop = ClsMes_GetTextLineDataTop(self, a1);
        if (!textLineDataTop)
            return 0;
        ClsMes_InitMesWinTbl(self);
        Member(MakeMesWinTblFrame, penX, frame + 0x48) = 0;
        Member(MakeMesWinTblFrame, penLine, frame + 0x4c) = 0;
        for (;;)
        {
            n = int16_t(*Pointer<uint16_t>(textLineDataTop));
            textLineDataTop += 2;
            if (n == -253 || uint32_t(n + 256) < 2)
            {
                self->extraW = -1;
                self->extraH = -1;
            }
            if (n != -254)
            {
                if (n != -253)
                {
                    if (n != -256)
                    {
                        if (n == -255)
                        {
                            ClsMes_SetMesWinTbl(self, n, 0, int16_t(uint16_t(Member(MakeMesWinTblFrame, penX, frame + 0x48))), int16_t(uint16_t(Member(MakeMesWinTblFrame, penLine, frame + 0x4c))));
                            return 1;
                        }
                        if (n >= -768 && n < -610)
                        {
                            ClsMes_SetMesWinTbl(self, n, 0, int16_t(uint16_t(Member(MakeMesWinTblFrame, penX, frame + 0x48))), int16_t(uint16_t(Member(MakeMesWinTblFrame, penLine, frame + 0x4c))));
                            gaijiW = int16_t(ClsMes_GetGaijiW(self, n));
                            Member(MakeMesWinTblFrame, penX, frame + 0x48) += gaijiW;
                            loopTurned();
                        }
                        else if (n >= -2304 && n < -2048)
                        {
                            self->extraH = (n + 2304) << 2;
                            self->extraW = ClsMes_CalcSpaceW(self, self->extraH, self->cellW, textLineDataTop - 2);
                            loopTurned();
                        }
                        else if (n >= -2048 && n < -1792)
                        {
                            self->extraW = n + 2048;
                            loopTurned();
                        }
                        else if (n >= -1792 && n < -1536)
                        {
                            Member(MakeMesWinTblFrame, penX, frame + 0x48) += n + 1792;
                            loopTurned();
                        }
                        else if (n >= -1286 && n < -1280)
                        {
                            setAndGetNameRegistTbl = SetAndGetNameRegistTbl(n + 1286);
                            if (!setAndGetNameRegistTbl)
                                loopTurned();
                            else
                            {
                                n2 = int16_t(*Pointer<uint16_t>(setAndGetNameRegistTbl));
                                for (;;)
                                {
                                    if (n2 == -256)
                                        goto L1;
                                    if (n2 == -255)
                                        break;
                                    loopTurned();
                                    ClsMes_SetMesWinTbl(self, n2, 0, int16_t(uint16_t(Member(MakeMesWinTblFrame, penX, frame + 0x48))), int16_t(uint16_t(Member(MakeMesWinTblFrame, penLine, frame + 0x4c))));
                                    Member(MakeMesWinTblFrame, penX, frame + 0x48) += self->cellW;
                                    setAndGetNameRegistTbl += 2;
                                    n2 = int16_t(*Pointer<uint16_t>(setAndGetNameRegistTbl));
                                }
                                loopTurned();
                                continue;
                            L1:
                                loopTurned();
                            }
                        }
                        else if (n == -1025)
                        {
                            ClsMes_MakeMesWinTbl_value(self, frame + 0x48, frame + 0x4c);
                            loopTurned();
                        }
                        else if (n >= -1037 && n < -1029)
                        {
                            ClsMes_MakeMesWinTbl_value2(self, -1030 - n, frame + 0x48, frame + 0x4c);
                            loopTurned();
                        }
                        else if (!ClsMes_MakeMesWinTbl_system(self, n, frame + 0x48, frame + 0x4c))
                        {
                            if (!ClsMes_SetMesWinTbl(self, n, 0, int16_t(uint16_t(Member(MakeMesWinTblFrame, penX, frame + 0x48))), int16_t(uint16_t(Member(MakeMesWinTblFrame, penLine, frame + 0x4c)))))
                                loopTurned();
                            else
                            {
                                Member(MakeMesWinTblFrame, penX, frame + 0x48) += self->cellW;
                                loopTurned();
                            }
                        }
                        else
                            loopTurned();
                    }
                    else
                    {
                        ClsMes_SetMesWinTbl(self, n, 0, int16_t(uint16_t(Member(MakeMesWinTblFrame, penX, frame + 0x48))), int16_t(uint16_t(Member(MakeMesWinTblFrame, penLine, frame + 0x4c))));
                        Member(MakeMesWinTblFrame, penX, frame + 0x48) = 0;
                        Member(MakeMesWinTblFrame, penLine, frame + 0x4c) += self->cellH;
                        loopTurned();
                    }
                }
                else
                {
                    ClsMes_SetMesWinTbl(self, n, 0, int16_t(uint16_t(Member(MakeMesWinTblFrame, penX, frame + 0x48))), int16_t(uint16_t(Member(MakeMesWinTblFrame, penLine, frame + 0x4c))));
                    Member(MakeMesWinTblFrame, penX, frame + 0x48) = 0;
                    Member(MakeMesWinTblFrame, penLine, frame + 0x4c) = 0;
                    loopTurned();
                }
            }
            else
            {
                ClsMes_SetMesWinTbl(self, n, 0, int16_t(uint16_t(Member(MakeMesWinTblFrame, penX, frame + 0x48))), int16_t(uint16_t(Member(MakeMesWinTblFrame, penLine, frame + 0x4c))));
                if (int(self->extraH) < 0 && int(self->extraW) < 0)
                {
                    Member(MakeMesWinTblFrame, penX, frame + 0x48) += self->cellW;
                    loopTurned();
                }
                else
                {
                    Member(MakeMesWinTblFrame, penX, frame + 0x48) += self->extraW;
                    loopTurned();
                }
            }
        }
    }

    // int ClsMes::MakeMesWinTbl_system(int, int *, int *): the same, for a system text.
    DC_FUNCTION(0x14eb70, "MakeMesWinTbl_system__6ClsMesFiPiPi", int, ClsMes_MakeMesWinTbl_system, (Pointer<ClsMes> self, int a1, int a2, int a3))
    {
        int textVars, textLineDataTop_system, n, setAndGetNameRegistTbl, n2, gaijiW;
        if (a1 < -1280 || a1 >= -1024)
            return 0;
        textVars = a1 + 1280;
        if (textVars == 255)
            return 0;
        if (textVars == 250)
            return 0;
        if (textVars == 249)
            return 0;
        if (textVars == 248)
            return 0;
        if (textVars == 247)
            return 0;
        if (textVars == 246)
            return 0;
        if (textVars == 245)
            return 0;
        if (textVars == 244)
            return 0;
        if (textVars == 243)
            return 0;
        if (textVars == 254)
            textVars = self->textVars[0];
        else if (textVars == 253)
            textVars = self->textVars[1];
        else if (textVars == 252)
            textVars = self->textVars[2];
        else if (textVars == 251)
            textVars = self->textVars[3];
        else if (textVars == 242)
            textVars = self->textVars[4];
        else if (textVars == 241)
            textVars = self->textVars[5];
        else if (textVars == 240)
            textVars = self->textVars[6];
        else if (textVars == 239)
            textVars = self->textVars[7];
        else if (textVars == 238)
            textVars = self->textVars[8];
        else if (textVars == 237)
            textVars = self->textVars[9];
        if (!self->systemText)
            return 0;
        textLineDataTop_system = ClsMes_GetTextLineDataTop_system(self, textVars);
        if (!textLineDataTop_system)
            return 0;
        for (;;)
        {
            n = int16_t(*Pointer<uint16_t>(textLineDataTop_system));
            textLineDataTop_system += 2;
            if (n >= -1286 && n < -1280)
            {
                setAndGetNameRegistTbl = SetAndGetNameRegistTbl(n + 1286);
                if (!setAndGetNameRegistTbl)
                    loopTurned();
                else
                {
                    n2 = int16_t(*Pointer<uint16_t>(setAndGetNameRegistTbl));
                    for (;;)
                    {
                        if (n2 == -256)
                            goto L1;
                        if (n2 == -255)
                            break;
                        loopTurned();
                        ClsMes_SetMesWinTbl(self, n2, 0, int16_t(*Pointer<uint16_t>(a2)), int16_t(*Pointer<uint16_t>(a3)));
                        *Pointer<uint32_t>(a2) += self->cellW;
                        setAndGetNameRegistTbl += 2;
                        n2 = int16_t(*Pointer<uint16_t>(setAndGetNameRegistTbl));
                    }
                    loopTurned();
                    continue;
                L1:
                    loopTurned();
                }
            }
            else if (n != -256)
            {
                if (n != -254)
                {
                    if (n == -255)
                        return 1;
                    if (n >= -768 && n < -610)
                    {
                        ClsMes_SetMesWinTbl(self, n, 0, int16_t(*Pointer<uint16_t>(a2)), int16_t(*Pointer<uint16_t>(a3)));
                        gaijiW = int16_t(ClsMes_GetGaijiW(self, n));
                        *Pointer<uint32_t>(a2) += gaijiW;
                        loopTurned();
                    }
                    else
                    {
                        ClsMes_SetMesWinTbl(self, n, 1, int16_t(*Pointer<uint16_t>(a2)), int16_t(*Pointer<uint16_t>(a3)));
                        *Pointer<uint32_t>(a2) += self->cellW;
                        loopTurned();
                    }
                }
                else
                {
                    ClsMes_SetMesWinTbl(self, n, 0, int16_t(*Pointer<uint16_t>(a2)), int16_t(*Pointer<uint16_t>(a3)));
                    if (int(self->extraH) < 0 && int(self->extraW) < 0)
                    {
                        *Pointer<uint32_t>(a2) += self->cellW;
                        loopTurned();
                    }
                    else
                    {
                        *Pointer<uint32_t>(a2) += self->extraW;
                        loopTurned();
                    }
                }
            }
            else
            {
                ClsMes_SetMesWinTbl(self, n, 1, int16_t(*Pointer<uint16_t>(a2)), int16_t(*Pointer<uint16_t>(a3)));
                *Pointer<uint32_t>(a2) = 0;
                *Pointer<uint32_t>(a3) += self->cellH;
                loopTurned();
            }
        }
    }

    // int ClsMes::MakeMesWinTbl_value(int, int *, int *): the same, for a value.
    DC_FUNCTION(0x14e930, "MakeMesWinTbl_value__6ClsMesFiPiPi", void, ClsMes_MakeMesWinTbl_value2, (Pointer<ClsMes> self, int a1, int a2, int a3))
    {
        Frame<0xe0> frame;
        if (!self->numberZero && !self->numbers[a1])
            return;
        if (self->numberSigned && int(self->numbers[a1]) > 0)
            at_105058(frame + 0x60, 0x299a68);
        else
            at_105058(frame + 0x60, 0x299a70);
        int at_1056802 = at_105680(frame + 0x60);
        int i = 0;
        for (;;)
        {
            if (i >= at_1056802)
                return;
            loopTurned();
            int n = -1;
            int n2 = int8_t(*Pointer<uint8_t>(i + (frame + 0) + 96));
            if (n2 == 43)
                n = -676;
            if (n2 == 45)
                n = -675;
            if (n2 == 49)
                n = -656;
            if (n2 == 50)
                n = -655;
            if (n2 == 51)
                n = -654;
            if (n2 == 52)
                n = -653;
            if (n2 == 53)
                n = -652;
            if (n2 == 54)
                n = -651;
            if (n2 == 55)
                n = -650;
            if (n2 == 56)
                n = -649;
            if (n2 == 57)
                n = -648;
            if (n2 == 48)
                n = -657;
            if (n != -1)
            {
                if (self->numberNarrow)
                {
                    ClsMes_SetMesWinTbl(self, n, 0, int16_t(*Pointer<uint16_t>(a2)), int16_t(*Pointer<uint16_t>(a3)));
                    int n3 = int(self->cellW) >> 2;
                    *Pointer<uint32_t>(a2) += (n3 << 1) + n3;
                }
                else
                {
                    ClsMes_SetMesWinTbl(self, n, 0, int16_t(*Pointer<uint16_t>(a2)), int16_t(*Pointer<uint16_t>(a3)));
                    *Pointer<uint32_t>(a2) += self->cellW;
                }
            }
            i++;
        }
    }

    // int ClsMes::MakeMesWinTbl_value(int *, int *): the same, for the current value.
    DC_FUNCTION(0x14e700, "MakeMesWinTbl_value__6ClsMesFPiPi", void, ClsMes_MakeMesWinTbl_value, (Pointer<ClsMes> self, int a1, int a2))
    {
        Frame<0xe0> frame;
        if (!self->numberZero && !self->number)
            return;
        if (self->numberSigned && int(self->number) > 0)
            at_105058(frame + 0x60, 0x299a68);
        else
            at_105058(frame + 0x60, 0x299a70);
        int at_1056802 = at_105680(frame + 0x60);
        int i = 0;
        for (;;)
        {
            if (i >= at_1056802)
                return;
            loopTurned();
            int n = -1;
            int n2 = int8_t(*Pointer<uint8_t>(i + (frame + 0) + 96));
            if (n2 == 43)
                n = -676;
            if (n2 == 45)
                n = -675;
            if (n2 == 49)
                n = -656;
            if (n2 == 50)
                n = -655;
            if (n2 == 51)
                n = -654;
            if (n2 == 52)
                n = -653;
            if (n2 == 53)
                n = -652;
            if (n2 == 54)
                n = -651;
            if (n2 == 55)
                n = -650;
            if (n2 == 56)
                n = -649;
            if (n2 == 57)
                n = -648;
            if (n2 == 48)
                n = -657;
            if (n != -1)
            {
                if (self->numberNarrow)
                {
                    ClsMes_SetMesWinTbl(self, n, 0, int16_t(*Pointer<uint16_t>(a1)), int16_t(*Pointer<uint16_t>(a2)));
                    int n3 = int(self->cellW) >> 2;
                    *Pointer<uint32_t>(a1) += (n3 << 1) + n3;
                }
                else
                {
                    ClsMes_SetMesWinTbl(self, n, 0, int16_t(*Pointer<uint16_t>(a1)), int16_t(*Pointer<uint16_t>(a2)));
                    *Pointer<uint32_t>(a1) += self->cellW;
                }
            }
            i++;
        }
    }

    // int ClsMes::NeedMesWinWH(int, int *): the width and height a message's window needs.
    DC_FUNCTION(0x14fd60, "NeedMesWinWH__6ClsMesFiPi", void, ClsMes_NeedMesWinWH, (Pointer<ClsMes> self, int a1, Pointer<MesWinSize> a2))
    {
        Frame<0x1b0> frame;
        if (!self->textBuf)
            return;
        int textLineDataTop = ClsMes_GetTextLineDataTop(self, a1);
        if (!textLineDataTop)
            return;
        int n = a2.address + 4;
        int n2 = a2.address + 8;
        int n3 = a2.address + 12;
        a2->columns = 0;
        a2->rows = 0;
        a2->widthPx = 0;
        a2->heightPx = 0;
        Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8) = 0;
        int i = 0;
        Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac) = 0;
        int i2 = 0;
        int i3 = 0;
        for (;;)
        {
            i3++;
            int n4 = int16_t(*Pointer<uint16_t>(textLineDataTop));
            textLineDataTop += 2;
            if (n4 == -253 || uint32_t(n4 + 256) < 2)
            {
                self->extraW = -1;
                self->extraH = -1;
            }
            if (n4 != -253)
            {
                if (n4 != -256)
                {
                    if (n4 != -254)
                    {
                        if (n4 == -255)
                            return;
                        if (n4 >= -512 && n4 < -256)
                            loopTurned();
                        else if (n4 >= -1024 && n4 < -768)
                            loopTurned();
                        else if (n4 >= -2560 && n4 < -2304)
                            loopTurned();
                        else if (n4 >= -2304 && n4 < -2048)
                        {
                            self->extraH = (n4 + 2304) << 2;
                            self->extraW = ClsMes_CalcSpaceW(self, self->extraH, self->cellW, textLineDataTop - 2);
                            loopTurned();
                        }
                        else if (n4 >= -2048 && n4 < -1792)
                        {
                            self->extraW = n4 + 2048;
                            loopTurned();
                        }
                        else if (n4 >= -1792 && n4 < -1536)
                        {
                            Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8)++;
                            int lineChars = Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8);
                            if (int(a2->columns) < lineChars)
                                a2->columns = lineChars;
                            Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac) += n4 + 1792;
                            int lineWidth = Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac);
                            if (int(Member(MesWinSize, widthPx, uint32_t(n2))) >= lineWidth)
                                loopTurned();
                            else
                            {
                                Member(MesWinSize, widthPx, uint32_t(n2)) = lineWidth;
                                loopTurned();
                            }
                        }
                        else if (n4 == -1025)
                        {
                            if (!self->numberZero && !self->number)
                                loopTurned();
                            else
                            {
                                if (self->numberSigned && int(self->number) > 0)
                                    at_105058(frame + 0xa0, 0x299a68);
                                else
                                    at_105058(frame + 0xa0, 0x299a70);
                                if (self->numberNarrow)
                                {
                                    int n5 = at_105680(frame + 0xa0) - 1;
                                    int n6 = int(self->cellW) >> 2;
                                    NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n2, (n6 << 1) + n6, n5);
                                    loopTurned();
                                }
                                else
                                {
                                    int n7 = at_105680(frame + 0xa0) - 1;
                                    NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n2, self->cellW, n7);
                                    loopTurned();
                                }
                            }
                        }
                        else if (n4 >= -1037 && n4 < -1029)
                        {
                            if (!self->numberZero && !self->numbers[-1030 - n4])
                                loopTurned();
                            else
                            {
                                if (self->numberSigned && int(self->numbers[-1030 - n4]) > 0)
                                    at_105058(frame + 0x120, 0x299a68);
                                else
                                    at_105058(frame + 0x120, 0x299a70);
                                if (self->numberNarrow)
                                {
                                    int n8 = at_105680(frame + 0x120) - 1;
                                    int n9 = int(self->cellW) >> 2;
                                    NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n2, (n9 << 1) + n9, n8);
                                    loopTurned();
                                }
                                else
                                {
                                    int n10 = at_105680(frame + 0x120) - 1;
                                    NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n2, self->cellW, n10);
                                    loopTurned();
                                }
                            }
                        }
                        else if (uint32_t(n4 + 1029) >= 4 && uint32_t(n4 + 1041) >= 4)
                        {
                            if (n4 >= -1286 && n4 < -1280)
                            {
                                int nameLen = ClsMes_GetNameLen(self, n4 + 1286);
                                NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n2, self->cellW, nameLen);
                                loopTurned();
                            }
                            else if (n4 >= -768 && n4 < -611)
                            {
                                Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8) += *Pointer<uint32_t>((n4 << 5) + 0x2589ec);
                                int gaijiW = int16_t(ClsMes_GetGaijiW(self, n4));
                                Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac) += gaijiW;
                                int lineChars2 = Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8);
                                if (int(a2->columns) < lineChars2)
                                    a2->columns = lineChars2;
                                int lineWidth2 = Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac);
                                if (int(Member(MesWinSize, widthPx, uint32_t(n2))) >= lineWidth2)
                                    loopTurned();
                                else
                                {
                                    Member(MesWinSize, widthPx, uint32_t(n2)) = lineWidth2;
                                    loopTurned();
                                }
                            }
                            else
                            {
                                NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n2, self->cellW, 1);
                                loopTurned();
                            }
                        }
                        else
                        {
                            int mesLen_system = ClsMes_GetMesLen_system(self, n4);
                            NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n2, self->cellW, mesLen_system);
                            loopTurned();
                        }
                    }
                    else
                    {
                        Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8)++;
                        int lineChars3 = Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8);
                        if (int(a2->columns) < lineChars3)
                            a2->columns = lineChars3;
                        if (int(self->extraH) < 0 && int(self->extraW) < 0)
                            Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac) += self->cellW;
                        else
                            Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac) += self->extraW;
                        int lineWidth3 = Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac);
                        if (int(Member(MesWinSize, widthPx, uint32_t(n2))) >= lineWidth3)
                            loopTurned();
                        else
                        {
                            Member(MesWinSize, widthPx, uint32_t(n2)) = lineWidth3;
                            loopTurned();
                        }
                    }
                }
                else
                {
                    Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8) = 0;
                    i++;
                    if (int(Member(MesWinSize, rows, uint32_t(n))) < i)
                        Member(MesWinSize, rows, uint32_t(n)) = i;
                    Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac) = 0;
                    i2 += int(self->cellH);
                    if (int(Member(MesWinSize, heightPx, uint32_t(n3))) >= i2)
                        loopTurned();
                    else
                    {
                        Member(MesWinSize, heightPx, uint32_t(n3)) = i2;
                        loopTurned();
                    }
                }
            }
            else
            {
                Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8) = 0;
                i = 0;
                Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac) = 0;
                i2 = 0;
                loopTurned();
            }
        }
    }

    // int ClsMes::MakeMesWin(int): a message's window made (its size, its page).
    DC_FUNCTION(0x150550, "MakeMesWin__6ClsMesFi", int, ClsMes_MakeMesWin, (Pointer<ClsMes> self, int a1))
    {
        if (self->mesId == a1)
        {
            if (!self->autoPage)
            {
                self->fade = Float(1.0f).bits;
                self->fadeIn = 1;
                ClsMes_GoNextPage(self);
            }
            return 0;
        }
        self->balloonShape = 0;
        self->entriesDone = 0;
        self->pageStart = 0;
        self->pageLast = 0;
        self->shownChars = 0;
        ClsMes_MakeMesTexture(self, a1);
        int balloonShape = self->balloonShape;
        if (!balloonShape)
            MakeRandTbl(0.0f, 4.0f);
        else if (balloonShape == 1)
            MakeRandTbl(2.0f, 6.0f);
        else if (balloonShape == 4)
        {
            MakeRandTbl(asFloat(*Pointer<uint32_t>(0x2a1950)), asFloat(*Pointer<uint32_t>(0x2a1954)));
            MakeRandTbl2(asFloat(*Pointer<uint32_t>(2759000)), asFloat(*Pointer<uint32_t>(0x2a195c)));
        }
        return 0;
    }

    // int ClsMes::GoNextPage(): the next page of the message.
    DC_FUNCTION(0x14e170, "GoNextPage__6ClsMesFv", void, ClsMes_GoNextPage, (Pointer<ClsMes> self))
    {
        if (!self->pageEnd)
            return;
        self->pageEnd = 0;
        ClsMes_MyTextureMake_InitAll(self);
        self->pageFrames = 0;
        self->pageStart = self->pageLast;
    }

    // int ClsMes::GetTextLineDataTop(int): where a message's text line starts.
    DC_FUNCTION(0x14f4b0, "GetTextLineDataTop__6ClsMesFi", int, ClsMes_GetTextLineDataTop, (Pointer<ClsMes> self, int a1))
    {
        int textBuf = self->textBuf;
        int n = int16_t(*Pointer<uint16_t>(textBuf));
        int n2 = textBuf + 2;
        int i = 0;
        for (;;)
        {
            if (i >= n)
                return 0;
            loopTurned();
            int n3 = (i << 2) + n2;
            if (a1 == int16_t(*Pointer<uint16_t>(n3 + 2)))
                return n2 + (n << 1) + (int16_t(*Pointer<uint16_t>(n3 + 4)) << 1);
            i++;
        }
    }

    // int ClsMes::GetTextLineDataTop_system(int): the same, in the system text.
    DC_FUNCTION(0x14f520, "GetTextLineDataTop_system__6ClsMesFi", int, ClsMes_GetTextLineDataTop_system, (Pointer<ClsMes> self, int a1))
    {
        int systemText = self->systemText;
        int n = int16_t(*Pointer<uint16_t>(systemText));
        int n2 = systemText + 2;
        int i = 0;
        for (;;)
        {
            if (i >= n)
                return 0;
            loopTurned();
            int n3 = (i << 2) + n2;
            if (a1 == int16_t(*Pointer<uint16_t>(n3 + 2)))
                return n2 + (n << 1) + (int16_t(*Pointer<uint16_t>(n3 + 4)) << 1);
            i++;
        }
    }

    // int ClsMes::GetMesLen_system(int): a system text line's length.
    DC_FUNCTION(0x14eff0, "GetMesLen_system__6ClsMesFi", int, ClsMes_GetMesLen_system, (Pointer<ClsMes> self, int a1))
    {
        Frame<0x50> frame;
        if (a1 < -1280 || a1 >= -1024)
            return -1;
        int textVars = a1 + 1280;
        if (textVars == 255)
            return -1;
        if (textVars == 250)
            return -1;
        if (textVars == 249)
            return -1;
        if (textVars == 248)
            return -1;
        if (textVars == 247)
            return -1;
        if (textVars == 246)
            return -1;
        if (textVars == 245)
            return -1;
        if (textVars == 244)
            return -1;
        if (textVars == 243)
            return -1;
        if (textVars == 254)
            textVars = self->textVars[0];
        else if (textVars == 253)
            textVars = self->textVars[1];
        else if (textVars == 252)
            textVars = self->textVars[2];
        else if (textVars == 251)
            textVars = self->textVars[3];
        else if (textVars == 242)
            textVars = self->textVars[4];
        else if (textVars == 241)
            textVars = self->textVars[5];
        else if (textVars == 240)
            textVars = self->textVars[6];
        else if (textVars == 239)
            textVars = self->textVars[7];
        else if (textVars == 238)
            textVars = self->textVars[8];
        else if (textVars == 237)
            textVars = self->textVars[9];
        if (!self->systemText)
            return -1;
        int textLineDataTop_system = ClsMes_GetTextLineDataTop_system(self, textVars);
        if (!textLineDataTop_system)
            return -1;
        *Pointer<uint64_t>(frame + 0x48) = *Pointer<uint64_t>(0x2a1ec0);
        int i = 0;
        for (;;)
        {
            int n = int16_t(*Pointer<uint16_t>(textLineDataTop_system));
            textLineDataTop_system += 2;
            if (n >= -1286 && n < -1280)
            {
                int nameLen = ClsMes_GetNameLen(self, n + 1286);
                Pointer<GetMesLenSystemFrame> getMesLenSystemFrame((i << 2) + (frame + 0));
                getMesLenSystemFrame->lineLens[0] += nameLen;
                loopTurned();
            }
            else
            {
                if (n == -255)
                    break;
                if (n != -256)
                {
                    Pointer<GetMesLenSystemFrame> getMesLenSystemFrame2((i << 2) + (frame + 0));
                    getMesLenSystemFrame2->lineLens[0]++;
                    loopTurned();
                }
                else
                {
                    i++;
                    loopTurned();
                }
            }
        }
        int lineLens = Member(GetMesLenSystemFrame, lineLens[0], frame + 0x48);
        int lineLens2 = Member(GetMesLenSystemFrame, lineLens[1], frame + 0x4c);
        if (lineLens2 < lineLens)
            return lineLens;
        return lineLens2;
    }

    // int ClsMes::GetMesWidth_system(int): a system text line's width.
    DC_FUNCTION(0x14f320, "GetMesWidth_system__6ClsMesFi", int, ClsMes_GetMesWidth_system, (Pointer<ClsMes> self, int a1))
    {
        Frame<0x50> frame;
        if (!self->systemText)
            return -1;
        int textLineDataTop_system = ClsMes_GetTextLineDataTop_system(self, a1);
        if (!textLineDataTop_system)
            return -1;
        *Pointer<uint64_t>(frame + 0x48) = *Pointer<uint64_t>(0x2a1ec8);
        int i = 0;
        for (;;)
        {
            int n = int16_t(*Pointer<uint16_t>(textLineDataTop_system));
            textLineDataTop_system += 2;
            if (n >= -1286 && n < -1280)
            {
                int nameWidth = ClsMes_GetNameWidth(self, n + 1286);
                Pointer<GetMesWidthSystemFrame> getMesWidthSystemFrame((i << 2) + (frame + 0));
                getMesWidthSystemFrame->lineWidths[0] += nameWidth;
                loopTurned();
            }
            else
            {
                if (n == -255)
                    break;
                if (n != -256)
                {
                    if (n >= -768 && n < -610)
                    {
                        int gaijiW = int16_t(ClsMes_GetGaijiW(self, n));
                        Pointer<GetMesWidthSystemFrame> getMesWidthSystemFrame2((i << 2) + (frame + 0));
                        getMesWidthSystemFrame2->lineWidths[0] += gaijiW;
                        loopTurned();
                    }
                    else
                    {
                        Pointer<GetMesWidthSystemFrame> getMesWidthSystemFrame3((i << 2) + (frame + 0));
                        getMesWidthSystemFrame3->lineWidths[0] += self->cellW;
                        loopTurned();
                    }
                }
                else
                {
                    i++;
                    loopTurned();
                }
            }
        }
        int lineWidths = Member(GetMesWidthSystemFrame, lineWidths[0], frame + 0x48);
        int lineWidths2 = Member(GetMesWidthSystemFrame, lineWidths[1], frame + 0x4c);
        if (lineWidths2 < lineWidths)
            return lineWidths;
        return lineWidths2;
    }

    // int ClsMes::GetGaijiW(int): a special glyph's (gaiji's) width.
    DC_FUNCTION(0x14cb30, "GetGaijiW__6ClsMesFi", int, ClsMes_GetGaijiW, (Pointer<ClsMes> self, int a1))
    {
        if (a1 < -768 || a1 >= -611)
            return int16_t(uint16_t(self->cellW));
        if (self->shiftPunct)
        {
            if (a1 == -701)
                return 5;
            if (a1 == -698)
                return 5;
            if (a1 == -683)
                return 5;
        }
        return int16_t(uint16_t(self->cellW)) * int16_t(*Pointer<uint16_t>((a1 << 5) + 0x2589ec));
    }

    // void ClsMes::MyTextureMake_InitAll(): the text textures' state cleared.
    DC_FUNCTION(0x14e130, "MyTextureMake_InitAll__6ClsMesFv", void, ClsMes_MyTextureMake_InitAll, (Pointer<ClsMes> self))
    {
        int glyphBuf = self->glyphBuf;
        if (!glyphBuf)
            return;
        at_103568(glyphBuf, 0, 256);
    }

    // int ClsMes::MyTextureMake_sub(): a line of the text texture made.
    DC_FUNCTION(0x14e1c0, "MyTextureMake_sub__6ClsMesFv", int, ClsMes_MyTextureMake_sub, (Pointer<ClsMes> self))
    {
        int entriesDone = self->entriesDone;
        self->entriesDone = entriesDone + 1;
        int n = entriesDone << 3;
        int code = int16_t(Pointer<MesWinEntry>(n + self.address + 196)->code);
        if (code == -254)
        {
            self->shownChars = (asFloat(self->shownChars) + 1.0f).bits;
            return 0;
        }
        if (code == -255)
        {
            self->shownChars = (asFloat(self->shownChars) + 1.0f).bits;
            return 2;
        }
        if (code == -253)
        {
            self->pageEnd = 1;
            if (self->autoPage && int(self->pageFrames) >= int(self->pageAutoFrames))
            {
                ClsMes_GoNextPage(self);
                self->pageAutoFrames = 0;
            }
            self->pageLast = entriesDone;
            return 1;
        }
        if (code == -256)
        {
            self->shownChars = (asFloat(self->shownChars) + 1.0f).bits;
            return 0;
        }
        if ((code < -1792 || code >= -1536) && (code < -2048 || code >= -1792) && (code < -2304 || code >= -2048))
        {
            self->waitFrames = Member(MesWinEntry, wait, uint32_t(n + self.address + 203));
            return 0;
        }
        self->shownChars = (asFloat(self->shownChars) + 1.0f).bits;
        return 0;
    }

    // int ClsMes::MyTextureMake(): the text textures made.
    DC_FUNCTION(0x14e380, "MyTextureMake__6ClsMesFv", void, ClsMes_MyTextureMake, (Pointer<ClsMes> self))
    {
        if (self->pageEnd)
        {
            if (!self->autoPage)
                return;
            if (int(self->pageFrames) < int(self->pageAutoFrames))
                return;
            ClsMes_GoNextPage(self);
            self->pageAutoFrames = 0;
            return;
        }
        int waitFrames = self->waitFrames;
        if (waitFrames > 0)
            self->waitFrames = waitFrames - 1;
        else
        {
            Float textSpeed = asFloat(self->textSpeed);
            if (textSpeed > 0.0f)
                self->shownChars = (asFloat(self->shownChars) + textSpeed).bits;
        }
        if (0.0f == asFloat(self->textSpeedNormal) && int(self->entriesDone) >= int(self->lineCount))
            return;
        Float f = Float(int(self->lineCount));
        if (asFloat(self->shownChars) > f)
            self->shownChars = f.bits;
        for (;;)
        {
            if (0.0f == asFloat(self->textSpeed))
                loopTurned();
            else
            {
                if (asFloat(self->shownChars) - Float(int(self->entriesDone)) < 1.0f)
                    return;
                loopTurned();
            }
            if (uint32_t(ClsMes_MyTextureMake_sub(self) - 1) < 2)
                break;
            int entriesDone = self->entriesDone;
            int lineCount = self->lineCount;
            if (entriesDone >= lineCount)
            {
                self->textSpeed = self->textSpeedNormal;
                self->shownChars = Float(int(self->entriesDone)).bits;
                return;
            }
            if (0.0f == asFloat(self->textSpeedNormal) && entriesDone >= lineCount)
                return;
        }
        if (0.0f != asFloat(self->textSpeed))
            return;
        self->textSpeed = self->textSpeedNormal;
        self->shownChars = Float(int(self->entriesDone)).bits;
    }

    // int ClsMes::MakeMesTexture(int): a message's texture made.
    DC_FUNCTION(0x150650, "MakeMesTexture__6ClsMesFi", int, ClsMes_MakeMesTexture, (Pointer<ClsMes> self, int a1))
    {
        Frame<0x40> frame;
        self->mesId = a1;
        if (self->balloon)
        {
            self->fade = 0;
            self->fadeIn = 1;
        }
        self->pageEnd = 0;
        self->pageFrames = 0;
        ClsMes_MyTextureMake_InitAll(self);
        ClsMes_NeedMesWinWH(self, a1, frame + 0x30);
        int n = frame + 0x34;
        Member(MesWinSize, rows, uint32_t(n))++;
        int n2 = frame + 0x3c;
        Member(MesWinSize, heightPx, uint32_t(n2)) += self->cellH;
        self->cols = Pointer<MesWinSize>(frame + 0x30)->columns;
        self->rows = Member(MesWinSize, rows, uint32_t(n));
        self->textWidthPx = Member(MesWinSize, widthPx, frame + 0x38);
        self->textHeightPx = Member(MesWinSize, heightPx, uint32_t(n2));
        int cols = self->cols;
        if (cols < 4)
        {
            int cellW = self->cellW;
            self->frameWidth = ((cellW << 3) - cellW) << 1;
        }
        else
        {
            int fptosi2 = fptosi(5.0f + (5.0f + Float(cols)));
            self->frameWidth = self->cellW * fptosi2;
        }
        int fptosi3 = fptosi(1.5f + (1.5f + Float(int(self->rows))));
        self->frameHeight = self->cellH * fptosi3;
        int fptosi4 = fptosi(5.0f * Float(int(self->cellW)));
        self->frameX = self->x - fptosi4;
        int fptosi5 = fptosi(1.5f * Float(int(self->cellH)));
        self->frameY = self->y - fptosi5;
        int makeMesWinTbl = ClsMes_MakeMesWinTbl(self, a1);
        if (!makeMesWinTbl)
            return makeMesWinTbl;
        self->lineCount = self->winTblCount;
        return makeMesWinTbl;
    }

    // int ClsMes::SetMesFukidashi(int): the speech balloon set.
    DC_FUNCTION(0x14dbb0, "SetMesFukidashi__6ClsMesFi", void, ClsMes_SetMesFukidashi, (Pointer<ClsMes> self, int a1))
    {
        if (a1 == 1)
        {
            self->balloon = 0;
            self->endCursor = 0;
            return;
        }
        if (a1 == 2)
        {
            self->cellW = 11;
            self->cellH = 20;
            self->balloon = 0;
            self->fitToText = 0;
            self->clutNow = Color2Clut(0x80bfbfbf) & 255;
            self->clutDefault = self->clutNow;
            self->endCursor = 1;
            self->frameStyle = 4;
            self->word16D0 = 1;
            return;
        }
        if (a1 == 3)
        {
            self->cellW = 11;
            self->cellH = 20;
            self->balloon = 0;
            self->fitToText = 1;
            self->clutNow = Color2Clut(0x80bfbfbf) & 255;
            self->clutDefault = self->clutNow;
            self->endCursor = 0;
            self->frameStyle = 2;
            self->word16D0 = 0;
            return;
        }
        if (a1 == 4)
        {
            self->cellW = 13;
            self->cellH = 20;
            self->balloon = 0;
            self->fitToText = 0;
            self->clutNow = Color2Clut(0x80bfbfbf) & 255;
            self->clutDefault = self->clutNow;
            self->endCursor = 1;
            self->frameStyle = 3;
            self->word16D0 = 1;
            return;
        }
        if (a1 != 5)
        {
            self->cellW = 11;
            self->cellH = 20;
            self->balloon = 1;
            self->fitToText = 0;
            self->clutNow = 1;
            self->clutDefault = self->clutNow;
            self->endCursor = 1;
            self->frameStyle = 0;
            self->word16D0 = 1;
            return;
        }
        self->cellW = 13;
        self->cellH = 20;
        self->balloon = 0;
        self->fitToText = 0;
        self->clutNow = 1;
        self->clutDefault = self->clutNow;
        self->endCursor = 1;
        self->frameStyle = 2;
        self->word16D0 = 1;
    }

    // int ClsMes::Step(): the window's frame (its text shown on, its wait).
    DC_FUNCTION(0x14dd90, "Step__6ClsMesFv", void, ClsMes_Step, (Pointer<ClsMes> self))
    {
        Frame<0x70> frame;
        if (!self->balloon)
        {
            self->fade = Float(1.0f).bits;
            return;
        }
        if (self->fadeIn)
        {
            Float fade = asFloat(self->fade);
            if (fade < 1.0f)
                self->fade = (fade + asFloat(self->fadeStep)).bits;
            if (1.0f < asFloat(self->fade))
                self->fade = Float(1.0f).bits;
        }
        else
        {
            Float fade2 = asFloat(self->fade);
            if (0.0f < fade2)
                self->fade = (fade2 - asFloat(self->fadeStep)).bits;
            if (asFloat(self->fade) < 0.0f)
                self->fade = 0;
        }
        if (!self->tailOn)
            return;
        Member(ClsMesStepFrame, tailBase[0], frame + 0x48) = Float(int(self->tailBaseX)).bits;
        Member(ClsMesStepFrame, tailBase[1], frame + 0x4c) = Float(int(self->tailBaseY)).bits;
        uint64_t fptodp2 = fptodp(Float(int(self->tailTargetX - self->tailBaseX)));
        Float dptofp2 = dptofp(atan2(fptodp2, fptodp(Float(int(self->tailTargetY - self->tailBaseY)))));
        Member(ClsMesStepFrame, corner[0], frame + 0x50) = Float(int(self->tailBaseX - self->tailHalfWidth)).bits;
        Member(ClsMesStepFrame, corner[1], frame + 0x54) = Float(int(self->tailBaseY)).bits;
        RollPos(frame + 0x48, frame + 0x50, dptofp2, frame + 0x58);
        self->tailCorner0X = fptosi(asFloat(Member(ClsMesStepFrame, cornerTurned[0], frame + 0x58)));
        self->tailCorner0Y = fptosi(asFloat(Member(ClsMesStepFrame, cornerTurned[1], frame + 0x5c)));
        Member(ClsMesStepFrame, corner2[0], frame + 0x60) = Float(int(self->tailBaseX + self->tailHalfWidth)).bits;
        Member(ClsMesStepFrame, corner2[1], frame + 0x64) = Float(int(self->tailBaseY)).bits;
        RollPos(frame + 0x48, frame + 0x60, dptofp2, frame + 0x68);
        self->tailCorner1X = fptosi(asFloat(Pointer<FVector>(frame + 0x68)->x));
        self->tailCorner1Y = fptosi(asFloat(Member(FVector, y, frame + 0x6c)));
        Float f = Float(int(self->tailTargetX - self->tailBaseX));
        Float f2 = Float(int(self->tailTargetY - self->tailBaseY));
        Float dptofp3 = dptofp(sqrt(fptodp(f * f + f2 * f2)));
        Float f3 = Float(int(self->tailLength));
        int fptosi2 = fptosi(f3 * f / dptofp3);
        self->tailTipX = fptosi2 + self->tailBaseX;
        int fptosi3 = fptosi(f3 * f2 / dptofp3);
        self->tailTipY = fptosi3 + self->tailBaseY;
    }

    // int ClsMes::DrawGaijiFont(CTexture *, int, const CRect<int> &, const CRect<int> &, int, int): a special glyph's
    // sprite.
    DC_FUNCTION(0x152ee0, "DrawGaijiFont__6ClsMesFP8CTextureiRC8CRect<i>RC8CRect<i>ii", int, ClsMes_DrawGaijiFont, (Pointer<ClsMes> self, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xa0> frame;
        int n = a2 << 3;
        int n2 = n + self.address;
        Pointer<MesWinEntry> mesWinEntry(n2 + 196);
        int code = int16_t(Pointer<MesWinEntry>(n2 + 196)->code);
        if (code >= -768 && code < -735)
        {
            int alpha = self->alpha;
            int n3 = alpha < 128;
            if (!n3)
                alpha = 128;
            set2DSprite_Core(0, a1, a4, a3, 128, 128, 128, alpha & 255);
            return n3;
        }
        int colour = Member(MesWinEntry, colour, uint32_t(n + self.address + 202));
        int n4 = *Pointer<uint32_t>((colour << 2) + 0x253d90);
        int n5;
        int n6;
        int n7;
        if (n4 != 0x80bf3fbf)
        {
            if (n4 != 0x808f8f8f)
            {
                if (n4 != 0x8066cee7)
                {
                    if (n4 != 0xff304045)
                    {
                        if (n4 != 0x8040bd40)
                        {
                            if (n4 != 0x80bdbd40)
                            {
                                if (n4 != 0x8040bdbd)
                                {
                                    if (n4 != 0x80304045)
                                    {
                                        if (n4 != 0x80bfbfbf)
                                        {
                                            n5 = 40;
                                            n6 = 40;
                                            n7 = 32;
                                        }
                                        else
                                        {
                                            n5 = 95;
                                            n6 = 95;
                                            n7 = 95;
                                        }
                                    }
                                    else
                                    {
                                        n5 = 34;
                                        n6 = 32;
                                        n7 = 24;
                                    }
                                }
                                else
                                {
                                    n5 = 94;
                                    n6 = 94;
                                    n7 = 32;
                                }
                            }
                            else
                            {
                                n5 = 32;
                                n6 = 94;
                                n7 = 94;
                            }
                        }
                        else
                        {
                            n5 = 32;
                            n6 = 94;
                            n7 = 32;
                        }
                    }
                    else
                    {
                        n5 = 34;
                        n6 = 32;
                        n7 = 24;
                    }
                }
                else
                {
                    n5 = 115;
                    n6 = 103;
                    n7 = 51;
                }
            }
            else
            {
                n5 = 71;
                n6 = 71;
                n7 = 71;
            }
        }
        else
        {
            n5 = 95;
            n6 = 31;
            n7 = 95;
        }
        if ((colour & 255) == 255)
        {
            if (a6)
            {
                n7 = 34;
                n6 = 34;
                n5 = 127;
            }
            else
            {
                n7 = 17;
                n6 = 17;
                n5 = 64;
            }
        }
        if (a5 == 1)
        {
            n5 = (n5 << 1) & 255;
            n6 = (n6 << 1) & 255;
            n7 = (n7 << 1) & 255;
        }
        int alpha2 = self->alpha;
        int n8 = alpha2 < 128;
        if (!n8)
            alpha2 = 128;
        set2DSprite_Core(0, a1, a4, a3, n5, n6, n7, alpha2 & 255);
        int n9 = int16_t(mesWinEntry->code) + 644;
        if (uint32_t(n9) >= 33)
            return n8;
        jumpTable();
        int i;
        int n10;
        switch (n9)
        {
        case 0:
        case 4:
        case 5:
        case 10:
        case 15:
        case 19:
        case 24:
        case 28:
            i = 226;
            n10 = 180;
            break;
        case 1:
        case 11:
            i = 170;
            n10 = 200;
            break;
        case 2:
        case 6:
        case 31:
            return n8;
        case 7:
        case 12:
        case 16:
        case 21:
        case 25:
            i = 240;
            n10 = 180;
            break;
        case 9:
        case 14:
        case 18:
        case 23:
        case 27:
            i = 156;
            n10 = 200;
            break;
        case 20:
            i = 142;
            n10 = 200;
            break;
        default:
            i = 128;
            n10 = 200;
            break;
        }
        int glyphWidthMode = self->glyphWidthMode;
        if (glyphWidthMode != 1)
        {
            if (glyphWidthMode == 2)
                i += 128;
            else if (int(self->cellW) < 11)
                i += 128;
        }
        int alpha3 = self->alpha;
        if (alpha3 >= 128)
            alpha3 = 128;
        Pointer<IntRect>(frame + 0x90)->x = i;
        Member(IntRect, y, frame + 0x94) = n10;
        Member(IntRect, w, frame + 0x98) = 14;
        Member(IntRect, h, frame + 0x9c) = 20;
        set2DSprite_Core(0, a1, a4, frame + 0x90, n5, n6, n7, alpha3 & 255);
        return 20;
    }

    // int ClsMes::Myset2DSprite_Fuchi(sceVif1Packet *, CTexture *, ...): a sprite of the window's frame, into the
    // packet.
    DC_ROUTINE(0x150810, "Myset2DSprite_Fuchi__6ClsMesFP13sceVif1PacketP8CTextureiiiiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x150910: goto L150910;
        case 0x150990: goto L150990;
        case 0x150a58: goto L150a58;
        case 0x1509a4: goto L1509a4;
        case 0x150b00: goto L150b00;
        case 0x150b78: goto L150b78;
        default: break;
        }
        call.open(0x140, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[10];
        r[23] = r[11];
        r[4].ud[0] = sx(DC_FIELD(ClsMes, frameStyle, call.ram, r[4].uw[0]));
        r[3].ud[0] = 4;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 3;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 1;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        goto L150b78;
                    }
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[22].uw[0]));
                    r[1].ud[0] = sd(r[3].ud[0]) < 64 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                    }
                    else
                    {
                        r[3].ud[0] = 0x40;
                    }
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[23].uw[0];
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0x140);
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0x148);
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = DC_MEMBER(StackArgWords, arg11, call.ram, call.sp() + 0x150);
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[19].uw[0] + 0x1;
                    r[2].ud[0] = sx(r[18].uw[0] + 0x1);
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[2].uw[0];
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[17].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[16].uw[0];
                    r[11].ud[0] = r[3].ud[0] & 0xff;
                    r[4] = r[21];
                    r[5] = r[20];
                    r[6].ud[0] = sx(call.sp() + 0xa0);
                    r[7].ud[0] = sx(call.sp() + 0xb0);
                    r[8].ud[0] = 0xff;
                    r[9] = r[8];
                    r[10] = r[8];
                    if (call.callGuest(8, 0x14c3c0, 0x150910)) // set2DSprite_Core
                        return;
                L150910:
                    goto L150b78;
                }
                r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[22].uw[0]));
                r[1].ud[0] = sd(r[3].ud[0]) < 64 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                }
                else
                {
                    r[3].ud[0] = 0x40;
                }
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[23].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0x140);
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0x148);
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = DC_MEMBER(StackArgWords, arg11, call.ram, call.sp() + 0x150);
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[19].uw[0] + 0x1;
                r[2].ud[0] = sx(r[18].uw[0] + 0x1);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[17].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[16].uw[0];
                r[11].ud[0] = r[3].ud[0] & 0xff;
                r[4] = r[21];
                r[5] = r[20];
                r[6].ud[0] = sx(call.sp() + 0xc0);
                r[7].ud[0] = sx(call.sp() + 0xd0);
                r[8] = {};
                r[9] = {};
                r[10] = {};
                if (call.callGuest(8, 0x14c3c0, 0x150990)) // set2DSprite_Core
                    return;
            L150990:
                goto L150b78;
            }
            r[30] = {};
            goto L150a5c;
            for (;;)
            {
            L1509a4:
                r[2].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[22].uw[0]));
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0) r[2].ud[0] = r[4].ud[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = r[23].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0x140);
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0x148);
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = DC_MEMBER(StackArgWords, arg11, call.ram, call.sp() + 0x150);
                r[4].ud[0] = 0x250000;
                r[4].ud[0] = sx(0x253f24u + r[3].uw[0]);
                r[5].ud[0] = sx(r[18].uw[0] + DC_MEMBER(MesFuchiPass, dy, call.ram, r[4].uw[0]));
                r[4].ud[0] = 0x250000;
                r[4].ud[0] = sx(0x253f20u + r[3].uw[0]);
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[19].uw[0] + DC_MEMBER(MesFuchiPass, dx, call.ram, r[4].uw[0]);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[5].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[17].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[16].uw[0];
                r[4].ud[0] = 0x250000;
                r[4].ud[0] = sx(0x253f28u + r[3].uw[0]);
                r[8].ud[0] = DC_MEMBER(MesFuchiPass, red, call.ram, r[4].uw[0]);
                r[4].ud[0] = 0x250000;
                r[4].ud[0] = sx(0x253f2cu + r[3].uw[0]);
                r[9].ud[0] = DC_MEMBER(MesFuchiPass, green, call.ram, r[4].uw[0]);
                r[4].ud[0] = 0x250000;
                r[3].ud[0] = sx(0x253f30u + r[3].uw[0]);
                r[10].ud[0] = DC_MEMBER(MesFuchiPass, blue, call.ram, r[3].uw[0]);
                r[11].ud[0] = r[2].ud[0] & 0xff;
                r[4] = r[21];
                r[5] = r[20];
                r[6].ud[0] = sx(call.sp() + 0xe0);
                r[7].ud[0] = sx(call.sp() + 0xf0);
                if (call.callGuest(8, 0x14c3c0, 0x150a58)) // set2DSprite_Core
                    return;
            L150a58:
                r[30].ud[0] = sx(r[30].uw[0] + 0x1);
            L150a5c:
                r[3].ud[0] = sx(((r[30].uw[0] << 1) + r[30].uw[0]) << 3);
                r[4].ud[0] = 0x250000;
                r[4].ud[0] = sx(0x253f34u + r[3].uw[0]);
                r[4].ud[0] = sx(DC_MEMBER(MesFuchiPass, more, call.ram, r[4].uw[0]));
                if (sd(r[4].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x1509a4))
                    return;
            }
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[22].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
            }
            else
            {
                r[3].ud[0] = 0x80;
            }
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[23].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0x140);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0x148);
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = DC_MEMBER(StackArgWords, arg11, call.ram, call.sp() + 0x150);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = r[19].uw[0] + 0x1;
            r[2].ud[0] = sx(r[18].uw[0] + 0x1);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[17].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[16].uw[0];
            r[11].ud[0] = r[3].ud[0] & 0xff;
            r[4] = r[21];
            r[5] = r[20];
            r[6].ud[0] = sx(call.sp() + 0x100);
            r[7].ud[0] = sx(call.sp() + 0x110);
            r[8].ud[0] = 0x40;
            r[9] = r[8];
            r[10] = r[8];
            if (call.callGuest(8, 0x14c3c0, 0x150b00)) // set2DSprite_Core
                return;
        L150b00:
            r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[22].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
            }
            else
            {
                r[3].ud[0] = 0x80;
            }
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[23].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0x140);
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0x148);
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = DC_MEMBER(StackArgWords, arg11, call.ram, call.sp() + 0x150);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = r[19].uw[0] + 0x2;
            r[2].ud[0] = sx(r[18].uw[0] + 0x2);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[17].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[16].uw[0];
            r[11].ud[0] = r[3].ud[0] & 0xff;
            r[4] = r[21];
            r[5] = r[20];
            r[6].ud[0] = sx(call.sp() + 0x120);
            r[7].ud[0] = sx(call.sp() + 0x130);
            r[8] = {};
            r[9] = {};
            r[10] = {};
            if (call.callGuest(8, 0x14c3c0, 0x150b78)) // set2DSprite_Core
                return;
        }
    L150b78:
        call.close(0x140, saves);
    }
    DC_RESUMES(0x150810, 0x150910, 0x150990, 0x150a58, 0x1509a4, 0x150b00, 0x150b78);

    // ClsMes::ClsMes(): a message window set up (its allocator, its tables cleared).
    DC_FUNCTION(0x14d7c0, "__ct__6ClsMesFv", int, ClsMes_construct, (Pointer<ClsMes> self))
    {
        self->x = 100;
        self->y = 50;
        self->cellW = 11;
        self->cellH = 20;
        self->maxCols = 70;
        self->maxRows = 10;
        self->cols = 70;
        self->rows = 10;
        self->lineCount = 0;
        self->textWidthPx = 0;
        self->textHeightPx = 0;
        self->word2C = 16;
        self->word30 = 16;
        self->balloon = 1;
        self->balloonShape = 0;
        self->centerX = 320;
        self->centerY = 224;
        self->frameX = self->x;
        self->frameY = self->y;
        self->frameWidth = self->cellW * self->maxCols;
        self->frameHeight = self->cellH * self->maxRows;
        self->anchorMode = 0;
        self->tailOn = 1;
        self->tailBaseX = 300;
        self->tailBaseY = 200;
        self->tailTargetX = 320;
        self->tailTargetY = 200;
        self->tailHalfWidth = 8;
        self->tailLength = 64;
        self->fitToText = 0;
        self->minWidth = 0;
        self->minHeight = 0;
        self->textSpeed = Float(0.5f).bits;
        self->textSpeedNormal = Float(0.5f).bits;
        self->pageEnd = 0;
        self->autoPage = 0;
        self->fadeStep = *Pointer<uint32_t>(0x2a18bc);
        self->fade = 0;
        self->fadeIn = 1;
        self->shownChars = 0;
        self->entriesDone = 0;
        self->pageStart = 0;
        self->pageLast = 0;
        self->clutNow = 1;
        self->clutDefault = self->clutNow;
        self->waitFrames = 0;
        self->pageFrames = 0;
        self->pageAutoFrames = 0;
        self->mesId = -1;
        self->frameStyle = 4;
        self->endCursor = 1;
        self->bottomMark = 0;
        self->centerText = 1;
        self->word16D0 = 1;
        self->alpha = 128;
        self->glyphWidthMode = 0;
        self->shiftPunct = 0;
        for (int i = 0; turn(i < 10); i++)
            self->textVars[i] = -1;
        for (int i2 = 0; turn(i2 < 8); i2++)
            self->numbers[i2] = 0;
        self->number = 0;
        self->numberSigned = 0;
        self->numberZero = 1;
        self->numberNarrow = 0;
        self->extraW = -1;
        self->extraH = -1;
        self->cursorLine = -1;
        self->cursorY = 0;
        self->cursorOnly = 0;
        self->fontTexture = 0;
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            int n = (i3 << 3) + self.address;
            Pointer<MesLinePos>(n + 5968)->x = -1;
            Member(MesLinePos, y, uint32_t(n + 5972)) = -1;
        }
        self->textBuf = 0;
        self->systemText = 0;
        self->messageData = 0;
        self->systemTextData = 0;
        self->glyphBuf = 0;
        self->blinkClut = 0x2525d0;
        return self.address;
    }

    // void ClsMes::DrawMesWin(): the window drawn: its frame (DrawMesWin_sub), the text line by line (the font's glyphs
    // and the gaiji, DrawGaijiFont), its cursor, the texture reloads it needs.
    DC_ROUTINE(0x153310, "DrawMesWin__6ClsMesFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {22, 0x80}, {21, 0x70}, {20, 0x60},
                                                                    {19, 0x50}, {18, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x15335c: goto L15335c;
        case 0x1533d8: goto L1533d8;
        case 0x1533f4: goto L1533f4;
        case 0x153404: goto L153404;
        case 0x153420: goto L153420;
        case 0x15343c: goto L15343c;
        case 0x153458: goto L153458;
        case 0x153474: goto L153474;
        case 0x153490: goto L153490;
        case 0x1534ac: goto L1534ac;
        case 0x153598: goto L153598;
        case 0x1535e0: goto L1535e0;
        case 0x153608: goto L153608;
        case 0x153614: goto L153614;
        case 0x153638: goto L153638;
        case 0x153648: goto L153648;
        case 0x15365c: goto L15365c;
        case 0x153670: goto L153670;
        case 0x15367c: goto L15367c;
        case 0x153688: goto L153688;
        case 0x1536a4: goto L1536a4;
        case 0x15372c: goto L15372c;
        case 0x153754: goto L153754;
        case 0x153764: goto L153764;
        case 0x153774: goto L153774;
        case 0x1539a4: goto L1539a4;
        case 0x1539d4: goto L1539d4;
        case 0x153a14: goto L153a14;
        case 0x153a40: goto L153a40;
        case 0x153a74: goto L153a74;
        case 0x153a9c: goto L153a9c;
        case 0x153b20: goto L153b20;
        case 0x153b50: goto L153b50;
        case 0x153b90: goto L153b90;
        case 0x153bbc: goto L153bbc;
        case 0x153bf0: goto L153bf0;
        case 0x153c18: goto L153c18;
        case 0x153780: goto L153780;
        case 0x153c3c: goto L153c3c;
        case 0x153cb8: goto L153cb8;
        case 0x153d5c: goto L153d5c;
        case 0x153d84: goto L153d84;
        case 0x153e28: goto L153e28;
        case 0x153e50: goto L153e50;
        case 0x153efc: goto L153efc;
        default: break;
        }
        call.open(0x160, saves);
        r[21] = r[4];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, mesId, call.ram, r[4].uw[0]));
        if (sd(r[3].ud[0]) >= 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[6].ud[0] = sx(DC_FIELD(ClsMes, fontTexture, call.ram, r[21].uw[0]));
            if (call.callGuest(8, 0x133070, 0x15335c)) // CTextureManager::ReloadTexture
                return;
        L15335c:
            r[22] = {};
            r[4].ud[0] = sx(DC_FIELD(ClsMes, balloon, call.ram, r[21].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cols, call.ram, r[21].uw[0]));
                r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx(4u - r[3].uw[0]);
                    r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[22].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                }
            }
            r[17] = {};
            if (r[4].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(ClsMes, centerText, call.ram, r[21].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, maxRows, call.ram, r[21].uw[0]) - DC_FIELD(ClsMes, rows, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                }
            }
            if (r[4].ud[0] != 0)
            {
                r[4] = r[21];
                r[5].ud[0] = 0;
                if (call.callGuest(8, 0x151ad0, 0x1533d8)) // ClsMes::MakeFukidashi
                    return;
            L1533d8:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x299a78;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x1533f4)) // CTextureManager::GetTexture
                    return;
            L1533f4:
                r[16] = r[2];
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x15bc10, 0x153404)) // setbilinear
                    return;
            L153404:
                r[4] = r[21];
                r[5] = r[16];
                r[6].ud[0] = sx(0xffffffff);
                r[7] = r[6];
                r[8] = {};
                if (call.callGuest(8, 0x152030, 0x153420)) // ClsMes::DrawMesWin_sub
                    return;
            L153420:
                r[4] = r[21];
                r[5] = r[16];
                r[6].ud[0] = 1;
                r[7].ud[0] = sx(0xffffffff);
                r[8] = {};
                if (call.callGuest(8, 0x152030, 0x15343c)) // ClsMes::DrawMesWin_sub
                    return;
            L15343c:
                r[4] = r[21];
                r[5] = r[16];
                r[6].ud[0] = sx(0xffffffff);
                r[7].ud[0] = 1;
                r[8] = {};
                if (call.callGuest(8, 0x152030, 0x153458)) // ClsMes::DrawMesWin_sub
                    return;
            L153458:
                r[4] = r[21];
                r[5] = r[16];
                r[6].ud[0] = 1;
                r[7] = r[6];
                r[8] = {};
                if (call.callGuest(8, 0x152030, 0x153474)) // ClsMes::DrawMesWin_sub
                    return;
            L153474:
                r[4] = r[21];
                r[5] = r[16];
                r[6].ud[0] = 5;
                r[7] = r[6];
                r[8] = {};
                if (call.callGuest(8, 0x152030, 0x153490)) // ClsMes::DrawMesWin_sub
                    return;
            L153490:
                r[4] = r[21];
                r[5] = r[16];
                r[6] = {};
                r[7] = {};
                r[8].ud[0] = 1;
                if (call.callGuest(8, 0x152030, 0x1534ac)) // ClsMes::DrawMesWin_sub
                    return;
            L1534ac:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, fadeIn, call.ram, r[21].uw[0]));
                if (r[3].ud[0] == 0)
                    goto L153608;
                f[1] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
                r[3].ud[0] = 0x3f800000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L153608;
                }
                goto L153f08;
            }
            DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]) = 0x3f800000;
            r[2].ud[0] = sx(DC_FIELD(ClsMes, fitToText, call.ram, r[21].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, cols, call.ram, r[21].uw[0]));
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[16].ud[0] = sx(r[2].uw[0] + 0x20);
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(ClsMes, rows, call.ram, r[21].uw[0]));
                r[2].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[3].uw[0], r[2].uw[0]);
                r[18].ud[0] = sx(r[2].uw[0] + 0x1c);
                r[2].ud[0] = sx(DC_FIELD(ClsMes, minWidth, call.ram, r[21].uw[0]));
                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16] = r[2];
                }
                r[2].ud[0] = sx(DC_FIELD(ClsMes, minHeight, call.ram, r[21].uw[0]));
                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[18] = r[2];
                }
                word(call, call.sp() + 0x158) = (DC_FIELD(ClsMes, x, call.ram, r[21].uw[0]) + r[22].uw[0]) - 0x10;
                r[2].ud[0] = sx((DC_FIELD(ClsMes, y, call.ram, r[21].uw[0]) + r[17].uw[0]) - 0xe);
                word(call, call.sp() + 0x15c) = r[2].uw[0];
                r[10].ud[0] = sx(DC_FIELD(ClsMes, anchorMode, call.ram, r[21].uw[0]));
                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[10].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(call.sp() + 0x15c);
                    DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
                    r[4].ud[0] = 0x10;
                    r[5] = r[4];
                    r[6].ud[0] = 0x260;
                    r[7].ud[0] = 0x1a0;
                    r[8] = r[16];
                    r[9] = r[18];
                    r[11].ud[0] = sx(call.sp() + 0x158);
                    if (call.callGuest(8, 0x152cb0, 0x153598)) // GetPos_AbsPosSet
                        return;
                L153598:
                    DC_FIELD(ClsMes, x, call.ram, r[21].uw[0]) = (word(call, call.sp() + 0x158) - r[22].uw[0]) + 0x10;
                    r[2].ud[0] = sx((word(call, call.sp() + 0x15c) - r[17].uw[0]) + 0xe);
                    DC_FIELD(ClsMes, y, call.ram, r[21].uw[0]) = r[2].uw[0];
                }
                r[2].ud[0] = sx(world().mesAbsDrawOff);
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x299b78;
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1312d0, 0x1535e0)) // CTextureManager::GetTexture
                        return;
                L1535e0:
                    r[4].ud[0] = sx(word(call, call.sp() + 0x158));
                    r[5].ud[0] = sx(word(call, call.sp() + 0x15c));
                    r[6] = r[16];
                    r[7] = r[18];
                    r[8].ud[0] = 0x80;
                    r[9] = {};
                    r[10] = {};
                    r[11] = r[2];
                    if (call.callGuest(8, 0x152930, 0x153608)) // MyMenuHelpWinDraw
                        return;
                }
            }
        L153608:
            r[4] = r[21];
            if (call.callGuest(8, 0x14e380, 0x153614)) // ClsMes::MyTextureMake
                return;
        L153614:
            goto L153688;
            r[3].ud[0] = sx(call.sp() + 0xa0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5] = {};
            if (call.callGuest(8, 0x120c80, 0x153638)) // sceVif1PkCnt
                return;
        L153638:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5] = {};
            if (call.callGuest(8, 0x120e38, 0x153648)) // sceVif1PkOpenDirectCode
                return;
        L153648:
            r[2].ud[0] = sx(call.sp() + 0xa0);
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            lq(call.ram, r[2].uw[0], &r[5]);
            if (call.callGuest(8, 0x120ec0, 0x15365c)) // sceVif1PkOpenGifTag
                return;
        L15365c:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            r[5].ud[0] = 0x3f;
            r[6] = {};
            if (call.callGuest(8, 0x121028, 0x153670)) // sceVif1PkAddGsAD
                return;
        L153670:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120ed8, 0x15367c)) // sceVif1PkCloseGifTag
                return;
        L15367c:
            r[4].ud[0] = sx(gpWord(call, -0x742c));
            if (call.callGuest(8, 0x120e90, 0x153688)) // sceVif1PkCloseDirectCode
                return;
        L153688:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x299b88;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1536a4)) // CTextureManager::GetTexture
                return;
        L1536a4:
            r[16] = r[2];
            r[4].ud[0] = sx(DC_FIELD(ClsMes, blinkClut, call.ram, r[21].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(ClsMes, pageFrames, call.ram, r[21].uw[0]));
                r[2].ud[0] = 0x1c;
                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                if (r[2].ud[0] == 0)
                {
                    call.ctx->pc = 0x1536c8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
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
                    r[2].ud[0] = 0xffffffff80220000ull;
                    r[2].ud[0] = r[2].ud[0] | 0x2280;
                    word(call, r[4].uw[0] + 0x190) = r[2].uw[0];
                    r[18] = {};
                }
                else
                {
                    r[2].ud[0] = 0xffffffff80440000ull;
                    r[2].ud[0] = r[2].ud[0] | 0x44ff;
                    word(call, r[4].uw[0] + 0x190) = r[2].uw[0];
                    r[18].ud[0] = 1;
                }
                r[6].ud[0] = sx(DC_FIELD(ClsMes, blinkClut, call.ram, r[21].uw[0]));
                r[4].ud[0] = 0;
                r[5] = r[16];
                if (call.callGuest(8, 0x14c5a0, 0x15372c)) // SetClut
                    return;
            L15372c:
                DC_FIELD(ClsMes, pageFrames, call.ram, r[21].uw[0]) = DC_FIELD(ClsMes, pageFrames, call.ram, r[21].uw[0]) + 0x1;
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x299b98;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x153754)) // CTextureManager::GetTexture
                    return;
            L153754:
                r[16] = r[2];
                r[4] = {};
                if (call.callGuest(8, 0x15bc10, 0x153764)) // setbilinear
                    return;
            L153764:
                r[4].ud[0] = 0;
                r[5] = r[16];
                if (call.callGuest(8, 0x14c220, 0x153774)) // set2DSprite_Start
                    return;
            L153774:
                r[19].ud[0] = sx(DC_FIELD(ClsMes, pageStart, call.ram, r[21].uw[0]));
                goto L153c1c;
                for (;;)
                {
                L153780:
                    r[2].ud[0] = sx(world().mesAbsDrawOff);
                    if (r[2].ud[0] == 0)
                    {
                        r[7].ud[0] = sx(r[19].uw[0] << 3);
                        r[2].ud[0] = sx(r[7].uw[0] + r[21].uw[0]);
                        r[12].ud[0] = sx(r[2].uw[0] + 0xc4);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MesWinEntry, code, call.ram, r[2].uw[0] + 0xc4)));
                        r[2].ud[0] = sd(r[3].ud[0]) < -768 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = sd(r[3].ud[0]) < -611 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[5].ud[0] = sx((r[3].uw[0] + 0x300) << 5);
                                r[2].ud[0] = 0x250000;
                                r[2].ud[0] = sx(0x2529d4u + r[5].uw[0]);
                                r[11].ud[0] = sx(DC_MEMBER(GaijiGlyph, texU, call.ram, r[2].uw[0]));
                                r[2].ud[0] = sd(r[3].ud[0]) < -735 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                {
                                    r[1].ud[0] = sd(r[3].ud[0]) < -611 ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        r[3].ud[0] = sx(DC_FIELD(ClsMes, glyphWidthMode, call.ram, r[21].uw[0]));
                                        r[2].ud[0] = 1;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 2;
                                            if (r[3].ud[0] == r[2].ud[0])
                                            {
                                                r[11].ud[0] = sx(r[11].uw[0] + 0x80);
                                                goto L153820;
                                            }
                                            r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
                                            r[1].ud[0] = sd(r[2].ud[0]) < 11 ? 1 : 0;
                                            if (r[1].ud[0] != 0)
                                            {
                                                r[11].ud[0] = sx(r[11].uw[0] + 0x80);
                                            }
                                        }
                                    }
                                }
                            L153820:
                                r[2].ud[0] = 0x250000;
                                r[2].ud[0] = sx(0x2529d8u + r[5].uw[0]);
                                r[2].ud[0] = sx(DC_MEMBER(GaijiGlyph, texV, call.ram, r[2].uw[0]));
                                r[3].ud[0] = 0x250000;
                                r[3].ud[0] = sx(0x2529dcu + r[5].uw[0]);
                                r[9].ud[0] = sx(DC_MEMBER(GaijiGlyph, width, call.ram, r[3].uw[0]));
                                r[3].ud[0] = 0x250000;
                                r[3].ud[0] = sx(0x2529e0u + r[5].uw[0]);
                                r[10].ud[0] = sx(DC_MEMBER(GaijiGlyph, height, call.ram, r[3].uw[0]));
                                r[3].ud[0] = 0x250000;
                                r[3].ud[0] = sx(0x2529ecu + r[5].uw[0]);
                                r[4].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx(DC_MEMBER(GaijiGlyph, cells, call.ram, r[3].uw[0]));
                                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                                r[6].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                                r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0] - r[10].uw[0]) >> 1));
                                r[8].ud[0] = 0x250000;
                                r[8].ud[0] = sx(0x2529e4u + r[5].uw[0]);
                                r[8].ud[0] = sx(DC_MEMBER(GaijiGlyph, offsetX, call.ram, r[8].uw[0]));
                                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0] - r[9].uw[0]) >> 1) + r[8].uw[0]);
                                r[8].ud[0] = sx(DC_FIELD(ClsMes, shiftPunct, call.ram, r[21].uw[0]));
                                if (r[8].ud[0] != 0)
                                {
                                    r[8].ud[0] = 0x250000;
                                    r[8].ud[0] = sx(0x2529d0u + r[5].uw[0]);
                                    r[13].ud[0] = sx(DC_MEMBER(GaijiGlyph, code, call.ram, r[8].uw[0]));
                                    r[8].ud[0] = sx(0xfffffd43);
                                    if (r[13].ud[0] == r[8].ud[0])
                                        goto L1538c4;
                                    r[8].ud[0] = sx(0xfffffd46);
                                    if (r[13].ud[0] == r[8].ud[0])
                                    {
                                    L1538c4:
                                        r[3].ud[0] = sx(r[3].uw[0] - 0x3);
                                    }
                                }
                                r[8].ud[0] = 0x250000;
                                r[8].ud[0] = 0x2529e8;
                                r[4].ud[0] = sx(r[4].uw[0] + DC_MEMBER(GaijiGlyph, offsetY, call.ram, r[8].uw[0] + r[5].uw[0]));
                                r[5].ud[0] = 0x14;
                                if (r[6].ud[0] == r[5].ud[0])
                                {
                                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                                }
                                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MesWinEntry, offsetY, call.ram, (r[7].uw[0] + r[21].uw[0]) + 0xc8)));
                                bozo::div(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[6].uw[0]);
                                if (r[6].ud[0] == 0)
                                {
                                    call.ctx->pc = 0x153900; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                }
                                r[20].ud[0] = call.ctx->lo;
                                r[8].ud[0] = sx((r[20].uw[0] << 3) + r[21].uw[0]);
                                r[13].ud[0] = sx(DC_MEMBER(MesLinePos, x, call.ram, r[8].uw[0] + 0x1750));
                                if (sd(r[13].ud[0]) >= 0)
                                {
                                    r[8].ud[0] = sx(DC_MEMBER(MesLinePos, y, call.ram, r[8].uw[0] + 0x1754));
                                    if (sd(r[8].ud[0]) >= 0)
                                        goto L153aa4;
                                }
                                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MesWinEntry, offsetX, call.ram, (r[7].uw[0] + r[21].uw[0]) + 0xc6)));
                                r[6].ud[0] = sx(DC_FIELD(ClsMes, y, call.ram, r[21].uw[0]));
                                r[5].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
                                r[7].ud[0] = sx(r[22].uw[0] + ((r[7].uw[0] + DC_FIELD(ClsMes, x, call.ram, r[21].uw[0])) + r[3].uw[0]));
                                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[7].uw[0];
                                r[8].ud[0] = sx((r[17].uw[0] + (r[5].uw[0] + r[4].uw[0])) - 0x3);
                                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[8].uw[0];
                                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[9].uw[0];
                                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[10].uw[0];
                                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[11].uw[0];
                                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[2].uw[0];
                                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[9].uw[0];
                                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[10].uw[0];
                                r[3].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MesWinEntry, code, call.ram, r[12].uw[0])))) < -735 ? 1 : 0;
                                if (r[3].ud[0] == 0)
                                {
                                    DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
                                    DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[9].ud[0];
                                    DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = r[10].ud[0];
                                    r[4] = r[21];
                                    r[5].ud[0] = 0;
                                    r[6] = r[16];
                                    if (call.callGuest(8, 0x150810, 0x1539a4)) // ClsMes::Myset2DSprite_Fuchi
                                        return;
                                }
                            L1539a4:
                                r[3].ud[0] = sx(DC_FIELD(ClsMes, cursorLine, call.ram, r[21].uw[0]));
                                if (sd(r[3].ud[0]) < 0)
                                {
                                    r[4] = r[21];
                                    r[5] = r[16];
                                    r[6] = r[19];
                                    r[7].ud[0] = sx(call.sp() + 0xc0);
                                    r[8].ud[0] = sx(call.sp() + 0xb0);
                                    r[9] = {};
                                    r[10] = r[18];
                                    if (call.callGuest(8, 0x152ee0, 0x1539d4)) // ClsMes::DrawGaijiFont
                                        return;
                                L1539d4:
                                    goto L153c18;
                                }
                                r[2].ud[0] = sx(DC_FIELD(ClsMes, cursorOnly, call.ram, r[21].uw[0]));
                                r[9].ud[0] = 1;
                                if (r[2].ud[0] == r[9].ud[0])
                                {
                                    if (r[20].ud[0] == r[3].ud[0])
                                    {
                                        r[4] = r[21];
                                        r[5] = r[16];
                                        r[6] = r[19];
                                        r[7].ud[0] = sx(call.sp() + 0xc0);
                                        r[8].ud[0] = sx(call.sp() + 0xb0);
                                        r[10] = r[18];
                                        if (call.callGuest(8, 0x152ee0, 0x153a14)) // ClsMes::DrawGaijiFont
                                            return;
                                    L153a14:
                                        goto L153c18;
                                    }
                                    r[4] = r[21];
                                    r[5] = r[16];
                                    r[6] = r[19];
                                    r[7].ud[0] = sx(call.sp() + 0xc0);
                                    r[8].ud[0] = sx(call.sp() + 0xb0);
                                    r[9] = {};
                                    r[10] = r[18];
                                    if (call.callGuest(8, 0x152ee0, 0x153a40)) // ClsMes::DrawGaijiFont
                                        return;
                                L153a40:
                                    goto L153c18;
                                }
                                if (r[20].ud[0] == r[3].ud[0])
                                {
                                    r[4] = r[21];
                                    r[5] = r[16];
                                    r[6] = r[19];
                                    r[7].ud[0] = sx(call.sp() + 0xc0);
                                    r[8].ud[0] = sx(call.sp() + 0xb0);
                                    r[9] = {};
                                    r[10] = r[18];
                                    if (call.callGuest(8, 0x152ee0, 0x153a74)) // ClsMes::DrawGaijiFont
                                        return;
                                L153a74:
                                    goto L153c18;
                                }
                                r[4] = r[21];
                                r[5] = r[16];
                                r[6] = r[19];
                                r[7].ud[0] = sx(call.sp() + 0xc0);
                                r[8].ud[0] = sx(call.sp() + 0xb0);
                                r[10] = r[18];
                                if (call.callGuest(8, 0x152ee0, 0x153a9c)) // ClsMes::DrawGaijiFont
                                    return;
                            L153a9c:
                                goto L153c18;
                            L153aa4:
                                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MesWinEntry, offsetX, call.ram, (r[7].uw[0] + r[21].uw[0]) + 0xc6)));
                                r[7].ud[0] = sx(r[7].uw[0] + r[13].uw[0]);
                                r[5].ud[0] = sx((r[5].uw[0] + r[8].uw[0]) + r[4].uw[0]);
                                r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[6].uw[0]);
                                r[4].ud[0] = sx(r[5].uw[0] - r[4].uw[0]);
                                r[7].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
                                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[7].uw[0];
                                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[4].uw[0];
                                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[9].uw[0];
                                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[10].uw[0];
                                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[11].uw[0];
                                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[2].uw[0];
                                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[9].uw[0];
                                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[10].uw[0];
                                r[3].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(MesWinEntry, code, call.ram, r[12].uw[0])))) < -735 ? 1 : 0;
                                if (r[3].ud[0] == 0)
                                {
                                    DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
                                    DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[9].ud[0];
                                    DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = r[10].ud[0];
                                    r[2].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[2].uw[0]);
                                    r[8].ud[0] = sx(r[5].uw[0] - r[2].uw[0]);
                                    r[4] = r[21];
                                    r[5].ud[0] = 0;
                                    r[6] = r[16];
                                    if (call.callGuest(8, 0x150810, 0x153b20)) // ClsMes::Myset2DSprite_Fuchi
                                        return;
                                }
                            L153b20:
                                r[3].ud[0] = sx(DC_FIELD(ClsMes, cursorLine, call.ram, r[21].uw[0]));
                                if (sd(r[3].ud[0]) < 0)
                                {
                                    r[4] = r[21];
                                    r[5] = r[16];
                                    r[6] = r[19];
                                    r[7].ud[0] = sx(call.sp() + 0xe0);
                                    r[8].ud[0] = sx(call.sp() + 0xd0);
                                    r[9] = {};
                                    r[10] = r[18];
                                    if (call.callGuest(8, 0x152ee0, 0x153b50)) // ClsMes::DrawGaijiFont
                                        return;
                                L153b50:
                                    goto L153c18;
                                }
                                r[2].ud[0] = sx(DC_FIELD(ClsMes, cursorOnly, call.ram, r[21].uw[0]));
                                r[9].ud[0] = 1;
                                if (r[2].ud[0] == r[9].ud[0])
                                {
                                    if (r[20].ud[0] == r[3].ud[0])
                                    {
                                        r[4] = r[21];
                                        r[5] = r[16];
                                        r[6] = r[19];
                                        r[7].ud[0] = sx(call.sp() + 0xe0);
                                        r[8].ud[0] = sx(call.sp() + 0xd0);
                                        r[10] = r[18];
                                        if (call.callGuest(8, 0x152ee0, 0x153b90)) // ClsMes::DrawGaijiFont
                                            return;
                                    L153b90:
                                        goto L153c18;
                                    }
                                    r[4] = r[21];
                                    r[5] = r[16];
                                    r[6] = r[19];
                                    r[7].ud[0] = sx(call.sp() + 0xe0);
                                    r[8].ud[0] = sx(call.sp() + 0xd0);
                                    r[9] = {};
                                    r[10] = r[18];
                                    if (call.callGuest(8, 0x152ee0, 0x153bbc)) // ClsMes::DrawGaijiFont
                                        return;
                                L153bbc:
                                    goto L153c18;
                                }
                                if (r[20].ud[0] == r[3].ud[0])
                                {
                                    r[4] = r[21];
                                    r[5] = r[16];
                                    r[6] = r[19];
                                    r[7].ud[0] = sx(call.sp() + 0xe0);
                                    r[8].ud[0] = sx(call.sp() + 0xd0);
                                    r[9] = {};
                                    r[10] = r[18];
                                    if (call.callGuest(8, 0x152ee0, 0x153bf0)) // ClsMes::DrawGaijiFont
                                        return;
                                L153bf0:
                                    goto L153c18;
                                }
                                r[4] = r[21];
                                r[5] = r[16];
                                r[6] = r[19];
                                r[7].ud[0] = sx(call.sp() + 0xe0);
                                r[8].ud[0] = sx(call.sp() + 0xd0);
                                r[10] = r[18];
                                if (call.callGuest(8, 0x152ee0, 0x153c18)) // ClsMes::DrawGaijiFont
                                    return;
                            }
                        }
                    }
                L153c18:
                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                L153c1c:
                    r[2].ud[0] = sd(r[19].ud[0]) < sd(sx(DC_FIELD(ClsMes, entriesDone, call.ram, r[21].uw[0]))) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x153780))
                        return;
                }
                r[4].ud[0] = 0;
                r[5] = r[16];
                if (call.callGuest(8, 0x14c4f0, 0x153c3c)) // set2DSprite_End
                    return;
            L153c3c:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, endCursor, call.ram, r[21].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = sx(DC_FIELD(ClsMes, entriesDone, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sd(r[4].ud[0]) < sd(sx(DC_FIELD(ClsMes, lineCount, call.ram, r[21].uw[0]))) ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(ClsMes, cursorLine, call.ram, r[21].uw[0]));
                        if (sd(r[3].ud[0]) < 0)
                            goto L153c74;
                    }
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, pageEnd, call.ram, r[21].uw[0]));
                    if (r[3].ud[0] != 0)
                    {
                    L153c74:
                        r[3].ud[0] = sx(DC_FIELD(ClsMes, pageFrames, call.ram, r[21].uw[0]));
                        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 4));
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
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[2].ud[0] = 0x2a0000;
                            r[5].ud[0] = 0x299ba0;
                            r[6].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x1312d0, 0x153cb8)) // CTextureManager::GetTexture
                                return;
                        L153cb8:
                            r[16] = r[2];
                            r[4].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx(DC_FIELD(ClsMes, cols, call.ram, r[21].uw[0]));
                            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                            r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
                            r[5].ud[0] = sx((DC_FIELD(ClsMes, x, call.ram, r[21].uw[0]) + r[4].uw[0]) - 0x8);
                            r[4].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx(DC_FIELD(ClsMes, rows, call.ram, r[21].uw[0]));
                            r[4].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[4].uw[0], r[3].uw[0]);
                            r[4].ud[0] = sx(DC_FIELD(ClsMes, y, call.ram, r[21].uw[0]) + r[4].uw[0]);
                            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = r[5].uw[0] + r[22].uw[0];
                            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = r[4].uw[0] + r[17].uw[0];
                            r[3].ud[0] = 0x10;
                            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[3].uw[0];
                            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[3].uw[0];
                            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = 0;
                            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = 0;
                            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[3].uw[0];
                            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[3].uw[0];
                            r[3].ud[0] = sx(world().mesAbsDrawOff);
                            if (r[3].ud[0] == 0)
                            {
                                r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[21].uw[0]));
                                r[2].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
                                if (r[2].ud[0] != 0)
                                {
                                }
                                else
                                {
                                    r[3].ud[0] = 0x80;
                                }
                                r[8].ud[0] = r[3].ud[0] & 0xff;
                                r[4].ud[0] = 0;
                                r[5] = r[16];
                                r[6].ud[0] = sx(call.sp() + 0xf0);
                                r[7].ud[0] = sx(call.sp() + 0x100);
                                if (call.callGuest(8, 0x15c310, 0x153d5c)) // set2DSprite
                                    return;
                            }
                        }
                    }
                }
            L153d5c:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, bottomMark, call.ram, r[21].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x299ba0;
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1312d0, 0x153d84)) // CTextureManager::GetTexture
                        return;
                L153d84:
                    r[16] = r[2];
                    r[4].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, cols, call.ram, r[21].uw[0]));
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                    r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
                    r[5].ud[0] = sx((DC_FIELD(ClsMes, x, call.ram, r[21].uw[0]) + r[4].uw[0]) - 0x8);
                    r[4].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, rows, call.ram, r[21].uw[0]));
                    r[4].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[4].uw[0], r[3].uw[0]);
                    r[4].ud[0] = sx(DC_FIELD(ClsMes, y, call.ram, r[21].uw[0]) + r[4].uw[0]);
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[5].uw[0] + r[22].uw[0];
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = r[4].uw[0] + r[17].uw[0];
                    r[3].ud[0] = 0x10;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[3].uw[0];
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[3].uw[0];
                    r[3].ud[0] = sx(world().mesAbsDrawOff);
                    if (r[3].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                        }
                        else
                        {
                            r[3].ud[0] = 0x80;
                        }
                        r[8].ud[0] = r[3].ud[0] & 0xff;
                        r[4].ud[0] = 0;
                        r[5] = r[16];
                        r[6].ud[0] = sx(call.sp() + 0x110);
                        r[7].ud[0] = sx(call.sp() + 0x120);
                        if (call.callGuest(8, 0x15c310, 0x153e28)) // set2DSprite
                            return;
                    }
                }
            L153e28:
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cursorLine, call.ram, r[21].uw[0]));
                if (sd(r[3].ud[0]) < 0)
                    goto L153f04;
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x299b98;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x153e50)) // CTextureManager::GetTexture
                    return;
            L153e50:
                r[16] = r[2];
                r[5].ud[0] = sx(DC_FIELD(ClsMes, x, call.ram, r[21].uw[0]));
                r[4].ud[0] = sx(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cursorLine, call.ram, r[21].uw[0]));
                r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[3].uw[0]);
                r[3].ud[0] = sx(DC_FIELD(ClsMes, cursorY, call.ram, r[21].uw[0]) + r[4].uw[0]);
                DC_FIELD(ClsMes, cursorY, call.ram, r[21].uw[0]) = static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1);
                r[4].ud[0] = sx(DC_FIELD(ClsMes, cursorY, call.ram, r[21].uw[0]) + DC_FIELD(ClsMes, y, call.ram, r[21].uw[0]));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = (r[5].uw[0] - 0x24) + r[22].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = (r[4].uw[0] - 0x4) + r[17].uw[0];
                r[4].ud[0] = 0x20;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[4].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[4].uw[0];
                r[3].ud[0] = 0x60;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = r[3].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = r[3].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[4].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[4].uw[0];
                r[3].ud[0] = sx(world().mesAbsDrawOff);
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = sx(DC_FIELD(ClsMes, alpha, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sd(r[3].ud[0]) < 128 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                    }
                    else
                    {
                        r[3].ud[0] = 0x80;
                    }
                    r[8].ud[0] = r[3].ud[0] & 0xff;
                    r[4].ud[0] = 0;
                    r[5] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0x130);
                    r[7].ud[0] = sx(call.sp() + 0x140);
                    if (call.callGuest(8, 0x15c310, 0x153efc)) // set2DSprite
                        return;
                L153efc:
                    goto L153f08;
                L153f04:
                    DC_FIELD(ClsMes, cursorY, call.ram, r[21].uw[0]) = 0;
                }
            }
        }
    L153f08:
        call.close(0x160, saves);
    }
    DC_RESUMES(0x153310, 0x15335c, 0x1533d8, 0x1533f4, 0x153404, 0x153420, 0x15343c, 0x153458, 0x153474, 0x153490,
               0x1534ac, 0x153598, 0x1535e0, 0x153608, 0x153614, 0x153638, 0x153648, 0x15365c, 0x153670, 0x15367c,
               0x153688, 0x1536a4, 0x15372c, 0x153754, 0x153764, 0x153774, 0x1539a4, 0x1539d4, 0x153a14, 0x153a40,
               0x153a74, 0x153a9c, 0x153b20, 0x153b50, 0x153b90, 0x153bbc, 0x153bf0, 0x153c18, 0x153780, 0x153c3c,
               0x153cb8, 0x153d5c, 0x153d84, 0x153e28, 0x153e50, 0x153efc);

    // LinerInterpolation(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x14c600, "LinerInterpolation__Ffff", Float, LinerInterpolation, (Float a0, Float a1, Float a2))
    {
        return a0 + a2 * (a1 - a0);
    }

    // AreaAddPos(int *, int *, int *): a leaf (no calls).
    DC_FUNCTION(0x14c620, "AreaAddPos__FPiPiPi", void, AreaAddPos, (int a0, int a1, int a2))
    {
        int n = *Pointer<uint32_t>(a0);
        int n2 = *Pointer<uint32_t>(a0 + 4);
        int n3 = *Pointer<uint32_t>(a0 + 8);
        int n4 = *Pointer<uint32_t>(a0 + 12);
        int n5 = *Pointer<uint32_t>(a1);
        int n6 = *Pointer<uint32_t>(a1 + 4);
        if (n5 < n)
            n = n5;
        if (n3 < n5)
            n3 = n5;
        if (n6 < n2)
            n2 = n6;
        if (n4 < n6)
            n4 = n6;
        *Pointer<uint32_t>(a2) = n;
        *Pointer<uint32_t>(a2 + 4) = n2;
        *Pointer<uint32_t>(a2 + 8) = n3;
        *Pointer<uint32_t>(a2 + 12) = n4;
    }

    // RollPos(float *, float *, float, float *): it calls fptodp, cos, dpmul, sin, dpsub, dpadd, dptofp.
    DC_ROUTINE(0x14c690, "RollPos__FPfPffPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {18, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x14c6dc: goto L14c6dc;
        case 0x14c6e8: goto L14c6e8;
        case 0x14c6fc: goto L14c6fc;
        case 0x14c70c: goto L14c70c;
        case 0x14c71c: goto L14c71c;
        case 0x14c728: goto L14c728;
        case 0x14c73c: goto L14c73c;
        case 0x14c74c: goto L14c74c;
        case 0x14c75c: goto L14c75c;
        case 0x14c76c: goto L14c76c;
        case 0x14c77c: goto L14c77c;
        case 0x14c788: goto L14c788;
        case 0x14c798: goto L14c798;
        case 0x14c7a4: goto L14c7a4;
        case 0x14c7b4: goto L14c7b4;
        case 0x14c7c4: goto L14c7c4;
        case 0x14c7d4: goto L14c7d4;
        case 0x14c7e0: goto L14c7e0;
        case 0x14c7f0: goto L14c7f0;
        case 0x14c800: goto L14c800;
        case 0x14c810: goto L14c810;
        case 0x14c820: goto L14c820;
        case 0x14c830: goto L14c830;
        case 0x14c83c: goto L14c83c;
        default: break;
        }
        call.open(0x60, saves);
        DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x14) = f[25];
        DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10) = f[24];
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[25] = f[12];
        r[18] = r[6];
        f[20] = DC_FIELD(FVector, x, call.ram, r[4].uw[0]);
        f[21] = DC_FIELD(FVector, y, call.ram, r[4].uw[0]);
        f[22] = DC_FIELD(FVector, x, call.ram, r[5].uw[0]);
        f[23] = DC_FIELD(FVector, y, call.ram, r[5].uw[0]);
        if (call.callGuest(8, 0x111240, 0x14c6dc)) // fptodp
            return;
    L14c6dc:
        r[4] = r[2];
        if (call.callGuest(8, 0x11cfd0, 0x14c6e8)) // cos
            return;
    L14c6e8:
        r[16] = r[2];
        f[24] = bozo::fsub(call.ctx, f[22], f[20]);
        f[12] = f[24];
        if (call.callGuest(8, 0x111240, 0x14c6fc)) // fptodp
            return;
    L14c6fc:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fe78, 0x14c70c)) // dpmul
            return;
    L14c70c:
        r[17] = r[2];
        f[12] = f[25];
        if (call.callGuest(8, 0x111240, 0x14c71c)) // fptodp
            return;
    L14c71c:
        r[4] = r[2];
        if (call.callGuest(8, 0x11d310, 0x14c728)) // sin
            return;
    L14c728:
        r[16] = r[2];
        f[22] = bozo::fsub(call.ctx, f[23], f[21]);
        f[12] = f[22];
        if (call.callGuest(8, 0x111240, 0x14c73c)) // fptodp
            return;
    L14c73c:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fe78, 0x14c74c)) // dpmul
            return;
    L14c74c:
        r[4] = r[17];
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe10, 0x14c75c)) // dpsub
            return;
    L14c75c:
        r[16] = r[2];
        f[12] = f[20];
        if (call.callGuest(8, 0x111240, 0x14c76c)) // fptodp
            return;
    L14c76c:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fdb8, 0x14c77c)) // dpadd
            return;
    L14c77c:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x14c788)) // dptofp
            return;
    L14c788:
        DC_FIELD(FVector, x, call.ram, r[18].uw[0]) = f[0];
        f[12] = f[25];
        if (call.callGuest(8, 0x111240, 0x14c798)) // fptodp
            return;
    L14c798:
        r[4] = r[2];
        if (call.callGuest(8, 0x11d310, 0x14c7a4)) // sin
            return;
    L14c7a4:
        r[16] = r[2];
        f[12] = f[24];
        if (call.callGuest(8, 0x111240, 0x14c7b4)) // fptodp
            return;
    L14c7b4:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fe78, 0x14c7c4)) // dpmul
            return;
    L14c7c4:
        r[17] = r[2];
        f[12] = f[25];
        if (call.callGuest(8, 0x111240, 0x14c7d4)) // fptodp
            return;
    L14c7d4:
        r[4] = r[2];
        if (call.callGuest(8, 0x11cfd0, 0x14c7e0)) // cos
            return;
    L14c7e0:
        r[16] = r[2];
        f[12] = f[22];
        if (call.callGuest(8, 0x111240, 0x14c7f0)) // fptodp
            return;
    L14c7f0:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fe78, 0x14c800)) // dpmul
            return;
    L14c800:
        r[4] = r[17];
        r[5] = r[2];
        if (call.callGuest(8, 0x10fdb8, 0x14c810)) // dpadd
            return;
    L14c810:
        r[16] = r[2];
        f[12] = f[21];
        if (call.callGuest(8, 0x111240, 0x14c820)) // fptodp
            return;
    L14c820:
        r[4] = r[2];
        r[5] = r[16];
        if (call.callGuest(8, 0x10fe10, 0x14c830)) // dpsub
            return;
    L14c830:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x14c83c)) // dptofp
            return;
    L14c83c:
        DC_FIELD(FVector, y, call.ram, r[18].uw[0]) = f[0];
        f[25] = DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x14);
        f[24] = DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10);
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x60, saves);
    }
    DC_RESUMES(0x14c690, 0x14c6dc, 0x14c6e8, 0x14c6fc, 0x14c70c, 0x14c71c, 0x14c728, 0x14c73c, 0x14c74c, 0x14c75c,
               0x14c76c, 0x14c77c, 0x14c788, 0x14c798, 0x14c7a4, 0x14c7b4, 0x14c7c4, 0x14c7d4, 0x14c7e0, 0x14c7f0,
               0x14c800, 0x14c810, 0x14c820, 0x14c830, 0x14c83c);

    // CheckPosInOutForRect(RECT *, int, int): a leaf (no calls).
    DC_FUNCTION(0x14c880, "CheckPosInOutForRect__FP4RECTii", int, CheckPosInOutForRect, (Pointer<ScreenRect> a0, int a1, int a2))
    {
        int x = a0->x;
        if (a1 < x)
            return 0;
        if (int(x + a0->width) < a1)
            return 0;
        int y = a0->y;
        if (a2 < y)
            return 0;
        if (int(y + a0->height) < a2)
            return 0;
        return 1;
    }

    // GetDisPosToRect(RECT *, int, int): it calls fptodp, sqrt, dptofp.
    DC_ROUTINE(0x14c900, "GetDisPosToRect__FP4RECTii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x14c958: goto L14c958;
        case 0x14c964: goto L14c964;
        case 0x14c970: goto L14c970;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(DC_FIELD(ScreenRect, x, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(DC_FIELD(ScreenRect, width, call.ram, r[4].uw[0])) >> 1));
        f[1] = bozo::ps2f::fromInt(r[2].uw[0] - r[5].uw[0]);
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_FIELD(ScreenRect, height, call.ram, r[4].uw[0])) >> 1));
        r[2].ud[0] = sx((DC_FIELD(ScreenRect, y, call.ram, r[4].uw[0]) + r[3].uw[0]) - r[6].uw[0]);
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[1], f[1]);
        f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[0]);
        if (call.callGuest(8, 0x111240, 0x14c958)) // fptodp
            return;
    L14c958:
        r[4] = r[2];
        if (call.callGuest(8, 0x11db30, 0x14c964)) // sqrt
            return;
    L14c964:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x14c970)) // dptofp
            return;
    L14c970:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x14c900, 0x14c958, 0x14c964, 0x14c970);

    // GetScrPosFromChar(CCharacter *, int *): it calls MGRotTransPers2D.
    DC_FUNCTION(0x14c980, "GetScrPosFromChar__FP10CCharacterPi", int, GetScrPosFromChar, (Pointer<CCharacter> a0, Pointer<IntVector> a1))
    {
        Frame<0x50> frame;
        callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->getPositionPtr, int(a0.address), int(frame + 0x30));
        Member(FVector, y, frame + 0x34) = (asFloat(Member(FVector, y, frame + 0x34)) + asFloat(*Pointer<uint32_t>(0x2a1960)) * asFloat(a0->shopTalkScale)).bits;
        Member(FVector, w, frame + 0x3c) = Float(1.0f).bits;
        int mGRotTransPers2D = MGRotTransPers2D(frame + 0x40, frame + 0x30, 0);
        a1->x = Pointer<IntPoint>(frame + 0x40)->x;
        a1->y = Member(IntPoint, y, frame + 0x44);
        return mGRotTransPers2D;
    }

    // Color2Clut(unsigned int): a leaf (no calls).
    DC_FUNCTION(0x14ca10, "Color2Clut__FUi", int, Color2Clut, (int a0))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return 0;
            loopTurned();
            if (a0 == *Pointer<uint32_t>((i << 2) + 0x253d90))
                return i;
            i++;
        }
    }

    // NameRegistCodeJtoE(int): a leaf (no calls).
    DC_FUNCTION(0x14ca60, "NameRegistCodeJtoE__Fi", int, NameRegistCodeJtoE, (int a0))
    {
        Frame<0x150> frame;
        int i = 0x253dd0;
        int i2 = frame + 0;
        int i3 = 10;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        if (a0 >= 213 && a0 < 258)
            return *Pointer<uint32_t>((a0 << 2) + (frame + 0) - 852);
        if (a0 >= 161 && a0 < 187)
            return a0 - 896;
        if (a0 >= 187 && a0 < 213)
            return a0 - 896;
        return -679;
    }

    // ClsMes::AbsFukidashiIn(): it calls fptosi.
    DC_FUNCTION(0x14d660, "AbsFukidashiIn__6ClsMesFv", void, ClsMes_AbsFukidashiIn, (Pointer<ClsMes> self))
    {
        int frameX = self->frameX;
        if (frameX < 16)
        {
            self->frameX = Float(Float::raw(0x10)).bits;
            int fptosi2 = fptosi(5.0f * Float(int(self->cellW)));
            self->x = self->frameX + fptosi2;
        }
        else
        {
            int frameWidth = self->frameWidth;
            if (frameX + frameWidth >= 624)
            {
                self->frameX = 624 - frameWidth;
                int fptosi3 = fptosi(5.0f * Float(int(self->cellW)));
                self->x = self->frameX + fptosi3;
            }
        }
        int frameY = self->frameY;
        if (frameY < 16)
        {
            self->frameY = Float(Float::raw(0x10)).bits;
            int fptosi4 = fptosi(1.5f * Float(int(self->cellH)));
            self->y = self->frameY + fptosi4;
            return;
        }
        int frameHeight = self->frameHeight;
        if (frameY + frameHeight < 432)
            return;
        self->frameY = 432 - frameHeight;
        int fptosi5 = fptosi(1.5f * Float(int(self->cellH)));
        self->y = self->frameY + fptosi5;
    }

    // ClsMes::State(): a leaf (no calls).
    DC_FUNCTION(0x14e080, "State__6ClsMesFv", int, ClsMes_State, (Pointer<ClsMes> self))
    {
        Float fade = asFloat(self->fade);
        if (fade <= 0.0f)
            return 0;
        if (0.0f < fade && fade < 1.0f)
        {
            if (!self->fadeIn)
                return 4;
            return 1;
        }
        if (self->pageEnd)
            return 5;
        if (int(self->entriesDone) >= int(self->lineCount))
            return 3;
        return 2;
    }

    // ClsMes::CalcSpaceW(int, int, short *): it calls ClsMes::GetGaijiW.
    DC_ROUTINE(0x14f780, "CalcSpaceW__6ClsMesFiiPs", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14f7b8: goto L14f7b8;
        case 0x14f85c: goto L14f85c;
        default: break;
        }
        call.open(0x70, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[16] = r[7];
        r[17] = {};
        r[18] = {};
    L14f7b8:
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
        r[16].ud[0] = sx(r[16].uw[0] + 0x2);
        r[2].ud[0] = sx(0xffffff02);
        if (r[5].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = sx(0xffffff01);
            if (r[5].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffff03);
                if (r[5].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xffffff00);
                    if (r[5].ud[0] != r[2].ud[0])
                    {
                        goto L14f838;
                    }
                }
            }
            if (sd(r[18].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[20].uw[0] - r[17].uw[0]);
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[18].uw[0]);
                if (r[18].ud[0] == 0)
                {
                    call.ctx->pc = 0x14f810; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[2].ud[0] = call.ctx->lo;
            }
            else
            {
                r[2].ud[0] = sx(0xffffffff);
            }
        }
        else
        {
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            if (call.checkpoint(32, 0x14f7b8))
                return;
            goto L14f7b8;
        L14f838:
            r[2].ud[0] = sd(r[5].ud[0]) < -768 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[5].ud[0]) < -610 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4] = r[21];
                    if (call.callGuest(8, 0x14cb30, 0x14f85c)) // ClsMes::GetGaijiW
                        return;
                L14f85c:
                    r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 48) >> 48);
                    r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    if (call.checkpoint(32, 0x14f7b8))
                        return;
                    goto L14f7b8;
                }
            }
            r[2].ud[0] = sd(r[5].ud[0]) < -1792 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[5].ud[0]) < -1536 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[5].uw[0] + 0x700);
                    r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    if (call.checkpoint(32, 0x14f7b8))
                        return;
                    goto L14f7b8;
                }
            }
            r[17].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
            if (call.checkpoint(32, 0x14f7b8))
                return;
            goto L14f7b8;
        }
        call.close(0x70, saves);
    }
    DC_RESUMES(0x14f780, 0x14f7b8, 0x14f85c);

    // NeedMesWinWH_sub(int *, int *, int *, int *, int, int): a leaf (no calls).
    DC_FUNCTION(0x14fd00, "NeedMesWinWH_sub__FPiPiPiPiii", void, NeedMesWinWH_sub, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        if (a5 <= 0)
            return;
        *Pointer<uint32_t>(a0) += a5;
        int n = *Pointer<uint32_t>(a0);
        if (int(*Pointer<uint32_t>(a1)) < n)
            *Pointer<uint32_t>(a1) = n;
        *Pointer<uint32_t>(a2) += a5 * a4;
        int n2 = *Pointer<uint32_t>(a2);
        if (int(*Pointer<uint32_t>(a3)) >= n2)
            return;
        *Pointer<uint32_t>(a3) = n2;
    }

    // MakeRandTbl(float, float): it calls rand.
    DC_FUNCTION(0x150410, "MakeRandTbl__Fff", void, MakeRandTbl, (Float a0, Float a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 64)
                return;
            loopTurned();
            Float f = (a1 - a0) * Float(at_1046f8()) / 2.1474836e+09f;
            Pointer<RandTable> randTable((i << 2) + 0x1cf8ff0);
            randTable->values[0] = f.bits;
            randTable->values[0] = (f + a0).bits;
            i++;
        }
    }

    // MakeRandTbl2(float, float): it calls rand.
    DC_FUNCTION(0x1504b0, "MakeRandTbl2__Fff", void, MakeRandTbl2, (Float a0, Float a1))
    {
        int i = 0;
        for (;;)
        {
            if (i >= 64)
                return;
            loopTurned();
            Float f = (a1 - a0) * Float(at_1046f8()) / 2.1474836e+09f;
            Pointer<RandTable> randTable((i << 2) + 0x1cf90f0);
            randTable->values[0] = f.bits;
            randTable->values[0] = (f + a0).bits;
            i++;
        }
    }

    // GetPos_AbsPosSet(int, int, int, int, int, int, int, int *, int *): a leaf (no calls).
    DC_ROUTINE(0x152cb0, "GetPos_AbsPosSet__FiiiiiiiPiPi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x152dc0: goto L152dc0;
        case 0x152cdc: goto L152cdc;
        case 0x152d3c: goto L152d3c;
        case 0x152d58: goto L152d58;
        case 0x152ecc: goto L152ecc;
        case 0x152de8: goto L152de8;
        case 0x152e48: goto L152e48;
        case 0x152e64: goto L152e64;
        default: break;
        }
        r[3].ud[0] = sx(word(call, call.sp()));
        r[1].ud[0] = r[10].ud[0] < 0xa ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[12].ud[0] = 0x2a0000;
            r[13].ud[0] = 0x299ac0;
            r[12].ud[0] = sx(word(call, (r[10].uw[0] << 2) + r[13].uw[0]));
            {
                const uint32_t target = r[12].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x152dc0: goto L152dc0;
                case 0x152cdc: goto L152cdc;
                case 0x152d3c: goto L152d3c;
                case 0x152d58: goto L152d58;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L152cdc:
            r[12].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[12].uw[0]);
            if (r[12].ud[0] == 0)
            {
                call.ctx->pc = 0x152cec; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[12].ud[0] = call.ctx->lo;
            r[1].ud[0] = sd(r[8].ud[0]) < sd(r[12].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[12].ud[0] = 6;
                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[12].uw[0]);
                if (r[12].ud[0] == 0)
                {
                    call.ctx->pc = 0x152d10; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[6].ud[0] = call.ctx->lo;
                r[6].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
                r[4].ud[0] = sx(r[6].uw[0] - static_cast<uint32_t>(static_cast<int32_t>(r[8].uw[0]) >> 1));
                word(call, r[11].uw[0]) = r[4].uw[0];
                goto L152dc0;
            }
            word(call, r[11].uw[0]) = r[4].uw[0];
            goto L152dc0;
        L152d3c:
            r[6].ud[0] = sx(r[4].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 1));
            r[4].ud[0] = sx(r[6].uw[0] - static_cast<uint32_t>(static_cast<int32_t>(r[8].uw[0]) >> 1));
            word(call, r[11].uw[0]) = r[4].uw[0];
            goto L152dc0;
        L152d58:
            r[12].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[12].uw[0]);
            if (r[12].ud[0] == 0)
            {
                call.ctx->pc = 0x152d68; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[12].ud[0] = call.ctx->lo;
            r[1].ud[0] = sd(r[8].ud[0]) < sd(r[12].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[12].ud[0] = sx((r[6].uw[0] << 2) + r[6].uw[0]);
                r[6].ud[0] = 6;
                bozo::div(call.ctx->hi, call.ctx->lo, r[12].uw[0], r[6].uw[0]);
                if (r[6].ud[0] == 0)
                {
                    call.ctx->pc = 0x152d94; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[6].ud[0] = call.ctx->lo;
                r[6].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
                r[4].ud[0] = sx(r[6].uw[0] - static_cast<uint32_t>(static_cast<int32_t>(r[8].uw[0]) >> 1));
                word(call, r[11].uw[0]) = r[4].uw[0];
                goto L152dc0;
            }
            r[4].ud[0] = sx((r[4].uw[0] + r[6].uw[0]) - r[8].uw[0]);
            word(call, r[11].uw[0]) = r[4].uw[0];
        }
    L152dc0:
        r[1].ud[0] = r[10].ud[0] < 0xa ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = 0x2a0000;
            r[6].ud[0] = 0x299a90;
            r[4].ud[0] = sx(word(call, (r[10].uw[0] << 2) + r[6].uw[0]));
            {
                const uint32_t target = r[4].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x152ecc: goto L152ecc;
                case 0x152de8: goto L152de8;
                case 0x152e48: goto L152e48;
                case 0x152e64: goto L152e64;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L152de8:
            r[4].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[4].uw[0]);
            if (r[4].ud[0] == 0)
            {
                call.ctx->pc = 0x152df8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[4].ud[0] = call.ctx->lo;
            r[1].ud[0] = sd(r[9].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = 6;
                bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[4].uw[0]);
                if (r[4].ud[0] == 0)
                {
                    call.ctx->pc = 0x152e1c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[4].ud[0] = call.ctx->lo;
                r[5].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[5].uw[0] - static_cast<uint32_t>(static_cast<int32_t>(r[9].uw[0]) >> 1));
                word(call, r[3].uw[0]) = r[4].uw[0];
                goto L152ecc;
            }
            word(call, r[3].uw[0]) = r[5].uw[0];
            goto L152ecc;
        L152e48:
            r[5].ud[0] = sx(r[5].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(r[7].uw[0]) >> 1));
            r[4].ud[0] = sx(r[5].uw[0] - static_cast<uint32_t>(static_cast<int32_t>(r[9].uw[0]) >> 1));
            word(call, r[3].uw[0]) = r[4].uw[0];
            goto L152ecc;
        L152e64:
            r[4].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[4].uw[0]);
            if (r[4].ud[0] == 0)
            {
                call.ctx->pc = 0x152e74; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[4].ud[0] = call.ctx->lo;
            r[1].ud[0] = sd(r[9].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[6].ud[0] = sx((r[7].uw[0] << 2) + r[7].uw[0]);
                r[4].ud[0] = 6;
                bozo::div(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[4].uw[0]);
                if (r[4].ud[0] == 0)
                {
                    call.ctx->pc = 0x152ea0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[4].ud[0] = call.ctx->lo;
                r[5].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[5].uw[0] - static_cast<uint32_t>(static_cast<int32_t>(r[9].uw[0]) >> 1));
                word(call, r[3].uw[0]) = r[4].uw[0];
                goto L152ecc;
            }
            r[4].ud[0] = sx((r[5].uw[0] + r[7].uw[0]) - r[9].uw[0]);
            word(call, r[3].uw[0]) = r[4].uw[0];
        }
    L152ecc:
        return;
    }
    DC_RESUMES(0x152cb0, 0x152dc0, 0x152cdc, 0x152d3c, 0x152d58, 0x152ecc, 0x152de8, 0x152e48, 0x152e64);

    // DrawMaru(sceVif1Packet *, int, int, int, int, int, int, int, int): it calls sceVif1PkAddGsAD, cosf, sinf, fptosi.
    DC_ROUTINE(0x150bb0, "DrawMaru__FP13sceVif1Packetiiiiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x150c1c: goto L150c1c;
        case 0x150c40: goto L150c40;
        case 0x150c8c: goto L150c8c;
        case 0x150cc0: goto L150cc0;
        case 0x150cd0: goto L150cd0;
        case 0x150d68: goto L150d68;
        case 0x150d78: goto L150d78;
        case 0x150dbc: goto L150dbc;
        case 0x150c9c: goto L150c9c;
        case 0x150eb8: goto L150eb8;
        case 0x150ec8: goto L150ec8;
        case 0x150f0c: goto L150f0c;
        default: break;
        }
        call.open(0xb0, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        r[23] = r[9];
        r[30] = r[11];
        r[2].ud[0] = sx(DC_MEMBER(StackArgWords, arg9, call.ram, call.sp() + 0xb0)) << 7;
        r[6].ud[0] = r[2].ud[0] | 0x145;
        r[5] = {};
        if (call.callGuest(8, 0x121028, 0x150c1c)) // sceVif1PkAddGsAD
            return;
    L150c1c:
        r[4] = r[20];
        r[5].ud[0] = 1;
        r[3].ud[0] = r[5].ud[0] << 32;
        r[2].ud[0] = 0x80bf;
        r[2].ud[0] = (r[2].ud[0] << 16) | 0xbfbf;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        if (call.callGuest(8, 0x121028, 0x150c40)) // sceVif1PkAddGsAD
            return;
    L150c40:
        r[21].ud[0] = sx(r[19].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 1));
        r[3].ud[0] = static_cast<uint64_t>(sd(sx((r[21].uw[0] << 4) + 0x6c00) << 32) >> 32);
        r[2].ud[0] = sx((((r[18].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0]) >> 1)) - r[23].uw[0]) << 4) + 0x7900);
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 32) >> 32) << 16;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[20];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x150c8c)) // sceVif1PkAddGsAD
            return;
    L150c8c:
        f[22] = 0;
        r[22] = {};
        goto L150dfc;
    L150c9c:
        f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7e68), f[22]);
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        f[21] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[12] = f[21];
        if (call.callGuest(8, 0x11d6b0, 0x150cc0)) // cosf
            return;
    L150cc0:
        f[20] = f[0];
        f[12] = f[21];
        if (call.callGuest(8, 0x11d8a0, 0x150cd0)) // sinf
            return;
    L150cd0:
        f[21] = f[0];
        r[2].ud[0] = 1;
        if (r[30].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = r[22].ud[0] & 0x1;
            if (sd(r[22].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x2);
                }
            }
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[20] = bozo::fmul(call.ctx, f[20], gpWord(call, -0x7f7c));
                f[0] = gpWord(call, -0x7e90);
                f[21] = bozo::fmul(call.ctx, f[21], f[0]);
            }
        }
        f[0] = 0x3f800000;
        f[20] = bozo::fadd(call.ctx, f[20], f[0]);
        f[21] = bozo::fadd(call.ctx, f[21], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[20], bozo::ps2f::fromInt(r[17].uw[0])), f[0]);
        f[21] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[21], bozo::ps2f::fromInt(r[16].uw[0])), f[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x150d68)) // fptosi
            return;
    L150d68:
        r[21] = r[2];
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x150d78)) // fptosi
            return;
    L150d78:
        r[21].ud[0] = sx(r[21].uw[0] + r[19].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(sd(sx((r[21].uw[0] << 4) + 0x6c00) << 32) >> 32);
        r[2].ud[0] = static_cast<uint64_t>(sd(sx(((r[2].uw[0] + (r[18].uw[0] - r[23].uw[0])) << 4) + 0x7900) << 32) >> 32) << 16;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[20];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x150dbc)) // sceVif1PkAddGsAD
            return;
    L150dbc:
        r[2].ud[0] = 1;
        if (r[30].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = sx(r[22].uw[0] << 2);
            r[2].ud[0] = 0x1d00000;
            r[2].ud[0] = sx(0x1cf8ff0u + r[3].uw[0]);
            f[0] = DC_ELEMENT(RandTable, values, call.ram, r[2].uw[0]);
            f[22] = bozo::fadd(call.ctx, f[22], f[0]);
        }
        else
        {
            r[2].ud[0] = 0x40800000;
            f[0] = r[2].uw[0];
            f[22] = bozo::fadd(call.ctx, f[22], f[0]);
        }
        r[22].ud[0] = sx(r[22].uw[0] + 0x1);
    L150dfc:
        r[2].ud[0] = 0x43000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[22], f[0]);
            call.leaveCondition(c);
            if (c)
            {
                if (call.checkpoint(32, 0x150c9c))
                    return;
                goto L150c9c;
            }
        }
        f[20] = 0x3f800000;
        f[21] = 0;
        r[2].ud[0] = 1;
        if (r[30].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = r[22].ud[0] & 0x1;
            if (sd(r[22].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x2);
                }
            }
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[20] = bozo::fmul(call.ctx, f[20], gpWord(call, -0x7f7c));
                f[0] = gpWord(call, -0x7e90);
                f[21] = bozo::fmul(call.ctx, f[21], f[0]);
            }
        }
        f[0] = 0x3f800000;
        f[20] = bozo::fadd(call.ctx, f[20], f[0]);
        f[21] = bozo::fadd(call.ctx, f[21], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[20], bozo::ps2f::fromInt(r[17].uw[0])), f[0]);
        f[21] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[21], bozo::ps2f::fromInt(r[16].uw[0])), f[0]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x150eb8)) // fptosi
            return;
    L150eb8:
        r[21] = r[2];
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x150ec8)) // fptosi
            return;
    L150ec8:
        r[21].ud[0] = sx(r[21].uw[0] + r[19].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(sd(sx((r[21].uw[0] << 4) + 0x6c00) << 32) >> 32);
        r[2].ud[0] = static_cast<uint64_t>(sd(sx(((r[2].uw[0] + (r[18].uw[0] - r[23].uw[0])) << 4) + 0x7900) << 32) >> 32) << 16;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[20];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x150f0c)) // sceVif1PkAddGsAD
            return;
    L150f0c:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x150bb0, 0x150c1c, 0x150c40, 0x150c8c, 0x150cc0, 0x150cd0, 0x150d68, 0x150d78, 0x150dbc, 0x150c9c,
               0x150eb8, 0x150ec8, 0x150f0c);
    DC_REPLACED(0x150bb0);

    // ClsMes::MakeFukidashi_sub(sceVif1Packet *, int): it calls sceVif1PkAddGsAD, LinerInterpolation, fptosi, DrawMaru,
    // cosf, sinf.
    DC_ROUTINE(0x150f50, "MakeFukidashi_sub__6ClsMesFP13sceVif1Packeti", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xb0}, {30, 0xa0}, {23, 0x90}, {22, 0x80},
                                                                    {21, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x151044: goto L151044;
        case 0x151094: goto L151094;
        case 0x1510b8: goto L1510b8;
        case 0x1510d4: goto L1510d4;
        case 0x1510e0: goto L1510e0;
        case 0x151100: goto L151100;
        case 0x15110c: goto L15110c;
        case 0x151120: goto L151120;
        case 0x151178: goto L151178;
        case 0x15119c: goto L15119c;
        case 0x1511d4: goto L1511d4;
        case 0x1511f8: goto L1511f8;
        case 0x151244: goto L151244;
        case 0x151130: goto L151130;
        case 0x151290: goto L151290;
        case 0x15129c: goto L15129c;
        case 0x1512bc: goto L1512bc;
        case 0x1512c8: goto L1512c8;
        case 0x1512e8: goto L1512e8;
        case 0x1512f8: goto L1512f8;
        case 0x151324: goto L151324;
        case 0x151338: goto L151338;
        case 0x15134c: goto L15134c;
        case 0x151380: goto L151380;
        case 0x1513ac: goto L1513ac;
        case 0x1513e4: goto L1513e4;
        case 0x1513f4: goto L1513f4;
        case 0x151410: goto L151410;
        case 0x15143c: goto L15143c;
        case 0x151460: goto L151460;
        case 0x15146c: goto L15146c;
        case 0x15148c: goto L15148c;
        case 0x151498: goto L151498;
        case 0x1514bc: goto L1514bc;
        case 0x1514e0: goto L1514e0;
        case 0x1514ec: goto L1514ec;
        case 0x1514fc: goto L1514fc;
        case 0x15154c: goto L15154c;
        case 0x151580: goto L151580;
        case 0x151590: goto L151590;
        case 0x1515fc: goto L1515fc;
        case 0x15160c: goto L15160c;
        case 0x151650: goto L151650;
        case 0x15155c: goto L15155c;
        case 0x1516e8: goto L1516e8;
        case 0x1516f8: goto L1516f8;
        case 0x15173c: goto L15173c;
        case 0x151788: goto L151788;
        case 0x151794: goto L151794;
        case 0x1517c8: goto L1517c8;
        case 0x1517d4: goto L1517d4;
        case 0x151804: goto L151804;
        case 0x151820: goto L151820;
        case 0x15182c: goto L15182c;
        case 0x15184c: goto L15184c;
        case 0x151858: goto L151858;
        case 0x151888: goto L151888;
        case 0x1518b0: goto L1518b0;
        case 0x1518d4: goto L1518d4;
        case 0x1518f0: goto L1518f0;
        case 0x1518fc: goto L1518fc;
        case 0x15191c: goto L15191c;
        case 0x151928: goto L151928;
        case 0x151968: goto L151968;
        case 0x151984: goto L151984;
        case 0x151990: goto L151990;
        case 0x1519b0: goto L1519b0;
        case 0x1519bc: goto L1519bc;
        case 0x1519fc: goto L1519fc;
        case 0x151a18: goto L151a18;
        case 0x151a24: goto L151a24;
        case 0x151a44: goto L151a44;
        case 0x151a50: goto L151a50;
        case 0x151a90: goto L151a90;
        default: break;
        }
        call.open(0x160, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[22] = r[6];
        r[18].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(ClsMes, centerY, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[18] = r[2];
        }
        r[2].ud[0] = sx(DC_FIELD(ClsMes, tailOn, call.ram, r[21].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(ClsMes, tailCorner0Y, call.ram, r[21].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[18] = r[2];
            }
            r[2].ud[0] = sx(DC_FIELD(ClsMes, tailCorner1Y, call.ram, r[21].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[18] = r[2];
            }
            r[4].ud[0] = sx(DC_FIELD(ClsMes, tailTipY, call.ram, r[21].uw[0]));
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[18] = r[4];
            }
            r[3].ud[0] = sx(DC_FIELD(ClsMes, balloonShape, call.ram, r[21].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(r[4].uw[0] - 0x5);
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[18] = r[2];
                }
            }
        }
        f[1] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
        f[20] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(DC_FIELD(ClsMes, frameWidth, call.ram, r[21].uw[0])), f[1]);
        f[0] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, frameHeight, call.ram, r[21].uw[0]));
        f[21] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x253fa0;
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[3].ud[0] = 7;
        for (;;)
        {
        L151044:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x151044))
                return;
        }
        r[2].ud[0] = dword(call, r[5].uw[0]);
        dword(call, r[4].uw[0]) = r[2].ud[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, balloonShape, call.ram, r[21].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(sd(r[22].ud[0] << 32) >> 32) << 7;
            r[6].ud[0] = r[2].ud[0] | 0x145;
            r[4] = r[20];
            r[5] = {};
            if (call.callGuest(8, 0x121028, 0x151094)) // sceVif1PkAddGsAD
                return;
        L151094:
            r[4] = r[20];
            r[5].ud[0] = 1;
            r[3].ud[0] = r[5].ud[0] << 32;
            r[2].ud[0] = 0x80bf;
            r[2].ud[0] = (r[2].ud[0] << 16) | 0xbfbf;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            if (call.callGuest(8, 0x121028, 0x1510b8)) // sceVif1PkAddGsAD
                return;
        L1510b8:
            f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]));
            f[0] = DC_FIELD(ClsMes, frameX, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x1510d4)) // LinerInterpolation
                return;
        L1510d4:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x1510e0)) // fptosi
                return;
        L1510e0:
            word(call, call.sp() + 0xc8) = r[2].uw[0];
            f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]));
            f[0] = DC_FIELD(ClsMes, frameY, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x151100)) // LinerInterpolation
                return;
        L151100:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x15110c)) // fptosi
                return;
        L15110c:
            r[30] = r[2];
            r[1].ud[0] = 0x1d00000;
            f[12] = randTbl(call.ram).values[0];
            if (call.callGuest(8, 0x1110b0, 0x151120)) // fptosi
                return;
        L151120:
            r[23] = r[2];
            r[19] = {};
            goto L151248;
            for (;;)
            {
            L151130:
                r[2].ud[0] = r[23].ud[0] & 0x1;
                if (sd(r[23].ud[0]) < 0)
                {
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x2);
                    }
                }
                if (r[2].ud[0] != 0)
                {
                    f[1] = DC_MEMBER(MakeFukidashiSubFrame, points[0].x, call.ram, ((r[19].uw[0] << 3) + call.sp()) + 0xe0);
                    r[2].ud[0] = 0x3f800000;
                    f[0] = bozo::fsub(call.ctx, r[2].uw[0], f[1]);
                    f[12] = bozo::fmul(call.ctx, f[20], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x151178)) // fptosi
                        return;
                L151178:
                    r[16] = r[2];
                }
                else
                {
                    r[2].ud[0] = sx((r[19].uw[0] << 3) + call.sp());
                    f[0] = DC_MEMBER(MakeFukidashiSubFrame, points[0].x, call.ram, r[2].uw[0] + 0xe0);
                    f[12] = bozo::fmul(call.ctx, f[20], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x15119c)) // fptosi
                        return;
                L15119c:
                    r[16] = r[2];
                }
                r[1].ud[0] = sd(r[23].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    f[1] = DC_MEMBER(MakeFukidashiSubFrame, points[0].y, call.ram, ((r[19].uw[0] << 3) + call.sp()) + 0xe4);
                    r[2].ud[0] = 0x3f800000;
                    f[0] = bozo::fsub(call.ctx, r[2].uw[0], f[1]);
                    f[12] = bozo::fmul(call.ctx, f[21], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1511d4)) // fptosi
                        return;
                L1511d4:
                    r[17] = r[2];
                }
                else
                {
                    r[2].ud[0] = sx((r[19].uw[0] << 3) + call.sp());
                    f[0] = DC_MEMBER(MakeFukidashiSubFrame, points[0].y, call.ram, r[2].uw[0] + 0xe4);
                    f[12] = bozo::fmul(call.ctx, f[21], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1511f8)) // fptosi
                        return;
                L1511f8:
                    r[17] = r[2];
                }
                r[16].ud[0] = sx(r[16].uw[0] + word(call, call.sp() + 0xc8));
                r[17].ud[0] = sx((r[17].uw[0] + r[30].uw[0]) - r[18].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(sd(sx((r[16].uw[0] << 4) + 0x6c00) << 32) >> 32);
                r[2].ud[0] = static_cast<uint64_t>(sd(sx((r[17].uw[0] << 4) + 0x7900) << 32) >> 32) << 16;
                r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
                r[4] = r[20];
                r[5].ud[0] = 4;
                if (call.callGuest(8, 0x121028, 0x151244)) // sceVif1PkAddGsAD
                    return;
            L151244:
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L151248:
                r[3].ud[0] = sd(r[19].ud[0]) < 15 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x151130))
                    return;
            }
        }
        else
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L151444;
            }
            f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]));
            f[0] = DC_FIELD(ClsMes, frameX, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x151290)) // LinerInterpolation
                return;
        L151290:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x15129c)) // fptosi
                return;
        L15129c:
            r[16] = r[2];
            f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]));
            f[0] = DC_FIELD(ClsMes, frameY, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x1512bc)) // LinerInterpolation
                return;
        L1512bc:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x1512c8)) // fptosi
                return;
        L1512c8:
            r[17] = r[2];
            r[19].ud[0] = sx(DC_FIELD(ClsMes, balloonShape, call.ram, r[21].uw[0]));
            r[2].ud[0] = 1;
            if (r[19].ud[0] == r[2].ud[0])
            {
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x1512e8)) // fptosi
                    return;
            L1512e8:
                r[23] = r[2];
                f[12] = f[21];
                if (call.callGuest(8, 0x1110b0, 0x1512f8)) // fptosi
                    return;
            L1512f8:
                DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[22].ud[0];
                r[4] = r[20];
                r[5] = r[16];
                r[6] = r[17];
                r[7] = r[23];
                r[8] = r[2];
                r[9] = r[18];
                r[10].ud[0] = 0x20;
                r[11] = r[19];
                if (call.callGuest(8, 0x150bb0, 0x151324)) // DrawMaru
                    return;
            L151324:
                goto L15173c;
            }
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x151338)) // fptosi
                return;
        L151338:
            r[3].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
            r[23].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x15134c)) // fptosi
                return;
        L15134c:
            r[19].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
            f[2] = bozo::ps2f::fromInt(r[19].uw[0]);
            f[1] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
            r[2].ud[0] = 0x3fc00000;
            f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[1]);
            f[12] = bozo::fadd(call.ctx, f[2], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x151380)) // fptosi
                return;
        L151380:
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[22].ud[0];
            r[4] = r[20];
            r[5] = r[16];
            r[6] = r[17];
            r[7] = r[23];
            r[8] = r[2];
            r[9] = r[18];
            r[10].ud[0] = 0x20;
            r[11] = {};
            if (call.callGuest(8, 0x150bb0, 0x1513ac)) // DrawMaru
                return;
        L1513ac:
            f[1] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, cellH, call.ram, r[21].uw[0]));
            f[21] = bozo::fmul(call.ctx, 0x3fc00000u, f[1]);
            r[23].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[12] = bozo::fsub(call.ctx, f[0], f[21]);
            if (call.callGuest(8, 0x1110b0, 0x1513e4)) // fptosi
                return;
        L1513e4:
            r[17] = r[2];
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1513f4)) // fptosi
                return;
        L1513f4:
            r[30].ud[0] = sx(r[2].uw[0] - r[23].uw[0]);
            f[0] = bozo::ps2f::fromInt(r[19].uw[0]);
            f[12] = bozo::fadd(call.ctx, f[0], f[21]);
            if (call.callGuest(8, 0x1110b0, 0x151410)) // fptosi
                return;
        L151410:
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[22].ud[0];
            r[5].ud[0] = sx(r[16].uw[0] + r[23].uw[0]);
            r[4] = r[20];
            r[6] = r[17];
            r[7] = r[30];
            r[8] = r[2];
            r[9] = r[18];
            r[10].ud[0] = 0x20;
            r[11] = {};
            if (call.callGuest(8, 0x150bb0, 0x15143c)) // DrawMaru
                return;
        L15143c:
            goto L15173c;
        L151444:
            f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]));
            f[0] = DC_FIELD(ClsMes, frameX, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x151460)) // LinerInterpolation
                return;
        L151460:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x15146c)) // fptosi
                return;
        L15146c:
            r[16] = r[2];
            f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]));
            f[0] = DC_FIELD(ClsMes, frameY, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x15148c)) // LinerInterpolation
                return;
        L15148c:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x151498)) // fptosi
                return;
        L151498:
            r[17] = r[2];
            r[2].ud[0] = static_cast<uint64_t>(sd(r[22].ud[0] << 32) >> 32) << 7;
            r[6].ud[0] = r[2].ud[0] | 0x145;
            r[4] = r[20];
            r[5] = {};
            if (call.callGuest(8, 0x121028, 0x1514bc)) // sceVif1PkAddGsAD
                return;
        L1514bc:
            r[4] = r[20];
            r[5].ud[0] = 1;
            r[3].ud[0] = r[5].ud[0] << 32;
            r[2].ud[0] = 0x80bf;
            r[2].ud[0] = (r[2].ud[0] << 16) | 0xbfbf;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            if (call.callGuest(8, 0x121028, 0x1514e0)) // sceVif1PkAddGsAD
                return;
        L1514e0:
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1514ec)) // fptosi
                return;
        L1514ec:
            r[30] = r[2];
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x1514fc)) // fptosi
                return;
        L1514fc:
            word(call, call.sp() + 0xcc) = r[2].uw[0];
            r[19].ud[0] = sx(r[16].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(r[30].uw[0]) >> 1));
            r[3].ud[0] = static_cast<uint64_t>(sd(sx((r[19].uw[0] << 4) + 0x6c00) << 32) >> 32);
            r[2].ud[0] = sx((((r[17].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1)) - r[18].uw[0]) << 4) + 0x7900);
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0] << 32) >> 32) << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15154c)) // sceVif1PkAddGsAD
                return;
        L15154c:
            f[22] = 0;
            r[23] = {};
            goto L15166c;
        L15155c:
            f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7e68), f[22]);
            r[2].ud[0] = 0x43000000;
            f[0] = r[2].uw[0];
            f[21] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[12] = f[21];
            if (call.callGuest(8, 0x11d6b0, 0x151580)) // cosf
                return;
        L151580:
            f[20] = f[0];
            f[12] = f[21];
            if (call.callGuest(8, 0x11d8a0, 0x151590)) // sinf
                return;
        L151590:
            f[21] = f[0];
            word(call, call.sp() + 0xd0) = r[23].uw[0] << 2;
            r[2].ud[0] = 0x1d00000;
            r[3].ud[0] = 0x1cf90f0;
            f[0] = word(call, r[3].uw[0] + word(call, call.sp() + 0xd0));
            f[20] = bozo::fmul(call.ctx, f[20], f[0]);
            f[21] = bozo::fmul(call.ctx, f[21], f[0]);
            f[0] = 0x3f000000;
            f[20] = bozo::fadd(call.ctx, f[20], f[0]);
            f[21] = bozo::fadd(call.ctx, f[21], f[0]);
            f[20] = bozo::fmul(call.ctx, f[20], bozo::ps2f::fromInt(r[30].uw[0]));
            r[2].ud[0] = sx(word(call, call.sp() + 0xcc));
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[21] = bozo::fmul(call.ctx, f[21], f[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1515fc)) // fptosi
                return;
        L1515fc:
            r[19] = r[2];
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x15160c)) // fptosi
                return;
        L15160c:
            r[19].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(sd(sx((r[19].uw[0] << 4) + 0x6c00) << 32) >> 32);
            r[2].ud[0] = static_cast<uint64_t>(sd(sx(((r[2].uw[0] + (r[17].uw[0] - r[18].uw[0])) << 4) + 0x7900) << 32) >> 32) << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x151650)) // sceVif1PkAddGsAD
                return;
        L151650:
            r[2].ud[0] = 0x1d00000;
            r[3].ud[0] = 0x1cf8ff0;
            r[2].ud[0] = sx(r[3].uw[0] + word(call, call.sp() + 0xd0));
            f[0] = word(call, r[2].uw[0]);
            f[22] = bozo::fadd(call.ctx, f[22], f[0]);
            r[23].ud[0] = sx(r[23].uw[0] + 0x1);
        L15166c:
            r[2].ud[0] = 0x43000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[22], f[0]);
                call.leaveCondition(c);
                if (c)
                {
                    if (call.checkpoint(32, 0x15155c))
                        return;
                    goto L15155c;
                }
            }
            r[1].ud[0] = 0x1d00000;
            f[0] = randTbl2(call.ram).values[0];
            f[20] = bozo::fmul(call.ctx, 0x3f800000u, f[0]);
            f[21] = bozo::fmul(call.ctx, 0u, f[0]);
            f[0] = 0x3f000000;
            f[20] = bozo::fadd(call.ctx, f[20], f[0]);
            f[21] = bozo::fadd(call.ctx, f[21], f[0]);
            f[20] = bozo::fmul(call.ctx, f[20], bozo::ps2f::fromInt(r[30].uw[0]));
            r[2].ud[0] = sx(word(call, call.sp() + 0xcc));
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[21] = bozo::fmul(call.ctx, f[21], f[0]);
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1516e8)) // fptosi
                return;
        L1516e8:
            r[19] = r[2];
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x1516f8)) // fptosi
                return;
        L1516f8:
            r[19].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(sd(sx((r[19].uw[0] << 4) + 0x6c00) << 32) >> 32);
            r[2].ud[0] = static_cast<uint64_t>(sd(sx(((r[2].uw[0] + (r[17].uw[0] - r[18].uw[0])) << 4) + 0x7900) << 32) >> 32) << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x15173c)) // sceVif1PkAddGsAD
                return;
        }
    L15173c:
        r[3].ud[0] = sx(DC_FIELD(ClsMes, tailOn, call.ram, r[21].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(ClsMes, balloonShape, call.ram, r[21].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(DC_FIELD(ClsMes, tailBaseX, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] + DC_FIELD(ClsMes, tailTipX, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                f[0] = r[2].uw[0];
                f[13] = bozo::ps2f::fromInt(f[0]);
                f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x14c600, 0x151788)) // LinerInterpolation
                    return;
            L151788:
                f[12] = f[0];
                if (call.callGuest(8, 0x1110b0, 0x151794)) // fptosi
                    return;
            L151794:
                r[16] = r[2];
                f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(DC_FIELD(ClsMes, tailBaseY, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] + DC_FIELD(ClsMes, tailTipY, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                f[0] = r[2].uw[0];
                f[13] = bozo::ps2f::fromInt(f[0]);
                f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x14c600, 0x1517c8)) // LinerInterpolation
                    return;
            L1517c8:
                f[12] = f[0];
                if (call.callGuest(8, 0x1110b0, 0x1517d4)) // fptosi
                    return;
            L1517d4:
                r[17] = r[2];
                DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[22].ud[0];
                r[5].ud[0] = sx(r[16].uw[0] - 0xa);
                r[6].ud[0] = sx(r[17].uw[0] - 0xa);
                r[4] = r[20];
                r[7].ud[0] = 0x14;
                r[8] = r[7];
                r[9] = r[18];
                r[10].ud[0] = 0x20;
                r[11] = {};
                if (call.callGuest(8, 0x150bb0, 0x151804)) // DrawMaru
                    return;
            L151804:
                f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]));
                f[0] = DC_FIELD(ClsMes, tailTipX, call.ram, r[21].uw[0]);
                f[13] = bozo::ps2f::fromInt(f[0]);
                f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x14c600, 0x151820)) // LinerInterpolation
                    return;
            L151820:
                f[12] = f[0];
                if (call.callGuest(8, 0x1110b0, 0x15182c)) // fptosi
                    return;
            L15182c:
                r[16] = r[2];
                f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]));
                f[0] = DC_FIELD(ClsMes, tailTipY, call.ram, r[21].uw[0]);
                f[13] = bozo::ps2f::fromInt(f[0]);
                f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
                if (call.callGuest(8, 0x14c600, 0x15184c)) // LinerInterpolation
                    return;
            L15184c:
                f[12] = f[0];
                if (call.callGuest(8, 0x1110b0, 0x151858)) // fptosi
                    return;
            L151858:
                r[17] = r[2];
                DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[22].ud[0];
                r[5].ud[0] = sx(r[16].uw[0] - 0x5);
                r[6].ud[0] = sx(r[17].uw[0] - 0x5);
                r[4] = r[20];
                r[7].ud[0] = 0xa;
                r[8] = r[7];
                r[9] = r[18];
                r[10].ud[0] = 0x20;
                r[11] = {};
                if (call.callGuest(8, 0x150bb0, 0x151888)) // DrawMaru
                    return;
            L151888:
                goto L151a90;
            }
            r[2].ud[0] = static_cast<uint64_t>(sd(r[22].ud[0] << 32) >> 32) << 7;
            r[6].ud[0] = r[2].ud[0] | 0x143;
            r[4] = r[20];
            r[5] = {};
            if (call.callGuest(8, 0x121028, 0x1518b0)) // sceVif1PkAddGsAD
                return;
        L1518b0:
            r[4] = r[20];
            r[5].ud[0] = 1;
            r[3].ud[0] = r[5].ud[0] << 32;
            r[2].ud[0] = 0x80bf;
            r[2].ud[0] = (r[2].ud[0] << 16) | 0xbfbf;
            r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
            if (call.callGuest(8, 0x121028, 0x1518d4)) // sceVif1PkAddGsAD
                return;
        L1518d4:
            f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]));
            f[0] = DC_FIELD(ClsMes, tailTipX, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x1518f0)) // LinerInterpolation
                return;
        L1518f0:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x1518fc)) // fptosi
                return;
        L1518fc:
            r[16] = r[2];
            f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]));
            f[0] = DC_FIELD(ClsMes, tailTipY, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x15191c)) // LinerInterpolation
                return;
        L15191c:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x151928)) // fptosi
                return;
        L151928:
            r[17] = r[2];
            r[17].ud[0] = sx(r[17].uw[0] - r[18].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(sd(sx((r[16].uw[0] << 4) + 0x6c00) << 32) >> 32);
            r[2].ud[0] = static_cast<uint64_t>(sd(sx((r[17].uw[0] << 4) + 0x7900) << 32) >> 32) << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x151968)) // sceVif1PkAddGsAD
                return;
        L151968:
            f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]));
            f[0] = DC_FIELD(ClsMes, tailCorner0X, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x151984)) // LinerInterpolation
                return;
        L151984:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x151990)) // fptosi
                return;
        L151990:
            r[16] = r[2];
            f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]));
            f[0] = DC_FIELD(ClsMes, tailCorner0Y, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x1519b0)) // LinerInterpolation
                return;
        L1519b0:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x1519bc)) // fptosi
                return;
        L1519bc:
            r[17] = r[2];
            r[17].ud[0] = sx(r[17].uw[0] - r[18].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(sd(sx((r[16].uw[0] << 4) + 0x6c00) << 32) >> 32);
            r[2].ud[0] = static_cast<uint64_t>(sd(sx((r[17].uw[0] << 4) + 0x7900) << 32) >> 32) << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x1519fc)) // sceVif1PkAddGsAD
                return;
        L1519fc:
            f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerX, call.ram, r[21].uw[0]));
            f[0] = DC_FIELD(ClsMes, tailCorner1X, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x151a18)) // LinerInterpolation
                return;
        L151a18:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x151a24)) // fptosi
                return;
        L151a24:
            r[16] = r[2];
            f[12] = bozo::ps2f::fromInt(DC_FIELD(ClsMes, centerY, call.ram, r[21].uw[0]));
            f[0] = DC_FIELD(ClsMes, tailCorner1Y, call.ram, r[21].uw[0]);
            f[13] = bozo::ps2f::fromInt(f[0]);
            f[14] = DC_FIELD(ClsMes, fade, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x14c600, 0x151a44)) // LinerInterpolation
                return;
        L151a44:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x151a50)) // fptosi
                return;
        L151a50:
            r[17] = r[2];
            r[17].ud[0] = sx(r[17].uw[0] - r[18].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(sd(sx((r[16].uw[0] << 4) + 0x6c00) << 32) >> 32);
            r[2].ud[0] = static_cast<uint64_t>(sd(sx((r[17].uw[0] << 4) + 0x7900) << 32) >> 32) << 16;
            r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
            r[4] = r[20];
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x121028, 0x151a90)) // sceVif1PkAddGsAD
                return;
        }
    L151a90:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10);
        call.close(0x160, saves);
    }
    DC_RESUMES(0x150f50, 0x151044, 0x151094, 0x1510b8, 0x1510d4, 0x1510e0, 0x151100, 0x15110c, 0x151120, 0x151178,
               0x15119c, 0x1511d4, 0x1511f8, 0x151244, 0x151130, 0x151290, 0x15129c, 0x1512bc, 0x1512c8, 0x1512e8,
               0x1512f8, 0x151324, 0x151338, 0x15134c, 0x151380, 0x1513ac, 0x1513e4, 0x1513f4, 0x151410, 0x15143c,
               0x151460, 0x15146c, 0x15148c, 0x151498, 0x1514bc, 0x1514e0, 0x1514ec, 0x1514fc, 0x15154c, 0x151580,
               0x151590, 0x1515fc, 0x15160c, 0x151650, 0x15155c, 0x1516e8, 0x1516f8, 0x15173c, 0x151788, 0x151794,
               0x1517c8, 0x1517d4, 0x151804, 0x151820, 0x15182c, 0x15184c, 0x151858, 0x151888, 0x1518b0, 0x1518d4,
               0x1518f0, 0x1518fc, 0x15191c, 0x151928, 0x151968, 0x151984, 0x151990, 0x1519b0, 0x1519bc, 0x1519fc,
               0x151a18, 0x151a24, 0x151a44, 0x151a50, 0x151a90);
    DC_REPLACED(0x150f50);
}
