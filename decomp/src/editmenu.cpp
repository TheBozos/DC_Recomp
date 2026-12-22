// The town's menu (EditMenuSelect): the cursor (a byte at 0x1D9EF58) moved by up and down within the menu's count
// (GetEditMenuMax), a sound when it moves; cancel closes (mode 15); OK takes the entry's mode (9..14 from 0x293D20) and
// opens it through a jump table (0x29E480): Atla's (InitMenuAtora1 at the map's Atla area, which it prints, and
// InitMenuAtoraSelect), 4, the editor (its parts info, three words and four halves cleared), the save, the option and
// the manual. AnalyzeBackDraw draws the analysis screen's moving background: 13 x 5 tiles of 54 sliding with a frame
// (0..269) divided by 5. EditMenuInit sets the menu up and EditMenuDraw draws it (its modes through a jump table, the
// help window sliding in). ToAnalyzeEditDraw slides into the analysis screen, AnalyzeEdit leaves it. EditMenuStart
// opens the menu (its textures loaded once the background is read), EditMenuToExit closes it and EditMenuExit drops its
// textures; AtoraSelectDraw draws Atla's select; AnalyzeEditDraw draws the analysis screen. That frame (a half), the
// menu buffer and rect, the help window's slide, message lines, remake flag and shown flag, the frame image's alpha,
// the analysis step and the analysis panels' texture left guest RAM for the native world (world.h: analyzeBackFrame,
// editMenu...); the menu's other words stay (other routines read them).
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

    // int EditMenuSelect(): 0. s0 the menu's count, then the menu buffer (the menus' last argument); s1 the cursor
    // before.
    DC_FUNCTION(0x2119b0, "EditMenuSelect__Fv", int, EditMenuSelect, ())
    {
        Frame<0x60> frame;
        World &w = world();
        int editMenuMax = GetEditMenuMax();
        int row = w.edCur.row;
        if (CGamePad_Down(GamePad, 36864))
        {
            w.edCur.row--;
            if (w.edCur.row < 0)
                w.edCur.row = editMenuMax - 1;
        }
        if (CGamePad_Down(GamePad, 24576))
        {
            w.edCur.row++;
            if (int(uint32_t(w.edCur.row) - 1) >= editMenuMax - 1)
                w.edCur.row = 0;
        }
        if (row != w.edCur.row)
            ComMenuSePlay(0);
        if (CGamePad_Down(GamePad, 32))
        {
            ComMenuSePlay(2);
            w.editMenuMode = 15;
            w.editMenuSub = 0;
            return 0;
        }
        if (!CGamePad_Down(GamePad, 64))
            return 0;
        uint64_t n = *Pointer<uint64_t>(0x293d30);
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x293d20);
        *Pointer<uint64_t>(frame + 0x30 + 16) = n;
        w.editMenuMode = *Pointer<uint32_t>((w.edCur.row << 2) + (frame + 0) + 48);
        ComMenuSePlay(1);
        w.editMenuSub = 0;
        commonMenuMes2().mesId = -1;
        int editMenuBuffer = w.editMenuBuffer;
        int n2 = w.editMenuMode - 9;
        if (uint32_t(n2) >= 6)
            return 0;
        jumpTable();
        switch (n2)
        {
        case 0:
        {
            *Pointer<uint64_t>(frame + 0x48) = *Pointer<uint64_t>(0x2a2138);
            *Pointer<uint32_t>(frame + 0x48) = w.editMenuGroup;
            *Pointer<uint32_t>(frame + 0x4c) = w.editMenuRect[0];
            int nowMapTransAtraMap = GetNowMapTransAtraMap(w.mapNo);
            if (nowMapTransAtraMap < 0)
                nowMapTransAtraMap = 0;
            else if (nowMapTransAtraMap >= 5)
                nowMapTransAtraMap = 0;
            printf(int(0x29e460 /* "now atra load area = %d\n" */), nowMapTransAtraMap);
            InitMenuAtora1(2, w.edNowMap, frame + 0x48, editMenuBuffer);
            InitMenuAtoraSelect(w.edNowMap);
            w.editMenuShown = 1;
            w.editMenuShownTime = 0.0f;
            w.editMenuMesRemake = 1;
            return 0;
        }
        case 1:
            w.editMenuMode = 4;
            return 0;
        case 2:
        {
            w.edPartsInfo = g_EditPartsInfo;
            int edPartsInfo = w.edPartsInfo.address;
            if (!edPartsInfo)
                CEditPartsInfo_Load(edPartsInfo, 0, w.saveDataPtr, 1);
            w.editMenuSub = 1;
            for (int i = 0; turn(i < 3); i++)
                AnalyzeFill[i] = 0;
            w.editMenuAnalyzeSpeed = 0;
            w.analyzeBackFrame = 0;
            w.editMenuAnalyzeStep = 0;
            w.editMenuReturned = 0;
            return 0;
        }
        case 3:
            w.editMenuReturned = 0;
            w.editMenuShown = 1;
            w.editMenuMesRemake = 1;
            InitMenuSave(1, w.editMenuRect[0], editMenuBuffer);
            return 0;
        case 4:
            w.editMenuMesRemake = 1;
            w.editMenuShown = 1;
            InitMenuOption(1, w.editMenuRect[0], editMenuBuffer);
            return 0;
        default:
        {
            w.editMenuReturned = 0;
            w.editMenuShown = 1;
            Float f2 = asFloat(*Pointer<uint32_t>(0x293d40));
            *Pointer<uint64_t>(frame + 0x50) = *Pointer<uint64_t>(0x293d38);
            *Pointer<uint32_t>(frame + 0x50 + 8) = f2.bits;
            *Pointer<uint32_t>(frame + 0x50) = w.editMenuRect[1];
            *Pointer<uint32_t>(frame + 0x54) = w.editMenuRect[0];
            *Pointer<uint32_t>(frame + 0x58) = w.editMenuRect[2];
            InitMenuManual(frame + 0x50, editMenuBuffer);
            return 0;
        }
        }
    }

    // void AnalyzeBackDraw(int a, int alpha): the frame on (0..269); 13 columns from frame / 5 - 54, 54 apart, of 5
    // tiles from 60 down, 54 apart, each clipped to rows 80..284: DrawMenu2DSprite of the menu's texture (gp -
    // 0x69C8) at alpha's grey, a last.
    DC_FUNCTION(0x212110, "AnalyzeBackDraw__Fii", void, AnalyzeBackDraw, (int a2, int alpha))
    {
        Frame<0x90> frame;
        World &w = world();
        w.analyzeBackFrame++;
        if (w.analyzeBackFrame >= 270)
            w.analyzeBackFrame = 0;
        int i = w.analyzeBackFrame / 5 - 54;
        int i2 = 60;
        int i3 = 0;
        while (turn(i3 < 13))
        {
            int i4 = 0;
            while (turn(i4 < 5))
            {
                int n = 54;
                int n2 = 0;
                if (i2 < 80)
                    n2 = 80 - i2;
                if (i2 + 54 >= 285)
                    n = 284 - i2;
                *Pointer<uint32_t>(frame + 0x80) = 54;
                *Pointer<uint32_t>(frame + 0x84) = n2;
                *Pointer<uint32_t>(frame + 0x88) = 54;
                int n3 = n - n2;
                *Pointer<uint32_t>(frame + 0x8c) = n3;
                *Pointer<uint32_t>(frame + 0x70) = i;
                *Pointer<uint32_t>(frame + 0x74) = i2 + n2;
                *Pointer<uint32_t>(frame + 0x78) = 54;
                *Pointer<uint32_t>(frame + 0x7c) = n3;
                int n4 = alpha & 255;
                DrawMenu2DSprite2(w.editMenuAnalyzeBar, frame + 0x70, frame + 0x80, n4, n4, n4, a2);
                i4++;
                i2 += 54;
            }
            i3++;
            i += 54;
            i2 = 60;
        }
    }

    // void EditMenuInit(int *rect, int atla): the menu's pack (emenu.pak) read in the background into the menu buffer
    // (the CDataAlloc at 0x1D1B3D0's next block; the buffer after it, aligned, world.h: editMenuBuffer), the menu's
    // rectangle kept (world.h: editMenuGroup, editMenuRect), the cursor's texture (stayframe), the pad's menu mode
    // and repeat, the help window's words (its message window to make, 0x15 lines, its slide 0: world.h:
    // editMenuMesRemake, editMenuMesLines, editMenuHelpSlide), the item volumes checked. From Atla's (atla):
    // straight into its select (mode 3); else the menu (mode 1) with its entries' places (0x293CA0's x, 74 + 40 i).
    DC_FUNCTION(0x210ab0, "EditMenuInit__FPii", void, EditMenuInit, (int rect, int atla))
    {
        Frame<0x60> frame;
        World &w = world();
        StartReadBG();
        int n = edMenuBuffer().base + (edMenuBuffer().used << 4);
        w.editMenuBuffer = n + ((LoadFileBGMenuData(0x29e2f8 /* "emenu.pak" */, n) >> 4) << 4) + 16;
        w.editMenuBuffer = MenuCalcBufAlignment(w.editMenuBuffer);
        w.editMenuHelpShown = 0;
        w.editMenuGroup = *Pointer<uint32_t>(rect);
        for (uint32_t n2 = 0; n2 < 3; n2++)
            w.editMenuRect[n2] = *Pointer<uint32_t>(rect + 4 + 4 * n2);
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29e308 /* "stayframe" */, -1);
        CGamePad_MenuModeOn(GamePad, 120);
        CGamePad_SetAutoRepeat(GamePad, 61440, 30, 9);
        commonMenuMes2().mesId = -1;
        commonMenuMes3().mesId = -1;
        w.editMenuReturned = 1;
        w.editMenuMesRemake = 1;
        w.editMenuMesLines = 21;
        w.editMenuHelpSlide = 0;
        w.editMenuSub = 0;
        w.cursorVibeCnt = 0;
        w.editMenuShown = 0;
        w.editMenuShownTime = 0.0f;
        CMenuItemStep_CheckItemVolume(ItemVolumeStep);
        if (atla)
        {
            w.editMenuHelpShown = 1;
            w.editMenuFrameAlpha = 64;
            menuIconPos().places[0].x = 80.0f;
            menuIconPos().places[0].y = 52.0f;
            *Pointer<uint64_t>(frame + 0x48) = *Pointer<uint64_t>(0x2a2118);
            *Pointer<uint32_t>(frame + 0x48) = w.editMenuGroup;
            *Pointer<uint32_t>(frame + 0x4c) = w.editMenuRect[0];
            InitMenuAtora1(2, w.edNowMap, frame + 0x48, w.editMenuBuffer);
            InitMenuAtoraSelect(w.edNowMap);
            w.editMenuMode = 3;
            commonMenuMes2().alpha = 128;
            commonMenuMes3().alpha = 128;
            return;
        }
        commonMenuMes2().alpha = 0;
        commonMenuMes3().alpha = 0;
        w.edCur.row = 0;
        w.editMenuMode = 1;
        w.editMenuFrameAlpha = 128;
        WindowPos[1] = Float(325).bits;
        GetMainMenuRightHelpWinLangOffset(WindowPos, WindowPos + 1, EditMenuWinW, EditMenuWinH);
        w.edCur.x = 48.0f;
        w.edCur.y = 76.0f;
        Float f2 = asFloat(*Pointer<uint32_t>(0x293ca8));
        *Pointer<uint64_t>(frame + 0x50) = *Pointer<uint64_t>(0x293ca0);
        *Pointer<uint32_t>(frame + 0x50 + 8) = f2.bits;
        for (int i = 0; turn(i < GetEditMenuMax()); i++)
        {
            g_MenuIconPos->places[i].x = Float(*Pointer<int16_t>(i * 2 + (frame + 0) + 80));
            g_MenuIconPos->places[i].y = Float(i * 40 + 74);
        }
    }

    // void EditMenuDraw(): the menu's frame (its texture reloaded, bilinear off, FrameImageDraw at gp - 0x69A8's
    // alpha), the mode's draw through a jump table (0x29E380, 22 modes), a frame counter (gp - 0x6908), the help
    // message's place (the language's offsets), and with the help shown (gp - 0x69C4): its slide (world.h:
    // editMenuHelpSlide) in to 128 by 8, or out to 0 when closing (mode 15), the window drawn, its message window
    // made when asked (world.h: editMenuMesRemake, editMenuMesLines) and stepped; bilinear back on.
    DC_FUNCTION(0x210fb0, "EditMenuDraw__Fv", void, EditMenuDraw, ())
    {
        Frame<0x30> frame;
        World &w = world();
        MenuTextureReload(w.editMenuGroup);
        setbilinear(0);
        FrameImageDraw(w.editMenuFrameAlpha, 128);
        int editMenuMode = w.editMenuMode;
        if (uint32_t(editMenuMode) < 22)
        {
            uint32_t n = *Pointer<uint32_t>(editMenuMode * 4 + 0x29e380);
            jumpTable();
            if (n != 0x2110b8)
            {
                if (n == 0x211010)
                    EditMenuStart();
                else if (n == 0x211020)
                    EditMenuSelectDraw();
                else if (n == 0x211030)
                    ToAnalyzeEditDraw();
                else if (n == 0x211040)
                    AtoraMoveDraw();
                else if (n == 0x211050)
                    AnalyzeEditDraw();
                else if (n == 0x211060)
                    FromAnalyzeEditDraw();
                else if (n == 0x211070)
                    AtoraSelectDraw();
                else if (n == 0x211080)
                    EditSaveDraw();
                else if (n == 0x211090)
                    OptionDraw();
                else if (n == 0x2110a0)
                    EdMenuManualDraw();
                else
                {
                    if (n != 0x2110b0)
                    {
                        callAt<void>(n, editMenuMode);
                        return;
                    }
                    EditMenuToExitDraw();
                }
            }
        }
        w.cursorVibeCnt++;
        if (w.cursorVibeCnt >= 0x405f7e00)
            w.cursorVibeCnt = 0;
        MenuTextureReload(commonMenuMes2().fontTexture);
        GetMainMenuRightHelpMsgLangOffset(frame + 0x28, frame + 0x2c);
        GetMainMenuRightHelpWinLangOffset(WindowPos, WindowPos + 1, EditMenuWinW, EditMenuWinH);
        commonMenuMes2().x = fptosi(asFloat(*WindowPos) + Float(int(*Pointer<uint32_t>(frame + 0x28))));
        commonMenuMes2().y = fptosi(asFloat(WindowPos[1]) + Float(int(*Pointer<uint32_t>(frame + 0x2c))));
        if (w.editMenuHelpShown)
        {
            if (w.editMenuMode == 15)
            {
                w.editMenuHelpSlide -= 8;
                if (w.editMenuHelpSlide < 0)
                    w.editMenuHelpSlide = 0;
                commonMenuMes2().alpha = w.editMenuHelpSlide;
            }
            else
            {
                w.editMenuHelpSlide += 8;
                if (w.editMenuHelpSlide >= 129)
                    w.editMenuHelpSlide = 128;
                commonMenuMes2().alpha += 8;
                if (commonMenuMes2().alpha >= 129)
                    commonMenuMes2().alpha = 128;
            }
            if (GetDrawHelpWindow(w.editMenuReturned))
            {
                int fptosi2 = fptosi(asFloat(*WindowPos));
                int fptosi3 = fptosi(asFloat(WindowPos[1]));
                MenuHelpWinDraw(fptosi2, fptosi3, asFloat(*EditMenuWinW), asFloat(*EditMenuWinH), w.editMenuHelpSlide);
                if (w.editMenuMesRemake)
                    w.editMenuMesRemake = ClsMes_MakeMesWin(CommonMenuMes2, w.editMenuMesLines);
                ClsMes_Step(CommonMenuMes2);
                ClsMes_DrawMesWin(CommonMenuMes2);
            }
        }
        setbilinear(1);
    }

    // void ToAnalyzeEditDraw(): the slide into the analysis screen, by the sub-step (gp - 0x69A4, a frame): the
    // menu's three panels, the frame image faded out from the right (640 less 16 a frame, by 80), the moving icon,
    // the analysis background (its alpha 4 a frame to 128, its second 16 + a frame to 64), the bar (its width 20 a
    // frame to 640; past 560 AnalyzeBarDraw, whose 1 ends the slide) and its 54-wide tiles to that width; then
    // the icon moved. At the end the analysis mode (5), its step 0 (world.h: editMenuAnalyzeStep).
    DC_FUNCTION(0x2129c0, "ToAnalyzeEditDraw__Fv", void, ToAnalyzeEditDraw, ())
    {
        Frame<0xa0> frame;
        World &w = world();
        MenuTextureReload(w.editMenuGroup);
        for (int i = 0; turn(i < 3); i++)
        {
            *Pointer<uint32_t>(frame + 0x50) = 128;
            *Pointer<uint32_t>(frame + 0x54) = i * 80;
            *Pointer<uint32_t>(frame + 0x58) = 126;
            *Pointer<uint32_t>(frame + 0x5c) = 80;
            *Pointer<uint32_t>(frame + 0x40) = i * 181 + 86;
            *Pointer<uint32_t>(frame + 0x44) = 310;
            *Pointer<uint32_t>(frame + 0x48) = 126;
            *Pointer<uint32_t>(frame + 0x4c) = 80;
            DrawMenu2DSprite(w.editMenuAnalyzePanel, frame + 0x40, frame + 0x50, 128);
        }
        Float f2 = Float(int(640 - (w.editMenuSub << 4)));
        int fptosi2 = fptosi(80.0f + f2);
        if (f2 < 0.0f)
            f2 = 0.0f;
        int fptosi3 = fptosi(Float(fptosi2) - f2);
        if (fptosi3 < 0)
            fptosi3 = 0;
        FadeTexX(fptosi(f2), fptosi3, 640, 0, 0x29e498 /* "frame_image" */, 0);
        DrawMoveMenuIcon();
        int editMenuSub = w.editMenuSub;
        int n = editMenuSub << 2;
        if (n >= 129)
            n = 128;
        int n2 = editMenuSub + 16;
        if (n2 >= 65)
            n2 = 64;
        AnalyzeBackDraw(n, n2);
        int analyzeBarDraw = 0;
        int editMenuSub2 = w.editMenuSub;
        Float f3 = Float(editMenuSub2 * 20);
        if (640.0f < f3)
            f3 = 640.0f;
        if (560.0f < f3)
            analyzeBarDraw = AnalyzeBarDraw();
        if (640.0f < f3)
            f3 = 640.0f;
        *Pointer<uint32_t>(frame + 0x70) = 0;
        *Pointer<uint32_t>(frame + 0x74) = 54;
        *Pointer<uint32_t>(frame + 0x78) = 32;
        *Pointer<uint32_t>(frame + 0x7c) = 24;
        *Pointer<uint32_t>(frame + 0x60) = 0;
        *Pointer<uint32_t>(frame + 0x64) = 284;
        *Pointer<uint32_t>(frame + 0x68) = fptosi(f3);
        *Pointer<uint32_t>(frame + 0x6c) = 24;
        DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0x60, frame + 0x70, 128);
        for (int i = 117; turn(Float(i) < f3); i += 181)
        {
            int fptosi4 = fptosi(f3 - Float(i));
            if (fptosi4 >= 61)
                fptosi4 = 60;
            *Pointer<uint32_t>(frame + 0x90) = 32;
            *Pointer<uint32_t>(frame + 0x94) = 54;
            *Pointer<uint32_t>(frame + 0x98) = 54;
            *Pointer<uint32_t>(frame + 0x9c) = 15;
            *Pointer<uint32_t>(frame + 0x80) = i;
            *Pointer<uint32_t>(frame + 0x84) = 284;
            *Pointer<uint32_t>(frame + 0x88) = fptosi4;
            *Pointer<uint32_t>(frame + 0x8c) = 15;
            DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0x80, frame + 0x90, 128);
        }
        CalMoveFromMenuIcon();
        w.editMenuSub++;
        if (analyzeBarDraw != 1)
            return;
        w.editMenuSub = 0;
        w.editMenuAnalyzeStep = 0;
        w.editMenuMode = 5;
    }

    // int AnalyzeEdit(): 0. On button 0x60 the cancel sound, the analysis left (mode 18, its step 2: world.h:
    // editMenuAnalyzeStep).
    DC_FUNCTION(0x212f20, "AnalyzeEdit__Fv", int, AnalyzeEdit, ())
    {
        World &w = world();
        if (!CGamePad_Down(GamePad, 96))
            return 0;
        ComMenuSePlay(2);
        w.editMenuMode = 18;
        w.editMenuAnalyzeStep = 2;
        return 0;
    }

    // void AnalyzeEditDraw(): the analysis screen: the menu's icon 2, the moving background, the three panels
    // ("analyzeB", world.h: editMenuAnalyzePanel), the bars, the bar strip's head ("anabar") and its tiles, each
    // drawn while the value at 0x1D9EF60 (one per tile) is above zero.
    DC_FUNCTION(0x212d60, "AnalyzeEditDraw__Fv", void, AnalyzeEditDraw, ())
    {
        Frame<0x90> frame;
        World &w = world();
        DrawMenuIcon(2);
        AnalyzeBackDraw(128, 64);
        for (int i = 0; turn(i < 3); i++)
        {
            *Pointer<uint32_t>(frame + 0x40) = 128;
            *Pointer<uint32_t>(frame + 0x44) = i * 80;
            *Pointer<uint32_t>(frame + 0x48) = 126;
            *Pointer<uint32_t>(frame + 0x4c) = 80;
            *Pointer<uint32_t>(frame + 0x30) = i * 181 + 86;
            *Pointer<uint32_t>(frame + 0x34) = 310;
            *Pointer<uint32_t>(frame + 0x38) = 126;
            *Pointer<uint32_t>(frame + 0x3c) = 80;
            DrawMenu2DSprite(w.editMenuAnalyzePanel, frame + 0x30, frame + 0x40, 128);
        }
        AnalyzeBarDraw();
        *Pointer<uint32_t>(frame + 0x60) = 0;
        *Pointer<uint32_t>(frame + 0x64) = 54;
        *Pointer<uint32_t>(frame + 0x68) = 32;
        *Pointer<uint32_t>(frame + 0x6c) = 24;
        *Pointer<uint32_t>(frame + 0x50) = 0;
        *Pointer<uint32_t>(frame + 0x54) = 284;
        *Pointer<uint32_t>(frame + 0x58) = 640;
        *Pointer<uint32_t>(frame + 0x5c) = 24;
        DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0x50, frame + 0x60, 128);
        int i = 117;
        int i2 = 0;
        while (turn(i < 640))
        {
            int n = 640 - i;
            if (n >= 61)
                n = 60;
            if (asFloat(AnalyzeFill[i2]) > 0.0f)
            {
                *Pointer<uint32_t>(frame + 0x80) = 32;
                *Pointer<uint32_t>(frame + 0x84) = 54;
                *Pointer<uint32_t>(frame + 0x88) = 54;
                *Pointer<uint32_t>(frame + 0x8c) = 15;
                *Pointer<uint32_t>(frame + 0x70) = i;
                *Pointer<uint32_t>(frame + 0x74) = 284;
                *Pointer<uint32_t>(frame + 0x78) = n;
                *Pointer<uint32_t>(frame + 0x7c) = 15;
                DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0x70, frame + 0x80, 128);
            }
            i2++;
            i += 181;
        }
    }

    // void EditMenuExit(): the menu's textures dropped (its rect, from 0x293CB0's info), the texture list cleaned,
    // the pad's repeat and menu mode off.
    DC_FUNCTION(0x210da0, "EditMenuExit__Fv", void, EditMenuExit, ())
    {
        Frame<0x30> frame;
        World &w = world();
        Float f2 = asFloat(*Pointer<uint32_t>(0x293cc0));
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(0x293cb0);
        *Pointer<uint32_t>(frame + 0x20) = f2.bits;
        *Pointer<uint32_t>(frame + 0x10) = w.editMenuGroup;
        for (uint32_t n = 0; n < 3; n++)
            *Pointer<uint32_t>(frame + 0x14 + 4 * n) = w.editMenuRect[n];
        MenuTextureDelete(frame + 0x10);
        CTextureManager_CleanUpTextureList(TexManager);
        CGamePad_AutoRepeatOff(GamePad);
        CGamePad_MenuModeOff(GamePad);
    }

    // int EditMenuStart(): 0. The menu opening: its entries' x slide a quarter of the way to their places each frame
    // (the 5- or 6-entry tables at gp - 0x76C8 and gp - 0x76D0, else gp - 0x76C0), the frame image's alpha (world.h:
    // editMenuFrameAlpha) down by 4 to 64, the entries' icons drawn (the cursor's 8 left and 2 up, lit), the
    // help's alpha 7 a frame. Once the background is read (and the help not yet shown, world.h: editMenuHelpShown):
    // the menu's textures loaded (0x293CD0's info, the pack's editmenu.img), its five textures (analyzeB, anabar,
    // perbrd, vilname, viltag), Atla's messages and the menu's messages set; the help shown. After 17 frames with
    // the help shown, the select (mode 2) with the cursor at 0.
    DC_FUNCTION(0x2112c0, "EditMenuStart__Fv", int, EditMenuStart, ())
    {
        Frame<0xe0> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x80);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x8c);
        World &w = world();
        int n = int16_t(*Pointer<uint16_t>(0x2a2124));
        *Pointer<uint32_t>(frame + 0xc8) = *Pointer<uint32_t>(0x2a2120);
        *Pointer<uint16_t>(frame + 0xc8 + 4) = n;
        int n2 = *Pointer<uint8_t>(0x2a212c /* "p" */);
        *Pointer<uint32_t>(frame + 0xd0) = *Pointer<uint32_t>(2761000);
        *Pointer<uint8_t>(frame + 0xd0 + 4) = n2;
        int editMenuMax = GetEditMenuMax();
        int n3 = int16_t(*Pointer<uint16_t>(0x2a2134));
        *Pointer<uint32_t>(frame + 0xd8) = *Pointer<uint32_t>(0x2a2130);
        *Pointer<uint16_t>(frame + 0xd8 + 4) = n3;
        if (editMenuMax == 5)
        {
            for (int i = 0; turn(i < editMenuMax); i++)
                *Pointer<uint8_t>(i + (frame + 0) + 216) = *Pointer<uint8_t>(i + (frame + 0) + 208);
        }
        if (editMenuMax == 6)
        {
            for (int i = 0; turn(i < editMenuMax); i++)
                *Pointer<uint8_t>(i + (frame + 0) + 216) = *Pointer<uint8_t>(i + (frame + 0) + 200);
        }
        for (int i = 0; turn(i < editMenuMax); i++)
        {
            Float x4 = g_MenuIconPos->places[i].x;
            g_MenuIconPos->places[i].x = x4 + (Float(*Pointer<uint8_t>(i + (frame + 0) + 216)) - x4) / 4.0f;
        }
        int editMenuFrameAlpha = w.editMenuFrameAlpha;
        if (editMenuFrameAlpha >= 65)
            w.editMenuFrameAlpha = editMenuFrameAlpha - 4;
        int editMenuSub = w.editMenuSub;
        int n4 = editMenuSub * 7;
        if (n4 >= 129)
            n4 = 128;
        for (int i = 0; turn(i < GetEditMenuMax()); i++)
        {
            int n5 = 0;
            int n6 = 0;
            int n7 = int8_t(EditMenuIconID[i]);
            GetMenuIconInfo(n7);
            int n8 = 0;
            if (i == w.edCur.row)
            {
                n6 = 8;
                n5 = 2;
                n4 = 128;
                n8 = 1;
            }
            int fptosi2 = fptosi(g_MenuIconPos->places[i].x - Float(n6));
            DrawMainMenuIcon(fptosi2, fptosi(g_MenuIconPos->places[i].y - Float(n5)), n7, n8, 128, n4);
        }
        if (!ReadBGSync() && !w.editMenuHelpShown)
        {
            int i = 0x293cd0;
            int i2 = textureFileEntry.address;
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
            int editMenuGroup = w.editMenuGroup;
            textureFileEntry->slot = editMenuGroup;
            textureFileEntry2->slot = editMenuGroup;
            Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
            textureFileEntry2->name = GetPackFile2(readBGFile->data, 0x29e400 /* "editmenu.img" */, 0);
            Float f2 = asFloat(*Pointer<uint32_t>(0x293d10));
            *Pointer<Quad>(frame + 0xb0) = *Pointer<Quad>(0x293d00);
            *Pointer<uint32_t>(frame + 0xc0) = f2.bits;
            *Pointer<uint32_t>(frame + 0xb0) = w.editMenuGroup;
            for (uint32_t n5 = 0; n5 < 3; n5++)
                *Pointer<uint32_t>(frame + 0xb4 + 4 * n5) = w.editMenuRect[n5];
            MenuTextureDelete(frame + 0xb0);
            CTextureManager_CleanUpTextureList(TexManager);
            CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
            w.editMenuAnalyzePanel = CTextureManager_GetTexture2(TexManager, 0x29e410 /* "analyzeB" */, w.editMenuGroup);
            w.editMenuAnalyzeBar = CTextureManager_GetTexture2(TexManager, 0x29e420 /* "anabar" */, w.editMenuGroup);
            w.perBrdTexture = Pointer<CTexture>(CTextureManager_GetTexture2(TexManager, 0x29e428 /* "perbrd" */, w.editMenuGroup));
            w.atoraVilName = CTextureManager_GetTexture2(TexManager, 0x29e430 /* "vilname" */, -1);
            w.atoraVilTag = CTextureManager_GetTexture2(TexManager, 0x29e438 /* "viltag" */, -1);
            w.atoraMesFile = GetPackFile2(readBGFile->data, 0x29e440 /* "atrames.bin" */, 0);
            InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29e450 /* "allmenu.mes" */, 0));
            w.editMenuHelpShown = 1;
        }
        w.editMenuSub++;
        if (int(w.editMenuSub) < 17)
            return 0;
        if (!w.editMenuHelpShown)
            return 0;
        w.editMenuMode = 2;
        w.edCur.row = 0;
        w.editMenuSub = 0;
        return 0;
    }

    // int EditMenuToExit(): the menu closing: the frame image's alpha (world.h: editMenuFrameAlpha) up by 3 to 128,
    // two message alphas down by 9 to 0, the entries' x a quarter of the way to -220 each frame; after 22 frames the
    // two map words at 0x1D19BD0 set to -1, the menu left (EditMenuExit) and 1 returned, else 0.
    DC_FUNCTION(0x211d60, "EditMenuToExit__Fv", int, EditMenuToExit, ())
    {
        World &w = world();
        w.editMenuFrameAlpha += 3;
        if (w.editMenuFrameAlpha >= 129)
            w.editMenuFrameAlpha = 128;
        CommonMenuMes2->alpha -= 9;
        if (CommonMenuMes2->alpha < 0)
            CommonMenuMes2->alpha = 0;
        CommonMenuMes3->alpha -= 9;
        if (CommonMenuMes3->alpha < 0)
            CommonMenuMes3->alpha = 0;
        for (int i = 0; turn(i < GetEditMenuMax()); i++)
        {
            Float x4 = g_MenuIconPos->places[i].x;
            g_MenuIconPos->places[i].x = x4 + (-220.0f - x4) / 4.0f;
        }
        w.editMenuSub++;
        if (int(w.editMenuSub) < 22)
            return 0;
        w.editMenuSub = 0;
        w.editMenuStatus.mode = -1;
        w.editMenuStatus.part = -1;
        EditMenuExit();
        return 1;
    }

    // void AtoraSelectDraw(): with the background read, the help shown (world.h: editMenuHelpShown); Atla's select
    // drawn, and the moving icon while shown (gp - 0x6988 1 or 2) or without Atla's event.
    DC_FUNCTION(0x211eb0, "AtoraSelectDraw__Fv", void, AtoraSelectDraw, ())
    {
        World &w = world();
        if (!w.editMenuHelpShown && !ReadBGSync())
            w.editMenuHelpShown = 1;
        DrawMenuAtoraSelect();
        int editMenuShown = w.editMenuShown;
        if (editMenuShown == 2 || editMenuShown == 1)
        {
            DrawMoveMenuIcon();
            return;
        }
        if (GetMenuAtraEventFlag())
            return;
        DrawMoveMenuIcon();
    }

    // void DrawMoveMenuIcon(): the menu's icons (GetEditMenuMax of them) as they move: each one's alpha by the mode
    // (128 in mode 2; 128 - 8 x the sub-step in modes 9..15; 8 x it in 16..21; else as left, within 0..128), its icon
    // (the byte at gp - 0x76F8 + i) prepared, the cursor's one raised (6 left, 2 up, full alpha, lit) and drawn at
    // its place (0x1D9EF20 + 8 i).
    DC_FUNCTION(0x2104f0, "DrawMoveMenuIcon__Fv", void, DrawMoveMenuIcon, ())
    {
        World &w = world();
        int editMenuMax = GetEditMenuMax();
        int n = 0;
        for (int i = 0; turn(i < editMenuMax); i++)
        {
            int editMenuMode = w.editMenuMode;
            if (editMenuMode == 2)
                n = 128;
            if (editMenuMode >= 9 && editMenuMode < 16)
                n = 128 - (w.editMenuSub << 3);
            if (editMenuMode >= 16 && editMenuMode < 22)
                n = w.editMenuSub << 3;
            if (n < 0)
                n = 0;
            if (n >= 129)
                n = 128;
            int n2 = *(EditMenuIconID + i).as<int8_t>();
            GetMenuIconInfo(n2);
            int n3 = 0;
            int n4 = 0;
            int n5 = 0;
            if (i == w.edCur.row)
            {
                n4 = 6;
                n3 = 2;
                n = 128;
                n5 = 1;
            }
            int fptosi2 = fptosi(g_MenuIconPos->places[i].x - Float(n4));
            DrawMainMenuIcon(fptosi2, fptosi(g_MenuIconPos->places[i].y - Float(n3)), n2, n5, 128, n);
        }
    }

    // int AtoraSelect(): Atla's select. While the icons move (world.h: editMenuShown 1 away, 2 back) it waits for them
    // (away: mode 3; back: mode 2, the cursor on the first entry and its place set); else its keys: 100 goes back
    // (mode 16, the icons moving back), 10 and 110 end it (1). The move's time and sub-step count while they move.
    DC_FUNCTION(0x211f40, "AtoraSelect__Fv", int, AtoraSelect, ())
    {
        World &w = world();
        int n = 0;
        int editMenuShown = w.editMenuShown;
        if (editMenuShown == 2)
        {
            if (CalMoveToMenuIcon())
            {
                w.editMenuMode = 2;
                w.edCur.row = 0;
                w.edCur.x = Float((w.edCur.row << 4) + 48);
                int row = w.edCur.row;
                w.edCur.y = Float(row * 40 + 76);
            }
        }
        else if (editMenuShown == 1)
        {
            if (CalMoveFromMenuIcon())
            {
                w.editMenuMode = 3;
                w.editMenuShown = 0;
                w.editMenuShownTime = 0.0f;
            }
        }
        else
        {
            int menuAtoraSelectKey = MenuAtoraSelectKey();
            if (menuAtoraSelectKey)
            {
                if (menuAtoraSelectKey == 100)
                {
                    w.editMenuMode = 16;
                    w.editMenuShown = 2;
                    w.editMenuShownTime = 0.0f;
                }
                else if (menuAtoraSelectKey == 10 || menuAtoraSelectKey == 110)
                    n = 1;
            }
        }
        if (w.editMenuShown)
        {
            w.editMenuShownTime += 1.0f;
            w.editMenuSub++;
            return n;
        }
        w.editMenuShownTime = 0.0f;
        w.editMenuSub = 0;
        return n;
    }

    // void ToAnalyzeEdit(): on any button the analysis screen's bars start (gp - 0x6990 2) and the slide steps 4.
    DC_FUNCTION(0x212d10, "ToAnalyzeEdit__Fv", void, ToAnalyzeEdit, ())
    {
        World &w = world();
        if (!CGamePad_AllOn(GamePad))
            return;
        w.editMenuAnalyzeSpeed = 2;
        w.editMenuSub += 4;
    }

    // void FromAnalyzeEditDraw(): the icons moving, the background sliding out (128 - 10 x the sub-step, at least 0).
    DC_FUNCTION(0x212f80, "FromAnalyzeEditDraw__Fv", void, FromAnalyzeEditDraw, ())
    {
        DrawMoveMenuIcon();
        int editMenuSub = world().editMenuSub;
        int n = 128 - editMenuSub * 10;
        if (n < 0)
            n = 0;
        AnalyzeBackDraw(n, 64);
    }

    // void FromAnalyzeEdit(): the icons moved back; after 16 sub-steps the menu again (mode 2, world.h:
    // editMenuReturned 1), the cursor on the third entry and its place set.
    DC_FUNCTION(0x212fd0, "FromAnalyzeEdit__Fv", void, FromAnalyzeEdit, ())
    {
        World &w = world();
        CalMoveToMenuIcon();
        w.editMenuSub++;
        if (int(w.editMenuSub) < 16)
            return;
        w.editMenuSub = 0;
        w.editMenuReturned = 1;
        w.edCur.row = 2;
        w.edCur.x = Float((w.edCur.row << 4) + 48);
        int row = w.edCur.row;
        w.edCur.y = Float(row * 40 + 76);
        w.editMenuMode = 2;
    }

    // void EditSaveDraw(): the save screen (0x2203D0 of 0x29E498), bilinear off, the icons moving or the save's icon.
    DC_FUNCTION(0x213080, "EditSaveDraw__Fv", void, EditSaveDraw, ())
    {
        DrawMenuSave(0x29e498 /* "frame_image" */);
        setbilinear(0);
        int editMenuShown = world().editMenuShown;
        if (editMenuShown != 2 && editMenuShown != 1)
        {
            DrawMenuIcon(3);
            return;
        }
        DrawMoveMenuIcon();
    }

    // void OptionDraw(): the option screen, bilinear off, the icons moving or the option's icon.
    DC_FUNCTION(0x2131e0, "OptionDraw__Fv", void, OptionDraw, ())
    {
        DrawMenuOption();
        setbilinear(0);
        int editMenuShown = world().editMenuShown;
        if (editMenuShown != 2 && editMenuShown != 1)
        {
            DrawMenuIcon(4);
            return;
        }
        DrawMoveMenuIcon();
    }

    // void EdMenuManualDraw(): the manual, bilinear off, the icons moving or the manual's icon.
    DC_FUNCTION(0x213450, "EdMenuManualDraw__Fv", void, EdMenuManualDraw, ())
    {
        MenuManualDraw();
        setbilinear(0);
        int editMenuShown = world().editMenuShown;
        if (editMenuShown != 2 && editMenuShown != 1)
        {
            DrawMenuIcon(5);
            return;
        }
        DrawMoveMenuIcon();
    }

    // void EditSaveKey(): the save screen's keys. While the icons move: away (world.h: editMenuShown 1) its end the
    // screen's start (shown 0), back (2) s0 its end; their time counts. Then MenuSaveKey and, once its effect faded
    // out, the icons back (2) and, when back, the menu again (mode 2, sub-step 0, world.h: editMenuReturned 1).
    DC_FUNCTION(0x213100, "EditSaveKey__Fv", void, EditSaveKey, ())
    {
        World &w = world();
        int editMenuShown = w.editMenuShown;
        int calMoveToMenuIcon = 0;
        if (editMenuShown == 2)
            calMoveToMenuIcon = CalMoveToMenuIcon();
        else if (editMenuShown == 1)
        {
            calMoveToMenuIcon = CalMoveFromMenuIcon();
            if (calMoveToMenuIcon)
            {
                w.editMenuShown = 0;
                w.editMenuShownTime = 0.0f;
            }
        }
        if (!w.editMenuShown)
            w.editMenuShownTime = 0.0f;
        else
            w.editMenuShownTime += 1.0f;
        MenuSaveKey();
        if (!SaveMenuEffectFadeOut())
            return;
        w.editMenuShown = 2;
        if (!calMoveToMenuIcon)
            return;
        w.editMenuSub = 0;
        w.editMenuMode = 2;
        w.editMenuReturned = 1;
    }

    // void EdOptionSelect(): the option screen's keys, as EditSaveKey's; the menu again only when the option menu's
    // keys (0x21E9B0) also ended.
    DC_FUNCTION(0x213250, "EdOptionSelect__Fv", void, EdOptionSelect, ())
    {
        World &w = world();
        int calMoveToMenuIcon = 0;
        int editMenuShown = w.editMenuShown;
        if (editMenuShown == 2)
            calMoveToMenuIcon = CalMoveToMenuIcon();
        else if (editMenuShown == 1)
        {
            calMoveToMenuIcon = CalMoveFromMenuIcon();
            if (calMoveToMenuIcon)
            {
                w.editMenuShown = 0;
                w.editMenuShownTime = 0.0f;
            }
        }
        if (!w.editMenuShown)
            w.editMenuShownTime = 0.0f;
        else
            w.editMenuShownTime += 1.0f;
        int menuOptionKey = MenuOptionKey();
        if (!OptionMenuFadeOutStart())
            return;
        w.editMenuShown = 2;
        if (!calMoveToMenuIcon)
            return;
        if (!menuOptionKey)
            return;
        w.editMenuSub = 0;
        w.editMenuMode = 2;
        w.editMenuReturned = 1;
    }

    // int EdMenuManualKey(): 0. The manual's keys, as EditSaveKey's; the icons back once the manual's mode is 1, the
    // menu again when also the manual's keys (0x234530) ended.
    DC_FUNCTION(0x213350, "EdMenuManualKey__Fv", int, EdMenuManualKey, ())
    {
        World &w = world();
        int calMoveToMenuIcon = 0;
        int editMenuShown = w.editMenuShown;
        if (editMenuShown == 2)
            calMoveToMenuIcon = CalMoveToMenuIcon();
        else if (editMenuShown == 1)
        {
            calMoveToMenuIcon = CalMoveFromMenuIcon();
            if (calMoveToMenuIcon)
            {
                w.editMenuShown = 0;
                w.editMenuShownTime = 0.0f;
            }
        }
        if (!w.editMenuShown)
            w.editMenuShownTime = 0.0f;
        else
            w.editMenuShownTime += 1.0f;
        int menuManualKey = MenuManualKey();
        if (GetNowManualMenuMode() != 1)
            return 0;
        w.editMenuShown = 2;
        if (!calMoveToMenuIcon)
            return 0;
        if (!menuManualKey)
            return 0;
        w.editMenuSub = 0;
        w.editMenuMode = 2;
        w.editMenuReturned = 1;
        return 0;
    }

    // bool AnalyzeBarDraw(): the analysis screen's three bars. Of the town's 24 parts (CEditPartsInfo::GetPartsInfo)
    // those there count (f20), those complete (f21, CheckComplete) and their six places each (f22, the ones used: r16);
    // with the save's 128 elements set the bars are: what is placed (r18 + r16, per cent of f20 + f22), what is
    // complete (per cent of f20) and the requests (AnalyzeRequestPer), each 144 pixels at 100%. Each bar grows
    // (0x1D9EF60's three floats) by 2 + 2 * the speed-up (2 on a button, world.h: editMenuAnalyzeSpeed) up to its
    // value, one at a time: the next only once this one is near its end (gp - 0x7C94's factor). The bar's body and top
    // (gp - 0x7F30's factor, at most 8), its shine (gp - 0x7F80's), its per cent in digits (GetNumberKeta) and the "%"
    // sign, all from "anabar" (world.h: editMenuAnalyzeBar). True when the third bar reached its value.
    DC_FUNCTION(0x212320, "AnalyzeBarDraw__Fv", int, AnalyzeBarDraw, ())
    {
        Frame<0x160> frame;
        Pointer<AnalyzeBarDrawFrame> analyzeBarDrawFrame(frame + 0x0);
        World &w = world();
        Float f2 = 0.0f;
        Float f3 = 0.0f;
        Float f4 = 0.0f;
        int i = 0;
        int i2 = 0;
        for (int i3 = 0; turn(i3 < 24); i3++)
        {
            Pointer<EditPartRecord> partsInfo(CEditPartsInfo_GetPartsInfo(w.edPartsInfo, i3));
            if (partsInfo && partsInfo->totalCount > 0)
            {
                f2 += 1.0f;
                if (partsInfo->inUse)
                {
                    i2++;
                    if (CEditPartsInfo_CheckComplete(w.edPartsInfo, i3))
                        f3 += 1.0f;
                }
                for (int i4 = 0; turn(i4 < 6); i4++)
                {
                    if (partsInfo->pieces[i4].tipId < 0)
                        break;
                    f4 += 1.0f;
                    if (partsInfo->pieces[i4].got)
                        i++;
                }
            }
        }
        Pointer<SaveElemData> elemData(CSaveData_GetElemData(w.saveDataPtr, w.edNowMap));
        for (int i3 = 0; turn(i3 < 128); i3++)
        {
            if (elemData->chips[i3] >= 0)
                i++;
        }
        int fptosi2 = fptosi(f2 + f4);
        if (fptosi2 <= 0)
            *Pointer<uint32_t>(frame + 0x140) = 0;
        else
            *Pointer<uint32_t>(frame + 0x140) = (100.0f * Float(i2 + i) / Float(fptosi2)).bits;
        if (fptosi(f2) <= 0)
            *Pointer<uint32_t>(frame + 0x144) = 0;
        else
            *Pointer<uint32_t>(frame + 0x144) = (100.0f * f3 / f2).bits;
        *Pointer<uint32_t>(frame + 0x148) = AnalyzeRequestPer().bits;
        for (int i3 = 0; turn(i3 < 3); i3++)
        {
            Float f5 = 144.0f * analyzeBarDrawFrame->percents[i3] / 100.0f;
            *Pointer<uint32_t>(i3 * 4 + analyzeBarDrawFrame.address + 336) = f5.bits;
            if (f5 > 144.0f)
                *Pointer<uint32_t>(i3 * 4 + analyzeBarDrawFrame.address + 336) = 0x43100000;
        }
        int i3 = 0;
        int i4 = -61;
        for (int i5 = 0; turn(i5 < 3); i5++)
        {
            i4 += 181;
            if (i5 != i3)
                break;
            AnalyzeFill[i5] = (asFloat(AnalyzeFill[i5]) + (2.0f + 2.0f * Float(w.editMenuAnalyzeSpeed))).bits;
            Float lengths = analyzeBarDrawFrame->lengths[i5];
            if (lengths < asFloat(AnalyzeFill[i5]))
                AnalyzeFill[i5] = lengths.bits;
            Float f5 = asFloat(AnalyzeFill[i5]);
            Float f6 = 0.08f * f5;
            if (8.0f < f6)
                f6 = 8.0f;
            int fptosi3 = fptosi(286.0f - f5);
            *Pointer<uint32_t>(frame + 0xb0) = 0;
            int n = i5 << 4;
            *Pointer<uint32_t>(frame + 0xb4) = n + 8;
            *Pointer<uint32_t>(frame + 0xb8) = 54;
            *Pointer<uint32_t>(frame + 0xbc) = 7;
            fptosi(f5);
            *Pointer<uint32_t>(frame + 0xa0) = i4;
            *Pointer<uint32_t>(frame + 0xa4) = fptosi3;
            *Pointer<uint32_t>(frame + 0xa8) = 54;
            *Pointer<uint32_t>(frame + 0xac) = fptosi(f5);
            DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0xa0, frame + 0xb0, 128);
            *Pointer<uint32_t>(frame + 0xd0) = 0;
            *Pointer<uint32_t>(frame + 0xd4) = n;
            *Pointer<uint32_t>(frame + 0xd8) = 54;
            *Pointer<uint32_t>(frame + 0xdc) = 8;
            *Pointer<uint32_t>(frame + 0xc0) = i4;
            *Pointer<uint32_t>(frame + 0xc4) = fptosi3;
            *Pointer<uint32_t>(frame + 0xc8) = 54;
            *Pointer<uint32_t>(frame + 0xcc) = fptosi(f6);
            DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0xc0, frame + 0xd0, 128);
            Float f7 = asFloat(AnalyzeFill[i5]);
            Float f8 = 0.1f * f7;
            if (f7 > 0.0f)
            {
                *Pointer<uint32_t>(frame + 0xf0) = 86;
                *Pointer<uint32_t>(frame + 0xf4) = 54;
                *Pointer<uint32_t>(frame + 0xf8) = 10;
                *Pointer<uint32_t>(frame + 0xfc) = 9;
                *Pointer<uint32_t>(frame + 0xe0) = i4 + 54;
                *Pointer<uint32_t>(frame + 0xe4) = fptosi(Float(fptosi3) + f8);
                *Pointer<uint32_t>(frame + 0xe8) = 10;
                *Pointer<uint32_t>(frame + 0xec) = fptosi(Float(284 - fptosi3) - f8);
                DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0xe0, frame + 0xf0, 128);
            }
            int fptosi4 = fptosi(100.0f * asFloat(AnalyzeFill[i5]) / 144.0f);
            int fptosi5 = fptosi4;
            Float percents = analyzeBarDrawFrame->percents[i5];
            if (percents < Float(fptosi4))
                fptosi5 = fptosi(percents);
            int i6 = i4 + 27;
            int numberKeta = GetNumberKeta(fptosi5);
            while (turn(numberKeta))
            {
                int n2 = fptosi5 % 10;
                int n3 = n2 * 13;
                int n4 = 111;
                if (n2 >= 9)
                {
                    n3 = 0;
                    n4 = 94;
                }
                *Pointer<uint32_t>(frame + 0x110) = n3;
                *Pointer<uint32_t>(frame + 0x114) = n4;
                *Pointer<uint32_t>(frame + 0x118) = 13;
                *Pointer<uint32_t>(frame + 0x11c) = 17;
                *Pointer<uint32_t>(frame + 0x100) = i6;
                *Pointer<uint32_t>(frame + 0x104) = fptosi3 - 30;
                *Pointer<uint32_t>(frame + 0x108) = 16;
                *Pointer<uint32_t>(frame + 0x10c) = 24;
                DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0x100, frame + 0x110, 140);
                fptosi5 = fptosi5 / 10;
                numberKeta--;
                i6 -= 13;
            }
            *Pointer<uint32_t>(frame + 0x130) = 13;
            *Pointer<uint32_t>(frame + 0x134) = 94;
            *Pointer<uint32_t>(frame + 0x138) = 13;
            *Pointer<uint32_t>(frame + 0x13c) = 17;
            *Pointer<uint32_t>(frame + 0x120) = i4 + 40;
            *Pointer<uint32_t>(frame + 0x124) = fptosi3 - 30;
            *Pointer<uint32_t>(frame + 0x128) = 15;
            *Pointer<uint32_t>(frame + 0x12c) = 19;
            DrawMenu2DSprite(w.editMenuAnalyzeBar, frame + 0x120, frame + 0x130, 128);
            if (0.4f * lengths <= asFloat(AnalyzeFill[i5]))
                i3++;
        }
        return asFloat(AnalyzeFill[2]) == asFloat(*Pointer<uint32_t>(frame + 0x158));
    }

    // bool CalMoveFromMenuIcon(): the menu's icons back: the chosen one (mode - 9) to its place (0x293C80's halves),
    // the others to 0x293C98's x at their own height; each a quarter of the way a frame (0x1D9EF20's x and y floats),
    // set there once within 4 pixels. True once every icon is there.
    DC_FUNCTION(0x2106b0, "CalMoveFromMenuIcon__Fv", int, CalMoveFromMenuIcon, ())
    {
        Frame<0xc0> frame;
        int i = 0;
        uint64_t n = *Pointer<uint64_t>(0x293c90 /* "P" */);
        int n2 = *Pointer<int16_t>(0x293c98);
        *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x293c80 /* "P" */);
        *Pointer<uint64_t>(frame + 0xa0 + 16) = n;
        *Pointer<uint16_t>(frame + 0xa0 + 24) = n2;
        int editMenuMax = GetEditMenuMax();
        int n3;
        int fptosi2;
        for (int i2 = 0; turn(i2 < editMenuMax); i2++)
        {
            int i3 = 0;
            if (i2 == world().editMenuMode - 9)
            {
                n3 = *Pointer<int16_t>(i2 * 4 + (frame + 0) + 160);
                fptosi2 = *Pointer<int16_t>(i2 * 4 + (frame + 0) + 162);
            }
            else
            {
                n3 = *Pointer<int16_t>(frame + 0xb8);
                fptosi2 = fptosi(g_MenuIconPos->places[i2].y);
            }
            Float f2 = g_MenuIconPos->places[i2].x;
            Float f3 = Float(n3) - f2;
            g_MenuIconPos->places[i2].x = f2 + f3 / 4.0f;
            int abs2 = abs(fptosi(f3));
            uint32_t n4 = n3;
            if (Float(abs2) < 4.0f)
            {
                g_MenuIconPos->places[i2].x = Float(int(n4));
                i3 = 1;
            }
            Float f4 = g_MenuIconPos->places[i2].y;
            Float f5 = Float(fptosi2) - f4;
            g_MenuIconPos->places[i2].y = f4 + f5 / 4.0f;
            int abs3 = abs(fptosi(f5));
            uint32_t n5 = fptosi2;
            if (Float(abs3) < 4.0f)
            {
                g_MenuIconPos->places[i2].y = Float(int(n5));
                i3++;
            }
            if (i3 >= 2)
                i++;
        }
        if (i >= editMenuMax)
            return 1;
        return 0;
    }

    // int GetDrawHelpWindow(int shown): the help window shown, except in Atla's select, the analysis (9, 3, 0x10)
    // while Atla's event is on (GetMenuAtraEventFlag): then 0.
    DC_FUNCTION(0x210e30, "GetDrawHelpWindow__Fi", int, GetDrawHelpWindow, (int shown))
    {
        int editMenuMode = world().editMenuMode;
        if (editMenuMode != 9 && editMenuMode != 3 && editMenuMode != 16)
            return shown;
        if (GetMenuAtraEventFlag())
            return 0;
        return shown;
    }

    // int EditMenuLoop(): one frame of the town's menu: the background reads served (ReadBG), the mode's routine
    // through a jump table (0x29E320, 22 modes: the select, Atla's move and select, the analysis' way in, screen and
    // way out, the save, option and manual screens, the exit), then the menu drawn. Returns the routine's result
    // where it has one, else 0.
    DC_FUNCTION(0x210ea0, "EditMenuLoop__Fv", int, EditMenuLoop, ())
    {
        ReadBG();
        int editMenuSelect = 0;
        int editMenuMode = world().editMenuMode;
        if (uint32_t(editMenuMode) < 22)
        {
            uint32_t n = *Pointer<uint32_t>(editMenuMode * 4 + 0x29e320);
            jumpTable();
            if (n != 0x210f90)
            {
                if (n == 0x210ee4)
                    editMenuSelect = EditMenuSelect();
                else if (n == 0x210ef8)
                    ToAnalyzeEdit();
                else if (n == 0x210f08)
                    editMenuSelect = AtoraMove();
                else if (n == 0x210f1c)
                    editMenuSelect = AnalyzeEdit();
                else if (n == 0x210f30)
                    editMenuSelect = AtoraSelect();
                else if (n == 0x210f44)
                    FromAnalyzeEdit();
                else if (n == 0x210f54)
                    EditSaveKey();
                else if (n == 0x210f64)
                    EdOptionSelect();
                else if (n == 0x210f74)
                    EdMenuManualKey();
                else
                {
                    if (n != 0x210f84)
                        return callAt<int>(n, editMenuMode);
                    editMenuSelect = EditMenuToExit();
                }
            }
        }
        EditMenuDraw();
        return editMenuSelect;
    }

    // float AnalyzeRequestPer(): the town's residents' requests met, as a rate (0..1).
    DC_FUNCTION(0x212270, "AnalyzeRequestPer__Fv", Float, AnalyzeRequestPer, ())
    {
        Pointer<EditPartsInfo> edPartsInfo = world().edPartsInfo;
        Float f2 = Float(edPartsInfo->goalCount);
        if (f2 < 1.0f)
            return Float(100.0f);
        Float f3 = 0.0f;
        for (int i = 0; turn(i < 24); i++)
        {
            if (edPartsInfo->requests[i])
                f3 += 1.0f;
        }
        Float f4 = 100.0f * f3 / f2;
        if (f4 < 100.0f)
            return f4;
        return Float(100.0f);
    }

    // GetEditMenuIconPos(int, int *): it calls GetEditMenuMax.
    DC_FUNCTION(0x2103f0, "GetEditMenuIconPos__FiPi", void, GetEditMenuIconPos, (int a0, Pointer<IntVector> a1))
    {
        Frame<0x50> frame;
        Pointer<GetEditMenuIconPosFrame> getEditMenuIconPosFrame(frame + 0x0);
        int n = int16_t(*Pointer<uint16_t>(0x2a2104));
        *Pointer<uint32_t>(frame + 0x38) = *Pointer<uint32_t>(0x2a2100);
        *Pointer<uint16_t>(frame + 0x38 + 4) = n;
        int n2 = *Pointer<uint8_t>(0x2a210c /* "p" */);
        *Pointer<uint32_t>(frame + 0x40) = *Pointer<uint32_t>(0x2a2108);
        getEditMenuIconPosFrame->fiveXs[4] = n2;
        int n3 = int16_t(*Pointer<uint16_t>(0x2a2114));
        *Pointer<uint32_t>(frame + 0x48) = *Pointer<uint32_t>(0x2a2110);
        *Pointer<uint16_t>(frame + 0x48 + 4) = n3;
        int editMenuMax = GetEditMenuMax();
        if (editMenuMax == 5)
        {
            for (int i = 0; turn(i < editMenuMax); i++)
                Pointer<GetEditMenuIconPosFrame>(i + getEditMenuIconPosFrame.address)->iconXs[0] = Pointer<GetEditMenuIconPosFrame>(i + getEditMenuIconPosFrame.address)->fiveXs[0];
        }
        if (editMenuMax == 6)
        {
            for (int i = 0; turn(i < editMenuMax); i++)
                Pointer<GetEditMenuIconPosFrame>(i + getEditMenuIconPosFrame.address)->iconXs[0] = Pointer<GetEditMenuIconPosFrame>(i + getEditMenuIconPosFrame.address)->sixXs[0];
        }
        a1->x = Pointer<GetEditMenuIconPosFrame>(a0 + getEditMenuIconPosFrame.address)->iconXs[0];
        a1->y = a0 * 40 + 74;
    }

    // CalMoveToMenuIcon(): it calls GetEditMenuMax, GetEditMenuIconPos, fptosi, abs.
    DC_FUNCTION(0x2108f0, "CalMoveToMenuIcon__Fv", int, CalMoveToMenuIcon, ())
    {
        Frame<0x90> frame;
        int i = 0;
        int editMenuMax = GetEditMenuMax();
        for (int i2 = 0; turn(i2 < editMenuMax); i2++)
        {
            int i3 = 0;
            GetEditMenuIconPos(i2, frame + 0x88);
            Float x4 = g_MenuIconPos->places[i2].x;
            Float f2 = Float(int(*Pointer<uint32_t>(frame + 0x88))) - x4;
            g_MenuIconPos->places[i2].x = x4 + f2 / 4.0f;
            if (Float(abs(fptosi(f2))) < 2.0f)
            {
                g_MenuIconPos->places[i2].x = Float(int(*Pointer<uint32_t>(frame + 0x88)));
                i3 = 1;
            }
            Float y4 = g_MenuIconPos->places[i2].y;
            Float f3 = Float(int(*Pointer<uint32_t>(frame + 0x8c))) - y4;
            g_MenuIconPos->places[i2].y = y4 + f3 / 4.0f;
            if (Float(abs(fptosi(f3))) < 2.0f)
            {
                g_MenuIconPos->places[i2].y = Float(int(*Pointer<uint32_t>(frame + 0x8c)));
                i3++;
            }
            if (i3 >= 2)
                i++;
        }
        if (i >= editMenuMax)
            return 1;
        return 0;
    }

    // EditMenuSelectDraw(): it calls DrawMoveMenuIcon, GetEditMenuMax, GetMenuIconInfo, DrawMenuWaku, fptosi,
    // DrawMenuObjectVibe, ClsMes::MakeMesWin.
    DC_FUNCTION(0x211780, "EditMenuSelectDraw__Fv", void, EditMenuSelectDraw, ())
    {
        World &w = world();
        DrawMoveMenuIcon();
        int editMenuMax = GetEditMenuMax();
        int row = w.edCur.row;
        Float f2 = 48.0f + 16.0f * Float(row);
        if (editMenuMax == 6)
        {
            int n = int8_t(row);
            if (n == editMenuMax - 2)
                f2 -= 16.0f;
            if (n == editMenuMax - 1)
                f2 -= 48.0f;
        }
        if (editMenuMax == 5 && int8_t(row) == editMenuMax - 1)
            f2 -= 32.0f;
        Float f3 = 76.0f + 40.0f * Float(row);
        Float x4 = w.edCur.x;
        w.edCur.x = x4 + (f2 - x4) / 4.0f;
        Float y4 = w.edCur.y;
        w.edCur.y = y4 + (f3 - y4) / 3.0f;
        Pointer<MenuIconInfo> menuIconInfo(GetMenuIconInfo(int8_t(EditMenuIconID[w.edCur.row])));
        DrawMenuWaku(18.0f + f2, f3 - 15.0f, menuIconInfo->iconWidth + 74, 40, 0, w.stayTexture, 128);
        int fptosi2 = fptosi(w.edCur.x);
        DrawMenuObjectVibe(fptosi2, fptosi(w.edCur.y), 1, 64);
        commonMenuMes2().fitToText = 0;
        int n = int16_t(*Pointer<uint16_t>(int(AddressOf(menuIconInfo, gap024[0]).address)));
        if (commonMenuMes2().mesId == n)
            return;
        ClsMes_MakeMesWin(CommonMenuMes2, n);
    }

    // EditMenuToExitDraw(): it calls DrawMoveMenuIcon.
    DC_FUNCTION(0x211d40, "EditMenuToExitDraw__Fv", void, EditMenuToExitDraw, ())
    {
        DrawMoveMenuIcon();
    }

    // AtoraMoveDraw(): a leaf (no calls).
    DC_FUNCTION(0x2120d0, "AtoraMoveDraw__Fv", void, AtoraMoveDraw, ())
    {
    }

    // AtoraMove(): it calls EditMenuExit.
    DC_FUNCTION(0x2120e0, "AtoraMove__Fv", int, AtoraMove, ())
    {
        EditMenuExit();
        world().editMenuStatus.mode = 3;
        return 1;
    }
}
