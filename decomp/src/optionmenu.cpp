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
    DC_FUNCTION(0x21e020, "OptionMenuDraw__Fiiiii", void, OptionMenuDraw, (int x, int y, int helpX, int helpY, int alpha))
    {
        Frame<0x1d0> frame;
        Pointer<OptionMenuDrawFrame> optionMenuDrawFrame(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x110);
        Pointer<IntRect> intRect2(frame + 0x120);
        World &w = world();
        values[43] = y;
        values[42] = helpX;
        values[41] = helpY;
        copyBlock(AddressOf(optionMenuDrawFrame, rowNames[0]), 0x293ec0 /* "\n" */, 48, 16);
        copyBlock(AddressOf(optionMenuDrawFrame, rowKinds[0]), 0x293ef0, 48, 16);
        int x2 = x;
        int i = values[43];
        for (int rowKind = 0; turn(rowKind < 12); rowKind++)
        {
            *intRect = {0, 0, 210, 24};
            *intRect2 = {0, 0, 210, 24};
            int rowName = optionMenuDrawFrame->rowNames[rowKind];
            if (rowName < 7)
            {
                intRect2->x = 0;
                intRect2->y = rowName * 24;
            }
            else
            {
                intRect2->x = intRect2->w;
                int n = rowName - 7;
                intRect2->y = n * 24;
            }
            intRect->x = x2;
            intRect->y = i + 1;
            DrawMenu2DSprite(w.optionTexture, intRect, intRect2, alpha);
            int rowKinds = optionMenuDrawFrame->rowKinds[rowKind];
            if (rowKinds != 3)
            {
                if (rowKinds == 2 || rowKinds == 1 || !rowKinds)
                {
                    // Two choices: the chosen one (its value * 0x40 as the texture's x: 0 or 0x40) and the other.
                    int x3 = *Pointer<uint32_t>(rowKind * 4 + AddressOf(g_OptionMenu, menuCursorFlag).address) << 6;
                    DrawMenu2DSprite(w.optionTexture, Rect(x2 + 238, i + 1, 64, 23), Rect(x3, rowKinds * 48 + 177, 64, 24), alpha);
                    int x4 = 64;
                    if (x3 >= 64)
                        x4 = 0;
                    int n = (rowKinds << 1) + 1;
                    DrawMenu2DSprite(w.optionTexture, Rect(x2 + 310, i + 1, 64, 23), Rect(x4, n * 24 + 177, 64, 24), alpha);
                }
            }
            else
            {
                int i2 = 176;
                int x3 = x2 + 238;
                int n = *Pointer<uint32_t>(rowKind * 4 + AddressOf(g_OptionMenu, menuCursorFlag).address);
                for (int i3 = 0; turn(i3 < 3); i3++)
                {
                    int x4 = 160;
                    if (i3 == n)
                        x4 = 128;
                    DrawMenu2DSprite(w.optionTexture, Rect(x3, i + 1, 32, 23), Rect(x4, i2 + 1, 32, 24), alpha);
                    i2 += 24;
                    x3 += 36;
                }
                int x4 = 0;
                if (n != 3)
                    x4 = 64;
                DrawMenu2DSprite(w.optionTexture, Rect(x3, i + 1, 64, 23), Rect(x4, 199, 64, 24), alpha);
            }
            i += 30;
            if (rowKind == 5)
            {
                x2 += 560;
                i = values[43];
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
        int mode = g_OptionMenu->mode;
        if (mode == 2)
        {
            if (int(g_OptionMenu->timer) < 25)
                return 0;
            ExitMenuOption();
            CommonMenuMes2->mesId = -1;
            return 1;
        }
        if (mode == 1)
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
                    Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
                    values[3] = GetPackFile2(readBGFile->data, 0x29eb00 /* "option.img" */, 0);
                    CTextureManager_DeleteTextureBlock(TexManager, int16_t(g_OptionMenu->textureBlock));
                    CTextureManager_CleanUpTextureList(TexManager);
                    CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
                    world().optionTexture = CTextureManager_GetTexture2(TexManager, 0x29eb10 /* "option2" */, -1).address;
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
        int n = *AddressOf(g_OptionMenu, gap004[0]).as<uint32_t>();
        // L1/L2/R1/R2: to the other column (rows 1..6 and 7..12).
        if (CGamePad_Down(GamePad, 15))
            g_OptionMenu->cursor += g_OptionMenu->cursor / 10 - 1 < 6 ? 60 : -60;
        int n2 = *AddressOf(g_OptionMenu, gap004[0]).as<uint32_t>();
        if (n2 == 1)
        {
            if (CGamePad_Down(GamePad, 16384))
            {
                *AddressOf(g_OptionMenu, gap004[0]).as<uint32_t>() = 0;
                g_OptionMenu->cursor = g_OptionMenu->cursor / 10 - 1 < 6 ? 10 : 60;
            }
            if (CGamePad_Down(GamePad, 4096))
            {
                *AddressOf(g_OptionMenu, gap004[0]).as<uint32_t>() = 0;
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
                int cursor2 = g_OptionMenu->cursor / 10 - 1;
                if (cursor2 != 11 && cursor2 != 5)
                    g_OptionMenu->cursor += 10;
                else
                    *AddressOf(g_OptionMenu, gap004[0]).as<uint32_t>() = 1;
            }
            if (CGamePad_Down(GamePad, 4096))
            {
                int cursor2 = g_OptionMenu->cursor / 10 - 1;
                if (cursor2 != 6 && cursor2)
                    g_OptionMenu->cursor -= 10;
                else
                    *AddressOf(g_OptionMenu, gap004[0]).as<uint32_t>() = 1;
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
        if (cursor != g_OptionMenu->cursor || n != *AddressOf(g_OptionMenu, gap004[0]).as<uint32_t>())
            ComMenuSePlay(0);
        if (CGamePad_Down(GamePad, 32))
        {
            g_OptionMenu->mode = 2;
            g_OptionMenu->timer = 0;
            ComMenuSePlay(2);
        }
        int mesId = g_OptionMenu->cursor / 10 + 349;
        if (*AddressOf(g_OptionMenu, gap004[0]).as<uint32_t>() == 1)
            mesId = 369;
        if (CommonMenuMes2->mesId == mesId)
            return 0;
        ClsMes_MakeMesWin(CommonMenuMes2, mesId);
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
        Pointer<Float> out(frame + 0x198);
        Pointer<Float> out2(frame + 0x19c);
        Pointer<Float> out3(frame + 0x1a0);
        Pointer<Float> out4(frame + 0x1a4);
        Pointer<int> mainMenuRightHelpMsgLangOffset(frame + 0x1a8);
        Pointer<int> mainMenuRightHelpMsgLangOffset2(frame + 0x1ac);
        setbilinear(0);
        if (!g_OptionMenu->loaded)
            return;
        MenuTextureReload(int16_t(g_OptionMenu->textureBlock));
        int alpha = 128;
        int mode = g_OptionMenu->mode;
        if (mode)
        {
            if (mode == 2)
            {
                int timer = g_OptionMenu->timer;
                alpha = 128 - timer * 7;
            }
            else if (mode == 1)
            {
                int timer = g_OptionMenu->timer;
                alpha = timer * 7;
            }
        }
        if (alpha >= 128)
            alpha = 128;
        if (alpha <= 0)
            alpha = 0;
        // 0..5, -0x1A8 for the second column.
        int cursor = g_OptionMenu->cursor;
        int n = cursor / 10 - 1;
        int n2 = cursor % 10;
        Float tableX = g_OptionMenu->tableX;
        Float tableX2 = tableX + (Float(n < 6 ? 136 : -424) - tableX) / 4.0f;
        g_OptionMenu->tableX = tableX2;
        int x = fptosi(tableX2);
        OptionMenuDraw(x, 90, 430, 290, alpha);
        int which = 1;
        if (x < -144)
            which = 0;
        DrawOptionLRCur(which, alpha);
        int n3;
        int n4;
        if (*AddressOf(g_OptionMenu, gap004[0]).as<uint32_t>() == 1)
        {
            n3 = 402;
            n4 = 294;
        }
        else
        {
            int n5 = n2 * 9;
            n3 = (n5 << 3) - n2 + 348;
            if (n == 6)
            {
                if (n2 == 3)
                    n3 = 456;
                else
                    n3 = (n5 << 2) + 348;
            }
            int n6;
            if (n < 6)
                n6 = n * 15;
            else
            {
                int n7 = n - 6;
                n6 = n7 * 15;
            }
            n4 = (n6 << 1) + 90;
        }
        Float cursorX = g_OptionMenu->cursorX;
        g_OptionMenu->cursorX = cursorX + (Float(n3) - cursorX) / 4.0f;
        Float cursorY = g_OptionMenu->cursorY;
        g_OptionMenu->cursorY = cursorY + (Float(n4) - cursorY) / 4.0f;
        int n5;
        if (*AddressOf(g_OptionMenu, gap004[0]).as<uint32_t>() == 1)
            n5 = 64;
        else
        {
            n5 = 60;
            if (n == 6 && n2 != 3)
                n5 = 36;
        }
        int mode2 = g_OptionMenu->mode;
        if (mode2 != 2 && mode2 != 1)
        {
            if (!world().optionBlinkStarted)
            {
                world().optionBlink = 0;
                world().optionBlinkStarted = 1;
            }
            if (!world().optionSpinStarted)
            {
                world().optionSpin = 0;
                world().optionSpinStarted = 1;
            }
            Float optionBlink = 0.2f * Float(world().optionBlink);
            int x2 = fptosi(Float(n3 + 20) + optionBlink);
            int y = fptosi(Float(n4 - 9) + optionBlink);
            int x3 = fptosi(Float(n3 + 20 + n5) - optionBlink);
            int y2 = fptosi(Float(n4 + 17) - optionBlink);
            copyBytes(values, 0x293f50, 16);
            int h = values[3];
            int w = values[2];
            int y3 = values[1];
            DrawMenu2DSprite(world().optionTexture, Rect(x2, y, w, h), Rect(values[0], y3, w, h), alpha);
            int x4 = values[0] + w;
            DrawMenu2DSprite(world().optionTexture, Rect(x3, y, w, h), Rect(x4, y3, w, h), alpha);
            int y4 = y3 + h;
            DrawMenu2DSprite(world().optionTexture, Rect(x2, y2, w, h), Rect(values[0], y4, w, h), alpha);
            DrawMenu2DSprite(world().optionTexture, Rect(x3, y2, w, h), Rect(x4, y4, w, h), alpha);
            world().optionBlink++;
            int optionBlink2 = world().optionBlink;
            if (optionBlink2 < 0)
                world().optionBlink = 0;
            else if (optionBlink2 >= 30)
                world().optionBlink = 0;
            // The mark, circling the cursor (7 by 5) with the spin counter.
            Float f = 7.0f * cosf(0.08055366f * Float(world().optionSpin));
            Float x5 = g_OptionMenu->cursorX + f;
            Float f2 = 5.0f * sinf(0.116355285f * Float(world().optionSpin));
            Float y5 = g_OptionMenu->cursorY + f2;
            *intRect = {210, 248, 32, 32};
            *intRect2 = {fptosi(5.0f + x5), fptosi(3.0f + y5), 32, 32};
            // Its shadow, black at alpha * 100 / 128.
            int n6 = alpha * 5;
            DrawMenu2DSprite2(world().optionTexture, intRect2, intRect, 0, 0, 0, (n6 * 20) >> 7);
            DrawMenu2DSprite(world().optionTexture, Rect(fptosi(x5), fptosi(y5), 32, 32), intRect, alpha);
            world().optionSpin++;
            int optionSpin = world().optionSpin;
            if (optionSpin >= 0x107ac1 || optionSpin < 0)
                world().optionSpin = 0;
        }
        if (g_OptionMenu->mode)
            g_OptionMenu->timer++;
        else
            g_OptionMenu->timer = 0;
        if (!g_OptionMenu->helpOff)
        {
            DrawMenu2DSprite(world().optionTexture, Rect(80, 40, 170, 40), Rect(179, 280, 170, 40), alpha);
            GetMainMenuRightHelpWinLangOffset(out, out2, out3, out4);
            int x2 = fptosi(*out);
            int y = fptosi(*out2);
            MenuHelpWinDraw(x2, y, *out3, *out4, alpha);
            GetMainMenuRightHelpMsgLangOffset(mainMenuRightHelpMsgLangOffset, mainMenuRightHelpMsgLangOffset2);
            CommonMenuMes2->alpha = alpha;
            MenuTextureReload(CommonMenuMes2->fontTexture);
            int x3 = fptosi(*out + Float(*mainMenuRightHelpMsgLangOffset));
            DrawMenuClsMes(CommonMenuMes2, x3, fptosi(*out2 + Float(*mainMenuRightHelpMsgLangOffset2)));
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
        int atla = menuAtoraSel().part - 1;
        for (int i = 0; turn(i < 3); i++)
            atoraNameDrawFrame->savedTextVars[i] = AtoraNameMes->textVars[i];
        int y = fptosi(Float(menuAtoraSel().listY + 92) + 130.0f * Float(atla));
        int atraMsgNo;
        for (int line = 0; turn(line < 3); line++)
        {
            if (y >= 96 && y < 342)
            {
                Pointer<EditPartRecord> atoraInfo(SearchAtoraInfo(atla));
                if (atoraInfo)
                    atraMsgNo = GetAtraMsgNo(menuAtoraSel().village, atoraInfo->partNo);
                else
                    atraMsgNo = 999;
            }
            else
                atraMsgNo = 999;
            AtoraNameMes->textVars[line] = atraMsgNo;
            int msgLengthMenu = GetMsgLengthMenu(AtoraNameMes, atraMsgNo);
            if (!GetMenuLangFlag() && atraMsgNo == 1000)
                msgLengthMenu = GetMsgLengthCharaName(0) + 3;
            int x = fptosi(186.0f - 58.0f * (Float(msgLengthMenu) / 10.0f));
            if (GetMenuLangFlag() > 0)
            {
                if (atraMsgNo == 2001)
                    x += 6;
                if (atraMsgNo == 2002)
                    x += 8;
            }
            if (line >= 0 && line < 10)
            {
                AtoraNameMes->lines[line].x = x;
                AtoraNameMes->lines[line].y = y;
            }
            y = fptosi(Float(y) + 130.0f);
            atla++;
        }
        for (int i = 0; turn(i < 3); i++)
        {
            if (AtoraNameMes->textVars[i] ^ atoraNameDrawFrame->savedTextVars[i])
            {
                atoraNameMes().mesId = -1;
                ClsMes_MakeMesWin(AtoraNameMes, 210);
                break;
            }
        }
        int alpha = menuAtoraSel().plateAlpha;
        switch (int(menuAtoraSel().step))
        {
        case 7:
            alpha = 128 - (menuAtoraSel().frames << 1);
            if (alpha < 0)
                alpha = 0;
            break;
        case 8:
            alpha = 0;
            break;
        case 9:
            alpha = menuAtoraSel().frames << 1;
            if (alpha >= 129)
                alpha = 128;
            break;
        }
        atoraNameMes().alpha = alpha;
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
