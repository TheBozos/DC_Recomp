// The main menu's options: their keys (MenuOptionKey), their table (OptionMenuDraw), the left/right cursor
// (DrawOptionLRCur) and the whole screen (DrawMenuOption). What they keep in globals (the options' texture and the
// cursor's two animation counters, each with its first-call byte) left guest RAM for the native world (world.h:
// option...); these are its only readers and writers. The options' own state (0x1DA8A40.., below kB) stays in guest
// memory.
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

    namespace
    {
        constexpr uint32_t kValues = 0x1da8a60;

    }

    // void OptionMenuDraw(int x, int y, int helpX, int helpY, int alpha): the options' twelve rows (two columns of
    // six, 0x1E apart, the second 0x230 right): each its name (from 0x293EC0's table: row 0..6 of the first strip
    // of names, else the second), and by its kind (0x293EF0's table) its value: 0..2, two choices (0x40 wide, the
    // chosen one bright); 3, three (0x20 wide, the chosen one dimmer) and a fourth box; then the help's frame.
    DC_FUNCTION(0x21e020, "OptionMenuDraw__Fiiiii", void, OptionMenuDraw, (int x4, int y4, int helpX, int helpY, int alpha))
    {
        Frame<0x1d0> frame;
        Pointer<OptionMenuDrawFrame> optionMenuDrawFrame(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x110);
        Pointer<IntRect> intRect2(frame + 0x120);
        World &w = world();
        values[43] = y4;
        values[42] = helpX;
        values[41] = helpY;
        copyBlock(AddressOf(optionMenuDrawFrame, rowNames[0]), 0x293ec0 /* "\n" */, 48, 16);
        copyBlock(AddressOf(optionMenuDrawFrame, rowKinds[0]), 0x293ef0, 48, 16);
        int i = x4;
        int i2 = values[43];
        for (int i3 = 0; turn(i3 < 12); i3++)
        {
            *intRect = {0, 0, 210, 24};
            *intRect2 = {0, 0, 210, 24};
            int rowNames = optionMenuDrawFrame->rowNames[i3];
            if (rowNames < 7)
            {
                intRect2->x = 0;
                intRect2->y = rowNames * 24;
            }
            else
            {
                intRect2->x = intRect2->w;
                int n = rowNames - 7;
                intRect2->y = n * 24;
            }
            intRect->x = i;
            intRect->y = i2 + 1;
            DrawMenu2DSprite(w.optionTexture, intRect, intRect2, alpha);
            int rowKinds = optionMenuDrawFrame->rowKinds[i3];
            if (rowKinds != 3)
            {
                if (rowKinds == 2 || rowKinds == 1 || !rowKinds)
                {
                    // Two choices: the chosen one (its value * 0x40 as the texture's x: 0 or 0x40) and the other.
                    int n = *Pointer<uint32_t>(i3 * 4 + AddressOf(g_OptionMenu, menuCursorFlag).address) << 6;
                    DrawMenu2DSprite(w.optionTexture, Rect(i + 238, i2 + 1, 64, 23), Rect(n, rowKinds * 48 + 177, 64, 24), alpha);
                    int n2 = 64;
                    if (n >= 64)
                        n2 = 0;
                    int n3 = (rowKinds << 1) + 1;
                    DrawMenu2DSprite(w.optionTexture, Rect(i + 310, i2 + 1, 64, 23), Rect(n2, n3 * 24 + 177, 64, 24), alpha);
                }
            }
            else
            {
                int i4 = 176;
                int i5 = i + 238;
                int n = *Pointer<uint32_t>(i3 * 4 + AddressOf(g_OptionMenu, menuCursorFlag).address);
                for (int i6 = 0; turn(i6 < 3); i6++)
                {
                    int n2 = 160;
                    if (i6 == n)
                        n2 = 128;
                    DrawMenu2DSprite(w.optionTexture, Rect(i5, i2 + 1, 32, 23), Rect(n2, i4 + 1, 32, 24), alpha);
                    i4 += 24;
                    i5 += 36;
                }
                int n2 = 0;
                if (n != 3)
                    n2 = 64;
                DrawMenu2DSprite(w.optionTexture, Rect(i5, i2 + 1, 64, 23), Rect(n2, 199, 64, 24), alpha);
            }
            i2 += 30;
            if (i3 == 5)
            {
                i += 560;
                i2 = values[43];
            }
        }
        DrawMenu2DSprite(w.optionTexture, Rect(values[42], values[41], 60, 29), Rect(452, 226, 60, 29), alpha);
    }

    // void DrawOptionLRCur(int which, int alpha): the left or right arrow (0x2A2150's pair of x), at 0xB4.
    DC_FUNCTION(0x21e450, "DrawOptionLRCur__Fii", void, DrawOptionLRCur, (int which, int alpha))
    {
        Frame<0x40> frame;
        Pointer<uint32_t> values(frame + 0x38);
        copyBytes(values, 0x2a2150, 8);
        DrawMenu2DSprite(world().optionTexture, Rect(values[which], 180, 96, 32), Rect(416, (which << 5) + 256, 96, 32), alpha);
    }

    // int MenuOptionKey(): by mode: 1, the options' screen loaded once (its texture block, the options' texture,
    // their help messages unless off), then after 12 frames mode 0; 2, after 24 frames the options left (1
    // returned); 0, the keys: the cursor (tens the row 1..12, units the choice) moved by the d-pad between and
    // within the two columns and the help column, o (0x40) setting the row's value (cursor % 10), x (0x80) the
    // defaults, 0x10 the previous, triangle/start (0x20) mode 2; a sound when it moved, the help message
    // (0x15D + row, or 0x171 in the help column) made when it changed. 0, or 1 when left.
    DC_FUNCTION(0x21e9b0, "MenuOptionKey__Fv", int, MenuOptionKey, ())
    {
        Frame<0x70> frame;
        Pointer<uint32_t> values(frame + 0x40);
        int mode2 = g_OptionMenu->mode;
        if (mode2 == 2)
        {
            if (int(g_OptionMenu->timer) < 25)
                return 0;
            ExitMenuOption();
            CommonMenuMes2->mesId = -1;
            return 1;
        }
        if (mode2 == 1)
        {
            if (!g_OptionMenu->loaded)
            {
                ReadBG();
                if (!ReadBGSync())
                {
                    copyBlock(values, 0x293f20, 36, 16);
                    int textureBlock = int16_t(g_OptionMenu->textureBlock);
                    values[1] = textureBlock;
                    values[4] = textureBlock;
                    Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
                    values[3] = GetPackFile2(readBGFile->data, 0x29eb00 /* "option.img" */, 0);
                    CTextureManager_DeleteTextureBlock(TexManager, int16_t(g_OptionMenu->textureBlock));
                    CTextureManager_CleanUpTextureList(TexManager);
                    CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
                    world().optionTexture = CTextureManager_GetTexture2(TexManager, 0x29eb10 /* "option2" */, -1);
                    if (!g_OptionMenu->helpOff)
                    {
                        InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29eb18 /* "allmenu.mes" */, 0));
                        ClsMes_MakeMesWin(CommonMenuMes2, 350);
                    }
                    g_OptionMenu->loaded = 1;
                }
            }
            if (!g_OptionMenu->loaded)
                return 0;
            if (int(g_OptionMenu->timer) < 13)
                return 0;
            g_OptionMenu->mode = 0;
            g_OptionMenu->timer = 0;
            return 0;
        }
        int cursor = g_OptionMenu->cursor;
        int n = *Pointer<uint32_t>(AddressOf(g_OptionMenu, gap004[0]).address);
        // L1/L2/R1/R2: to the other column (rows 1..6 and 7..12).
        if (CGamePad_Down(GamePad, 15))
            g_OptionMenu->cursor += g_OptionMenu->cursor / 10 - 1 < 6 ? 60 : -60;
        int n2 = *Pointer<uint32_t>(AddressOf(g_OptionMenu, gap004[0]).address);
        if (n2 == 1)
        {
            if (CGamePad_Down(GamePad, 16384))
            {
                *Pointer<uint32_t>(AddressOf(g_OptionMenu, gap004[0]).address) = 0;
                g_OptionMenu->cursor = g_OptionMenu->cursor / 10 - 1 < 6 ? 10 : 60;
            }
            if (CGamePad_Down(GamePad, 4096))
            {
                *Pointer<uint32_t>(AddressOf(g_OptionMenu, gap004[0]).address) = 0;
                g_OptionMenu->cursor = g_OptionMenu->cursor / 10 - 1 < 6 ? 60 : 120;
            }
            if (CGamePad_Down(GamePad, 64))
            {
                g_OptionMenu->mode = 2;
                g_OptionMenu->timer = 0;
                ComMenuSePlay(2);
            }
            else if (CGamePad_Down(GamePad, 128))
                InitOptionFlag();
            else if (CGamePad_Down(GamePad, 16))
                PrevOptionSetFunc();
        }
        else if (!n2)
        {
            if (CGamePad_Down(GamePad, 16384))
            {
                int n3 = g_OptionMenu->cursor / 10 - 1;
                if (n3 != 11 && n3 != 5)
                    g_OptionMenu->cursor += 10;
                else
                    *Pointer<uint32_t>(AddressOf(g_OptionMenu, gap004[0]).address) = 1;
            }
            if (CGamePad_Down(GamePad, 4096))
            {
                int n3 = g_OptionMenu->cursor / 10 - 1;
                if (n3 != 6 && n3)
                    g_OptionMenu->cursor -= 10;
                else
                    *Pointer<uint32_t>(AddressOf(g_OptionMenu, gap004[0]).address) = 1;
            }
            if (CGamePad_Down(GamePad, 8192))
            {
                g_OptionMenu->cursor++;
                int cursor2 = g_OptionMenu->cursor;
                if (cursor2 / 10 - 1 == 6)
                {
                    if (cursor2 % 10 == 4)
                        g_OptionMenu->cursor -= 64;
                }
                else if (cursor2 % 10 == 2)
                {
                    g_OptionMenu->cursor -= 2;
                    g_OptionMenu->cursor += 60;
                    if (g_OptionMenu->cursor / 10 - 1 >= 12)
                        g_OptionMenu->cursor -= 120;
                }
            }
            if (CGamePad_Down(GamePad, 32768))
            {
                int cursor2 = g_OptionMenu->cursor;
                if (cursor2 % 10)
                    g_OptionMenu->cursor = cursor2 - 1;
                else
                {
                    int n3 = cursor2 / 10 - 1;
                    if (!n3)
                        g_OptionMenu->cursor = 73;
                    else
                    {
                        g_OptionMenu->cursor += n3 < 6 ? 60 : -60;
                        g_OptionMenu->cursor++;
                    }
                }
            }
            // A choice past the row's (the choices of row 7's second column: 0..1 only... as the original keeps it).
            int cursor2 = g_OptionMenu->cursor;
            if (cursor2 / 10 - 1 != 6 && cursor2 % 10 >= 2)
                g_OptionMenu->cursor--;
            if (CGamePad_Down(GamePad, 64))
            {
                ComMenuSePlay(1);
                int cursor3 = g_OptionMenu->cursor;
                *Pointer<uint32_t>(((cursor3 / 10) << 2) + kValues) = cursor3 % 10;
            }
        }
        if (cursor != g_OptionMenu->cursor || n != *Pointer<uint32_t>(AddressOf(g_OptionMenu, gap004[0]).address))
            ComMenuSePlay(0);
        if (CGamePad_Down(GamePad, 32))
        {
            g_OptionMenu->mode = 2;
            g_OptionMenu->timer = 0;
            ComMenuSePlay(2);
        }
        int n3 = g_OptionMenu->cursor / 10 + 349;
        if (*Pointer<uint32_t>(AddressOf(g_OptionMenu, gap004[0]).address) == 1)
            n3 = 369;
        if (CommonMenuMes2->mesId == n3)
            return 0;
        ClsMes_MakeMesWin(CommonMenuMes2, n3);
        return 0;
    }

    // void DrawMenuOption(): with the options loaded, their frame, their table (sliding in: x eased by a quarter of
    // the way each frame, its alpha by the mode's fade), the arrows, the cursor (eased to its row's place, a box of
    // four corners breathing with a 30-frame counter, and a spinning mark) and, unless off, the help window and its
    // message.
    DC_FUNCTION(0x21f2b0, "DrawMenuOption__Fv", void, DrawMenuOption, ())
    {
        Frame<0x1b0> frame;
        Pointer<uint32_t> values(frame + 0xb0);
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0x150);
        Pointer<Float> value(frame + 0x198);
        Pointer<Float> value2(frame + 0x19c);
        Pointer<Float> value3(frame + 0x1a0);
        Pointer<Float> value4(frame + 0x1a4);
        Pointer<int> value5(frame + 0x1a8);
        Pointer<int> value6(frame + 0x1ac);
        World &w = world();
        setbilinear(0);
        if (!g_OptionMenu->loaded)
            return;
        MenuTextureReload(int16_t(g_OptionMenu->textureBlock));
        int n = 128;
        int mode2 = g_OptionMenu->mode;
        if (mode2)
        {
            if (mode2 == 2)
            {
                int timer = g_OptionMenu->timer;
                n = 128 - timer * 7;
            }
            else if (mode2 == 1)
            {
                int timer = g_OptionMenu->timer;
                n = timer * 7;
            }
        }
        if (n >= 128)
            n = 128;
        if (n <= 0)
            n = 0;
        // 0..5, -0x1A8 for the second column.
        int cursor = g_OptionMenu->cursor;
        int n2 = cursor / 10 - 1;
        int n3 = cursor % 10;
        Float tableX = g_OptionMenu->tableX;
        Float f2 = tableX + (Float(n2 < 6 ? 136 : -424) - tableX) / 4.0f;
        g_OptionMenu->tableX = f2;
        int fptosi2 = fptosi(f2);
        OptionMenuDraw(fptosi2, 90, 430, 290, n);
        int n4 = 1;
        if (fptosi2 < -144)
            n4 = 0;
        DrawOptionLRCur(n4, n);
        int n5;
        int n6;
        if (*Pointer<uint32_t>(AddressOf(g_OptionMenu, gap004[0]).address) == 1)
        {
            n5 = 402;
            n6 = 294;
        }
        else
        {
            int n7 = n3 * 9;
            n5 = (n7 << 3) - n3 + 348;
            if (n2 == 6)
            {
                if (n3 == 3)
                    n5 = 456;
                else
                    n5 = (n7 << 2) + 348;
            }
            int n8;
            if (n2 < 6)
                n8 = n2 * 15;
            else
            {
                int n9 = n2 - 6;
                n8 = n9 * 15;
            }
            n6 = (n8 << 1) + 90;
        }
        Float cursorX = g_OptionMenu->cursorX;
        g_OptionMenu->cursorX = cursorX + (Float(n5) - cursorX) / 4.0f;
        Float cursorY = g_OptionMenu->cursorY;
        g_OptionMenu->cursorY = cursorY + (Float(n6) - cursorY) / 4.0f;
        int n7;
        if (*Pointer<uint32_t>(AddressOf(g_OptionMenu, gap004[0]).address) == 1)
            n7 = 64;
        else
        {
            n7 = 60;
            if (n2 == 6 && n3 != 3)
                n7 = 36;
        }
        int mode3 = g_OptionMenu->mode;
        if (mode3 != 2 && mode3 != 1)
        {
            if (!w.optionBlinkStarted)
            {
                w.optionBlink = 0;
                w.optionBlinkStarted = 1;
            }
            if (!w.optionSpinStarted)
            {
                w.optionSpin = 0;
                w.optionSpinStarted = 1;
            }
            Float f3 = 0.2f * Float(w.optionBlink);
            int fptosi3 = fptosi(Float(n5 + 20) + f3);
            int fptosi4 = fptosi(Float(n6 - 9) + f3);
            int fptosi5 = fptosi(Float(n5 + 20 + n7) - f3);
            int fptosi6 = fptosi(Float(n6 + 17) - f3);
            copyBytes(values, 0x293f50, 16);
            int n8 = values[3];
            int n9 = values[2];
            int n10 = values[1];
            DrawMenu2DSprite(w.optionTexture, Rect(fptosi3, fptosi4, n9, n8), Rect(values[0], n10, n9, n8), n);
            int n11 = values[0] + n9;
            DrawMenu2DSprite(w.optionTexture, Rect(fptosi5, fptosi4, n9, n8), Rect(n11, n10, n9, n8), n);
            int n12 = n10 + n8;
            DrawMenu2DSprite(w.optionTexture, Rect(fptosi3, fptosi6, n9, n8), Rect(values[0], n12, n9, n8), n);
            DrawMenu2DSprite(w.optionTexture, Rect(fptosi5, fptosi6, n9, n8), Rect(n11, n12, n9, n8), n);
            w.optionBlink++;
            int optionBlink = w.optionBlink;
            if (optionBlink < 0)
                w.optionBlink = 0;
            else if (optionBlink >= 30)
                w.optionBlink = 0;
            // The mark, circling the cursor (7 by 5) with the spin counter.
            Float f4 = 7.0f * cosf(0.08055366f * Float(w.optionSpin));
            Float f5 = g_OptionMenu->cursorX + f4;
            Float f6 = 5.0f * sinf(0.116355285f * Float(w.optionSpin));
            Float f7 = g_OptionMenu->cursorY + f6;
            *intRect = {210, 248, 32, 32};
            *intRect2 = {fptosi(5.0f + f5), fptosi(3.0f + f7), 32, 32};
            // Its shadow, black at alpha * 100 / 128.
            int n13 = n * 5;
            DrawMenu2DSprite2(w.optionTexture, intRect2, intRect, 0, 0, 0, (n13 * 20) >> 7);
            DrawMenu2DSprite(w.optionTexture, Rect(fptosi(f5), fptosi(f7), 32, 32), intRect, n);
            w.optionSpin++;
            int optionSpin = w.optionSpin;
            if (optionSpin >= 0x107ac1 || optionSpin < 0)
                w.optionSpin = 0;
        }
        if (g_OptionMenu->mode)
            g_OptionMenu->timer++;
        else
            g_OptionMenu->timer = 0;
        if (!g_OptionMenu->helpOff)
        {
            DrawMenu2DSprite(w.optionTexture, Rect(80, 40, 170, 40), Rect(179, 280, 170, 40), n);
            GetMainMenuRightHelpWinLangOffset(value, value2, value3, value4);
            int fptosi3 = fptosi(*value);
            int fptosi4 = fptosi(*value2);
            MenuHelpWinDraw(fptosi3, fptosi4, *value3, *value4, n);
            GetMainMenuRightHelpMsgLangOffset(value5, value6);
            CommonMenuMes2->alpha = n;
            MenuTextureReload(CommonMenuMes2->fontTexture);
            int fptosi5 = fptosi(*value + Float(*value5));
            DrawMenuClsMes(CommonMenuMes2, fptosi5, fptosi(*value2 + Float(*value6)));
        }
        setbilinear(1);
    }

    // AtoraNameDraw(int): it calls MenuTextureReload, fptosi, SearchAtoraInfo, GetAtraMsgNo, GetMsgLengthMenu,
    // GetMenuLangFlag, GetMsgLengthCharaName, ClsMes::MakeMesWin and others.
    DC_FUNCTION(0x21dc60, "AtoraNameDraw__Fi", void, AtoraNameDraw, (int a0))
    {
        Frame<0x70> frame;
        Pointer<AtoraNameDrawFrame> atoraNameDrawFrame(frame + 0x0);
        MenuTextureReload(atoraNameMes().fontTexture);
        int i = menuAtoraSel().part - 1;
        for (int i2 = 0; turn(i2 < 3); i2++)
            atoraNameDrawFrame->savedTextVars[i2] = AtoraNameMes->textVars[i2];
        int fptosi2 = fptosi(Float(menuAtoraSel().listY + 92) + 130.0f * Float(i));
        int atraMsgNo;
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            if (fptosi2 >= 96 && fptosi2 < 342)
            {
                Pointer<EditPartRecord> atoraInfo(SearchAtoraInfo(i));
                if (atoraInfo)
                    atraMsgNo = GetAtraMsgNo(menuAtoraSel().village, atoraInfo->partNo);
                else
                    atraMsgNo = 999;
            }
            else
                atraMsgNo = 999;
            AtoraNameMes->textVars[i2] = atraMsgNo;
            int msgLengthMenu = GetMsgLengthMenu(AtoraNameMes, atraMsgNo);
            if (!GetMenuLangFlag() && atraMsgNo == 1000)
                msgLengthMenu = GetMsgLengthCharaName(0) + 3;
            int fptosi3 = fptosi(186.0f - 58.0f * (Float(msgLengthMenu) / 10.0f));
            if (GetMenuLangFlag() > 0)
            {
                if (atraMsgNo == 2001)
                    fptosi3 += 6;
                if (atraMsgNo == 2002)
                    fptosi3 += 8;
            }
            if (i2 >= 0 && i2 < 10)
            {
                AtoraNameMes->lines[i2].x = fptosi3;
                AtoraNameMes->lines[i2].y = fptosi2;
            }
            fptosi2 = fptosi(Float(fptosi2) + 130.0f);
            i++;
        }
        for (int i2 = 0; turn(i2 < 3); i2++)
        {
            if (AtoraNameMes->textVars[i2] ^ atoraNameDrawFrame->savedTextVars[i2])
            {
                atoraNameMes().mesId = -1;
                ClsMes_MakeMesWin(AtoraNameMes, 210);
                break;
            }
        }
        int plateAlpha = menuAtoraSel().plateAlpha;
        int step2 = menuAtoraSel().step;
        if (step2 == 8)
            plateAlpha = 0;
        else if (step2 != 9)
        {
            if (step2 == 7)
            {
                plateAlpha = 128 - (menuAtoraSel().frames << 1);
                if (plateAlpha < 0)
                    plateAlpha = 0;
            }
        }
        else
        {
            plateAlpha = menuAtoraSel().frames << 1;
            if (plateAlpha >= 129)
                plateAlpha = 128;
        }
        atoraNameMes().alpha = plateAlpha;
        ClsMes_Step(AtoraNameMes);
        ClsMes_DrawMesWin(AtoraNameMes);
        if (GetMenuAtraEventFlag())
            return;
        AtoraBoardFadeEffect();
    }

    // InitOptionFlag(): a leaf (no calls).
    DC_FUNCTION(0x21e910, "InitOptionFlag__Fv", void, InitOptionFlag, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 12)
            {
                optionMenu().minimapMode = 1;
                return;
            }
            loopTurned();
            *Pointer<uint32_t>(i * 4 + AddressOf(g_OptionMenu, menuCursorFlag).address) = 0;
            i++;
        }
    }

    // PrevOptionSetFunc(): a leaf (no calls).
    DC_FUNCTION(0x21e960, "PrevOptionSetFunc__Fv", void, PrevOptionSetFunc, ())
    {
        for (int i = 0; turn(i < 12); i++)
            *Pointer<uint32_t>(i * 4 + AddressOf(g_OptionMenu, menuCursorFlag).address) = g_OptionMenu->backup[i];
    }
}
