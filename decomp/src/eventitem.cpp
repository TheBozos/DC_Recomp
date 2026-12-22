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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }

        constexpr uint32_t kFtoi = 0x1110b0, kBoardVer = 0x224910;
    }

    // void InitEventItemSelect(int block, int *wanted, ITEM_PACK *pack, int x, int y, int vanish, int kind).
    DC_FUNCTION(0x223c60, "InitEventItemSelect__FiPiP9ITEM_PACKiiii", void, InitEventItemSelect, (int block, int wanted, Pointer<ItemPack> pack, int x, int y, int vanish, int kind))
    {
        Frame<0xb0> frame;
        World &w = world();
        CGamePad_SetAutoRepeat(0x1cbc540, 61440, 30, 5);
        CGamePad_MenuModeOn(0x1cbc540, 120);
        w.stayTexture = CTextureManager_GetTexture2(0x1c75870, 0x29e9f0, -1);
        eventItemSelect().kind = kind;
        w.eventItemBlock = block;
        eventItemSelect().language = GetMenuLangFlag();
        int n = frame + 0xa8;
        int n2 = int16_t(*Pointer<uint16_t>(0x2a2174));
        int n3 = *Pointer<uint8_t>(0x2a2176);
        *Pointer<uint32_t>(n) = *Pointer<uint32_t>(0x2a2170);
        *Pointer<uint16_t>(n + 4) = n2;
        *Pointer<uint8_t>(n + 6) = n3;
        w.eventItemX = Float(x).bits;
        w.eventItemY = (Float(y) + Float(int8_t(Pointer<InitEventItemSelectFrame>(int16_t(eventItemSelect().language) + (frame + 0))->langYs[0]))).bits;
        w.eventItemPack = pack.address;
        eventItemSelect().usable = 0;
        for (int i = 0; turn(i < int8_t(pack->size)); i++)
        {
            if (int16_t(pack->items[i]) >= 132)
                eventItemSelect().usable++;
        }
        eventItemSelect().wantedCount = 0;
        for (;;)
        {
            int wantedCount = int8_t(eventItemSelect().wantedCount);
            if (wantedCount >= 13)
                break;
            loopTurned();
            int n4 = wantedCount << 2;
            Element(EventItemSelect, wanted, uint32_t(n4 + 0x1da8b2c)) = *Pointer<uint32_t>(wanted + n4);
            printf(int(0x29ed38), int(*Pointer<uint32_t>(wanted + (int8_t(eventItemSelect().wantedCount) << 2))));
            int wantedCount2 = int8_t(eventItemSelect().wantedCount);
            if (int(*Pointer<uint32_t>(wanted + (wantedCount2 << 2))) < 0)
                break;
            eventItemSelect().wantedCount = wantedCount2 + 1;
        }
        eventItemSelect().choice = -1;
        eventItemSelect().vanish = vanish;
        if (eventItemSelect().vanish)
            printf(int(0x29ed50));
        else
            printf(int(0x29ed70));
        int n5 = frame + 0x90;
        uint64_t n6 = *Pointer<uint64_t>(0x294100);
        *Pointer<Quad>(n5) = *Pointer<Quad>(0x2940f0);
        *Pointer<uint64_t>(n5 + 16) = n6;
        int eventItemBlock = w.eventItemBlock;
        *Pointer<uint32_t>(frame + 0x94) = eventItemBlock;
        CTextureManager_DeleteTextureBlock(0x1c75870, eventItemBlock);
        CTextureManager_CleanUpTextureList(0x1c75870);
        CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0x90);
        StartReadBG();
        LoadFileBGMenuData(0x29ed88, MenuCalcBufAlignment(w.readBuffer));
        ReadBG();
        eventItemSelect().cursor = 0;
        eventItemSelect().topRow = 0;
        int topRow = int8_t(eventItemSelect().topRow);
        Float eventItemY = asFloat(w.eventItemY);
        w.eventItemRows = fptosi(56.0f + eventItemY - Float(topRow * 40));
        int n7 = int8_t(Pointer<ItemPack>(w.eventItemPack)->size) / 5;
        if (n7 <= 0)
            n7 = 1;
        int fptosi2 = fptosi(68.0f * Float(topRow));
        Float f = 60.0f + eventItemY;
        w.eventItemScroll = (f + Float(fptosi2 / n7)).bits;
        int cursor = eventItemSelect().cursor;
        w.eventItemCursorX = (6.0f + asFloat(w.eventItemX) + Float((cursor + 5) % 5 * 7 * 6)).bits;
        w.eventItemCursorY = (f + Float((cursor - topRow * 5) / 5 * 40)).bits;
        eventItemSelect().fade = 2;
        w.eventItemLoaded = 0;
    }

    // void DrawEventAndFishMenuBoard(CTexture *tex, int x, int y, int alpha, int kind): s0 the board's top (by
    // kind), s1 its sides' width (by kind, then + 6), s2 the alpha, s3 y, s4 x, s5 the texture, s6 the kind.
    DC_FUNCTION(0x224a60, "DrawEventAndFishMenuBoard__FP8CTextureiiii", void, DrawEventAndFishMenuBoard, (int tex, int x, int y, int alpha, int kind))
    {
        Frame<0x100> frame;
        World &w = world();
        int n = int8_t(*Pointer<uint8_t>(kind + 0x2a2178));
        int n2 = int8_t(*Pointer<uint8_t>(kind + 0x2a2180));
        *Pointer<uint32_t>(frame + 0x90) = x + 28;
        *Pointer<uint32_t>(frame + 0x94) = y;
        *Pointer<uint32_t>(frame + 0x98) = 210;
        *Pointer<uint32_t>(frame + 0x9c) = n;
        DrawEventAndFishMenuBoard_Ver(tex, frame + 0x90, 28, 210, kind, alpha);
        int n3 = n2 + 6;
        *Pointer<uint32_t>(frame + 0xa0) = x + 28 - n3;
        *Pointer<uint32_t>(frame + 0xa4) = y;
        *Pointer<uint32_t>(frame + 0xa8) = n3;
        *Pointer<uint32_t>(frame + 0xac) = n;
        *Pointer<uint32_t>(frame + 0xb0) = x + 8 - n3;
        *Pointer<uint32_t>(frame + 0xb4) = y;
        *Pointer<uint32_t>(frame + 0xb8) = 20;
        *Pointer<uint32_t>(frame + 0xbc) = n;
        DrawEventAndFishMenuBoard_Ver(tex, frame + 0xa0, 20, 6, kind, alpha);
        DrawEventAndFishMenuBoard_Ver(tex, frame + 0xb0, 0, 20, kind, alpha);
        int n4 = x + 238;
        *Pointer<uint32_t>(frame + 0xc0) = n4;
        *Pointer<uint32_t>(frame + 0xc4) = y;
        *Pointer<uint32_t>(frame + 0xc8) = n3;
        *Pointer<uint32_t>(frame + 0xcc) = n;
        *Pointer<uint32_t>(frame + 0xd0) = n4 + n3;
        *Pointer<uint32_t>(frame + 0xd4) = y;
        *Pointer<uint32_t>(frame + 0xd8) = 32;
        *Pointer<uint32_t>(frame + 0xdc) = n;
        DrawEventAndFishMenuBoard_Ver(tex, frame + 0xc0, 236, 6, kind, alpha);
        DrawEventAndFishMenuBoard_Ver(tex, frame + 0xd0, 244, 32, kind, alpha);
        int n5 = int8_t(Pointer<ItemPack>(w.eventItemPack)->size) / 5;
        if (n5 <= 0)
            n5 = 1;
        Float f = 136.0f / Float(n5);
        if (68.0f < f)
            f = 68.0f;
        int fptosi2 = fptosi(Float(y + 60) + 68.0f * Float(int8_t(eventItemSelect().topRow)) / Float(n5));
        Float eventItemScroll = asFloat(w.eventItemScroll);
        Float f2 = eventItemScroll + (Float(fptosi2) - eventItemScroll) / 4.0f;
        w.eventItemScroll = f2.bits;
        fptosi(f2);
        *Pointer<uint32_t>(frame + 0xf0) = 0;
        *Pointer<uint32_t>(frame + 0xf4) = 228;
        *Pointer<uint32_t>(frame + 0xf8) = 8;
        *Pointer<uint32_t>(frame + 0xfc) = 12;
        *Pointer<uint32_t>(frame + 0xe0) = x + 246 + n3;
        *Pointer<uint32_t>(frame + 0xe4) = fptosi(f2);
        *Pointer<uint32_t>(frame + 0xe8) = 8;
        *Pointer<uint32_t>(frame + 0xec) = fptosi(f);
        DrawMenu2DSprite(tex, frame + 0xe0, frame + 0xf0, alpha);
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
        World &w = world();
        if (w.eventItemLoaded)
        {
            int n = 128;
            int fade = int16_t(eventItemSelect().fade);
            if (fade == 3)
            {
                n = 128 - (eventItemSelect().fadeFrames << 3);
                if (n < 0)
                    n = 0;
            }
            else if (fade == 2)
            {
                n = eventItemSelect().fadeFrames << 3;
                if (n >= 129)
                {
                    n = 128;
                    eventItemSelect().fade = 0;
                }
            }
            Float eventItemX = asFloat(w.eventItemX);
            Float eventItemY = asFloat(w.eventItemY);
            fptosi(eventItemX);
            int fptosi2 = fptosi(eventItemY);
            int n2 = eventItemSelect().kind ? w.eventItemFishBoard : w.eventItemBoard;
            Float f = 56.0f + eventItemY;
            int fptosi3 = fptosi(f);
            int fptosi4 = fptosi(136.0f + eventItemY);
            Float f2 = 32.0f + eventItemX;
            int fptosi5 = fptosi(f2);
            int i = 0;
            *Pointer<uint32_t>(frame + 0xbc) = fptosi(28.0f + eventItemX);
            int fptosi6 = fptosi(f - Float(int8_t(eventItemSelect().topRow) * 40));
            int eventItemRows = w.eventItemRows;
            int n3 = eventItemRows + ((fptosi6 - eventItemRows) >> 2);
            w.eventItemRows = n3;
            if (abs(n3 - fptosi6) < 4)
                w.eventItemRows = fptosi6;
            int eventItemRows2 = w.eventItemRows;
            for (int i2 = 0; turn(i2 < int8_t(Pointer<ItemPack>(w.eventItemPack)->size) / 5); i2++)
            {
                DrawEventItemBoard(*Pointer<uint32_t>(frame + 0xbc), eventItemRows2, fptosi3, fptosi4, n, n2);
                eventItemRows2 += 40;
            }
            memset(frame + 0xc0, 0, 200);
            int i3 = 0;
            int i4 = 0;
            for (;;)
            {
                Pointer<ItemPack> eventItemPack(w.eventItemPack);
                if (i4 >= int8_t(eventItemPack->size))
                    break;
                loopTurned();
                int items = int16_t(eventItemPack->items[i4]);
                if (items >= 132)
                {
                    Pointer<EventItemSelectDrawFrame>(frame + 0)->goods[i3] = items;
                    i3++;
                }
                i4++;
            }
            int eventItemRows3 = w.eventItemRows;
            for (int i5 = 0; turn(i5 < 100); i5++)
            {
                if (fptosi4 < fptosi2)
                    break;
                fptosi2 = eventItemRows3 + 4;
                DrawIconParts(int16_t(Pointer<EventItemSelectDrawFrame>(frame + 0)->goods[i5]), fptosi5, fptosi2, fptosi3, fptosi4, n, 0);
                fptosi5 += 42;
                i++;
                if (i5 % 5 == 4)
                {
                    fptosi5 = fptosi(f2);
                    eventItemRows3 += 40;
                }
            }
            int fptosi7 = fptosi(eventItemX);
            int fptosi8 = fptosi(eventItemY);
            DrawEventAndFishMenuBoard(n2, fptosi7, fptosi8, n, int16_t(eventItemSelect().language));
            int cursor = eventItemSelect().cursor;
            int fptosi9 = fptosi(6.0f + eventItemX + Float((cursor + 5) % 5 * 7 * 6));
            int fptosi10 = fptosi(60.0f + eventItemY + Float((cursor - int8_t(eventItemSelect().topRow) * 5) / 5 * 40));
            DrawMenuWaku(Float(fptosi9 + 16), Float(fptosi10 - 9), 36, 36, 0, w.stayTexture, n);
            Float eventItemCursorX = asFloat(w.eventItemCursorX);
            w.eventItemCursorX = (eventItemCursorX + (Float(fptosi9) - eventItemCursorX) / 4.0f).bits;
            Float eventItemCursorY = asFloat(w.eventItemCursorY);
            w.eventItemCursorY = (eventItemCursorY + (Float(fptosi10) - eventItemCursorY) / 4.0f).bits;
            int fptosi11 = fptosi(asFloat(w.eventItemCursorX));
            DrawMenuObjectVibe(fptosi11, fptosi(asFloat(w.eventItemCursorY)), 1, 64);
            w.cursorVibeCnt++;
            if (int(w.cursorVibeCnt) >= 0x405f7e00)
                w.cursorVibeCnt = 0;
            commonMenuMes2().alpha = n;
            int n4 = frame + 0x190;
            Float f3 = asFloat(*Pointer<uint32_t>(0x294148));
            int n5 = int16_t(*Pointer<uint16_t>(0x29414c));
            *Pointer<uint64_t>(n4) = *Pointer<uint64_t>(0x294140);
            *Pointer<uint32_t>(n4 + 8) = f3.bits;
            *Pointer<uint16_t>(n4 + 12) = n5;
            int n6 = int16_t(eventItemSelect().language) << 1;
            int fptosi12 = fptosi(20.0f + eventItemX + Float(int8_t(Pointer<EventItemSelectDrawFrame>(n6 + (frame + 0))->mesOffsets[0])));
            DrawMenuClsMes(0x1da2350, fptosi12, fptosi(146.0f + eventItemY + Float(int8_t(Pointer<EventItemSelectDrawFrame>(n6 + (frame + 0))->mesOffsets[1]))));
            if (int16_t(eventItemSelect().fade) == 1)
            {
                if (commonMenuMes1().mesId != 1)
                    ClsMes_MakeMesWin(0x1da0b90, 1);
                AllFadeForMenu(0);
                commonMenuMes1().fitToText = 1;
                DrawMenuClsMes(0x1da0b90, 220, 160);
            }
            if (eventItemSelect().fade)
                eventItemSelect().fadeFrames++;
            else
                eventItemSelect().fadeFrames = 0;
            setbilinear(1);
        }
    }

    namespace
    {
        constexpr uint32_t kTextureManager = 0x1c75870, kPad = 0x1cbc540, kDown = 0x12b870, kSePlay = 0x22cef0;
        constexpr uint32_t kMesWin = 0x1da2350, kMakeMesWin = 0x150550, kGetPackFile = 0x13f720;
    }

    // void EventItemSelectExit(): the list's texture block deleted and the textures cleaned up, the pad's repeat
    // and menu mode off.
    DC_FUNCTION(0x2240e0, "EventItemSelectExit__Fv", void, EventItemSelectExit, ())
    {
        CTextureManager_DeleteTextureBlock(kTextureManager, world().eventItemBlock);
        CTextureManager_CleanUpTextureList(kTextureManager);
        CGamePad_AutoRepeatOff(kPad);
        CGamePad_MenuModeOff(kPad);
    }

    // int EventItemSelectLoop(int *chosen): a frame of the list: the background read, the frame's fade (in by state
    // 3, out by 2, four steps a frame from 64 to 128), its keys (EventItemSelectKey), its board
    // (EventItemSelectDraw) without bilinear filtering; once done, its exit. Returns the keys' answer.
    DC_FUNCTION(0x224140, "EventItemSelectLoop__FPi", int, EventItemSelectLoop, (int chosen))
    {
        ReadBG();
        int n = 64;
        int fade = int16_t(eventItemSelect().fade);
        if (fade == 3)
        {
            n = (eventItemSelect().fadeFrames << 2) + 64;
            if (n >= 129)
                n = 128;
        }
        else if (fade == 2)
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
        int i, i2, i3, eventItemBlock, n, cursor, size, fade, cursor2, cursor3;
        int cursor4, cursor5, topRow, topRow2, i4, cursor6, i5, i6 = 0, size2, n2;
        int n3, i7, wanted, i8, cursor7, i9, i10, n4, n5;
        Quad quad;
        Pointer<ReadBGRequest> readBGFile;
        Pointer<ItemPack> eventItemPack, eventItemPack2, eventItemPack3;
        if (!w.eventItemLoaded)
        {
            if (ReadBGSync())
                return 0;
            i = 0x294110;
            i2 = frame + 0x60;
            i3 = 3;
            do
            {
                quad = *Pointer<Quad>(i);
                i += 16;
                i3--;
                *Pointer<Quad>(i2) = quad;
                i2 += 16;
            } while (turn(i3 > 0));
            eventItemBlock = w.eventItemBlock;
            *Pointer<uint32_t>(frame + 0x64) = eventItemBlock;
            *Pointer<uint32_t>(frame + 0x70) = eventItemBlock;
            *Pointer<uint32_t>(frame + 0x7c) = eventItemBlock;
            readBGFile = Pointer<ReadBGRequest>(GetReadBGFile(0));
            *Pointer<uint32_t>(frame + 0x6c) = GetPackFile2(readBGFile->data, 0x29ed98 /* "eventmnu.img" */, 0);
            *Pointer<uint32_t>(frame + 0x78) = GetPackFile2(readBGFile->data, 0x29eda8, 0);
            CTextureManager_DeleteTextureBlock(kTextureManager, w.eventItemBlock);
            CTextureManager_LoadTextureBlockEX(kTextureManager, -1, frame + 0x60);
            w.eventItemBoard = CTextureManager_GetTexture2(kTextureManager, 0x29edb8, -1);
            w.eventItemFishBoard = CTextureManager_GetTexture2(kTextureManager, 0x29edc8, -1);
            w.itemIconTexture = CTextureManager_GetTexture2(kTextureManager, 0x29edd0, -1);
            InitMenuMesSet(1, GetPackFile2(readBGFile->data, 0x29ede0, 0));
            ClsMes_MakeMesWin(kMesWin, 0);
            ClsMes_Step(kMesWin);
            w.eventItemLoaded = 1;
        }
        n = 0;
        cursor = eventItemSelect().cursor;
        size = int8_t(Pointer<ItemPack>(w.eventItemPack)->size);
        fade = int16_t(eventItemSelect().fade);
        if (fade)
        {
            if (fade == 1 && CGamePad_Down(kPad, 96))
                eventItemSelect().fade = 0;
        }
        else
        {
            if (CGamePad_Down(kPad, 4096))
            {
                cursor2 = eventItemSelect().cursor;
                if (cursor2 >= 5)
                    eventItemSelect().cursor = cursor2 - 5;
            }
            if (CGamePad_Down(kPad, 16384))
            {
                cursor3 = eventItemSelect().cursor;
                if (cursor3 < size - 5)
                    eventItemSelect().cursor = cursor3 + 5;
            }
            if (CGamePad_Down(kPad, 32768))
            {
                cursor4 = eventItemSelect().cursor;
                if (cursor4 > 0)
                    eventItemSelect().cursor = cursor4 - 1;
            }
            if (CGamePad_Down(kPad, 8192))
            {
                cursor5 = eventItemSelect().cursor;
                if (cursor5 < size - 1)
                    eventItemSelect().cursor = cursor5 + 1;
            }
            // The list's top row (eventItemSelect.topRow) kept so the cursor is in its two rows.
            topRow = int8_t(eventItemSelect().topRow);
            if (int(eventItemSelect().cursor) < topRow * 5)
                eventItemSelect().topRow = topRow - 1;
            topRow2 = int8_t(eventItemSelect().topRow);
            if ((topRow2 + 2) * 5 - 1 < int(eventItemSelect().cursor))
                eventItemSelect().topRow = topRow2 + 1;
            if (cursor != eventItemSelect().cursor)
                ComMenuSePlay(0);
            if (CGamePad_Down(kPad, 128))
            {
                SeitonItemBoard(w.eventItemPack);
                ComMenuSePlay(1);
            }
            else if (CGamePad_Down(kPad, 64))
            {
                // The item under the cursor: the bag's goods (132 on) counted to it.
                i4 = -1;
                cursor6 = eventItemSelect().cursor;
                if (cursor6 < int16_t(eventItemSelect().usable))
                {
                    i5 = 0;
                    eventItemPack = Pointer<ItemPack>(w.eventItemPack);
                    i6 = eventItemPack.address + 14;
                    i4 = 0;
                    for (;;)
                    {
                        size2 = int8_t(eventItemPack->size);
                        if (i4 >= size2)
                            goto L1;
                        loopTurned();
                        n2 = int16_t(*Pointer<uint16_t>(i6));
                        if (n2 >= 132)
                        {
                            if (cursor6 == i5)
                                break;
                            i5++;
                        }
                        i6 += 2;
                        if (i4 == size2 - 1)
                            i4 = size2;
                        i4++;
                    }
                    *Pointer<uint32_t>(chosen) = n2;
                }
            L1:
                n3 = 0;
                i7 = 0;
                for (;;)
                {
                    if (!i6)
                        goto L2;
                    wanted = Element(EventItemSelect, wanted, uint32_t((i7 << 2) + 0x1da8b2c));
                    if (wanted < 132 || i7 >= 13)
                        goto L2;
                    loopTurned();
                    if (wanted == *Pointer<uint32_t>(chosen))
                        break;
                    i7++;
                }
                n3 = 1;
                if (eventItemSelect().vanish && i4 >= 0)
                {
                    eventItemPack2 = Pointer<ItemPack>(w.eventItemPack);
                    if (i4 < int8_t(eventItemPack2->size))
                        eventItemPack2->items[i4] = 0;
                }
            L2:
                if (!i6)
                    ComMenuSePlay(2);
                else if (n3)
                {
                    n = 1;
                    ComMenuSePlay(1);
                }
                else
                {
                    printf(int(0x29edf0 /* "Miss\tselected itemNo = %d\n" */), int(*Pointer<uint32_t>(chosen)), i7);
                    ComMenuSePlay(1);
                    n = 1;
                    if (eventItemSelect().kind)
                    {
                        n = 0;
                        eventItemSelect().fade = 1;
                    }
                }
            }
            else if (CGamePad_Down(kPad, 32))
            {
                ComMenuSePlay(2);
                *Pointer<uint32_t>(chosen) = -1;
                n = 1;
            }
        }
        // The message for the item under the cursor.
        i8 = 0;
        cursor7 = eventItemSelect().cursor;
        if (cursor7 < int16_t(eventItemSelect().usable))
        {
            i9 = 0;
            eventItemPack3 = Pointer<ItemPack>(w.eventItemPack);
            i8 = eventItemPack3.address + 14;
            for (i10 = 0; turn(i10 < int8_t(eventItemPack3->size)); i10++)
            {
                if (int16_t(*Pointer<uint16_t>(i8)) >= 132)
                {
                    if (cursor7 == i9)
                        break;
                    i9++;
                }
                i8 += 2;
            }
        }
        if (!i8)
            n4 = 0;
        else
        {
            n5 = int16_t(*Pointer<uint16_t>(i8));
            n4 = n5 + 500;
            if (n5 <= 0)
                n4 = 0;
        }
        if (commonMenuMes2().mesId != n4)
            ClsMes_MakeMesWin(kMesWin, n4);
        return n;
    }

    // DrawEventAndFishMenuBoard_Ver(CTexture *, CRect<i>, int, int, int, int): it calls DrawMenu2DSprite.
    DC_FUNCTION(0x224910, "DrawEventAndFishMenuBoard_Ver__FP8CTexture8CRect<i>iiii", void, DrawEventAndFishMenuBoard_Ver, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xf0> frame;
        *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(a1);
        int n = *Pointer<uint32_t>(frame + 0x84);
        Pointer<IntRect>(frame + 0xa0)->x = a2;
        Member(IntRect, y, frame + 0xa4) = 0;
        Member(IntRect, w, frame + 0xa8) = a3;
        Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x94)).bits;
        int n2 = *Pointer<uint32_t>(frame + 0x88);
        Pointer<IntRect>(frame + 0x90)->x = *Pointer<uint32_t>(frame + 0x80);
        Member(IntRect, y, frame + 0x94) = n;
        Member(IntRect, w, frame + 0x98) = n2;
        Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x94)).bits;
        DrawMenu2DSprite(a0, frame + 0x90, frame + 0xa0, a5);
        int n3 = n + 148;
        Pointer<IntRect>(frame + 0xc0)->x = a2;
        Member(IntRect, y, frame + 0xc4) = Float(Float::raw(0x94)).bits;
        Member(IntRect, w, frame + 0xc8) = a3;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x14)).bits;
        int n4 = *Pointer<uint32_t>(frame + 0x8c) + 50;
        Pointer<IntRect>(frame + 0xb0)->x = *Pointer<uint32_t>(frame + 0x80);
        Member(IntRect, y, frame + 0xb4) = n3;
        Member(IntRect, w, frame + 0xb8) = n2;
        Member(IntRect, h, frame + 0xbc) = n4;
        DrawMenu2DSprite(a0, frame + 0xb0, frame + 0xc0, a5);
        Pointer<IntRect>(frame + 0xe0)->x = a2;
        Member(IntRect, y, frame + 0xe4) = Float(Float::raw(0xc6)).bits;
        Member(IntRect, w, frame + 0xe8) = a3;
        Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x1e)).bits;
        Pointer<IntRect>(frame + 0xd0)->x = *Pointer<uint32_t>(frame + 0x80);
        Member(IntRect, y, frame + 0xd4) = n3 + n4;
        Member(IntRect, w, frame + 0xd8) = n2;
        Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x1e)).bits;
        DrawMenu2DSprite(a0, frame + 0xd0, frame + 0xe0, a5);
    }
}
