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
        int numbers, strlen2, i, n, n2, n3;
        if (!self->numberZero && !self->numbers[a1])
            return;
        if (self->numberSigned)
        {
            numbers = self->numbers[a1];
            if (numbers > 0)
            {
                sprintf(int(frame + 0x60), int(0x299a68), numbers, a3);
                goto L1;
            }
        }
        sprintf(int(frame + 0x60), int(0x299a70), int(self->numbers[a1]), a3);
    L1:
        strlen2 = strlen(frame + 0x60);
        i = 0;
        for (;;)
        {
            if (i >= strlen2)
                return;
            loopTurned();
            n = -1;
            n2 = int8_t(*Pointer<uint8_t>(i + (frame + 0) + 96));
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
                    n3 = int(self->cellW) >> 2;
                    *Pointer<uint32_t>(a2) += n3 * 3;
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
        int number, strlen2, i, n, n2, n3;
        if (!self->numberZero && !self->number)
            return;
        if (self->numberSigned)
        {
            number = self->number;
            if (number > 0)
            {
                sprintf(int(frame + 0x60), int(0x299a68), number);
                goto L1;
            }
        }
        sprintf(int(frame + 0x60), int(0x299a70), int(self->number));
    L1:
        strlen2 = strlen(frame + 0x60);
        i = 0;
        for (;;)
        {
            if (i >= strlen2)
                return;
            loopTurned();
            n = -1;
            n2 = int8_t(*Pointer<uint8_t>(i + (frame + 0) + 96));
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
                    n3 = int(self->cellW) >> 2;
                    *Pointer<uint32_t>(a1) += n3 * 3;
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
        int textLineDataTop, n, n2, n3, i, i2, i3, n4, lineChars, lineWidth;
        int number, n5, n6, n7, numbers, n8, n9, n10, nameLen, gaijiW;
        int lineChars2, lineWidth2, mesLen_system, lineChars3, lineWidth3;
        if (!self->textBuf)
            return;
        textLineDataTop = ClsMes_GetTextLineDataTop(self, a1);
        if (!textLineDataTop)
            return;
        n = a2.address + 4;
        n2 = a2.address + 8;
        n3 = a2.address + 12;
        a2->columns = 0;
        a2->rows = 0;
        a2->widthPx = 0;
        a2->heightPx = 0;
        Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8) = 0;
        i = 0;
        Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac) = 0;
        i2 = 0;
        i3 = 0;
        for (;;)
        {
            i3++;
            n4 = int16_t(*Pointer<uint16_t>(textLineDataTop));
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
                            lineChars = Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8);
                            if (int(a2->columns) < lineChars)
                                a2->columns = lineChars;
                            Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac) += n4 + 1792;
                            lineWidth = Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac);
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
                                if (self->numberSigned)
                                {
                                    number = self->number;
                                    if (number > 0)
                                    {
                                        sprintf(int(frame + 0xa0), int(0x299a68), number);
                                        goto L1;
                                    }
                                }
                                sprintf(int(frame + 0xa0), int(0x299a70), int(self->number));
                            L1:
                                if (self->numberNarrow)
                                {
                                    n5 = strlen(frame + 0xa0) - 1;
                                    n6 = int(self->cellW) >> 2;
                                    NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n2, n6 * 3, n5);
                                    loopTurned();
                                }
                                else
                                {
                                    n7 = strlen(frame + 0xa0) - 1;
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
                                if (self->numberSigned)
                                {
                                    numbers = self->numbers[-1030 - n4];
                                    if (numbers > 0)
                                    {
                                        sprintf(int(frame + 0x120), int(0x299a68), numbers);
                                        goto L2;
                                    }
                                }
                                sprintf(int(frame + 0x120), int(0x299a70), int(self->numbers[-1030 - n4]));
                            L2:
                                if (self->numberNarrow)
                                {
                                    n8 = strlen(frame + 0x120) - 1;
                                    n9 = int(self->cellW) >> 2;
                                    NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n2, n9 * 3, n8);
                                    loopTurned();
                                }
                                else
                                {
                                    n10 = strlen(frame + 0x120) - 1;
                                    NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n2, self->cellW, n10);
                                    loopTurned();
                                }
                            }
                        }
                        else if (uint32_t(n4 + 1029) >= 4 && uint32_t(n4 + 1041) >= 4)
                        {
                            if (n4 >= -1286 && n4 < -1280)
                            {
                                nameLen = ClsMes_GetNameLen(self, n4 + 1286);
                                NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n2, self->cellW, nameLen);
                                loopTurned();
                            }
                            else if (n4 >= -768 && n4 < -611)
                            {
                                Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8) += *Pointer<uint32_t>((n4 << 5) + 0x2589ec);
                                gaijiW = int16_t(ClsMes_GetGaijiW(self, n4));
                                Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac) += gaijiW;
                                lineChars2 = Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8);
                                if (int(a2->columns) < lineChars2)
                                    a2->columns = lineChars2;
                                lineWidth2 = Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac);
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
                            mesLen_system = ClsMes_GetMesLen_system(self, n4);
                            NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n2, self->cellW, mesLen_system);
                            loopTurned();
                        }
                    }
                    else
                    {
                        Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8)++;
                        lineChars3 = Member(NeedMesWinWHFrame, lineChars, frame + 0x1a8);
                        if (int(a2->columns) < lineChars3)
                            a2->columns = lineChars3;
                        if (int(self->extraH) < 0 && int(self->extraW) < 0)
                            Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac) += self->cellW;
                        else
                            Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac) += self->extraW;
                        lineWidth3 = Member(NeedMesWinWHFrame, lineWidth, frame + 0x1ac);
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
        memset(glyphBuf, 0, 256);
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
    DC_FUNCTION(0x150650, "MakeMesTexture__6ClsMesFi", void, ClsMes_MakeMesTexture, (Pointer<ClsMes> self, int a1))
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
            self->frameWidth = cellW * 14;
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
        if (!ClsMes_MakeMesWinTbl(self, a1))
            return;
        self->lineCount = self->winTblCount;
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
    DC_FUNCTION(0x152ee0, "DrawGaijiFont__6ClsMesFP8CTextureiRC8CRect<i>RC8CRect<i>ii", void, ClsMes_DrawGaijiFont, (Pointer<ClsMes> self, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xa0> frame;
        int n = a2 << 3;
        int n2 = n + self.address;
        Pointer<MesWinEntry> mesWinEntry(n2 + 196);
        int code = int16_t(Pointer<MesWinEntry>(n2 + 196)->code);
        if (code >= -768 && code < -735)
        {
            int alpha = self->alpha;
            if (alpha >= 128)
                alpha = 128;
            set2DSprite_Core(0, a1, a4, a3, 128, 128, 128, alpha & 255);
            return;
        }
        int colour = Member(MesWinEntry, colour, uint32_t(n + self.address + 202));
        int n3 = *Pointer<uint32_t>((colour << 2) + 0x253d90);
        int n4;
        int n5;
        int n6;
        if (n3 != 0x80bf3fbf)
        {
            if (n3 != 0x808f8f8f)
            {
                if (n3 != 0x8066cee7)
                {
                    if (n3 != 0xff304045)
                    {
                        if (n3 != 0x8040bd40)
                        {
                            if (n3 != 0x80bdbd40)
                            {
                                if (n3 != 0x8040bdbd)
                                {
                                    if (n3 != 0x80304045)
                                    {
                                        if (n3 != 0x80bfbfbf)
                                        {
                                            n4 = 40;
                                            n5 = 40;
                                            n6 = 32;
                                        }
                                        else
                                        {
                                            n4 = 95;
                                            n5 = 95;
                                            n6 = 95;
                                        }
                                    }
                                    else
                                    {
                                        n4 = 34;
                                        n5 = 32;
                                        n6 = 24;
                                    }
                                }
                                else
                                {
                                    n4 = 94;
                                    n5 = 94;
                                    n6 = 32;
                                }
                            }
                            else
                            {
                                n4 = 32;
                                n5 = 94;
                                n6 = 94;
                            }
                        }
                        else
                        {
                            n4 = 32;
                            n5 = 94;
                            n6 = 32;
                        }
                    }
                    else
                    {
                        n4 = 34;
                        n5 = 32;
                        n6 = 24;
                    }
                }
                else
                {
                    n4 = 115;
                    n5 = 103;
                    n6 = 51;
                }
            }
            else
            {
                n4 = 71;
                n5 = 71;
                n6 = 71;
            }
        }
        else
        {
            n4 = 95;
            n5 = 31;
            n6 = 95;
        }
        if ((colour & 255) == 255)
        {
            if (a6)
            {
                n6 = 34;
                n5 = 34;
                n4 = 127;
            }
            else
            {
                n6 = 17;
                n5 = 17;
                n4 = 64;
            }
        }
        if (a5 == 1)
        {
            n4 = (n4 << 1) & 255;
            n5 = (n5 << 1) & 255;
            n6 = (n6 << 1) & 255;
        }
        int alpha2 = self->alpha;
        if (alpha2 >= 128)
            alpha2 = 128;
        set2DSprite_Core(0, a1, a4, a3, n4, n5, n6, alpha2 & 255);
        int n7 = int16_t(mesWinEntry->code) + 644;
        if (uint32_t(n7) >= 33)
            return;
        jumpTable();
        int i;
        int n8;
        switch (n7)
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
            n8 = 180;
            break;
        case 1:
        case 11:
            i = 170;
            n8 = 200;
            break;
        case 2:
        case 6:
        case 31:
            return;
        case 7:
        case 12:
        case 16:
        case 21:
        case 25:
            i = 240;
            n8 = 180;
            break;
        case 9:
        case 14:
        case 18:
        case 23:
        case 27:
            i = 156;
            n8 = 200;
            break;
        case 20:
            i = 142;
            n8 = 200;
            break;
        default:
            i = 128;
            n8 = 200;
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
        Member(IntRect, y, frame + 0x94) = n8;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0xe)).bits;
        Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x14)).bits;
        set2DSprite_Core(0, a1, a4, frame + 0x90, n4, n5, n6, alpha3 & 255);
    }

    // int ClsMes::Myset2DSprite_Fuchi(sceVif1Packet *, CTexture *, ...): a sprite of the window's frame, into the
    // packet.
    DC_FUNCTION(0x150810, "Myset2DSprite_Fuchi__6ClsMesFP13sceVif1PacketP8CTextureiiiiiiii", void, ClsMes_Myset2DSprite_Fuchi, (Pointer<ClsMes> self, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10))
    {
        Frame<0x140> frame;
        int frameStyle = self->frameStyle;
        if (frameStyle == 4)
        {
            int alpha = self->alpha;
            if (alpha >= 128)
                alpha = 128;
            Pointer<IntRect>(frame + 0x110)->x = a7;
            Member(IntRect, y, frame + 0x114) = a8;
            Member(IntRect, w, frame + 0x118) = a9;
            Member(IntRect, h, frame + 0x11c) = a10;
            Pointer<IntRect>(frame + 0x100)->x = a3 + 1;
            Member(IntRect, y, frame + 0x104) = a4 + 1;
            Member(IntRect, w, frame + 0x108) = a5;
            Member(IntRect, h, frame + 0x10c) = a6;
            set2DSprite_Core(a1, a2, frame + 0x100, frame + 0x110, 64, 64, 64, alpha & 255);
            int alpha2 = self->alpha;
            if (alpha2 >= 128)
                alpha2 = 128;
            Pointer<IntRect>(frame + 0x130)->x = a7;
            Member(IntRect, y, frame + 0x134) = a8;
            Member(IntRect, w, frame + 0x138) = a9;
            Member(IntRect, h, frame + 0x13c) = a10;
            Pointer<IntRect>(frame + 0x120)->x = a3 + 2;
            Member(IntRect, y, frame + 0x124) = a4 + 2;
            Member(IntRect, w, frame + 0x128) = a5;
            Member(IntRect, h, frame + 0x12c) = a6;
            set2DSprite_Core(a1, a2, frame + 0x120, frame + 0x130, 0, 0, 0, alpha2 & 255);
            return;
        }
        if (frameStyle == 3)
        {
            int i = 0;
            for (;;)
            {
                int n = i * 24;
                int more = Member(MesFuchiPass, more, uint32_t(n + 0x253f34));
                if (more <= 0)
                    return;
                loopTurned();
                int alpha3 = self->alpha;
                if (alpha3 >= more)
                    alpha3 = more;
                Pointer<IntRect>(frame + 0xf0)->x = a7;
                Member(IntRect, y, frame + 0xf4) = a8;
                Member(IntRect, w, frame + 0xf8) = a9;
                Member(IntRect, h, frame + 0xfc) = a10;
                int n2 = a4 + Member(MesFuchiPass, dy, uint32_t(n + 0x253f24));
                Pointer<IntRect>(frame + 0xe0)->x = a3 + Pointer<MesFuchiPass>(n + 0x253f20)->dx;
                Member(IntRect, y, frame + 0xe4) = n2;
                Member(IntRect, w, frame + 0xe8) = a5;
                Member(IntRect, h, frame + 0xec) = a6;
                set2DSprite_Core(a1, a2, frame + 0xe0, frame + 0xf0, Member(MesFuchiPass, red, uint32_t(n + 2441000)), Member(MesFuchiPass, green, uint32_t(n + 0x253f2c)), Member(MesFuchiPass, blue, uint32_t(n + 0x253f30)), alpha3 & 255);
                i++;
            }
        }
        if (frameStyle == 2)
        {
            int alpha4 = self->alpha;
            if (alpha4 >= 64)
                alpha4 = 64;
            Pointer<IntRect>(frame + 0xd0)->x = a7;
            Member(IntRect, y, frame + 0xd4) = a8;
            Member(IntRect, w, frame + 0xd8) = a9;
            Member(IntRect, h, frame + 0xdc) = a10;
            Pointer<IntRect>(frame + 0xc0)->x = a3 + 1;
            Member(IntRect, y, frame + 0xc4) = a4 + 1;
            Member(IntRect, w, frame + 0xc8) = a5;
            Member(IntRect, h, frame + 0xcc) = a6;
            set2DSprite_Core(a1, a2, frame + 0xc0, frame + 0xd0, 0, 0, 0, alpha4 & 255);
            return;
        }
        if (frameStyle != 1)
            return;
        int alpha5 = self->alpha;
        if (alpha5 >= 64)
            alpha5 = 64;
        Pointer<IntRect>(frame + 0xb0)->x = a7;
        Member(IntRect, y, frame + 0xb4) = a8;
        Member(IntRect, w, frame + 0xb8) = a9;
        Member(IntRect, h, frame + 0xbc) = a10;
        Pointer<IntRect>(frame + 0xa0)->x = a3 + 1;
        Member(IntRect, y, frame + 0xa4) = a4 + 1;
        Member(IntRect, w, frame + 0xa8) = a5;
        Member(IntRect, h, frame + 0xac) = a6;
        set2DSprite_Core(a1, a2, frame + 0xa0, frame + 0xb0, 255, 255, 255, alpha5 & 255);
    }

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
    DC_FUNCTION(0x153310, "DrawMesWin__6ClsMesFv", void, ClsMes_DrawMesWin, (Pointer<ClsMes> self))
    {
        Frame<0x160> frame;
        World &w = world();
        int n, balloon, cols, n2, texture2, n3, n4, minWidth, minHeight, anchorMode;
        int texture22, texture23, blinkClut, n5, i, n6, texture24, pageStart, n7, n8;
        int code, n9, texU, glyphWidthMode, texV, width, height, cellH, n10, i2;
        int code2, i3, offsetY, n11, n12, x, y, n13, n14, cursorLine;
        int n15, n16, n17, cursorLine2, n18, i4, texture25, n19, alpha, texture26;
        int n20, alpha2, texture27, n21, alpha3;
        Pointer<MesWinEntry> mesWinEntry;
        if (int(self->mesId) < 0)
            return;
        CTextureManager_ReloadTexture(0x1c75870, 0, self->fontTexture);
        n = 0;
        balloon = self->balloon;
        if (balloon)
        {
            cols = self->cols;
            if (cols < 4)
                n = (int((4 - cols) * self->cellW)) >> 1;
        }
        n2 = 0;
        if (!balloon && self->centerText)
            n2 = int(self->cellH * (self->maxRows - self->rows)) >> 1;
        if (balloon)
        {
            ClsMes_MakeFukidashi(self, 0);
            texture2 = CTextureManager_GetTexture2(0x1c75870, 0x299a78, -1);
            setbilinear(1);
            ClsMes_DrawMesWin_sub(self, texture2, -1, -1, 0);
            ClsMes_DrawMesWin_sub(self, texture2, 1, -1, 0);
            ClsMes_DrawMesWin_sub(self, texture2, -1, 1, 0);
            ClsMes_DrawMesWin_sub(self, texture2, 1, 1, 0);
            ClsMes_DrawMesWin_sub(self, texture2, 5, 5, 0);
            ClsMes_DrawMesWin_sub(self, texture2, 0, 0, 1);
            if (self->fadeIn && asFloat(self->fade) < 1.0f)
                return;
        }
        else
        {
            self->fade = Float(1.0f).bits;
            if (self->fitToText)
            {
                n3 = self->cellW * self->cols + 32;
                n4 = self->cellH * self->rows + 28;
                minWidth = self->minWidth;
                if (minWidth > 0)
                    n3 = minWidth;
                minHeight = self->minHeight;
                if (minHeight > 0)
                    n4 = minHeight;
                *Pointer<uint32_t>(frame + 0x158) = self->x + n - 16;
                *Pointer<uint32_t>(frame + 0x15c) = self->y + n2 - 14;
                anchorMode = self->anchorMode;
                if (anchorMode > 0)
                {
                    Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(int(frame + 0x15c));
                    GetPos_AbsPosSet(16, 16, 608, 416, n3, n4, anchorMode, frame + 0x158, *Pointer<uint32_t>(frame + 0));
                    self->x = *Pointer<uint32_t>(frame + 0x158) - n + 16;
                    self->y = *Pointer<uint32_t>(frame + 0x15c) - n2 + 14;
                }
                if (!w.mesAbsDrawOff)
                {
                    texture22 = CTextureManager_GetTexture2(0x1c75870, 0x299b78, -1);
                    MyMenuHelpWinDraw(*Pointer<uint32_t>(frame + 0x158), *Pointer<uint32_t>(frame + 0x15c), n3, n4, 128, 0, 0, texture22);
                }
            }
        }
        ClsMes_MyTextureMake(self);
        texture23 = CTextureManager_GetTexture2(0x1c75870, 0x299b88, -1);
        blinkClut = self->blinkClut;
        if (!blinkClut)
            return;
        n5 = int(self->pageFrames) / 28;
        i = n5 & 1;
        if (n5 < 0 && i)
            i -= 2;
        if (i)
        {
            *Pointer<uint32_t>(blinkClut + 400) = 0x80222280;
            n6 = 0;
        }
        else
        {
            *Pointer<uint32_t>(blinkClut + 400) = 0x804444ff;
            n6 = 1;
        }
        SetClut(0, texture23, self->blinkClut);
        self->pageFrames++;
        texture24 = CTextureManager_GetTexture2(0x1c75870, 0x299b98, -1);
        setbilinear(0);
        set2DSprite_Start(0, texture24);
        for (pageStart = self->pageStart; turn(pageStart < int(self->entriesDone)); pageStart++)
        {
            if (!w.mesAbsDrawOff)
            {
                n7 = pageStart << 3;
                n8 = n7 + self.address;
                mesWinEntry = Pointer<MesWinEntry>(n8 + 196);
                code = int16_t(Pointer<MesWinEntry>(n8 + 196)->code);
                if (code >= -768 && code < -611)
                {
                    n9 = (code + 768) << 5;
                    texU = Member(GaijiGlyph, texU, uint32_t(n9 + 0x2529d4));
                    if (code >= -735 && code < -611)
                    {
                        glyphWidthMode = self->glyphWidthMode;
                        if (glyphWidthMode != 1)
                        {
                            if (glyphWidthMode == 2)
                                texU += 128;
                            else if (int(self->cellW) < 11)
                                texU += 128;
                        }
                    }
                    texV = Member(GaijiGlyph, texV, uint32_t(n9 + 0x2529d8));
                    width = Member(GaijiGlyph, width, uint32_t(n9 + 0x2529dc));
                    height = Member(GaijiGlyph, height, uint32_t(n9 + 0x2529e0));
                    cellH = self->cellH;
                    n10 = (cellH - height) >> 1;
                    i2 = ((int(self->cellW * Member(GaijiGlyph, cells, uint32_t(n9 + 0x2529ec)) - width)) >> 1) + Member(GaijiGlyph, offsetX, uint32_t(n9 + 0x2529e4));
                    if (self->shiftPunct)
                    {
                        code2 = Pointer<GaijiGlyph>(n9 + 0x2529d0)->code;
                        if (code2 == -701 || code2 == -698)
                            i2 -= 3;
                    }
                    i3 = n10 + Member(GaijiGlyph, offsetY, uint32_t(n9 + 0x2529e8));
                    if (cellH == 20)
                        i3++;
                    offsetY = int16_t(Member(MesWinEntry, offsetY, uint32_t(n7 + self.address + 200)));
                    n11 = offsetY / cellH;
                    n12 = (n11 << 3) + self.address;
                    x = Pointer<MesLinePos>(n12 + 5968)->x;
                    if (x >= 0)
                    {
                        y = Member(MesLinePos, y, uint32_t(n12 + 5972));
                        if (y >= 0)
                        {
                            n13 = offsetY + y + i3;
                            n14 = int16_t(Member(MesWinEntry, offsetX, uint32_t(n7 + self.address + 198))) + x + i2;
                            Pointer<IntRect>(frame + 0xd0)->x = n14;
                            Member(IntRect, y, frame + 0xd4) = n13 - n11 * cellH;
                            Member(IntRect, w, frame + 0xd8) = width;
                            Member(IntRect, h, frame + 0xdc) = height;
                            Pointer<IntRect>(frame + 0xe0)->x = texU;
                            Member(IntRect, y, frame + 0xe4) = texV;
                            Member(IntRect, w, frame + 0xe8) = width;
                            Member(IntRect, h, frame + 0xec) = height;
                            if (int16_t(mesWinEntry->code) >= -735)
                            {
                                Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(texV);
                                Member(StackArgs, arg10, frame + 0x8) = uint64_t(width);
                                Member(StackArgs, arg11, frame + 0x10) = uint64_t(height);
                                ClsMes_Myset2DSprite_Fuchi(self, 0, texture24, n14, n13 - n11 * self->cellH, width, height, texU, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8), *Pointer<uint32_t>(frame + 0x10));
                            }
                            cursorLine = self->cursorLine;
                            if (cursorLine < 0)
                            {
                                ClsMes_DrawGaijiFont(self, texture24, pageStart, frame + 0xe0, frame + 0xd0, 0, n6);
                                goto L1;
                            }
                            if (self->cursorOnly == 1)
                            {
                                if (n11 == cursorLine)
                                {
                                    ClsMes_DrawGaijiFont(self, texture24, pageStart, frame + 0xe0, frame + 0xd0, 1, n6);
                                    goto L1;
                                }
                                ClsMes_DrawGaijiFont(self, texture24, pageStart, frame + 0xe0, frame + 0xd0, 0, n6);
                                goto L1;
                            }
                            if (n11 == cursorLine)
                            {
                                ClsMes_DrawGaijiFont(self, texture24, pageStart, frame + 0xe0, frame + 0xd0, 0, n6);
                                goto L1;
                            }
                            ClsMes_DrawGaijiFont(self, texture24, pageStart, frame + 0xe0, frame + 0xd0, 1, n6);
                            goto L1;
                        }
                    }
                    n15 = offsetY + self->y;
                    n16 = n + (int16_t(Member(MesWinEntry, offsetX, uint32_t(n7 + self.address + 198))) + self->x + i2);
                    Pointer<IntRect>(frame + 0xb0)->x = n16;
                    n17 = n2 + (n15 + i3) - 3;
                    Member(IntRect, y, frame + 0xb4) = n17;
                    Member(IntRect, w, frame + 0xb8) = width;
                    Member(IntRect, h, frame + 0xbc) = height;
                    Pointer<IntRect>(frame + 0xc0)->x = texU;
                    Member(IntRect, y, frame + 0xc4) = texV;
                    Member(IntRect, w, frame + 0xc8) = width;
                    Member(IntRect, h, frame + 0xcc) = height;
                    if (int16_t(mesWinEntry->code) >= -735)
                    {
                        Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(texV);
                        Member(StackArgs, arg10, frame + 0x8) = uint64_t(width);
                        Member(StackArgs, arg11, frame + 0x10) = uint64_t(height);
                        ClsMes_Myset2DSprite_Fuchi(self, 0, texture24, n16, n17, width, height, texU, *Pointer<uint32_t>(frame + 0), *Pointer<uint32_t>(frame + 0x8), *Pointer<uint32_t>(frame + 0x10));
                    }
                    cursorLine2 = self->cursorLine;
                    if (cursorLine2 < 0)
                        ClsMes_DrawGaijiFont(self, texture24, pageStart, frame + 0xc0, frame + 0xb0, 0, n6);
                    else if (self->cursorOnly == 1)
                    {
                        if (n11 == cursorLine2)
                            ClsMes_DrawGaijiFont(self, texture24, pageStart, frame + 0xc0, frame + 0xb0, 1, n6);
                        else
                            ClsMes_DrawGaijiFont(self, texture24, pageStart, frame + 0xc0, frame + 0xb0, 0, n6);
                    }
                    else if (n11 == cursorLine2)
                        ClsMes_DrawGaijiFont(self, texture24, pageStart, frame + 0xc0, frame + 0xb0, 0, n6);
                    else
                        ClsMes_DrawGaijiFont(self, texture24, pageStart, frame + 0xc0, frame + 0xb0, 1, n6);
                }
            }
        L1:
            ;
        }
        set2DSprite_End(0, texture24);
        if (self->endCursor && ((int(self->entriesDone) >= int(self->lineCount) && int(self->cursorLine) < 0) || self->pageEnd))
        {
            n18 = int(self->pageFrames) >> 4;
            i4 = n18 & 1;
            if (n18 < 0 && i4)
                i4 -= 2;
            if (i4)
            {
                texture25 = CTextureManager_GetTexture2(0x1c75870, 0x299ba0, -1);
                n19 = self->y + self->cellH * self->rows;
                Pointer<IntRect>(frame + 0xf0)->x = self->x + (int(self->cellW * self->cols) >> 1) - 8 + n;
                Member(IntRect, y, frame + 0xf4) = n19 + n2;
                Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x10)).bits;
                Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x10)).bits;
                Pointer<IntRect>(frame + 0x100)->x = 0;
                Member(IntRect, y, frame + 0x104) = 0;
                Member(IntRect, w, frame + 0x108) = Float(Float::raw(0x10)).bits;
                Member(IntRect, h, frame + 0x10c) = Float(Float::raw(0x10)).bits;
                if (!w.mesAbsDrawOff)
                {
                    alpha = self->alpha;
                    if (alpha >= 128)
                        alpha = 128;
                    set2DSprite3(0, texture25, frame + 0xf0, frame + 0x100, alpha & 255);
                }
            }
        }
        if (self->bottomMark)
        {
            texture26 = CTextureManager_GetTexture2(0x1c75870, 0x299ba0, -1);
            n20 = self->y + self->cellH * self->rows;
            Pointer<IntRect>(frame + 0x110)->x = self->x + (int(self->cellW * self->cols) >> 1) - 8 + n;
            Member(IntRect, y, frame + 0x114) = n20 + n2;
            Member(IntRect, w, frame + 0x118) = Float(Float::raw(0x10)).bits;
            Member(IntRect, h, frame + 0x11c) = Float(Float::raw(0x10)).bits;
            Pointer<IntRect>(frame + 0x120)->x = 0;
            Member(IntRect, y, frame + 0x124) = 0;
            Member(IntRect, w, frame + 0x128) = Float(Float::raw(0x10)).bits;
            Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x10)).bits;
            if (!w.mesAbsDrawOff)
            {
                alpha2 = self->alpha;
                if (alpha2 >= 128)
                    alpha2 = 128;
                set2DSprite3(0, texture26, frame + 0x110, frame + 0x120, alpha2 & 255);
            }
        }
        if (int(self->cursorLine) < 0)
        {
            self->cursorY = 0;
            return;
        }
        texture27 = CTextureManager_GetTexture2(0x1c75870, 0x299b98, -1);
        self->cursorY = int(self->cursorY + self->cellH * self->cursorLine) >> 1;
        n21 = self->cursorY + self->y;
        Pointer<IntRect>(frame + 0x130)->x = self->x - 36 + n;
        Member(IntRect, y, frame + 0x134) = n21 - 4 + n2;
        Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x20)).bits;
        Pointer<IntRect>(frame + 0x140)->x = Float(Float::raw(0x60)).bits;
        Member(IntRect, y, frame + 0x144) = Float(Float::raw(0x60)).bits;
        Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x20)).bits;
        if (w.mesAbsDrawOff)
            return;
        alpha3 = self->alpha;
        if (alpha3 >= 128)
            alpha3 = 128;
        set2DSprite3(0, texture27, frame + 0x130, frame + 0x140, alpha3 & 255);
    }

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
    DC_FUNCTION(0x14c690, "RollPos__FPfPffPf", void, RollPos, (Pointer<FVector> a0, Pointer<FVector> a1, Float a2, Pointer<FVector> a3))
    {
        Float x = asFloat(a0->x);
        Float y = asFloat(a0->y);
        Float x2 = asFloat(a1->x);
        Float y2 = asFloat(a1->y);
        uint64_t cos2 = cos(fptodp(a2));
        Float f = x2 - x;
        uint64_t dpmul2 = dpmul(fptodp(f), cos2);
        uint64_t sin2 = sin(fptodp(a2));
        Float f2 = y2 - y;
        uint64_t dpsub2 = dpsub(dpmul2, dpmul(fptodp(f2), sin2));
        a3->x = dptofp(dpadd(fptodp(x), dpsub2)).bits;
        uint64_t sin3 = sin(fptodp(a2));
        uint64_t dpmul3 = dpmul(fptodp(f), sin3);
        uint64_t cos3 = cos(fptodp(a2));
        uint64_t dpadd2 = dpadd(dpmul3, dpmul(fptodp(f2), cos3));
        a3->y = dptofp(dpsub(fptodp(y), dpadd2)).bits;
    }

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
    DC_FUNCTION(0x14c900, "GetDisPosToRect__FP4RECTii", Float, GetDisPosToRect, (Pointer<ScreenRect> a0, int a1, int a2))
    {
        Float f = Float(int(a0->x + (int(a0->width) >> 1) - a1));
        Float f2 = Float(int(a0->y + (int(a0->height) >> 1) - a2));
        return dptofp(sqrt(fptodp(f * f + f2 * f2)));
    }

    // GetScrPosFromChar(CCharacter *, int *): it calls MGRotTransPers2D.
    DC_FUNCTION(0x14c980, "GetScrPosFromChar__FP10CCharacterPi", void, GetScrPosFromChar, (Pointer<CCharacter> a0, Pointer<IntVector> a1))
    {
        Frame<0x50> frame;
        callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->getPositionPtr, int(a0.address), int(frame + 0x30));
        Member(FVector, y, frame + 0x34) = (asFloat(Member(FVector, y, frame + 0x34)) + asFloat(*Pointer<uint32_t>(0x2a1960)) * asFloat(a0->shopTalkScale)).bits;
        Member(FVector, w, frame + 0x3c) = Float(1.0f).bits;
        MGRotTransPers2D(frame + 0x40, frame + 0x30, 0);
        a1->x = Pointer<IntPoint>(frame + 0x40)->x;
        a1->y = Member(IntPoint, y, frame + 0x44);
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
    DC_FUNCTION(0x14f780, "CalcSpaceW__6ClsMesFiiPs", int, ClsMes_CalcSpaceW, (int self, int a1, int a2, int a3))
    {
        int i = a3;
        int i2 = 0;
        int i3 = 0;
        for (;;)
        {
            int n = int16_t(*Pointer<uint16_t>(i));
            i += 2;
            if (n != -254)
            {
                if (n == -255 || n == -253 || n == -256)
                    break;
                if (n >= -768 && n < -610)
                {
                    i2 += int16_t(ClsMes_GetGaijiW(self, n));
                    loopTurned();
                }
                else if (n >= -1792 && n < -1536)
                {
                    i2 += n + 1792;
                    loopTurned();
                }
                else
                {
                    i2 += a2;
                    loopTurned();
                }
            }
            else
            {
                i3++;
                loopTurned();
            }
        }
        if (i3 > 0)
            return (a1 - i2) / i3;
        return -1;
    }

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
            Float f = (a1 - a0) * Float(rand()) / 2.1474836e+09f;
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
            Float f = (a1 - a0) * Float(rand()) / 2.1474836e+09f;
            Pointer<RandTable> randTable((i << 2) + 0x1cf90f0);
            randTable->values[0] = f.bits;
            randTable->values[0] = (f + a0).bits;
            i++;
        }
    }

    // GetPos_AbsPosSet(int, int, int, int, int, int, int, int *, int *): a leaf (no calls).
    DC_FUNCTION(0x152cb0, "GetPos_AbsPosSet__FiiiiiiiPiPi", void, GetPos_AbsPosSet, (int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8))
    {
        if (uint32_t(a6) < 10)
        {
            jumpTable();
            switch (a6)
            {
            case 0:
                break;
            case 1:
            case 4:
            case 7:
                if (a4 < a2 / 3)
                    *Pointer<uint32_t>(a7) = a0 + a2 / 6 - (a4 >> 1);
                else
                    *Pointer<uint32_t>(a7) = a0;
                break;
            case 2:
            case 5:
            case 8:
                *Pointer<uint32_t>(a7) = a0 + (a2 >> 1) - (a4 >> 1);
                break;
            default:
                if (a4 < a2 / 3)
                    *Pointer<uint32_t>(a7) = a0 + a2 * 5 / 6 - (a4 >> 1);
                else
                    *Pointer<uint32_t>(a7) = a0 + a2 - a4;
                break;
            }
        }
        if (uint32_t(a6) >= 10)
            return;
        jumpTable();
        switch (a6)
        {
        case 0:
            return;
        case 1:
        case 2:
        case 3:
            if (a5 < a3 / 3)
            {
                *Pointer<uint32_t>(a8) = a1 + a3 / 6 - (a5 >> 1);
                return;
            }
            *Pointer<uint32_t>(a8) = a1;
            return;
        case 4:
        case 5:
        case 6:
            *Pointer<uint32_t>(a8) = a1 + (a3 >> 1) - (a5 >> 1);
            return;
        default:
            if (a5 < a3 / 3)
            {
                *Pointer<uint32_t>(a8) = a1 + a3 * 5 / 6 - (a5 >> 1);
                return;
            }
            *Pointer<uint32_t>(a8) = a1 + a3 - a5;
            return;
        }
    }

    // DrawMaru(sceVif1Packet *, int, int, int, int, int, int, int, int): it calls sceVif1PkAddGsAD, cosf, sinf, fptosi.
    DC_FUNCTION(0x150bb0, "DrawMaru__FP13sceVif1Packetiiiiiiii", void, DrawMaru, (int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8))
    {
        sceVif1PkAddGsAD(a0, 0, (uint64_t(a8) << 7) | 325);
        sceVif1PkAddGsAD(a0, 1, 0x180bfbfbf);
        sceVif1PkAddGsAD(a0, 4, uint64_t(((a1 + (a3 >> 1)) << 4) + 27648) | (uint64_t(((a2 + (a4 >> 1) - a5) << 4) + 30976) << 16));
        Float f = 0.0f;
        int i = 0;
        while (turn(f < 128.0f))
        {
            Float f2 = asFloat(*Pointer<uint32_t>(0x2a1988)) * f / 128.0f;
            Float cosf2 = cosf(f2);
            Float sinf2 = sinf(f2);
            if (a7 == 1)
            {
                int i2 = i & 1;
                if (i < 0 && i2)
                    i2 -= 2;
                if (i2 == 1)
                {
                    cosf2 *= asFloat(*Pointer<uint32_t>(0x2a1874));
                    sinf2 *= asFloat(*Pointer<uint32_t>(0x2a1960));
                }
            }
            int fptosi2 = fptosi((cosf2 + 1.0f) * Float(a3) / 2.0f);
            sceVif1PkAddGsAD(a0, 4, uint64_t(((fptosi2 + a1) << 4) + 27648) | (uint64_t(((fptosi((sinf2 + 1.0f) * Float(a4) / 2.0f) + (a2 - a5)) << 4) + 30976) << 16));
            if (a7 == 1)
                f += asFloat(Element(RandTable, values, uint32_t((i << 2) + 0x1cf8ff0)));
            else
                f += 4.0f;
            i++;
        }
        Float f3 = 1.0f;
        Float f4 = 0.0f;
        if (a7 == 1)
        {
            int i3 = i & 1;
            if (i < 0 && i3)
                i3 -= 2;
            if (i3 == 1)
            {
                f3 = 1.0f * asFloat(*Pointer<uint32_t>(0x2a1874));
                f4 = 0.0f * asFloat(*Pointer<uint32_t>(0x2a1960));
            }
        }
        int fptosi3 = fptosi((f3 + 1.0f) * Float(a3) / 2.0f);
        sceVif1PkAddGsAD(a0, 4, uint64_t(((fptosi3 + a1) << 4) + 27648) | (uint64_t(((fptosi((f4 + 1.0f) * Float(a4) / 2.0f) + (a2 - a5)) << 4) + 30976) << 16));
    }
    DC_REPLACED(0x150bb0);

    // ClsMes::MakeFukidashi_sub(sceVif1Packet *, int): it calls sceVif1PkAddGsAD, LinerInterpolation, fptosi, DrawMaru,
    // cosf, sinf.
    DC_FUNCTION(0x150f50, "MakeFukidashi_sub__6ClsMesFP13sceVif1Packeti", void, ClsMes_MakeFukidashi_sub, (Pointer<ClsMes> self, int a1, int a2))
    {
        Frame<0x160> frame;
        int frameY = self->frameY;
        int centerY = self->centerY;
        if (centerY < frameY)
            frameY = centerY;
        if (self->tailOn)
        {
            int tailCorner0Y = self->tailCorner0Y;
            if (tailCorner0Y < frameY)
                frameY = tailCorner0Y;
            int tailCorner1Y = self->tailCorner1Y;
            if (tailCorner1Y < frameY)
                frameY = tailCorner1Y;
            int tailTipY = self->tailTipY;
            if (tailTipY < frameY)
                frameY = tailTipY;
            if (self->balloonShape == 2)
            {
                int n = tailTipY - 5;
                if (n < frameY)
                    frameY = n;
            }
        }
        Float fade = asFloat(self->fade);
        Float f = Float(int(self->frameWidth)) * fade;
        Float f2 = Float(int(self->frameHeight)) * fade;
        int i = 0x253fa0;
        int i2 = frame + 0xe0;
        int i3 = 7;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        int balloonShape = self->balloonShape;
        if (!balloonShape)
        {
            sceVif1PkAddGsAD(a1, 0, (uint64_t(a2) << 7) | 325);
            sceVif1PkAddGsAD(a1, 1, 0x180bfbfbf);
            *Pointer<uint32_t>(frame + 0xc8) = fptosi(LinerInterpolation(Float(int(self->centerX)), Float(int(self->frameX)), asFloat(self->fade)));
            int fptosi2 = fptosi(LinerInterpolation(Float(int(self->centerY)), Float(int(self->frameY)), asFloat(self->fade)));
            int fptosi3 = fptosi(asFloat(randTbl().values[0]));
            int fptosi4;
            int fptosi5;
            for (int i4 = 0; turn(i4 < 15); i4++)
            {
                int i5 = fptosi3 & 1;
                if (fptosi3 < 0 && i5)
                    i5 -= 2;
                if (i5)
                    fptosi4 = fptosi(f * (1.0f - asFloat(Pointer<MakeFukidashiSubFrame>(frame + 0)->points[i4].x)));
                else
                    fptosi4 = fptosi(f * asFloat(Pointer<MakeFukidashiSubFrame>(frame + 0)->points[i4].x));
                if (fptosi3 >= 2)
                    fptosi5 = fptosi(f2 * (1.0f - asFloat(Pointer<MakeFukidashiSubFrame>(frame + 0)->points[i4].y)));
                else
                    fptosi5 = fptosi(f2 * asFloat(Pointer<MakeFukidashiSubFrame>(frame + 0)->points[i4].y));
                sceVif1PkAddGsAD(a1, 4, uint64_t(int(((fptosi4 + *Pointer<uint32_t>(frame + 0xc8)) << 4) + 27648)) | (uint64_t(((fptosi5 + fptosi2 - frameY) << 4) + 30976) << 16));
            }
        }
        else if (balloonShape != 1 && balloonShape != 2)
        {
            int fptosi6 = fptosi(LinerInterpolation(Float(int(self->centerX)), Float(int(self->frameX)), asFloat(self->fade)));
            int fptosi7 = fptosi(LinerInterpolation(Float(int(self->centerY)), Float(int(self->frameY)), asFloat(self->fade)));
            sceVif1PkAddGsAD(a1, 0, (uint64_t(a2) << 7) | 325);
            sceVif1PkAddGsAD(a1, 1, 0x180bfbfbf);
            int fptosi8 = fptosi(f);
            int fptosi9 = fptosi(f2);
            *Pointer<uint32_t>(frame + 0xcc) = fptosi9;
            sceVif1PkAddGsAD(a1, 4, uint64_t(((fptosi6 + (fptosi8 >> 1)) << 4) + 27648) | (uint64_t(((fptosi7 + (fptosi9 >> 1) - frameY) << 4) + 30976) << 16));
            Float f3 = 0.0f;
            int i6 = 0;
            while (turn(f3 < 128.0f))
            {
                Float f4 = asFloat(*Pointer<uint32_t>(0x2a1988)) * f3 / 128.0f;
                Float cosf2 = cosf(f4);
                Float sinf2 = sinf(f4);
                *Pointer<uint32_t>(frame + 0xd0) = i6 << 2;
                Float f5 = asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(frame + 0xd0) + 0x1cf90f0));
                Float f6 = (sinf2 * f5 + 0.5f) * Float(int(*Pointer<uint32_t>(frame + 0xcc)));
                int fptosi10 = fptosi((cosf2 * f5 + 0.5f) * Float(fptosi8));
                sceVif1PkAddGsAD(a1, 4, uint64_t(((fptosi10 + fptosi6) << 4) + 27648) | (uint64_t(((fptosi(f6) + (fptosi7 - frameY)) << 4) + 30976) << 16));
                f3 += asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(frame + 0xd0) + 0x1cf8ff0));
                i6++;
            }
            Float values = asFloat(randTbl2().values[0]);
            Float f7 = (0.0f * values + 0.5f) * Float(int(*Pointer<uint32_t>(frame + 0xcc)));
            int fptosi11 = fptosi((1.0f * values + 0.5f) * Float(fptosi8));
            sceVif1PkAddGsAD(a1, 4, uint64_t(((fptosi11 + fptosi6) << 4) + 27648) | (uint64_t(((fptosi(f7) + (fptosi7 - frameY)) << 4) + 30976) << 16));
        }
        else
        {
            int fptosi12 = fptosi(LinerInterpolation(Float(int(self->centerX)), Float(int(self->frameX)), asFloat(self->fade)));
            int fptosi13 = fptosi(LinerInterpolation(Float(int(self->centerY)), Float(int(self->frameY)), asFloat(self->fade)));
            int balloonShape2 = self->balloonShape;
            if (balloonShape2 == 1)
            {
                int fptosi14 = fptosi(f);
                int fptosi15 = fptosi(f2);
                Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(a2);
                DrawMaru(a1, fptosi12, fptosi13, fptosi14, fptosi15, frameY, 32, balloonShape2, *Pointer<uint32_t>(frame + 0));
            }
            else
            {
                int fptosi16 = fptosi(f);
                int n2 = fptosi16 - self->cellW;
                int n3 = fptosi(f2) >> 1;
                int fptosi17 = fptosi(Float(n3) + 1.5f * Float(int(self->cellH)));
                Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(a2);
                DrawMaru(a1, fptosi12, fptosi13, n2, fptosi17, frameY, 32, 0, *Pointer<uint32_t>(frame + 0));
                Float f8 = 1.5f * Float(int(self->cellH));
                int cellW = self->cellW;
                int fptosi18 = fptosi(Float(fptosi13 + n3) - f8);
                int n4 = fptosi(f) - cellW;
                int fptosi19 = fptosi(Float(n3) + f8);
                Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(a2);
                DrawMaru(a1, fptosi12 + cellW, fptosi18, n4, fptosi19, frameY, 32, 0, *Pointer<uint32_t>(frame + 0));
            }
        }
        if (self->tailOn)
        {
            if (self->balloonShape == 2)
            {
                int fptosi20 = fptosi(LinerInterpolation(Float(int(self->centerX)), Float(int(self->tailBaseX + self->tailTipX) >> 1), asFloat(self->fade)));
                int fptosi21 = fptosi(LinerInterpolation(Float(int(self->centerY)), Float(int(self->tailBaseY + self->tailTipY) >> 1), asFloat(self->fade)));
                Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(a2);
                DrawMaru(a1, fptosi20 - 10, fptosi21 - 10, 20, 20, frameY, 32, 0, *Pointer<uint32_t>(frame + 0));
                int fptosi22 = fptosi(LinerInterpolation(Float(int(self->centerX)), Float(int(self->tailTipX)), asFloat(self->fade)));
                int fptosi23 = fptosi(LinerInterpolation(Float(int(self->centerY)), Float(int(self->tailTipY)), asFloat(self->fade)));
                Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(a2);
                DrawMaru(a1, fptosi22 - 5, fptosi23 - 5, 10, 10, frameY, 32, 0, *Pointer<uint32_t>(frame + 0));
            }
            else
            {
                sceVif1PkAddGsAD(a1, 0, (uint64_t(a2) << 7) | 323);
                sceVif1PkAddGsAD(a1, 1, 0x180bfbfbf);
                int fptosi24 = fptosi(LinerInterpolation(Float(int(self->centerX)), Float(int(self->tailTipX)), asFloat(self->fade)));
                sceVif1PkAddGsAD(a1, 4, uint64_t((fptosi24 << 4) + 27648) | (uint64_t(((fptosi(LinerInterpolation(Float(int(self->centerY)), Float(int(self->tailTipY)), asFloat(self->fade))) - frameY) << 4) + 30976) << 16));
                int fptosi25 = fptosi(LinerInterpolation(Float(int(self->centerX)), Float(int(self->tailCorner0X)), asFloat(self->fade)));
                sceVif1PkAddGsAD(a1, 4, uint64_t((fptosi25 << 4) + 27648) | (uint64_t(((fptosi(LinerInterpolation(Float(int(self->centerY)), Float(int(self->tailCorner0Y)), asFloat(self->fade))) - frameY) << 4) + 30976) << 16));
                int fptosi26 = fptosi(LinerInterpolation(Float(int(self->centerX)), Float(int(self->tailCorner1X)), asFloat(self->fade)));
                sceVif1PkAddGsAD(a1, 4, uint64_t((fptosi26 << 4) + 27648) | (uint64_t(((fptosi(LinerInterpolation(Float(int(self->centerY)), Float(int(self->tailCorner1Y)), asFloat(self->fade))) - frameY) << 4) + 30976) << 16));
            }
        }
    }
    DC_REPLACED(0x150f50);
}
