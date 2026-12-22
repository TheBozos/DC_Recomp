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
    DC_FUNCTION(0x223c60, "InitEventItemSelect__FiPiP9ITEM_PACKiiii", void, InitEventItemSelect, (int block, Pointer<int> wanted, Pointer<ItemPack> pack, int x, int y, int vanish, int kind))
    {
        Frame<0xb0> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x90);
        World &w = world();
        CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
        CGamePad_MenuModeOn(GamePad, 120);
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29e9f0 /* "stayframe" */, -1).address;
        eventItemSelect().kind = kind;
        w.eventItemBlock = block;
        eventItemSelect().language = GetMenuLangFlag();
        int n = int16_t(*Pointer<uint16_t>(0x2a2174));
        int n2 = *Pointer<uint8_t>(0x2a2176);
        values[6] = *Pointer<uint32_t>(0x2a2170);
        *Pointer<uint16_t>(frame + 0xa8 + 4) = n;
        *Pointer<uint8_t>(frame + 0xa8 + 6) = n2;
        w.eventItemX = Float(x);
        w.eventItemY = Float(y) + Float(Pointer<InitEventItemSelectFrame>(eventItemSelect().language + bytes.address)->langYs[0]);
        w.eventItemPack = pack;
        eventItemSelect().usable = 0;
        for (int item = 0; turn(item < pack->size); item++)
        {
            if (pack->items[item] >= 132)
                eventItemSelect().usable++;
        }
        eventItemSelect().wantedCount = 0;
        for (;;)
        {
            int wantedCount = eventItemSelect().wantedCount;
            if (wantedCount >= 13)
                break;
            loopTurned();
            MiniMenu->wanted[wantedCount] = wanted[wantedCount];
            printf(0x29ed38 /* "itemno = %d\n" */, wanted[eventItemSelect().wantedCount]);
            int wantedCount2 = eventItemSelect().wantedCount;
            if (wanted[wantedCount2] < 0)
                break;
            eventItemSelect().wantedCount = wantedCount2 + 1;
        }
        eventItemSelect().choice = -1;
        eventItemSelect().vanish = vanish;
        if (eventItemSelect().vanish)
            printf(0x29ed50 /* "vanish after use !\n" */);
        else
            printf(0x29ed70 /* "exist after use \n" */);
        copyBytes(values, 0x2940f0, 24);
        int eventItemBlock = w.eventItemBlock;
        values[1] = eventItemBlock;
        CTextureManager_DeleteTextureBlock(TexManager, eventItemBlock);
        CTextureManager_CleanUpTextureList(TexManager);
        CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
        StartReadBG();
        LoadFileBGMenuData(0x29ed88 /* "eventmnu2.pak" */, MenuCalcBufAlignment(w.readBuffer));
        ReadBG();
        eventItemSelect().cursor = 0;
        eventItemSelect().topRow = 0;
        int topRow = eventItemSelect().topRow;
        Float eventItemY = w.eventItemY;
        w.eventItemRows = fptosi(56.0f + eventItemY - Float(topRow * 40));
        int n3 = w.eventItemPack->size / 5;
        if (n3 <= 0)
            n3 = 1;
        int n4 = fptosi(68.0f * Float(topRow));
        Float f = 60.0f + eventItemY;
        w.eventItemScroll = f + Float(n4 / n3);
        int cursor = eventItemSelect().cursor;
        w.eventItemCursorX = 6.0f + w.eventItemX + Float((cursor + 5) % 5 * 7 * 6);
        w.eventItemCursorY = f + Float((cursor - topRow * 5) / 5 * 40);
        eventItemSelect().fade = 2;
        w.eventItemLoaded = 0;
    }

    // void DrawEventAndFishMenuBoard(CTexture *tex, int x, int y, int alpha, int kind): s0 the board's top (by
    // kind), s1 its sides' width (by kind, then + 6), s2 the alpha, s3 y, s4 x, s5 the texture, s6 the kind.
    DC_FUNCTION(0x224a60, "DrawEventAndFishMenuBoard__FP8CTextureiiii", void, DrawEventAndFishMenuBoard, (Pointer<CTexture> tex, int x, int y, int alpha, int kind))
    {
        Frame<0x100> frame;
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        int h = int8_t(kakudai_tate_lang[kind]);
        int n = int8_t(kakudai_yoko_lang[kind]);
        DrawEventAndFishMenuBoard_Ver(tex, Rect(x + 28, y, 210, h), 28, 210, kind, alpha);
        int w = n + 6;
        *intRect = {x + 8 - w, y, 20, h};
        DrawEventAndFishMenuBoard_Ver(tex, Rect(x + 28 - w, y, w, h), 20, 6, kind, alpha);
        DrawEventAndFishMenuBoard_Ver(tex, intRect, 0, 20, kind, alpha);
        int x2 = x + 238;
        *intRect2 = {x2 + w, y, 32, h};
        DrawEventAndFishMenuBoard_Ver(tex, Rect(x2, y, w, h), 236, 6, kind, alpha);
        DrawEventAndFishMenuBoard_Ver(tex, intRect2, 244, 32, kind, alpha);
        int n2 = world().eventItemPack->size / 5;
        if (n2 <= 0)
            n2 = 1;
        Float h2 = 136.0f / Float(n2);
        if (68.0f < h2)
            h2 = 68.0f;
        int topRow = fptosi(Float(y + 60) + 68.0f * Float(eventItemSelect().topRow) / Float(n2));
        Float eventItemScroll = world().eventItemScroll;
        Float eventItemScroll2 = eventItemScroll + (Float(topRow) - eventItemScroll) / 4.0f;
        world().eventItemScroll = eventItemScroll2;
        fptosi(eventItemScroll2);
        DrawMenu2DSprite(tex, Rect(x + 246 + w, fptosi(eventItemScroll2), 8, fptosi(h2)), Rect(0, 228, 8, 12), alpha);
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
        Pointer<uint32_t> values(frame + 0x0);
        World &w = world();
        if (w.eventItemLoaded)
        {
            int alpha = 128;
            int fade = eventItemSelect().fade;
            if (fade == 3)
            {
                alpha = 128 - (eventItemSelect().fadeFrames << 3);
                if (alpha < 0)
                    alpha = 0;
            }
            else if (fade == 2)
            {
                alpha = eventItemSelect().fadeFrames << 3;
                if (alpha >= 129)
                {
                    alpha = 128;
                    eventItemSelect().fade = 0;
                }
            }
            Float eventItemX = w.eventItemX;
            Float eventItemY = w.eventItemY;
            fptosi(eventItemX);
            int y = fptosi(eventItemY);
            Pointer<CTexture> tex(eventItemSelect().kind ? w.eventItemFishBoard : w.eventItemBoard);
            Float f = 56.0f + eventItemY;
            int z = fptosi(f);
            int alpha2 = fptosi(136.0f + eventItemY);
            Float f2 = 32.0f + eventItemX;
            int x = fptosi(f2);
            int i = 0;
            values[47] = fptosi(28.0f + eventItemX);
            int eventItemRows = fptosi(f - Float(eventItemSelect().topRow * 40));
            int eventItemRows2 = w.eventItemRows;
            int eventItemRows3 = eventItemRows2 + ((eventItemRows - eventItemRows2) >> 2);
            w.eventItemRows = eventItemRows3;
            if (abs(eventItemRows3 - eventItemRows) < 4)
                w.eventItemRows = eventItemRows;
            int y2 = w.eventItemRows;
            for (int i2 = 0; turn(i2 < w.eventItemPack->size / 5); i2++)
            {
                DrawEventItemBoard(values[47], y2, z, alpha2, alpha, tex);
                y2 += 40;
            }
            memset(AddressOf(eventItemSelectDrawFrame, goods[0]), 0, 200);
            int good = 0;
            int item = 0;
            for (;;)
            {
                Pointer<ItemPack> eventItemPack = w.eventItemPack;
                if (item >= eventItemPack->size)
                    break;
                loopTurned();
                int items = eventItemPack->items[item];
                if (items >= 132)
                {
                    eventItemSelectDrawFrame->goods[good] = items;
                    good++;
                }
                item++;
            }
            int eventItemRows4 = w.eventItemRows;
            for (int good2 = 0; turn(good2 < 100); good2++)
            {
                if (alpha2 < y)
                    break;
                y = eventItemRows4 + 4;
                DrawIconParts(eventItemSelectDrawFrame->goods[good2], x, y, z, alpha2, alpha, 0);
                x += 42;
                i++;
                if (good2 % 5 == 4)
                {
                    x = fptosi(f2);
                    eventItemRows4 += 40;
                }
            }
            int x2 = fptosi(eventItemX);
            int y3 = fptosi(eventItemY);
            DrawEventAndFishMenuBoard(tex, x2, y3, alpha, eventItemSelect().language);
            int cursor = eventItemSelect().cursor;
            int n = fptosi(6.0f + eventItemX + Float((cursor + 5) % 5 * 7 * 6));
            int topRow = fptosi(60.0f + eventItemY + Float((cursor - eventItemSelect().topRow * 5) / 5 * 40));
            DrawMenuWaku(Float(n + 16), Float(topRow - 9), 36, 36, 0, w.stayTexture, alpha);
            Float eventItemCursorX = w.eventItemCursorX;
            w.eventItemCursorX = eventItemCursorX + (Float(n) - eventItemCursorX) / 4.0f;
            Float eventItemCursorY = w.eventItemCursorY;
            w.eventItemCursorY = eventItemCursorY + (Float(topRow) - eventItemCursorY) / 4.0f;
            int x3 = fptosi(w.eventItemCursorX);
            DrawMenuObjectVibe(x3, fptosi(w.eventItemCursorY), 1, 64);
            w.cursorVibeCnt++;
            if (w.cursorVibeCnt >= 0x405f7e00)
                w.cursorVibeCnt = 0;
            commonMenuMes2().alpha = alpha;
            Float f3 = asFloat(*Pointer<uint32_t>(0x294148));
            int n2 = int16_t(*Pointer<uint16_t>(0x29414c));
            copyBytes(AddressOf(eventItemSelectDrawFrame, mesOffsets[0]), 0x294140, 8);
            *AddressOf(eventItemSelectDrawFrame, mesOffsets[8]).as<uint32_t>() = f3.bits;
            *AddressOf(eventItemSelectDrawFrame, mesOffsets[12]).as<uint16_t>() = n2;
            int language = eventItemSelect().language;
            int x4 = fptosi(20.0f + eventItemX + Float(Pointer<EventItemSelectDrawFrame>(language * 2 + values.address)->mesOffsets[0]));
            DrawMenuClsMes(CommonMenuMes2, x4, fptosi(146.0f + eventItemY + Float(Pointer<EventItemSelectDrawFrame>(language * 2 + values.address)->mesOffsets[1])));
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
    DC_FUNCTION(0x224140, "EventItemSelectLoop__FPi", int, EventItemSelectLoop, (Pointer<int> chosen))
    {
        ReadBG();
        int fadeFrames = 64;
        int fade = eventItemSelect().fade;
        if (fade == 3)
        {
            fadeFrames = (eventItemSelect().fadeFrames << 2) + 64;
            if (fadeFrames >= 129)
                fadeFrames = 128;
        }
        else if (fade == 2)
        {
            fadeFrames = 128 - (eventItemSelect().fadeFrames << 2);
            if (fadeFrames < 64)
                fadeFrames = 64;
        }
        setbilinear(0);
        FrameImageDraw(fadeFrames, 128);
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
    DC_FUNCTION(0x224260, "EventItemSelectKey__FPi", int, EventItemSelectKey, (Pointer<int> chosen))
    {
        Frame<0x90> frame;
        Pointer<uint32_t> values(frame + 0x60);
        World &w = world();
        if (!w.eventItemLoaded)
        {
            if (ReadBGSync())
                return 0;
            copyBlock(values, 0x294110, 48, 16);
            int eventItemBlock = w.eventItemBlock;
            values[1] = eventItemBlock;
            values[4] = eventItemBlock;
            values[7] = eventItemBlock;
            Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
            values[3] = GetPackFile2(readBGFile->data, 0x29ed98 /* "eventmnu.img" */, 0);
            values[6] = GetPackFile2(readBGFile->data, 0x29eda8 /* "fishmnu.img" */, 0);
            CTextureManager_DeleteTextureBlock(TexManager, w.eventItemBlock);
            CTextureManager_LoadTextureBlockEX(TexManager, -1, values);
            w.eventItemBoard = CTextureManager_GetTexture2(TexManager, 0x29edb8 /* "eventmnu" */, -1).address;
            w.eventItemFishBoard = CTextureManager_GetTexture2(TexManager, 0x29edc8 /* "fishmnu" */, -1).address;
            w.itemIconTexture = CTextureManager_GetTexture2(TexManager, 0x29edd0 /* "itemicon" */, -1);
            InitMenuMesSet(1, GetPackFile2(readBGFile->data, 0x29ede0 /* "eventuse.bin" */, 0));
            ClsMes_MakeMesWin(CommonMenuMes2, 0);
            ClsMes_Step(CommonMenuMes2);
            w.eventItemLoaded = 1;
        }
        int flag = 0;
        int cursor = eventItemSelect().cursor;
        int size = w.eventItemPack->size;
        int fade = eventItemSelect().fade;
        if (fade)
        {
            if (fade == 1 && CGamePad_Down(GamePad, 96))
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
                int item = -1;
                int cursor2 = eventItemSelect().cursor;
                Pointer<uint16_t> words;
                if (cursor2 < eventItemSelect().usable)
                {
                    int i = 0;
                    Pointer<ItemPack> eventItemPack = w.eventItemPack;
                    words = AddressOf(eventItemPack, items[0]).as<uint16_t>();
                    item = 0;
                    for (;;)
                    {
                        int size2 = eventItemPack->size;
                        if (item >= size2)
                            break;
                        loopTurned();
                        int n = int16_t(*words);
                        if (n >= 132)
                        {
                            if (cursor2 == i)
                            {
                                *chosen = n;
                                break;
                            }
                            i++;
                        }
                        words++;
                        if (item == size2 - 1)
                            item = size2;
                        item++;
                    }
                }
                int flag2 = 0;
                int i = 0;
                while (words)
                {
                    int wanted = MiniMenu->wanted[i];
                    if (wanted < 132 || i >= 13)
                        break;
                    loopTurned();
                    if (wanted == *chosen)
                    {
                        flag2 = 1;
                        if (eventItemSelect().vanish && item >= 0)
                        {
                            Pointer<ItemPack> eventItemPack = w.eventItemPack;
                            if (item < eventItemPack->size)
                                eventItemPack->items[item] = 0;
                        }
                        break;
                    }
                    i++;
                }
                if (!words)
                    ComMenuSePlay(2);
                else if (flag2)
                {
                    flag = 1;
                    ComMenuSePlay(1);
                }
                else
                {
                    printf(0x29edf0 /* "Miss\tselected itemNo = %d\n" */, *chosen, i);
                    ComMenuSePlay(1);
                    flag = 1;
                    if (eventItemSelect().kind)
                    {
                        flag = 0;
                        eventItemSelect().fade = 1;
                    }
                }
            }
            else if (CGamePad_Down(GamePad, 32))
            {
                ComMenuSePlay(2);
                *chosen = -1;
                flag = 1;
            }
        }
        // The message for the item under the cursor.
        Pointer<uint16_t> words(nullptr);
        int cursor2 = eventItemSelect().cursor;
        if (cursor2 < eventItemSelect().usable)
        {
            int i = 0;
            Pointer<ItemPack> eventItemPack = w.eventItemPack;
            words = AddressOf(eventItemPack, items[0]).as<uint16_t>();
            for (int size2 = 0; turn(size2 < eventItemPack->size); size2++)
            {
                if (int16_t(*words) >= 132)
                {
                    if (cursor2 == i)
                        break;
                    i++;
                }
                words++;
            }
        }
        int mesId;
        if (!words)
            mesId = 0;
        else
        {
            int n = int16_t(*words);
            mesId = n + 500;
            if (n <= 0)
                mesId = 0;
        }
        if (commonMenuMes2().mesId != mesId)
            ClsMes_MakeMesWin(CommonMenuMes2, mesId);
        return flag;
    }

    // DrawEventAndFishMenuBoard_Ver(CTexture *, CRect<i>, int, int, int, int): it calls DrawMenu2DSprite.
    DC_FUNCTION(0x224910, "DrawEventAndFishMenuBoard_Ver__FP8CTexture8CRect<i>iiii", void, DrawEventAndFishMenuBoard_Ver, (Pointer<CTexture> texture, Pointer<IntRect> intRect, int x, int w, int kind, int alpha))
    {
        Frame<0xf0> frame;
        Pointer<uint32_t> values(frame + 0x80);
        Pointer<IntRect> intRect2(frame + 0xa0);
        Pointer<IntRect> intRect3(frame + 0xc0);
        *values.as<Quad>() = *intRect.as<Quad>();
        int y = values[1];
        *intRect2 = {x, 0, w, 148};
        int w2 = values[2];
        DrawMenu2DSprite(texture, Rect(values[0], y, w2, 148), intRect2, alpha);
        int y2 = y + 148;
        *intRect3 = {x, 148, w, 20};
        int h = values[3] + 50;
        DrawMenu2DSprite(texture, Rect(values[0], y2, w2, h), intRect3, alpha);
        DrawMenu2DSprite(texture, Rect(values[0], y2 + h, w2, 30), Rect(x, 198, w, 30), alpha);
    }
}
