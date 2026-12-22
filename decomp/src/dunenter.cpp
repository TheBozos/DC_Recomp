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

    // void DunEnterDraw(): s0 the alpha, s1 the cursor's row y, s2/s3 a corner's width and height, s4 the corners'
    // texture y, s5 their right texture x, s6/s7/s8 the corners' screen y (top), y (bottom) and x (right), f20 the
    // breath.
    DC_FUNCTION(0x226d10, "DunEnterDraw__Fv", void, DunEnterDraw, ())
    {
        Frame<0x170> frame;
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<uint32_t> values(frame + 0xd0);
        Pointer<IntRect> intRect2(frame + 0xe0);
        World &w = world();
        setbilinear(0);
        *intRect = {0, 0, 10240, 7168};
        int n = 128;
        int n2 = 128;
        int mode2 = dEnterMenu().mode;
        if (mode2 == 1 && dEnterMenu().loaded)
        {
            int frame2 = dEnterMenu().frame;
            n2 = frame2 * 6;
            n = n2;
        }
        if (n < 0)
            n = 0;
        if (n >= 129)
            n = 128;
        if (dEnterMenu().loaded && mode2 != 3)
        {
            MenuTextureReload(dEnterMenu().textureBlock);
            DrawDunEnterBack(n);
            DunEnterBoard(70, 90, n);
            w.cursorVibeCnt++;
            if (w.cursorVibeCnt >= 0x107ac1)
                w.cursorVibeCnt = 0;
            if (!dEnterMenu().mode)
            {
                int n3 = dEnterMenu().cursor - dEnterMenu().top;
                int n4 = n3 * 40 + 116;
                if (!w.dunEnterCursorStarted)
                {
                    w.dunEnterCursorFrame = 0;
                    w.dunEnterCursorStarted = 1;
                }
                Float f2 = 0.2f * Float(w.dunEnterCursorFrame);
                uint32_t fptosi2 = fptosi(94.0f + f2);
                int fptosi3 = fptosi(Float(n4) + f2);
                int fptosi4 = fptosi(204.0f - f2);
                int fptosi5 = fptosi(Float(n4 + 24) - f2);
                copyBytes(values, 0x2941b0, 16);
                int n5 = values[3];
                int n6 = values[2];
                int n7 = values[1];
                DrawMenu2DSprite(w.dunEnterTexture, Rect(fptosi2, fptosi3, n6, n5), Rect(values[0], n7, n6, n5), n);
                int n8 = values[0] + n6;
                DrawMenu2DSprite(w.dunEnterTexture, Rect(fptosi4, fptosi3, n6, n5), Rect(n8, n7, n6, n5), n);
                int n9 = n7 + n5;
                DrawMenu2DSprite(w.dunEnterTexture, Rect(fptosi2, fptosi5, n6, n5), Rect(values[0], n9, n6, n5), n);
                DrawMenu2DSprite(w.dunEnterTexture, Rect(fptosi4, fptosi5, n6, n5), Rect(n8, n9, n6, n5), n);
                w.dunEnterCursorFrame++;
                int dunEnterCursorFrame = w.dunEnterCursorFrame;
                if (dunEnterCursorFrame < 0)
                    w.dunEnterCursorFrame = 0;
                else if (dunEnterCursorFrame >= 30)
                    w.dunEnterCursorFrame = 0;
                *intRect2 = {32, 96, 32, 32};
                DrawObjectVibe(73, n4 + 2, w.dunEnterTexture, intRect2, 0, n);
                DrawObjectVibe(70, n4, w.dunEnterTexture, intRect2, 128, n);
            }
            MenuTextureReload(commonMenuMes2().fontTexture);
            commonMenuMes2().fitToText = 1;
            commonMenuMes2().alpha = n;
            commonMenuMes2().y = 344;
            GetMenuCommonPutXY(CommonMenuMes2, 328 - (commonMenuMes2().cellW >> 1));
            ClsMes_Step(CommonMenuMes2);
            ClsMes_DrawMesWin(CommonMenuMes2);
        }
        else
            MGFillBox(intRect, 0, 0, 0, 128);
        int n3 = 128;
        int mode3 = dEnterMenu().mode;
        if (mode3 == 2)
        {
            int frame2 = dEnterMenu().frame;
            n3 = frame2 * 9;
        }
        else if (mode3 == 1)
        {
            int frame2 = dEnterMenu().frame;
            n3 = 128 - frame2 * 6;
        }
        if (n3 < 0)
            n3 = 0;
        if (n3 >= 129)
            n3 = 128;
        if (mode3 == 2 || mode3 == 1)
            MGFillBox(intRect, 0, 0, 0, n3 & 255);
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
        Pointer<TextureFileEntry> textureFileEntry(frame + 0x40);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0x4c);
        World &w = world();
        int mode2 = dEnterMenu().mode;
        if (mode2)
        {
            if (mode2 == 2)
            {
                dEnterMenu().frame++;
                if (dEnterMenu().frame < 47)
                    return -1;
                return 1;
            }
            if (mode2 != 3 && mode2 != 1)
                return -1;
            if (!dEnterMenu().loaded && !ReadBGSync())
            {
                copyBlock(textureFileEntry, 0x294180, 36, 16);
                int textureBlock = dEnterMenu().textureBlock;
                textureFileEntry->slot = textureBlock;
                textureFileEntry2->slot = textureBlock;
                Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
                textureFileEntry2->name = GetPackFile2(readBGFile->data, 0x29ef10 /* "dunenter.img" */, 0);
                CTextureManager_DeleteTextureBlock(TexManager, dEnterMenu().textureBlock);
                CTextureManager_CleanUpTextureList(TexManager);
                CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
                w.dunEnterTexture = Pointer<CTexture>(CTextureManager_GetTexture2(TexManager, 0x29ef20 /* "dunenter" */, dEnterMenu().textureBlock));
                w.dunEnterFloorTexture = CTextureManager_GetTexture2(TexManager, 0x29ef30 /* "kaisou" */, dEnterMenu().textureBlock);
                InitMenuMesSet(7, GetPackFile2(readBGFile->data, 0x29ef38 /* "dunlog.bin" */, 0));
                commonMenuMes2().mesId = -1;
                ClsMes_MakeMesWin(CommonMenuMes2, 10);
                dEnterMenu().loaded = 1;
                dEnterMenu().shown = 0;
                printf(0x29ef50 /* "tex enter end \n" */);
            }
            else
                w.dunEnterLoadFrame++;
            if (dEnterMenu().loaded)
                dEnterMenu().frame++;
            if (!dEnterMenu().loaded)
                return -1;
            if (dEnterMenu().frame < 31)
                return -1;
            dEnterMenu().mode = 0;
            dEnterMenu().frame = 0;
            if (dEnterMenu().lastFloor < 0)
                return -1;
            dEnterMenu().mode = 2;
            dEnterMenu().picked = uint8_t(dEnterMenu().lastFloor);
            return 1;
        }
        int cursor = dEnterMenu().cursor;
        int top2 = dEnterMenu().top;
        if (!CGamePad_Down(GamePad, 4096))
        {
            if (!CGamePad_Down(GamePad, 16384))
            {
                if (!CGamePad_Down(GamePad, 8202))
                {
                    if (CGamePad_Down(GamePad, 32773))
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
                int top3 = dEnterMenu().top;
                if (top3 + 4 < dEnterMenu().cursor)
                    dEnterMenu().top = top3 + 1;
            }
        }
        else
        {
            dEnterMenu().cursor--;
            int top3 = dEnterMenu().top;
            if (dEnterMenu().cursor < top3)
                dEnterMenu().top = top3 - 1;
        }
        if (dEnterMenu().top < 0 || dEnterMenu().cursor < 0)
        {
            dEnterMenu().cursor = 0;
            dEnterMenu().top = 0;
        }
        int n = dEnterMenu().floors - 1;
        if (n < dEnterMenu().cursor)
        {
            dEnterMenu().cursor = n;
            dEnterMenu().top = dEnterMenu().cursor - 4;
            if (dEnterMenu().top < 0)
                dEnterMenu().top = 0;
        }
        int n2 = dEnterMenu().floors - 1;
        if (n2 < dEnterMenu().cursor)
            dEnterMenu().cursor = n2;
        int floors = dEnterMenu().floors;
        if (floors < 6)
        {
            int n3 = floors - 1;
            if (n3 < dEnterMenu().cursor || n3 < dEnterMenu().top)
            {
                dEnterMenu().cursor = floors - 1;
                dEnterMenu().top = 0;
            }
        }
        else
        {
            int n3 = floors - 5;
            if (n3 < dEnterMenu().top)
            {
                dEnterMenu().top = n3;
                if (dEnterMenu().top < 0)
                {
                    dEnterMenu().top = 0;
                    dEnterMenu().cursor = 0;
                }
            }
        }
        if (dEnterMenu().top < 0 || dEnterMenu().cursor < 0)
        {
            dEnterMenu().top = 0;
            dEnterMenu().cursor = 0;
        }
        if (abs(dEnterMenu().top - top2) >= 5)
        {
            dEnterMenu().listY = 118.0f - 40.0f * Float(dEnterMenu().top);
            dEnterMenu().thumbY = 122.0f + 108.0f * Float(dEnterMenu().top) / Float(dEnterMenu().floors);
        }
        if (cursor != dEnterMenu().cursor || top2 != dEnterMenu().top)
            ComMenuSePlay(0);
        if (CGamePad_Down(GamePad, 64))
        {
            dEnterMenu().picked = uint8_t(dEnterMenu().cursor);
            dEnterMenu().mode = 2;
            ComMenuSePlay(1);
        }
        if (!CGamePad_Down(GamePad, 32))
            return -1;
        ComMenuSePlay(2);
        return -1;
    }

    // void DrawDunEnterFloorName(int x, int y, int floor, int top, int bottom, int alpha): a floor's row in the
    // dungeon-entry menu, clipped to the list (MenuTextureClip): the dungeon's name (the "kaisou" texture, world.h:
    // dunEnterFloorTexture, its 112 x 28 strip by the dungeon 0x1DA8B80, the second column from the sixth) and the
    // floor's number (DrawMenuNumber), its x by the digits, the dungeon and the language (0x2941E0's offsets, 7 a
    // language); the fifth dungeon's floors by their level (BtGetFloorLevel).
    DC_FUNCTION(0x2283f0, "DrawDunEnterFloorName__Fiiiiii", void, DrawDunEnterFloorName, (int x4, int y4, int floor2, int top2, int bottom, int alpha))
    {
        Frame<0x110> frame;
        Pointer<uint64_t> value(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x90);
        Pointer<ScreenRect> screenRect(frame + 0xd0);
        Pointer<int> value2(frame + 0x104);
        Pointer<int> value3(frame + 0x108);
        Pointer<int> value4(frame + 0x10c);
        World &w = world();
        int btGetFloorLevel = floor2;
        *value2 = y4;
        if (y4 >= bottom)
            return;
        *value3 = 28;
        int n = 0;
        int dungeon = dEnterMenu().dungeon;
        *value4 = dungeon << 5;
        if (dungeon >= 6)
        {
            n = 128;
            *value4 = (dungeon - 6) << 5;
        }
        MenuTextureClip(value2, value4, value3, top2, bottom);
        int n2 = *value2;
        int n3 = *value3;
        if (n2 + n3 >= top2)
        {
            DrawMenu2DSprite(w.dunEnterFloorTexture, Rect(x4, n2, 112, n3), Rect(n, *value4, 112, n3), alpha);
        }
        if (dEnterMenu().dungeon == 5)
            btGetFloorLevel = BtGetFloorLevel(btGetFloorLevel - 1);
        int n4 = 0;
        if (btGetFloorLevel < 10)
            n4 = -6;
        int dungeon2 = dEnterMenu().dungeon;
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
        copyBlock(bytes, 0x2941e0, 48, 16);
        bytes[48] = *Pointer<uint8_t>(0x294210 /* "d" */);
        int menuLangFlag = GetMenuLangFlag();
        int n5 = n4 + (x4 + int8_t(*Pointer<uint8_t>(dEnterMenu().dungeon + (menuLangFlag * 7 + value.address) + 144)));
        *value2 = y4;
        copyBytes(screenRect, 0x294220, 16);
        if (y4 + *value3 < top2)
            return;
        *value = uint64_t(alpha);
        DrawMenuNumber2(btGetFloorLevel, n5, y4, screenRect, w.dunEnterFloorTexture, 0, top2, bottom, *value);
    }

    // void DunEnterBoardWaku(int, int, int): the dungeon entry board's frame drawn.
    DC_FUNCTION(0x227250, "DunEnterBoardWaku__Fiii", void, DunEnterBoardWaku, (int a0, int a1, int a2))
    {
        World &w = world();
        DrawMenu2DSprite(w.dunEnterTexture, Rect(a0, a1 - 1, 32, 250), Rect(0, 0, 32, 248), a2);
        DrawMenu2DSprite(w.dunEnterTexture, Rect(a0 + 32, a1, 460, 32), Rect(32, 0, 440, 32), a2);
        DrawMenu2DSprite(w.dunEnterTexture, Rect(a0 + 492, a1 - 1, 40, 250), Rect(472, 0, 40, 248), a2);
        DrawMenu2DSprite(w.dunEnterTexture, Rect(a0 + 32, a1 + 217, 460, 32), Rect(32, 216, 440, 32), a2);
        int floors = dEnterMenu().floors;
        if (floors < 5)
            floors = 5;
        int n = a0 + 508;
        int fptosi2 = fptosi(32.0f + Float(a1) + 108.0f * Float(dEnterMenu().top) / Float(floors));
        Float thumbY = dEnterMenu().thumbY;
        Float f2 = thumbY + (Float(fptosi2) - thumbY) / 4.0f;
        dEnterMenu().thumbY = f2;
        int fptosi3 = fptosi(f2);
        int fptosi4;
        for (fptosi4 = fptosi(540.0f / Float(floors)); turn(a1 + 152 < fptosi3 + (fptosi4 + 8)); fptosi4--)
        {
        }
        DrawMenu2DSprite(w.dunEnterTexture, Rect(n, fptosi3, 8, 4), Rect(96, 96, 8, 4), a2);
        DrawMenu2DSprite(w.dunEnterTexture, Rect(n, fptosi3 + 4, 8, fptosi4), Rect(96, 100, 8, 4), a2);
        DrawMenu2DSprite(w.dunEnterTexture, Rect(n, fptosi3 + fptosi4 + 4, 8, 4), Rect(96, 104, 8, 4), a2);
        int n2 = a0 + 40;
        int n3 = a1 - 20;
        int dungeon = dEnterMenu().dungeon;
        int n4 = dungeon;
        if (dungeon >= 6)
            n4 = 5;
        int n5 = (n4 / 3) << 8;
        int n6 = n4 % 3;
        int n7 = n6 * 40 + 256;
        if (dungeon != 6)
        {
            DrawMenu2DSprite(w.dunEnterTexture, Rect(n2, n3, 256, 40), Rect(n5, n7, 256, 40), a2);
            return;
        }
        DrawMenu2DSprite(w.dunEnterTexture, Rect(n2, n3, 128, 35), Rect(32, 128, 128, 36), a2);
        DrawMenu2DSprite(w.dunEnterTexture, Rect(n2 + 128, n3, 128, 35), Rect(32, 164, 128, 36), a2);
    }

    // void DunEnterBoard(int, int, int): the dungeon entry board drawn: the floors, the monsters left, the Atla got.
    DC_FUNCTION(0x227700, "DunEnterBoard__Fiii", void, DunEnterBoard, (int a0, int a1, int a2))
    {
        Frame<0x260> frame;
        Pointer<DunEnterBoardFrame> dunEnterBoardFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x140);
        Pointer<IntRect> intRect2(frame + 0x150);
        Pointer<uint64_t> values(frame + 0x160);
        Pointer<IntRect> intRect3(frame + 0x1d0);
        Pointer<IntRect> intRect4(frame + 0x220);
        Pointer<IntRect> intRect5(frame + 0x240);
        World &w = world();
        uint32_t n = a0;
        Float f2 = Float(a0);
        int n2 = a1 + 25;
        int n3 = a1 + 239;
        int top2 = dEnterMenu().top;
        int n4 = a1 + 28 - top2 * 40;
        int fptosi2 = fptosi(Float(n4) - dEnterMenu().listY);
        dEnterMenu().listY += Float(fptosi2 >> 2);
        if (abs(fptosi2) < 2)
            dEnterMenu().listY = Float(n4);
        int fptosi3 = fptosi(dEnterMenu().listY);
        *intRect = {32, 32, 40, 7};
        int n5 = (a2 * 80) >> 7;
        int fptosi4 = fptosi(32.0f + f2);
        if (!dEnterMenu().top)
        {
            DrawMenu2DSprite(w.dunEnterTexture, Rect(fptosi4 - 10, 115, 10, 3), intRect, n5);
            for (int i = 0; turn(i < 11); i++)
            {
                DrawMenu2DSprite(w.dunEnterTexture, Rect(fptosi4, 115, 40, 3), intRect, n5);
                fptosi4 += 40;
            }
            DrawMenu2DSprite(w.dunEnterTexture, Rect(fptosi4, 115, 10, 3), intRect, n5);
        }
        int n6 = n + 32;
        for (int i = 0; turn(i < 100); i++)
        {
            dunEnterBoardFrame->clipV = 32;
            dunEnterBoardFrame->clipHeight = 40;
            dunEnterBoardFrame->clipY = fptosi3;
            Float f3 = Float(n6);
            if (fptosi3 >= n3)
                break;
            if (n2 >= fptosi3 + 40)
                fptosi3 += 40;
            else
            {
                MenuTextureClip(AddressOf(dunEnterBoardFrame, clipY), AddressOf(dunEnterBoardFrame, clipV), AddressOf(dunEnterBoardFrame, clipHeight), n2, n3);
                int clipHeight = dunEnterBoardFrame->clipHeight;
                int clipV = dunEnterBoardFrame->clipV;
                *intRect2 = {32, clipV, 10, clipHeight};
                uint32_t clipY = dunEnterBoardFrame->clipY;
                DrawMenu2DSprite(w.dunEnterTexture, Rect(fptosi(f3 - 10.0f), clipY, 10, clipHeight), intRect2, n5);
                for (int i2 = 0; turn(i2 < 12); i2++)
                {
                    uint32_t clipHeight2 = dunEnterBoardFrame->clipHeight;
                    int clipV2 = dunEnterBoardFrame->clipV;
                    *intRect3 = {32, clipV2, 40, clipHeight2};
                    uint32_t clipY2 = dunEnterBoardFrame->clipY;
                    DrawMenu2DSprite(w.dunEnterTexture, Rect(fptosi(f3), clipY2, 40, clipHeight2), intRect3, n5);
                    f3 += 40.0f;
                }
                int clipHeight2 = dunEnterBoardFrame->clipHeight;
                uint32_t clipY2 = dunEnterBoardFrame->clipY;
                DrawMenu2DSprite(w.dunEnterTexture, Rect(fptosi(f3), clipY2, 10, clipHeight2), intRect2, n5);
                if (dEnterMenu().floors - 1 < i)
                    fptosi3 += 40;
                else
                {
                    dunEnterBoardFrame->clipY = fptosi3 + 4;
                    DrawDunEnterFloorName(n6, dunEnterBoardFrame->clipY, i + 1, n2, n3, a2);
                    int dungeon = dEnterMenu().dungeon;
                    if (i == Element(DunFloorCounts, counts, (maxFloorTbl_3 + dungeon * 4).address) - 1)
                    {
                        uint64_t dword10 = dunEnterBoardInit().dword10;
                        copyBytes(values, 0x2941c0, 16);
                        values[2] = dword10;
                        int n7 = n6 + 130;
                        dunEnterBoardFrame->clipY = fptosi3 + 6;
                        dunEnterBoardFrame->clipHeight = 24;
                        dunEnterBoardFrame->clipV = dungeon * 24 + 32;
                        MenuTextureClip(AddressOf(dunEnterBoardFrame, clipY), AddressOf(dunEnterBoardFrame, clipV), AddressOf(dunEnterBoardFrame, clipHeight), n2, n3);
                        int clipY3 = dunEnterBoardFrame->clipY;
                        if (clipY3 < n3)
                        {
                            int clipHeight3 = dunEnterBoardFrame->clipHeight;
                            int clipV2 = dunEnterBoardFrame->clipV;
                            DrawMenu2DSprite(w.dunEnterTexture, Rect(n7, clipY3, 220, clipHeight3), Rect(252, clipV2, 220, clipHeight3), a2);
                        }
                    }
                    else if (dungeon < 6)
                    {
                        int i2 = n6 + 114;
                        dunEnterBoardFrame->clipY = fptosi3;
                        dunEnterBoardFrame->clipHeight = 32;
                        dunEnterBoardFrame->clipV = 32;
                        MenuTextureClip(AddressOf(dunEnterBoardFrame, clipY), AddressOf(dunEnterBoardFrame, clipV), AddressOf(dunEnterBoardFrame, clipHeight), n2 - 10, n3);
                        if (dunEnterBoardFrame->clipY < n3)
                        {
                            uint32_t n7 = g_DEnterMenu->maxAtla[i] - g_DEnterMenu->atla[i];
                            for (uint32_t n8 = 0; turn(int(n8) < int(n7)); n8++)
                            {
                                int clipHeight3 = dunEnterBoardFrame->clipHeight;
                                int clipV2 = dunEnterBoardFrame->clipV;
                                *intRect4 = {72, clipV2, 32, clipHeight3};
                                int clipY3 = dunEnterBoardFrame->clipY;
                                DrawMenu2DSprite(w.dunEnterTexture, Rect(i2, clipY3, 32, clipHeight3), intRect4, a2);
                                i2 += 26;
                            }
                            for (uint32_t n8 = 0; turn(int(n8) < g_DEnterMenu->atla[i]); n8++)
                            {
                                int clipHeight3 = dunEnterBoardFrame->clipHeight;
                                int clipV2 = dunEnterBoardFrame->clipV;
                                *intRect5 = {104, clipV2, 32, clipHeight3};
                                int clipY3 = dunEnterBoardFrame->clipY;
                                DrawMenu2DSprite(w.dunEnterTexture, Rect(i2, clipY3, 32, clipHeight3), intRect5, a2);
                                i2 += 26;
                            }
                        }
                    }
                    fptosi3 += 40;
                }
            }
        }
        MenuTextureReload(w.dunEnterTexture->group);
        int i = fptosi(dEnterMenu().listY) - 1;
        for (int i2 = 0; turn(i2 < 100); i2++)
        {
            if (i2 == Element(DunFloorCounts, counts, (maxFloorTbl_3 + dEnterMenu().dungeon * 4).address) - 1)
                break;
            if (dEnterMenu().floors - 1 >= i2)
            {
                int n7 = n + 366;
                if (i < n3)
                    DrawGetAtoraNumBoard(i2, n7, i, n2, n3, a2);
                i += 40;
            }
        }
        DunEnterBoardWaku(n, a1, a2);
    }

    // void DrawEnemyNum(int, int, int, int, int, int): a number drawn with the board's digits.
    DC_FUNCTION(0x227ec0, "DrawEnemyNum__Fiiiiii", void, DrawEnemyNum, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xc0> frame;
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<MenuClipY> menuClipY(frame + 0xb4);
        Pointer<MenuClipV> menuClipV(frame + 0xb8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xbc);
        int i = a0;
        int n = a4;
        for (int numberKeta = GetNumberKeta(n); turn(numberKeta > 0); numberKeta--)
        {
            menuClipY->y = a1;
            int n2 = n % 10;
            i -= 11;
            menuClipV->v = 72;
            menuClipHeight->height = 12;
            MenuTextureClip(menuClipY, menuClipV, menuClipHeight, a2, a3);
            int height = menuClipHeight->height;
            int v = menuClipV->v;
            *intRect = {n2 * 12 + 32, v, 12, height};
            int y4 = menuClipY->y;
            DrawMenu2DSprite(world().dunEnterTexture, Rect(i, y4, 12, height - 1), intRect, a5);
            n = n / 10;
        }
    }

    // void DrawGetAtoraNumBoard(int, int, int, int, int, int): the Atla got on a floor drawn.
    DC_FUNCTION(0x228020, "DrawGetAtoraNumBoard__Fiiiiii", void, DrawGetAtoraNumBoard, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xc0> frame;
        Pointer<IntRect> intRect(frame + 0x80);
        Pointer<MenuClipY> menuClipY(frame + 0xb4);
        Pointer<MenuClipV> menuClipV(frame + 0xb8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xbc);
        World &w = world();
        menuClipY->y = a2;
        menuClipV->v = 32;
        menuClipHeight->height = 36;
        if (a3 >= a2 + 36)
            return;
        if (a2 >= a4)
            return;
        MenuTextureClip(menuClipY, menuClipV, menuClipHeight, a3, a4);
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        *intRect = {136, v, 43, height};
        int y4 = menuClipY->y;
        DrawMenu2DSprite(w.dunEnterTexture, Rect(a1, y4, 43, height), intRect, a5);
        menuClipY->y = a2 + 8;
        int atla = g_DEnterMenu->atla[a0];
        int y5 = menuClipY->y;
        if (a3 < y5)
            DrawDunNumberClip(a1 + 5, y5, a3, a4, atla, a5);
        menuClipY->y = a2 + 16;
        DrawDunNumberClip(a1 + 27, menuClipY->y, a3, a4, g_DEnterMenu->maxAtla[a0], a5);
        int kills = g_DEnterMenu->kills[a0];
        int n = a1 + 54;
        menuClipY->y = a2 + 1;
        menuClipV->v = 32;
        menuClipHeight->height = 35;
        MenuTextureClip(menuClipY, menuClipV, menuClipHeight, a3, a4);
        int y6 = menuClipY->y;
        if (y6 < a4)
        {
            int height2 = menuClipHeight->height;
            int v2 = menuClipV->v;
            DrawMenu2DSprite(w.dunEnterTexture, Rect(n, y6, 30, height2), Rect(179, v2, 30, height2), a5);
        }
        menuClipY->y = a2 + 16;
        int y7 = menuClipY->y;
        if (y7 >= a4 - 4)
            return;
        DrawEnemyNum(n + 68, y7, a3, a4 - 6, kills, a5);
    }

    // void DrawDunNumberClip(int, int, int, int, int, int): a floor's number drawn, clipped.
    DC_FUNCTION(0x228270, "DrawDunNumberClip__Fiiiiii", void, DrawDunNumberClip, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0x80> frame;
        Pointer<ArgSpills> argSpills(frame + 0x70);
        Pointer<MenuClipV> menuClipV(frame + 0x78);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0x7c);
        argSpills->r5 = a1;
        int n = a4 * 12 + 32;
        menuClipV->v = 72;
        menuClipHeight->height = 12;
        MenuTextureClip(AddressOf(argSpills, r5), menuClipV, menuClipHeight, a2, a3);
        int r5 = argSpills->r5;
        if (r5 >= a3)
            return;
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        DrawMenu2DSprite(world().dunEnterTexture, Rect(a0, r5, 12, height), Rect(n, v, 12, height), a5);
    }

    // int InitDunEnterMenu(int, int, int): the dungeon-entry menu set up: its status (dunEnterStatus), the floors'
    // Atlas and kills, its background and messages read (dunEnterLoadFrame cleared).
    DC_FUNCTION(0x226110, "InitDunEnterMenu__Fiii", void, InitDunEnterMenu, (int a0, int a1, int a2))
    {
        Frame<0xb0> frame;
        Pointer<char> text(frame + 0x60);
        Pointer<uint8_t> bytes(frame + 0xac);
        World &w = world();
        CSaveData_QuestDungeon(w.saveDataPtr, a1, 1);
        w.dunEnterStatus = w.dunStatus.address;
        StartReadBG();
        int menuCalcBufAlignment = MenuCalcBufAlignment(w.readBuffer);
        dEnterMenu().dungeon = a1;
        GetPathReadDifferntLang(text);
        strcat(text, 0x29ee80 /* "dunenter/dunenter%d.pak" */);
        sprintf(text, text, dEnterMenu().dungeon);
        LoadFileBG(text, menuCalcBufAlignment, bytes);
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
        int n = -1;
        int n2 = int8_t(*Pointer<uint8_t>(a1 + w.dunEnterStatus + 17087));
        if (a1 == 5)
        {
            int counts = Element(DunFloorCounts, counts, (maxFloorTbl_3 + a1 * 4).address);
            if (n2 >= counts)
                n2 = counts - 1;
            printf(0x29ee98 /* "maxfloor = %d\n" */, n2);
        }
        if (n2 >= 0)
            dEnterMenu().floors = n2 + 1;
        else
            dEnterMenu().floors = 1;
        for (int i = 0; turn(i < Element(DunFloorCounts, counts, (maxFloorTbl_3 + a1 * 4).address)); i++)
        {
            g_DEnterMenu->maxAtla[i] = CDngStatusData_GetMaxAtraNum(w.dunEnterStatus, a1, i);
            g_DEnterMenu->atla[i] = CDngStatusData_GetAtraNum(w.dunEnterStatus, a1, i);
            g_DEnterMenu->kills[i] = CDngStatusData_ChkKills(w.dunEnterStatus, a1, i);
            if (g_DEnterMenu->kills[i] >= 1000)
                g_DEnterMenu->kills[i] = 999;
            if (n == -1 && g_DEnterMenu->maxAtla[i] != g_DEnterMenu->atla[i])
                n = i;
        }
        dEnterMenu().cursor = dEnterMenu().floors - 1;
        dEnterMenu().top = uint8_t(dEnterMenu().cursor);
        if (n >= 0)
        {
            dEnterMenu().cursor = n;
            dEnterMenu().top = uint8_t(dEnterMenu().cursor);
        }
        int n3 = dEnterMenu().floors - 5;
        if (n3 < dEnterMenu().top)
        {
            dEnterMenu().top = n3;
            if (dEnterMenu().top < 0)
                dEnterMenu().top = 0;
        }
        printf(0x29eeb0 /* "DEnterMenu.select = %d\n" */, dEnterMenu().cursor);
        printf(0x29eed0 /* "DEnterMenu.topline = %d\n" */, dEnterMenu().top);
        dEnterMenu().listY = 118.0f - 40.0f * Float(dEnterMenu().top);
        int floors = dEnterMenu().floors;
        if (floors < 5)
            floors = 5;
        dEnterMenu().thumbY = 122.0f + 108.0f * Float(dEnterMenu().top) / Float(floors);
        CGamePad_SetAutoRepeat(GamePad, 61455, 30, 5);
        CGamePad_MenuModeOn(GamePad, 120);
    }

    // GetAttachVolumeForMsg(ATTACH_LIST *): a leaf (no calls).
    DC_FUNCTION(0x2260b0, "GetAttachVolumeForMsg__FP11ATTACH_LIST", int, GetAttachVolumeForMsg, (Pointer<AttachList> a0))
    {
        if (!a0)
            return 0;
        int values = 0;
        int itemId = a0->itemId;
        if (itemId >= 91 && itemId < 95)
            values = Element(AttachList, values, itemId * 2 + a0.address - 174);
        if (itemId == 90)
            return a0->weaponLevel;
        return values;
    }

    // ExitDunEnterMenu(): it calls CGamePad::AutoRepeatOff, CGamePad::MenuModeOff, MenuTextureReload,
    // DngActiveItemTextureCopy, DngActiveWeaponTextureCopy, CTextureManager::DeleteTextureBlock.
    DC_FUNCTION(0x226520, "ExitDunEnterMenu__Fv", void, ExitDunEnterMenu, ())
    {
        CGamePad_AutoRepeatOff(GamePad);
        CGamePad_MenuModeOff(GamePad);
        MenuTextureReload(dEnterMenu().textureBlock);
        DngActiveItemTextureCopy();
        DngActiveWeaponTextureCopy();
        CTextureManager_DeleteTextureBlock(TexManager, dEnterMenu().textureBlock);
    }

    // DunEnterMenuLoop(): it calls rand, ReadBG, DunEnterMenuKey, DunEnterDraw, CMenuItemStep::LoopStep,
    // ExitDunEnterMenu, CMenuItemStep::CheckItemVolume.
    DC_FUNCTION(0x226590, "DunEnterMenuLoop__Fv", int, DunEnterMenuLoop, ())
    {
        rand();
        ReadBG();
        int dunEnterMenuKey = DunEnterMenuKey();
        DunEnterDraw();
        CMenuItemStep_LoopStep(ItemVolumeStep, 60);
        if (dunEnterMenuKey < 0)
            return dunEnterMenuKey;
        ExitDunEnterMenu();
        CMenuItemStep_CheckItemVolume(ItemVolumeStep);
        return dEnterMenu().picked;
    }

    // DrawDunEnterBack(int): it calls CTextureManager::GetTexture, DrawMenu2DSprite, MGFillBox.
    DC_FUNCTION(0x228350, "DrawDunEnterBack__Fi", void, DrawDunEnterBack, (int a0))
    {
        Frame<0x30> frame;
        DrawMenu2DSprite(CTextureManager_GetTexture2(TexManager, 0x29ef60 /* "frame" */, -1), g_MenuDispRc, g_MenuDispRc, 128);
        MGFillBox(Rect(0, 0, 10240, 7168), 10, 10, 10, ((a0 << 2) >> 7) & 255);
    }
}
