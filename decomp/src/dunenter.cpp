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
        setbilinear(0);
        *intRect = {0, 0, 10240, 7168};
        int alpha = 128;
        int n = 128;
        int mode = dEnterMenu().mode;
        if (mode == 1 && dEnterMenu().loaded)
        {
            int frame2 = dEnterMenu().frame;
            n = frame2 * 6;
            alpha = n;
        }
        if (alpha < 0)
            alpha = 0;
        if (alpha >= 129)
            alpha = 128;
        if (dEnterMenu().loaded && mode != 3)
        {
            MenuTextureReload(dEnterMenu().textureBlock);
            DrawDunEnterBack(alpha);
            DunEnterBoard(70, 90, alpha);
            world().cursorVibeCnt++;
            if (world().cursorVibeCnt >= 0x107ac1)
                world().cursorVibeCnt = 0;
            if (!dEnterMenu().mode)
            {
                int n2 = dEnterMenu().cursor - dEnterMenu().top;
                int y = n2 * 40 + 116;
                if (!world().dunEnterCursorStarted)
                {
                    world().dunEnterCursorFrame = 0;
                    world().dunEnterCursorStarted = 1;
                }
                Float dunEnterCursorFrame = 0.2f * Float(world().dunEnterCursorFrame);
                uint32_t x = fptosi(94.0f + dunEnterCursorFrame);
                int y2 = fptosi(Float(y) + dunEnterCursorFrame);
                int x2 = fptosi(204.0f - dunEnterCursorFrame);
                int y3 = fptosi(Float(y + 24) - dunEnterCursorFrame);
                copyBytes(values, 0x2941b0, 16);
                int h = values[3];
                int w = values[2];
                int y4 = values[1];
                DrawMenu2DSprite(world().dunEnterTexture, Rect(x, y2, w, h), Rect(values[0], y4, w, h), alpha);
                int x3 = values[0] + w;
                DrawMenu2DSprite(world().dunEnterTexture, Rect(x2, y2, w, h), Rect(x3, y4, w, h), alpha);
                int y5 = y4 + h;
                DrawMenu2DSprite(world().dunEnterTexture, Rect(x, y3, w, h), Rect(values[0], y5, w, h), alpha);
                DrawMenu2DSprite(world().dunEnterTexture, Rect(x2, y3, w, h), Rect(x3, y5, w, h), alpha);
                world().dunEnterCursorFrame++;
                int dunEnterCursorFrame2 = world().dunEnterCursorFrame;
                if (dunEnterCursorFrame2 < 0)
                    world().dunEnterCursorFrame = 0;
                else if (dunEnterCursorFrame2 >= 30)
                    world().dunEnterCursorFrame = 0;
                *intRect2 = {32, 96, 32, 32};
                DrawObjectVibe(73, y + 2, world().dunEnterTexture, intRect2, 0, alpha);
                DrawObjectVibe(70, y, world().dunEnterTexture, intRect2, 128, alpha);
            }
            MenuTextureReload(commonMenuMes2().fontTexture);
            commonMenuMes2().fitToText = 1;
            commonMenuMes2().alpha = alpha;
            commonMenuMes2().y = 344;
            GetMenuCommonPutXY(CommonMenuMes2, 328 - (commonMenuMes2().cellW >> 1));
            ClsMes_Step(CommonMenuMes2);
            ClsMes_DrawMesWin(CommonMenuMes2);
        }
        else
            MGFillBox(intRect, 0, 0, 0, 128);
        int n2 = 128;
        int mode2 = dEnterMenu().mode;
        if (mode2 == 2)
        {
            int frame2 = dEnterMenu().frame;
            n2 = frame2 * 9;
        }
        else if (mode2 == 1)
        {
            int frame2 = dEnterMenu().frame;
            n2 = 128 - frame2 * 6;
        }
        if (n2 < 0)
            n2 = 0;
        if (n2 >= 129)
            n2 = 128;
        if (mode2 == 2 || mode2 == 1)
            MGFillBox(intRect, 0, 0, 0, n2 & 255);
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
        switch (dEnterMenu().mode)
        {
        case 0:
            break;
        case 1:
        case 3:
            if (!dEnterMenu().loaded && !ReadBGSync())
            {
                copyBlock(textureFileEntry, 0x294180, 36, 16);
                int textureBlock = dEnterMenu().textureBlock;
                textureFileEntry->slot = textureBlock;
                textureFileEntry2->slot = textureBlock;
                Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
                textureFileEntry2->name = GetPackFile2(readBGFile->data, 0x29ef10 /* "dunenter.img" */, 0);
                CTextureManager_DeleteTextureBlock(TexManager, dEnterMenu().textureBlock);
                CTextureManager_CleanUpTextureList(TexManager);
                CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
                w.dunEnterTexture = CTextureManager_GetTexture2(TexManager, 0x29ef20 /* "dunenter" */, dEnterMenu().textureBlock);
                w.dunEnterFloorTexture = CTextureManager_GetTexture2(TexManager, 0x29ef30 /* "kaisou" */, dEnterMenu().textureBlock).address;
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
        case 2:
            dEnterMenu().frame++;
            if (dEnterMenu().frame < 47)
                return -1;
            return 1;
        default:
            return -1;
        }
        int cursor = dEnterMenu().cursor;
        int top = dEnterMenu().top;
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
                int top2 = dEnterMenu().top;
                if (top2 + 4 < dEnterMenu().cursor)
                    dEnterMenu().top = top2 + 1;
            }
        }
        else
        {
            dEnterMenu().cursor--;
            int top2 = dEnterMenu().top;
            if (dEnterMenu().cursor < top2)
                dEnterMenu().top = top2 - 1;
        }
        if (dEnterMenu().top < 0 || dEnterMenu().cursor < 0)
        {
            dEnterMenu().cursor = 0;
            dEnterMenu().top = 0;
        }
        int cursor2 = dEnterMenu().floors - 1;
        if (cursor2 < dEnterMenu().cursor)
        {
            dEnterMenu().cursor = cursor2;
            dEnterMenu().top = dEnterMenu().cursor - 4;
            if (dEnterMenu().top < 0)
                dEnterMenu().top = 0;
        }
        int cursor3 = dEnterMenu().floors - 1;
        if (cursor3 < dEnterMenu().cursor)
            dEnterMenu().cursor = cursor3;
        int floors = dEnterMenu().floors;
        if (floors < 6)
        {
            int cursor4 = floors - 1;
            if (cursor4 < dEnterMenu().cursor || cursor4 < dEnterMenu().top)
            {
                dEnterMenu().cursor = floors - 1;
                dEnterMenu().top = 0;
            }
        }
        else
        {
            int top2 = floors - 5;
            if (top2 < dEnterMenu().top)
            {
                dEnterMenu().top = top2;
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
        if (abs(dEnterMenu().top - top) >= 5)
        {
            dEnterMenu().listY = 118.0f - 40.0f * Float(dEnterMenu().top);
            dEnterMenu().thumbY = 122.0f + 108.0f * Float(dEnterMenu().top) / Float(dEnterMenu().floors);
        }
        if (cursor != dEnterMenu().cursor || top != dEnterMenu().top)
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
    DC_FUNCTION(0x2283f0, "DrawDunEnterFloorName__Fiiiiii", void, DrawDunEnterFloorName, (int x, int y, int floor2, int top, int bottom, int alpha))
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
        *value2 = y;
        if (y >= bottom)
            return;
        *value3 = 28;
        int x2 = 0;
        int dungeon = dEnterMenu().dungeon;
        *value4 = dungeon << 5;
        if (dungeon >= 6)
        {
            x2 = 128;
            *value4 = (dungeon - 6) << 5;
        }
        MenuTextureClip(value2, value4, value3, top, bottom);
        int y2 = *value2;
        int h = *value3;
        if (y2 + h >= top)
        {
            DrawMenu2DSprite(w.dunEnterFloorTexture, Rect(x, y2, 112, h), Rect(x2, *value4, 112, h), alpha);
        }
        if (dEnterMenu().dungeon == 5)
            btGetFloorLevel = BtGetFloorLevel(btGetFloorLevel - 1);
        int n = 0;
        if (btGetFloorLevel < 10)
            n = -6;
        int dungeon2 = dEnterMenu().dungeon;
        if (dungeon2 == 5 || dungeon2 == 6)
        {
            if (btGetFloorLevel < 10)
                n = -12;
            if (btGetFloorLevel >= 10 && btGetFloorLevel < 100)
                n = -6;
            if (btGetFloorLevel >= 100)
            {
                n = 0;
                if (dungeon2 == 6 && GetMenuLangFlag() == 1)
                    n = 4;
            }
        }
        copyBlock(bytes, 0x2941e0, 48, 16);
        bytes[48] = *Pointer<uint8_t>(0x294210 /* "d" */);
        int menuLangFlag = GetMenuLangFlag();
        int dungeon3 = n + (x + int8_t(*Pointer<uint8_t>(dEnterMenu().dungeon + (menuLangFlag * 7 + value.address) + 144)));
        *value2 = y;
        copyBytes(screenRect, 0x294220, 16);
        if (y + *value3 < top)
            return;
        *value = uint64_t(alpha);
        DrawMenuNumber2(btGetFloorLevel, dungeon3, y, screenRect, w.dunEnterFloorTexture, 0, top, bottom, *value);
    }

    // void DunEnterBoardWaku(int, int, int): the dungeon entry board's frame drawn.
    DC_FUNCTION(0x227250, "DunEnterBoardWaku__Fiii", void, DunEnterBoardWaku, (int x, int y, int alpha))
    {
        World &w = world();
        DrawMenu2DSprite(w.dunEnterTexture, Rect(x, y - 1, 32, 250), Rect(0, 0, 32, 248), alpha);
        DrawMenu2DSprite(w.dunEnterTexture, Rect(x + 32, y, 460, 32), Rect(32, 0, 440, 32), alpha);
        DrawMenu2DSprite(w.dunEnterTexture, Rect(x + 492, y - 1, 40, 250), Rect(472, 0, 40, 248), alpha);
        DrawMenu2DSprite(w.dunEnterTexture, Rect(x + 32, y + 217, 460, 32), Rect(32, 216, 440, 32), alpha);
        int floors = dEnterMenu().floors;
        if (floors < 5)
            floors = 5;
        int x2 = x + 508;
        int top = fptosi(32.0f + Float(y) + 108.0f * Float(dEnterMenu().top) / Float(floors));
        Float thumbY = dEnterMenu().thumbY;
        Float thumbY2 = thumbY + (Float(top) - thumbY) / 4.0f;
        dEnterMenu().thumbY = thumbY2;
        int y2 = fptosi(thumbY2);
        int h;
        for (h = fptosi(540.0f / Float(floors)); turn(y + 152 < y2 + (h + 8)); h--)
        {
        }
        DrawMenu2DSprite(w.dunEnterTexture, Rect(x2, y2, 8, 4), Rect(96, 96, 8, 4), alpha);
        DrawMenu2DSprite(w.dunEnterTexture, Rect(x2, y2 + 4, 8, h), Rect(96, 100, 8, 4), alpha);
        DrawMenu2DSprite(w.dunEnterTexture, Rect(x2, y2 + h + 4, 8, 4), Rect(96, 104, 8, 4), alpha);
        int x3 = x + 40;
        int y3 = y - 20;
        int dungeon = dEnterMenu().dungeon;
        int n = dungeon;
        if (dungeon >= 6)
            n = 5;
        int x4 = (n / 3) << 8;
        int n2 = n % 3;
        int y4 = n2 * 40 + 256;
        if (dungeon != 6)
        {
            DrawMenu2DSprite(w.dunEnterTexture, Rect(x3, y3, 256, 40), Rect(x4, y4, 256, 40), alpha);
            return;
        }
        DrawMenu2DSprite(w.dunEnterTexture, Rect(x3, y3, 128, 35), Rect(32, 128, 128, 36), alpha);
        DrawMenu2DSprite(w.dunEnterTexture, Rect(x3 + 128, y3, 128, 35), Rect(32, 164, 128, 36), alpha);
    }

    // void DunEnterBoard(int, int, int): the dungeon entry board drawn: the floors, the monsters left, the Atla got.
    DC_FUNCTION(0x227700, "DunEnterBoard__Fiii", void, DunEnterBoard, (int a0, int a1, int alpha))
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
        Float f = Float(a0);
        int top = a1 + 25;
        int bottom = a1 + 239;
        int top2 = dEnterMenu().top;
        int n2 = a1 + 28 - top2 * 40;
        int listY = fptosi(Float(n2) - dEnterMenu().listY);
        dEnterMenu().listY += Float(listY >> 2);
        if (abs(listY) < 2)
            dEnterMenu().listY = Float(n2);
        int clipY = fptosi(dEnterMenu().listY);
        *intRect = {32, 32, 40, 7};
        int n3 = (alpha * 80) >> 7;
        int x = fptosi(32.0f + f);
        if (!dEnterMenu().top)
        {
            DrawMenu2DSprite(w.dunEnterTexture, Rect(x - 10, 115, 10, 3), intRect, n3);
            for (int i = 0; turn(i < 11); i++)
            {
                DrawMenu2DSprite(w.dunEnterTexture, Rect(x, 115, 40, 3), intRect, n3);
                x += 40;
            }
            DrawMenu2DSprite(w.dunEnterTexture, Rect(x, 115, 10, 3), intRect, n3);
        }
        int x2 = n + 32;
        for (int i = 0; turn(i < 100); i++)
        {
            dunEnterBoardFrame->clipV = 32;
            dunEnterBoardFrame->clipHeight = 40;
            dunEnterBoardFrame->clipY = clipY;
            Float x3 = Float(x2);
            if (clipY >= bottom)
                break;
            if (top >= clipY + 40)
                clipY += 40;
            else
            {
                MenuTextureClip(AddressOf(dunEnterBoardFrame, clipY), AddressOf(dunEnterBoardFrame, clipV), AddressOf(dunEnterBoardFrame, clipHeight), top, bottom);
                int clipHeight = dunEnterBoardFrame->clipHeight;
                int clipV = dunEnterBoardFrame->clipV;
                *intRect2 = {32, clipV, 10, clipHeight};
                uint32_t clipY2 = dunEnterBoardFrame->clipY;
                DrawMenu2DSprite(w.dunEnterTexture, Rect(fptosi(x3 - 10.0f), clipY2, 10, clipHeight), intRect2, n3);
                for (int i2 = 0; turn(i2 < 12); i2++)
                {
                    uint32_t clipHeight2 = dunEnterBoardFrame->clipHeight;
                    int clipV2 = dunEnterBoardFrame->clipV;
                    *intRect3 = {32, clipV2, 40, clipHeight2};
                    uint32_t clipY3 = dunEnterBoardFrame->clipY;
                    DrawMenu2DSprite(w.dunEnterTexture, Rect(fptosi(x3), clipY3, 40, clipHeight2), intRect3, n3);
                    x3 += 40.0f;
                }
                int clipHeight2 = dunEnterBoardFrame->clipHeight;
                uint32_t clipY3 = dunEnterBoardFrame->clipY;
                DrawMenu2DSprite(w.dunEnterTexture, Rect(fptosi(x3), clipY3, 10, clipHeight2), intRect2, n3);
                if (dEnterMenu().floors - 1 < i)
                    clipY += 40;
                else
                {
                    dunEnterBoardFrame->clipY = clipY + 4;
                    DrawDunEnterFloorName(x2, dunEnterBoardFrame->clipY, i + 1, top, bottom, alpha);
                    int dungeon = dEnterMenu().dungeon;
                    if (i == maxFloorTbl_3[dungeon] - 1)
                    {
                        uint64_t dword10 = dunEnterBoardInit().dword10;
                        copyBytes(values, 0x2941c0, 16);
                        values[2] = dword10;
                        int x4 = x2 + 130;
                        dunEnterBoardFrame->clipY = clipY + 6;
                        dunEnterBoardFrame->clipHeight = 24;
                        dunEnterBoardFrame->clipV = dungeon * 24 + 32;
                        MenuTextureClip(AddressOf(dunEnterBoardFrame, clipY), AddressOf(dunEnterBoardFrame, clipV), AddressOf(dunEnterBoardFrame, clipHeight), top, bottom);
                        int clipY4 = dunEnterBoardFrame->clipY;
                        if (clipY4 < bottom)
                        {
                            int clipHeight3 = dunEnterBoardFrame->clipHeight;
                            int clipV2 = dunEnterBoardFrame->clipV;
                            DrawMenu2DSprite(w.dunEnterTexture, Rect(x4, clipY4, 220, clipHeight3), Rect(252, clipV2, 220, clipHeight3), alpha);
                        }
                    }
                    else if (dungeon < 6)
                    {
                        int x4 = x2 + 114;
                        dunEnterBoardFrame->clipY = clipY;
                        dunEnterBoardFrame->clipHeight = 32;
                        dunEnterBoardFrame->clipV = 32;
                        MenuTextureClip(AddressOf(dunEnterBoardFrame, clipY), AddressOf(dunEnterBoardFrame, clipV), AddressOf(dunEnterBoardFrame, clipHeight), top - 10, bottom);
                        if (dunEnterBoardFrame->clipY < bottom)
                        {
                            uint32_t n4 = g_DEnterMenu->maxAtla[i] - g_DEnterMenu->atla[i];
                            for (uint32_t n5 = 0; turn(int(n5) < int(n4)); n5++)
                            {
                                int clipHeight3 = dunEnterBoardFrame->clipHeight;
                                int clipV2 = dunEnterBoardFrame->clipV;
                                *intRect4 = {72, clipV2, 32, clipHeight3};
                                int clipY4 = dunEnterBoardFrame->clipY;
                                DrawMenu2DSprite(w.dunEnterTexture, Rect(x4, clipY4, 32, clipHeight3), intRect4, alpha);
                                x4 += 26;
                            }
                            for (uint32_t atla = 0; turn(int(atla) < g_DEnterMenu->atla[i]); atla++)
                            {
                                int clipHeight3 = dunEnterBoardFrame->clipHeight;
                                int clipV2 = dunEnterBoardFrame->clipV;
                                *intRect5 = {104, clipV2, 32, clipHeight3};
                                int clipY4 = dunEnterBoardFrame->clipY;
                                DrawMenu2DSprite(w.dunEnterTexture, Rect(x4, clipY4, 32, clipHeight3), intRect5, alpha);
                                x4 += 26;
                            }
                        }
                    }
                    clipY += 40;
                }
            }
        }
        MenuTextureReload(w.dunEnterTexture->group);
        int i = fptosi(dEnterMenu().listY) - 1;
        for (int i2 = 0; turn(i2 < 100); i2++)
        {
            if (i2 == maxFloorTbl_3[dEnterMenu().dungeon] - 1)
                break;
            if (dEnterMenu().floors - 1 >= i2)
            {
                int n4 = n + 366;
                if (i < bottom)
                    DrawGetAtoraNumBoard(i2, n4, i, top, bottom, alpha);
                i += 40;
            }
        }
        DunEnterBoardWaku(n, a1, alpha);
    }

    // void DrawEnemyNum(int, int, int, int, int, int): a number drawn with the board's digits.
    DC_FUNCTION(0x227ec0, "DrawEnemyNum__Fiiiiii", void, DrawEnemyNum, (int a0, int y, int top, int bottom, int kills, int alpha))
    {
        Frame<0xc0> frame;
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<MenuClipY> menuClipY(frame + 0xb4);
        Pointer<MenuClipV> menuClipV(frame + 0xb8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xbc);
        int x = a0;
        int n = kills;
        for (int numberKeta = GetNumberKeta(n); turn(numberKeta > 0); numberKeta--)
        {
            menuClipY->y = y;
            int n2 = n % 10;
            x -= 11;
            menuClipV->v = 72;
            menuClipHeight->height = 12;
            MenuTextureClip(menuClipY, menuClipV, menuClipHeight, top, bottom);
            int height = menuClipHeight->height;
            int v = menuClipV->v;
            *intRect = {n2 * 12 + 32, v, 12, height};
            int y2 = menuClipY->y;
            DrawMenu2DSprite(world().dunEnterTexture, Rect(x, y2, 12, height - 1), intRect, alpha);
            n = n / 10;
        }
    }

    // void DrawGetAtoraNumBoard(int, int, int, int, int, int): the Atla got on a floor drawn.
    DC_FUNCTION(0x228020, "DrawGetAtoraNumBoard__Fiiiiii", void, DrawGetAtoraNumBoard, (int kill2, int x, int y, int top, int bottom, int alpha))
    {
        Frame<0xc0> frame;
        Pointer<IntRect> intRect(frame + 0x80);
        Pointer<MenuClipY> menuClipY(frame + 0xb4);
        Pointer<MenuClipV> menuClipV(frame + 0xb8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xbc);
        World &w = world();
        menuClipY->y = y;
        menuClipV->v = 32;
        menuClipHeight->height = 36;
        if (top >= y + 36)
            return;
        if (y >= bottom)
            return;
        MenuTextureClip(menuClipY, menuClipV, menuClipHeight, top, bottom);
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        *intRect = {136, v, 43, height};
        int y2 = menuClipY->y;
        DrawMenu2DSprite(w.dunEnterTexture, Rect(x, y2, 43, height), intRect, alpha);
        menuClipY->y = y + 8;
        int atla = g_DEnterMenu->atla[kill2];
        int y3 = menuClipY->y;
        if (top < y3)
            DrawDunNumberClip(x + 5, y3, top, bottom, atla, alpha);
        menuClipY->y = y + 16;
        DrawDunNumberClip(x + 27, menuClipY->y, top, bottom, g_DEnterMenu->maxAtla[kill2], alpha);
        int kills = g_DEnterMenu->kills[kill2];
        int x2 = x + 54;
        menuClipY->y = y + 1;
        menuClipV->v = 32;
        menuClipHeight->height = 35;
        MenuTextureClip(menuClipY, menuClipV, menuClipHeight, top, bottom);
        int y4 = menuClipY->y;
        if (y4 < bottom)
        {
            int height2 = menuClipHeight->height;
            int v2 = menuClipV->v;
            DrawMenu2DSprite(w.dunEnterTexture, Rect(x2, y4, 30, height2), Rect(179, v2, 30, height2), alpha);
        }
        menuClipY->y = y + 16;
        int y5 = menuClipY->y;
        if (y5 >= bottom - 4)
            return;
        DrawEnemyNum(x2 + 68, y5, top, bottom - 6, kills, alpha);
    }

    // void DrawDunNumberClip(int, int, int, int, int, int): a floor's number drawn, clipped.
    DC_FUNCTION(0x228270, "DrawDunNumberClip__Fiiiiii", void, DrawDunNumberClip, (int x, int r5, int top, int bottom, int atla, int alpha))
    {
        Frame<0x80> frame;
        Pointer<ArgSpills> argSpills(frame + 0x70);
        Pointer<MenuClipV> menuClipV(frame + 0x78);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0x7c);
        argSpills->r5 = Pointer<VillagerInfo>(r5);
        int x2 = atla * 12 + 32;
        menuClipV->v = 72;
        menuClipHeight->height = 12;
        MenuTextureClip(AddressOf(argSpills, r5), menuClipV, menuClipHeight, top, bottom);
        Pointer<VillagerInfo> r52 = argSpills->r5;
        if (int(r52.address) >= bottom)
            return;
        int height = menuClipHeight->height;
        int v = menuClipV->v;
        DrawMenu2DSprite(world().dunEnterTexture, Rect(x, r52.address, 12, height), Rect(x2, v, 12, height), alpha);
    }

    // int InitDunEnterMenu(int, int, int): the dungeon-entry menu set up: its status (dunEnterStatus), the floors'
    // Atlas and kills, its background and messages read (dunEnterLoadFrame cleared).
    DC_FUNCTION(0x226110, "InitDunEnterMenu__Fiii", void, InitDunEnterMenu, (int textureBlock, int dungeon, int lastFloor))
    {
        Frame<0xb0> frame;
        Pointer<char> path(frame + 0x60);
        Pointer<uint8_t> size(frame + 0xac);
        World &w = world();
        CSaveData_QuestDungeon(w.saveDataPtr, dungeon, 1);
        w.dunEnterStatus = w.dunStatus.address;
        StartReadBG();
        int menuCalcBufAlignment = MenuCalcBufAlignment(w.readBuffer);
        dEnterMenu().dungeon = dungeon;
        GetPathReadDifferntLang(path);
        strcat(path, 0x29ee80 /* "dunenter/dunenter%d.pak" */);
        sprintf(path, path, dEnterMenu().dungeon);
        LoadFileBG(path, menuCalcBufAlignment, size);
        ReadBG();
        w.dunEnterLoadFrame = 0;
        dEnterMenu().textureBlock = textureBlock;
        dEnterMenu().loaded = 0;
        dEnterMenu().shown = 1;
        dEnterMenu().frame = 0;
        dEnterMenu().mode = 1;
        dEnterMenu().lastFloor = lastFloor;
        if (lastFloor >= 0)
        {
            dEnterMenu().mode = 3;
            return;
        }
        int cursor = -1;
        int dunEnterStatus = int8_t(*Pointer<uint8_t>(dungeon + w.dunEnterStatus + 17087));
        if (dungeon == 5)
        {
            int counts = maxFloorTbl_3[dungeon];
            if (dunEnterStatus >= counts)
                dunEnterStatus = counts - 1;
            printf(0x29ee98 /* "maxfloor = %d\n" */, dunEnterStatus);
        }
        if (dunEnterStatus >= 0)
            dEnterMenu().floors = dunEnterStatus + 1;
        else
            dEnterMenu().floors = 1;
        for (int kill2 = 0; turn(kill2 < maxFloorTbl_3[dungeon]); kill2++)
        {
            g_DEnterMenu->maxAtla[kill2] = CDngStatusData_GetMaxAtraNum(w.dunEnterStatus, dungeon, kill2);
            g_DEnterMenu->atla[kill2] = CDngStatusData_GetAtraNum(w.dunEnterStatus, dungeon, kill2);
            g_DEnterMenu->kills[kill2] = CDngStatusData_ChkKills(w.dunEnterStatus, dungeon, kill2);
            if (g_DEnterMenu->kills[kill2] >= 1000)
                g_DEnterMenu->kills[kill2] = 999;
            if (cursor == -1 && g_DEnterMenu->maxAtla[kill2] != g_DEnterMenu->atla[kill2])
                cursor = kill2;
        }
        dEnterMenu().cursor = dEnterMenu().floors - 1;
        dEnterMenu().top = uint8_t(dEnterMenu().cursor);
        if (cursor >= 0)
        {
            dEnterMenu().cursor = cursor;
            dEnterMenu().top = uint8_t(dEnterMenu().cursor);
        }
        int top = dEnterMenu().floors - 5;
        if (top < dEnterMenu().top)
        {
            dEnterMenu().top = top;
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
    DC_FUNCTION(0x2260b0, "GetAttachVolumeForMsg__FP11ATTACH_LIST", int, GetAttachVolumeForMsg, (Pointer<AttachList> attachList))
    {
        if (!attachList)
            return 0;
        int values = 0;
        int itemId = attachList->itemId;
        if (itemId >= 91 && itemId < 95)
            values = Element(AttachList, values, itemId * 2 + attachList.address - 174);
        if (itemId == 90)
            return attachList->weaponLevel;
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
    DC_FUNCTION(0x228350, "DrawDunEnterBack__Fi", void, DrawDunEnterBack, (int alpha))
    {
        Frame<0x30> frame;
        DrawMenu2DSprite(CTextureManager_GetTexture2(TexManager, 0x29ef60 /* "frame" */, -1), g_MenuDispRc, g_MenuDispRc, 128);
        MGFillBox(Rect(0, 0, 10240, 7168), 10, 10, 10, ((alpha << 2) >> 7) & 255);
    }
}
