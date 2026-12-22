// The in-game manual (the main menu's "manual"): its set-up (InitMenuManual), its message buffer and windows
// (SetManualMsgBuffer), its keys (MenuManualKey), its drawing (DrawManualMsg) and its exit (ExitManualMenu). The
// pointer they keep to the manual's message object (a ClsMes, 0x1DA9080) left guest RAM for the native world
// (world.h: manualMes); these are its only readers and writers. The manual's own state (0x1DAA870.., halfwords and
// words below kB) and the second message object (0x1DA3B10) stay in guest memory.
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

    // void DrawManualMsg(): with the manual loaded, its frame (0x22D0E0) and its message (at 0x86, 0x46; its alpha
    // 0x80, or 0x50 on the contents, cursor -1) stepped and drawn; then the second window's message: the part's
    // title (1000 * part + 1000, at 0x86, 0xEE) on the contents, the page's text (1000 * part + 1100 + 10 * (page
    // + 1) + image, at 0x78, 0x158) in step 4, made when it changed, hidden for none.
    DC_FUNCTION(0x233be0, "DrawManualMsg__Fv", void, DrawManualMsg, ())
    {
        World &w = world();
        if (!g_ManualMenu->loaded)
            return;
        MenuTextureReload(CommonMenuMes3->fontTexture);
        w.manualMes->x = 134;
        w.manualMes->y = 70;
        int manualMes = w.manualMes.address;
        int n = *Pointer<int16_t>(AddressOf(g_ManualMenu, gap00A[0]).address);
        if (n < 0)
        {
            *Pointer<uint32_t>(manualMes + 5844) = n != -1 ? 128 : 80;
            ClsMes_Step(w.manualMes);
            ClsMes_DrawMesWin(w.manualMes);
        }
        int n2 = 0;
        if (*Pointer<int16_t>(AddressOf(g_ManualMenu, gap00A[0]).address) == -1)
        {
            CommonMenuMes3->anchorMode = -1;
            int part = g_ManualMenu->part;
            n2 = part * 1000 + 1000;
            CommonMenuMes3->fitToText = 1;
            CommonMenuMes3->x = 134;
            CommonMenuMes3->y = 238;
        }
        if (g_ManualMenu->step == 4)
        {
            CommonMenuMes3->fitToText = 1;
            CommonMenuMes3->anchorMode = 8;
            int part = g_ManualMenu->part;
            int n3 = g_ManualMenu->page + 1;
            n2 = int16_t(g_ManualMenu->image) + (part * 1000 + 1100 + n3 * 10);
            CommonMenuMes3->x = 120;
            CommonMenuMes3->y = 344;
        }
        if (CommonMenuMes3->mesId != n2)
            ClsMes_MakeMesWin(CommonMenuMes3, n2);
        if (n2 <= 0)
            CommonMenuMes3->fitToText = 0;
        ClsMes_Step(CommonMenuMes3);
        ClsMes_DrawMesWin(CommonMenuMes3);
    }

    // void InitMenuManual(int *textures, int buffer): the menu buffer placed (aligned), the manual's file read
    // (0x29F330, in the background), its three textures kept, its state cleared (cursor -2), its message object set
    // (0x1DA9080: alpha 0, 16 x 16 characters) and the menu's texts and height kept.
    DC_FUNCTION(0x233dd0, "InitMenuManual__FPiP1", void, InitMenuManual, (int textures, int buffer2))
    {
        World &w = world();
        g_ManualMenu->readBuffer = buffer2;
        g_ManualMenu->readBuffer = MenuCalcBufAlignment(g_ManualMenu->readBuffer);
        int readBuffer = g_ManualMenu->readBuffer;
        StartReadBG();
        LoadFileBGMenuData(0x29f330 /* "manual/mndata.pak" */, readBuffer);
        ReadBG();
        g_ManualMenu->loaded = 0;
        g_ManualMenu->imagesEntered = 0;
        g_ManualMenu->textureBlock0 = *Pointer<int16_t>(textures);
        g_ManualMenu->textureBlock1 = *Pointer<int16_t>(textures + 4);
        g_ManualMenu->textureBlock2 = *Pointer<int16_t>(textures + 8);
        g_ManualMenu->step = 0;
        g_ManualMenu->part = 0;
        *Pointer<int16_t>(AddressOf(g_ManualMenu, gap00A[0]).address) = -2;
        g_ManualMenu->page = 0;
        *Pointer<uint32_t>(AddressOf(g_ManualMenu, gap018[0]).address) = 0;
        w.manualMes = EastKingMsgCls;
        w.manualMes->alpha = 0;
        w.manualMes->word2C = 16;
        w.manualMes->word30 = 16;
        *Pointer<uint32_t>(AddressOf(g_ManualMenu, gap028[0]).address) = CommonMenuMes3->textBuf;
        *Pointer<uint32_t>(AddressOf(g_ManualMenu, gap028[4]).address) = CommonMenuMes1->textBuf;
        *Pointer<int16_t>(AddressOf(g_ManualMenu, gap00E[0]).address) = *Pointer<int16_t>(AddressOf(CommonMenuMes3, cellW).address);
    }

    // int SetManualMsgBuffer(): once the manual's file is read, its texture block (the first texture's, from the
    // file's pack) loaded, the menu buffer placed after the file, the manual's message object reset (windows, its
    // font, the "manual" text from the pack, message 100) and the second object's too (its buffer, the menu's
    // height); the manual then loaded. Whether it is.
    DC_FUNCTION(0x233f00, "SetManualMsgBuffer__Fv", int, SetManualMsgBuffer, ())
    {
        Frame<0x80> frame;
        Pointer<uint32_t> values(frame + 0x30);
        Pointer<char> text(frame + 0x60);
        World &w = world();
        if (!g_ManualMenu->loaded && !ReadBGSync())
        {
            Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
            copyBlock(values, 0x2957a0, 36, 16);
            int textureBlock0 = g_ManualMenu->textureBlock0;
            values[1] = textureBlock0;
            values[4] = textureBlock0;
            copyBytes(text, 0x2957d0 /* "mncursor.img" */, 32);
            values[3] = GetPackFile2(readBGFile->data, text, 0);
            CTextureManager_DeleteTextureBlock(TexManager, g_ManualMenu->textureBlock0);
            CTextureManager_CleanUpTextureList(TexManager);
            CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
            g_ManualMenu->readBuffer = readBGFile->data + ((readBGFile->size >> 4) << 4) + 16;
            Pointer<ClsMes> manualMes = w.manualMes;
            manualMes->cols = 70;
            manualMes->rows = 10;
            manualMes->lineCount = 0;
            manualMes->textWidthPx = 0;
            manualMes->textHeightPx = 0;
            manualMes->fade = 0.0f;
            manualMes->fadeIn = 1;
            manualMes->textSpeed = manualMes->textSpeedNormal;
            manualMes->pageEnd = 0;
            manualMes->shownChars = 0.0f;
            manualMes->entriesDone = 0;
            manualMes->pageStart = 0;
            manualMes->pageLast = 0;
            ClsMes_InitMesWinTbl(manualMes);
            manualMes->clutDefault = manualMes->clutNow;
            manualMes->waitFrames = 0;
            manualMes->pageFrames = 0;
            manualMes->pageAutoFrames = 0;
            manualMes->mesId = -1;
            manualMes->alpha = 128;
            for (int i = 0; turn(i < 10); i++)
                manualMes->textVars[i] = -1;
            for (int i = 0; turn(i < 8); i++)
                manualMes->numbers[i] = 0;
            manualMes->number = 0;
            manualMes->numberSigned = 0;
            manualMes->numberZero = 1;
            manualMes->numberNarrow = 0;
            manualMes->extraW = -1;
            manualMes->extraH = -1;
            manualMes->cursorLine = -1;
            manualMes->cursorY = 0;
            manualMes->cursorOnly = 0;
            for (int i = 0; turn(i < 10); i++)
            {
                manualMes->lines[i].x = -1;
                manualMes->lines[i].y = -1;
            }
            ClsMes_Preset(w.manualMes, 4);
            int menuCommonFontW = GetMenuCommonFontW(GetMenuLangFlag(), -1);
            w.manualMes->cellW = menuCommonFontW;
            w.manualMes->cellH = 22;
            w.manualMes->fontTexture = 26;
            w.manualMes->glyphBuf = CommonMenuMes1->glyphBuf;
            for (int i = 0; turn(i < 10); i++)
                w.manualMes->textVars[i] = -1;
            int packFile2 = GetPackFile2(readBGFile->data, 0x29f348 /* "manual.bin" */, 0);
            ClsMes_SetBuff(w.manualMes, packFile2);
            w.manualMes->mesId = -1;
            w.manualMes->fitToText = 1;
            ClsMes_MakeMesWin(w.manualMes, 100);
            CommonMenuMes3->cols = 70;
            CommonMenuMes3->rows = 10;
            CommonMenuMes3->lineCount = 0;
            CommonMenuMes3->textWidthPx = 0;
            CommonMenuMes3->textHeightPx = 0;
            CommonMenuMes3->fade = 0.0f;
            CommonMenuMes3->fadeIn = 1;
            CommonMenuMes3->textSpeed = CommonMenuMes3->textSpeedNormal;
            CommonMenuMes3->pageEnd = 0;
            CommonMenuMes3->shownChars = 0.0f;
            CommonMenuMes3->entriesDone = 0;
            CommonMenuMes3->pageStart = 0;
            CommonMenuMes3->pageLast = 0;
            ClsMes_InitMesWinTbl(CommonMenuMes3);
            CommonMenuMes3->clutDefault = CommonMenuMes3->clutNow;
            CommonMenuMes3->waitFrames = 0;
            CommonMenuMes3->pageFrames = 0;
            CommonMenuMes3->pageAutoFrames = 0;
            CommonMenuMes3->mesId = -1;
            CommonMenuMes3->alpha = 128;
            for (int i = 0; turn(i < 10); i++)
                CommonMenuMes3->textVars[i] = -1;
            for (int i = 0; turn(i < 8); i++)
                CommonMenuMes3->numbers[i] = 0;
            CommonMenuMes3->number = 0;
            CommonMenuMes3->numberSigned = 0;
            CommonMenuMes3->numberZero = 1;
            CommonMenuMes3->numberNarrow = 0;
            CommonMenuMes3->extraW = -1;
            CommonMenuMes3->extraH = -1;
            CommonMenuMes3->cursorLine = -1;
            CommonMenuMes3->cursorY = 0;
            CommonMenuMes3->cursorOnly = 0;
            for (int i = 0; turn(i < 10); i++)
            {
                CommonMenuMes3->lines[i].x = -1;
                CommonMenuMes3->lines[i].y = -1;
            }
            ClsMes_Preset(CommonMenuMes3, 4);
            CommonMenuMes3->centerText = 0;
            ClsMes_SetBuff(CommonMenuMes3, packFile2);
            CommonMenuMes3->maxRows = 3;
            CommonMenuMes3->cellW = w.manualMes->cellW;
            for (int i = 0; turn(i < 10); i++)
                CommonMenuMes3->textVars[i] = -1;
            g_ManualMenu->loaded = 1;
        }
        return g_ManualMenu->loaded;
    }

    // void ExitManualMenu(): the manual's three textures deleted, the second object's window closed and the
    // manual's message hidden.
    DC_FUNCTION(0x234490, "ExitManualMenu__Fv", void, ExitManualMenu, ())
    {
        Frame<0x20> frame;
        Pointer<IntVector> intVector(frame + 0x10);
        World &w = world();
        copyBytes(intVector, 0x2957f0, 16);
        *intVector = {g_ManualMenu->textureBlock0, g_ManualMenu->textureBlock1, g_ManualMenu->textureBlock2};
        MenuTextureDelete(intVector);
        CommonMenuMes3->centerText = 1;
        CommonMenuMes3->cursorLine = -1;
        CommonMenuMes3->fitToText = 0;
        w.manualMes->cursorLine = -1;
        w.manualMes->fitToText = 0;
    }

    // int MenuManualKey(): the background reads served, then by step (a jump table at 0x29F360): 0, the message
    // buffer set (then step 2); 1, the exit after 32 frames (1 returned); 2, the contents: the cursor (-2 on the
    // parts, 0..3; -1 on the pages, 0..the part's count from 0x295800) moved by up/down (0x1000/0x4000), o (0x40)
    // in (to the pages, or into the page: its images loaded, step 3), x (0x20) out (to the parts, or step 1 with
    // the menu's texts back); 3, the images entered, step 5 after 32 frames once read; 5, step 4 after 32 frames;
    // 4, the page: o/x/d-pad (0x204A) the next message page or image (past the last, back to the contents), with
    // the image counts of three pages corrected; 0x8085 the previous; 0x20 back to the contents. 0, or 1 when the
    // manual is left.
    DC_FUNCTION(0x234530, "MenuManualKey__Fv", int, MenuManualKey, ())
    {
        Frame<0x60> frame;
        Pointer<MenuManualKeyFrame> menuManualKeyFrame(frame + 0x0);
        World &w = world();
        ReadBG();
        int step2 = g_ManualMenu->step;
        if (uint32_t(step2) >= 6)
            return 0;
        jumpTable();
        switch (step2)
        {
        case 0:
            if (!SetManualMsgBuffer())
                return 0;
            g_ManualMenu->step = 2;
            return 0;
        case 1:
            ++*Pointer<uint32_t>(AddressOf(g_ManualMenu, gap018[0]).address);
            if (int(*Pointer<uint32_t>(AddressOf(g_ManualMenu, gap018[0]).address)) < 33)
                return 0;
            ExitManualMenu();
            return 1;
        case 2:
        {
            int n = *Pointer<int16_t>(AddressOf(g_ManualMenu, gap00A[0]).address);
            int n2 = 0;
            int partLimits = 0;
            int n3 = 0;
            if (n == -2)
            {
                n2 = 0;
                partLimits = 3;
                n3 = AddressOf(g_ManualMenu, part).address;
            }
            if (n == -1)
            {
                copyBytes(AddressOf(menuManualKeyFrame, partLimits[0]), 0x295800, 16);
                n2 = 0;
                partLimits = menuManualKeyFrame->partLimits[int(g_ManualMenu->part)];
                n3 = AddressOf(g_ManualMenu, page).address;
            }
            if (!n3)
            {
                *Pointer<int16_t>(AddressOf(g_ManualMenu, gap00A[0]).address) = -2;
                g_ManualMenu->page = 0;
            }
            else
            {
                if (CGamePad_Down(GamePad, 4096))
                {
                    --*Pointer<uint32_t>(n3);
                    ComMenuSePlay(0);
                }
                if (CGamePad_Down(GamePad, 16384))
                {
                    ++*Pointer<uint32_t>(n3);
                    ComMenuSePlay(0);
                }
                if (int(*Pointer<uint32_t>(n3)) < n2)
                    *Pointer<uint32_t>(n3) = partLimits;
                if (partLimits < int(*Pointer<uint32_t>(n3)))
                    *Pointer<uint32_t>(n3) = n2;
                if (*Pointer<int16_t>(AddressOf(g_ManualMenu, gap00A[0]).address) == -2)
                {
                    w.manualMes->cursorLine = *Pointer<uint32_t>(n3);
                    CommonMenuMes3->cursorLine = -1;
                }
                else
                    CommonMenuMes3->cursorLine = *Pointer<uint32_t>(n3);
            }
            if (CGamePad_Down(GamePad, 64))
            {
                int n4 = *Pointer<int16_t>(AddressOf(g_ManualMenu, gap00A[0]).address);
                if (n4 == -1)
                {
                    *Pointer<int16_t>(AddressOf(g_ManualMenu, gap00A[0]).address) = n4 + 1;
                    g_ManualMenu->step = 3;
                    g_ManualMenu->image = 0;
                    ManualImgLoad();
                }
                else if (n4 == -2)
                {
                    *Pointer<int16_t>(AddressOf(g_ManualMenu, gap00A[0]).address) = n4 + 1;
                    CommonMenuMes3->cursorLine = 0;
                }
                ComMenuSePlay(1);
                return 0;
            }
            if (!CGamePad_Down(GamePad, 32))
                return 0;
            int n4 = *Pointer<int16_t>(AddressOf(g_ManualMenu, gap00A[0]).address);
            if (n4 < -1)
            {
                g_ManualMenu->step = 1;
                ClsMes_Preset(w.manualMes, 1);
                ClsMes_SetBuff(CommonMenuMes3, *Pointer<uint32_t>(AddressOf(g_ManualMenu, gap028[0]).address));
                for (int i = 0; turn(i < 10); i++)
                    CommonMenuMes3->textVars[i] = -1;
                ClsMes_Preset(CommonMenuMes3, 4);
                CommonMenuMes3->cellW = *Pointer<int16_t>(AddressOf(g_ManualMenu, gap00E[0]).address);
                ClsMes_SetBuff(w.manualMes, *Pointer<uint32_t>(AddressOf(g_ManualMenu, gap028[4]).address));
                ClsMes_Preset(w.manualMes, 1);
            }
            else if (n4 == -1)
            {
                *Pointer<int16_t>(AddressOf(g_ManualMenu, gap00A[0]).address) = n4 - 1;
                *Pointer<uint32_t>(n3) = 0;
            }
            ComMenuSePlay(2);
            return 0;
        }
        case 3:
            CommonMenuMes3->cursorLine = -1;
            w.manualMes->cursorLine = -1;
            ++*Pointer<uint32_t>(AddressOf(g_ManualMenu, gap018[0]).address);
            ManualImgEnter();
            if (!g_ManualMenu->imagesEntered)
                return 0;
            if (int(*Pointer<uint32_t>(AddressOf(g_ManualMenu, gap018[0]).address)) < 33)
                return 0;
            g_ManualMenu->step = 5;
            *Pointer<uint32_t>(AddressOf(g_ManualMenu, gap018[0]).address) = 0;
            return 0;
        case 4:
            CommonMenuMes3->cursorLine = -1;
            w.manualMes->cursorLine = -1;
            if (!CGamePad_Down(GamePad, 8266))
            {
                if (!CGamePad_Down(GamePad, 32901))
                {
                    if (!CGamePad_Down(GamePad, 32))
                        return 0;
                    *Pointer<int16_t>(AddressOf(g_ManualMenu, gap00A[0]).address) = -1;
                    g_ManualMenu->step = 2;
                    ComMenuSePlay(2);
                    return 0;
                }
                int part = g_ManualMenu->part;
                bool c = false;
                if (!part && g_ManualMenu->page == 4)
                    c = int16_t(g_ManualMenu->image) == 1;
                if (!c && part == 1 && g_ManualMenu->page == 1)
                    c = int16_t(g_ManualMenu->image) == 5;
                if (!c && part == 2 && g_ManualMenu->page == 3)
                    c = int16_t(g_ManualMenu->image) == 1;
                if (c)
                    g_ManualMenu->image--;
                else if (g_ManualMenu->pictureIndex > 0)
                {
                    g_ManualMenu->image--;
                    g_ManualMenu->pictureIndex--;
                }
                ComMenuSePlay(2);
                return 0;
            }
            if (ClsMes_State(CommonMenuMes3) == 5)
                ClsMes_GoNextPage(CommonMenuMes3);
            else if (ClsMes_State(CommonMenuMes3) == 3)
            {
                int nowManualPartTgaNum = GetNowManualPartTgaNum();
                g_ManualMenu->pictureIndex++;
                g_ManualMenu->image++;
                int part = g_ManualMenu->part;
                // The pages whose image count is one less (part 0 page 4 image 1, part 1 page 1 image 5, part 2
                // page 3 image 1), as the original tests them.
                bool c = false;
                if (!part && g_ManualMenu->page == 4)
                    c = int16_t(g_ManualMenu->image) == 1;
                if (!c && part == 1 && g_ManualMenu->page == 1)
                    c = int16_t(g_ManualMenu->image) == 5;
                if (!c && part == 2 && g_ManualMenu->page == 3)
                    c = int16_t(g_ManualMenu->image) == 1;
                if (c)
                    g_ManualMenu->pictureIndex--;
                if (g_ManualMenu->pictureIndex >= nowManualPartTgaNum)
                {
                    g_ManualMenu->step = 2;
                    *Pointer<int16_t>(AddressOf(g_ManualMenu, gap00A[0]).address) = -1;
                }
            }
            ComMenuSePlay(1);
            return 0;
        default:
            CommonMenuMes3->cursorLine = -1;
            w.manualMes->cursorLine = -1;
            ++*Pointer<uint32_t>(AddressOf(g_ManualMenu, gap018[0]).address);
            if (int(*Pointer<uint32_t>(AddressOf(g_ManualMenu, gap018[0]).address)) < 33)
                return 0;
            g_ManualMenu->step = 4;
            return 0;
        }
    }

    // DrawPrevNextCursor(): it calls CTextureManager::GetTexture, GetNowManualPartTgaNum, DrawMenu2DSprite.
    DC_FUNCTION(0x233a90, "DrawPrevNextCursor__Fv", void, DrawPrevNextCursor, ())
    {
        Frame<0xa0> frame;
        Pointer<DrawPrevNextCursorFrame> drawPrevNextCursorFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x70);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29f320 /* "mncursor" */, -1);
        if (!texture2)
            return;
        *intRect = {64, 0, 32, 32};
        copyBytes(AddressOf(drawPrevNextCursorFrame, cursorXs[0]), 0x2a21c0, 8);
        int nowManualPartTgaNum = GetNowManualPartTgaNum();
        int i = 0;
        while (turn(i < 2))
        {
            if (i || manualMenu().pictureIndex)
            {
                if (i == 1 && manualMenu().pictureIndex == nowManualPartTgaNum - 1)
                    return;
                DrawMenu2DSprite(texture2, Rect(drawPrevNextCursorFrame->cursorXs[i], 262, intRect->w, intRect->h), intRect, 128);
            }
            i++;
            intRect->y += 32;
        }
    }

    // GetNowManualMenuMode(): a leaf (no calls).
    DC_FUNCTION(0x234520, "GetNowManualMenuMode__Fv", int, GetNowManualMenuMode, ())
    {
        return manualMenu().step;
    }

    // MenuManualDraw(): it calls MenuTextureReload, GetNowManualPartTgaNum, fptosi, abs, litodp, _dpfle,
    // MenuTextureClip, GetVif1Packet and others.
    DC_FUNCTION(0x234cd0, "MenuManualDraw__Fv", void, MenuManualDraw, ())
    {
        Frame<0x90> frame;
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<IntRect> intRect2(frame + 0x70);
        Pointer<MenuClipV> menuClipV(frame + 0x84);
        Pointer<MenuClipY> menuClipY(frame + 0x88);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0x8c);
        int step2 = manualMenu().step;
        if (step2 >= 3 && step2 < 6 && manualMenu().imagesEntered)
        {
            MenuTextureReload(manualMenu().textureBlock1);
            int nowManualPartTgaNum = GetNowManualPartTgaNum();
            int pictureIndex = manualMenu().pictureIndex;
            int n = 0 - pictureIndex * 640;
            Float f2 = Float(n - manualMenu().imageX);
            int fptosi2 = fptosi(f2 / 4.0f);
            manualMenu().imageX += fptosi2;
            if (game_dpfle(litodp(abs(fptosi(f2))), 0x4008000000000000))
                manualMenu().imageX = n;
            int imageX = manualMenu().imageX;
            int i = 0;
            while (turn(i < nowManualPartTgaNum))
            {
                if (i == 3)
                    MenuTextureReload(manualMenu().textureBlock2);
                menuClipV->v = 0;
                menuClipY->y = imageX;
                if (imageX >= 641)
                    break;
                menuClipHeight->height = 640;
                MenuTextureClip(menuClipY, menuClipV, menuClipHeight, 0, 640);
                if (menuClipHeight->height >= 641)
                    menuClipHeight->height = 640;
                if (menuClipHeight->height < 0)
                    menuClipHeight->height = 0;
                int height = menuClipHeight->height;
                *intRect = {menuClipY->y, 0, height, 448};
                *intRect2 = {menuClipV->v, 0, height, 448};
                int textures = Element(ManualTextures, textures, (ManualMenuTex + i * 4).address).address;
                if (textures)
                    set2DSprite6(GetVif1Packet(), textures, intRect, intRect2, 100, 100, 100, 128);
                else
                {
                    int i2 = i - 1;
                    do
                    {
                        if (Element(ManualTextures, textures, (ManualMenuTex + i2 * 4).address))
                            break;
                        loopTurned();
                        i2--;
                    } while (i2 > 0);
                    if (i2 >= 0)
                        set2DSprite6(GetVif1Packet(), textures, intRect, intRect2, 80, 80, 80, 128);
                }
                i++;
                imageX += 640;
            }
            MenuTextureReload(manualMenu().textureBlock0);
            DrawPrevNextCursor();
        }
        if (!manualMenu().loaded)
            return;
        if (manualMenu().step == 1)
            return;
        DrawManualMsg();
    }
}
