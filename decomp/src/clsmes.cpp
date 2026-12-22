// ClsMes, the message window (6080 bytes an object: the town editor's, the common menus', the system message's and the
// others in the .bss, two of them inside native blocks): its buffer, its text lines' widths and lengths, the window's
// size table, its textures made from the font (the gaiji, the special glyphs, included), its frame and balloon, its
// step, its pages and its draw (DrawMesWin: the window, its text and its cursor as sprites; the port draws those
// natively from its set2DSprite hooks, and the VIF/GS packets built here are the ones the original writes in RAM).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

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
            self->textSpeed = 0.0f;
            self->textSpeedNormal = 0.0f;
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
        self->textSpeed = 0.0f;
        self->textSpeedNormal = 0.0f;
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
            self->winTbl[i].code = 0;
            self->winTbl[i].offsetX = 0;
            self->winTbl[i].offsetY = 0;
            self->winTbl[i].colour = 0;
            self->winTbl[i].wait = 0;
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
                *Pointer<uint8_t>(winTblCount * 8 + self.address + 195) += a1 + 512;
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
            self->winTbl[int(self->winTblCount)].code = a1 + 4096;
            self->winTbl[int(self->winTblCount)].offsetX = a3;
            self->winTbl[int(self->winTblCount)].offsetY = a4;
            self->winTbl[int(self->winTblCount)].colour = self->clutDefault;
            self->winTblCount++;
        }
        else
        {
            self->winTbl[int(self->winTblCount)].code = a1;
            self->winTbl[int(self->winTblCount)].offsetX = a3;
            self->winTbl[int(self->winTblCount)].offsetY = a4;
            self->winTbl[int(self->winTblCount)].colour = self->clutDefault;
            self->winTblCount++;
        }
        return 1;
    }

    // int ClsMes::MakeMesWinTbl(int): the window size table made from a message.
    DC_FUNCTION(0x14f8d0, "MakeMesWinTbl__6ClsMesFi", int, ClsMes_MakeMesWinTbl, (Pointer<ClsMes> self, int a1))
    {
        Frame<0x50> frame;
        Pointer<MakeMesWinTblFrame> makeMesWinTblFrame(frame + 0x0);
        if (!self->textBuf)
            return 0;
        int textLineDataTop = ClsMes_GetTextLineDataTop(self, a1);
        if (!textLineDataTop)
            return 0;
        ClsMes_InitMesWinTbl(self);
        makeMesWinTblFrame->penX = 0;
        makeMesWinTblFrame->penLine = 0;
        for (;;)
        {
            int n = int16_t(*Pointer<uint16_t>(textLineDataTop));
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
                            ClsMes_SetMesWinTbl(self, n, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine)));
                            return 1;
                        }
                        if (n >= -768 && n < -610)
                        {
                            ClsMes_SetMesWinTbl(self, n, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine)));
                            int gaijiW = int16_t(ClsMes_GetGaijiW(self, n));
                            makeMesWinTblFrame->penX += gaijiW;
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
                            makeMesWinTblFrame->penX += n + 1792;
                            loopTurned();
                        }
                        else if (n >= -1286 && n < -1280)
                        {
                            int setAndGetNameRegistTbl = SetAndGetNameRegistTbl(n + 1286);
                            if (!setAndGetNameRegistTbl)
                                loopTurned();
                            else
                            {
                                int n2 = int16_t(*Pointer<uint16_t>(setAndGetNameRegistTbl));
                                for (;;)
                                {
                                    if (n2 == -256)
                                        goto L1;
                                    if (n2 == -255)
                                        break;
                                    loopTurned();
                                    ClsMes_SetMesWinTbl(self, n2, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine)));
                                    makeMesWinTblFrame->penX += self->cellW;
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
                            if (!ClsMes_SetMesWinTbl(self, n, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine))))
                                loopTurned();
                            else
                            {
                                makeMesWinTblFrame->penX += self->cellW;
                                loopTurned();
                            }
                        }
                        else
                            loopTurned();
                    }
                    else
                    {
                        ClsMes_SetMesWinTbl(self, n, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine)));
                        makeMesWinTblFrame->penX = 0;
                        makeMesWinTblFrame->penLine += self->cellH;
                        loopTurned();
                    }
                }
                else
                {
                    ClsMes_SetMesWinTbl(self, n, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine)));
                    makeMesWinTblFrame->penX = 0;
                    makeMesWinTblFrame->penLine = 0;
                    loopTurned();
                }
            }
            else
            {
                ClsMes_SetMesWinTbl(self, n, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine)));
                if (self->extraH < 0 && self->extraW < 0)
                {
                    makeMesWinTblFrame->penX += self->cellW;
                    loopTurned();
                }
                else
                {
                    makeMesWinTblFrame->penX += self->extraW;
                    loopTurned();
                }
            }
        }
    }

    // int ClsMes::MakeMesWinTbl_system(int, int *, int *): the same, for a system text.
    DC_FUNCTION(0x14eb70, "MakeMesWinTbl_system__6ClsMesFiPiPi", int, ClsMes_MakeMesWinTbl_system, (Pointer<ClsMes> self, int a1, int a2, int a3))
    {
        if (a1 < -1280 || a1 >= -1024)
            return 0;
        int textVars = a1 + 1280;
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
        int textLineDataTop_system = ClsMes_GetTextLineDataTop_system(self, textVars);
        if (!textLineDataTop_system)
            return 0;
        for (;;)
        {
            int n = int16_t(*Pointer<uint16_t>(textLineDataTop_system));
            textLineDataTop_system += 2;
            if (n >= -1286 && n < -1280)
            {
                int setAndGetNameRegistTbl = SetAndGetNameRegistTbl(n + 1286);
                if (!setAndGetNameRegistTbl)
                    loopTurned();
                else
                {
                    int n2 = int16_t(*Pointer<uint16_t>(setAndGetNameRegistTbl));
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
                        int gaijiW = int16_t(ClsMes_GetGaijiW(self, n));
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
                    if (self->extraH < 0 && self->extraW < 0)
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
        if (self->numberSigned)
        {
            int numbers = self->numbers[a1];
            if (numbers > 0)
            {
                sprintf(int(frame + 0x60), int(0x299a68 /* "+%d\n" */), numbers, a3);
                goto L1;
            }
        }
        sprintf(int(frame + 0x60), int(0x299a70 /* "%d\n" */), int(self->numbers[a1]), a3);
    L1:
        int strlen2 = strlen(frame + 0x60);
        for (int i = 0; turn(i < strlen2); i++)
        {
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
                    int n3 = self->cellW >> 2;
                    *Pointer<uint32_t>(a2) += n3 * 3;
                }
                else
                {
                    ClsMes_SetMesWinTbl(self, n, 0, int16_t(*Pointer<uint16_t>(a2)), int16_t(*Pointer<uint16_t>(a3)));
                    *Pointer<uint32_t>(a2) += self->cellW;
                }
            }
        }
    }

    // int ClsMes::MakeMesWinTbl_value(int *, int *): the same, for the current value.
    DC_FUNCTION(0x14e700, "MakeMesWinTbl_value__6ClsMesFPiPi", void, ClsMes_MakeMesWinTbl_value, (Pointer<ClsMes> self, int a1, int a2))
    {
        Frame<0xe0> frame;
        if (!self->numberZero && !self->number)
            return;
        if (self->numberSigned)
        {
            int number = self->number;
            if (number > 0)
            {
                sprintf(int(frame + 0x60), int(0x299a68 /* "+%d\n" */), number);
                goto L1;
            }
        }
        sprintf(int(frame + 0x60), int(0x299a70 /* "%d\n" */), int(self->number));
    L1:
        int strlen2 = strlen(frame + 0x60);
        for (int i = 0; turn(i < strlen2); i++)
        {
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
                    int n3 = self->cellW >> 2;
                    *Pointer<uint32_t>(a1) += n3 * 3;
                }
                else
                {
                    ClsMes_SetMesWinTbl(self, n, 0, int16_t(*Pointer<uint16_t>(a1)), int16_t(*Pointer<uint16_t>(a2)));
                    *Pointer<uint32_t>(a1) += self->cellW;
                }
            }
        }
    }

    // int ClsMes::NeedMesWinWH(int, int *): the width and height a message's window needs.
    DC_FUNCTION(0x14fd60, "NeedMesWinWH__6ClsMesFiPi", void, ClsMes_NeedMesWinWH, (Pointer<ClsMes> self, int a1, Pointer<MesWinSize> a2))
    {
        Frame<0x1b0> frame;
        Pointer<NeedMesWinWHFrame> needMesWinWHFrame(frame + 0x0);
        if (!self->textBuf)
            return;
        int textLineDataTop = ClsMes_GetTextLineDataTop(self, a1);
        if (!textLineDataTop)
            return;
        int n = int(AddressOf(a2, widthPx).address);
        a2->columns = 0;
        a2->rows = 0;
        a2->widthPx = 0;
        a2->heightPx = 0;
        needMesWinWHFrame->lineChars = 0;
        int i = 0;
        needMesWinWHFrame->lineWidth = 0;
        int i2 = 0;
        int i3 = 0;
        for (;;)
        {
            i3++;
            int n2 = int16_t(*Pointer<uint16_t>(textLineDataTop));
            textLineDataTop += 2;
            if (n2 == -253 || uint32_t(n2 + 256) < 2)
            {
                self->extraW = -1;
                self->extraH = -1;
            }
            if (n2 != -253)
            {
                if (n2 != -256)
                {
                    if (n2 != -254)
                    {
                        if (n2 == -255)
                            return;
                        if (n2 >= -512 && n2 < -256)
                            loopTurned();
                        else if (n2 >= -1024 && n2 < -768)
                            loopTurned();
                        else if (n2 >= -2560 && n2 < -2304)
                            loopTurned();
                        else if (n2 >= -2304 && n2 < -2048)
                        {
                            self->extraH = (n2 + 2304) << 2;
                            self->extraW = ClsMes_CalcSpaceW(self, self->extraH, self->cellW, textLineDataTop - 2);
                            loopTurned();
                        }
                        else if (n2 >= -2048 && n2 < -1792)
                        {
                            self->extraW = n2 + 2048;
                            loopTurned();
                        }
                        else if (n2 >= -1792 && n2 < -1536)
                        {
                            needMesWinWHFrame->lineChars++;
                            int lineChars = needMesWinWHFrame->lineChars;
                            if (a2->columns < lineChars)
                                a2->columns = lineChars;
                            needMesWinWHFrame->lineWidth += n2 + 1792;
                            int lineWidth = needMesWinWHFrame->lineWidth;
                            if (Member(MesWinSize, widthPx, uint32_t(n)) >= lineWidth)
                                loopTurned();
                            else
                            {
                                Member(MesWinSize, widthPx, uint32_t(n)) = lineWidth;
                                loopTurned();
                            }
                        }
                        else if (n2 == -1025)
                        {
                            if (!self->numberZero && !self->number)
                                loopTurned();
                            else
                            {
                                if (self->numberSigned)
                                {
                                    int number = self->number;
                                    if (number > 0)
                                    {
                                        sprintf(int(frame + 0xa0), int(0x299a68 /* "+%d\n" */), number);
                                        goto L1;
                                    }
                                }
                                sprintf(int(frame + 0xa0), int(0x299a70 /* "%d\n" */), int(self->number));
                            L1:
                                if (self->numberNarrow)
                                {
                                    int n3 = strlen(frame + 0xa0) - 1;
                                    int n4 = self->cellW >> 2;
                                    NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n, n4 * 3, n3);
                                    loopTurned();
                                }
                                else
                                {
                                    int n3 = strlen(frame + 0xa0) - 1;
                                    NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n, self->cellW, n3);
                                    loopTurned();
                                }
                            }
                        }
                        else if (n2 >= -1037 && n2 < -1029)
                        {
                            if (!self->numberZero && !self->numbers[-1030 - n2])
                                loopTurned();
                            else
                            {
                                if (self->numberSigned)
                                {
                                    int numbers = self->numbers[-1030 - n2];
                                    if (numbers > 0)
                                    {
                                        sprintf(int(frame + 0x120), int(0x299a68 /* "+%d\n" */), numbers);
                                        goto L2;
                                    }
                                }
                                sprintf(int(frame + 0x120), int(0x299a70 /* "%d\n" */), int(self->numbers[-1030 - n2]));
                            L2:
                                if (self->numberNarrow)
                                {
                                    int n3 = strlen(frame + 0x120) - 1;
                                    int n4 = self->cellW >> 2;
                                    NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n, n4 * 3, n3);
                                    loopTurned();
                                }
                                else
                                {
                                    int n3 = strlen(frame + 0x120) - 1;
                                    NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n, self->cellW, n3);
                                    loopTurned();
                                }
                            }
                        }
                        else if (uint32_t(n2 + 1029) >= 4 && uint32_t(n2 + 1041) >= 4)
                        {
                            if (n2 >= -1286 && n2 < -1280)
                            {
                                int nameLen = ClsMes_GetNameLen(self, n2 + 1286);
                                NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n, self->cellW, nameLen);
                                loopTurned();
                            }
                            else if (n2 >= -768 && n2 < -611)
                            {
                                needMesWinWHFrame->lineChars += *(EditPartsData + (n2 * 32 + 18716)).as<uint32_t>();
                                int gaijiW = int16_t(ClsMes_GetGaijiW(self, n2));
                                needMesWinWHFrame->lineWidth += gaijiW;
                                int lineChars = needMesWinWHFrame->lineChars;
                                if (a2->columns < lineChars)
                                    a2->columns = lineChars;
                                int lineWidth = needMesWinWHFrame->lineWidth;
                                if (Member(MesWinSize, widthPx, uint32_t(n)) >= lineWidth)
                                    loopTurned();
                                else
                                {
                                    Member(MesWinSize, widthPx, uint32_t(n)) = lineWidth;
                                    loopTurned();
                                }
                            }
                            else
                            {
                                NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n, self->cellW, 1);
                                loopTurned();
                            }
                        }
                        else
                        {
                            int mesLen_system = ClsMes_GetMesLen_system(self, n2);
                            NeedMesWinWH_sub(frame + 0x1a8, a2, frame + 0x1ac, n, self->cellW, mesLen_system);
                            loopTurned();
                        }
                    }
                    else
                    {
                        needMesWinWHFrame->lineChars++;
                        int lineChars = needMesWinWHFrame->lineChars;
                        if (a2->columns < lineChars)
                            a2->columns = lineChars;
                        if (self->extraH < 0 && self->extraW < 0)
                            needMesWinWHFrame->lineWidth += self->cellW;
                        else
                            needMesWinWHFrame->lineWidth += self->extraW;
                        int lineWidth = needMesWinWHFrame->lineWidth;
                        if (Member(MesWinSize, widthPx, uint32_t(n)) >= lineWidth)
                            loopTurned();
                        else
                        {
                            Member(MesWinSize, widthPx, uint32_t(n)) = lineWidth;
                            loopTurned();
                        }
                    }
                }
                else
                {
                    needMesWinWHFrame->lineChars = 0;
                    i++;
                    if (a2->rows < i)
                        a2->rows = i;
                    needMesWinWHFrame->lineWidth = 0;
                    i2 += self->cellH;
                    if (a2->heightPx >= i2)
                        loopTurned();
                    else
                    {
                        a2->heightPx = i2;
                        loopTurned();
                    }
                }
            }
            else
            {
                needMesWinWHFrame->lineChars = 0;
                i = 0;
                needMesWinWHFrame->lineWidth = 0;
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
                self->fade = 1.0f;
                self->fadeIn = 1;
                ClsMes_GoNextPage(self);
            }
            return 0;
        }
        self->balloonShape = 0;
        self->entriesDone = 0;
        self->pageStart = 0;
        self->pageLast = 0;
        self->shownChars = 0.0f;
        ClsMes_MakeMesTexture(self, a1);
        int balloonShape = self->balloonShape;
        if (!balloonShape)
            MakeRandTbl(0.0f, 4.0f);
        else if (balloonShape == 1)
            MakeRandTbl(2.0f, 6.0f);
        else if (balloonShape == 4)
        {
            MakeRandTbl(6.8f, 15.2f);
            MakeRandTbl2(0.42f, 0.58f);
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
        for (int i = 0; turn(i < n); i++)
        {
            if (a1 == int16_t(*Pointer<uint16_t>(i * 4 + (textBuf + 2) + 2)))
                return textBuf + 2 + (n << 1) + (int16_t(*Pointer<uint16_t>(i * 4 + (textBuf + 2) + 4)) << 1);
        }
        return 0;
    }

    // int ClsMes::GetTextLineDataTop_system(int): the same, in the system text.
    DC_FUNCTION(0x14f520, "GetTextLineDataTop_system__6ClsMesFi", int, ClsMes_GetTextLineDataTop_system, (Pointer<ClsMes> self, int a1))
    {
        int systemText = self->systemText;
        int n = int16_t(*Pointer<uint16_t>(systemText));
        for (int i = 0; turn(i < n); i++)
        {
            if (a1 == int16_t(*Pointer<uint16_t>(i * 4 + (systemText + 2) + 2)))
                return systemText + 2 + (n << 1) + (int16_t(*Pointer<uint16_t>(i * 4 + (systemText + 2) + 4)) << 1);
        }
        return 0;
    }

    // int ClsMes::GetMesLen_system(int): a system text line's length.
    DC_FUNCTION(0x14eff0, "GetMesLen_system__6ClsMesFi", int, ClsMes_GetMesLen_system, (Pointer<ClsMes> self, int a1))
    {
        Frame<0x50> frame;
        Pointer<GetMesLenSystemFrame> getMesLenSystemFrame(frame + 0x0);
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
                getMesLenSystemFrame->lineLens[i] += nameLen;
                loopTurned();
            }
            else
            {
                if (n == -255)
                    break;
                if (n != -256)
                {
                    getMesLenSystemFrame->lineLens[i]++;
                    loopTurned();
                }
                else
                {
                    i++;
                    loopTurned();
                }
            }
        }
        int lineLens = getMesLenSystemFrame->lineLens[0];
        int lineLens2 = getMesLenSystemFrame->lineLens[1];
        if (lineLens2 < lineLens)
            return lineLens;
        return lineLens2;
    }

    // int ClsMes::GetMesWidth_system(int): a system text line's width.
    DC_FUNCTION(0x14f320, "GetMesWidth_system__6ClsMesFi", int, ClsMes_GetMesWidth_system, (Pointer<ClsMes> self, int a1))
    {
        Frame<0x50> frame;
        Pointer<GetMesWidthSystemFrame> getMesWidthSystemFrame(frame + 0x0);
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
                getMesWidthSystemFrame->lineWidths[i] += nameWidth;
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
                        getMesWidthSystemFrame->lineWidths[i] += gaijiW;
                        loopTurned();
                    }
                    else
                    {
                        getMesWidthSystemFrame->lineWidths[i] += self->cellW;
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
        int lineWidths = getMesWidthSystemFrame->lineWidths[0];
        int lineWidths2 = getMesWidthSystemFrame->lineWidths[1];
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
        return int16_t(uint16_t(self->cellW)) * int16_t(*(EditPartsData + (a1 * 32 + 18716)).as<uint16_t>());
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
        int code = self->winTbl[entriesDone].code;
        if (code == -254)
        {
            self->shownChars += 1.0f;
            return 0;
        }
        if (code == -255)
        {
            self->shownChars += 1.0f;
            return 2;
        }
        if (code == -253)
        {
            self->pageEnd = 1;
            if (self->autoPage && self->pageFrames >= self->pageAutoFrames)
            {
                ClsMes_GoNextPage(self);
                self->pageAutoFrames = 0;
            }
            self->pageLast = entriesDone;
            return 1;
        }
        if (code == -256)
        {
            self->shownChars += 1.0f;
            return 0;
        }
        if ((code < -1792 || code >= -1536) && (code < -2048 || code >= -1792) && (code < -2304 || code >= -2048))
        {
            self->waitFrames = self->winTbl[entriesDone].wait;
            return 0;
        }
        self->shownChars += 1.0f;
        return 0;
    }

    // int ClsMes::MyTextureMake(): the text textures made.
    DC_FUNCTION(0x14e380, "MyTextureMake__6ClsMesFv", void, ClsMes_MyTextureMake, (Pointer<ClsMes> self))
    {
        if (self->pageEnd)
        {
            if (!self->autoPage)
                return;
            if (self->pageFrames < self->pageAutoFrames)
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
            Float textSpeed = self->textSpeed;
            if (textSpeed > 0.0f)
                self->shownChars += textSpeed;
        }
        if (0.0f == self->textSpeedNormal && self->entriesDone >= self->lineCount)
            return;
        Float f2 = Float(self->lineCount);
        if (self->shownChars > f2)
            self->shownChars = f2;
        for (;;)
        {
            if (0.0f == self->textSpeed)
                loopTurned();
            else
            {
                if (self->shownChars - Float(self->entriesDone) < 1.0f)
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
                self->shownChars = Float(self->entriesDone);
                return;
            }
            if (0.0f == self->textSpeedNormal && entriesDone >= lineCount)
                return;
        }
        if (0.0f != self->textSpeed)
            return;
        self->textSpeed = self->textSpeedNormal;
        self->shownChars = Float(self->entriesDone);
    }

    // int ClsMes::MakeMesTexture(int): a message's texture made.
    DC_FUNCTION(0x150650, "MakeMesTexture__6ClsMesFi", void, ClsMes_MakeMesTexture, (Pointer<ClsMes> self, int a1))
    {
        Frame<0x40> frame;
        Pointer<MesWinSize> mesWinSize(frame + 0x30);
        self->mesId = a1;
        if (self->balloon)
        {
            self->fade = 0.0f;
            self->fadeIn = 1;
        }
        self->pageEnd = 0;
        self->pageFrames = 0;
        ClsMes_MyTextureMake_InitAll(self);
        ClsMes_NeedMesWinWH(self, a1, mesWinSize);
        mesWinSize->rows++;
        mesWinSize->heightPx += self->cellH;
        self->cols = mesWinSize->columns;
        self->rows = mesWinSize->rows;
        self->textWidthPx = mesWinSize->widthPx;
        self->textHeightPx = mesWinSize->heightPx;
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
        int fptosi2 = fptosi(1.5f + (1.5f + Float(self->rows)));
        self->frameHeight = self->cellH * fptosi2;
        int fptosi3 = fptosi(5.0f * Float(self->cellW));
        self->frameX = self->x - fptosi3;
        int fptosi4 = fptosi(1.5f * Float(self->cellH));
        self->frameY = self->y - fptosi4;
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
        Pointer<ClsMesStepFrame> clsMesStepFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x68);
        if (!self->balloon)
        {
            self->fade = 1.0f;
            return;
        }
        if (self->fadeIn)
        {
            Float fade4 = self->fade;
            if (fade4 < 1.0f)
                self->fade = fade4 + self->fadeStep;
            if (1.0f < self->fade)
                self->fade = 1.0f;
        }
        else
        {
            Float fade4 = self->fade;
            if (0.0f < fade4)
                self->fade = fade4 - self->fadeStep;
            if (self->fade < 0.0f)
                self->fade = 0.0f;
        }
        if (!self->tailOn)
            return;
        clsMesStepFrame->tailBase[0] = Float(self->tailBaseX);
        clsMesStepFrame->tailBase[1] = Float(self->tailBaseY);
        uint64_t fptodp2 = fptodp(Float(self->tailTargetX - self->tailBaseX));
        Float dptofp2 = dptofp(atan2(fptodp2, fptodp(Float(self->tailTargetY - self->tailBaseY))));
        clsMesStepFrame->corner[0] = Float(int(self->tailBaseX - self->tailHalfWidth));
        clsMesStepFrame->corner[1] = Float(self->tailBaseY);
        RollPos(frame + 0x48, frame + 0x50, dptofp2, frame + 0x58);
        self->tailCorner0X = fptosi(clsMesStepFrame->cornerTurned[0]);
        self->tailCorner0Y = fptosi(clsMesStepFrame->cornerTurned[1]);
        clsMesStepFrame->corner2[0] = Float(int(self->tailBaseX + self->tailHalfWidth));
        clsMesStepFrame->corner2[1] = Float(self->tailBaseY);
        RollPos(frame + 0x48, frame + 0x60, dptofp2, vector);
        self->tailCorner1X = fptosi(vector->x);
        self->tailCorner1Y = fptosi(vector->y);
        Float f2 = Float(self->tailTargetX - self->tailBaseX);
        Float f3 = Float(self->tailTargetY - self->tailBaseY);
        Float dptofp3 = dptofp(sqrt(fptodp(f2 * f2 + f3 * f3)));
        Float f4 = Float(self->tailLength);
        int fptosi2 = fptosi(f4 * f2 / dptofp3);
        self->tailTipX = fptosi2 + self->tailBaseX;
        int fptosi3 = fptosi(f4 * f3 / dptofp3);
        self->tailTipY = fptosi3 + self->tailBaseY;
    }

    // int ClsMes::DrawGaijiFont(CTexture *, int, const CRect<int> &, const CRect<int> &, int, int): a special glyph's
    // sprite.
    DC_FUNCTION(0x152ee0, "DrawGaijiFont__6ClsMesFP8CTextureiRC8CRect<i>RC8CRect<i>ii", void, ClsMes_DrawGaijiFont, (Pointer<ClsMes> self, int a1, int a2, int a3, int a4, int a5, int a6))
    {
        Frame<0xa0> frame;
        Pointer<IntRect> intRect(frame + 0x90);
        int code = self->winTbl[a2].code;
        if (code >= -768 && code < -735)
        {
            int alpha = self->alpha;
            if (alpha >= 128)
                alpha = 128;
            set2DSprite_Core(0, a1, a4, a3, 128, 128, 128, alpha & 255);
            return;
        }
        int colour = self->winTbl[a2].colour;
        int n = FontColorTbl[colour];
        int n2;
        int n3;
        int n4;
        if (n != 0x80bf3fbf)
        {
            if (n != 0x808f8f8f)
            {
                if (n != 0x8066cee7)
                {
                    if (n != 0xff304045)
                    {
                        if (n != 0x8040bd40)
                        {
                            if (n != 0x80bdbd40)
                            {
                                if (n != 0x8040bdbd)
                                {
                                    if (n != 0x80304045)
                                    {
                                        if (n != 0x80bfbfbf)
                                        {
                                            n2 = 40;
                                            n3 = 40;
                                            n4 = 32;
                                        }
                                        else
                                        {
                                            n2 = 95;
                                            n3 = 95;
                                            n4 = 95;
                                        }
                                    }
                                    else
                                    {
                                        n2 = 34;
                                        n3 = 32;
                                        n4 = 24;
                                    }
                                }
                                else
                                {
                                    n2 = 94;
                                    n3 = 94;
                                    n4 = 32;
                                }
                            }
                            else
                            {
                                n2 = 32;
                                n3 = 94;
                                n4 = 94;
                            }
                        }
                        else
                        {
                            n2 = 32;
                            n3 = 94;
                            n4 = 32;
                        }
                    }
                    else
                    {
                        n2 = 34;
                        n3 = 32;
                        n4 = 24;
                    }
                }
                else
                {
                    n2 = 115;
                    n3 = 103;
                    n4 = 51;
                }
            }
            else
            {
                n2 = 71;
                n3 = 71;
                n4 = 71;
            }
        }
        else
        {
            n2 = 95;
            n3 = 31;
            n4 = 95;
        }
        if ((colour & 255) == 255)
        {
            if (a6)
            {
                n4 = 34;
                n3 = 34;
                n2 = 127;
            }
            else
            {
                n4 = 17;
                n3 = 17;
                n2 = 64;
            }
        }
        if (a5 == 1)
        {
            n2 = (n2 << 1) & 255;
            n3 = (n3 << 1) & 255;
            n4 = (n4 << 1) & 255;
        }
        int alpha = self->alpha;
        if (alpha >= 128)
            alpha = 128;
        set2DSprite_Core(0, a1, a4, a3, n2, n3, n4, alpha & 255);
        int n5 = self->winTbl[a2].code + 644;
        if (uint32_t(n5) >= 33)
            return;
        jumpTable();
        int i;
        int n6;
        switch (n5)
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
            n6 = 180;
            break;
        case 1:
        case 11:
            i = 170;
            n6 = 200;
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
            n6 = 180;
            break;
        case 9:
        case 14:
        case 18:
        case 23:
        case 27:
            i = 156;
            n6 = 200;
            break;
        case 20:
            i = 142;
            n6 = 200;
            break;
        default:
            i = 128;
            n6 = 200;
            break;
        }
        int glyphWidthMode = self->glyphWidthMode;
        if (glyphWidthMode != 1)
        {
            if (glyphWidthMode == 2)
                i += 128;
            else if (self->cellW < 11)
                i += 128;
        }
        int alpha2 = self->alpha;
        if (alpha2 >= 128)
            alpha2 = 128;
        intRect->x = i;
        intRect->y = n6;
        intRect->w = 14;
        intRect->h = 20;
        set2DSprite_Core(0, a1, a4, intRect, n2, n3, n4, alpha2 & 255);
    }

    // int ClsMes::Myset2DSprite_Fuchi(sceVif1Packet *, CTexture *, ...): a sprite of the window's frame, into the
    // packet.
    DC_FUNCTION(0x150810, "Myset2DSprite_Fuchi__6ClsMesFP13sceVif1PacketP8CTextureiiiiiiii", void, ClsMes_Myset2DSprite_Fuchi, (Pointer<ClsMes> self, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10))
    {
        Frame<0x140> frame;
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        Pointer<IntRect> intRect3(frame + 0xc0);
        Pointer<IntRect> intRect4(frame + 0xd0);
        Pointer<IntRect> intRect5(frame + 0xe0);
        Pointer<IntRect> intRect6(frame + 0xf0);
        Pointer<IntRect> intRect7(frame + 0x100);
        Pointer<IntRect> intRect8(frame + 0x110);
        Pointer<IntRect> intRect9(frame + 0x120);
        Pointer<IntRect> intRect10(frame + 0x130);
        int frameStyle = self->frameStyle;
        if (frameStyle == 4)
        {
            int alpha = self->alpha;
            if (alpha >= 128)
                alpha = 128;
            intRect8->x = a7;
            intRect8->y = a8;
            intRect8->w = a9;
            intRect8->h = a10;
            intRect7->x = a3 + 1;
            intRect7->y = a4 + 1;
            intRect7->w = a5;
            intRect7->h = a6;
            set2DSprite_Core(a1, a2, intRect7, intRect8, 64, 64, 64, alpha & 255);
            int alpha2 = self->alpha;
            if (alpha2 >= 128)
                alpha2 = 128;
            intRect10->x = a7;
            intRect10->y = a8;
            intRect10->w = a9;
            intRect10->h = a10;
            intRect9->x = a3 + 2;
            intRect9->y = a4 + 2;
            intRect9->w = a5;
            intRect9->h = a6;
            set2DSprite_Core(a1, a2, intRect9, intRect10, 0, 0, 0, alpha2 & 255);
            return;
        }
        if (frameStyle == 3)
        {
            int i = 0;
            for (;;)
            {
                int more = FuchiTbl_E[i].more;
                if (more <= 0)
                    return;
                loopTurned();
                int alpha = self->alpha;
                if (alpha >= more)
                    alpha = more;
                intRect6->x = a7;
                intRect6->y = a8;
                intRect6->w = a9;
                intRect6->h = a10;
                int n = a4 + FuchiTbl_E[i].dy;
                intRect5->x = a3 + FuchiTbl_E[i].dx;
                intRect5->y = n;
                intRect5->w = a5;
                intRect5->h = a6;
                set2DSprite_Core(a1, a2, intRect5, intRect6, FuchiTbl_E[i].red, FuchiTbl_E[i].green, FuchiTbl_E[i].blue, alpha & 255);
                i++;
            }
        }
        if (frameStyle == 2)
        {
            int alpha = self->alpha;
            if (alpha >= 64)
                alpha = 64;
            intRect4->x = a7;
            intRect4->y = a8;
            intRect4->w = a9;
            intRect4->h = a10;
            intRect3->x = a3 + 1;
            intRect3->y = a4 + 1;
            intRect3->w = a5;
            intRect3->h = a6;
            set2DSprite_Core(a1, a2, intRect3, intRect4, 0, 0, 0, alpha & 255);
            return;
        }
        if (frameStyle != 1)
            return;
        int alpha = self->alpha;
        if (alpha >= 64)
            alpha = 64;
        intRect2->x = a7;
        intRect2->y = a8;
        intRect2->w = a9;
        intRect2->h = a10;
        intRect->x = a3 + 1;
        intRect->y = a4 + 1;
        intRect->w = a5;
        intRect->h = a6;
        set2DSprite_Core(a1, a2, intRect, intRect2, 255, 255, 255, alpha & 255);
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
        self->textSpeed = 0.5f;
        self->textSpeedNormal = 0.5f;
        self->pageEnd = 0;
        self->autoPage = 0;
        self->fadeStep = 0.01f;
        self->fade = 0.0f;
        self->fadeIn = 1;
        self->shownChars = 0.0f;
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
        for (int i = 0; turn(i < 8); i++)
            self->numbers[i] = 0;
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
        for (int i = 0; turn(i < 10); i++)
        {
            self->lines[i].x = -1;
            self->lines[i].y = -1;
        }
        self->textBuf = 0;
        self->systemText = 0;
        self->messageData = 0;
        self->systemTextData = 0;
        self->glyphBuf = 0;
        self->blinkClut = MesWinClut.address;
        return self.address;
    }

    // void ClsMes::DrawMesWin(): the window drawn: its frame (DrawMesWin_sub), the text line by line (the font's glyphs
    // and the gaiji, DrawGaijiFont), its cursor, the texture reloads it needs.
    DC_FUNCTION(0x153310, "DrawMesWin__6ClsMesFv", void, ClsMes_DrawMesWin, (Pointer<ClsMes> self))
    {
        Frame<0x160> frame;
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        Pointer<IntRect> intRect3(frame + 0xd0);
        Pointer<IntRect> intRect4(frame + 0xe0);
        Pointer<IntRect> intRect5(frame + 0xf0);
        Pointer<IntRect> intRect6(frame + 0x100);
        Pointer<IntRect> intRect7(frame + 0x110);
        Pointer<IntRect> intRect8(frame + 0x120);
        Pointer<IntRect> intRect9(frame + 0x130);
        Pointer<IntRect> intRect10(frame + 0x140);
        World &w = world();
        if (self->mesId < 0)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, self->fontTexture);
        int n = 0;
        int balloon = self->balloon;
        if (balloon)
        {
            int cols = self->cols;
            if (cols < 4)
                n = ((4 - cols) * self->cellW) >> 1;
        }
        int n2 = 0;
        if (!balloon && self->centerText)
            n2 = int(self->cellH * (self->maxRows - self->rows)) >> 1;
        if (balloon)
        {
            ClsMes_MakeFukidashi(self, 0);
            int texture2 = CTextureManager_GetTexture2(TexManager, 0x299a78 /* "fukidashibase" */, -1);
            setbilinear(1);
            ClsMes_DrawMesWin_sub(self, texture2, -1, -1, 0);
            ClsMes_DrawMesWin_sub(self, texture2, 1, -1, 0);
            ClsMes_DrawMesWin_sub(self, texture2, -1, 1, 0);
            ClsMes_DrawMesWin_sub(self, texture2, 1, 1, 0);
            ClsMes_DrawMesWin_sub(self, texture2, 5, 5, 0);
            ClsMes_DrawMesWin_sub(self, texture2, 0, 0, 1);
            if (self->fadeIn && self->fade < 1.0f)
                return;
        }
        else
        {
            self->fade = 1.0f;
            if (self->fitToText)
            {
                int n3 = self->cellW * self->cols + 32;
                int n4 = self->cellH * self->rows + 28;
                int minWidth = self->minWidth;
                if (minWidth > 0)
                    n3 = minWidth;
                int minHeight = self->minHeight;
                if (minHeight > 0)
                    n4 = minHeight;
                *Pointer<uint32_t>(frame + 0x158) = self->x + n - 16;
                *Pointer<uint32_t>(frame + 0x15c) = self->y + n2 - 14;
                int anchorMode = self->anchorMode;
                if (anchorMode > 0)
                {
                    GetPos_AbsPosSet(16, 16, 608, 416, n3, n4, anchorMode, frame + 0x158, frame + 0x15c);
                    self->x = *Pointer<uint32_t>(frame + 0x158) - n + 16;
                    self->y = *Pointer<uint32_t>(frame + 0x15c) - n2 + 14;
                }
                if (!w.mesAbsDrawOff)
                {
                    int texture2 = CTextureManager_GetTexture2(TexManager, 0x299b78 /* "stayframe" */, -1);
                    MyMenuHelpWinDraw(*Pointer<uint32_t>(frame + 0x158), *Pointer<uint32_t>(frame + 0x15c), n3, n4, 128, 0, 0, texture2);
                }
            }
        }
        ClsMes_MyTextureMake(self);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x299b88 /* "fontbase" */, -1);
        int blinkClut = self->blinkClut;
        if (!blinkClut)
            return;
        int n3 = self->pageFrames / 28;
        int i = n3 & 1;
        if (n3 < 0 && i)
            i -= 2;
        int n4;
        if (i)
        {
            *Pointer<uint32_t>(blinkClut + 400) = 0x80222280;
            n4 = 0;
        }
        else
        {
            *Pointer<uint32_t>(blinkClut + 400) = 0x804444ff;
            n4 = 1;
        }
        SetClut(0, texture2, self->blinkClut);
        self->pageFrames++;
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x299b98 /* "gaiji" */, -1);
        setbilinear(0);
        set2DSprite_Start(0, texture22);
        for (int pageStart = self->pageStart; turn(pageStart < self->entriesDone); pageStart++)
        {
            if (!w.mesAbsDrawOff)
            {
                int code = self->winTbl[pageStart].code;
                if (code >= -768 && code < -611)
                {
                    int texU = GaijiDataTbl[code + 768].texU;
                    if (code >= -735 && code < -611)
                    {
                        int glyphWidthMode = self->glyphWidthMode;
                        if (glyphWidthMode != 1)
                        {
                            if (glyphWidthMode == 2)
                                texU += 128;
                            else if (self->cellW < 11)
                                texU += 128;
                        }
                    }
                    int texV = GaijiDataTbl[code + 768].texV;
                    int width = GaijiDataTbl[code + 768].width;
                    int height = GaijiDataTbl[code + 768].height;
                    int cellH = self->cellH;
                    int n5 = (cellH - height) >> 1;
                    int i2 = ((int(self->cellW * GaijiDataTbl[code + 768].cells - width)) >> 1) + GaijiDataTbl[code + 768].offsetX;
                    if (self->shiftPunct)
                    {
                        int code2 = GaijiDataTbl[code + 768].code;
                        if (code2 == -701 || code2 == -698)
                            i2 -= 3;
                    }
                    int i3 = n5 + GaijiDataTbl[code + 768].offsetY;
                    if (cellH == 20)
                        i3++;
                    int offsetY = self->winTbl[pageStart].offsetY;
                    int n6 = offsetY / cellH;
                    int x4 = self->lines[n6].x;
                    if (x4 >= 0)
                    {
                        int y4 = self->lines[n6].y;
                        if (y4 >= 0)
                        {
                            int n7 = offsetY + y4 + i3;
                            int n8 = self->winTbl[pageStart].offsetX + x4 + i2;
                            intRect3->x = n8;
                            intRect3->y = n7 - n6 * cellH;
                            intRect3->w = width;
                            intRect3->h = height;
                            intRect4->x = texU;
                            intRect4->y = texV;
                            intRect4->w = width;
                            intRect4->h = height;
                            if (self->winTbl[pageStart].code >= -735)
                                ClsMes_Myset2DSprite_Fuchi(self, 0, texture22, n8, n7 - n6 * self->cellH, width, height, texU, texV, width, height);
                            int cursorLine = self->cursorLine;
                            if (cursorLine < 0)
                            {
                                ClsMes_DrawGaijiFont(self, texture22, pageStart, intRect4, intRect3, 0, n4);
                                goto L1;
                            }
                            if (self->cursorOnly == 1)
                            {
                                if (n6 == cursorLine)
                                {
                                    ClsMes_DrawGaijiFont(self, texture22, pageStart, intRect4, intRect3, 1, n4);
                                    goto L1;
                                }
                                ClsMes_DrawGaijiFont(self, texture22, pageStart, intRect4, intRect3, 0, n4);
                                goto L1;
                            }
                            if (n6 == cursorLine)
                            {
                                ClsMes_DrawGaijiFont(self, texture22, pageStart, intRect4, intRect3, 0, n4);
                                goto L1;
                            }
                            ClsMes_DrawGaijiFont(self, texture22, pageStart, intRect4, intRect3, 1, n4);
                            goto L1;
                        }
                    }
                    int n7 = offsetY + self->y;
                    int n8 = n + (self->winTbl[pageStart].offsetX + self->x + i2);
                    intRect->x = n8;
                    int n9 = n2 + (n7 + i3) - 3;
                    intRect->y = n9;
                    intRect->w = width;
                    intRect->h = height;
                    intRect2->x = texU;
                    intRect2->y = texV;
                    intRect2->w = width;
                    intRect2->h = height;
                    if (self->winTbl[pageStart].code >= -735)
                        ClsMes_Myset2DSprite_Fuchi(self, 0, texture22, n8, n9, width, height, texU, texV, width, height);
                    int cursorLine = self->cursorLine;
                    if (cursorLine < 0)
                        ClsMes_DrawGaijiFont(self, texture22, pageStart, intRect2, intRect, 0, n4);
                    else if (self->cursorOnly == 1)
                    {
                        if (n6 == cursorLine)
                            ClsMes_DrawGaijiFont(self, texture22, pageStart, intRect2, intRect, 1, n4);
                        else
                            ClsMes_DrawGaijiFont(self, texture22, pageStart, intRect2, intRect, 0, n4);
                    }
                    else if (n6 == cursorLine)
                        ClsMes_DrawGaijiFont(self, texture22, pageStart, intRect2, intRect, 0, n4);
                    else
                        ClsMes_DrawGaijiFont(self, texture22, pageStart, intRect2, intRect, 1, n4);
                }
            }
        L1:
            ;
        }
        set2DSprite_End(0, texture22);
        if (self->endCursor && ((self->entriesDone >= self->lineCount && self->cursorLine < 0) || self->pageEnd))
        {
            int n5 = self->pageFrames >> 4;
            int i2 = n5 & 1;
            if (n5 < 0 && i2)
                i2 -= 2;
            if (i2)
            {
                int texture23 = CTextureManager_GetTexture2(TexManager, 0x299ba0 /* "syst04" */, -1);
                int n6 = self->y + self->cellH * self->rows;
                intRect5->x = self->x + (int(self->cellW * self->cols) >> 1) - 8 + n;
                intRect5->y = n6 + n2;
                intRect5->w = 16;
                intRect5->h = 16;
                intRect6->x = 0;
                intRect6->y = 0;
                intRect6->w = 16;
                intRect6->h = 16;
                if (!w.mesAbsDrawOff)
                {
                    int alpha = self->alpha;
                    if (alpha >= 128)
                        alpha = 128;
                    set2DSprite3(0, texture23, intRect5, intRect6, alpha & 255);
                }
            }
        }
        if (self->bottomMark)
        {
            int texture23 = CTextureManager_GetTexture2(TexManager, 0x299ba0 /* "syst04" */, -1);
            int n5 = self->y + self->cellH * self->rows;
            intRect7->x = self->x + (int(self->cellW * self->cols) >> 1) - 8 + n;
            intRect7->y = n5 + n2;
            intRect7->w = 16;
            intRect7->h = 16;
            intRect8->x = 0;
            intRect8->y = 0;
            intRect8->w = 16;
            intRect8->h = 16;
            if (!w.mesAbsDrawOff)
            {
                int alpha = self->alpha;
                if (alpha >= 128)
                    alpha = 128;
                set2DSprite3(0, texture23, intRect7, intRect8, alpha & 255);
            }
        }
        if (self->cursorLine < 0)
        {
            self->cursorY = 0;
            return;
        }
        int texture23 = CTextureManager_GetTexture2(TexManager, 0x299b98 /* "gaiji" */, -1);
        self->cursorY = int(self->cursorY + self->cellH * self->cursorLine) >> 1;
        int n5 = self->cursorY + self->y;
        intRect9->x = self->x - 36 + n;
        intRect9->y = n5 - 4 + n2;
        intRect9->w = 32;
        intRect9->h = 32;
        intRect10->x = 96;
        intRect10->y = 96;
        intRect10->w = 32;
        intRect10->h = 32;
        if (w.mesAbsDrawOff)
            return;
        int alpha = self->alpha;
        if (alpha >= 128)
            alpha = 128;
        set2DSprite3(0, texture23, intRect9, intRect10, alpha & 255);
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
        Float x4 = a0->x;
        Float y4 = a0->y;
        Float x5 = a1->x;
        Float y5 = a1->y;
        uint64_t cos2 = cos(fptodp(a2));
        Float f2 = x5 - x4;
        uint64_t dpmul2 = dpmul(fptodp(f2), cos2);
        uint64_t sin2 = sin(fptodp(a2));
        Float f3 = y5 - y4;
        uint64_t dpsub2 = dpsub(dpmul2, dpmul(fptodp(f3), sin2));
        a3->x = dptofp(dpadd(fptodp(x4), dpsub2));
        uint64_t sin3 = sin(fptodp(a2));
        uint64_t dpmul3 = dpmul(fptodp(f2), sin3);
        uint64_t cos3 = cos(fptodp(a2));
        uint64_t dpadd2 = dpadd(dpmul3, dpmul(fptodp(f3), cos3));
        a3->y = dptofp(dpsub(fptodp(y4), dpadd2));
    }

    // CheckPosInOutForRect(RECT *, int, int): a leaf (no calls).
    DC_FUNCTION(0x14c880, "CheckPosInOutForRect__FP4RECTii", int, CheckPosInOutForRect, (Pointer<ScreenRect> a0, int a1, int a2))
    {
        int x4 = a0->x;
        if (a1 < x4)
            return 0;
        if (int(x4 + a0->width) < a1)
            return 0;
        int y4 = a0->y;
        if (a2 < y4)
            return 0;
        if (int(y4 + a0->height) < a2)
            return 0;
        return 1;
    }

    // GetDisPosToRect(RECT *, int, int): it calls fptodp, sqrt, dptofp.
    DC_FUNCTION(0x14c900, "GetDisPosToRect__FP4RECTii", Float, GetDisPosToRect, (Pointer<ScreenRect> a0, int a1, int a2))
    {
        Float f2 = Float(a0->x + (int(a0->width) >> 1) - a1);
        Float f3 = Float(int(a0->y + (int(a0->height) >> 1) - a2));
        return dptofp(sqrt(fptodp(f2 * f2 + f3 * f3)));
    }

    // GetScrPosFromChar(CCharacter *, int *): it calls MGRotTransPers2D.
    DC_FUNCTION(0x14c980, "GetScrPosFromChar__FP10CCharacterPi", void, GetScrPosFromChar, (Pointer<CCharacter> a0, Pointer<IntVector> a1))
    {
        Frame<0x50> frame;
        Pointer<FVector> vector(frame + 0x30);
        Pointer<IntPoint> intPoint(frame + 0x40);
        callAt<void>(a0->vtable->getPositionPtr, int(a0.address), int(vector.address));
        vector->y += 0.85f * a0->shopTalkScale;
        vector->w = 1.0f;
        MGRotTransPers2D(intPoint, vector, 0);
        a1->x = intPoint->x;
        a1->y = intPoint->y;
    }

    // Color2Clut(unsigned int): a leaf (no calls).
    DC_FUNCTION(0x14ca10, "Color2Clut__FUi", int, Color2Clut, (int a0))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            if (a0 == FontColorTbl[i])
                return i;
        }
        return 0;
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
            return *Pointer<uint32_t>(a0 * 4 + (frame + 0) - 852);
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
            self->frameX = 16;
            int fptosi2 = fptosi(5.0f * Float(self->cellW));
            self->x = self->frameX + fptosi2;
        }
        else
        {
            int frameWidth = self->frameWidth;
            if (frameX + frameWidth >= 624)
            {
                self->frameX = 624 - frameWidth;
                int fptosi2 = fptosi(5.0f * Float(self->cellW));
                self->x = self->frameX + fptosi2;
            }
        }
        int frameY = self->frameY;
        if (frameY < 16)
        {
            self->frameY = 16;
            int fptosi2 = fptosi(1.5f * Float(self->cellH));
            self->y = self->frameY + fptosi2;
            return;
        }
        int frameHeight = self->frameHeight;
        if (frameY + frameHeight < 432)
            return;
        self->frameY = 432 - frameHeight;
        int fptosi2 = fptosi(1.5f * Float(self->cellH));
        self->y = self->frameY + fptosi2;
    }

    // ClsMes::State(): a leaf (no calls).
    DC_FUNCTION(0x14e080, "State__6ClsMesFv", int, ClsMes_State, (Pointer<ClsMes> self))
    {
        Float fade4 = self->fade;
        if (fade4 <= 0.0f)
            return 0;
        if (0.0f < fade4 && fade4 < 1.0f)
        {
            if (!self->fadeIn)
                return 4;
            return 1;
        }
        if (self->pageEnd)
            return 5;
        if (self->entriesDone >= self->lineCount)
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
        for (int i = 0; turn(i < 64); i++)
        {
            Float f2 = (a1 - a0) * Float(rand()) / 2.1474836e+09f;
            RandTbl->values[i] = f2;
            RandTbl->values[i] = f2 + a0;
        }
    }

    // MakeRandTbl2(float, float): it calls rand.
    DC_FUNCTION(0x1504b0, "MakeRandTbl2__Fff", void, MakeRandTbl2, (Float a0, Float a1))
    {
        for (int i = 0; turn(i < 64); i++)
        {
            Float f2 = (a1 - a0) * Float(rand()) / 2.1474836e+09f;
            RandTbl2->values[i] = f2;
            RandTbl2->values[i] = f2 + a0;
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
        Float f2 = 0.0f;
        int i = 0;
        while (turn(f2 < 128.0f))
        {
            Float f3 = 6.2831855f * f2 / 128.0f;
            Float cosf2 = cosf(f3);
            Float sinf2 = sinf(f3);
            if (a7 == 1)
            {
                int i2 = i & 1;
                if (i < 0 && i2)
                    i2 -= 2;
                if (i2 == 1)
                {
                    cosf2 *= 0.9f;
                    sinf2 *= 0.85f;
                }
            }
            int fptosi2 = fptosi((cosf2 + 1.0f) * Float(a3) / 2.0f);
            sceVif1PkAddGsAD(a0, 4, uint64_t(((fptosi2 + a1) << 4) + 27648) | (uint64_t(((fptosi((sinf2 + 1.0f) * Float(a4) / 2.0f) + (a2 - a5)) << 4) + 30976) << 16));
            if (a7 == 1)
                f2 += RandTbl->values[i];
            else
                f2 += 4.0f;
            i++;
        }
        Float f3 = 1.0f;
        Float f4 = 0.0f;
        if (a7 == 1)
        {
            int i2 = i & 1;
            if (i < 0 && i2)
                i2 -= 2;
            if (i2 == 1)
            {
                f3 = Float(1.0f) * 0.9f;
                f4 = Float(0.0f) * 0.85f;
            }
        }
        int fptosi2 = fptosi((f3 + 1.0f) * Float(a3) / 2.0f);
        sceVif1PkAddGsAD(a0, 4, uint64_t(((fptosi2 + a1) << 4) + 27648) | (uint64_t(((fptosi((f4 + 1.0f) * Float(a4) / 2.0f) + (a2 - a5)) << 4) + 30976) << 16));
    }
    DC_REPLACED(0x150bb0);

    // ClsMes::MakeFukidashi_sub(sceVif1Packet *, int): it calls sceVif1PkAddGsAD, LinerInterpolation, fptosi, DrawMaru,
    // cosf, sinf.
    DC_FUNCTION(0x150f50, "MakeFukidashi_sub__6ClsMesFP13sceVif1Packeti", void, ClsMes_MakeFukidashi_sub, (Pointer<ClsMes> self, int a1, int a2))
    {
        Frame<0x160> frame;
        Pointer<StackArgs> stackArgs(frame + 0x0);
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
        Float fade4 = self->fade;
        Float f2 = Float(self->frameWidth) * fade4;
        Float f3 = Float(self->frameHeight) * fade4;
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
            *Pointer<uint32_t>(frame + 0xc8) = fptosi(LinerInterpolation(Float(self->centerX), Float(self->frameX), self->fade));
            int fptosi2 = fptosi(LinerInterpolation(Float(self->centerY), Float(self->frameY), self->fade));
            int fptosi3 = fptosi(randTbl().values[0]);
            int fptosi4;
            int fptosi5;
            for (int i4 = 0; turn(i4 < 15); i4++)
            {
                int i5 = fptosi3 & 1;
                if (fptosi3 < 0 && i5)
                    i5 -= 2;
                if (i5)
                    fptosi4 = fptosi(f2 * (1.0f - Pointer<MakeFukidashiSubFrame>(stackArgs.address)->points[i4].x));
                else
                    fptosi4 = fptosi(f2 * Pointer<MakeFukidashiSubFrame>(stackArgs.address)->points[i4].x);
                if (fptosi3 >= 2)
                    fptosi5 = fptosi(f3 * (1.0f - Pointer<MakeFukidashiSubFrame>(stackArgs.address)->points[i4].y));
                else
                    fptosi5 = fptosi(f3 * Pointer<MakeFukidashiSubFrame>(stackArgs.address)->points[i4].y);
                sceVif1PkAddGsAD(a1, 4, uint64_t(int(((fptosi4 + *Pointer<uint32_t>(frame + 0xc8)) << 4) + 27648)) | (uint64_t(((fptosi5 + fptosi2 - frameY) << 4) + 30976) << 16));
            }
        }
        else if (balloonShape != 1 && balloonShape != 2)
        {
            int fptosi2 = fptosi(LinerInterpolation(Float(self->centerX), Float(self->frameX), self->fade));
            int fptosi3 = fptosi(LinerInterpolation(Float(self->centerY), Float(self->frameY), self->fade));
            sceVif1PkAddGsAD(a1, 0, (uint64_t(a2) << 7) | 325);
            sceVif1PkAddGsAD(a1, 1, 0x180bfbfbf);
            int fptosi4 = fptosi(f2);
            int fptosi5 = fptosi(f3);
            *Pointer<uint32_t>(frame + 0xcc) = fptosi5;
            sceVif1PkAddGsAD(a1, 4, uint64_t(((fptosi2 + (fptosi4 >> 1)) << 4) + 27648) | (uint64_t(((fptosi3 + (fptosi5 >> 1) - frameY) << 4) + 30976) << 16));
            Float f4 = 0.0f;
            int i4 = 0;
            while (turn(f4 < 128.0f))
            {
                Float f5 = 6.2831855f * f4 / 128.0f;
                Float cosf2 = cosf(f5);
                Float sinf2 = sinf(f5);
                *Pointer<uint32_t>(frame + 0xd0) = i4 << 2;
                Float f6 = asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(frame + 0xd0) + RandTbl2.address));
                Float f7 = (sinf2 * f6 + 0.5f) * Float(int(*Pointer<uint32_t>(frame + 0xcc)));
                int fptosi6 = fptosi((cosf2 * f6 + 0.5f) * Float(fptosi4));
                sceVif1PkAddGsAD(a1, 4, uint64_t(((fptosi6 + fptosi2) << 4) + 27648) | (uint64_t(((fptosi(f7) + (fptosi3 - frameY)) << 4) + 30976) << 16));
                f4 += asFloat(*Pointer<uint32_t>(*Pointer<uint32_t>(frame + 0xd0) + RandTbl.address));
                i4++;
            }
            Float values = randTbl2().values[0];
            Float f5 = (0.0f * values + 0.5f) * Float(int(*Pointer<uint32_t>(frame + 0xcc)));
            int fptosi6 = fptosi((1.0f * values + 0.5f) * Float(fptosi4));
            sceVif1PkAddGsAD(a1, 4, uint64_t(((fptosi6 + fptosi2) << 4) + 27648) | (uint64_t(((fptosi(f5) + (fptosi3 - frameY)) << 4) + 30976) << 16));
        }
        else
        {
            int fptosi2 = fptosi(LinerInterpolation(Float(self->centerX), Float(self->frameX), self->fade));
            int fptosi3 = fptosi(LinerInterpolation(Float(self->centerY), Float(self->frameY), self->fade));
            int balloonShape2 = self->balloonShape;
            if (balloonShape2 == 1)
            {
                int fptosi4 = fptosi(f2);
                int fptosi5 = fptosi(f3);
                stackArgs->arg9 = uint64_t(a2);
                DrawMaru(a1, fptosi2, fptosi3, fptosi4, fptosi5, frameY, 32, balloonShape2, *Pointer<uint64_t>(stackArgs.address));
            }
            else
            {
                int fptosi4 = fptosi(f2);
                int n = fptosi4 - self->cellW;
                int n2 = fptosi(f3) >> 1;
                int fptosi5 = fptosi(Float(n2) + 1.5f * Float(self->cellH));
                stackArgs->arg9 = uint64_t(a2);
                DrawMaru(a1, fptosi2, fptosi3, n, fptosi5, frameY, 32, 0, *Pointer<uint64_t>(stackArgs.address));
                Float f4 = 1.5f * Float(self->cellH);
                int cellW = self->cellW;
                int fptosi6 = fptosi(Float(fptosi3 + n2) - f4);
                int n3 = fptosi(f2) - cellW;
                int fptosi7 = fptosi(Float(n2) + f4);
                stackArgs->arg9 = uint64_t(a2);
                DrawMaru(a1, fptosi2 + cellW, fptosi6, n3, fptosi7, frameY, 32, 0, *Pointer<uint64_t>(stackArgs.address));
            }
        }
        if (self->tailOn)
        {
            if (self->balloonShape == 2)
            {
                int fptosi2 = fptosi(LinerInterpolation(Float(self->centerX), Float(self->tailBaseX + self->tailTipX >> 1), self->fade));
                int fptosi3 = fptosi(LinerInterpolation(Float(self->centerY), Float(self->tailBaseY + self->tailTipY >> 1), self->fade));
                stackArgs->arg9 = uint64_t(a2);
                DrawMaru(a1, fptosi2 - 10, fptosi3 - 10, 20, 20, frameY, 32, 0, *Pointer<uint64_t>(stackArgs.address));
                int fptosi4 = fptosi(LinerInterpolation(Float(self->centerX), Float(self->tailTipX), self->fade));
                int fptosi5 = fptosi(LinerInterpolation(Float(self->centerY), Float(self->tailTipY), self->fade));
                stackArgs->arg9 = uint64_t(a2);
                DrawMaru(a1, fptosi4 - 5, fptosi5 - 5, 10, 10, frameY, 32, 0, *Pointer<uint64_t>(stackArgs.address));
            }
            else
            {
                sceVif1PkAddGsAD(a1, 0, (uint64_t(a2) << 7) | 323);
                sceVif1PkAddGsAD(a1, 1, 0x180bfbfbf);
                int fptosi2 = fptosi(LinerInterpolation(Float(self->centerX), Float(self->tailTipX), self->fade));
                sceVif1PkAddGsAD(a1, 4, uint64_t((fptosi2 << 4) + 27648) | (uint64_t(((fptosi(LinerInterpolation(Float(self->centerY), Float(self->tailTipY), self->fade)) - frameY) << 4) + 30976) << 16));
                int fptosi3 = fptosi(LinerInterpolation(Float(self->centerX), Float(self->tailCorner0X), self->fade));
                sceVif1PkAddGsAD(a1, 4, uint64_t((fptosi3 << 4) + 27648) | (uint64_t(((fptosi(LinerInterpolation(Float(self->centerY), Float(self->tailCorner0Y), self->fade)) - frameY) << 4) + 30976) << 16));
                int fptosi4 = fptosi(LinerInterpolation(Float(self->centerX), Float(self->tailCorner1X), self->fade));
                sceVif1PkAddGsAD(a1, 4, uint64_t((fptosi4 << 4) + 27648) | (uint64_t(((fptosi(LinerInterpolation(Float(self->centerY), Float(self->tailCorner1Y), self->fade)) - frameY) << 4) + 30976) << 16));
            }
        }
    }
    DC_REPLACED(0x150f50);
}
