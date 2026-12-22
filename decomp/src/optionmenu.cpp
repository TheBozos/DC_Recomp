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
        World &w = world();
        *Pointer<uint32_t>(frame + 0xac) = y4;
        *Pointer<uint32_t>(frame + 0xa8) = helpX;
        *Pointer<uint32_t>(frame + 0xa4) = helpY;
        int i = 0x293ec0 /* "\n" */;
        int i2 = frame + 0xb0;
        int i3 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int i4 = 0x293ef0;
        int i5 = frame + 0xe0;
        int i6 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad;
            i5 += 16;
        } while (turn(i6 > 0));
        int i7 = x4;
        int i8 = *Pointer<uint32_t>(frame + 0xac);
        for (int i9 = 0; turn(i9 < 12); i9++)
        {
            *Pointer<uint32_t>(frame + 0x110) = 0;
            *Pointer<uint32_t>(frame + 0x114) = 0;
            *Pointer<uint32_t>(frame + 0x118) = 210;
            *Pointer<uint32_t>(frame + 0x11c) = 24;
            *Pointer<uint32_t>(frame + 0x120) = 0;
            *Pointer<uint32_t>(frame + 0x124) = 0;
            *Pointer<uint32_t>(frame + 0x128) = 210;
            *Pointer<uint32_t>(frame + 0x12c) = 24;
            int n = *Pointer<uint32_t>(i9 * 4 + optionMenuDrawFrame.address + 176);
            if (n < 7)
            {
                *Pointer<uint32_t>(frame + 0x120) = 0;
                *Pointer<uint32_t>(frame + 0x124) = n * 24;
            }
            else
            {
                *Pointer<uint32_t>(frame + 0x120) = *Pointer<uint32_t>(frame + 0x128);
                int n2 = n - 7;
                *Pointer<uint32_t>(frame + 0x124) = n2 * 24;
            }
            *Pointer<uint32_t>(frame + 0x110) = i7;
            *Pointer<uint32_t>(frame + 0x114) = i8 + 1;
            DrawMenu2DSprite(w.optionTexture, frame + 0x110, frame + 0x120, alpha);
            int rowKinds = optionMenuDrawFrame->rowKinds[i9];
            if (rowKinds != 3)
            {
                if (rowKinds == 2 || rowKinds == 1 || !rowKinds)
                {
                    // Two choices: the chosen one (its value * 0x40 as the texture's x: 0 or 0x40) and the other.
                    int n2 = *Pointer<uint32_t>(i9 * 4 + 0x1da8a64) << 6;
                    *Pointer<uint32_t>(frame + 0x140) = n2;
                    *Pointer<uint32_t>(frame + 0x144) = rowKinds * 48 + 177;
                    *Pointer<uint32_t>(frame + 0x148) = 64;
                    *Pointer<uint32_t>(frame + 0x14c) = 24;
                    *Pointer<uint32_t>(frame + 0x130) = i7 + 238;
                    *Pointer<uint32_t>(frame + 0x134) = i8 + 1;
                    *Pointer<uint32_t>(frame + 0x138) = 64;
                    *Pointer<uint32_t>(frame + 0x13c) = 23;
                    DrawMenu2DSprite(w.optionTexture, frame + 0x130, frame + 0x140, alpha);
                    int n3 = 64;
                    if (n2 >= 64)
                        n3 = 0;
                    int n4 = (rowKinds << 1) + 1;
                    *Pointer<uint32_t>(frame + 0x160) = n3;
                    *Pointer<uint32_t>(frame + 0x164) = n4 * 24 + 177;
                    *Pointer<uint32_t>(frame + 0x168) = 64;
                    *Pointer<uint32_t>(frame + 0x16c) = 24;
                    *Pointer<uint32_t>(frame + 0x150) = i7 + 310;
                    *Pointer<uint32_t>(frame + 0x154) = i8 + 1;
                    *Pointer<uint32_t>(frame + 0x158) = 64;
                    *Pointer<uint32_t>(frame + 0x15c) = 23;
                    DrawMenu2DSprite(w.optionTexture, frame + 0x150, frame + 0x160, alpha);
                }
            }
            else
            {
                int i10 = 176;
                int i11 = i7 + 238;
                int n2 = *Pointer<uint32_t>(i9 * 4 + 0x1da8a64);
                for (int i12 = 0; turn(i12 < 3); i12++)
                {
                    int n3 = 160;
                    if (i12 == n2)
                        n3 = 128;
                    *Pointer<uint32_t>(frame + 0x180) = n3;
                    *Pointer<uint32_t>(frame + 0x184) = i10 + 1;
                    *Pointer<uint32_t>(frame + 0x188) = 32;
                    *Pointer<uint32_t>(frame + 0x18c) = 24;
                    *Pointer<uint32_t>(frame + 0x170) = i11;
                    *Pointer<uint32_t>(frame + 0x174) = i8 + 1;
                    *Pointer<uint32_t>(frame + 0x178) = 32;
                    *Pointer<uint32_t>(frame + 0x17c) = 23;
                    DrawMenu2DSprite(w.optionTexture, frame + 0x170, frame + 0x180, alpha);
                    i10 += 24;
                    i11 += 36;
                }
                int n3 = 0;
                if (n2 != 3)
                    n3 = 64;
                *Pointer<uint32_t>(frame + 0x1a0) = n3;
                *Pointer<uint32_t>(frame + 0x1a4) = 199;
                *Pointer<uint32_t>(frame + 0x1a8) = 64;
                *Pointer<uint32_t>(frame + 0x1ac) = 24;
                *Pointer<uint32_t>(frame + 0x190) = i11;
                *Pointer<uint32_t>(frame + 0x194) = i8 + 1;
                *Pointer<uint32_t>(frame + 0x198) = 64;
                *Pointer<uint32_t>(frame + 0x19c) = 23;
                DrawMenu2DSprite(w.optionTexture, frame + 0x190, frame + 0x1a0, alpha);
            }
            i8 += 30;
            if (i9 == 5)
            {
                i7 += 560;
                i8 = *Pointer<uint32_t>(frame + 0xac);
            }
        }
        *Pointer<uint32_t>(frame + 0x1c0) = 452;
        *Pointer<uint32_t>(frame + 0x1c4) = 226;
        *Pointer<uint32_t>(frame + 0x1c8) = 60;
        *Pointer<uint32_t>(frame + 0x1cc) = 29;
        *Pointer<uint32_t>(frame + 0x1b0) = *Pointer<uint32_t>(frame + 0xa8);
        *Pointer<uint32_t>(frame + 0x1b4) = *Pointer<uint32_t>(frame + 0xa4);
        *Pointer<uint32_t>(frame + 0x1b8) = 60;
        *Pointer<uint32_t>(frame + 0x1bc) = 29;
        DrawMenu2DSprite(w.optionTexture, frame + 0x1b0, frame + 0x1c0, alpha);
    }

    // void DrawOptionLRCur(int which, int alpha): the left or right arrow (0x2A2150's pair of x), at 0xB4.
    DC_FUNCTION(0x21e450, "DrawOptionLRCur__Fii", void, DrawOptionLRCur, (int which, int alpha))
    {
        Frame<0x40> frame;
        *Pointer<uint64_t>(frame + 0x38) = *Pointer<uint64_t>(0x2a2150);
        *Pointer<uint32_t>(frame + 0x20) = 416;
        *Pointer<uint32_t>(frame + 0x24) = (which << 5) + 256;
        *Pointer<uint32_t>(frame + 0x28) = 96;
        *Pointer<uint32_t>(frame + 0x2c) = 32;
        *Pointer<uint32_t>(frame + 0x10) = *Pointer<uint32_t>(which * 4 + (frame + 0) + 56);
        *Pointer<uint32_t>(frame + 0x14) = 180;
        *Pointer<uint32_t>(frame + 0x18) = 96;
        *Pointer<uint32_t>(frame + 0x1c) = 32;
        DrawMenu2DSprite(world().optionTexture, frame + 0x10, frame + 0x20, alpha);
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
        int n = g_OptionMenu->mode;
        if (n == 2)
        {
            if (int(g_OptionMenu->timer) < 25)
                return 0;
            ExitMenuOption();
            CommonMenuMes2->mesId = -1;
            return 1;
        }
        if (n == 1)
        {
            if (!*Pointer<int16_t>(0x1da8ac4))
            {
                ReadBG();
                if (!ReadBGSync())
                {
                    int i = 0x293f20;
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
                    int n2 = *Pointer<int16_t>(0x1da8ac6);
                    *Pointer<uint32_t>(frame + 0x44) = n2;
                    *Pointer<uint32_t>(frame + 0x50) = n2;
                    Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
                    *Pointer<uint32_t>(frame + 0x4c) = GetPackFile2(readBGFile->data, 0x29eb00 /* "option.img" */, 0);
                    CTextureManager_DeleteTextureBlock(TexManager, *Pointer<int16_t>(0x1da8ac6));
                    CTextureManager_CleanUpTextureList(TexManager);
                    CTextureManager_LoadTextureBlockEX(TexManager, -1, frame + 0x40);
                    world().optionTexture = CTextureManager_GetTexture2(TexManager, 0x29eb10 /* "option2" */, -1);
                    if (!g_OptionMenu->helpOff)
                    {
                        InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29eb18 /* "allmenu.mes" */, 0));
                        ClsMes_MakeMesWin(CommonMenuMes2, 350);
                    }
                    *Pointer<int16_t>(0x1da8ac4) = 1;
                }
            }
            if (!*Pointer<int16_t>(0x1da8ac4))
                return 0;
            if (int(g_OptionMenu->timer) < 13)
                return 0;
            g_OptionMenu->mode = 0;
            g_OptionMenu->timer = 0;
            return 0;
        }
        int n2 = g_OptionMenu->cursor;
        int n3 = *Pointer<uint32_t>(0x1da8a44);
        // L1/L2/R1/R2: to the other column (rows 1..6 and 7..12).
        if (CGamePad_Down(GamePad, 15))
            g_OptionMenu->cursor += g_OptionMenu->cursor / 10 - 1 < 6 ? 60 : -60;
        int n4 = *Pointer<uint32_t>(0x1da8a44);
        if (n4 == 1)
        {
            if (CGamePad_Down(GamePad, 16384))
            {
                *Pointer<uint32_t>(0x1da8a44) = 0;
                g_OptionMenu->cursor = g_OptionMenu->cursor / 10 - 1 < 6 ? 10 : 60;
            }
            if (CGamePad_Down(GamePad, 4096))
            {
                *Pointer<uint32_t>(0x1da8a44) = 0;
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
        else if (!n4)
        {
            if (CGamePad_Down(GamePad, 16384))
            {
                int n5 = g_OptionMenu->cursor / 10 - 1;
                if (n5 != 11 && n5 != 5)
                    g_OptionMenu->cursor += 10;
                else
                    *Pointer<uint32_t>(0x1da8a44) = 1;
            }
            if (CGamePad_Down(GamePad, 4096))
            {
                int n5 = g_OptionMenu->cursor / 10 - 1;
                if (n5 != 6 && n5)
                    g_OptionMenu->cursor -= 10;
                else
                    *Pointer<uint32_t>(0x1da8a44) = 1;
            }
            if (CGamePad_Down(GamePad, 8192))
            {
                g_OptionMenu->cursor++;
                int n5 = g_OptionMenu->cursor;
                if (n5 / 10 - 1 == 6)
                {
                    if (n5 % 10 == 4)
                        g_OptionMenu->cursor -= 64;
                }
                else if (n5 % 10 == 2)
                {
                    g_OptionMenu->cursor -= 2;
                    g_OptionMenu->cursor += 60;
                    if (g_OptionMenu->cursor / 10 - 1 >= 12)
                        g_OptionMenu->cursor -= 120;
                }
            }
            if (CGamePad_Down(GamePad, 32768))
            {
                int n5 = g_OptionMenu->cursor;
                if (n5 % 10)
                    g_OptionMenu->cursor = n5 - 1;
                else
                {
                    int n6 = n5 / 10 - 1;
                    if (!n6)
                        g_OptionMenu->cursor = 73;
                    else
                    {
                        g_OptionMenu->cursor += n6 < 6 ? 60 : -60;
                        g_OptionMenu->cursor++;
                    }
                }
            }
            // A choice past the row's (the choices of row 7's second column: 0..1 only... as the original keeps it).
            int n5 = g_OptionMenu->cursor;
            if (n5 / 10 - 1 != 6 && n5 % 10 >= 2)
                g_OptionMenu->cursor--;
            if (CGamePad_Down(GamePad, 64))
            {
                ComMenuSePlay(1);
                int n6 = g_OptionMenu->cursor;
                *Pointer<uint32_t>(((n6 / 10) << 2) + kValues) = n6 % 10;
            }
        }
        if (n2 != g_OptionMenu->cursor || n3 != *Pointer<uint32_t>(0x1da8a44))
            ComMenuSePlay(0);
        if (CGamePad_Down(GamePad, 32))
        {
            g_OptionMenu->mode = 2;
            g_OptionMenu->timer = 0;
            ComMenuSePlay(2);
        }
        int n5 = g_OptionMenu->cursor / 10 + 349;
        if (*Pointer<uint32_t>(0x1da8a44) == 1)
            n5 = 369;
        if (CommonMenuMes2->mesId == n5)
            return 0;
        ClsMes_MakeMesWin(CommonMenuMes2, n5);
        return 0;
    }

    // void DrawMenuOption(): with the options loaded, their frame, their table (sliding in: x eased by a quarter of
    // the way each frame, its alpha by the mode's fade), the arrows, the cursor (eased to its row's place, a box of
    // four corners breathing with a 30-frame counter, and a spinning mark) and, unless off, the help window and its
    // message.
    DC_FUNCTION(0x21f2b0, "DrawMenuOption__Fv", void, DrawMenuOption, ())
    {
        Frame<0x1b0> frame;
        World &w = world();
        setbilinear(0);
        if (!*Pointer<int16_t>(0x1da8ac4))
            return;
        MenuTextureReload(*Pointer<int16_t>(0x1da8ac6));
        int n = 128;
        int n2 = g_OptionMenu->mode;
        if (n2)
        {
            if (n2 == 2)
            {
                int n3 = g_OptionMenu->timer;
                n = 128 - n3 * 7;
            }
            else if (n2 == 1)
            {
                int n3 = g_OptionMenu->timer;
                n = n3 * 7;
            }
        }
        if (n >= 128)
            n = 128;
        if (n <= 0)
            n = 0;
        // 0..5, -0x1A8 for the second column.
        int n3 = g_OptionMenu->cursor;
        int n4 = n3 / 10 - 1;
        int n5 = n3 % 10;
        Float f2 = g_OptionMenu->tableX;
        Float f3 = f2 + (Float(n4 < 6 ? 136 : -424) - f2) / 4.0f;
        g_OptionMenu->tableX = f3;
        int fptosi2 = fptosi(f3);
        OptionMenuDraw(fptosi2, 90, 430, 290, n);
        int n6 = 1;
        if (fptosi2 < -144)
            n6 = 0;
        DrawOptionLRCur(n6, n);
        int n7;
        int n8;
        if (*Pointer<uint32_t>(0x1da8a44) == 1)
        {
            n7 = 402;
            n8 = 294;
        }
        else
        {
            int n9 = n5 * 9;
            n7 = (n9 << 3) - n5 + 348;
            if (n4 == 6)
            {
                if (n5 == 3)
                    n7 = 456;
                else
                    n7 = (n9 << 2) + 348;
            }
            int n10;
            if (n4 < 6)
                n10 = n4 * 15;
            else
            {
                int n11 = n4 - 6;
                n10 = n11 * 15;
            }
            n8 = (n10 << 1) + 90;
        }
        Float f4 = g_OptionMenu->cursorX;
        g_OptionMenu->cursorX = f4 + (Float(n7) - f4) / 4.0f;
        Float f5 = g_OptionMenu->cursorY;
        g_OptionMenu->cursorY = f5 + (Float(n8) - f5) / 4.0f;
        int n9;
        if (*Pointer<uint32_t>(0x1da8a44) == 1)
            n9 = 64;
        else
        {
            n9 = 60;
            if (n4 == 6 && n5 != 3)
                n9 = 36;
        }
        int n10 = g_OptionMenu->mode;
        if (n10 != 2 && n10 != 1)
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
            Float f6 = 0.2f * Float(w.optionBlink);
            int fptosi3 = fptosi(Float(n7 + 20) + f6);
            int fptosi4 = fptosi(Float(n8 - 9) + f6);
            int fptosi5 = fptosi(Float(n7 + 20 + n9) - f6);
            int fptosi6 = fptosi(Float(n8 + 17) - f6);
            *Pointer<Quad>(frame + 0xb0) = *Pointer<Quad>(0x293f50);
            int n11 = *Pointer<uint32_t>(frame + 0xbc);
            int n12 = *Pointer<uint32_t>(frame + 0xb8);
            int n13 = *Pointer<uint32_t>(frame + 0xb4);
            *Pointer<uint32_t>(frame + 0xe0) = *Pointer<uint32_t>(frame + 0xb0);
            *Pointer<uint32_t>(frame + 0xe4) = n13;
            *Pointer<uint32_t>(frame + 0xe8) = n12;
            *Pointer<uint32_t>(frame + 0xec) = n11;
            *Pointer<uint32_t>(frame + 0xd0) = fptosi3;
            *Pointer<uint32_t>(frame + 0xd4) = fptosi4;
            *Pointer<uint32_t>(frame + 0xd8) = n12;
            *Pointer<uint32_t>(frame + 0xdc) = n11;
            DrawMenu2DSprite(w.optionTexture, frame + 0xd0, frame + 0xe0, n);
            int n14 = *Pointer<uint32_t>(frame + 0xb0) + n12;
            *Pointer<uint32_t>(frame + 0x100) = n14;
            *Pointer<uint32_t>(frame + 0x104) = n13;
            *Pointer<uint32_t>(frame + 0x108) = n12;
            *Pointer<uint32_t>(frame + 0x10c) = n11;
            *Pointer<uint32_t>(frame + 0xf0) = fptosi5;
            *Pointer<uint32_t>(frame + 0xf4) = fptosi4;
            *Pointer<uint32_t>(frame + 0xf8) = n12;
            *Pointer<uint32_t>(frame + 0xfc) = n11;
            DrawMenu2DSprite(w.optionTexture, frame + 0xf0, frame + 0x100, n);
            int n15 = n13 + n11;
            *Pointer<uint32_t>(frame + 0x120) = *Pointer<uint32_t>(frame + 0xb0);
            *Pointer<uint32_t>(frame + 0x124) = n15;
            *Pointer<uint32_t>(frame + 0x128) = n12;
            *Pointer<uint32_t>(frame + 0x12c) = n11;
            *Pointer<uint32_t>(frame + 0x110) = fptosi3;
            *Pointer<uint32_t>(frame + 0x114) = fptosi6;
            *Pointer<uint32_t>(frame + 0x118) = n12;
            *Pointer<uint32_t>(frame + 0x11c) = n11;
            DrawMenu2DSprite(w.optionTexture, frame + 0x110, frame + 0x120, n);
            *Pointer<uint32_t>(frame + 0x140) = n14;
            *Pointer<uint32_t>(frame + 0x144) = n15;
            *Pointer<uint32_t>(frame + 0x148) = n12;
            *Pointer<uint32_t>(frame + 0x14c) = n11;
            *Pointer<uint32_t>(frame + 0x130) = fptosi5;
            *Pointer<uint32_t>(frame + 0x134) = fptosi6;
            *Pointer<uint32_t>(frame + 0x138) = n12;
            *Pointer<uint32_t>(frame + 0x13c) = n11;
            DrawMenu2DSprite(w.optionTexture, frame + 0x130, frame + 0x140, n);
            w.optionBlink++;
            int optionBlink = w.optionBlink;
            if (optionBlink < 0)
                w.optionBlink = 0;
            else if (optionBlink >= 30)
                w.optionBlink = 0;
            // The mark, circling the cursor (7 by 5) with the spin counter.
            Float f7 = 7.0f * cosf(0.08055366f * Float(w.optionSpin));
            Float f8 = g_OptionMenu->cursorX + f7;
            Float f9 = 5.0f * sinf(0.116355285f * Float(w.optionSpin));
            Float f10 = g_OptionMenu->cursorY + f9;
            *Pointer<uint32_t>(frame + 0xc0) = 210;
            *Pointer<uint32_t>(frame + 0xc4) = 248;
            *Pointer<uint32_t>(frame + 0xc8) = 32;
            *Pointer<uint32_t>(frame + 0xcc) = 32;
            *Pointer<uint32_t>(frame + 0x150) = fptosi(5.0f + f8);
            *Pointer<uint32_t>(frame + 0x154) = fptosi(3.0f + f10);
            *Pointer<uint32_t>(frame + 0x158) = 32;
            *Pointer<uint32_t>(frame + 0x15c) = 32;
            // Its shadow, black at alpha * 100 / 128.
            int n16 = n * 5;
            DrawMenu2DSprite2(w.optionTexture, frame + 0x150, frame + 0xc0, 0, 0, 0, (n16 * 20) >> 7);
            *Pointer<uint32_t>(frame + 0x160) = fptosi(f8);
            *Pointer<uint32_t>(frame + 0x164) = fptosi(f10);
            *Pointer<uint32_t>(frame + 0x168) = 32;
            *Pointer<uint32_t>(frame + 0x16c) = 32;
            DrawMenu2DSprite(w.optionTexture, frame + 0x160, frame + 0xc0, n);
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
            *Pointer<uint32_t>(frame + 0x180) = 179;
            *Pointer<uint32_t>(frame + 0x184) = 280;
            *Pointer<uint32_t>(frame + 0x188) = 170;
            *Pointer<uint32_t>(frame + 0x18c) = 40;
            *Pointer<uint32_t>(frame + 0x170) = 80;
            *Pointer<uint32_t>(frame + 0x174) = 40;
            *Pointer<uint32_t>(frame + 0x178) = 170;
            *Pointer<uint32_t>(frame + 0x17c) = 40;
            DrawMenu2DSprite(w.optionTexture, frame + 0x170, frame + 0x180, n);
            GetMainMenuRightHelpWinLangOffset(frame + 0x198, frame + 0x19c, frame + 0x1a0, frame + 0x1a4);
            int fptosi3 = fptosi(asFloat(*Pointer<uint32_t>(frame + 0x198)));
            int fptosi4 = fptosi(asFloat(*Pointer<uint32_t>(frame + 0x19c)));
            MenuHelpWinDraw(fptosi3, fptosi4, asFloat(*Pointer<uint32_t>(frame + 0x1a0)), asFloat(*Pointer<uint32_t>(frame + 0x1a4)), n);
            GetMainMenuRightHelpMsgLangOffset(frame + 0x1a8, frame + 0x1ac);
            CommonMenuMes2->alpha = n;
            MenuTextureReload(CommonMenuMes2->fontTexture);
            int fptosi5 = fptosi(asFloat(*Pointer<uint32_t>(frame + 0x198)) + Float(int(*Pointer<uint32_t>(frame + 0x1a8))));
            DrawMenuClsMes(CommonMenuMes2, fptosi5, fptosi(asFloat(*Pointer<uint32_t>(frame + 0x19c)) + Float(int(*Pointer<uint32_t>(frame + 0x1ac)))));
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
            *Pointer<uint32_t>(i * 4 + 0x1da8a64) = 0;
            i++;
        }
    }

    // PrevOptionSetFunc(): a leaf (no calls).
    DC_FUNCTION(0x21e960, "PrevOptionSetFunc__Fv", void, PrevOptionSetFunc, ())
    {
        for (int i = 0; turn(i < 12); i++)
            *Pointer<uint32_t>(i * 4 + 0x1da8a64) = g_OptionMenu->backup[i];
    }
}
