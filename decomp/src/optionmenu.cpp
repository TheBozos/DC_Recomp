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
        Pointer<IntRect> dest(frame + 0x110);
        Pointer<IntRect> source(frame + 0x120);
        World &w = world();
        values[43] = y;
        values[42] = helpX;
        values[41] = helpY;
        copyBlock(AddressOf(optionMenuDrawFrame, rowNames[0]), "\n", 48, 16);
        copyBlock(AddressOf(optionMenuDrawFrame, rowKinds[0]), 0x293ef0, 48, 16);
        int x2 = x;
        int i = values[43];
        for (int rowKind = 0; turn(rowKind < 12); rowKind++)
        {
            *dest = {0, 0, 210, 24};
            *source = {0, 0, 210, 24};
            int rowName = optionMenuDrawFrame->rowNames[rowKind];
            if (rowName < 7)
            {
                source->x = 0;
                source->y = rowName * 24;
            }
            else
            {
                source->x = source->w;
                source->y = (rowName - 7) * 24;
            }
            dest->x = x2;
            dest->y = i + 1;
            DrawMenu2DSprite(w.optionTexture, dest, source, alpha);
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
                    int picture = (rowKinds << 1) + 1;
                    DrawMenu2DSprite(w.optionTexture, Rect(x2 + 310, i + 1, 64, 23), Rect(x4, picture * 24 + 177, 64, 24), alpha);
                }
            }
            else
            {
                int i2 = 176;
                int x3 = x2 + 238;
                int setting = *Pointer<uint32_t>(rowKind * 4 + AddressOf(g_OptionMenu, menuCursorFlag).address);
                for (int i3 = 0; turn(i3 < 3); i3++)
                {
                    int x4 = 160;
                    if (i3 == setting)
                        x4 = 128;
                    DrawMenu2DSprite(w.optionTexture, Rect(x3, i + 1, 32, 23), Rect(x4, i2 + 1, 32, 24), alpha);
                    i2 += 24;
                    x3 += 36;
                }
                int x4 = 0;
                if (setting != 3)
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
        setAll(values, {32, 520});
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
        if (g_OptionMenu->mode == 2)
        {
            if (int(g_OptionMenu->timer) < 25)
                return 0;
            ExitMenuOption();
            CommonMenuMes2->mesId = -1;
            return 1;
        }
        if (g_OptionMenu->mode == 1)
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
                    values[3] = GetPackFile2(readBGFile->data, "option.img", 0);
                    CTextureManager_DeleteTextureBlock(TexManager, int16_t(g_OptionMenu->textureBlock));
                    CTextureManager_CleanUpTextureList(TexManager);
                    CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
                    world().optionTexture = CTextureManager_GetTexture2(TexManager, "option2", -1).address;
                    if (!g_OptionMenu->helpOff)
                    {
                        InitMenuMesSet(0, GetPackFile2(readBGFile->data, "allmenu.mes", 0));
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
        int onDefault = g_OptionMenu->onDefault;
        // L1/L2/R1/R2: to the other column (rows 1..6 and 7..12).
        if (CGamePad_Down(GamePad, 15))
            g_OptionMenu->cursor += g_OptionMenu->cursor / 10 - 1 < 6 ? 60 : -60;
        if (g_OptionMenu->onDefault == 1)
        {
            if (CGamePad_Down(GamePad, 16384))
            {
                g_OptionMenu->onDefault = 0;
                g_OptionMenu->cursor = g_OptionMenu->cursor / 10 - 1 < 6 ? 10 : 60;
            }
            if (CGamePad_Down(GamePad, 4096))
            {
                g_OptionMenu->onDefault = 0;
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
        else if (!g_OptionMenu->onDefault)
        {
            if (CGamePad_Down(GamePad, 16384))
            {
                int cursor2 = g_OptionMenu->cursor / 10 - 1;
                if (cursor2 != 11 && cursor2 != 5)
                    g_OptionMenu->cursor += 10;
                else
                    g_OptionMenu->onDefault = 1;
            }
            if (CGamePad_Down(GamePad, 4096))
            {
                int cursor2 = g_OptionMenu->cursor / 10 - 1;
                if (cursor2 != 6 && cursor2)
                    g_OptionMenu->cursor -= 10;
                else
                    g_OptionMenu->onDefault = 1;
            }
            if (CGamePad_Down(GamePad, 8192))
            {
                g_OptionMenu->cursor++;
                if (g_OptionMenu->cursor / 10 - 1 == 6)
                {
                    if (g_OptionMenu->cursor % 10 == 4)
                        g_OptionMenu->cursor -= 64;
                }
                else if (g_OptionMenu->cursor % 10 == 2)
                {
                    g_OptionMenu->cursor -= 2;
                    g_OptionMenu->cursor += 60;
                    if (g_OptionMenu->cursor / 10 - 1 >= 12)
                        g_OptionMenu->cursor -= 120;
                }
            }
            if (CGamePad_Down(GamePad, 32768))
            {
                if (g_OptionMenu->cursor % 10)
                    g_OptionMenu->cursor--;
                else
                {
                    int line = g_OptionMenu->cursor / 10 - 1;
                    if (!line)
                        g_OptionMenu->cursor = 73;
                    else
                    {
                        g_OptionMenu->cursor += line < 6 ? 60 : -60;
                        g_OptionMenu->cursor++;
                    }
                }
            }
            // A choice past the row's (the choices of row 7's second column: 0..1 only... as the original keeps it).
            if (g_OptionMenu->cursor / 10 - 1 != 6 && g_OptionMenu->cursor % 10 >= 2)
                g_OptionMenu->cursor--;
            if (CGamePad_Down(GamePad, 64))
            {
                ComMenuSePlay(1);
                *Pointer<uint32_t>(((g_OptionMenu->cursor / 10) << 2) + kValues) = g_OptionMenu->cursor % 10;
            }
        }
        if (cursor != g_OptionMenu->cursor || onDefault != g_OptionMenu->onDefault)
            ComMenuSePlay(0);
        if (CGamePad_Down(GamePad, 32))
        {
            g_OptionMenu->mode = 2;
            g_OptionMenu->timer = 0;
            ComMenuSePlay(2);
        }
        int mesId = g_OptionMenu->cursor / 10 + 349;
        if (g_OptionMenu->onDefault == 1)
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
        Pointer<IntRect> source(frame + 0xc0);
        Pointer<IntRect> dest(frame + 0x150);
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
        if (g_OptionMenu->mode)
        {
            if (g_OptionMenu->mode == 2)
            {
                alpha = 128 - g_OptionMenu->timer * 7;
            }
            else if (g_OptionMenu->mode == 1)
            {
                alpha = g_OptionMenu->timer * 7;
            }
        }
        if (alpha >= 128)
            alpha = 128;
        if (alpha <= 0)
            alpha = 0;
        // 0..5, -0x1A8 for the second column.
        int line = g_OptionMenu->cursor / 10 - 1;
        int choice = g_OptionMenu->cursor % 10;
        Float tableX = g_OptionMenu->tableX;
        tableX = tableX + (Float(line < 6 ? 136 : -424) - tableX) / 4.0f;
        g_OptionMenu->tableX = tableX;
        int x = fptosi(tableX);
        OptionMenuDraw(x, 90, 430, 290, alpha);
        int which = 1;
        if (x < -144)
            which = 0;
        DrawOptionLRCur(which, alpha);
        int targetX;
        int targetY;
        if (g_OptionMenu->onDefault == 1)
        {
            targetX = 402;
            targetY = 294;
        }
        else
        {
            int lineOffset = choice * 9;
            targetX = (lineOffset << 3) - choice + 348;
            if (line == 6)
            {
                if (choice == 3)
                    targetX = 456;
                else
                    targetX = (lineOffset << 2) + 348;
            }
            if (line < 6)
                lineOffset = line * 15;
            else
            {
                lineOffset = (line - 6) * 15;
            }
            targetY = (lineOffset << 1) + 90;
        }
        Float cursorX = g_OptionMenu->cursorX;
        g_OptionMenu->cursorX = cursorX + (Float(targetX) - cursorX) / 4.0f;
        Float cursorY = g_OptionMenu->cursorY;
        g_OptionMenu->cursorY = cursorY + (Float(targetY) - cursorY) / 4.0f;
        int boxW;
        if (g_OptionMenu->onDefault == 1)
            boxW = 64;
        else
        {
            boxW = 60;
            if (line == 6 && choice != 3)
                boxW = 36;
        }
        int mode = g_OptionMenu->mode;
        if (mode != 2 && mode != 1)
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
            x = fptosi(Float(targetX + 20) + optionBlink);
            int y = fptosi(Float(targetY - 9) + optionBlink);
            int x2 = fptosi(Float(targetX + 20 + boxW) - optionBlink);
            int y2 = fptosi(Float(targetY + 17) - optionBlink);
            setAll(values, {178, 248, 16, 16});
            int h = values[3];
            int w = values[2];
            int y3 = values[1];
            DrawMenu2DSprite(world().optionTexture, Rect(x, y, w, h), Rect(values[0], y3, w, h), alpha);
            int x3 = values[0] + w;
            DrawMenu2DSprite(world().optionTexture, Rect(x2, y, w, h), Rect(x3, y3, w, h), alpha);
            y = y3 + h;
            DrawMenu2DSprite(world().optionTexture, Rect(x, y2, w, h), Rect(values[0], y, w, h), alpha);
            DrawMenu2DSprite(world().optionTexture, Rect(x2, y2, w, h), Rect(x3, y, w, h), alpha);
            world().optionBlink++;
            int optionBlink2 = world().optionBlink;
            if (optionBlink2 < 0)
                world().optionBlink = 0;
            else if (optionBlink2 >= 30)
                world().optionBlink = 0;
            // The mark, circling the g_OptionMenu->cursor (7 by 5) with the spin counter.
            Float sway = 7.0f * cosf(0.08055366f * Float(world().optionSpin));
            Float x4 = g_OptionMenu->cursorX + sway;
            sway = 5.0f * sinf(0.116355285f * Float(world().optionSpin));
            Float y4 = g_OptionMenu->cursorY + sway;
            *source = {210, 248, 32, 32};
            *dest = {fptosi(5.0f + x4), fptosi(3.0f + y4), 32, 32};
            // Its shadow, black at alpha * 100 / 128.
            DrawMenu2DSprite2(world().optionTexture, dest, source, 0, 0, 0, (alpha * 5 * 20) >> 7);
            DrawMenu2DSprite(world().optionTexture, Rect(fptosi(x4), fptosi(y4), 32, 32), source, alpha);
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
            x = fptosi(*out);
            int y = fptosi(*out2);
            MenuHelpWinDraw(x, y, *out3, *out4, alpha);
            GetMainMenuRightHelpMsgLangOffset(mainMenuRightHelpMsgLangOffset, mainMenuRightHelpMsgLangOffset2);
            CommonMenuMes2->alpha = alpha;
            MenuTextureReload(CommonMenuMes2->fontTexture);
            x = fptosi(*out + Float(*mainMenuRightHelpMsgLangOffset));
            DrawMenuClsMes(CommonMenuMes2, x, fptosi(*out2 + Float(*mainMenuRightHelpMsgLangOffset2)));
        }
        setbilinear(1);
    }

    // AtoraNameDraw(int): it calls MenuTextureReload, fptosi, SearchAtoraInfo, GetAtraMsgNo, GetMsgLengthMenu,
    // GetMenuLangFlag, GetMsgLengthCharaName, ClsMes::MakeMesWin and others.
    DC_FUNCTION(0x21dc60, "AtoraNameDraw__Fi", void, AtoraNameDraw, (int unused))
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
        for (int i = 0; turn(i < 12); i++)
            *Pointer<uint32_t>(i * 4 + AddressOf(g_OptionMenu, menuCursorFlag).address) = 0;
        optionMenu().minimapMode = 1;
    }

    // PrevOptionSetFunc(): a leaf (no calls).
    DC_FUNCTION(0x21e960, "PrevOptionSetFunc__Fv", void, PrevOptionSetFunc, ())
    {
        for (int i = 0; turn(i < 12); i++)
            *Pointer<uint32_t>(i * 4 + AddressOf(g_OptionMenu, menuCursorFlag).address) = g_OptionMenu->backup[i];
    }
}
