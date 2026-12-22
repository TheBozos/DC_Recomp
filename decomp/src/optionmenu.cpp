// The main menu's options: their keys (MenuOptionKey), their table (OptionMenuDraw), the left/right cursor
// (DrawOptionLRCur) and the whole screen (DrawMenuOption). What they keep in globals (the options' texture and the
// cursor's two animation counters, each with its first-call byte) left guest RAM for the native world (world.h:
// option...); these are its only readers and writers. The options' own state (0x1DA8A40.., below kB) stays in guest
// memory.
#include "dc/decomp/functions.h"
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
        constexpr uint32_t kA = 0x1da0000, kB = 0x1db0000; // the upper halves the original loads into at (r1)
        // The options' state, as kB's (signed) low halves.
        constexpr uint32_t kHelpOff = 0x8a40, kColumn = 0x8a44, kCursor = 0x8a4c, kMode = 0x8a50, kTimer = 0x8a54,
                           kCursorX = 0x8a58, kCursorY = 0x8a5c, kScroll = 0x8a60, kLoaded = 0x8ac4,
                           kTextureId = 0x8ac6;
        constexpr uint32_t kValues = 0x1da8a60; // the options' values, a word each (index cursor / 10)
        constexpr uint32_t kPad = 0x1cbc540, kTextures = 0x1c75870, kMes = 0x1da2350;
        constexpr uint32_t kSprite = 0x22cf20, kSpriteRGB = 0x22cf90, kReadBG = 0x13ece0, kReadBGSync = 0x13ee30,
                           kGetReadBGFile = 0x13ec60, kGetPackFile = 0x13f720, kDeleteTextureBlock = 0x133700,
                           kTextureBlockSync = 0x133a60, kLoadTextureBlockEX = 0x1340c0, kGetTexture = 0x1312d0,
                           kInitMenuMesSet = 0x22c140, kMakeMesWin = 0x150550, kPadPushed = 0x12b870,
                           kSePlay = 0x22cef0, kOptionLeave = 0x21e780, kInitOptionFlag = 0x21e910,
                           kPrevOptionSetFunc = 0x21e960, kFptosi = 0x1110b0, kCosf = 0x11d6b0, kSinf = 0x11d8a0,
                           kMenuDrawMode = 0x15bc10, kMenuWindow = 0x22d0e0, kOptionMenuDraw = 0x21e020,
                           kDrawOptionLRCur = 0x21e450, kHelpWinOffset = 0x22e310, kHelpWindow = 0x217a60,
                           kHelpMsgOffset = 0x22e3c0, kDrawMenuClsMes = 0x22cea0;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint64_t sh(int16_t v) { return static_cast<uint64_t>(static_cast<int64_t>(v)); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t lo(uint32_t base, uint32_t low)
        {
            return base + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(low)));
        }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &wA(const Call &call, uint32_t low) { call.ctx->r[1].ud[0] = kA; return word(call, lo(kA, low)); }
        uint32_t &wB(const Call &call, uint32_t low) { call.ctx->r[1].ud[0] = kB; return word(call, lo(kB, low)); }
        int16_t &hB(const Call &call, uint32_t low)
        {
            call.ctx->r[1].ud[0] = kB;
            return *Ptr<int16_t>{call.ram, lo(kB, low)};
        }
        uint32_t &stack(const Call &call, uint32_t off) { return word(call, call.sp() + off); }
        void load128(const Call &call, int n, uint32_t a)
        {
            for (uint32_t i = 0; i < 4; ++i)
                call.ctx->r[n].uw[i] = word(call, a + i * 4);
        }
        void store128(const Call &call, uint32_t a, int n)
        {
            for (uint32_t i = 0; i < 4; ++i)
                word(call, a + i * 4) = call.ctx->r[n].uw[i];
        }
        void pad(const Call &call, uint32_t buttons)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = buttons;
        }
        void mes(const Call &call)
        {
            call.ctx->r[2].ud[0] = kA;
            call.ctx->r[4].ud[0] = sx(kMes);
        }
        void textures(const Call &call)
        {
            call.ctx->r[2].ud[0] = 0x1c70000;
            call.ctx->r[4].ud[0] = sx(kTextures);
        }
        // hi, lo = register a / register b (signed; b is 10 here, never 0).
        void div(const Call &call, int a, int b)
        {
            bozo::div(call.ctx->hi, call.ctx->lo, call.ctx->r[a].uw[0], call.ctx->r[b].uw[0]);
        }
        // a0 the options' texture, a1/a2 the screen and texture rectangles at sp + a, sp + b, a3 alpha (register).
        void sprite(const Call &call, uint32_t screen, uint32_t texture, int alpha)
        {
            auto &r = call.ctx->r;
            r[4].ud[0] = sx(world().optionTexture);
            r[5].ud[0] = sx(call.sp() + screen);
            r[6].ud[0] = sx(call.sp() + texture);
            r[7] = r[alpha];
        }
        void rect(const Call &call, uint32_t off, uint32_t x, uint32_t y, uint32_t w, uint32_t h)
        {
            stack(call, off) = x, stack(call, off + 4) = y, stack(call, off + 8) = w, stack(call, off + 12) = h;
        }
        // v0 = register s * 24 (as shifts and an add).
        void times24(const Call &call, int s)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = sx(r[s].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[s].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
        }
        // Three quads from a (the original's lq/sq) to sp + to, a do-while with its back edge checkpointed.
        bool copy3(const Call &call, uint32_t from, uint32_t to, uint32_t head, bool resumed)
        {
            auto &r = call.ctx->r;
            if (!resumed)
            {
                r[2].ud[0] = 0x290000;
                r[6].ud[0] = sx(from);
                r[5].ud[0] = sx(call.sp() + to);
                r[3].ud[0] = 3;
            }
            for (;;)
            {
                load128(call, 2, r[6].uw[0]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 1);
                store128(call, r[5].uw[0], 2);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    return false;
                if (call.checkpoint(32, head))
                    return true;
            }
        }
    }

    // void OptionMenuDraw(int x, int y, int helpX, int helpY, int alpha): the options' twelve rows (two columns of
    // six, 0x1E apart, the second 0x230 right): each its name (from 0x293EC0's table: row 0..6 of the first strip
    // of names, else the second), and by its kind (0x293EF0's table) its value: 0..2, two choices (0x40 wide, the
    // chosen one bright); 3, three (0x20 wide, the chosen one dimmer) and a fourth box; then the help's frame.
    DC_FUNCTION(0x21e020, "OptionMenuDraw__Fiiiii", void, OptionMenuDraw, (int x, int y, int helpX, int helpY, int alpha))
    {
        Frame<0x1d0> frame;
        World &w = world();
        *Pointer<uint32_t>(frame + 0xac) = y;
        *Pointer<uint32_t>(frame + 0xa8) = helpX;
        *Pointer<uint32_t>(frame + 0xa4) = helpY;
        int i = 0x293ec0;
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
            Quad quad2 = *Pointer<Quad>(i4);
            i4 += 16;
            i6--;
            *Pointer<Quad>(i5) = quad2;
            i5 += 16;
        } while (turn(i6 > 0));
        int i7 = x;
        int i8 = *Pointer<uint32_t>(frame + 0xac);
        int n11;
        for (int i9 = 0; turn(i9 < 12); i9++)
        {
            *Pointer<uint32_t>(frame + 0x110) = 0;
            int n = frame + 0x114;
            *Pointer<uint32_t>(n) = 0;
            *Pointer<uint32_t>(frame + 0x118) = 210;
            *Pointer<uint32_t>(frame + 0x11c) = 24;
            *Pointer<uint32_t>(frame + 0x120) = 0;
            int n2 = frame + 0x124;
            *Pointer<uint32_t>(n2) = 0;
            int n3 = frame + 0x128;
            *Pointer<uint32_t>(n3) = 210;
            *Pointer<uint32_t>(frame + 0x12c) = 24;
            int n4 = i9 << 2;
            int n5 = *Pointer<uint32_t>(n4 + (frame + 0) + 176);
            if (n5 < 7)
            {
                *Pointer<uint32_t>(frame + 0x120) = 0;
                *Pointer<uint32_t>(n2) = n5 * 24;
            }
            else
            {
                *Pointer<uint32_t>(frame + 0x120) = *Pointer<uint32_t>(n3);
                int n6 = n5 - 7;
                *Pointer<uint32_t>(n2) = n6 * 24;
            }
            *Pointer<uint32_t>(frame + 0x110) = i7;
            *Pointer<uint32_t>(n) = i8 + 1;
            DrawMenu2DSprite(w.optionTexture, frame + 0x110, frame + 0x120, alpha);
            int rowKinds = Pointer<OptionMenuDrawFrame>(n4 + (frame + 0))->rowKinds[0];
            if (rowKinds != 3)
            {
                if (rowKinds == 2 || rowKinds == 1 || !rowKinds)
                {
                    // Two choices: the chosen one (its value * 0x40 as the texture's x: 0 or 0x40) and the other.
                    int n7 = *Pointer<uint32_t>(n4 + 0x1da8a64) << 6;
                    *Pointer<uint32_t>(frame + 0x140) = n7;
                    *Pointer<uint32_t>(frame + 0x144) = rowKinds * 48 + 177;
                    *Pointer<uint32_t>(frame + 0x148) = 64;
                    *Pointer<uint32_t>(frame + 0x14c) = 24;
                    *Pointer<uint32_t>(frame + 0x130) = i7 + 238;
                    *Pointer<uint32_t>(frame + 0x134) = i8 + 1;
                    *Pointer<uint32_t>(frame + 0x138) = 64;
                    *Pointer<uint32_t>(frame + 0x13c) = 23;
                    DrawMenu2DSprite(w.optionTexture, frame + 0x130, frame + 0x140, alpha);
                    int n8 = 64;
                    if (n7 >= 64)
                        n8 = 0;
                    int n9 = (rowKinds << 1) + 1;
                    *Pointer<uint32_t>(frame + 0x160) = n8;
                    *Pointer<uint32_t>(frame + 0x164) = n9 * 24 + 177;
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
                int n10 = *Pointer<uint32_t>(n4 + 0x1da8a64);
                for (int i12 = 0; turn(i12 < 3); i12++)
                {
                    n11 = 160;
                    if (i12 == n10)
                        n11 = 128;
                    *Pointer<uint32_t>(frame + 0x180) = n11;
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
                int n12 = 0;
                if (n10 != 3)
                    n12 = 64;
                *Pointer<uint32_t>(frame + 0x1a0) = n12;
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
        *Pointer<uint32_t>(frame + 0x10) = *Pointer<uint32_t>((which << 2) + (frame + 0) + 56);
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
        int n = *Pointer<uint32_t>(0x1da8a50);
        if (n == 2)
        {
            if (int(*Pointer<uint32_t>(0x1da8a54)) < 25)
                return 0;
            ExitMenuOption();
            *Pointer<uint32_t>(0x1da3a0c) = -1;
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
                    *Pointer<uint32_t>(frame + 0x4c) = GetPackFile2(readBGFile->data, 0x29eb00, 0);
                    CTextureManager_DeleteTextureBlock(kTextures, *Pointer<int16_t>(0x1da8ac6));
                    CTextureManager_CleanUpTextureList(kTextures);
                    CTextureManager_LoadTextureBlockEX(kTextures, -1, frame + 0x40);
                    world().optionTexture = CTextureManager_GetTexture2(kTextures, 0x29eb10, -1);
                    if (!*Pointer<uint32_t>(0x1da8a40))
                    {
                        InitMenuMesSet(0, GetPackFile2(readBGFile->data, 0x29eb18, 0));
                        ClsMes_MakeMesWin(kMes, 350);
                    }
                    *Pointer<int16_t>(0x1da8ac4) = 1;
                }
            }
            if (!*Pointer<int16_t>(0x1da8ac4))
                return 0;
            if (int(*Pointer<uint32_t>(0x1da8a54)) < 13)
                return 0;
            *Pointer<uint32_t>(0x1da8a50) = 0;
            *Pointer<uint32_t>(0x1da8a54) = 0;
            return 0;
        }
        int n3 = *Pointer<uint32_t>(0x1da8a4c);
        int n4 = *Pointer<uint32_t>(0x1da8a44);
        // L1/L2/R1/R2: to the other column (rows 1..6 and 7..12).
        if (CGamePad_Down(kPad, 15))
            *Pointer<uint32_t>(0x1da8a4c) += int(*Pointer<uint32_t>(0x1da8a4c)) / 10 - 1 < 6 ? 60 : -60;
        int n5 = *Pointer<uint32_t>(0x1da8a44);
        if (n5 == 1)
        {
            if (CGamePad_Down(kPad, 16384))
            {
                *Pointer<uint32_t>(0x1da8a44) = 0;
                *Pointer<uint32_t>(0x1da8a4c) = int(*Pointer<uint32_t>(0x1da8a4c)) / 10 - 1 < 6 ? 10 : 60;
            }
            if (CGamePad_Down(kPad, 4096))
            {
                *Pointer<uint32_t>(0x1da8a44) = 0;
                *Pointer<uint32_t>(0x1da8a4c) = int(*Pointer<uint32_t>(0x1da8a4c)) / 10 - 1 < 6 ? 60 : 120;
            }
            if (CGamePad_Down(kPad, 64))
            {
                *Pointer<uint32_t>(0x1da8a50) = 2;
                *Pointer<uint32_t>(0x1da8a54) = 0;
                ComMenuSePlay(2);
            }
            else if (CGamePad_Down(kPad, 128))
                InitOptionFlag();
            else if (CGamePad_Down(kPad, 16))
                PrevOptionSetFunc();
        }
        else if (!n5)
        {
            if (CGamePad_Down(kPad, 16384))
            {
                int n6 = int(*Pointer<uint32_t>(0x1da8a4c)) / 10 - 1;
                if (n6 != 11 && n6 != 5)
                    *Pointer<uint32_t>(0x1da8a4c) += 10;
                else
                    *Pointer<uint32_t>(0x1da8a44) = 1;
            }
            if (CGamePad_Down(kPad, 4096))
            {
                int n7 = int(*Pointer<uint32_t>(0x1da8a4c)) / 10 - 1;
                if (n7 != 6 && n7)
                    *Pointer<uint32_t>(0x1da8a4c) -= 10;
                else
                    *Pointer<uint32_t>(0x1da8a44) = 1;
            }
            if (CGamePad_Down(kPad, 8192))
            {
                ++*Pointer<uint32_t>(0x1da8a4c);
                int n8 = *Pointer<uint32_t>(0x1da8a4c);
                if (n8 / 10 - 1 == 6)
                {
                    if (n8 % 10 == 4)
                        *Pointer<uint32_t>(0x1da8a4c) -= 64;
                }
                else if (n8 % 10 == 2)
                {
                    *Pointer<uint32_t>(0x1da8a4c) -= 2;
                    *Pointer<uint32_t>(0x1da8a4c) += 60;
                    if (int(*Pointer<uint32_t>(0x1da8a4c)) / 10 - 1 >= 12)
                        *Pointer<uint32_t>(0x1da8a4c) -= 120;
                }
            }
            if (CGamePad_Down(kPad, 32768))
            {
                int n9 = *Pointer<uint32_t>(0x1da8a4c);
                if (n9 % 10)
                    *Pointer<uint32_t>(0x1da8a4c) = n9 - 1;
                else
                {
                    int n10 = n9 / 10 - 1;
                    if (!n10)
                        *Pointer<uint32_t>(0x1da8a4c) = 73;
                    else
                    {
                        *Pointer<uint32_t>(0x1da8a4c) += n10 < 6 ? 60 : -60;
                        ++*Pointer<uint32_t>(0x1da8a4c);
                    }
                }
            }
            // A choice past the row's (the choices of row 7's second column: 0..1 only... as the original keeps it).
            int n11 = *Pointer<uint32_t>(0x1da8a4c);
            if (n11 / 10 - 1 != 6 && n11 % 10 >= 2)
                --*Pointer<uint32_t>(0x1da8a4c);
            if (CGamePad_Down(kPad, 64))
            {
                ComMenuSePlay(1);
                int n12 = *Pointer<uint32_t>(0x1da8a4c);
                *Pointer<uint32_t>(((n12 / 10) << 2) + kValues) = n12 % 10;
            }
        }
        if (n3 != *Pointer<uint32_t>(0x1da8a4c) || n4 != *Pointer<uint32_t>(0x1da8a44))
            ComMenuSePlay(0);
        if (CGamePad_Down(kPad, 32))
        {
            *Pointer<uint32_t>(0x1da8a50) = 2;
            *Pointer<uint32_t>(0x1da8a54) = 0;
            ComMenuSePlay(2);
        }
        int n13 = int(*Pointer<uint32_t>(0x1da8a4c)) / 10 + 349;
        if (*Pointer<uint32_t>(0x1da8a44) == 1)
            n13 = 369;
        if (*Pointer<uint32_t>(0x1da3a0c) == n13)
            return 0;
        ClsMes_MakeMesWin(kMes, n13);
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
        int n2 = *Pointer<uint32_t>(0x1da8a50);
        if (n2)
        {
            if (n2 == 2)
            {
                int n3 = *Pointer<uint32_t>(0x1da8a54);
                n = 128 - n3 * 7;
            }
            else if (n2 == 1)
            {
                int n4 = *Pointer<uint32_t>(0x1da8a54);
                n = n4 * 7;
            }
        }
        if (n >= 128)
            n = 128;
        if (n <= 0)
            n = 0;
        // 0..5, -0x1A8 for the second column.
        int n5 = *Pointer<uint32_t>(0x1da8a4c);
        int n6 = n5 / 10 - 1;
        int n7 = n5 % 10;
        Float f = asFloat(*Pointer<uint32_t>(0x1da8a60));
        Float f2 = f + (Float(n6 < 6 ? 136 : -424) - f) / 4.0f;
        *Pointer<uint32_t>(0x1da8a60) = f2.bits;
        int fptosi2 = fptosi(f2);
        OptionMenuDraw(fptosi2, 90, 430, 290, n);
        int n8 = 1;
        if (fptosi2 < -144)
            n8 = 0;
        DrawOptionLRCur(n8, n);
        int n9;
        int n10;
        if (*Pointer<uint32_t>(0x1da8a44) == 1)
        {
            n9 = 402;
            n10 = 294;
        }
        else
        {
            int n11 = n7 * 9;
            n9 = (n11 << 3) - n7 + 348;
            if (n6 == 6)
            {
                if (n7 == 3)
                    n9 = 456;
                else
                    n9 = (n11 << 2) + 348;
            }
            int n12;
            if (n6 < 6)
                n12 = n6 * 15;
            else
            {
                int n13 = n6 - 6;
                n12 = n13 * 15;
            }
            n10 = (n12 << 1) + 90;
        }
        Float f3 = asFloat(*Pointer<uint32_t>(0x1da8a58));
        *Pointer<uint32_t>(0x1da8a58) = (f3 + (Float(n9) - f3) / 4.0f).bits;
        Float f4 = asFloat(*Pointer<uint32_t>(0x1da8a5c));
        *Pointer<uint32_t>(0x1da8a5c) = (f4 + (Float(n10) - f4) / 4.0f).bits;
        int n14;
        if (*Pointer<uint32_t>(0x1da8a44) == 1)
            n14 = 64;
        else
        {
            n14 = 60;
            if (n6 == 6 && n7 != 3)
                n14 = 36;
        }
        int n15 = *Pointer<uint32_t>(0x1da8a50);
        if (n15 != 2 && n15 != 1)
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
            Float f5 = asFloat(*Pointer<uint32_t>(0x2a188c)) * Float(w.optionBlink);
            int fptosi3 = fptosi(Float(n9 + 20) + f5);
            int fptosi4 = fptosi(Float(n10 - 9) + f5);
            int fptosi5 = fptosi(Float(n9 + 20 + n14) - f5);
            int fptosi6 = fptosi(Float(n10 + 17) - f5);
            *Pointer<Quad>(frame + 0xb0) = *Pointer<Quad>(0x293f50);
            int n16 = *Pointer<uint32_t>(frame + 0xbc);
            int n17 = *Pointer<uint32_t>(frame + 0xb8);
            int n18 = *Pointer<uint32_t>(frame + 0xb4);
            *Pointer<uint32_t>(frame + 0xe0) = *Pointer<uint32_t>(frame + 0xb0);
            *Pointer<uint32_t>(frame + 0xe4) = n18;
            *Pointer<uint32_t>(frame + 0xe8) = n17;
            *Pointer<uint32_t>(frame + 0xec) = n16;
            *Pointer<uint32_t>(frame + 0xd0) = fptosi3;
            *Pointer<uint32_t>(frame + 0xd4) = fptosi4;
            *Pointer<uint32_t>(frame + 0xd8) = n17;
            *Pointer<uint32_t>(frame + 0xdc) = n16;
            DrawMenu2DSprite(w.optionTexture, frame + 0xd0, frame + 0xe0, n);
            int n19 = *Pointer<uint32_t>(frame + 0xb0) + n17;
            *Pointer<uint32_t>(frame + 0x100) = n19;
            *Pointer<uint32_t>(frame + 0x104) = n18;
            *Pointer<uint32_t>(frame + 0x108) = n17;
            *Pointer<uint32_t>(frame + 0x10c) = n16;
            *Pointer<uint32_t>(frame + 0xf0) = fptosi5;
            *Pointer<uint32_t>(frame + 0xf4) = fptosi4;
            *Pointer<uint32_t>(frame + 0xf8) = n17;
            *Pointer<uint32_t>(frame + 0xfc) = n16;
            DrawMenu2DSprite(w.optionTexture, frame + 0xf0, frame + 0x100, n);
            int n20 = n18 + n16;
            *Pointer<uint32_t>(frame + 0x120) = *Pointer<uint32_t>(frame + 0xb0);
            *Pointer<uint32_t>(frame + 0x124) = n20;
            *Pointer<uint32_t>(frame + 0x128) = n17;
            *Pointer<uint32_t>(frame + 0x12c) = n16;
            *Pointer<uint32_t>(frame + 0x110) = fptosi3;
            *Pointer<uint32_t>(frame + 0x114) = fptosi6;
            *Pointer<uint32_t>(frame + 0x118) = n17;
            *Pointer<uint32_t>(frame + 0x11c) = n16;
            DrawMenu2DSprite(w.optionTexture, frame + 0x110, frame + 0x120, n);
            *Pointer<uint32_t>(frame + 0x140) = n19;
            *Pointer<uint32_t>(frame + 0x144) = n20;
            *Pointer<uint32_t>(frame + 0x148) = n17;
            *Pointer<uint32_t>(frame + 0x14c) = n16;
            *Pointer<uint32_t>(frame + 0x130) = fptosi5;
            *Pointer<uint32_t>(frame + 0x134) = fptosi6;
            *Pointer<uint32_t>(frame + 0x138) = n17;
            *Pointer<uint32_t>(frame + 0x13c) = n16;
            DrawMenu2DSprite(w.optionTexture, frame + 0x130, frame + 0x140, n);
            w.optionBlink++;
            int optionBlink = w.optionBlink;
            if (optionBlink < 0)
                w.optionBlink = 0;
            else if (optionBlink >= 30)
                w.optionBlink = 0;
            // The mark, circling the cursor (7 by 5) with the spin counter.
            Float f6 = 7.0f * cosf(asFloat(*Pointer<uint32_t>(0x2a19a4)) * Float(w.optionSpin));
            Float f7 = asFloat(*Pointer<uint32_t>(0x1da8a58)) + f6;
            Float f8 = 5.0f * sinf(asFloat(*Pointer<uint32_t>(0x2a19a8)) * Float(w.optionSpin));
            Float f9 = asFloat(*Pointer<uint32_t>(0x1da8a5c)) + f8;
            *Pointer<uint32_t>(frame + 0xc0) = 210;
            *Pointer<uint32_t>(frame + 0xc4) = 248;
            *Pointer<uint32_t>(frame + 0xc8) = 32;
            *Pointer<uint32_t>(frame + 0xcc) = 32;
            *Pointer<uint32_t>(frame + 0x150) = fptosi(5.0f + f7);
            *Pointer<uint32_t>(frame + 0x154) = fptosi(3.0f + f9);
            *Pointer<uint32_t>(frame + 0x158) = 32;
            *Pointer<uint32_t>(frame + 0x15c) = 32;
            // Its shadow, black at alpha * 100 / 128.
            int n21 = n * 5;
            DrawMenu2DSprite2(w.optionTexture, frame + 0x150, frame + 0xc0, 0, 0, 0, (n21 * 20) >> 7);
            *Pointer<uint32_t>(frame + 0x160) = fptosi(f7);
            *Pointer<uint32_t>(frame + 0x164) = fptosi(f9);
            *Pointer<uint32_t>(frame + 0x168) = 32;
            *Pointer<uint32_t>(frame + 0x16c) = 32;
            DrawMenu2DSprite(w.optionTexture, frame + 0x160, frame + 0xc0, n);
            w.optionSpin++;
            int optionSpin = w.optionSpin;
            if (optionSpin >= 0x107ac1 || optionSpin < 0)
                w.optionSpin = 0;
        }
        if (*Pointer<uint32_t>(0x1da8a50))
            ++*Pointer<uint32_t>(0x1da8a54);
        else
            *Pointer<uint32_t>(0x1da8a54) = 0;
        if (!*Pointer<uint32_t>(0x1da8a40))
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
            int fptosi7 = fptosi(asFloat(*Pointer<uint32_t>(frame + 0x198)));
            int fptosi8 = fptosi(asFloat(*Pointer<uint32_t>(frame + 0x19c)));
            MenuHelpWinDraw(fptosi7, fptosi8, asFloat(*Pointer<uint32_t>(frame + 0x1a0)), asFloat(*Pointer<uint32_t>(frame + 0x1a4)), n);
            GetMainMenuRightHelpMsgLangOffset(frame + 0x1a8, frame + 0x1ac);
            *Pointer<uint32_t>(0x1da3a24) = n;
            MenuTextureReload(*Pointer<uint32_t>(0x1da3a9c));
            int fptosi9 = fptosi(asFloat(*Pointer<uint32_t>(frame + 0x198)) + Float(int(*Pointer<uint32_t>(frame + 0x1a8))));
            DrawMenuClsMes(kMes, fptosi9, fptosi(asFloat(*Pointer<uint32_t>(frame + 0x19c)) + Float(int(*Pointer<uint32_t>(frame + 0x1ac)))));
        }
        setbilinear(1);
    }

    // AtoraNameDraw(int): it calls MenuTextureReload, fptosi, SearchAtoraInfo, GetAtraMsgNo, GetMsgLengthMenu,
    // GetMenuLangFlag, GetMsgLengthCharaName, ClsMes::MakeMesWin and others.
    DC_FUNCTION(0x21dc60, "AtoraNameDraw__Fi", void, AtoraNameDraw, (int a0))
    {
        Frame<0x70> frame;
        int i, i2, n, fptosi2, i3, atraMsgNo, msgLengthMenu, fptosi3, n2, i4;
        int n3, plateAlpha, step;
        Pointer<EditPartRecord> atoraInfo;
        MenuTextureReload(atoraNameMes().fontTexture);
        i = int16_t(menuAtoraSel().part) - 1;
        for (i2 = 0; turn(i2 < 3); i2++)
        {
            n = i2 << 2;
            Pointer<AtoraNameDrawFrame>(n + (frame + 0))->savedTextVars[0] = Element(ClsMes, textVars, uint32_t(n + 0x1da69b0));
        }
        fptosi2 = fptosi(Float(int(menuAtoraSel().listY + 92)) + 130.0f * Float(i));
        for (i3 = 0; turn(i3 < 3); i3++)
        {
            if (fptosi2 >= 96 && fptosi2 < 342)
            {
                atoraInfo = Pointer<EditPartRecord>(SearchAtoraInfo(i));
                if (atoraInfo)
                    atraMsgNo = GetAtraMsgNo(int16_t(menuAtoraSel().village), atoraInfo->partNo);
                else
                    atraMsgNo = 999;
            }
            else
                atraMsgNo = 999;
            Element(ClsMes, textVars, uint32_t((i3 << 2) + 0x1da69b0)) = atraMsgNo;
            msgLengthMenu = GetMsgLengthMenu(0x1da52d0, atraMsgNo);
            if (!GetMenuLangFlag() && atraMsgNo == 1000)
                msgLengthMenu = GetMsgLengthCharaName(0) + 3;
            fptosi3 = fptosi(186.0f - 58.0f * (Float(msgLengthMenu) / 10.0f));
            if (GetMenuLangFlag() > 0)
            {
                if (atraMsgNo == 2001)
                    fptosi3 += 6;
                if (atraMsgNo == 2002)
                    fptosi3 += 8;
            }
            if (i3 >= 0 && i3 < 10)
            {
                n2 = i3 << 3;
                Pointer<MesLinePos>(n2 + 0x1da6a20)->x = fptosi3;
                Member(MesLinePos, y, uint32_t(n2 + 0x1da6a24)) = fptosi2;
            }
            fptosi2 = fptosi(Float(fptosi2) + 130.0f);
            i++;
        }
        i4 = 0;
        for (;;)
        {
            if (i4 >= 3)
                goto L1;
            loopTurned();
            n3 = i4 << 2;
            if (Element(ClsMes, textVars, uint32_t(n3 + 0x1da69b0)) ^ Pointer<AtoraNameDrawFrame>(n3 + (frame + 0))->savedTextVars[0])
                break;
            i4++;
        }
        atoraNameMes().mesId = -1;
        ClsMes_MakeMesWin(0x1da52d0, 210);
    L1:
        plateAlpha = int16_t(menuAtoraSel().plateAlpha);
        step = menuAtoraSel().step;
        if (step == 8)
            plateAlpha = 0;
        else if (step != 9)
        {
            if (step == 7)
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
        ClsMes_Step(0x1da52d0);
        ClsMes_DrawMesWin(0x1da52d0);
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
            *Pointer<uint32_t>((i << 2) + 0x1da8a64) = 0;
            i++;
        }
    }

    // PrevOptionSetFunc(): a leaf (no calls).
    DC_FUNCTION(0x21e960, "PrevOptionSetFunc__Fv", void, PrevOptionSetFunc, ())
    {
        int i = 0;
        for (;;)
        {
            if (i >= 12)
                return;
            loopTurned();
            int n = i << 2;
            *Pointer<uint32_t>(n + 0x1da8a64) = Element(OptionMenu, backup, uint32_t(n + 0x1da8a94));
            i++;
        }
    }
}
