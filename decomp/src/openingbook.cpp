// The opening's book (OpeningBookKey, a frame of it): its file read, the text window made, the pages faded in and
// out, then the hero's name entered. The menu buffer's place in the book's file left guest RAM for the native world
// (world.h: openingBookBuffer); this routine is its only reader and writer. The book's own state (0x1DABC70..7C,
// halfwords) is the typed record world().openBook (half1 reaches it as the original does); the message object (ClsMes at 0x1DA2350) stays in guest memory.
#include "dc/decomp/records.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // int OpeningBookKey(): the background reads served (ReadBG), then by step (0x1DABC78, a jump table at 0x29F720):
    // 0, the book's file once read (its textures loaded, the menu buffer placed after them, the window's message laid
    // out and made: page 0x64), then the fade in (timer 0x80); 1, the page fading in (alpha + 2 up to 0x80); 2,
    // fading out (alpha - 2), then the next page (MakeMesWin(0x64 + page)) and step 1; 3, a button (pad 0x40) for
    // the next page, after the tenth step 4; 4, the last fade out, then the name entry set up (step 5); 5, the name
    // entered (NameEnterKey's answer returned). 0 otherwise.
    DC_FUNCTION(0x23cf10, "OpeningBookKey__Fv", int, OpeningBookKey, ())
    {
        Frame<0x70> frame;
        World &w = world();
        ReadBG();
        int step2 = w.openBook.step;
        if (uint32_t(step2) >= 6)
            return 0;
        jumpTable();
        switch (step2)
        {
        case 0:
            if (!w.openBook.shown && !ReadBGSync())
            {
                int i = 0x295fc0;
                int i2 = frame + 0x40;
                int i3 = 2;
                do
                {
                    Quad quad = *Pointer<Quad>(i);
                    i += 16;
                    i3--;
                    *Pointer<Quad>(i2) = quad;
                    i2 += 16;
                } while (turn(i3 > 0));
                *Pointer<uint32_t>(i2) = *Pointer<uint32_t>(i);
                int textureBlock = w.openBook.textureBlock;
                *Pointer<uint32_t>(frame + 0x44) = textureBlock;
                *Pointer<uint32_t>(frame + 0x50) = textureBlock;
                Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
                *Pointer<uint32_t>(frame + 0x4c) = GetPackFile2(readBGFile->data, 0x29f6f8 /* "opentex.img" */, 0);
                CTextureManager_DeleteTextureBlock(TexManager, w.openBook.textureBlock);
                CTextureManager_CleanUpTextureList(TexManager);
                CTextureManager_LoadTextureBlockEX(TexManager, -1, frame + 0x40);
                // The menu buffer: past the file's data (its size rounded down to 16), 16 more, aligned.
                w.openingBookBuffer = readBGFile->data + ((readBGFile->size >> 4) << 4) + 16;
                w.openingBookBuffer = MenuCalcBufAlignment(w.openingBookBuffer);
                int packFile2 = GetPackFile2(readBGFile->data, 0x29f708 /* "opmes.bin" */, 0);
                // The message window: its place, size and defaults.
                CommonMenuMes2->cols = 70;
                CommonMenuMes2->rows = 10;
                CommonMenuMes2->lineCount = 0;
                CommonMenuMes2->textWidthPx = 0;
                CommonMenuMes2->textHeightPx = 0;
                CommonMenuMes2->fade = 0.0f;
                CommonMenuMes2->fadeIn = 1;
                CommonMenuMes2->textSpeed = CommonMenuMes2->textSpeedNormal;
                CommonMenuMes2->pageEnd = 0;
                CommonMenuMes2->shownChars = 0.0f;
                CommonMenuMes2->entriesDone = 0;
                CommonMenuMes2->pageStart = 0;
                CommonMenuMes2->pageLast = 0;
                ClsMes_InitMesWinTbl(CommonMenuMes2);
                CommonMenuMes2->clutDefault = CommonMenuMes2->clutNow;
                CommonMenuMes2->waitFrames = 0;
                CommonMenuMes2->pageFrames = 0;
                CommonMenuMes2->pageAutoFrames = 0;
                CommonMenuMes2->mesId = -1;
                CommonMenuMes2->alpha = 128;
                for (int i4 = 0; turn(i4 < 10); i4++)
                    CommonMenuMes2->textVars[i4] = -1;
                for (int i4 = 0; turn(i4 < 8); i4++)
                    CommonMenuMes2->numbers[i4] = 0;
                CommonMenuMes2->number = 0;
                CommonMenuMes2->numberSigned = 0;
                CommonMenuMes2->numberZero = 1;
                CommonMenuMes2->numberNarrow = 0;
                CommonMenuMes2->extraW = -1;
                CommonMenuMes2->extraH = -1;
                CommonMenuMes2->cursorLine = -1;
                CommonMenuMes2->cursorY = 0;
                CommonMenuMes2->cursorOnly = 0;
                for (int i4 = 0; turn(i4 < 10); i4++)
                {
                    CommonMenuMes2->lines[i4].x = -1;
                    CommonMenuMes2->lines[i4].y = -1;
                }
                ClsMes_SetMesFukidashi(CommonMenuMes2, 4);
                CommonMenuMes2->textSpeed = 0.0f;
                CommonMenuMes2->textSpeedNormal = 0.0f;
                CommonMenuMes2->endCursor = 1;
                CommonMenuMes2->centerText = 1;
                CommonMenuMes2->maxCols = 40;
                CommonMenuMes2->maxRows = 3;
                int menuLangFlag = GetMenuLangFlag();
                if (menuLangFlag > 0)
                    CommonMenuMes2->cellW--;
                CommonMenuMes2->fontTexture = 26;
                CommonMenuMes2->glyphBuf = MesWinTexBuff_02.address;
                ClsMes_SetBuff(CommonMenuMes2, packFile2);
                CommonMenuMes2->alpha = w.openBook.windowWord;
                w.openBook.shown = 1;
                w.openBook.fade = 128;
                int n = *Pointer<int16_t>(0x2a2214);
                int n2 = *Pointer<uint8_t>(0x2a2216);
                *Pointer<uint32_t>(frame + 0x68) = *Pointer<uint32_t>(0x2a2210);
                *Pointer<uint16_t>(frame + 0x68 + 4) = n;
                *Pointer<uint8_t>(frame + 0x68 + 6) = n2;
                CommonMenuMes2->y = int8_t(*Pointer<uint8_t>(menuLangFlag + (frame + 0) + 104)) + 300;
                CommonMenuMes2->mesId = -1;
                ClsMes_MakeMesWin(CommonMenuMes2, 100);
            }
            // Made: the timer down to 0, then step 1 (alpha from 0).
            if (w.openBook.shown)
            {
                w.openBook.fade--;
                if (w.openBook.fade <= 0)
                    w.openBook.fade = 0;
            }
            if (w.openBook.fade > 0)
                return 0;
            w.openBook.step = 1;
            w.openBook.windowWord = 0;
            return 0;
        case 1:
            w.openBook.windowWord += 2;
            if (w.openBook.windowWord < 128)
                return 0;
            w.openBook.windowWord = 128;
            w.openBook.step = 2;
            w.openBook.fade = 0;
            return 0;
        case 2:
            if (!CGamePad_Down(GamePad, 64))
                return 0;
            w.openBook.step = 3;
            if (w.openBook.page < 11)
                return 0;
            w.openBook.step = 4;
            return 0;
        case 3:
            w.openBook.windowWord -= 2;
            if (w.openBook.windowWord > 0)
                return 0;
            w.openBook.windowWord = 0;
            w.openBook.page++;
            ClsMes_MakeMesWin(CommonMenuMes2, w.openBook.page + 100);
            w.openBook.step = 1;
            return 0;
        case 4:
        {
            w.openBook.windowWord--;
            int windowWord = w.openBook.windowWord;
            if (windowWord > 0)
                return 0;
            if (w.openBook.step != 4)
                return 0;
            if (windowWord > 0)
                return 0;
            CommonMenuMes2->endCursor = 0;
            InitNameRegist(0, w.openBook.nameKind, w.openingBookBuffer);
            w.openBook.step = 5;
            return 0;
        }
        default:
            return NameEnterKey();
        }
    }

    // void InitOpeningBook(...): the opening book set up (its pages read).
    DC_FUNCTION(0x23ce60, "InitOpeningBook__FP1Pi", void, InitOpeningBook, (int a0, int a1))
    {
        World &w = world();
        int readBuffer = a0;
        if (!a0)
            readBuffer = w.readBuffer;
        int menuCalcBufAlignment = MenuCalcBufAlignment(readBuffer);
        StartReadBG();
        LoadFileBGMenuData(0x29f6c8 /* "openbook.pak" */, menuCalcBufAlignment);
        w.openBook.textureBlock = *Pointer<uint16_t>(a1);
        w.openBook.nameKind = *Pointer<uint16_t>(a1 + 4);
        w.openBook.shown = 0;
        w.openBook.step = 0;
        w.openBook.page = 0;
        w.openBook.fade = 128;
        w.openBook.windowWord = 0;
    }
}
