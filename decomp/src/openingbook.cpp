// The opening's book (OpeningBookKey, a frame of it): its file read, the text window made, the pages faded in and
// out, then the hero's name entered. The menu buffer's place in the book's file left guest RAM for the native world
// (world.h: openingBookBuffer); this routine is its only reader and writer. The book's own state (0x1DABC70..7C,
// halfwords) is the typed record world().openBook (half1 reaches it as the original does); the message object (ClsMes at 0x1DA2350) stays in guest memory.
#include "dc/decomp/records.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kBook = 0x1db0000, kMes = 0x1da0000;
        // The book's halfwords, from kBook.
        constexpr int32_t kMade = -0x4390, kFile = -0x438e, kName = -0x438c, kPage = -0x438a, kStep = -0x4388,
                          kTimer = -0x4386, kAlpha = -0x4384;
        constexpr uint32_t kReadBG = 0x13ece0, kReadBGSync = 0x13ee30, kGetReadBGFile = 0x13ec60, kGetPackFile = 0x13f720,
                           kDeleteTextureBlock = 0x133700, kTextureBlockSync = 0x133a60, kLoadTextureBlockEX = 0x1340c0,
                           kMenuCalcBufAlignment = 0x22bc00, kInitMesWinTbl = 0x14f590, kSetMesFukidashi = 0x14dbb0,
                           kGetMenuLangFlag = 0x22ba00, kSetBuff = 0x14da00, kMakeMesWin = 0x150550, kPadPushed = 0x12b870,
                           kInitNameRegist = 0x2384a0, kNameEnterKey = 0x23a840;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint64_t sh(int16_t v) { return static_cast<uint64_t>(static_cast<int64_t>(v)); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }

        // A global as the original reaches it: at (r1) loaded with its upper half first.
        uint32_t &word1(const Call &call, uint32_t base, int32_t off)
        {
            call.ctx->r[1].ud[0] = base;
            return word(call, base + static_cast<uint32_t>(off));
        }
        // The book's halfwords (world().openBook) as the original reaches them: at (r1) with r1 = kBook.
        int16_t &half1(const Call &call, int32_t off)
        {
            call.ctx->r[1].ud[0] = kBook;
            OpenBook &b = world().openBook;
            switch (off)
            {
            case kMade: return b.shown;
            case kFile: return b.textureBlock;
            case kName: return b.nameKind;
            case kPage: return b.page;
            case kStep: return b.step;
            case kTimer: return b.fade;
            default: return b.windowWord; // kAlpha
            }
        }
    }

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
        int step = w.openBook.step;
        if (uint32_t(step) >= 6)
            return 0;
        jumpTable();
        switch (step)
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
                *Pointer<uint32_t>(frame + 0x4c) = GetPackFile2(readBGFile->data, 0x29f6f8, 0);
                CTextureManager_DeleteTextureBlock(0x1c75870, w.openBook.textureBlock);
                CTextureManager_CleanUpTextureList(0x1c75870);
                CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x40);
                // The menu buffer: past the file's data (its size rounded down to 16), 16 more, aligned.
                w.openingBookBuffer = readBGFile->data + ((int(readBGFile->size) >> 4) << 4) + 16;
                w.openingBookBuffer = MenuCalcBufAlignment(w.openingBookBuffer);
                int packFile2 = GetPackFile2(readBGFile->data, 0x29f708, 0);
                // The message window: its place, size and defaults.
                *Pointer<uint32_t>(0x1da2368) = 70;
                *Pointer<uint32_t>(0x1da236c) = 10;
                *Pointer<uint32_t>(0x1da2370) = 0;
                *Pointer<uint32_t>(0x1da2374) = 0;
                *Pointer<uint32_t>(0x1da2378) = 0;
                *Pointer<uint32_t>(0x1da23e0) = 0;
                *Pointer<uint32_t>(0x1da23e4) = 1;
                *Pointer<uint32_t>(0x1da23f4) = *Pointer<uint32_t>(0x1da23f8);
                *Pointer<uint32_t>(0x1da23fc) = 0;
                *Pointer<uint32_t>(0x1da2404) = 0;
                *Pointer<uint32_t>(0x1da2408) = 0;
                *Pointer<uint32_t>(0x1da240c) = 0;
                *Pointer<uint32_t>(0x1da2410) = 0;
                ClsMes_InitMesWinTbl(0x1da2350);
                *Pointer<uint32_t>(0x1da39fc) = *Pointer<uint32_t>(0x1da39f8);
                *Pointer<uint32_t>(0x1da3a00) = 0;
                *Pointer<uint32_t>(0x1da3a04) = 0;
                *Pointer<uint32_t>(0x1da3a08) = 0;
                *Pointer<uint32_t>(0x1da3a0c) = -1;
                *Pointer<uint32_t>(0x1da3a24) = 128;
                for (int i4 = 0; turn(i4 < 10); i4++)
                    *Pointer<uint32_t>((i4 << 2) + 0x1da3a30) = -1;
                for (int i5 = 0; turn(i5 < 8); i5++)
                    *Pointer<uint32_t>((i5 << 2) + 0x1da3a58) = 0;
                *Pointer<uint32_t>(0x1da3a78) = 0;
                *Pointer<uint32_t>(0x1da3a7c) = 0;
                *Pointer<uint32_t>(0x1da3a80) = 1;
                *Pointer<uint32_t>(0x1da3a84) = 0;
                *Pointer<uint32_t>(0x1da3a88) = -1;
                *Pointer<uint32_t>(0x1da3a8c) = -1;
                *Pointer<uint32_t>(0x1da3a90) = -1;
                *Pointer<uint32_t>(0x1da3a94) = 0;
                *Pointer<uint32_t>(0x1da3a98) = 0;
                for (int i6 = 0; turn(i6 < 10); i6++)
                {
                    int n = i6 << 3;
                    *Pointer<uint32_t>(n + 0x1da3aa0) = -1;
                    *Pointer<uint32_t>(n + 0x1da3aa4) = -1;
                }
                ClsMes_SetMesFukidashi(0x1da2350, 4);
                *Pointer<uint32_t>(0x1da23f4) = 0;
                *Pointer<uint32_t>(0x1da23f8) = 0;
                *Pointer<uint32_t>(0x1da3a14) = 1;
                *Pointer<uint32_t>(0x1da3a1c) = 1;
                *Pointer<uint32_t>(0x1da2360) = 40;
                *Pointer<uint32_t>(0x1da2364) = 3;
                int menuLangFlag = GetMenuLangFlag();
                if (menuLangFlag > 0)
                    --*Pointer<uint32_t>(0x1da2358);
                *Pointer<uint32_t>(0x1da3a9c) = 26;
                *Pointer<uint32_t>(0x1da3b00) = 0x1cf8c40;
                ClsMes_SetBuff(0x1da2350, packFile2);
                *Pointer<uint32_t>(0x1da3a24) = w.openBook.windowWord;
                w.openBook.shown = 1;
                w.openBook.fade = 128;
                int n2 = frame + 0x68;
                int n3 = *Pointer<int16_t>(0x2a2214);
                int n4 = *Pointer<uint8_t>(0x2a2216);
                *Pointer<uint32_t>(n2) = *Pointer<uint32_t>(0x2a2210);
                *Pointer<uint16_t>(n2 + 4) = n3;
                *Pointer<uint8_t>(n2 + 6) = n4;
                *Pointer<uint32_t>(0x1da2354) = int8_t(*Pointer<uint8_t>(menuLangFlag + (frame + 0) + 104)) + 300;
                *Pointer<uint32_t>(0x1da3a0c) = -1;
                ClsMes_MakeMesWin(0x1da2350, 100);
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
            if (!CGamePad_Down(0x1cbc540, 64))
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
            ClsMes_MakeMesWin(0x1da2350, w.openBook.page + 100);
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
            *Pointer<uint32_t>(0x1da3a14) = 0;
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
        LoadFileBGMenuData(0x29f6c8, menuCalcBufAlignment);
        w.openBook.textureBlock = *Pointer<uint16_t>(a1);
        w.openBook.nameKind = *Pointer<uint16_t>(a1 + 4);
        w.openBook.shown = 0;
        w.openBook.step = 0;
        w.openBook.page = 0;
        w.openBook.fade = 128;
        w.openBook.windowWord = 0;
    }
}
