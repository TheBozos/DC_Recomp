// The event and fishing item list's set-up (InitEventItemSelect, the town's "give an item" menu): the pad's repeat and
// menu mode, the cursor ("stayframe"), the list's place by the language, the bag's goods counted (those from 132), up
// to 13 wanted item numbers copied (printed, "itemno = %d"; a negative one ends them), whether a given item vanishes
// (printed), the menu's texture block reloaded and eventmnu2.pak read, then the cursor, the list's scroll and its rows'
// places. DrawEventAndFishMenuBoard draws the list's board (by kind: its sides, top and bottom, the scroll bar's slot)
// and the scroll bar easing a quarter of the way to the chosen row each frame. EventItemSelectDraw draws the list (its
// board, the goods, the cursor), EventItemSelectKey loads its textures and messages and takes its keys (the cursor,
// sorting, giving a wanted item, backing out), EventItemSelectLoop runs a frame of it and EventItemSelectExit closes
// it. The list's state left guest RAM for the native world (world.h: eventItemScroll, eventItemX..., eventItemBoard,
// eventItemPack, eventItemBlock, eventItemLoaded).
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

    // void InitEventItemSelect(int block, int *wanted, ITEM_PACK *pack, int x, int y, int vanish, int kind).
    DC_FUNCTION(0x223c60, "InitEventItemSelect__FiPiP9ITEM_PACKiiii", void, InitEventItemSelect, (int block, int wanted, Pointer<ItemPack> pack, int x4, int y4, int vanish, int kind))
    {
        Frame<0xb0> frame;
        World &w = world();
        CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
        CGamePad_MenuModeOn(GamePad, 120);
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29e9f0 /* "stayframe" */, -1);
        eventItemSelect().kind = kind;
        w.eventItemBlock = block;
        eventItemSelect().language = GetMenuLangFlag();
        int n = int16_t(*Pointer<uint16_t>(0x2a2174));
        int n2 = *Pointer<uint8_t>(0x2a2176);
        *Pointer<uint32_t>(frame + 0xa8) = *Pointer<uint32_t>(0x2a2170);
        *Pointer<uint16_t>(frame + 0xa8 + 4) = n;
        *Pointer<uint8_t>(frame + 0xa8 + 6) = n2;
        w.eventItemX = Float(x4);
        w.eventItemY = Float(y4) + Float(Pointer<InitEventItemSelectFrame>(eventItemSelect().language + (frame + 0))->langYs[0]);
        w.eventItemPack = pack;
        eventItemSelect().usable = 0;
        for (int i = 0; turn(i < pack->size); i++)
        {
            if (pack->items[i] >= 132)
                eventItemSelect().usable++;
        }
        eventItemSelect().wantedCount = 0;
        for (;;)
        {
            int wantedCount = eventItemSelect().wantedCount;
            if (wantedCount >= 13)
                break;
            loopTurned();
            MiniMenu->wanted[wantedCount] = *Pointer<uint32_t>(wanted + wantedCount * 4);
            printf(int(0x29ed38 /* "itemno = %d\n" */), int(*Pointer<uint32_t>(wanted + (eventItemSelect().wantedCount << 2))));
            int wantedCount2 = eventItemSelect().wantedCount;
            if (int(*Pointer<uint32_t>(wanted + wantedCount2 * 4)) < 0)
                break;
            eventItemSelect().wantedCount = wantedCount2 + 1;
        }
        eventItemSelect().choice = -1;
        eventItemSelect().vanish = vanish;
        if (eventItemSelect().vanish)
            printf(int(0x29ed50 /* "vanish after use !\n" */));
        else
            printf(int(0x29ed70 /* "exist after use \n" */));
        uint64_t n3 = *Pointer<uint64_t>(0x294100);
        *Pointer<Quad>(frame + 0x90) = *Pointer<Quad>(0x2940f0);
        *Pointer<uint64_t>(frame + 0x90 + 16) = n3;
        int eventItemBlock = w.eventItemBlock;
        *Pointer<uint32_t>(frame + 0x94) = eventItemBlock;
        CTextureManager_DeleteTextureBlock(TexManager, eventItemBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, frame + 0x90);
        StartReadBG();
        LoadFileBGMenuData(0x29ed88 /* "eventmnu2.pak" */, MenuCalcBufAlignment(w.readBuffer));
        ReadBG();
        eventItemSelect().cursor = 0;
        eventItemSelect().topRow = 0;
        int topRow = eventItemSelect().topRow;
        Float eventItemY = w.eventItemY;
        w.eventItemRows = fptosi(56.0f + eventItemY - Float(topRow * 40));
        int n4 = w.eventItemPack->size / 5;
        if (n4 <= 0)
            n4 = 1;
        int fptosi2 = fptosi(68.0f * Float(topRow));
        Float f2 = 60.0f + eventItemY;
        w.eventItemScroll = f2 + Float(fptosi2 / n4);
        int cursor = eventItemSelect().cursor;
        w.eventItemCursorX = 6.0f + w.eventItemX + Float((cursor + 5) % 5 * 7 * 6);
        w.eventItemCursorY = f2 + Float((cursor - topRow * 5) / 5 * 40);
        eventItemSelect().fade = 2;
        w.eventItemLoaded = 0;
    }

    // void DrawEventAndFishMenuBoard(CTexture *tex, int x, int y, int alpha, int kind): s0 the board's top (by
    // kind), s1 its sides' width (by kind, then + 6), s2 the alpha, s3 y, s4 x, s5 the texture, s6 the kind.
    DC_FUNCTION(0x224a60, "DrawEventAndFishMenuBoard__FP8CTextureiiii", void, DrawEventAndFishMenuBoard, (int tex3, int x4, int y4, int alpha, int kind))
    {
        Frame<0x100> frame;
        World &w = world();
        int n = int8_t(kakudai_tate_lang[kind]);
        int n2 = int8_t(kakudai_yoko_lang[kind]);
        *Pointer<uint32_t>(frame + 0x90) = x4 + 28;
        *Pointer<uint32_t>(frame + 0x94) = y4;
        *Pointer<uint32_t>(frame + 0x98) = 210;
        *Pointer<uint32_t>(frame + 0x9c) = n;
        DrawEventAndFishMenuBoard_Ver(tex3, frame + 0x90, 28, 210, kind, alpha);
        int n3 = n2 + 6;
        *Pointer<uint32_t>(frame + 0xa0) = x4 + 28 - n3;
        *Pointer<uint32_t>(frame + 0xa4) = y4;
        *Pointer<uint32_t>(frame + 0xa8) = n3;
        *Pointer<uint32_t>(frame + 0xac) = n;
        *Pointer<uint32_t>(frame + 0xb0) = x4 + 8 - n3;
        *Pointer<uint32_t>(frame + 0xb4) = y4;
        *Pointer<uint32_t>(frame + 0xb8) = 20;
        *Pointer<uint32_t>(frame + 0xbc) = n;
        DrawEventAndFishMenuBoard_Ver(tex3, frame + 0xa0, 20, 6, kind, alpha);
        DrawEventAndFishMenuBoard_Ver(tex3, frame + 0xb0, 0, 20, kind, alpha);
        int n4 = x4 + 238;
        *Pointer<uint32_t>(frame + 0xc0) = n4;
        *Pointer<uint32_t>(frame + 0xc4) = y4;
        *Pointer<uint32_t>(frame + 0xc8) = n3;
        *Pointer<uint32_t>(frame + 0xcc) = n;
        *Pointer<uint32_t>(frame + 0xd0) = n4 + n3;
        *Pointer<uint32_t>(frame + 0xd4) = y4;
        *Pointer<uint32_t>(frame + 0xd8) = 32;
        *Pointer<uint32_t>(frame + 0xdc) = n;
        DrawEventAndFishMenuBoard_Ver(tex3, frame + 0xc0, 236, 6, kind, alpha);
        DrawEventAndFishMenuBoard_Ver(tex3, frame + 0xd0, 244, 32, kind, alpha);
        int n5 = w.eventItemPack->size / 5;
        if (n5 <= 0)
            n5 = 1;
        Float f2 = 136.0f / Float(n5);
        if (68.0f < f2)
            f2 = 68.0f;
        int fptosi2 = fptosi(Float(y4 + 60) + 68.0f * Float(eventItemSelect().topRow) / Float(n5));
        Float eventItemScroll = w.eventItemScroll;
        Float f3 = eventItemScroll + (Float(fptosi2) - eventItemScroll) / 4.0f;
        w.eventItemScroll = f3;
        fptosi(f3);
        *Pointer<uint32_t>(frame + 0xf0) = 0;
        *Pointer<uint32_t>(frame + 0xf4) = 228;
        *Pointer<uint32_t>(frame + 0xf8) = 8;
        *Pointer<uint32_t>(frame + 0xfc) = 12;
        *Pointer<uint32_t>(frame + 0xe0) = x4 + 246 + n3;
        *Pointer<uint32_t>(frame + 0xe4) = fptosi(f3);
        *Pointer<uint32_t>(frame + 0xe8) = 8;
        *Pointer<uint32_t>(frame + 0xec) = fptosi(f2);
        DrawMenu2DSprite(tex3, frame + 0xe0, frame + 0xf0, alpha);
    }

    // void EventItemSelectDraw(): the event and fishing item list, while shown (gp - 0x68B0): its alpha (128, or
    // by the work's frame count x 8 while it fades in (mode 2, back to mode 0 at 128) or out (mode 3)), the list's
    // place, the rows' scroll easing a quarter of the way to the chosen row's (snapping when within 4), the boards
    // (one per 5 goods, DrawEventItemBoard), the goods from item 132 on (memset of a 100-entry list) and their icons,
    // 5 to a board, the board's frame (DrawEventAndFishMenuBoard), the cursor's frame (DrawMenuWaku) at the chosen
    // row, the cursor easing a quarter of the way to it (DrawMenuObjectVibe, its pulse to 0x405F7E00), the item's
    // message (by the language's offset, 0x294140) and, once faded in, the help window; the frame count on, then
    // setbilinear(1). The list's place, its rows' scroll and the cursor's place left guest RAM (world.h:
    // eventItemX, eventItemY, eventItemRows, eventItemCursorX, eventItemCursorY).
    DC_FUNCTION(0x224d50, "EventItemSelectDraw__Fv", void, EventItemSelectDraw, ())
    {
        Frame<0x1a0> frame;
        Pointer<EventItemSelectDrawFrame> eventItemSelectDrawFrame(frame + 0x0);
        World &w = world();
        if (w.eventItemLoaded)
        {
            int n = 128;
            int fade4 = eventItemSelect().fade;
            if (fade4 == 3)
            {
                n = 128 - (eventItemSelect().fadeFrames << 3);
                if (n < 0)
                    n = 0;
            }
            else if (fade4 == 2)
            {
                n = eventItemSelect().fadeFrames << 3;
                if (n >= 129)
                {
                    n = 128;
                    eventItemSelect().fade = 0;
                }
            }
            Float eventItemX = w.eventItemX;
            Float eventItemY = w.eventItemY;
            fptosi(eventItemX);
            int fptosi2 = fptosi(eventItemY);
            int n2 = eventItemSelect().kind ? w.eventItemFishBoard : w.eventItemBoard;
            Float f2 = 56.0f + eventItemY;
            int fptosi3 = fptosi(f2);
            int fptosi4 = fptosi(136.0f + eventItemY);
            Float f3 = 32.0f + eventItemX;
            int fptosi5 = fptosi(f3);
            int i = 0;
            *Pointer<uint32_t>(frame + 0xbc) = fptosi(28.0f + eventItemX);
            int fptosi6 = fptosi(f2 - Float(eventItemSelect().topRow * 40));
            int eventItemRows = w.eventItemRows;
            int n3 = eventItemRows + ((fptosi6 - eventItemRows) >> 2);
            w.eventItemRows = n3;
            if (abs(n3 - fptosi6) < 4)
                w.eventItemRows = fptosi6;
            int eventItemRows2 = w.eventItemRows;
            for (int i2 = 0; turn(i2 < w.eventItemPack->size / 5); i2++)
            {
                DrawEventItemBoard(*Pointer<uint32_t>(frame + 0xbc), eventItemRows2, fptosi3, fptosi4, n, n2);
                eventItemRows2 += 40;
            }
            memset(frame + 0xc0, 0, 200);
            int i2 = 0;
            int i3 = 0;
            for (;;)
            {
                Pointer<ItemPack> eventItemPack = w.eventItemPack;
                if (i3 >= eventItemPack->size)
                    break;
                loopTurned();
                int items = eventItemPack->items[i3];
                if (items >= 132)
                {
                    eventItemSelectDrawFrame->goods[i2] = items;
                    i2++;
                }
                i3++;
            }
            int eventItemRows3 = w.eventItemRows;
            for (int i4 = 0; turn(i4 < 100); i4++)
            {
                if (fptosi4 < fptosi2)
                    break;
                fptosi2 = eventItemRows3 + 4;
                DrawIconParts(eventItemSelectDrawFrame->goods[i4], fptosi5, fptosi2, fptosi3, fptosi4, n, 0);
                fptosi5 += 42;
                i++;
                if (i4 % 5 == 4)
                {
                    fptosi5 = fptosi(f3);
                    eventItemRows3 += 40;
                }
            }
            int fptosi7 = fptosi(eventItemX);
            int fptosi8 = fptosi(eventItemY);
            DrawEventAndFishMenuBoard(n2, fptosi7, fptosi8, n, eventItemSelect().language);
            int cursor = eventItemSelect().cursor;
            int fptosi9 = fptosi(6.0f + eventItemX + Float((cursor + 5) % 5 * 7 * 6));
            int fptosi10 = fptosi(60.0f + eventItemY + Float((cursor - eventItemSelect().topRow * 5) / 5 * 40));
            DrawMenuWaku(Float(fptosi9 + 16), Float(fptosi10 - 9), 36, 36, 0, w.stayTexture, n);
            Float eventItemCursorX = w.eventItemCursorX;
            w.eventItemCursorX = eventItemCursorX + (Float(fptosi9) - eventItemCursorX) / 4.0f;
            Float eventItemCursorY = w.eventItemCursorY;
            w.eventItemCursorY = eventItemCursorY + (Float(fptosi10) - eventItemCursorY) / 4.0f;
            int fptosi11 = fptosi(w.eventItemCursorX);
            DrawMenuObjectVibe(fptosi11, fptosi(w.eventItemCursorY), 1, 64);
            w.cursorVibeCnt++;
            if (w.cursorVibeCnt >= 0x405f7e00)
                w.cursorVibeCnt = 0;
            commonMenuMes2().alpha = n;
            Float f4 = asFloat(*Pointer<uint32_t>(0x294148));
            int n4 = int16_t(*Pointer<uint16_t>(0x29414c));
            *Pointer<uint64_t>(frame + 0x190) = *Pointer<uint64_t>(0x294140);
            *Pointer<uint32_t>(frame + 0x190 + 8) = f4.bits;
            *Pointer<uint16_t>(frame + 0x190 + 12) = n4;
            int n5 = eventItemSelect().language << 1;
            int fptosi12 = fptosi(20.0f + eventItemX + Float(Pointer<EventItemSelectDrawFrame>(n5 + eventItemSelectDrawFrame.address)->mesOffsets[0]));
            DrawMenuClsMes(CommonMenuMes2, fptosi12, fptosi(146.0f + eventItemY + Float(Pointer<EventItemSelectDrawFrame>(n5 + eventItemSelectDrawFrame.address)->mesOffsets[1])));
            if (eventItemSelect().fade == 1)
            {
                if (commonMenuMes1().mesId != 1)
                    ClsMes_MakeMesWin(CommonMenuMes1, 1);
                AllFadeForMenu(0);
                commonMenuMes1().fitToText = 1;
                DrawMenuClsMes(CommonMenuMes1, 220, 160);
            }
            if (eventItemSelect().fade)
                eventItemSelect().fadeFrames++;
            else
                eventItemSelect().fadeFrames = 0;
            setbilinear(1);
        }
    }

    // void EventItemSelectExit(): the list's texture block deleted and the textures cleaned up, the pad's repeat
    // and menu mode off.
    DC_FUNCTION(0x2240e0, "EventItemSelectExit__Fv", void, EventItemSelectExit, ())
    {
        CTextureManager_DeleteTextureBlock(TexManager, world().eventItemBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CGamePad_AutoRepeatOff(GamePad);
        CGamePad_MenuModeOff(GamePad);
    }

    // int EventItemSelectLoop(int *chosen): a frame of the list: the background read, the frame's fade (in by state
    // 3, out by 2, four steps a frame from 64 to 128), its keys (EventItemSelectKey), its board
    // (EventItemSelectDraw) without bilinear filtering; once done, its exit. Returns the keys' answer.
    DC_FUNCTION(0x224140, "EventItemSelectLoop__FPi", int, EventItemSelectLoop, (int chosen))
    {
        ReadBG();
        int n = 64;
        int fade4 = eventItemSelect().fade;
        if (fade4 == 3)
        {
            n = (eventItemSelect().fadeFrames << 2) + 64;
            if (n >= 129)
                n = 128;
        }
        else if (fade4 == 2)
        {
            n = 128 - (eventItemSelect().fadeFrames << 2);
            if (n < 64)
                n = 64;
        }
        setbilinear(0);
        FrameImageDraw(n, 128);
        MenuTextureReload(world().eventItemBlock);
        int eventItemSelectKey = EventItemSelectKey(chosen);
        EventItemSelectDraw();
        setbilinear(1);
        if (!eventItemSelectKey)
            return eventItemSelectKey;
        EventItemSelectExit();
        return eventItemSelectKey;
    }

    // int EventItemSelectKey(int *chosen): once the background read is in (else 0), the list's textures loaded
    // (eventmnu.img and fishmnu.img from the read's pack into its texture block; "eventmnu", "fishmnu" and "itemicon"
    // found) and its messages (eventuse.bin). Then by its state: 1 waits for a key (0x60) to go back to 0; in 0 the
    // cursor moves (rows of five; the list scrolled to keep it in two rows; a sound when it moved), square sorts the
    // bag, cross picks the item under it: a wanted one (13 at most, from 132) is given (and taken from the bag if it
    // vanishes), else "Miss" (printed) and, for the event's list, state 1; triangle backs out (-1). The message for
    // the item under the cursor (500 + its number) shown. Returns 1 once picked or backed out.
    DC_FUNCTION(0x224260, "EventItemSelectKey__FPi", int, EventItemSelectKey, (int chosen))
    {
        Frame<0x90> frame;
        World &w = world();
        if (!w.eventItemLoaded)
        {
            if (ReadBGSync())
                return 0;
            int i = 0x294110;
            int i2 = frame + 0x60;
            int i3 = 3;
            do
            {
                Quad quad = *Pointer<Quad>(i);
                i += 16;
                i3--;
                *Pointer<Quad>(i2) = quad;
                i2 += 16;
            } while (turn(i3 > 0));
            int eventItemBlock = w.eventItemBlock;
            *Pointer<uint32_t>(frame + 0x64) = eventItemBlock;
            *Pointer<uint32_t>(frame + 0x70) = eventItemBlock;
            *Pointer<uint32_t>(frame + 0x7c) = eventItemBlock;
            Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
            *Pointer<uint32_t>(frame + 0x6c) = GetPackFile2(readBGFile->data, 0x29ed98 /* "eventmnu.img" */, 0);
            *Pointer<uint32_t>(frame + 0x78) = GetPackFile2(readBGFile->data, 0x29eda8 /* "fishmnu.img" */, 0);
            CTextureManager_DeleteTextureBlock(TexManager, w.eventItemBlock);
            CTextureManager_LoadTextureBlockEX(TexManager, -1, frame + 0x60);
            w.eventItemBoard = CTextureManager_GetTexture2(TexManager, 0x29edb8 /* "eventmnu" */, -1);
            w.eventItemFishBoard = CTextureManager_GetTexture2(TexManager, 0x29edc8 /* "fishmnu" */, -1);
            w.itemIconTexture = CTextureManager_GetTexture2(TexManager, 0x29edd0 /* "itemicon" */, -1);
            InitMenuMesSet(1, GetPackFile2(readBGFile->data, 0x29ede0 /* "eventuse.bin" */, 0));
            ClsMes_MakeMesWin(CommonMenuMes2, 0);
            ClsMes_Step(CommonMenuMes2);
            w.eventItemLoaded = 1;
        }
        int n = 0;
        int cursor = eventItemSelect().cursor;
        int size = w.eventItemPack->size;
        int fade4 = eventItemSelect().fade;
        if (fade4)
        {
            if (fade4 == 1 && CGamePad_Down(GamePad, 96))
                eventItemSelect().fade = 0;
        }
        else
        {
            if (CGamePad_Down(GamePad, 4096))
            {
                int cursor2 = eventItemSelect().cursor;
                if (cursor2 >= 5)
                    eventItemSelect().cursor = cursor2 - 5;
            }
            if (CGamePad_Down(GamePad, 16384))
            {
                int cursor2 = eventItemSelect().cursor;
                if (cursor2 < size - 5)
                    eventItemSelect().cursor = cursor2 + 5;
            }
            if (CGamePad_Down(GamePad, 32768))
            {
                int cursor2 = eventItemSelect().cursor;
                if (cursor2 > 0)
                    eventItemSelect().cursor = cursor2 - 1;
            }
            if (CGamePad_Down(GamePad, 8192))
            {
                int cursor2 = eventItemSelect().cursor;
                if (cursor2 < size - 1)
                    eventItemSelect().cursor = cursor2 + 1;
            }
            // The list's top row (eventItemSelect.topRow) kept so the cursor is in its two rows.
            int topRow = eventItemSelect().topRow;
            if (eventItemSelect().cursor < topRow * 5)
                eventItemSelect().topRow = topRow - 1;
            int topRow2 = eventItemSelect().topRow;
            if ((topRow2 + 2) * 5 - 1 < eventItemSelect().cursor)
                eventItemSelect().topRow = topRow2 + 1;
            if (cursor != eventItemSelect().cursor)
                ComMenuSePlay(0);
            if (CGamePad_Down(GamePad, 128))
            {
                SeitonItemBoard(w.eventItemPack);
                ComMenuSePlay(1);
            }
            else if (CGamePad_Down(GamePad, 64))
            {
                // The item under the cursor: the bag's goods (132 on) counted to it.
                int i = -1;
                int cursor2 = eventItemSelect().cursor;
                int i2 = 0;
                if (cursor2 < eventItemSelect().usable)
                {
                    int i3 = 0;
                    Pointer<ItemPack> eventItemPack = w.eventItemPack;
                    i2 = int(AddressOf(eventItemPack, items[0]).address);
                    i = 0;
                    for (;;)
                    {
                        int size2 = eventItemPack->size;
                        if (i >= size2)
                            break;
                        loopTurned();
                        int n2 = int16_t(*Pointer<uint16_t>(i2));
                        if (n2 >= 132)
                        {
                            if (cursor2 == i3)
                            {
                                *Pointer<uint32_t>(chosen) = n2;
                                break;
                            }
                            i3++;
                        }
                        i2 += 2;
                        if (i == size2 - 1)
                            i = size2;
                        i++;
                    }
                }
                int n2 = 0;
                int i3 = 0;
                while (i2)
                {
                    int wanted = MiniMenu->wanted[i3];
                    if (wanted < 132 || i3 >= 13)
                        break;
                    loopTurned();
                    if (wanted == *Pointer<uint32_t>(chosen))
                    {
                        n2 = 1;
                        if (eventItemSelect().vanish && i >= 0)
                        {
                            Pointer<ItemPack> eventItemPack = w.eventItemPack;
                            if (i < eventItemPack->size)
                                eventItemPack->items[i] = 0;
                        }
                        break;
                    }
                    i3++;
                }
                if (!i2)
                    ComMenuSePlay(2);
                else if (n2)
                {
                    n = 1;
                    ComMenuSePlay(1);
                }
                else
                {
                    printf(int(0x29edf0 /* "Miss\tselected itemNo = %d\n" */), int(*Pointer<uint32_t>(chosen)), i3);
                    ComMenuSePlay(1);
                    n = 1;
                    if (eventItemSelect().kind)
                    {
                        n = 0;
                        eventItemSelect().fade = 1;
                    }
                }
            }
            else if (CGamePad_Down(GamePad, 32))
            {
                ComMenuSePlay(2);
                *Pointer<uint32_t>(chosen) = -1;
                n = 1;
            }
        }
        // The message for the item under the cursor.
        int i = 0;
        int cursor2 = eventItemSelect().cursor;
        if (cursor2 < eventItemSelect().usable)
        {
            int i2 = 0;
            Pointer<ItemPack> eventItemPack = w.eventItemPack;
            i = int(AddressOf(eventItemPack, items[0]).address);
            for (int i3 = 0; turn(i3 < eventItemPack->size); i3++)
            {
                if (int16_t(*Pointer<uint16_t>(i)) >= 132)
                {
                    if (cursor2 == i2)
                        break;
                    i2++;
                }
                i += 2;
            }
        }
        int n2;
        if (!i)
            n2 = 0;
        else
        {
            int n3 = int16_t(*Pointer<uint16_t>(i));
            n2 = n3 + 500;
            if (n3 <= 0)
                n2 = 0;
        }
        if (commonMenuMes2().mesId != n2)
            ClsMes_MakeMesWin(CommonMenuMes2, n2);
        return n;
    }

    // DrawEventAndFishMenuBoard_Ver(CTexture *, CRect<i>, int, int, int, int): it calls DrawMenu2DSprite.
    DC_FUNCTION(0x224910, "DrawEventAndFishMenuBoard_Ver__FP8CTexture8CRect<i>iiii", void, DrawEventAndFishMenuBoard_Ver, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xf0> frame;
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<IntRect> intRect2(frame + 0xa0);
        Pointer<IntRect> intRect3(frame + 0xb0);
        Pointer<IntRect> intRect4(frame + 0xc0);
        Pointer<IntRect> intRect5(frame + 0xd0);
        Pointer<IntRect> intRect6(frame + 0xe0);
        *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(a1);
        int n = *Pointer<uint32_t>(frame + 0x84);
        intRect2->x = a2;
        intRect2->y = 0;
        intRect2->w = a3;
        intRect2->h = 148;
        int n2 = *Pointer<uint32_t>(frame + 0x88);
        intRect->x = *Pointer<uint32_t>(frame + 0x80);
        intRect->y = n;
        intRect->w = n2;
        intRect->h = 148;
        DrawMenu2DSprite(a0, intRect, intRect2, a5);
        int n3 = n + 148;
        intRect4->x = a2;
        intRect4->y = 148;
        intRect4->w = a3;
        intRect4->h = 20;
        int n4 = *Pointer<uint32_t>(frame + 0x8c) + 50;
        intRect3->x = *Pointer<uint32_t>(frame + 0x80);
        intRect3->y = n3;
        intRect3->w = n2;
        intRect3->h = n4;
        DrawMenu2DSprite(a0, intRect3, intRect4, a5);
        intRect6->x = a2;
        intRect6->y = 198;
        intRect6->w = a3;
        intRect6->h = 30;
        intRect5->x = *Pointer<uint32_t>(frame + 0x80);
        intRect5->y = n3 + n4;
        intRect5->w = n2;
        intRect5->h = 30;
        DrawMenu2DSprite(a0, intRect5, intRect6, a5);
    }
}
