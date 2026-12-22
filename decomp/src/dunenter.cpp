// The dungeon-entry menu's draw (DunEnterDraw). Not shown (0x1DA8B8C) or in mode 3 (0x1DA8D24): a black box
// (MGFillBox). Else its background and board at its alpha (fading in by 6 a frame while opening, mode 1, its frame at
// 0x1DA8D28), the menu's frame counter (gp - 0x6908), and while idle (mode 0) its cursor: four corners of the menu's
// texture (0x2941B0's rect) breathing out by 0.2 a frame over 30 frames round the floor picked (40 a row from 0x1DA8B81
// to 0x1DA8B82), two arrows beside it; then its help message (ClsMes at 0x1DA2350). Opening or closing (mode 2), a
// black box over it at 128 less 6 a frame, or 9 a frame. The cursor's frame (a function static with its started byte)
// left guest RAM for the native world (world.h: dunEnterCursorFrame). The menu's keys (DunEnterMenuKey: its texture
// block loaded on opening, the cursor and the list moved, a floor picked) and a floor's row (DrawDunEnterFloorName: the
// dungeon's name strip and the floor's number); the name strip's and the board's textures are native (world.h:
// dunEnterFloorTexture, dunEnterTexture); the menu (0x1DA8B80..0x1DA8D28) stays in guest RAM. GS use, reported plainly:
// MGFillBox draws its box through the GS packet path (the port's 2D sprites run it natively).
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void DunEnterDraw(): s0 the alpha, s1 the cursor's row y, s2/s3 a corner's width and height, s4 the corners'
    // texture y, s5 their right texture x, s6/s7/s8 the corners' screen y (top), y (bottom) and x (right), f20 the
    // breath.
    DC_FUNCTION(0x226d10, "DunEnterDraw__Fv", void, DunEnterDraw, ())
    {
        Frame<0x170> frame;
        World &w = world();
        setbilinear(0);
        *Pointer<uint32_t>(frame + 0xc0) = 0;
        *Pointer<uint32_t>(frame + 0xc4) = 0;
        *Pointer<uint32_t>(frame + 0xc8) = 10240;
        *Pointer<uint32_t>(frame + 0xcc) = 7168;
        int n = 128;
        int n2 = 128;
        int mode = int16_t(dEnterMenu().mode);
        if (mode == 1 && dEnterMenu().loaded)
        {
            int frame2 = dEnterMenu().frame;
            n2 = frame2 * 6;
            n = n2;
        }
        if (n < 0)
            n = 0;
        if (n >= 129)
            n = 128;
        if (dEnterMenu().loaded && mode != 3)
        {
            MenuTextureReload(int8_t(dEnterMenu().textureBlock));
            DrawDunEnterBack(n);
            DunEnterBoard(70, 90, n);
            w.cursorVibeCnt++;
            if (int(w.cursorVibeCnt) >= 0x107ac1)
                w.cursorVibeCnt = 0;
            if (!dEnterMenu().mode)
            {
                int n3 = int8_t(dEnterMenu().cursor) - int8_t(dEnterMenu().top);
                int n4 = n3 * 40 + 116;
                if (!w.dunEnterCursorStarted)
                {
                    w.dunEnterCursorFrame = 0;
                    w.dunEnterCursorStarted = 1;
                }
                Float f = asFloat(*Pointer<uint32_t>(0x2a1d0c)) * Float(w.dunEnterCursorFrame);
                uint32_t fptosi2 = fptosi(94.0f + f);
                int fptosi3 = fptosi(Float(n4) + f);
                int fptosi4 = fptosi(204.0f - f);
                int fptosi5 = fptosi(Float(n4 + 24) - f);
                *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x2941b0);
                int n5 = *Pointer<uint32_t>(frame + 0xdc);
                int n6 = *Pointer<uint32_t>(frame + 0xd8);
                int n7 = *Pointer<uint32_t>(frame + 0xd4);
                *Pointer<uint32_t>(frame + 0x100) = *Pointer<uint32_t>(frame + 0xd0);
                *Pointer<uint32_t>(frame + 0x104) = n7;
                *Pointer<uint32_t>(frame + 0x108) = n6;
                *Pointer<uint32_t>(frame + 0x10c) = n5;
                *Pointer<uint32_t>(frame + 0xf0) = fptosi2;
                *Pointer<uint32_t>(frame + 0xf4) = fptosi3;
                *Pointer<uint32_t>(frame + 0xf8) = n6;
                *Pointer<uint32_t>(frame + 0xfc) = n5;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0xf0, frame + 0x100, n);
                int n8 = *Pointer<uint32_t>(frame + 0xd0) + n6;
                *Pointer<uint32_t>(frame + 0x120) = n8;
                *Pointer<uint32_t>(frame + 0x124) = n7;
                *Pointer<uint32_t>(frame + 0x128) = n6;
                *Pointer<uint32_t>(frame + 0x12c) = n5;
                *Pointer<uint32_t>(frame + 0x110) = fptosi4;
                *Pointer<uint32_t>(frame + 0x114) = fptosi3;
                *Pointer<uint32_t>(frame + 0x118) = n6;
                *Pointer<uint32_t>(frame + 0x11c) = n5;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x110, frame + 0x120, n);
                int n9 = n7 + n5;
                *Pointer<uint32_t>(frame + 0x140) = *Pointer<uint32_t>(frame + 0xd0);
                *Pointer<uint32_t>(frame + 0x144) = n9;
                *Pointer<uint32_t>(frame + 0x148) = n6;
                *Pointer<uint32_t>(frame + 0x14c) = n5;
                *Pointer<uint32_t>(frame + 0x130) = fptosi2;
                *Pointer<uint32_t>(frame + 0x134) = fptosi5;
                *Pointer<uint32_t>(frame + 0x138) = n6;
                *Pointer<uint32_t>(frame + 0x13c) = n5;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x130, frame + 0x140, n);
                *Pointer<uint32_t>(frame + 0x160) = n8;
                *Pointer<uint32_t>(frame + 0x164) = n9;
                *Pointer<uint32_t>(frame + 0x168) = n6;
                *Pointer<uint32_t>(frame + 0x16c) = n5;
                *Pointer<uint32_t>(frame + 0x150) = fptosi4;
                *Pointer<uint32_t>(frame + 0x154) = fptosi5;
                *Pointer<uint32_t>(frame + 0x158) = n6;
                *Pointer<uint32_t>(frame + 0x15c) = n5;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x150, frame + 0x160, n);
                w.dunEnterCursorFrame++;
                int dunEnterCursorFrame = w.dunEnterCursorFrame;
                if (dunEnterCursorFrame < 0)
                    w.dunEnterCursorFrame = 0;
                else if (dunEnterCursorFrame >= 30)
                    w.dunEnterCursorFrame = 0;
                *Pointer<uint32_t>(frame + 0xe0) = 32;
                *Pointer<uint32_t>(frame + 0xe4) = 96;
                *Pointer<uint32_t>(frame + 0xe8) = 32;
                *Pointer<uint32_t>(frame + 0xec) = 32;
                DrawObjectVibe(73, n4 + 2, w.dunEnterTexture, frame + 0xe0, 0, n);
                DrawObjectVibe(70, n4, w.dunEnterTexture, frame + 0xe0, 128, n);
            }
            MenuTextureReload(commonMenuMes2().fontTexture);
            commonMenuMes2().fitToText = 1;
            commonMenuMes2().alpha = n;
            commonMenuMes2().y = 344;
            GetMenuCommonPutXY(0x1da2350, 328 - (int(commonMenuMes2().cellW) >> 1));
            ClsMes_Step(0x1da2350);
            ClsMes_DrawMesWin(0x1da2350);
        }
        else
            MGFillBox(frame + 0xc0, 0, 0, 0, 128);
        int n10 = 128;
        int mode2 = int16_t(dEnterMenu().mode);
        if (mode2 == 2)
        {
            int frame3 = dEnterMenu().frame;
            n10 = frame3 * 9;
        }
        else if (mode2 == 1)
        {
            int frame4 = dEnterMenu().frame;
            n10 = 128 - frame4 * 6;
        }
        if (n10 < 0)
            n10 = 0;
        if (n10 >= 129)
            n10 = 128;
        if (mode2 == 2 || mode2 == 1)
            MGFillBox(frame + 0xc0, 0, 0, 0, n10 & 255);
        setbilinear(1);
    }

    // int DunEnterMenuKey(): the dungeon-entry menu's keys by its mode (0x1DA8D24). 1 and 3 (opening): once the
    // background read is in (ReadBGSync) and not yet loaded (0x1DA8B8C), its texture block (0x294180's entry, block
    // 0x1DA8B8D) reloaded with "dunenter.img", the "dunenter" (dunEnterTexture) and "kaisou" (world.h:
    // dunEnterFloorTexture) textures found, its messages (dunlog.bin) set, the message window made; while loading a
    // frame counted (dunEnterLoadFrame). Loaded, its frame counted (0x1DA8D28) to 31: mode 0, or 2 with the last floor
    // (0x1DA8B83) picked (0x1DA8B90) when there is one (1). 2 (closing): 47 frames, then 1. 0: the cursor's floor
    // (0x1DA8B82) and the list's top (0x1DA8B81) moved by up / down (0x1000 / 0x4000) or five at a time (0x200A /
    // 0x8005), kept in the floors (0x1DA8B8F) with five shown; a jump of five or more rows resets the scroll bar's
    // place (0x1DA8B84, 0x1DA8B88); the cursor's sound on a move; 0x40 picks the floor (mode 2, its sound), 0x20 its
    // cancel sound. -1 unless the menu closes on a pick.
    DC_FUNCTION(0x226620, "DunEnterMenuKey__Fv", int, DunEnterMenuKey, ())
    {
        Frame<0x70> frame;
        World &w = world();
        int mode = int16_t(dEnterMenu().mode);
        if (mode)
        {
            if (mode == 2)
            {
                dEnterMenu().frame++;
                if (int(dEnterMenu().frame) < 47)
                    return -1;
                return 1;
            }
            if (mode != 3 && mode != 1)
                return -1;
            if (!dEnterMenu().loaded && !ReadBGSync())
            {
                int i = 0x294180;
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
                int textureBlock = int8_t(dEnterMenu().textureBlock);
                Member(TextureFileEntry, slot, frame + 0x44) = textureBlock;
                Member(TextureFileEntry, slot, frame + 0x50) = textureBlock;
                Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
                Pointer<TextureFileEntry>(frame + 0x4c)->name = GetPackFile2(readBGFile->data, 0x29ef10 /* "dunenter.img" */, 0);
                CTextureManager_DeleteTextureBlock(0x1c75870, int8_t(dEnterMenu().textureBlock));
                CTextureManager_CleanUpTextureList(0x1c75870);
                CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x40);
                w.dunEnterTexture = CTextureManager_GetTexture2(0x1c75870, 0x29ef20 /* "dunenter" */, int8_t(dEnterMenu().textureBlock));
                w.dunEnterFloorTexture = CTextureManager_GetTexture2(0x1c75870, 0x29ef30 /* "kaisou" */, int8_t(dEnterMenu().textureBlock));
                InitMenuMesSet(7, GetPackFile2(readBGFile->data, 0x29ef38 /* "dunlog.bin" */, 0));
                commonMenuMes2().mesId = -1;
                ClsMes_MakeMesWin(0x1da2350, 10);
                dEnterMenu().loaded = 1;
                dEnterMenu().shown = 0;
                printf(int(0x29ef50 /* "tex enter end \n" */));
            }
            else
                w.dunEnterLoadFrame++;
            if (dEnterMenu().loaded)
                dEnterMenu().frame++;
            if (!dEnterMenu().loaded)
                return -1;
            if (int(dEnterMenu().frame) < 31)
                return -1;
            dEnterMenu().mode = 0;
            dEnterMenu().frame = 0;
            if (int8_t(dEnterMenu().lastFloor) < 0)
                return -1;
            dEnterMenu().mode = 2;
            dEnterMenu().picked = dEnterMenu().lastFloor;
            return 1;
        }
        int cursor = int8_t(dEnterMenu().cursor);
        int top = int8_t(dEnterMenu().top);
        if (!CGamePad_Down(0x1cbc540, 4096))
        {
            if (!CGamePad_Down(0x1cbc540, 16384))
            {
                if (!CGamePad_Down(0x1cbc540, 8202))
                {
                    if (CGamePad_Down(0x1cbc540, 32773))
                    {
                        dEnterMenu().top -= 5;
                        dEnterMenu().cursor -= 5;
                    }
                }
                else
                {
                    dEnterMenu().top += 5;
                    dEnterMenu().cursor += 5;
                }
            }
            else
            {
                dEnterMenu().cursor++;
                int top2 = int8_t(dEnterMenu().top);
                if (top2 + 4 < int8_t(dEnterMenu().cursor))
                    dEnterMenu().top = top2 + 1;
            }
        }
        else
        {
            dEnterMenu().cursor--;
            int top3 = int8_t(dEnterMenu().top);
            if (int8_t(dEnterMenu().cursor) < top3)
                dEnterMenu().top = top3 - 1;
        }
        if (int8_t(dEnterMenu().top) < 0 || int8_t(dEnterMenu().cursor) < 0)
        {
            dEnterMenu().cursor = 0;
            dEnterMenu().top = 0;
        }
        int n = int8_t(dEnterMenu().floors) - 1;
        if (n < int8_t(dEnterMenu().cursor))
        {
            dEnterMenu().cursor = n;
            dEnterMenu().top = int8_t(dEnterMenu().cursor) - 4;
            if (int8_t(dEnterMenu().top) < 0)
                dEnterMenu().top = 0;
        }
        int n2 = int8_t(dEnterMenu().floors) - 1;
        if (n2 < int8_t(dEnterMenu().cursor))
            dEnterMenu().cursor = n2;
        int floors = int8_t(dEnterMenu().floors);
        if (floors < 6)
        {
            int n3 = floors - 1;
            if (n3 < int8_t(dEnterMenu().cursor) || n3 < int8_t(dEnterMenu().top))
            {
                dEnterMenu().cursor = floors - 1;
                dEnterMenu().top = 0;
            }
        }
        else
        {
            int n4 = floors - 5;
            if (n4 < int8_t(dEnterMenu().top))
            {
                dEnterMenu().top = n4;
                if (int8_t(dEnterMenu().top) < 0)
                {
                    dEnterMenu().top = 0;
                    dEnterMenu().cursor = 0;
                }
            }
        }
        if (int8_t(dEnterMenu().top) < 0 || int8_t(dEnterMenu().cursor) < 0)
        {
            dEnterMenu().top = 0;
            dEnterMenu().cursor = 0;
        }
        if (abs(int8_t(dEnterMenu().top) - top) >= 5)
        {
            dEnterMenu().listY = (118.0f - 40.0f * Float(int8_t(dEnterMenu().top))).bits;
            dEnterMenu().thumbY = (122.0f + 108.0f * Float(int8_t(dEnterMenu().top)) / Float(int8_t(dEnterMenu().floors))).bits;
        }
        if (cursor != int8_t(dEnterMenu().cursor) || top != int8_t(dEnterMenu().top))
            ComMenuSePlay(0);
        if (CGamePad_Down(0x1cbc540, 64))
        {
            dEnterMenu().picked = dEnterMenu().cursor;
            dEnterMenu().mode = 2;
            ComMenuSePlay(1);
        }
        if (!CGamePad_Down(0x1cbc540, 32))
            return -1;
        ComMenuSePlay(2);
        return -1;
    }

    // void DrawDunEnterFloorName(int x, int y, int floor, int top, int bottom, int alpha): a floor's row in the
    // dungeon-entry menu, clipped to the list (MenuTextureClip): the dungeon's name (the "kaisou" texture, world.h:
    // dunEnterFloorTexture, its 112 x 28 strip by the dungeon 0x1DA8B80, the second column from the sixth) and the
    // floor's number (DrawMenuNumber), its x by the digits, the dungeon and the language (0x2941E0's offsets, 7 a
    // language); the fifth dungeon's floors by their level (BtGetFloorLevel).
    DC_FUNCTION(0x2283f0, "DrawDunEnterFloorName__Fiiiiii", void, DrawDunEnterFloorName, (int x, int y, int floor2, int top, int bottom, int alpha))
    {
        Frame<0x110> frame;
        World &w = world();
        int btGetFloorLevel = floor2;
        *Pointer<uint32_t>(frame + 0x104) = y;
        if (y >= bottom)
            return;
        *Pointer<uint32_t>(frame + 0x108) = 28;
        int n = 0;
        int dungeon = int8_t(dEnterMenu().dungeon);
        *Pointer<uint32_t>(frame + 0x10c) = dungeon << 5;
        if (dungeon >= 6)
        {
            n = 128;
            *Pointer<uint32_t>(frame + 0x10c) = (dungeon - 6) << 5;
        }
        MenuTextureClip(frame + 0x104, frame + 0x10c, frame + 0x108, top, bottom);
        int n2 = *Pointer<uint32_t>(frame + 0x104);
        int n3 = *Pointer<uint32_t>(frame + 0x108);
        if (n2 + n3 >= top)
        {
            *Pointer<uint32_t>(frame + 0xf0) = n;
            *Pointer<uint32_t>(frame + 0xf4) = *Pointer<uint32_t>(frame + 0x10c);
            *Pointer<uint32_t>(frame + 0xf8) = 112;
            *Pointer<uint32_t>(frame + 0xfc) = n3;
            *Pointer<uint32_t>(frame + 0xe0) = x;
            *Pointer<uint32_t>(frame + 0xe4) = n2;
            *Pointer<uint32_t>(frame + 0xe8) = 112;
            *Pointer<uint32_t>(frame + 0xec) = n3;
            DrawMenu2DSprite(w.dunEnterFloorTexture, frame + 0xe0, frame + 0xf0, alpha);
        }
        if (int8_t(dEnterMenu().dungeon) == 5)
            btGetFloorLevel = BtGetFloorLevel(btGetFloorLevel - 1);
        int n4 = 0;
        if (btGetFloorLevel < 10)
            n4 = -6;
        int dungeon2 = int8_t(dEnterMenu().dungeon);
        if (dungeon2 == 5 || dungeon2 == 6)
        {
            if (btGetFloorLevel < 10)
                n4 = -12;
            if (btGetFloorLevel >= 10 && btGetFloorLevel < 100)
                n4 = -6;
            if (btGetFloorLevel >= 100)
            {
                n4 = 0;
                if (dungeon2 == 6 && GetMenuLangFlag() == 1)
                    n4 = 4;
            }
        }
        int i = 0x2941e0;
        int i2 = frame + 0x90;
        int i3 = 3;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint8_t>(i2) = *Pointer<uint8_t>(i);
        int menuLangFlag = GetMenuLangFlag();
        int n5 = n4 + (x + int8_t(*Pointer<uint8_t>(int8_t(dEnterMenu().dungeon) + (menuLangFlag * 7 + (frame + 0)) + 144)));
        *Pointer<uint32_t>(frame + 0x104) = y;
        int n6 = frame + 0xd0;
        *Pointer<Quad>(n6) = *Pointer<Quad>(0x294220);
        if (int(y + *Pointer<uint32_t>(frame + 0x108)) < top)
            return;
        *Pointer<uint64_t>(frame + 0) = uint64_t(alpha);
        DrawMenuNumber2(btGetFloorLevel, n5, y, n6, w.dunEnterFloorTexture, 0, top, bottom, *Pointer<uint64_t>(frame + 0));
    }

    // void DunEnterBoardWaku(int, int, int): the dungeon entry board's frame drawn.
    DC_FUNCTION(0x227250, "DunEnterBoardWaku__Fiii", void, DunEnterBoardWaku, (int a0, int a1, int a2))
    {
        Frame<0x1b0> frame;
        World &w = world();
        Pointer<IntRect>(frame + 0x80)->x = 0;
        Member(IntRect, y, frame + 0x84) = 0;
        Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x8c) = Float(Float::raw(0xf8)).bits;
        Pointer<IntRect>(frame + 0x70)->x = a0;
        Member(IntRect, y, frame + 0x74) = a1 - 1;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0xfa)).bits;
        DrawMenu2DSprite(w.dunEnterTexture, frame + 0x70, frame + 0x80, a2);
        Pointer<IntRect>(frame + 0xa0)->x = Float(Float::raw(0x20)).bits;
        Member(IntRect, y, frame + 0xa4) = 0;
        Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x1b8)).bits;
        Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x20)).bits;
        Pointer<IntRect>(frame + 0x90)->x = a0 + 32;
        Member(IntRect, y, frame + 0x94) = a1;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x1cc)).bits;
        Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x20)).bits;
        DrawMenu2DSprite(w.dunEnterTexture, frame + 0x90, frame + 0xa0, a2);
        Pointer<IntRect>(frame + 0xc0)->x = Float(Float::raw(0x1d8)).bits;
        Member(IntRect, y, frame + 0xc4) = 0;
        Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x28)).bits;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0xf8)).bits;
        Pointer<IntRect>(frame + 0xb0)->x = a0 + 492;
        Member(IntRect, y, frame + 0xb4) = a1 - 1;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x28)).bits;
        Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0xfa)).bits;
        DrawMenu2DSprite(w.dunEnterTexture, frame + 0xb0, frame + 0xc0, a2);
        Pointer<IntRect>(frame + 0xe0)->x = Float(Float::raw(0x20)).bits;
        Member(IntRect, y, frame + 0xe4) = Float(Float::raw(0xd8)).bits;
        Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x1b8)).bits;
        Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x20)).bits;
        Pointer<IntRect>(frame + 0xd0)->x = a0 + 32;
        Member(IntRect, y, frame + 0xd4) = a1 + 217;
        Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x1cc)).bits;
        Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x20)).bits;
        DrawMenu2DSprite(w.dunEnterTexture, frame + 0xd0, frame + 0xe0, a2);
        int floors = int8_t(dEnterMenu().floors);
        if (floors < 5)
            floors = 5;
        int n = a0 + 508;
        int fptosi2 = fptosi(32.0f + Float(a1) + 108.0f * Float(int8_t(dEnterMenu().top)) / Float(floors));
        Float thumbY = asFloat(dEnterMenu().thumbY);
        Float f = thumbY + (Float(fptosi2) - thumbY) / 4.0f;
        dEnterMenu().thumbY = f.bits;
        int fptosi3 = fptosi(f);
        int fptosi4;
        for (fptosi4 = fptosi(540.0f / Float(floors)); turn(a1 + 152 < fptosi3 + (fptosi4 + 8)); fptosi4--)
        {
        }
        Pointer<IntRect>(frame + 0x100)->x = Float(Float::raw(0x60)).bits;
        Member(IntRect, y, frame + 0x104) = Float(Float::raw(0x60)).bits;
        Member(IntRect, w, frame + 0x108) = Float(Float::raw(0x8)).bits;
        Member(IntRect, h, frame + 0x10c) = Float(Float::raw(0x4)).bits;
        Pointer<IntRect>(frame + 0xf0)->x = n;
        Member(IntRect, y, frame + 0xf4) = fptosi3;
        Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x8)).bits;
        Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x4)).bits;
        DrawMenu2DSprite(w.dunEnterTexture, frame + 0xf0, frame + 0x100, a2);
        Pointer<IntRect>(frame + 0x120)->x = Float(Float::raw(0x60)).bits;
        Member(IntRect, y, frame + 0x124) = Float(Float::raw(0x64)).bits;
        Member(IntRect, w, frame + 0x128) = Float(Float::raw(0x8)).bits;
        Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x4)).bits;
        Pointer<IntRect>(frame + 0x110)->x = n;
        Member(IntRect, y, frame + 0x114) = fptosi3 + 4;
        Member(IntRect, w, frame + 0x118) = Float(Float::raw(0x8)).bits;
        Member(IntRect, h, frame + 0x11c) = fptosi4;
        DrawMenu2DSprite(w.dunEnterTexture, frame + 0x110, frame + 0x120, a2);
        Pointer<IntRect>(frame + 0x140)->x = Float(Float::raw(0x60)).bits;
        Member(IntRect, y, frame + 0x144) = Float(Float::raw(0x68)).bits;
        Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x8)).bits;
        Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x4)).bits;
        Pointer<IntRect>(frame + 0x130)->x = n;
        Member(IntRect, y, frame + 0x134) = fptosi3 + fptosi4 + 4;
        Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x8)).bits;
        Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x4)).bits;
        DrawMenu2DSprite(w.dunEnterTexture, frame + 0x130, frame + 0x140, a2);
        int n2 = a0 + 40;
        int n3 = a1 - 20;
        int dungeon = int8_t(dEnterMenu().dungeon);
        int n4 = dungeon;
        if (dungeon >= 6)
            n4 = 5;
        int n5 = (n4 / 3) << 8;
        int n6 = n4 % 3;
        int n7 = n6 * 40 + 256;
        if (dungeon != 6)
        {
            Pointer<IntRect>(frame + 0x1a0)->x = n5;
            Member(IntRect, y, frame + 0x1a4) = n7;
            Member(IntRect, w, frame + 0x1a8) = Float(Float::raw(0x100)).bits;
            Member(IntRect, h, frame + 0x1ac) = Float(Float::raw(0x28)).bits;
            Pointer<IntRect>(frame + 0x190)->x = n2;
            Member(IntRect, y, frame + 0x194) = n3;
            Member(IntRect, w, frame + 0x198) = Float(Float::raw(0x100)).bits;
            Member(IntRect, h, frame + 0x19c) = Float(Float::raw(0x28)).bits;
            DrawMenu2DSprite(w.dunEnterTexture, frame + 0x190, frame + 0x1a0, a2);
            return;
        }
        Pointer<IntRect>(frame + 0x160)->x = Float(Float::raw(0x20)).bits;
        Member(IntRect, y, frame + 0x164) = Float(Float::raw(0x80)).bits;
        Member(IntRect, w, frame + 0x168) = Float(Float::raw(0x80)).bits;
        Member(IntRect, h, frame + 0x16c) = Float(Float::raw(0x24)).bits;
        Pointer<IntRect>(frame + 0x150)->x = n2;
        Member(IntRect, y, frame + 0x154) = n3;
        Member(IntRect, w, frame + 0x158) = Float(Float::raw(0x80)).bits;
        Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0x23)).bits;
        DrawMenu2DSprite(w.dunEnterTexture, frame + 0x150, frame + 0x160, a2);
        Pointer<IntRect>(frame + 0x180)->x = Float(Float::raw(0x20)).bits;
        Member(IntRect, y, frame + 0x184) = Float(Float::raw(0xa4)).bits;
        Member(IntRect, w, frame + 0x188) = Float(Float::raw(0x80)).bits;
        Member(IntRect, h, frame + 0x18c) = Float(Float::raw(0x24)).bits;
        Pointer<IntRect>(frame + 0x170)->x = n2 + 128;
        Member(IntRect, y, frame + 0x174) = n3;
        Member(IntRect, w, frame + 0x178) = Float(Float::raw(0x80)).bits;
        Member(IntRect, h, frame + 0x17c) = Float(Float::raw(0x23)).bits;
        DrawMenu2DSprite(w.dunEnterTexture, frame + 0x170, frame + 0x180, a2);
    }

    // void DunEnterBoard(int, int, int): the dungeon entry board drawn: the floors, the monsters left, the Atla got.
    DC_FUNCTION(0x227700, "DunEnterBoard__Fiii", void, DunEnterBoard, (int a0, int a1, int a2))
    {
        Frame<0x260> frame;
        World &w = world();
        uint32_t n = a0;
        Float f = Float(a0);
        int n2 = a1 + 25;
        int n3 = a1 + 239;
        int top = int8_t(dEnterMenu().top);
        int n4 = a1 + 28 - top * 40;
        int fptosi2 = fptosi(Float(n4) - asFloat(dEnterMenu().listY));
        dEnterMenu().listY = (asFloat(dEnterMenu().listY) + Float(fptosi2 >> 2)).bits;
        if (abs(fptosi2) < 2)
            dEnterMenu().listY = Float(n4).bits;
        int fptosi3 = fptosi(asFloat(dEnterMenu().listY));
        Pointer<IntRect>(frame + 0x140)->x = Float(Float::raw(0x20)).bits;
        Member(IntRect, y, frame + 0x144) = Float(Float::raw(0x20)).bits;
        Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x28)).bits;
        Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x7)).bits;
        int n5 = (a2 * 80) >> 7;
        int fptosi4 = fptosi(32.0f + f);
        if (!dEnterMenu().top)
        {
            Pointer<IntRect>(frame + 0x180)->x = fptosi4 - 10;
            Member(IntRect, y, frame + 0x184) = Float(Float::raw(0x73)).bits;
            Member(IntRect, w, frame + 0x188) = Float(Float::raw(0xa)).bits;
            Member(IntRect, h, frame + 0x18c) = Float(Float::raw(0x3)).bits;
            DrawMenu2DSprite(w.dunEnterTexture, frame + 0x180, frame + 0x140, n5);
            for (int i = 0; turn(i < 11); i++)
            {
                Pointer<IntRect>(frame + 0x190)->x = fptosi4;
                Member(IntRect, y, frame + 0x194) = Float(Float::raw(0x73)).bits;
                Member(IntRect, w, frame + 0x198) = Float(Float::raw(0x28)).bits;
                Member(IntRect, h, frame + 0x19c) = Float(Float::raw(0x3)).bits;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x190, frame + 0x140, n5);
                fptosi4 += 40;
            }
            Pointer<IntRect>(frame + 0x1a0)->x = fptosi4;
            Member(IntRect, y, frame + 0x1a4) = Float(Float::raw(0x73)).bits;
            Member(IntRect, w, frame + 0x1a8) = Float(Float::raw(0xa)).bits;
            Member(IntRect, h, frame + 0x1ac) = Float(Float::raw(0x3)).bits;
            DrawMenu2DSprite(w.dunEnterTexture, frame + 0x1a0, frame + 0x140, n5);
        }
        int n6 = n + 32;
        uint32_t clipHeight2;
        int clipV2;
        uint32_t clipY2;
        int clipHeight5;
        int clipV4;
        int clipY5;
        int clipHeight6;
        int clipV5;
        int clipY6;
        for (int i2 = 0; turn(i2 < 100); i2++)
        {
            Member(DunEnterBoardFrame, clipV, frame + 0x254) = 32;
            Member(DunEnterBoardFrame, clipHeight, frame + 0x258) = 40;
            Member(DunEnterBoardFrame, clipY, frame + 0x25c) = fptosi3;
            Float f2 = Float(n6);
            if (fptosi3 >= n3)
                break;
            if (n2 >= fptosi3 + 40)
                fptosi3 += 40;
            else
            {
                MenuTextureClip(frame + 0x25c, frame + 0x254, frame + 0x258, n2, n3);
                int clipHeight = Member(DunEnterBoardFrame, clipHeight, frame + 0x258);
                int clipV = Member(DunEnterBoardFrame, clipV, frame + 0x254);
                Pointer<IntRect>(frame + 0x150)->x = Float(Float::raw(0x20)).bits;
                Member(IntRect, y, frame + 0x154) = clipV;
                Member(IntRect, w, frame + 0x158) = Float(Float::raw(0xa)).bits;
                Member(IntRect, h, frame + 0x15c) = clipHeight;
                uint32_t clipY = Member(DunEnterBoardFrame, clipY, frame + 0x25c);
                Pointer<IntRect>(frame + 0x1b0)->x = fptosi(f2 - 10.0f);
                Member(IntRect, y, frame + 0x1b4) = clipY;
                Member(IntRect, w, frame + 0x1b8) = Float(Float::raw(0xa)).bits;
                Member(IntRect, h, frame + 0x1bc) = clipHeight;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x1b0, frame + 0x150, n5);
                for (int i3 = 0; turn(i3 < 12); i3++)
                {
                    clipHeight2 = Member(DunEnterBoardFrame, clipHeight, frame + 0x258);
                    clipV2 = Member(DunEnterBoardFrame, clipV, frame + 0x254);
                    Pointer<IntRect>(frame + 0x1d0)->x = Float(Float::raw(0x20)).bits;
                    Member(IntRect, y, frame + 0x1d4) = clipV2;
                    Member(IntRect, w, frame + 0x1d8) = Float(Float::raw(0x28)).bits;
                    Member(IntRect, h, frame + 0x1dc) = clipHeight2;
                    clipY2 = Member(DunEnterBoardFrame, clipY, frame + 0x25c);
                    Pointer<IntRect>(frame + 0x1c0)->x = fptosi(f2);
                    Member(IntRect, y, frame + 0x1c4) = clipY2;
                    Member(IntRect, w, frame + 0x1c8) = Float(Float::raw(0x28)).bits;
                    Member(IntRect, h, frame + 0x1cc) = clipHeight2;
                    DrawMenu2DSprite(w.dunEnterTexture, frame + 0x1c0, frame + 0x1d0, n5);
                    f2 += 40.0f;
                }
                int clipHeight3 = Member(DunEnterBoardFrame, clipHeight, frame + 0x258);
                uint32_t clipY3 = Member(DunEnterBoardFrame, clipY, frame + 0x25c);
                Pointer<IntRect>(frame + 0x1e0)->x = fptosi(f2);
                Member(IntRect, y, frame + 0x1e4) = clipY3;
                Member(IntRect, w, frame + 0x1e8) = Float(Float::raw(0xa)).bits;
                Member(IntRect, h, frame + 0x1ec) = clipHeight3;
                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x1e0, frame + 0x150, n5);
                if (int8_t(dEnterMenu().floors) - 1 < i2)
                    fptosi3 += 40;
                else
                {
                    Member(DunEnterBoardFrame, clipY, frame + 0x25c) = fptosi3 + 4;
                    DrawDunEnterFloorName(n6, Member(DunEnterBoardFrame, clipY, frame + 0x25c), i2 + 1, n2, n3, a2);
                    int dungeon = int8_t(dEnterMenu().dungeon);
                    if (i2 == Element(DunFloorCounts, counts, uint32_t((dungeon << 2) + 0x294150)) - 1)
                    {
                        int n7 = frame + 0x160;
                        uint64_t dword10 = dunEnterBoardInit().dword10;
                        *Pointer<Quad>(n7) = *Pointer<Quad>(0x2941c0);
                        *Pointer<uint64_t>(n7 + 16) = dword10;
                        int n8 = n6 + 130;
                        Member(DunEnterBoardFrame, clipY, frame + 0x25c) = fptosi3 + 6;
                        Member(DunEnterBoardFrame, clipHeight, frame + 0x258) = 24;
                        Member(DunEnterBoardFrame, clipV, frame + 0x254) = dungeon * 24 + 32;
                        MenuTextureClip(frame + 0x25c, frame + 0x254, frame + 0x258, n2, n3);
                        int clipY4 = Member(DunEnterBoardFrame, clipY, frame + 0x25c);
                        if (clipY4 < n3)
                        {
                            int clipHeight4 = Member(DunEnterBoardFrame, clipHeight, frame + 0x258);
                            int clipV3 = Member(DunEnterBoardFrame, clipV, frame + 0x254);
                            Pointer<IntRect>(frame + 0x200)->x = Float(Float::raw(0xfc)).bits;
                            Member(IntRect, y, frame + 0x204) = clipV3;
                            Member(IntRect, w, frame + 0x208) = Float(Float::raw(0xdc)).bits;
                            Member(IntRect, h, frame + 0x20c) = clipHeight4;
                            Pointer<IntRect>(frame + 0x1f0)->x = n8;
                            Member(IntRect, y, frame + 0x1f4) = clipY4;
                            Member(IntRect, w, frame + 0x1f8) = Float(Float::raw(0xdc)).bits;
                            Member(IntRect, h, frame + 0x1fc) = clipHeight4;
                            DrawMenu2DSprite(w.dunEnterTexture, frame + 0x1f0, frame + 0x200, a2);
                        }
                    }
                    else if (dungeon < 6)
                    {
                        int i4 = n6 + 114;
                        Member(DunEnterBoardFrame, clipY, frame + 0x25c) = fptosi3;
                        Member(DunEnterBoardFrame, clipHeight, frame + 0x258) = 32;
                        Member(DunEnterBoardFrame, clipV, frame + 0x254) = 32;
                        MenuTextureClip(frame + 0x25c, frame + 0x254, frame + 0x258, n2 - 10, n3);
                        if (int(Member(DunEnterBoardFrame, clipY, frame + 0x25c)) < n3)
                        {
                            uint32_t n9 = i2 + 0x1da8bf5;
                            uint32_t n10 = Element(DEnterMenu, maxAtla, uint32_t(i2 + 0x1da8b91)) - Element(DEnterMenu, atla, n9);
                            for (uint32_t n11 = 0; turn(int(n11) < int(n10)); n11++)
                            {
                                clipHeight5 = Member(DunEnterBoardFrame, clipHeight, frame + 0x258);
                                clipV4 = Member(DunEnterBoardFrame, clipV, frame + 0x254);
                                Pointer<IntRect>(frame + 0x220)->x = Float(Float::raw(0x48)).bits;
                                Member(IntRect, y, frame + 0x224) = clipV4;
                                Member(IntRect, w, frame + 0x228) = Float(Float::raw(0x20)).bits;
                                Member(IntRect, h, frame + 0x22c) = clipHeight5;
                                clipY5 = Member(DunEnterBoardFrame, clipY, frame + 0x25c);
                                Pointer<IntRect>(frame + 0x210)->x = i4;
                                Member(IntRect, y, frame + 0x214) = clipY5;
                                Member(IntRect, w, frame + 0x218) = Float(Float::raw(0x20)).bits;
                                Member(IntRect, h, frame + 0x21c) = clipHeight5;
                                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x210, frame + 0x220, a2);
                                i4 += 26;
                            }
                            for (uint32_t n12 = 0; turn(int(n12) < *Pointer<uint8_t>(n9)); n12++)
                            {
                                clipHeight6 = Member(DunEnterBoardFrame, clipHeight, frame + 0x258);
                                clipV5 = Member(DunEnterBoardFrame, clipV, frame + 0x254);
                                Pointer<IntRect>(frame + 0x240)->x = Float(Float::raw(0x68)).bits;
                                Member(IntRect, y, frame + 0x244) = clipV5;
                                Member(IntRect, w, frame + 0x248) = Float(Float::raw(0x20)).bits;
                                Member(IntRect, h, frame + 0x24c) = clipHeight6;
                                clipY6 = Member(DunEnterBoardFrame, clipY, frame + 0x25c);
                                Pointer<IntRect>(frame + 0x230)->x = i4;
                                Member(IntRect, y, frame + 0x234) = clipY6;
                                Member(IntRect, w, frame + 0x238) = Float(Float::raw(0x20)).bits;
                                Member(IntRect, h, frame + 0x23c) = clipHeight6;
                                DrawMenu2DSprite(w.dunEnterTexture, frame + 0x230, frame + 0x240, a2);
                                i4 += 26;
                            }
                        }
                    }
                    fptosi3 += 40;
                }
            }
        }
        MenuTextureReload(int16_t(Pointer<CTexture>(w.dunEnterTexture)->group));
        int i5 = fptosi(asFloat(dEnterMenu().listY)) - 1;
        for (int i6 = 0; turn(i6 < 100); i6++)
        {
            if (i6 == Element(DunFloorCounts, counts, uint32_t((int8_t(dEnterMenu().dungeon) << 2) + 0x294150)) - 1)
                break;
            if (int8_t(dEnterMenu().floors) - 1 >= i6)
            {
                int n13 = n + 366;
                if (i5 < n3)
                    DrawGetAtoraNumBoard(i6, n13, i5, n2, n3, a2);
                i5 += 40;
            }
        }
        DunEnterBoardWaku(n, a1, a2);
    }

    // void DrawEnemyNum(int, int, int, int, int, int): a number drawn with the board's digits.
    DC_FUNCTION(0x227ec0, "DrawEnemyNum__Fiiiiii", void, DrawEnemyNum, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xc0> frame;
        int i = a0;
        int n = a4;
        int numberKeta = GetNumberKeta(n);
        for (;;)
        {
            if (numberKeta <= 0)
                return;
            loopTurned();
            Pointer<MenuClipY>(frame + 0xb4)->y = a1;
            int n2 = n % 10;
            i -= 11;
            Pointer<MenuClipV>(frame + 0xb8)->v = 72;
            Pointer<MenuClipHeight>(frame + 0xbc)->height = 12;
            MenuTextureClip(frame + 0xb4, frame + 0xb8, frame + 0xbc, a2, a3);
            int height = Pointer<MenuClipHeight>(frame + 0xbc)->height;
            int v = Pointer<MenuClipV>(frame + 0xb8)->v;
            Pointer<IntRect>(frame + 0xa0)->x = n2 * 12 + 32;
            Member(IntRect, y, frame + 0xa4) = v;
            Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0xc)).bits;
            Member(IntRect, h, frame + 0xac) = height;
            int y = Pointer<MenuClipY>(frame + 0xb4)->y;
            Pointer<IntRect>(frame + 0x90)->x = i;
            Member(IntRect, y, frame + 0x94) = y;
            Member(IntRect, w, frame + 0x98) = Float(Float::raw(0xc)).bits;
            Member(IntRect, h, frame + 0x9c) = height - 1;
            DrawMenu2DSprite(world().dunEnterTexture, frame + 0x90, frame + 0xa0, a5);
            n = n / 10;
            numberKeta--;
        }
    }

    // void DrawGetAtoraNumBoard(int, int, int, int, int, int): the Atla got on a floor drawn.
    DC_FUNCTION(0x228020, "DrawGetAtoraNumBoard__Fiiiiii", void, DrawGetAtoraNumBoard, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xc0> frame;
        World &w = world();
        Pointer<MenuClipY>(frame + 0xb4)->y = a2;
        Pointer<MenuClipV>(frame + 0xb8)->v = 32;
        Pointer<MenuClipHeight>(frame + 0xbc)->height = 36;
        if (a3 >= a2 + 36)
            return;
        if (a2 >= a4)
            return;
        MenuTextureClip(frame + 0xb4, frame + 0xb8, frame + 0xbc, a3, a4);
        int height = Pointer<MenuClipHeight>(frame + 0xbc)->height;
        int v = Pointer<MenuClipV>(frame + 0xb8)->v;
        Pointer<IntRect>(frame + 0x80)->x = Float(Float::raw(0x88)).bits;
        Member(IntRect, y, frame + 0x84) = v;
        Member(IntRect, w, frame + 0x88) = Float(Float::raw(0x2b)).bits;
        Member(IntRect, h, frame + 0x8c) = height;
        int y = Pointer<MenuClipY>(frame + 0xb4)->y;
        Pointer<IntRect>(frame + 0x70)->x = a1;
        Member(IntRect, y, frame + 0x74) = y;
        Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x2b)).bits;
        Member(IntRect, h, frame + 0x7c) = height;
        DrawMenu2DSprite(w.dunEnterTexture, frame + 0x70, frame + 0x80, a5);
        Pointer<MenuClipY>(frame + 0xb4)->y = a2 + 8;
        int atla = Element(DEnterMenu, atla, uint32_t(a0 + 0x1da8bf5));
        int y2 = Pointer<MenuClipY>(frame + 0xb4)->y;
        if (a3 < y2)
            DrawDunNumberClip(a1 + 5, y2, a3, a4, atla, a5);
        Pointer<MenuClipY>(frame + 0xb4)->y = a2 + 16;
        DrawDunNumberClip(a1 + 27, Pointer<MenuClipY>(frame + 0xb4)->y, a3, a4, Element(DEnterMenu, maxAtla, uint32_t(a0 + 0x1da8b91)), a5);
        int kills = int16_t(Element(DEnterMenu, kills, uint32_t((a0 << 1) + 0x1da8c5a)));
        int n = a1 + 54;
        Pointer<MenuClipY>(frame + 0xb4)->y = a2 + 1;
        Pointer<MenuClipV>(frame + 0xb8)->v = 32;
        Pointer<MenuClipHeight>(frame + 0xbc)->height = 35;
        MenuTextureClip(frame + 0xb4, frame + 0xb8, frame + 0xbc, a3, a4);
        int y3 = Pointer<MenuClipY>(frame + 0xb4)->y;
        if (y3 < a4)
        {
            int height2 = Pointer<MenuClipHeight>(frame + 0xbc)->height;
            int v2 = Pointer<MenuClipV>(frame + 0xb8)->v;
            Pointer<IntRect>(frame + 0xa0)->x = Float(Float::raw(0xb3)).bits;
            Member(IntRect, y, frame + 0xa4) = v2;
            Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x1e)).bits;
            Member(IntRect, h, frame + 0xac) = height2;
            Pointer<IntRect>(frame + 0x90)->x = n;
            Member(IntRect, y, frame + 0x94) = y3;
            Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x1e)).bits;
            Member(IntRect, h, frame + 0x9c) = height2;
            DrawMenu2DSprite(w.dunEnterTexture, frame + 0x90, frame + 0xa0, a5);
        }
        Pointer<MenuClipY>(frame + 0xb4)->y = a2 + 16;
        int y4 = Pointer<MenuClipY>(frame + 0xb4)->y;
        if (y4 >= a4 - 4)
            return;
        DrawEnemyNum(n + 68, y4, a3, a4 - 6, kills, a5);
    }

    // void DrawDunNumberClip(int, int, int, int, int, int): a floor's number drawn, clipped.
    DC_FUNCTION(0x228270, "DrawDunNumberClip__Fiiiiii", void, DrawDunNumberClip, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x80> frame;
        Member(ArgSpills, r5, frame + 0x74) = a1;
        int n = a4 * 12 + 32;
        Pointer<MenuClipV>(frame + 0x78)->v = 72;
        Pointer<MenuClipHeight>(frame + 0x7c)->height = 12;
        MenuTextureClip(frame + 0x74, frame + 0x78, frame + 0x7c, a2, a3);
        int r5 = Member(ArgSpills, r5, frame + 0x74);
        if (r5 >= a3)
            return;
        int height = Pointer<MenuClipHeight>(frame + 0x7c)->height;
        int v = Pointer<MenuClipV>(frame + 0x78)->v;
        Pointer<IntRect>(frame + 0x60)->x = n;
        Member(IntRect, y, frame + 0x64) = v;
        Member(IntRect, w, frame + 0x68) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x6c) = height;
        Pointer<IntRect>(frame + 0x50)->x = a0;
        Member(IntRect, y, frame + 0x54) = r5;
        Member(IntRect, w, frame + 0x58) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x5c) = height;
        DrawMenu2DSprite(world().dunEnterTexture, frame + 0x50, frame + 0x60, a5);
    }

    // int InitDunEnterMenu(int, int, int): the dungeon-entry menu set up: its status (dunEnterStatus), the floors'
    // Atlas and kills, its background and messages read (dunEnterLoadFrame cleared).
    DC_FUNCTION(0x226110, "InitDunEnterMenu__Fiii", void, InitDunEnterMenu, (int a0, int a1, int a2))
    {
        Frame<0xb0> frame;
        World &w = world();
        CSaveData_QuestDungeon(w.saveDataPtr, a1, 1);
        w.dunEnterStatus = w.dunStatus;
        StartReadBG();
        int menuCalcBufAlignment = MenuCalcBufAlignment(w.readBuffer);
        dEnterMenu().dungeon = a1;
        GetPathReadDifferntLang(frame + 0x60);
        strcat(frame + 0x60, 0x29ee80);
        int n = frame + 0x60;
        sprintf(n, n, int(int8_t(dEnterMenu().dungeon)));
        LoadFileBG(frame + 0x60, menuCalcBufAlignment, frame + 0xac);
        ReadBG();
        w.dunEnterLoadFrame = 0;
        dEnterMenu().textureBlock = a0;
        dEnterMenu().loaded = 0;
        dEnterMenu().shown = 1;
        dEnterMenu().frame = 0;
        dEnterMenu().mode = 1;
        dEnterMenu().lastFloor = a2;
        if (a2 >= 0)
        {
            dEnterMenu().mode = 3;
            return;
        }
        int n2 = -1;
        int n3 = int8_t(*Pointer<uint8_t>(a1 + w.dunEnterStatus + 17087));
        if (a1 == 5)
        {
            int counts = Element(DunFloorCounts, counts, uint32_t((a1 << 2) + 0x294150));
            if (n3 >= counts)
                n3 = counts - 1;
            printf(int(0x29ee98), n3);
        }
        if (n3 >= 0)
            dEnterMenu().floors = n3 + 1;
        else
            dEnterMenu().floors = 1;
        for (int i = 0; turn(i < int(Element(DunFloorCounts, counts, uint32_t((a1 << 2) + 0x294150)))); i++)
        {
            int maxAtraNum = CDngStatusData_GetMaxAtraNum(w.dunEnterStatus, a1, i);
            int n4 = i + 0x1da8b91;
            Element(DEnterMenu, maxAtla, uint32_t(n4)) = maxAtraNum;
            int atraNum = CDngStatusData_GetAtraNum(w.dunEnterStatus, a1, i);
            int n5 = i + 0x1da8bf5;
            Element(DEnterMenu, atla, uint32_t(n5)) = atraNum;
            int chkKills = CDngStatusData_ChkKills(w.dunEnterStatus, a1, i);
            int n6 = (i << 1) + 0x1da8c5a;
            Element(DEnterMenu, kills, uint32_t(n6)) = chkKills;
            if (int16_t(Element(DEnterMenu, kills, uint32_t(n6))) >= 1000)
                Element(DEnterMenu, kills, uint32_t(n6)) = 999;
            if (n2 == -1 && Element(DEnterMenu, maxAtla, uint32_t(n4)) != Element(DEnterMenu, atla, uint32_t(n5)))
                n2 = i;
        }
        dEnterMenu().cursor = int8_t(dEnterMenu().floors) - 1;
        dEnterMenu().top = dEnterMenu().cursor;
        if (n2 >= 0)
        {
            dEnterMenu().cursor = n2;
            dEnterMenu().top = dEnterMenu().cursor;
        }
        int n7 = int8_t(dEnterMenu().floors) - 5;
        if (n7 < int8_t(dEnterMenu().top))
        {
            dEnterMenu().top = n7;
            if (int8_t(dEnterMenu().top) < 0)
                dEnterMenu().top = 0;
        }
        printf(int(0x29eeb0), int(int8_t(dEnterMenu().cursor)));
        printf(int(0x29eed0), int(int8_t(dEnterMenu().top)));
        dEnterMenu().listY = (118.0f - 40.0f * Float(int8_t(dEnterMenu().top))).bits;
        int floors = int8_t(dEnterMenu().floors);
        if (floors < 5)
            floors = 5;
        dEnterMenu().thumbY = (122.0f + 108.0f * Float(int8_t(dEnterMenu().top)) / Float(floors)).bits;
        CGamePad_SetAutoRepeat(0x1cbc540, 61455, 30, 5);
        CGamePad_MenuModeOn(0x1cbc540, 120);
    }

    // GetAttachVolumeForMsg(ATTACH_LIST *): a leaf (no calls).
    DC_FUNCTION(0x2260b0, "GetAttachVolumeForMsg__FP11ATTACH_LIST", int, GetAttachVolumeForMsg, (Pointer<AttachList> a0))
    {
        if (!a0)
            return 0;
        int values = 0;
        int itemId = int16_t(a0->itemId);
        if (itemId >= 91 && itemId < 95)
            values = int16_t(a0->values[itemId - 91]);
        if (itemId == 90)
            return int8_t(a0->weaponLevel);
        return values;
    }

    // ExitDunEnterMenu(): it calls CGamePad::AutoRepeatOff, CGamePad::MenuModeOff, MenuTextureReload,
    // DngActiveItemTextureCopy, DngActiveWeaponTextureCopy, CTextureManager::DeleteTextureBlock.
    DC_FUNCTION(0x226520, "ExitDunEnterMenu__Fv", void, ExitDunEnterMenu, ())
    {
        CGamePad_AutoRepeatOff(0x1cbc540);
        CGamePad_MenuModeOff(0x1cbc540);
        MenuTextureReload(int8_t(dEnterMenu().textureBlock));
        DngActiveItemTextureCopy();
        DngActiveWeaponTextureCopy();
        CTextureManager_DeleteTextureBlock(0x1c75870, int8_t(dEnterMenu().textureBlock));
    }

    // DunEnterMenuLoop(): it calls rand, ReadBG, DunEnterMenuKey, DunEnterDraw, CMenuItemStep::LoopStep,
    // ExitDunEnterMenu, CMenuItemStep::CheckItemVolume.
    DC_FUNCTION(0x226590, "DunEnterMenuLoop__Fv", int, DunEnterMenuLoop, ())
    {
        rand();
        ReadBG();
        int dunEnterMenuKey = DunEnterMenuKey();
        DunEnterDraw();
        CMenuItemStep_LoopStep(0x1dabc10, 60);
        if (dunEnterMenuKey < 0)
            return dunEnterMenuKey;
        ExitDunEnterMenu();
        CMenuItemStep_CheckItemVolume(0x1dabc10);
        return int8_t(dEnterMenu().picked);
    }

    // DrawDunEnterBack(int): it calls CTextureManager::GetTexture, DrawMenu2DSprite, MGFillBox.
    DC_FUNCTION(0x228350, "DrawDunEnterBack__Fi", void, DrawDunEnterBack, (int a0))
    {
        Frame<0x30> frame;
        DrawMenu2DSprite(CTextureManager_GetTexture2(0x1c75870, 0x29ef60, -1), 0x1da6a90, 0x1da6a90, 128);
        Pointer<IntRect>(frame + 0x20)->x = 0;
        Member(IntRect, y, frame + 0x24) = 0;
        Member(IntRect, w, frame + 0x28) = Float(Float::raw(0x2800)).bits;
        Member(IntRect, h, frame + 0x2c) = Float(Float::raw(0x1c00)).bits;
        MGFillBox(frame + 0x20, 10, 10, 10, ((a0 << 2) >> 7) & 255);
    }
}
