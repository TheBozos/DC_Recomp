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
    DC_FUNCTION(0x14da30, "SetBuff_system__6ClsMesFPs", void, ClsMes_SetBuff_system, (Pointer<ClsMes> self, Pointer<int16_t> systemText))
    {
        self->systemText = systemText.address;
        self->systemTextData = self->systemText;
        self->systemTextData += *Pointer<uint16_t>(self->systemText + 2);
    }

    // void ClsMes::Preset(int): a window set up for a message.
    DC_FUNCTION(0x14da60, "Preset__6ClsMesFi", void, ClsMes_Preset, (Pointer<ClsMes> self, int preset))
    {
        switch (preset)
        {
        case 0:
            self->balloon = 1;
            self->clutNow = Color2Clut(0x80304045) & 255;
            self->clutDefault = self->clutNow;
            self->frameStyle = 1;
            self->endCursor = 1;
            self->centerText = 1;
            self->word16D0 = 1;
            return;
        case 2:
            self->frameStyle = 0;
            self->endCursor = 0;
            self->centerText = 1;
            self->autoPage = 1;
            return;
        case 3:
            return;
        case 4:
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
        if (preset != 1)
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
        for (int i = 0; turn(i < 700); i++)
        {
            self->winTbl[i].code = 0;
            self->winTbl[i].offsetX = 0;
            self->winTbl[i].offsetY = 0;
            self->winTbl[i].colour = 0;
            self->winTbl[i].wait = 0;
        }
        self->winTblCount = 0;
    }

    // int ClsMes::SetMesWinTbl(int, int, short, short): an entry of the window size table set.
    DC_FUNCTION(0x14f5e0, "SetMesWinTbl__6ClsMesFiiss", int, ClsMes_SetMesWinTbl, (Pointer<ClsMes> self, int code, int system, int offsetX, int offsetY))
    {
        if (code >= -512 && code < -256)
        {
            int winTblCount = self->winTblCount;
            if (winTblCount > 0)
                *Pointer<uint8_t>(winTblCount * 8 + self.address + 195) += code + 512;
            return 0;
        }
        if (code >= -1024 && code < -768)
        {
            if (!(code + 1024))
                self->clutDefault = self->clutNow;
            else if (code == -769)
                self->clutDefault = 255;
            else
                self->clutDefault = code + 1025;
            return 0;
        }
        if (code >= -2560 && code < -2304)
        {
            self->balloonShape = code + 2560;
            return 0;
        }
        if (system == 1)
        {
            self->winTbl[int(self->winTblCount)].code = code + 4096;
            self->winTbl[int(self->winTblCount)].offsetX = offsetX;
            self->winTbl[int(self->winTblCount)].offsetY = offsetY;
            self->winTbl[int(self->winTblCount)].colour = self->clutDefault;
            self->winTblCount++;
        }
        else
        {
            self->winTbl[int(self->winTblCount)].code = code;
            self->winTbl[int(self->winTblCount)].offsetX = offsetX;
            self->winTbl[int(self->winTblCount)].offsetY = offsetY;
            self->winTbl[int(self->winTblCount)].colour = self->clutDefault;
            self->winTblCount++;
        }
        return 1;
    }

    // int ClsMes::MakeMesWinTbl(int): the window size table made from a message.
    DC_FUNCTION(0x14f8d0, "MakeMesWinTbl__6ClsMesFi", int, ClsMes_MakeMesWinTbl, (Pointer<ClsMes> self, int mesId))
    {
        Frame<0x50> frame;
        Pointer<MakeMesWinTblFrame> makeMesWinTblFrame(frame + 0x0);
        if (!self->textBuf)
            return 0;
        Pointer<uint16_t> textLineDataTop = ClsMes_GetTextLineDataTop(self, mesId);
        if (!textLineDataTop)
            return 0;
        ClsMes_InitMesWinTbl(self);
        makeMesWinTblFrame->penX = 0;
        makeMesWinTblFrame->penLine = 0;
        for (;;)
        {
            int code = int16_t(*textLineDataTop);
            textLineDataTop++;
            if (code == -253 || uint32_t(code + 256) < 2)
            {
                self->extraW = -1;
                self->extraH = -1;
            }
            switch (code)
            {
            case -256:
                ClsMes_SetMesWinTbl(self, code, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine)));
                makeMesWinTblFrame->penX = 0;
                makeMesWinTblFrame->penLine += self->cellH;
                loopTurned();
                break;
            case -255:
                ClsMes_SetMesWinTbl(self, code, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine)));
                return 1;
            case -254:
                ClsMes_SetMesWinTbl(self, code, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine)));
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
                break;
            case -253:
                ClsMes_SetMesWinTbl(self, code, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine)));
                makeMesWinTblFrame->penX = 0;
                makeMesWinTblFrame->penLine = 0;
                loopTurned();
                break;
            default:
                if (code >= -768 && code < -610)
                {
                    ClsMes_SetMesWinTbl(self, code, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine)));
                    int gaijiW = int16_t(ClsMes_GetGaijiW(self, code));
                    makeMesWinTblFrame->penX += gaijiW;
                    loopTurned();
                }
                else if (code >= -2304 && code < -2048)
                {
                    self->extraH = (code + 2304) << 2;
                    self->extraW = ClsMes_CalcSpaceW(self, self->extraH, self->cellW, textLineDataTop - 1);
                    loopTurned();
                }
                else if (code >= -2048 && code < -1792)
                {
                    self->extraW = code + 2048;
                    loopTurned();
                }
                else if (code >= -1792 && code < -1536)
                {
                    makeMesWinTblFrame->penX += code + 1792;
                    loopTurned();
                }
                else if (code >= -1286 && code < -1280)
                {
                    Pointer<uint16_t> nameTable = SetAndGetNameRegistTbl(code + 1286);
                    if (!nameTable)
                        loopTurned();
                    else
                    {
                        int code2 = int16_t(*nameTable);
                        while (code2 != -256)
                        {
                            if (code2 == -255)
                                break;
                            loopTurned();
                            ClsMes_SetMesWinTbl(self, code2, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine)));
                            makeMesWinTblFrame->penX += self->cellW;
                            nameTable++;
                            code2 = int16_t(*nameTable);
                        }
                        loopTurned();
                    }
                }
                else if (code == -1025)
                {
                    ClsMes_MakeMesWinTbl_value(self, AddressOf(makeMesWinTblFrame, penX), AddressOf(makeMesWinTblFrame, penLine));
                    loopTurned();
                }
                else if (code >= -1037 && code < -1029)
                {
                    ClsMes_MakeMesWinTbl_value2(self, -1030 - code, AddressOf(makeMesWinTblFrame, penX), AddressOf(makeMesWinTblFrame, penLine));
                    loopTurned();
                }
                else if (!ClsMes_MakeMesWinTbl_system(self, code, AddressOf(makeMesWinTblFrame, penX), AddressOf(makeMesWinTblFrame, penLine)))
                {
                    if (!ClsMes_SetMesWinTbl(self, code, 0, int16_t(uint16_t(makeMesWinTblFrame->penX)), int16_t(uint16_t(makeMesWinTblFrame->penLine))))
                        loopTurned();
                    else
                    {
                        makeMesWinTblFrame->penX += self->cellW;
                        loopTurned();
                    }
                }
                else
                    loopTurned();
                break;
            }
        }
    }

    // int ClsMes::MakeMesWinTbl_system(int, int *, int *): the same, for a system text.
    DC_FUNCTION(0x14eb70, "MakeMesWinTbl_system__6ClsMesFiPiPi", int, ClsMes_MakeMesWinTbl_system, (Pointer<ClsMes> self, int code, int penX, int penLine))
    {
        if (code < -1280 || code >= -1024)
            return 0;
        int textVars = code + 1280;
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
        switch (textVars)
        {
        case 237:
            textVars = self->textVars[9];
            break;
        case 238:
            textVars = self->textVars[8];
            break;
        case 239:
            textVars = self->textVars[7];
            break;
        case 240:
            textVars = self->textVars[6];
            break;
        case 241:
            textVars = self->textVars[5];
            break;
        case 242:
            textVars = self->textVars[4];
            break;
        case 251:
            textVars = self->textVars[3];
            break;
        case 252:
            textVars = self->textVars[2];
            break;
        case 253:
            textVars = self->textVars[1];
            break;
        case 254:
            textVars = self->textVars[0];
            break;
        }
        if (!self->systemText)
            return 0;
        Pointer<uint16_t> textLineDataTop_system = ClsMes_GetTextLineDataTop_system(self, textVars);
        if (!textLineDataTop_system)
            return 0;
        for (;;)
        {
            int code3 = int16_t(*textLineDataTop_system);
            textLineDataTop_system++;
            if (code3 >= -1286 && code3 < -1280)
            {
                Pointer<uint16_t> nameTable = SetAndGetNameRegistTbl(code3 + 1286);
                if (!nameTable)
                    loopTurned();
                else
                {
                    int code2 = int16_t(*nameTable);
                    while (code2 != -256)
                    {
                        if (code2 == -255)
                            break;
                        loopTurned();
                        ClsMes_SetMesWinTbl(self, code2, 0, int16_t(*Pointer<uint16_t>(penX)), int16_t(*Pointer<uint16_t>(penLine)));
                        *Pointer<uint32_t>(penX) += self->cellW;
                        nameTable++;
                        code2 = int16_t(*nameTable);
                    }
                    loopTurned();
                }
            }
            else
            {
                switch (code3)
                {
                case -256:
                    ClsMes_SetMesWinTbl(self, code3, 1, int16_t(*Pointer<uint16_t>(penX)), int16_t(*Pointer<uint16_t>(penLine)));
                    *Pointer<uint32_t>(penX) = 0;
                    *Pointer<uint32_t>(penLine) += self->cellH;
                    loopTurned();
                    break;
                case -255:
                    return 1;
                case -254:
                    ClsMes_SetMesWinTbl(self, code3, 0, int16_t(*Pointer<uint16_t>(penX)), int16_t(*Pointer<uint16_t>(penLine)));
                    if (self->extraH < 0 && self->extraW < 0)
                    {
                        *Pointer<uint32_t>(penX) += self->cellW;
                        loopTurned();
                    }
                    else
                    {
                        *Pointer<uint32_t>(penX) += self->extraW;
                        loopTurned();
                    }
                    break;
                default:
                    if (code3 >= -768 && code3 < -610)
                    {
                        ClsMes_SetMesWinTbl(self, code3, 0, int16_t(*Pointer<uint16_t>(penX)), int16_t(*Pointer<uint16_t>(penLine)));
                        int gaijiW = int16_t(ClsMes_GetGaijiW(self, code3));
                        *Pointer<uint32_t>(penX) += gaijiW;
                        loopTurned();
                    }
                    else
                    {
                        ClsMes_SetMesWinTbl(self, code3, 1, int16_t(*Pointer<uint16_t>(penX)), int16_t(*Pointer<uint16_t>(penLine)));
                        *Pointer<uint32_t>(penX) += self->cellW;
                        loopTurned();
                    }
                    break;
                }
            }
        }
    }

    // int ClsMes::MakeMesWinTbl_value(int, int *, int *): the same, for a value.
    DC_FUNCTION(0x14e930, "MakeMesWinTbl_value__6ClsMesFiPiPi", void, ClsMes_MakeMesWinTbl_value2, (Pointer<ClsMes> self, int number, int penX, Pointer<uint16_t> penLine))
    {
        Frame<0xe0> frame;
        Pointer<uint8_t> text(frame + 0x60);
        if (!self->numberZero && !self->numbers[number])
            return;
        if (self->numberSigned)
        {
            if (self->numbers[number] > 0)
                sprintf(text, "+%d\n", self->numbers[number], penLine);
            else
                sprintf(text, "%d\n", self->numbers[number], penLine);
        }
        else
            sprintf(text, "%d\n", self->numbers[number], penLine);
        int length = strlen(text);
        for (int i = 0; turn(i < length); i++)
        {
            int code = -1;
            int letter = int8_t(text[i]);
            if (letter == 43)
                code = -676;
            if (letter == 45)
                code = -675;
            if (letter == 49)
                code = -656;
            if (letter == 50)
                code = -655;
            if (letter == 51)
                code = -654;
            if (letter == 52)
                code = -653;
            if (letter == 53)
                code = -652;
            if (letter == 54)
                code = -651;
            if (letter == 55)
                code = -650;
            if (letter == 56)
                code = -649;
            if (letter == 57)
                code = -648;
            if (letter == 48)
                code = -657;
            if (code != -1)
            {
                if (self->numberNarrow)
                {
                    ClsMes_SetMesWinTbl(self, code, 0, int16_t(*Pointer<uint16_t>(penX)), int16_t(*penLine));
                    int cellW = self->cellW >> 2;
                    *Pointer<uint32_t>(penX) += cellW * 3;
                }
                else
                {
                    ClsMes_SetMesWinTbl(self, code, 0, int16_t(*Pointer<uint16_t>(penX)), int16_t(*penLine));
                    *Pointer<uint32_t>(penX) += self->cellW;
                }
            }
        }
    }

    // int ClsMes::MakeMesWinTbl_value(int *, int *): the same, for the current value.
    DC_FUNCTION(0x14e700, "MakeMesWinTbl_value__6ClsMesFPiPi", void, ClsMes_MakeMesWinTbl_value, (Pointer<ClsMes> self, int penX, Pointer<uint16_t> penLine))
    {
        Frame<0xe0> frame;
        Pointer<uint8_t> text(frame + 0x60);
        if (!self->numberZero && !self->number)
            return;
        if (self->numberSigned)
        {
            int number = self->number;
            if (number > 0)
                sprintf(text, "+%d\n", number);
            else
                sprintf(text, "%d\n", self->number);
        }
        else
            sprintf(text, "%d\n", self->number);
        int length = strlen(text);
        for (int i = 0; turn(i < length); i++)
        {
            int code = -1;
            int letter = int8_t(text[i]);
            if (letter == 43)
                code = -676;
            if (letter == 45)
                code = -675;
            if (letter == 49)
                code = -656;
            if (letter == 50)
                code = -655;
            if (letter == 51)
                code = -654;
            if (letter == 52)
                code = -653;
            if (letter == 53)
                code = -652;
            if (letter == 54)
                code = -651;
            if (letter == 55)
                code = -650;
            if (letter == 56)
                code = -649;
            if (letter == 57)
                code = -648;
            if (letter == 48)
                code = -657;
            if (code != -1)
            {
                if (self->numberNarrow)
                {
                    ClsMes_SetMesWinTbl(self, code, 0, int16_t(*Pointer<uint16_t>(penX)), int16_t(*penLine));
                    int cellW = self->cellW >> 2;
                    *Pointer<uint32_t>(penX) += cellW * 3;
                }
                else
                {
                    ClsMes_SetMesWinTbl(self, code, 0, int16_t(*Pointer<uint16_t>(penX)), int16_t(*penLine));
                    *Pointer<uint32_t>(penX) += self->cellW;
                }
            }
        }
    }

    // int ClsMes::NeedMesWinWH(int, int *): the width and height a message's window needs.
    DC_FUNCTION(0x14fd60, "NeedMesWinWH__6ClsMesFiPi", void, ClsMes_NeedMesWinWH, (Pointer<ClsMes> self, int mesId, Pointer<MesWinSize> mesWinSize))
    {
        Frame<0x1b0> frame;
        Pointer<NeedMesWinWHFrame> needMesWinWHFrame(frame + 0x0);
        Pointer<uint8_t> text(frame + 0xa0);
        Pointer<uint8_t> text2(frame + 0x120);
        if (!self->textBuf)
            return;
        Pointer<uint16_t> textLineDataTop = ClsMes_GetTextLineDataTop(self, mesId);
        if (!textLineDataTop)
            return;
        int address = int(AddressOf(mesWinSize, widthPx).address);
        mesWinSize->columns = 0;
        mesWinSize->rows = 0;
        mesWinSize->widthPx = 0;
        mesWinSize->heightPx = 0;
        needMesWinWHFrame->lineChars = 0;
        int rows = 0;
        needMesWinWHFrame->lineWidth = 0;
        int heightPx = 0;
        int count = 0;
        for (;;)
        {
            count++;
            int code = int16_t(*textLineDataTop);
            textLineDataTop++;
            if (code == -253 || uint32_t(code + 256) < 2)
            {
                self->extraW = -1;
                self->extraH = -1;
            }
            switch (code)
            {
            case -256:
                needMesWinWHFrame->lineChars = 0;
                rows++;
                if (mesWinSize->rows < rows)
                    mesWinSize->rows = rows;
                needMesWinWHFrame->lineWidth = 0;
                heightPx += self->cellH;
                if (mesWinSize->heightPx >= heightPx)
                    loopTurned();
                else
                {
                    mesWinSize->heightPx = heightPx;
                    loopTurned();
                }
                break;
            case -255:
                return;
            case -254:
            {
                needMesWinWHFrame->lineChars++;
                int lineChars = needMesWinWHFrame->lineChars;
                if (mesWinSize->columns < lineChars)
                    mesWinSize->columns = lineChars;
                if (self->extraH < 0 && self->extraW < 0)
                    needMesWinWHFrame->lineWidth += self->cellW;
                else
                    needMesWinWHFrame->lineWidth += self->extraW;
                int lineWidth = needMesWinWHFrame->lineWidth;
                if (Member(MesWinSize, widthPx, uint32_t(address)) >= lineWidth)
                    loopTurned();
                else
                {
                    Member(MesWinSize, widthPx, uint32_t(address)) = lineWidth;
                    loopTurned();
                }
                break;
            }
            case -253:
                needMesWinWHFrame->lineChars = 0;
                rows = 0;
                needMesWinWHFrame->lineWidth = 0;
                heightPx = 0;
                loopTurned();
                break;
            default:
                if (code >= -512 && code < -256)
                    loopTurned();
                else if (code >= -1024 && code < -768)
                    loopTurned();
                else if (code >= -2560 && code < -2304)
                    loopTurned();
                else if (code >= -2304 && code < -2048)
                {
                    self->extraH = (code + 2304) << 2;
                    self->extraW = ClsMes_CalcSpaceW(self, self->extraH, self->cellW, textLineDataTop - 1);
                    loopTurned();
                }
                else if (code >= -2048 && code < -1792)
                {
                    self->extraW = code + 2048;
                    loopTurned();
                }
                else if (code >= -1792 && code < -1536)
                {
                    needMesWinWHFrame->lineChars++;
                    int lineChars = needMesWinWHFrame->lineChars;
                    if (mesWinSize->columns < lineChars)
                        mesWinSize->columns = lineChars;
                    needMesWinWHFrame->lineWidth += code + 1792;
                    int lineWidth = needMesWinWHFrame->lineWidth;
                    if (Member(MesWinSize, widthPx, uint32_t(address)) >= lineWidth)
                        loopTurned();
                    else
                    {
                        Member(MesWinSize, widthPx, uint32_t(address)) = lineWidth;
                        loopTurned();
                    }
                }
                else if (code == -1025)
                {
                    if (!self->numberZero && !self->number)
                        loopTurned();
                    else
                    {
                        if (self->numberSigned)
                        {
                            int number = self->number;
                            if (number > 0)
                                sprintf(text, "+%d\n", number);
                            else
                                sprintf(text, "%d\n", self->number);
                        }
                        else
                            sprintf(text, "%d\n", self->number);
                        if (self->numberNarrow)
                        {
                            int length = strlen(text) - 1;
                            int cellW = self->cellW >> 2;
                            NeedMesWinWH_sub(AddressOf(needMesWinWHFrame, lineChars), mesWinSize, AddressOf(needMesWinWHFrame, lineWidth), address, cellW * 3, length);
                            loopTurned();
                        }
                        else
                        {
                            int length = strlen(text) - 1;
                            NeedMesWinWH_sub(AddressOf(needMesWinWHFrame, lineChars), mesWinSize, AddressOf(needMesWinWHFrame, lineWidth), address, self->cellW, length);
                            loopTurned();
                        }
                    }
                }
                else if (code >= -1037 && code < -1029)
                {
                    if (!self->numberZero && !self->numbers[-1030 - code])
                        loopTurned();
                    else
                    {
                        if (self->numberSigned)
                        {
                            if (self->numbers[-1030 - code] > 0)
                                sprintf(text2, "+%d\n", self->numbers[-1030 - code]);
                            else
                                sprintf(text2, "%d\n", self->numbers[-1030 - code]);
                        }
                        else
                            sprintf(text2, "%d\n", self->numbers[-1030 - code]);
                        if (self->numberNarrow)
                        {
                            int length = strlen(text2) - 1;
                            int cellW = self->cellW >> 2;
                            NeedMesWinWH_sub(AddressOf(needMesWinWHFrame, lineChars), mesWinSize, AddressOf(needMesWinWHFrame, lineWidth), address, cellW * 3, length);
                            loopTurned();
                        }
                        else
                        {
                            int length = strlen(text2) - 1;
                            NeedMesWinWH_sub(AddressOf(needMesWinWHFrame, lineChars), mesWinSize, AddressOf(needMesWinWHFrame, lineWidth), address, self->cellW, length);
                            loopTurned();
                        }
                    }
                }
                else if (uint32_t(code + 1029) >= 4 && uint32_t(code + 1041) >= 4)
                {
                    if (code >= -1286 && code < -1280)
                    {
                        int nameLen = ClsMes_GetNameLen(self, code + 1286);
                        NeedMesWinWH_sub(AddressOf(needMesWinWHFrame, lineChars), mesWinSize, AddressOf(needMesWinWHFrame, lineWidth), address, self->cellW, nameLen);
                        loopTurned();
                    }
                    else if (code >= -768 && code < -611)
                    {
                        needMesWinWHFrame->lineChars += *(EditPartsData + (code * 32 + 18716)).as<uint32_t>();
                        int gaijiW = int16_t(ClsMes_GetGaijiW(self, code));
                        needMesWinWHFrame->lineWidth += gaijiW;
                        int lineChars = needMesWinWHFrame->lineChars;
                        if (mesWinSize->columns < lineChars)
                            mesWinSize->columns = lineChars;
                        int lineWidth = needMesWinWHFrame->lineWidth;
                        if (Member(MesWinSize, widthPx, uint32_t(address)) >= lineWidth)
                            loopTurned();
                        else
                        {
                            Member(MesWinSize, widthPx, uint32_t(address)) = lineWidth;
                            loopTurned();
                        }
                    }
                    else
                    {
                        NeedMesWinWH_sub(AddressOf(needMesWinWHFrame, lineChars), mesWinSize, AddressOf(needMesWinWHFrame, lineWidth), address, self->cellW, 1);
                        loopTurned();
                    }
                }
                else
                {
                    int mesLen_system = ClsMes_GetMesLen_system(self, code);
                    NeedMesWinWH_sub(AddressOf(needMesWinWHFrame, lineChars), mesWinSize, AddressOf(needMesWinWHFrame, lineWidth), address, self->cellW, mesLen_system);
                    loopTurned();
                }
                break;
            }
        }
    }

    // int ClsMes::MakeMesWin(int): a message's window made (its size, its page).
    DC_FUNCTION(0x150550, "MakeMesWin__6ClsMesFi", int, ClsMes_MakeMesWin, (Pointer<ClsMes> self, int mesId))
    {
        if (self->mesId == mesId)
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
        ClsMes_MakeMesTexture(self, mesId);
        switch (int(self->balloonShape))
        {
        case 0:
            MakeRandTbl(0.0f, 4.0f);
            break;
        case 1:
            MakeRandTbl(2.0f, 6.0f);
            break;
        case 4:
            MakeRandTbl(6.8f, 15.2f);
            MakeRandTbl2(0.42f, 0.58f);
            break;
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
    DC_FUNCTION(0x14f4b0, "GetTextLineDataTop__6ClsMesFi", Pointer<uint16_t>, ClsMes_GetTextLineDataTop, (Pointer<ClsMes> self, int mesId))
    {
        Pointer<uint16_t> textBuf(self->textBuf);
        int count = int16_t(*textBuf);
        for (int i = 0; turn(i < count); i++)
        {
            if (mesId == int16_t(textBuf[i * 2 + 2]))
                return textBuf + (count + int16_t(textBuf[i * 2 + 3])) + 1;
        }
        return nullptr;
    }

    // int ClsMes::GetTextLineDataTop_system(int): the same, in the system text.
    DC_FUNCTION(0x14f520, "GetTextLineDataTop_system__6ClsMesFi", Pointer<uint16_t>, ClsMes_GetTextLineDataTop_system, (Pointer<ClsMes> self, int textVars))
    {
        Pointer<uint16_t> systemText(self->systemText);
        int count = int16_t(*systemText);
        for (int i = 0; turn(i < count); i++)
        {
            if (textVars == int16_t(systemText[i * 2 + 2]))
                return systemText + (count + int16_t(systemText[i * 2 + 3])) + 1;
        }
        return nullptr;
    }

    // int ClsMes::GetMesLen_system(int): a system text line's length.
    DC_FUNCTION(0x14eff0, "GetMesLen_system__6ClsMesFi", int, ClsMes_GetMesLen_system, (Pointer<ClsMes> self, int textVars))
    {
        Frame<0x50> frame;
        Pointer<GetMesLenSystemFrame> getMesLenSystemFrame(frame + 0x0);
        if (textVars < -1280 || textVars >= -1024)
            return -1;
        int textVars2 = textVars + 1280;
        if (textVars2 == 255)
            return -1;
        if (textVars2 == 250)
            return -1;
        if (textVars2 == 249)
            return -1;
        if (textVars2 == 248)
            return -1;
        if (textVars2 == 247)
            return -1;
        if (textVars2 == 246)
            return -1;
        if (textVars2 == 245)
            return -1;
        if (textVars2 == 244)
            return -1;
        if (textVars2 == 243)
            return -1;
        switch (textVars2)
        {
        case 237:
            textVars2 = self->textVars[9];
            break;
        case 238:
            textVars2 = self->textVars[8];
            break;
        case 239:
            textVars2 = self->textVars[7];
            break;
        case 240:
            textVars2 = self->textVars[6];
            break;
        case 241:
            textVars2 = self->textVars[5];
            break;
        case 242:
            textVars2 = self->textVars[4];
            break;
        case 251:
            textVars2 = self->textVars[3];
            break;
        case 252:
            textVars2 = self->textVars[2];
            break;
        case 253:
            textVars2 = self->textVars[1];
            break;
        case 254:
            textVars2 = self->textVars[0];
            break;
        }
        if (!self->systemText)
            return -1;
        Pointer<uint16_t> textLineDataTop_system = ClsMes_GetTextLineDataTop_system(self, textVars2);
        if (!textLineDataTop_system)
            return -1;
        copyBytes(AddressOf(getMesLenSystemFrame, lineLens[0]), 0x2a1ec0, 8);
        int lineLen = 0;
        for (;;)
        {
            int code = int16_t(*textLineDataTop_system);
            textLineDataTop_system++;
            if (code >= -1286 && code < -1280)
            {
                int nameLen = ClsMes_GetNameLen(self, code + 1286);
                getMesLenSystemFrame->lineLens[lineLen] += nameLen;
                loopTurned();
            }
            else
            {
                if (code == -255)
                    break;
                if (code != -256)
                {
                    getMesLenSystemFrame->lineLens[lineLen]++;
                    loopTurned();
                }
                else
                {
                    lineLen++;
                    loopTurned();
                }
            }
        }
        int lineLens = getMesLenSystemFrame->lineLens[1];
        if (lineLens < getMesLenSystemFrame->lineLens[0])
            return getMesLenSystemFrame->lineLens[0];
        return lineLens;
    }

    // int ClsMes::GetMesWidth_system(int): a system text line's width.
    DC_FUNCTION(0x14f320, "GetMesWidth_system__6ClsMesFi", int, ClsMes_GetMesWidth_system, (Pointer<ClsMes> self, int textVars))
    {
        Frame<0x50> frame;
        Pointer<GetMesWidthSystemFrame> getMesWidthSystemFrame(frame + 0x0);
        if (!self->systemText)
            return -1;
        Pointer<uint16_t> textLineDataTop_system = ClsMes_GetTextLineDataTop_system(self, textVars);
        if (!textLineDataTop_system)
            return -1;
        copyBytes(AddressOf(getMesWidthSystemFrame, lineWidths[0]), 0x2a1ec8, 8);
        int lineWidth = 0;
        for (;;)
        {
            int code = int16_t(*textLineDataTop_system);
            textLineDataTop_system++;
            if (code >= -1286 && code < -1280)
            {
                int nameWidth = ClsMes_GetNameWidth(self, code + 1286);
                getMesWidthSystemFrame->lineWidths[lineWidth] += nameWidth;
                loopTurned();
            }
            else
            {
                if (code == -255)
                    break;
                if (code != -256)
                {
                    if (code >= -768 && code < -610)
                    {
                        int gaijiW = int16_t(ClsMes_GetGaijiW(self, code));
                        getMesWidthSystemFrame->lineWidths[lineWidth] += gaijiW;
                        loopTurned();
                    }
                    else
                    {
                        getMesWidthSystemFrame->lineWidths[lineWidth] += self->cellW;
                        loopTurned();
                    }
                }
                else
                {
                    lineWidth++;
                    loopTurned();
                }
            }
        }
        int lineWidths = getMesWidthSystemFrame->lineWidths[1];
        if (lineWidths < getMesWidthSystemFrame->lineWidths[0])
            return getMesWidthSystemFrame->lineWidths[0];
        return lineWidths;
    }

    // int ClsMes::GetGaijiW(int): a special glyph's (gaiji's) width.
    DC_FUNCTION(0x14cb30, "GetGaijiW__6ClsMesFi", int, ClsMes_GetGaijiW, (Pointer<ClsMes> self, int nameRegistCodeJtoE))
    {
        if (nameRegistCodeJtoE < -768 || nameRegistCodeJtoE >= -611)
            return int16_t(uint16_t(self->cellW));
        if (self->shiftPunct)
        {
            if (nameRegistCodeJtoE == -701)
                return 5;
            if (nameRegistCodeJtoE == -698)
                return 5;
            if (nameRegistCodeJtoE == -683)
                return 5;
        }
        return int16_t(uint16_t(self->cellW)) * int16_t(*(EditPartsData + (nameRegistCodeJtoE * 32 + 18716)).as<uint16_t>());
    }

    // void ClsMes::MyTextureMake_InitAll(): the text textures' state cleared.
    DC_FUNCTION(0x14e130, "MyTextureMake_InitAll__6ClsMesFv", void, ClsMes_MyTextureMake_InitAll, (Pointer<ClsMes> self))
    {
        int glyphBuf = self->glyphBuf.address;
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
        switch (code)
        {
        case -256:
        case -254:
            self->shownChars += 1.0f;
            return 0;
        case -255:
            self->shownChars += 1.0f;
            return 2;
        case -253:
            self->pageEnd = 1;
            if (self->autoPage && self->pageFrames >= self->pageAutoFrames)
            {
                ClsMes_GoNextPage(self);
                self->pageAutoFrames = 0;
            }
            self->pageLast = entriesDone;
            return 1;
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
            if (self->textSpeed > 0.0f)
                self->shownChars += self->textSpeed;
        }
        if (0.0f == self->textSpeedNormal && self->entriesDone >= self->lineCount)
            return;
        Float shownChars = Float(self->lineCount);
        if (self->shownChars > shownChars)
            self->shownChars = shownChars;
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
    DC_FUNCTION(0x150650, "MakeMesTexture__6ClsMesFi", void, ClsMes_MakeMesTexture, (Pointer<ClsMes> self, int mesId))
    {
        Frame<0x40> frame;
        Pointer<MesWinSize> mesWinSize(frame + 0x30);
        self->mesId = mesId;
        if (self->balloon)
        {
            self->fade = 0.0f;
            self->fadeIn = 1;
        }
        self->pageEnd = 0;
        self->pageFrames = 0;
        ClsMes_MyTextureMake_InitAll(self);
        ClsMes_NeedMesWinWH(self, mesId, mesWinSize);
        mesWinSize->rows++;
        mesWinSize->heightPx += self->cellH;
        self->cols = mesWinSize->columns;
        self->rows = mesWinSize->rows;
        self->textWidthPx = mesWinSize->widthPx;
        self->textHeightPx = mesWinSize->heightPx;
        int cols = self->cols;
        if (cols < 4)
        {
            self->frameWidth = self->cellW * 14;
        }
        else
        {
            int cells = fptosi(5.0f + (5.0f + Float(cols)));
            self->frameWidth = self->cellW * cells;
        }
        int rows = fptosi(1.5f + (1.5f + Float(self->rows)));
        self->frameHeight = self->cellH * rows;
        int cellW = fptosi(5.0f * Float(self->cellW));
        self->frameX = self->x - cellW;
        int cellH = fptosi(1.5f * Float(self->cellH));
        self->frameY = self->y - cellH;
        if (!ClsMes_MakeMesWinTbl(self, mesId))
            return;
        self->lineCount = self->winTblCount;
    }

    // int ClsMes::SetMesFukidashi(int): the speech balloon set.
    DC_FUNCTION(0x14dbb0, "SetMesFukidashi__6ClsMesFi", void, ClsMes_SetMesFukidashi, (Pointer<ClsMes> self, int balloonKind))
    {
        switch (balloonKind)
        {
        case 1:
            self->balloon = 0;
            self->endCursor = 0;
            return;
        case 2:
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
        case 3:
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
        case 4:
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
        if (balloonKind != 5)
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
            if (self->fade < 1.0f)
                self->fade = self->fade + self->fadeStep;
            if (1.0f < self->fade)
                self->fade = 1.0f;
        }
        else
        {
            if (0.0f < self->fade)
                self->fade = self->fade - self->fadeStep;
            if (self->fade < 0.0f)
                self->fade = 0.0f;
        }
        if (!self->tailOn)
            return;
        clsMesStepFrame->tailBase[0] = Float(self->tailBaseX);
        clsMesStepFrame->tailBase[1] = Float(self->tailBaseY);
        Float heading = Float(atan2(Double(Float(self->tailTargetX - self->tailBaseX)), Float(self->tailTargetY - self->tailBaseY)));
        clsMesStepFrame->corner[0] = Float(int(self->tailBaseX - self->tailHalfWidth));
        clsMesStepFrame->corner[1] = Float(self->tailBaseY);
        RollPos(AddressOf(clsMesStepFrame, tailBase[0]), AddressOf(clsMesStepFrame, corner[0]), heading, AddressOf(clsMesStepFrame, cornerTurned[0]));
        self->tailCorner0X = fptosi(clsMesStepFrame->cornerTurned[0]);
        self->tailCorner0Y = fptosi(clsMesStepFrame->cornerTurned[1]);
        clsMesStepFrame->corner2[0] = Float(int(self->tailBaseX + self->tailHalfWidth));
        clsMesStepFrame->corner2[1] = Float(self->tailBaseY);
        RollPos(AddressOf(clsMesStepFrame, tailBase[0]), AddressOf(clsMesStepFrame, corner2[0]), heading, vector);
        self->tailCorner1X = fptosi(vector->x);
        self->tailCorner1Y = fptosi(vector->y);
        Float dx = Float(self->tailTargetX - self->tailBaseX);
        Float dy = Float(self->tailTargetY - self->tailBaseY);
        Float length = Float(sqrt(dx * dx + dy * dy));
        Float tailLength = Float(self->tailLength);
        int tail = fptosi(tailLength * dx / length);
        self->tailTipX = tail + self->tailBaseX;
        tail = fptosi(tailLength * dy / length);
        self->tailTipY = tail + self->tailBaseY;
    }

    // int ClsMes::DrawGaijiFont(CTexture *, int, const CRect<int> &, const CRect<int> &, int, int): a special glyph's
    // sprite.
    DC_FUNCTION(0x152ee0, "DrawGaijiFont__6ClsMesFP8CTextureiRC8CRect<i>RC8CRect<i>ii", void, ClsMes_DrawGaijiFont, (Pointer<ClsMes> self, Pointer<CTexture> texture, int entriesDone, Pointer<IntRect> intRect, Pointer<IntRect> intRect2, int language, int shadow))
    {
        int code = self->winTbl[entriesDone].code;
        if (code >= -768 && code < -735)
        {
            int alpha = self->alpha;
            if (alpha >= 128)
                alpha = 128;
            set2DSprite_Core(0, texture, intRect2, intRect, 128, 128, 128, alpha & 255);
            return;
        }
        int red;
        int green;
        int blue;
        switch (int(FontColorTbl[self->winTbl[entriesDone].colour]))
        {
        case 0x80304045:
        case 0xff304045:
            red = 34;
            green = 32;
            blue = 24;
            break;
        case 0x8040bd40:
            red = 32;
            green = 94;
            blue = 32;
            break;
        case 0x8040bdbd:
            red = 94;
            green = 94;
            blue = 32;
            break;
        case 0x8066cee7:
            red = 115;
            green = 103;
            blue = 51;
            break;
        case 0x808f8f8f:
            red = 71;
            green = 71;
            blue = 71;
            break;
        case 0x80bdbd40:
            red = 32;
            green = 94;
            blue = 94;
            break;
        case 0x80bf3fbf:
            red = 95;
            green = 31;
            blue = 95;
            break;
        case 0x80bfbfbf:
            red = 95;
            green = 95;
            blue = 95;
            break;
        default:
            red = 40;
            green = 40;
            blue = 32;
            break;
        }
        if ((self->winTbl[entriesDone].colour & 255) == 255)
        {
            if (shadow)
            {
                blue = 34;
                green = 34;
                red = 127;
            }
            else
            {
                blue = 17;
                green = 17;
                red = 64;
            }
        }
        if (language == 1)
        {
            red = (red << 1) & 255;
            green = (green << 1) & 255;
            blue = (blue << 1) & 255;
        }
        int alpha = self->alpha;
        if (alpha >= 128)
            alpha = 128;
        set2DSprite_Core(0, texture, intRect2, intRect, red, green, blue, alpha & 255);
        code = self->winTbl[entriesDone].code + 644;
        if (uint32_t(code) >= 33)
            return;
        jumpTable();
        int x;
        int y;
        switch (code)
        {
        case 0:
        case 4:
        case 5:
        case 10:
        case 15:
        case 19:
        case 24:
        case 28:
            x = 226;
            y = 180;
            break;
        case 1:
        case 11:
            x = 170;
            y = 200;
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
            x = 240;
            y = 180;
            break;
        case 9:
        case 14:
        case 18:
        case 23:
        case 27:
            x = 156;
            y = 200;
            break;
        case 20:
            x = 142;
            y = 200;
            break;
        default:
            x = 128;
            y = 200;
            break;
        }
        if (self->glyphWidthMode != 1)
        {
            if (self->glyphWidthMode == 2)
                x += 128;
            else if (self->cellW < 11)
                x += 128;
        }
        alpha = self->alpha;
        if (alpha >= 128)
            alpha = 128;
        set2DSprite_Core(0, texture, intRect2, Rect(x, y, 14, 20), red, green, blue, alpha & 255);
    }

    // int ClsMes::Myset2DSprite_Fuchi(sceVif1Packet *, CTexture *, ...): a sprite of the window's frame, into the
    // packet.
    DC_FUNCTION(0x150810, "Myset2DSprite_Fuchi__6ClsMesFP13sceVif1PacketP8CTextureiiiiiiii", void, ClsMes_Myset2DSprite_Fuchi, (Pointer<ClsMes> self, int packet, Pointer<CTexture> texture, int x, int y, int w, int h, int x2, int y2, int w2, int h2))
    {
        Frame<0x140> frame;
        Pointer<IntRect> intRect(frame + 0xf0);
        switch (self->frameStyle)
        {
        case 2:
        {
            int alpha = self->alpha;
            if (alpha >= 64)
                alpha = 64;
            set2DSprite_Core(packet, texture, Rect(x + 1, y + 1, w, h), Rect(x2, y2, w2, h2), 0, 0, 0, alpha & 255);
            return;
        }
        case 3:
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
                *intRect = {x2, y2, w2, h2};
                int y3 = y + FuchiTbl_E[i].dy;
                set2DSprite_Core(packet, texture, Rect(x + FuchiTbl_E[i].dx, y3, w, h), intRect, FuchiTbl_E[i].red, FuchiTbl_E[i].green, FuchiTbl_E[i].blue, alpha & 255);
                i++;
            }
            break;
        }
        case 4:
        {
            int alpha = self->alpha;
            if (alpha >= 128)
                alpha = 128;
            set2DSprite_Core(packet, texture, Rect(x + 1, y + 1, w, h), Rect(x2, y2, w2, h2), 64, 64, 64, alpha & 255);
            alpha = self->alpha;
            if (alpha >= 128)
                alpha = 128;
            set2DSprite_Core(packet, texture, Rect(x + 2, y + 2, w, h), Rect(x2, y2, w2, h2), 0, 0, 0, alpha & 255);
            return;
        }
        }
        if (self->frameStyle != 1)
            return;
        int alpha = self->alpha;
        if (alpha >= 64)
            alpha = 64;
        set2DSprite_Core(packet, texture, Rect(x + 1, y + 1, w, h), Rect(x2, y2, w2, h2), 255, 255, 255, alpha & 255);
    }

    // ClsMes::ClsMes(): a message window set up (its allocator, its tables cleared).
    DC_FUNCTION(0x14d7c0, "__ct__6ClsMesFv", Pointer<ClsMes>, ClsMes_construct, (Pointer<ClsMes> self))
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
        for (int number = 0; turn(number < 8); number++)
            self->numbers[number] = 0;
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
        for (int line = 0; turn(line < 10); line++)
        {
            self->lines[line].x = -1;
            self->lines[line].y = -1;
        }
        self->textBuf = 0;
        self->systemText = 0;
        self->messageData = nullptr;
        self->systemTextData = 0;
        self->glyphBuf = nullptr;
        self->blinkClut = MesWinClut.as<int>();
        return self;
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
        Pointer<IntRect> dest(frame + 0xf0);
        Pointer<IntRect> source(frame + 0x100);
        Pointer<IntRect> dest2(frame + 0x110);
        Pointer<IntRect> source2(frame + 0x120);
        Pointer<IntRect> dest3(frame + 0x130);
        Pointer<IntRect> source3(frame + 0x140);
        Pointer<int> out(frame + 0x158);
        Pointer<int> out2(frame + 0x15c);
        World &w = world();
        if (self->mesId < 0)
            return;
        CTextureManager_ReloadTexture(TexManager, 0, self->fontTexture);
        int cellW = 0;
        int balloon = self->balloon;
        if (balloon)
        {
            int cols = self->cols;
            if (cols < 4)
                cellW = ((4 - cols) * self->cellW) >> 1;
        }
        int offsetY = 0;
        if (!balloon && self->centerText)
            offsetY = int(self->cellH * (self->maxRows - self->rows)) >> 1;
        if (balloon)
        {
            ClsMes_MakeFukidashi(self, 0);
            Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "fukidashibase", -1);
            setbilinear(1);
            ClsMes_DrawMesWin_sub(self, texture, -1, -1, 0);
            ClsMes_DrawMesWin_sub(self, texture, 1, -1, 0);
            ClsMes_DrawMesWin_sub(self, texture, -1, 1, 0);
            ClsMes_DrawMesWin_sub(self, texture, 1, 1, 0);
            ClsMes_DrawMesWin_sub(self, texture, 5, 5, 0);
            ClsMes_DrawMesWin_sub(self, texture, 0, 0, 1);
            if (self->fadeIn && self->fade < 1.0f)
                return;
        }
        else
        {
            self->fade = 1.0f;
            if (self->fitToText)
            {
                int winW = self->cellW * self->cols + 32;
                int winH = self->cellH * self->rows + 28;
                int minWidth = self->minWidth;
                if (minWidth > 0)
                    winW = minWidth;
                int minHeight = self->minHeight;
                if (minHeight > 0)
                    winH = minHeight;
                *out = self->x + cellW - 16;
                *out2 = self->y + offsetY - 14;
                if (self->anchorMode > 0)
                {
                    GetPos_AbsPosSet(16, 16, 608, 416, winW, winH, self->anchorMode, out, out2);
                    self->x = *out - cellW + 16;
                    self->y = *out2 - offsetY + 14;
                }
                if (!w.mesAbsDrawOff)
                {
                    Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "stayframe", -1);
                    MyMenuHelpWinDraw(*out, *out2, winW, winH, 128, 0, 0, texture);
                }
            }
        }
        ClsMes_MyTextureMake(self);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, "fontbase", -1);
        if (!self->blinkClut)
            return;
        int pageFrames = self->pageFrames / 28;
        int i = pageFrames & 1;
        if (pageFrames < 0 && i)
            i -= 2;
        int flag;
        if (i)
        {
            self->blinkClut[100] = 0x80222280;
            flag = 0;
        }
        else
        {
            self->blinkClut[100] = 0x804444ff;
            flag = 1;
        }
        SetClut(0, texture, self->blinkClut);
        self->pageFrames++;
        texture = CTextureManager_GetTexture2(TexManager, "gaiji", -1);
        setbilinear(0);
        set2DSprite_Start(0, texture);
        for (int entriesDone = self->pageStart; turn(entriesDone < self->entriesDone); entriesDone++)
        {
            if (!w.mesAbsDrawOff)
            {
                int code = self->winTbl[entriesDone].code;
                if (code >= -768 && code < -611)
                {
                    int x = GaijiDataTbl[code + 768].texU;
                    if (code >= -735 && code < -611)
                    {
                        if (self->glyphWidthMode != 1)
                        {
                            if (self->glyphWidthMode == 2)
                                x += 128;
                            else if (self->cellW < 11)
                                x += 128;
                        }
                    }
                    int texV = GaijiDataTbl[code + 768].texV;
                    int width = GaijiDataTbl[code + 768].width;
                    int height = GaijiDataTbl[code + 768].height;
                    int lineY = (self->cellH - height) >> 1;
                    i = ((int(self->cellW * GaijiDataTbl[code + 768].cells - width)) >> 1) + GaijiDataTbl[code + 768].offsetX;
                    if (self->shiftPunct)
                    {
                        int code2 = GaijiDataTbl[code + 768].code;
                        if (code2 == -701 || code2 == -698)
                            i -= 3;
                    }
                    int i2 = lineY + GaijiDataTbl[code + 768].offsetY;
                    if (self->cellH == 20)
                        i2++;
                    int line = self->winTbl[entriesDone].offsetY / self->cellH;
                    if (self->lines[line].x >= 0)
                    {
                        if (self->lines[line].y >= 0)
                        {
                            lineY = self->winTbl[entriesDone].offsetY + self->lines[line].y + i2;
                            int x2 = self->winTbl[entriesDone].offsetX + self->lines[line].x + i;
                            *intRect3 = {x2, lineY - line * self->cellH, width, height};
                            *intRect4 = {x, texV, width, height};
                            if (self->winTbl[entriesDone].code >= -735)
                                ClsMes_Myset2DSprite_Fuchi(self, 0, texture, x2, lineY - line * self->cellH, width, height, x, texV, width, height);
                            int cursorLine = self->cursorLine;
                            if (cursorLine < 0)
                            {
                                ClsMes_DrawGaijiFont(self, texture, entriesDone, intRect4, intRect3, 0, flag);
                                continue;
                            }
                            if (self->cursorOnly == 1)
                            {
                                if (line == cursorLine)
                                {
                                    ClsMes_DrawGaijiFont(self, texture, entriesDone, intRect4, intRect3, 1, flag);
                                    continue;
                                }
                                ClsMes_DrawGaijiFont(self, texture, entriesDone, intRect4, intRect3, 0, flag);
                                continue;
                            }
                            if (line == cursorLine)
                            {
                                ClsMes_DrawGaijiFont(self, texture, entriesDone, intRect4, intRect3, 0, flag);
                                continue;
                            }
                            ClsMes_DrawGaijiFont(self, texture, entriesDone, intRect4, intRect3, 1, flag);
                            continue;
                        }
                    }
                    int y = self->winTbl[entriesDone].offsetY + self->y;
                    int x2 = cellW + (self->winTbl[entriesDone].offsetX + self->x + i);
                    intRect->x = x2;
                    y = offsetY + (y + i2) - 3;
                    intRect->y = y;
                    intRect->w = width;
                    intRect->h = height;
                    *intRect2 = {x, texV, width, height};
                    if (self->winTbl[entriesDone].code >= -735)
                        ClsMes_Myset2DSprite_Fuchi(self, 0, texture, x2, y, width, height, x, texV, width, height);
                    int cursorLine = self->cursorLine;
                    if (cursorLine < 0)
                        ClsMes_DrawGaijiFont(self, texture, entriesDone, intRect2, intRect, 0, flag);
                    else if (self->cursorOnly == 1)
                    {
                        if (line == cursorLine)
                            ClsMes_DrawGaijiFont(self, texture, entriesDone, intRect2, intRect, 1, flag);
                        else
                            ClsMes_DrawGaijiFont(self, texture, entriesDone, intRect2, intRect, 0, flag);
                    }
                    else if (line == cursorLine)
                        ClsMes_DrawGaijiFont(self, texture, entriesDone, intRect2, intRect, 0, flag);
                    else
                        ClsMes_DrawGaijiFont(self, texture, entriesDone, intRect2, intRect, 1, flag);
                }
            }
        }
        set2DSprite_End(0, texture);
        if (self->endCursor && ((self->entriesDone >= self->lineCount && self->cursorLine < 0) || self->pageEnd))
        {
            pageFrames = self->pageFrames >> 4;
            i = pageFrames & 1;
            if (pageFrames < 0 && i)
                i -= 2;
            if (i)
            {
                texture = CTextureManager_GetTexture2(TexManager, "syst04", -1);
                *dest = {self->x + (int(self->cellW * self->cols) >> 1) - 8 + cellW, (self->y + self->cellH * self->rows) + offsetY, 16, 16};
                *source = {0, 0, 16, 16};
                if (!w.mesAbsDrawOff)
                {
                    int alpha = self->alpha;
                    if (alpha >= 128)
                        alpha = 128;
                    set2DSprite3(0, texture, dest, source, alpha & 255);
                }
            }
        }
        if (self->bottomMark)
        {
            texture = CTextureManager_GetTexture2(TexManager, "syst04", -1);
            *dest2 = {self->x + (int(self->cellW * self->cols) >> 1) - 8 + cellW, (self->y + self->cellH * self->rows) + offsetY, 16, 16};
            *source2 = {0, 0, 16, 16};
            if (!w.mesAbsDrawOff)
            {
                int alpha = self->alpha;
                if (alpha >= 128)
                    alpha = 128;
                set2DSprite3(0, texture, dest2, source2, alpha & 255);
            }
        }
        if (self->cursorLine < 0)
        {
            self->cursorY = 0;
            return;
        }
        texture = CTextureManager_GetTexture2(TexManager, "gaiji", -1);
        self->cursorY = int(self->cursorY + self->cellH * self->cursorLine) >> 1;
        int cursorY = self->cursorY + self->y;
        *dest3 = {self->x - 36 + cellW, cursorY - 4 + offsetY, 32, 32};
        *source3 = {96, 96, 32, 32};
        if (w.mesAbsDrawOff)
            return;
        int alpha = self->alpha;
        if (alpha >= 128)
            alpha = 128;
        set2DSprite3(0, texture, dest3, source3, alpha & 255);
    }

    // LinerInterpolation(float, float, float): a leaf (no calls).
    DC_FUNCTION(0x14c600, "LinerInterpolation__Ffff", Float, LinerInterpolation, (Float from, Float frameY, Float fade))
    {
        return from + fade * (frameY - from);
    }

    // AreaAddPos(int *, int *, int *): a leaf (no calls).
    DC_FUNCTION(0x14c620, "AreaAddPos__FPiPiPi", void, AreaAddPos, (Pointer<int> box, Pointer<int> point, Pointer<int> out))
    {
        int left = *box;
        int top = box[1];
        int right = box[2];
        int bottom = box[3];
        int x = *point;
        int y = point[1];
        if (x < left)
            left = x;
        if (right < x)
            right = x;
        if (y < top)
            top = y;
        if (bottom < y)
            bottom = y;
        *out = left;
        out[1] = top;
        out[2] = right;
        out[3] = bottom;
    }

    // RollPos(float *, float *, float, float *): it calls fptodp, cos, dpmul, sin, dpsub, dpadd, dptofp.
    DC_FUNCTION(0x14c690, "RollPos__FPfPffPf", void, RollPos, (Pointer<FVector> vector, Pointer<FVector> vector2, Float angle, Pointer<FVector> vector3))
    {
        Float x = vector->x;
        Float y = vector->y;
        Float x2 = vector2->x;
        Float y2 = vector2->y;
        Double cos2 = cos(angle);
        Float dx = x2 - x;
        Double turnedX = dx * cos2;
        Double sin2 = sin(angle);
        Float dy = y2 - y;
        vector3->x = Float(x + (turnedX - dy * sin2));
        Double turnedY = dx * sin(angle);
        vector3->y = Float(y - (turnedY + dy * cos(angle)));
    }

    // CheckPosInOutForRect(RECT *, int, int): a leaf (no calls).
    DC_FUNCTION(0x14c880, "CheckPosInOutForRect__FP4RECTii", int, CheckPosInOutForRect, (Pointer<ScreenRect> screenRect, int point2X, int point2Y))
    {
        if (point2X < screenRect->x)
            return 0;
        if (int(screenRect->x + screenRect->width) < point2X)
            return 0;
        int y = screenRect->y;
        if (point2Y < y)
            return 0;
        if (int(y + screenRect->height) < point2Y)
            return 0;
        return 1;
    }

    // GetDisPosToRect(RECT *, int, int): it calls fptodp, sqrt, dptofp.
    DC_FUNCTION(0x14c900, "GetDisPosToRect__FP4RECTii", Float, GetDisPosToRect, (Pointer<ScreenRect> screenRect, int point2X, int point2Y))
    {
        Float dx = Float(screenRect->x + (int(screenRect->width) >> 1) - point2X);
        Float dy = Float(int(screenRect->y + (int(screenRect->height) >> 1) - point2Y));
        return Float(sqrt(dx * dx + dy * dy));
    }

    // GetScrPosFromChar(CCharacter *, int *): it calls MGRotTransPers2D.
    DC_FUNCTION(0x14c980, "GetScrPosFromChar__FP10CCharacterPi", void, GetScrPosFromChar, (Pointer<CCharacter> character2, Pointer<IntVector> intVector))
    {
        Frame<0x50> frame;
        Pointer<FVector> position(frame + 0x30);
        Pointer<IntPoint> intPoint(frame + 0x40);
        character2->vtable->getPositionPtr(character2, position);
        position->y += 0.85f * character2->shopTalkScale;
        position->w = 1.0f;
        MGRotTransPers2D(intPoint, position, 0);
        intVector->x = intPoint->x;
        intVector->y = intPoint->y;
    }

    // Color2Clut(unsigned int): a leaf (no calls).
    DC_FUNCTION(0x14ca10, "Color2Clut__FUi", int, Color2Clut, (int color))
    {
        for (int i = 0; turn(i < 16); i++)
        {
            if (color == FontColorTbl[i])
                return i;
        }
        return 0;
    }

    // NameRegistCodeJtoE(int): a leaf (no calls).
    DC_FUNCTION(0x14ca60, "NameRegistCodeJtoE__Fi", int, NameRegistCodeJtoE, (int code))
    {
        Frame<0x150> frame;
        Pointer<uint32_t> values(frame + 0x0);
        copyBlock(values, 0x253dd0, 328, 32);
        if (code >= 213 && code < 258)
            return *Pointer<uint32_t>(code * 4 + values.address - 852);
        if (code >= 161 && code < 187)
            return code - 896;
        if (code >= 187 && code < 213)
            return code - 896;
        return -679;
    }

    // ClsMes::AbsFukidashiIn(): it calls fptosi.
    DC_FUNCTION(0x14d660, "AbsFukidashiIn__6ClsMesFv", void, ClsMes_AbsFukidashiIn, (Pointer<ClsMes> self))
    {
        if (self->frameX < 16)
        {
            self->frameX = 16;
            int cellW = fptosi(5.0f * Float(self->cellW));
            self->x = self->frameX + cellW;
        }
        else
        {
            if (self->frameX + self->frameWidth >= 624)
            {
                self->frameX = 624 - self->frameWidth;
                int cellW = fptosi(5.0f * Float(self->cellW));
                self->x = self->frameX + cellW;
            }
        }
        if (self->frameY < 16)
        {
            self->frameY = 16;
            int cellH = fptosi(1.5f * Float(self->cellH));
            self->y = self->frameY + cellH;
            return;
        }
        if (self->frameY + self->frameHeight < 432)
            return;
        self->frameY = 432 - self->frameHeight;
        int cellH = fptosi(1.5f * Float(self->cellH));
        self->y = self->frameY + cellH;
    }

    // ClsMes::State(): a leaf (no calls).
    DC_FUNCTION(0x14e080, "State__6ClsMesFv", int, ClsMes_State, (Pointer<ClsMes> self))
    {
        if (self->fade <= 0.0f)
            return 0;
        if (0.0f < self->fade && self->fade < 1.0f)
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
    DC_FUNCTION(0x14f780, "CalcSpaceW__6ClsMesFiiPs", int, ClsMes_CalcSpaceW, (Pointer<ClsMes> self, int extraH, int cellW, Pointer<int16_t> codes))
    {
        Pointer<int16_t> words = codes;
        int i = 0;
        int count = 0;
        for (;;)
        {
            int code = *words;
            words++;
            if (code != -254)
            {
                if (code == -255 || code == -253 || code == -256)
                    break;
                if (code >= -768 && code < -610)
                {
                    i += int16_t(ClsMes_GetGaijiW(self, code));
                    loopTurned();
                }
                else if (code >= -1792 && code < -1536)
                {
                    i += code + 1792;
                    loopTurned();
                }
                else
                {
                    i += cellW;
                    loopTurned();
                }
            }
            else
            {
                count++;
                loopTurned();
            }
        }
        if (count > 0)
            return (extraH - i) / count;
        return -1;
    }

    // NeedMesWinWH_sub(int *, int *, int *, int *, int, int): a leaf (no calls).
    DC_FUNCTION(0x14fd00, "NeedMesWinWH_sub__FPiPiPiPiii", void, NeedMesWinWH_sub, (Pointer<int> lineChars, Pointer<int> mesWinSize, Pointer<int> lineWidth, Pointer<int> maxWidth, int cellW, int strlen2))
    {
        if (strlen2 <= 0)
            return;
        *lineChars += strlen2;
        if (*mesWinSize < *lineChars)
            *mesWinSize = *lineChars;
        *lineWidth += strlen2 * cellW;
        if (*maxWidth >= *lineWidth)
            return;
        *maxWidth = *lineWidth;
    }

    // MakeRandTbl(float, float): it calls rand.
    DC_FUNCTION(0x150410, "MakeRandTbl__Fff", void, MakeRandTbl, (Float low, Float high))
    {
        for (int i = 0; turn(i < 64); i++)
        {
            Float spread = (high - low) * Float(rand()) / 2.1474836e+09f;
            RandTbl->values[i] = spread;
            RandTbl->values[i] = spread + low;
        }
    }

    // MakeRandTbl2(float, float): it calls rand.
    DC_FUNCTION(0x1504b0, "MakeRandTbl2__Fff", void, MakeRandTbl2, (Float low, Float high))
    {
        for (int i = 0; turn(i < 64); i++)
        {
            Float spread = (high - low) * Float(rand()) / 2.1474836e+09f;
            RandTbl2->values[i] = spread;
            RandTbl2->values[i] = spread + low;
        }
    }

    // GetPos_AbsPosSet(int, int, int, int, int, int, int, int *, int *): a leaf (no calls).
    DC_FUNCTION(0x152cb0, "GetPos_AbsPosSet__FiiiiiiiPiPi", void, GetPos_AbsPosSet, (int x, int y, int w, int h, int innerW, int innerH, int anchorMode, Pointer<int> out, Pointer<int> out2))
    {
        if (uint32_t(anchorMode) < 10)
        {
            jumpTable();
            switch (anchorMode)
            {
            case 0:
                break;
            case 1:
            case 4:
            case 7:
                if (innerW < w / 3)
                    *out = x + w / 6 - (innerW >> 1);
                else
                    *out = x;
                break;
            case 2:
            case 5:
            case 8:
                *out = x + (w >> 1) - (innerW >> 1);
                break;
            default:
                if (innerW < w / 3)
                    *out = x + w * 5 / 6 - (innerW >> 1);
                else
                    *out = x + w - innerW;
                break;
            }
        }
        if (uint32_t(anchorMode) >= 10)
            return;
        jumpTable();
        switch (anchorMode)
        {
        case 0:
            return;
        case 1:
        case 2:
        case 3:
            if (innerH < h / 3)
            {
                *out2 = y + h / 6 - (innerH >> 1);
                return;
            }
            *out2 = y;
            return;
        case 4:
        case 5:
        case 6:
            *out2 = y + (h >> 1) - (innerH >> 1);
            return;
        default:
            if (innerH < h / 3)
            {
                *out2 = y + h * 5 / 6 - (innerH >> 1);
                return;
            }
            *out2 = y + h - innerH;
            return;
        }
    }

    // DrawMaru(sceVif1Packet *, int, int, int, int, int, int, int, int): it calls sceVif1PkAddGsAD, cosf, sinf, fptosi.
    DC_FUNCTION(0x150bb0, "DrawMaru__FP13sceVif1Packetiiiiiiii", void, DrawMaru, (int vif1Packet, int x, int y, int cellW, int cellH, int frameY, int unused, int balloonShape, int blend))
    {
        sceVif1PkAddGsAD(vif1Packet, 0, (uint64_t(blend) << 7) | 325);
        sceVif1PkAddGsAD(vif1Packet, 1, 0x180bfbfbf);
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((x + (cellW >> 1)) << 4) + 27648) | (uint64_t(((y + (cellH >> 1) - frameY) << 4) + 30976) << 16));
        Float wobble = 0.0f;
        int i = 0;
        while (turn(wobble < 128.0f))
        {
            Float angle = 6.2831855f * wobble / 128.0f;
            Float cosine = cosf(angle);
            Float sine = sinf(angle);
            if (balloonShape == 1)
            {
                int i2 = i & 1;
                if (i < 0 && i2)
                    i2 -= 2;
                if (i2 == 1)
                {
                    cosine *= 0.9f;
                    sine *= 0.85f;
                }
            }
            int px = fptosi((cosine + 1.0f) * Float(cellW) / 2.0f);
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((px + x) << 4) + 27648) | (uint64_t(((fptosi((sine + 1.0f) * Float(cellH) / 2.0f) + (y - frameY)) << 4) + 30976) << 16));
            if (balloonShape == 1)
                wobble += RandTbl->values[i];
            else
                wobble += 4.0f;
            i++;
        }
        wobble = 1.0f;
        Float wobble2 = 0.0f;
        if (balloonShape == 1)
        {
            int i2 = i & 1;
            if (i < 0 && i2)
                i2 -= 2;
            if (i2 == 1)
            {
                wobble = Float(1.0f) * 0.9f;
                wobble2 = Float(0.0f) * 0.85f;
            }
        }
        int px = fptosi((wobble + 1.0f) * Float(cellW) / 2.0f);
        sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((px + x) << 4) + 27648) | (uint64_t(((fptosi((wobble2 + 1.0f) * Float(cellH) / 2.0f) + (y - frameY)) << 4) + 30976) << 16));
    }
    DC_REPLACED(0x150bb0);

    // ClsMes::MakeFukidashi_sub(sceVif1Packet *, int): it calls sceVif1PkAddGsAD, LinerInterpolation, fptosi, DrawMaru,
    // cosf, sinf.
    DC_FUNCTION(0x150f50, "MakeFukidashi_sub__6ClsMesFP13sceVif1Packeti", void, ClsMes_MakeFukidashi_sub, (Pointer<ClsMes> self, int vif1Packet, int arg9))
    {
        Frame<0x160> frame;
        Pointer<StackArgs> stackArgs(frame + 0x0);
        Pointer<uint32_t> values(frame + 0xc8);
        Pointer<uint32_t> values2(frame + 0xe0);
        int frameY = self->frameY;
        int centerY = self->centerY;
        if (centerY < frameY)
            frameY = centerY;
        if (self->tailOn)
        {
            if (self->tailCorner0Y < frameY)
                frameY = self->tailCorner0Y;
            if (self->tailCorner1Y < frameY)
                frameY = self->tailCorner1Y;
            if (self->tailTipY < frameY)
                frameY = self->tailTipY;
            if (self->balloonShape == 2)
            {
                int tipY = self->tailTipY - 5;
                if (tipY < frameY)
                    frameY = tipY;
            }
        }
        Float fade = self->fade;
        Float frameWidth = Float(self->frameWidth) * fade;
        Float frameHeight = Float(self->frameHeight) * fade;
        copyBlock(values2, 0x253fa0, 120, 16);
        int balloonShape = self->balloonShape;
        if (!balloonShape)
        {
            sceVif1PkAddGsAD(vif1Packet, 0, (uint64_t(arg9) << 7) | 325);
            sceVif1PkAddGsAD(vif1Packet, 1, 0x180bfbfbf);
            values[0] = fptosi(LinerInterpolation(Float(self->centerX), Float(self->frameX), self->fade));
            int py = fptosi(LinerInterpolation(Float(self->centerY), Float(self->frameY), self->fade));
            int point2 = fptosi(randTbl().values[0]);
            int x;
            int y;
            for (int point = 0; turn(point < 15); point++)
            {
                int i = point2 & 1;
                if (point2 < 0 && i)
                    i -= 2;
                if (i)
                    x = fptosi(frameWidth * (1.0f - stackArgs.as<MakeFukidashiSubFrame>()->points[point].x));
                else
                    x = fptosi(frameWidth * stackArgs.as<MakeFukidashiSubFrame>()->points[point].x);
                if (point2 >= 2)
                    y = fptosi(frameHeight * (1.0f - stackArgs.as<MakeFukidashiSubFrame>()->points[point].y));
                else
                    y = fptosi(frameHeight * stackArgs.as<MakeFukidashiSubFrame>()->points[point].y);
                sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(int(((x + values[0]) << 4) + 27648)) | (uint64_t(((y + py - frameY) << 4) + 30976) << 16));
            }
        }
        else if (balloonShape != 1 && balloonShape != 2)
        {
            int centerX = fptosi(LinerInterpolation(Float(self->centerX), Float(self->frameX), self->fade));
            int centerY2 = fptosi(LinerInterpolation(Float(self->centerY), Float(self->frameY), self->fade));
            sceVif1PkAddGsAD(vif1Packet, 0, (uint64_t(arg9) << 7) | 325);
            sceVif1PkAddGsAD(vif1Packet, 1, 0x180bfbfbf);
            int px = fptosi(frameWidth);
            int py = fptosi(frameHeight);
            values[1] = py;
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((centerX + (px >> 1)) << 4) + 27648) | (uint64_t(((centerY2 + (py >> 1) - frameY) << 4) + 30976) << 16));
            Float wobble = 0.0f;
            int count = 0;
            while (turn(wobble < 128.0f))
            {
                Float angle = 6.2831855f * wobble / 128.0f;
                Float cosine = cosf(angle);
                Float sine = sinf(angle);
                values[2] = count << 2;
                angle = asFloat(*Pointer<uint32_t>(values[2] + RandTbl2.address));
                Float offsetY = (sine * angle + 0.5f) * Float(int(values[1]));
                py = fptosi((cosine * angle + 0.5f) * Float(px));
                sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((py + centerX) << 4) + 27648) | (uint64_t(((fptosi(offsetY) + (centerY2 - frameY)) << 4) + 30976) << 16));
                wobble += asFloat(*Pointer<uint32_t>(values[2] + RandTbl.address));
                count++;
            }
            Float randValue = randTbl2().values[0];
            wobble = (0.0f * randValue + 0.5f) * Float(int(values[1]));
            px = fptosi((1.0f * randValue + 0.5f) * Float(px));
            sceVif1PkAddGsAD(vif1Packet, 4, uint64_t(((px + centerX) << 4) + 27648) | (uint64_t(((fptosi(wobble) + (centerY2 - frameY)) << 4) + 30976) << 16));
        }
        else
        {
            int x = fptosi(LinerInterpolation(Float(self->centerX), Float(self->frameX), self->fade));
            int y = fptosi(LinerInterpolation(Float(self->centerY), Float(self->frameY), self->fade));
            balloonShape = self->balloonShape;
            if (balloonShape == 1)
            {
                int cellW = fptosi(frameWidth);
                int cellH = fptosi(frameHeight);
                stackArgs->arg9 = uint64_t(arg9);
                DrawMaru(vif1Packet, x, y, cellW, cellH, frameY, 32, balloonShape, stackArgs->arg9);
            }
            else
            {
                int halfSize = fptosi(frameWidth);
                int cellW = halfSize - self->cellW;
                halfSize = fptosi(frameHeight) >> 1;
                int cellH = fptosi(Float(halfSize) + 1.5f * Float(self->cellH));
                stackArgs->arg9 = uint64_t(arg9);
                DrawMaru(vif1Packet, x, y, cellW, cellH, frameY, 32, 0, stackArgs->arg9);
                Float cellH2 = 1.5f * Float(self->cellH);
                cellW = self->cellW;
                y = fptosi(Float(y + halfSize) - cellH2);
                int cellW2 = fptosi(frameWidth) - cellW;
                cellH = fptosi(Float(halfSize) + cellH2);
                stackArgs->arg9 = uint64_t(arg9);
                DrawMaru(vif1Packet, x + cellW, y, cellW2, cellH, frameY, 32, 0, stackArgs->arg9);
            }
        }
        if (self->tailOn)
        {
            if (self->balloonShape == 2)
            {
                int dotX = fptosi(LinerInterpolation(Float(self->centerX), Float(self->tailBaseX + self->tailTipX >> 1), self->fade));
                int dotY = fptosi(LinerInterpolation(Float(self->centerY), Float(self->tailBaseY + self->tailTipY >> 1), self->fade));
                stackArgs->arg9 = uint64_t(arg9);
                DrawMaru(vif1Packet, dotX - 10, dotY - 10, 20, 20, frameY, 32, 0, stackArgs->arg9);
                dotX = fptosi(LinerInterpolation(Float(self->centerX), Float(self->tailTipX), self->fade));
                dotY = fptosi(LinerInterpolation(Float(self->centerY), Float(self->tailTipY), self->fade));
                stackArgs->arg9 = uint64_t(arg9);
                DrawMaru(vif1Packet, dotX - 5, dotY - 5, 10, 10, frameY, 32, 0, stackArgs->arg9);
            }
            else
            {
                sceVif1PkAddGsAD(vif1Packet, 0, (uint64_t(arg9) << 7) | 323);
                sceVif1PkAddGsAD(vif1Packet, 1, 0x180bfbfbf);
                int tipX = fptosi(LinerInterpolation(Float(self->centerX), Float(self->tailTipX), self->fade));
                sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((tipX << 4) + 27648) | (uint64_t(((fptosi(LinerInterpolation(Float(self->centerY), Float(self->tailTipY), self->fade)) - frameY) << 4) + 30976) << 16));
                tipX = fptosi(LinerInterpolation(Float(self->centerX), Float(self->tailCorner0X), self->fade));
                sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((tipX << 4) + 27648) | (uint64_t(((fptosi(LinerInterpolation(Float(self->centerY), Float(self->tailCorner0Y), self->fade)) - frameY) << 4) + 30976) << 16));
                tipX = fptosi(LinerInterpolation(Float(self->centerX), Float(self->tailCorner1X), self->fade));
                sceVif1PkAddGsAD(vif1Packet, 4, uint64_t((tipX << 4) + 27648) | (uint64_t(((fptosi(LinerInterpolation(Float(self->centerY), Float(self->tailCorner1Y), self->fade)) - frameY) << 4) + 30976) << 16));
            }
        }
    }
    DC_REPLACED(0x150f50);
}
