// The Atla menu's first page (the town's "Georama" parts menu): InitMenuAtora1 sets it up: the personal board, the
// texture blocks given (the village block, the parts block, the buffer aligned), its two message objects preset, the
// select slots emptied, the event flag off and the cursor (the save's menu cursor) restored. The village texture block
// left guest RAM for the native world (world.h: atoraVillageBlock); the rest of its record stays. MenuAtoraAfterFadeIn
// opens Atla's message window once the menu has faded in. The parts page (InitMenuAtoraSelect, MenuAtoraSelectKey): its
// village's pack read into the buffer InitMenuAtora1 aligned, which left guest RAM (world.h: atoraSelectBuffer).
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
        uint64_t sh(uint16_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void InitMenuAtora1(int mode, int town, int *blocks, uchar *buffer): the mode and town kept, the personal
    // board (the save's dungeon status, town + 3, 2); the blocks (the village's, the parts'), the buffer (aligned),
    // nothing used of it; both message objects preset (4), the slots' marks -1, the third object's text 256 bytes
    // cleared, its colour the language's of gp - 0x76B0's, ten slots 999 / -1. The page's cursor from the save's
    // menu cursor when its first half is 0 (its + 0x1C: 0 or 1, the part at + 8 for 0, the row (+ 8) / 5 - 2 at
    // least 0 for 1), else all 0; with the event flag, the part from 0x1DA8268.
    DC_FUNCTION(0x21a130, "InitMenuAtora1__FiiPiP1", void, InitMenuAtora1, (int mode, int town, int blocks, int buffer))
    {
        Frame<0x50> frame;
        World &w = world();
        menuAtoraSel().mode = mode;
        InitPersonalBoardMode(CSaveData_GetDngStatus(w.saveDataPtr), 0x1da80e4, 2, town + 3);
        menuAtoraSel().savedMesBuff = commonMenuMes2().textBuf;
        w.atoraVillageBlock = *Pointer<uint32_t>(blocks);
        w.atoraPartsBlock = *Pointer<uint32_t>(blocks + 4);
        w.atoraSelectBuffer = buffer;
        w.atoraSelectBuffer = MenuCalcBufAlignment(buffer);
        w.atoraSelectLoaded = 0;
        menuAtoraSel().town = town;
        ClsMes_Preset(0x1da3b10, 4);
        commonMenuMes3().frameStyle = 0;
        commonMenuMes3().bottomMark = 0;
        commonMenuMes3().anchorMode = -1;
        commonMenuMes3().mesId = -1;
        ClsMes_Preset(0x1da52d0, 4);
        atoraNameMes().glyphBuf = 0x1cf8e40;
        at_103568(atoraNameMes().glyphBuf, 0, 256);
        atoraNameMes().maxRows = 4;
        int n = frame + 0x48;
        int n2 = int16_t(*Pointer<uint16_t>(0x2a2144));
        int n3 = *Pointer<uint8_t>(0x2a2146);
        *Pointer<uint32_t>(n) = *Pointer<uint32_t>(0x2a2140);
        *Pointer<uint16_t>(n + 4) = n2;
        *Pointer<uint8_t>(n + 6) = n3;
        int n4 = GetMenuLangFlag() + (frame + 0);
        atoraNameMes().cellW = *Pointer<int8_t>(n4 + 72);
        atoraNameMes().glyphWidthMode = 2;
        for (int i = 0; turn(i < 10); i++)
        {
            int n5 = i << 2;
            Element(ClsMes, textVars, uint32_t(n5 + 0x1da69b0)) = 999;
            Element(ClsMes, numbers, uint32_t(n5 + 0x1da69d8)) = -1;
        }
        atoraNameMes().mesId = -1;
        atoraNameMes().shiftPunct = 1;
        w.atoraTipInfo = 0x1da8114;
        menuAtoraSel().choicePart = 0;
        menuAtoraSel().row = 0;
        menuAtoraSel().step = 1;
        menuAtoraSel().frames = 0;
        SetMenuAtraEventFlag(0);
        Pointer<CMenuCursor> menuCursor(CSaveData_GetMenuCursor(w.saveDataPtr));
        if (menuCursor->reset)
        {
            menuAtoraSel().page = 0;
            menuAtoraSel().part = 0;
            menuAtoraSel().row = 0;
        }
        else
        {
            menuAtoraSel().page = int16_t(menuCursor->screen[3]);
            int page = menuAtoraSel().page;
            if (page < 0 || page >= 2)
                menuAtoraSel().page = 0;
            int cursor = int16_t(menuCursor->cursor[3]);
            int page2 = menuAtoraSel().page;
            if (page2 == 1)
            {
                menuAtoraSel().row = cursor;
                menuAtoraSel().boardScroll = int(menuAtoraSel().row) / 5 - 2;
                if (int(menuAtoraSel().boardScroll) < 0)
                    menuAtoraSel().boardScroll = 0;
            }
            else if (!page2)
                menuAtoraSel().part = cursor;
        }
        if (!GetMenuAtraEventFlag())
            return;
        menuAtoraSel().part = menuAtoraSel().eventPart;
    }

    // void MenuAtoraAfterFadeIn(): Atla's message window (0x1DA2350) given Atla's messages (world.h: atoraMesFile),
    // 0x1DA3A0C -1, and opened on the message of the cursor's part (AtoraMsgNoGet of the halves at 0x1DA80DC, + 1000;
    // 0 when there is none).
    DC_FUNCTION(0x21a0b0, "MenuAtoraAfterFadeIn__Fv", void, MenuAtoraAfterFadeIn, ())
    {
        ClsMes_SetBuff(0x1da2350, world().atoraMesFile);
        commonMenuMes2().mesId = -1;
        int atoraMsgNoGet = AtoraMsgNoGet(int16_t(menuAtoraSel().village), int16_t(menuAtoraSel().part), 0);
        int n;
        if (atoraMsgNoGet < 0)
            n = 0;
        else
            n = atoraMsgNoGet + 1000;
        ClsMes_MakeMesWin(0x1da2350, n);
    }

    namespace
    {
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }

        // The Atla menu's record (MenuAtoraSel at 0x1DA80D0), with r1 at its upper half (0x1DB0000) as the original
        // addresses it.
        MenuAtoraSel &atora(const Call &call)
        {
            call.ctx->r[1].ud[0] = 0x1db0000;
            return menuAtoraSel(call.ram);
        }
        constexpr uint32_t kSearchAtora = 0x218470, kFptosi = 0x1110b0, kMakeMesWin = 0x150550;
    }

    // void InitMenuAtoraSelect(int village): the village's parts page. Unless its textures are in (atoraSelectLoaded):
    // its "a%d.pak" by the language read in the background into the menu's buffer (world.h: atoraSelectBuffer).
    // The parts info: the town's own (0x1D19BF0) in the editor (modes 1 / 2) on its own map, else 0x1DA6AA0 loaded
    // from the save. The part kept below the board's count, the tips' row cleared when its part has none; the
    // list's y (146 - 130 x part), the cursor's place (a part to build: 38, 175; else by the row), the three parts
    // after it with their message numbers (1000 + 200 x village + the part's, 999 for none) at 0x1DA69B0, the
    // window (0x1DA52D0) made. s0 the village (then the next part), s1 the list's y, s2 the slot.
    DC_FUNCTION(0x21a440, "InitMenuAtoraSelect__Fi", void, InitMenuAtoraSelect, (int village))
    {
        Frame<0x80> frame;
        World &w = world();
        menuAtoraSel().village = village;
        int village2 = int16_t(menuAtoraSel().village);
        if (!w.atoraSelectLoaded)
        {
            GetPathReadDifferntLang(frame + 0x40);
            strcat(frame + 0x40, 0x29ea00 /* "a%d.pak" */);
            int n = frame + 0x40;
            at_105058(n, n);
            if (ReadBGSync())
                BreakReadBG();
            StartReadBG();
            LoadFileBG(frame + 0x40, w.atoraSelectBuffer, 0);
            menuAtoraSel().half1A8 = 0;
            int mode = menuAtoraSel().mode;
            if ((mode == 2 || mode == 1) && int16_t(menuAtoraSel().village) == w.mapNo)
                w.edPartsInfo = 0x1d19bf0;
            else
            {
                w.edPartsInfo = 0x1da6aa0;
                CEditPartsInfo_Load(w.edPartsInfo, int16_t(menuAtoraSel().village), w.saveDataPtr, 1);
            }
        }
        menuAtoraSel().tipList = CSaveData_GetElemData(w.saveDataPtr, village2);
        int nextPartsNum = CEditPartsInfo_GetNextPartsNum(w.edPartsInfo, -1);
        AtoraTipInfoInit();
        int n2 = AtraBoardMaxNum(int16_t(menuAtoraSel().village)) - 1;
        if (n2 < int16_t(menuAtoraSel().part))
            menuAtoraSel().part = n2;
        int atoraInfo = SearchAtoraInfo(int16_t(menuAtoraSel().part));
        if (!menuAtoraSel().page)
        {
            if (!atoraInfo)
                menuAtoraSel().row = 0;
            else
            {
                int row = menuAtoraSel().row;
                if (row > 0 && int(*Pointer<uint32_t>((row << 5) + atoraInfo + 4)) < 0)
                    menuAtoraSel().row = 0;
            }
        }
        menuAtoraSel().listY = fptosi(146.0f - 130.0f * Float(int16_t(menuAtoraSel().part)));
        if (nextPartsNum > 0)
        {
            menuAtoraSel().vibeX = Float(38.0f).bits;
            menuAtoraSel().vibeY = Float(175.0f).bits;
        }
        else
        {
            // The cursor by the row: x 334 + 58 x (row mod 4), y 118 + 50 x (row / 4 - the top, 0..3).
            int row2 = menuAtoraSel().row;
            int i = row2 & 3;
            if (row2 < 0 && i)
                i -= 4;
            menuAtoraSel().vibeX = Float((((((i << 3) - i) << 2) + i) << 1) + 334).bits;
            int n3 = (int(menuAtoraSel().row) >> 2) - menuAtoraSel().boardScroll;
            if (n3 < 0)
                n3 = 0;
            if (n3 >= 4)
                n3 = 3;
            int n4 = (n3 << 2) + n3;
            menuAtoraSel().vibeY = Float(((n4 + (n4 << 2)) << 1) + 118).bits;
        }
        if (nextPartsNum <= 0)
            return;
        // The three parts after the chosen one: their message numbers and the y of the first.
        int i2 = int16_t(menuAtoraSel().part) - 1;
        int fptosi2 = fptosi(Float(int(menuAtoraSel().listY + 80)) + 130.0f * Float(i2));
        int i3 = 0;
        for (;;)
        {
            if (i3 >= 3)
            {
                atoraNameMes().mesId = -1;
                ClsMes_MakeMesWin(0x1da52d0, 210);
                return;
            }
            loopTurned();
            int atoraInfo2 = SearchAtoraInfo(i2);
            if (!atoraInfo2)
                Element(ClsMes, textVars, uint32_t((i3 << 2) + 0x1da69b0)) = 999;
            else
            {
                int village3 = int16_t(menuAtoraSel().village);
                int n5 = (village3 << 2) + village3;
                Element(ClsMes, textVars, uint32_t((i3 << 2) + 0x1da69b0)) = *Pointer<uint32_t>(atoraInfo2) + (((n5 + (n5 << 2)) << 3) + 1000);
                atoraNameMes().lines[0].x = 134;
                atoraNameMes().lines[0].y = fptosi2;
                fptosi2 = fptosi(Float(fptosi2) + 130.0f);
            }
            i2++;
            i3++;
        }
    }

    // int MenuAtoraSelectKey(): the parts page's frame. Its textures entered once the read is done; then by the step
    // (+ 0x25C, a table at 0x29EAA0): 0 the keys (the board's or the tips', then L1 / R1 change the village, a new
    // one: 20), 1 the fade in, 2 the exit, 3 a part chosen (the editor's build mode 5 with it, 110 back; the fifth
    // village: Atla's event), 4 / 6 / 10 waits, 7 / 8 / 9 the event's music and key; 100 the exit with the parts
    // saved, 20 the next village (saved, its page anew), 10 a part to build. Atla's message window by the part.
    // s0 the result, s1 the villages, s2 the cursor at the start.
    DC_FUNCTION(0x21c2e0, "MenuAtoraSelectKey__Fv", int, MenuAtoraSelectKey, ())
    {
        Frame<0x50> frame;
        World &w = world();
        int atoraTipKey, step, part, atoraInfo, n, page, atoraMaxVillage, boardKind, atoraInfo2, atraBoardMaxNum;
        int n2, page2, atoraMsgNoGet, itemId, village, n3, n4;
        // The tips' part (atoraTipInfo's + 0x10, a half).
        atoraTipKey = 0;
        if (!ReadBGSync() && !w.atoraSelectLoaded)
            w.atoraSelectLoaded = AtoraTextureEnter();
        step = menuAtoraSel().step;
        if (uint32_t(step) < 11)
        {
            jumpTable();
            switch (step)
            {
            case 0:
                break;
            case 1:
                // 1: after 16 frames with the textures in, Atla's window.
                if (int(menuAtoraSel().frames) < 16 || !w.atoraSelectLoaded)
                    goto L1;
                menuAtoraSel().step = 0;
                MenuAtoraAfterFadeIn();
                goto L1;
            case 2:
                // 2: after 19 frames, the exit.
                if (int(menuAtoraSel().frames) < 19)
                    goto L1;
                ExitAtoraSelect();
                menuAtoraSel().step = 0;
                goto L1;
            case 3:
                // 3: the fifth village's part: Atla's event; else in mode 2 the part to build.
                if (int16_t(menuAtoraSel().village) == 5)
                {
                    SetMenuAtraEventFlag(1);
                    menuAtoraSel().step = 7;
                    GetPrevEastKingSndVol();
                    SndBgmFadeOut(45, 0);
                    goto L1;
                }
                if (menuAtoraSel().mode != 2)
                    goto L1;
                CEditPartsInfo_GetPartsInfo(w.edPartsInfo, int16_t(menuAtoraSel().part));
                menuAtoraSel().step = 0;
                w.editMenuStatus.mode = 5;
                part = int16_t(menuAtoraSel().part);
                w.editMenuStatus.atla = part;
                menuAtoraSel().choicePart = part;
                ExitAtoraSelect();
                CGamePad_AutoRepeatOff(0x1cbc540);
                CGamePad_MenuModeOff(0x1cbc540);
                return 110;
            case 4:
                if (int(menuAtoraSel().frames) < 41)
                    goto L1;
                menuAtoraSel().step = 0;
                goto L1;
            case 5:
                goto L1;
            case 6:
                if (int(menuAtoraSel().frames) >= 25 && w.atoraSelectLoaded)
                    menuAtoraSel().step = 0;
                break;
            case 7:
                // 7: the music faded (stopped at 50), after 71 frames the parts saved and Atla's event started.
                if (int(menuAtoraSel().frames) < 50)
                    SndStep();
                if (menuAtoraSel().frames == 50)
                    SndBgmStop();
                if (int(menuAtoraSel().frames) < 71)
                    goto L1;
                CEditPartsInfo_Save(w.edPartsInfo, int16_t(menuAtoraSel().village), w.saveDataPtr);
                menuAtoraSel().step = 8;
                *Pointer<uint32_t>(frame + 0x4c) = *Pointer<uint32_t>(0x2a214c);
                *Pointer<uint32_t>(frame + 0x4c) = w.atoraPartsBlock;
                atoraInfo = SearchAtoraInfo(int16_t(menuAtoraSel().part));
                n = *Pointer<uint32_t>(atoraInfo);
                menuAtoraSel().eventPart = menuAtoraSel().part;
                menuAtoraSel().choicePart = menuAtoraSel().part;
                InitEastKingEvent(n, frame + 0x4c, w.atoraSelectBuffer);
                goto L1;
            case 8:
                // 8: Atla's event; done (1): the page anew.
                if (EastKingEventKey() != 1)
                    goto L1;
                menuAtoraSel().step = 9;
                w.atoraSelectLoaded = 0;
                InitMenuAtoraSelect(int16_t(menuAtoraSel().village));
                SetMenuAtraEventFlag(0);
                menuAtoraSel().frames = 0;
                goto L1;
            case 9:
                // 9: the music on for 65 frames.
                SndStep();
                if (int(menuAtoraSel().frames) < 65)
                    goto L1;
                menuAtoraSel().step = 0;
                goto L1;
            default:
                if (!CGamePad_Down(0x1cbc540, 96))
                    goto L1;
                menuAtoraSel().step = 0;
                goto L1;
            }
            page = menuAtoraSel().page;
            if (page == 1)
                atoraTipKey = AtoraTipKey();
            else if (!page)
                atoraTipKey = AtoraBoardKey();
            atoraMaxVillage = GetAtoraMaxVillage();
            // R1 / L1 (unless a tip's part is shown): the next / previous village, 3..the last, wrapping.
            boardKind = menuAtoraSel().boardKind;
            if (CGamePad_Down(0x1cbc540, 10))
            {
                if (int16_t(Pointer<HaveItem>(w.atoraTipInfo)->itemId) >= 0)
                    ComMenuSePlay(2);
                else
                {
                    menuAtoraSel().boardKind++;
                    if (atoraMaxVillage < int(menuAtoraSel().boardKind))
                        menuAtoraSel().boardKind = 3;
                }
            }
            if (CGamePad_Down(0x1cbc540, 5))
            {
                if (int16_t(Pointer<HaveItem>(w.atoraTipInfo)->itemId) >= 0)
                    ComMenuSePlay(2);
                else
                {
                    menuAtoraSel().boardKind--;
                    if (int(menuAtoraSel().boardKind) < 3)
                        menuAtoraSel().boardKind = atoraMaxVillage;
                }
            }
            if (boardKind != menuAtoraSel().boardKind)
                atoraTipKey = 20;
            if (atoraTipKey != 100)
            {
                if (atoraTipKey != 20)
                {
                    if (atoraTipKey == 10)
                    {
                        // 10: a part to build: the editor's mode 0 with it.
                        atoraInfo2 = SearchAtoraInfo(int16_t(menuAtoraSel().part));
                        w.editMenuStatus.mode = 0;
                        w.editMenuStatus.part = *Pointer<uint32_t>(atoraInfo2);
                        menuAtoraSel().choicePart = menuAtoraSel().part;
                        ExitAtoraSelect();
                        ComMenuSePlay(1);
                    }
                }
                else
                {
                    // 20: another village (not while a tip's part is shown): the parts saved, the page anew.
                    if (int16_t(Pointer<HaveItem>(w.atoraTipInfo)->itemId) >= 0)
                        ComMenuSePlay(2);
                    else
                    {
                        CEditPartsInfo_Save(w.edPartsInfo, int16_t(menuAtoraSel().village), w.saveDataPtr);
                        menuAtoraSel().village = int16_t(uint16_t(menuAtoraSel().boardKind)) - 3;
                        w.atoraSelectLoaded = 0;
                        atraBoardMaxNum = AtraBoardMaxNum(int16_t(menuAtoraSel().village));
                        if (int16_t(menuAtoraSel().part) >= atraBoardMaxNum)
                            menuAtoraSel().part = atraBoardMaxNum;
                        menuAtoraSel().choicePart = menuAtoraSel().part;
                        InitMenuAtoraSelect(int16_t(menuAtoraSel().village));
                        menuAtoraSel().step = 6;
                        menuAtoraSel().frames = 0;
                        menuAtoraSel().plateAlpha = 0;
                        ComMenuSePlay(1);
                    }
                }
            }
            else
            {
                // 100: the exit, the parts saved.
                menuAtoraSel().step = 2;
                menuAtoraSel().frames = 0;
                CEditPartsInfo_Save(w.edPartsInfo, int16_t(menuAtoraSel().village), w.saveDataPtr);
                ExitAtoraSelect();
            }
        }
    L1:
        // Atla's window: the board's part message (1000 +, -0x314: 212), the tip's (1000 + 200 x village +), none
        // until the textures are in or while the fade in waits.
        n2 = 0;
        page2 = menuAtoraSel().page;
        if (page2 != 1)
        {
            if (!page2)
            {
                atoraMsgNoGet = AtoraMsgNoGet(int16_t(menuAtoraSel().village), int16_t(menuAtoraSel().part), menuAtoraSel().row);
                n2 = atoraMsgNoGet + 1000;
                if (atoraMsgNoGet < 0)
                    n2 = 0;
                if (atoraMsgNoGet == -788)
                    n2 = 212;
            }
        }
        else
        {
            itemId = int16_t(*Pointer<uint16_t>(menuAtoraSel().tipList + (menuAtoraSel().row << 1)));
            village = int16_t(menuAtoraSel().village);
            n3 = (village << 2) + village;
            n4 = ((n3 + (n3 << 2)) << 3) + 1000;
            // The element's part, or (none) the tip's shown part.
            if (itemId < 0)
            {
                itemId = int16_t(Pointer<HaveItem>(w.atoraTipInfo)->itemId);
                if (itemId < 0)
                    goto L2;
            }
            n2 = n4 + AtoraTipOnlyMsgNoGet(village, itemId);
        L2:
            if (n2 < 0)
                n2 = 0;
        }
        if (!w.atoraSelectLoaded || menuAtoraSel().step == 1)
            n2 = 0;
        if (commonMenuMes2().mesId != n2)
            ClsMes_MakeMesWin(0x1da2350, n2);
        return atoraTipKey;
    }

    // void DrawAtoraSelect(int page): the Atla menu's select page drawn. The town's parts (SearchAtoraInfo, complete
    // or event: AtoraCompOrEvent, all tips: AtoraAllTipGet), its texture block (atoraPartsBlock) made current; the
    // board's rows (AtraBoardMaxNum, CEditPartsInfo::GetNextParts) each a plate (DrawAtora) or the "nothing" plate
    // (DrawAtoraNothing), the cursor and the "complete" marks (atoraCompleteTexture) by sprites; the frames counted
    // while the menu shows (atoraTalkFrame, back to 0 past 10000000); the board's fade effect, the personal board
    // (its draw, frame, scroll bar and count), the part's name (AtoraNameDraw), the villages' count, the chip's
    // texture (RetCTexAtora) and the plates' swaying, and the message (0x217B00).
    DC_ROUTINE(0x21ae80, "DrawAtoraSelect__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x21aec8: goto L21aec8;
        case 0x21af50: goto L21af50;
        case 0x21af70: goto L21af70;
        case 0x21af80: goto L21af80;
        case 0x21af90: goto L21af90;
        case 0x21afec: goto L21afec;
        case 0x21b03c: goto L21b03c;
        case 0x21b060: goto L21b060;
        case 0x21b06c: goto L21b06c;
        case 0x21b10c: goto L21b10c;
        case 0x21b120: goto L21b120;
        case 0x21b15c: goto L21b15c;
        case 0x21b174: goto L21b174;
        case 0x21b184: goto L21b184;
        case 0x21b150: goto L21b150;
        case 0x21b1bc: goto L21b1bc;
        case 0x21b1d0: goto L21b1d0;
        case 0x21b1b0: goto L21b1b0;
        case 0x21b274: goto L21b274;
        case 0x21b308: goto L21b308;
        case 0x21b344: goto L21b344;
        case 0x21b364: goto L21b364;
        case 0x21b388: goto L21b388;
        case 0x21b410: goto L21b410;
        case 0x21b440: goto L21b440;
        case 0x21b4b0: goto L21b4b0;
        case 0x21b4bc: goto L21b4bc;
        case 0x21b4c4: goto L21b4c4;
        case 0x21b4d4: goto L21b4d4;
        case 0x21b534: goto L21b534;
        case 0x21b548: goto L21b548;
        case 0x21b570: goto L21b570;
        case 0x21b588: goto L21b588;
        case 0x21b5b0: goto L21b5b0;
        case 0x21b5c0: goto L21b5c0;
        case 0x21b5e4: goto L21b5e4;
        case 0x21b5fc: goto L21b5fc;
        case 0x21b614: goto L21b614;
        case 0x21b640: goto L21b640;
        case 0x21b65c: goto L21b65c;
        case 0x21b668: goto L21b668;
        case 0x21b670: goto L21b670;
        case 0x21b6c8: goto L21b6c8;
        case 0x21b6f0: goto L21b6f0;
        case 0x21b740: goto L21b740;
        case 0x21b78c: goto L21b78c;
        case 0x21b7a4: goto L21b7a4;
        case 0x21b818: goto L21b818;
        case 0x21b82c: goto L21b82c;
        case 0x21b8c0: goto L21b8c0;
        case 0x21b8dc: goto L21b8dc;
        case 0x21b984: goto L21b984;
        case 0x21b994: goto L21b994;
        case 0x21bb4c: goto L21bb4c;
        case 0x21bb70: goto L21bb70;
        case 0x21bb94: goto L21bb94;
        case 0x21bbbc: goto L21bbbc;
        case 0x21bbf0: goto L21bbf0;
        case 0x21bc18: goto L21bc18;
        case 0x21bc74: goto L21bc74;
        case 0x21bc8c: goto L21bc8c;
        case 0x21bca4: goto L21bca4;
        case 0x21bccc: goto L21bccc;
        case 0x21bce0: goto L21bce0;
        case 0x21bd18: goto L21bd18;
        case 0x21bd44: goto L21bd44;
        case 0x21be28: goto L21be28;
        default: break;
        }
        call.open(0x1c0, saves);
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        if (call.callGuest(8, 0x21a960, 0x21aec8))
            return;
    L21aec8:
        r[16].ud[0] = 0x80;
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(menuAtoraSel(call.ram).step);
        r[2].ud[0] = 6;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L21af1c;
                }
            }
            r[16] = r[17];
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(menuAtoraSel(call.ram).frames);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        }
    L21af1c:
        r[1].ud[0] = sd(r[16].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[16].ud[0] = 0x80;
        }
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(menuAtoraSel(call.ram).mode);
        DC_MEMBER(DrawAtoraSelectFrame, mode, call.ram, call.sp() + 0xb0) = r[2].uw[0];
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).plateAlpha = static_cast<uint16_t>(r[16].uw[0]);
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
        if (call.callGuest(8, 0x218470, 0x21af50)) // SearchAtoraInfo__Fi
            return;
    L21af50:
        r[17] = r[2];
        DC_MEMBER(DrawAtoraSelectFrame, compOrEvent, call.ram, call.sp() + 0xcc) = 0;
        r[22] = {};
        if (r[17].ud[0] != 0)
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x218610, 0x21af70)) // AtoraCompOrEvent__FP14EDITPARTS_INFO
                return;
        L21af70:
            DC_MEMBER(DrawAtoraSelectFrame, compOrEvent, call.ram, call.sp() + 0xcc) = r[2].uw[0];
            r[4].ud[0] = sx(DC_FIELD(EditPartRecord, partNo, call.ram, r[17].uw[0]));
            if (call.callGuest(8, 0x218500, 0x21af80)) // AtoraAllTipGet__Fi
                return;
        L21af80:
            r[22] = r[2];
        }
        r[4].ud[0] = sx(w.atoraPartsBlock);
        if (call.callGuest(8, 0x22d0e0, 0x21af90))
            return;
    L21af90:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
        f[1] = bozo::fmul(call.ctx, 0x43020000u, bozo::ps2f::fromInt(r[2].uw[0]));
        f[20] = bozo::fsub(call.ctx, 0x43120000u, f[1]);
        r[1].ud[0] = 0x1db0000;
        f[1] = bozo::fsub(call.ctx, f[20], bozo::ps2f::fromInt(menuAtoraSel(call.ram).listY));
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[23] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[12] = f[23];
        if (call.callGuest(8, 0x1110b0, 0x21afec)) // fptosi
            return;
    L21afec:
        r[3].ud[0] = r[2].ud[0] & 0x1;
        if (sd(r[2].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x2);
            }
        }
        r[2].ud[0] = 0x40000000;
        f[23] = bozo::fadd(call.ctx, bozo::fdiv(call.ctx, f[23], r[2].uw[0]), bozo::ps2f::fromInt(r[3].uw[0]));
        r[1].ud[0] = 0x1db0000;
        f[0] = bozo::ps2f::fromInt(menuAtoraSel(call.ram).listY);
        f[12] = bozo::fadd(call.ctx, f[0], f[23]);
        if (call.callGuest(8, 0x1110b0, 0x21b03c)) // fptosi
            return;
    L21b03c:
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).listY = r[2].uw[0];
        r[18].ud[0] = 1;
        r[1].ud[0] = 0x1db0000;
        f[0] = bozo::ps2f::fromInt(menuAtoraSel(call.ram).listY);
        f[12] = bozo::fsub(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x21b060)) // fptosi
            return;
    L21b060:
        r[4] = r[2];
        if (call.callGuest(8, 0x1001c8, 0x21b06c)) // abs
            return;
    L21b06c:
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L21b0a0;
        }
        r[18] = {};
        DC_MEMBER(DrawAtoraSelectFrame, compOrEvent, call.ram, call.sp() + 0xcc) = 0;
        r[22] = {};
    L21b0a0:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(menuAtoraSel(call.ram).page);
        if (r[2].ud[0] != 0)
            goto L21b0c0;
        r[3].ud[0] = 2;
        r[2].ud[0] = sx(DC_MEMBER(DrawAtoraSelectFrame, mode, call.ram, call.sp() + 0xb0));
        if (r[2].ud[0] != r[3].ud[0])
        {
        L21b0c0:
            r[18] = {};
        }
        r[2].ud[0] = sx(world().edNowMap);
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
        if (r[2].ud[0] != r[4].ud[0])
        {
            r[18] = {};
        }
        if (r[17].ud[0] == 0)
            goto L21b100;
        r[3].ud[0] = sx(DC_FIELD(EditPartRecord, placedCount, call.ram, r[17].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(EditPartRecord, totalCount, call.ram, r[17].uw[0]));
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[18] = {};
            goto L21b104;
        L21b100:
            r[18] = {};
        }
    L21b104:
        if (call.callGuest(8, 0x218780, 0x21b10c)) // AtraBoardMaxNum__Fi
            return;
    L21b10c:
        r[19] = r[2];
        r[4].ud[0] = sx(w.edPartsInfo);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x19a210, 0x21b120)) // GetNextParts__14CEditPartsInfoFi
            return;
    L21b120:
        r[20] = r[2];
        r[1].ud[0] = 0x1db0000;
        f[0] = menuAtoraSel(call.ram).listY;
        f[20] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(w.atoraSelectLoaded);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(w.atoraTalkFrame);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            w.atoraTalkFrame = r[2].uw[0];
            goto L21b19c;
            for (;;)
            {
            L21b150:
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x21b15c)) // fptosi
                    return;
            L21b15c:
                r[4].ud[0] = 0x38;
                r[5] = r[2];
                r[6] = r[20];
                r[7] = r[16];
                if (call.callGuest(8, 0x219460, 0x21b174))
                    return;
            L21b174:
                r[4].ud[0] = sx(w.edPartsInfo);
                r[5] = r[20];
                if (call.callGuest(8, 0x19a210, 0x21b184)) // GetNextParts__14CEditPartsInfoFi
                    return;
            L21b184:
                r[20] = r[2];
                r[2].ud[0] = 0x43020000;
                f[0] = r[2].uw[0];
                f[20] = bozo::fadd(call.ctx, f[20], f[0]);
                r[19].ud[0] = sx(r[19].uw[0] - 0x1);
            L21b19c:
                r[1].ud[0] = sd(r[20].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                    break;
                if (call.checkpoint(32, 0x21b150))
                    return;
            }
            goto L21b1e4;
            for (;;)
            {
            L21b1b0:
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x21b1bc)) // fptosi
                    return;
            L21b1bc:
                r[4].ud[0] = 0x38;
                r[5] = r[2];
                r[6] = r[16];
                if (call.callGuest(8, 0x219cc0, 0x21b1d0)) // DrawAtoraNothing__Fiii
                    return;
            L21b1d0:
                r[2].ud[0] = 0x43020000;
                f[0] = r[2].uw[0];
                f[20] = bozo::fadd(call.ctx, f[20], f[0]);
                r[19].ud[0] = sx(r[19].uw[0] - 0x1);
            L21b1e4:
                if (sd(r[19].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x21b1b0))
                    return;
            }
            r[2].ud[0] = sx(w.atoraTalkFrame);
            r[1].ud[0] = 0x980000;
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[1].ud[0] | 0x9681) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                w.atoraTalkFrame = 0;
            }
            if (r[18].ud[0] == 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L21b388;
                if (r[22].ud[0] == 0)
                    goto L21b388;
            }
            r[3].ud[0] = sx(world().cursorVibeCnt);
            r[2].ud[0] = 0x59;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = call.ctx->hi;
            f[2] = bozo::ps2f::fromInt(r[2].uw[0]);
            r[2].ud[0] = 0x42340000;
            f[1] = r[2].uw[0];
            f[2] = bozo::fsub(call.ctx, f[2], f[1]);
            f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7f50), f[2]);
            f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x11d8a0, 0x21b274)) // sinf
                return;
        L21b274:
            f[1] = bozo::fmul(call.ctx, 0x41000000u, f[0]);
            f[0] = 0x43500000;
            f[20] = bozo::fadd(call.ctx, f[0], f[1]);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = 0;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = 0x50;
            r[20].ud[0] = sx(call.sp() + 0xdc);
            DC_MEMBER(IntRect, h, call.ram, r[20].uw[0]) = 0x20;
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
            r[2].ud[0] = 5;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (r[22].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) + 0x50);
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[2].uw[0];
                }
            }
            r[18].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[20].uw[0]));
            r[19].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = 0x83;
            r[2].ud[0] = 0x3f800000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x21b308)) // fptosi
                return;
        L21b308:
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[19].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[18].uw[0];
            r[2].ud[0] = sx(((r[16].uw[0] << 2) + r[16].uw[0]) << 4);
            r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 7));
            r[4].ud[0] = sx(w.atoraCompleteTexture);
            r[5].ud[0] = sx(call.sp() + 0xf0);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7].ud[0] = 6;
            r[8] = r[7];
            r[9] = r[7];
            if (call.callGuest(8, 0x22cf90, 0x21b344)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_UcUcUci
                return;
        L21b344:
            r[18].ud[0] = sx(DC_MEMBER(IntRect, h, call.ram, r[20].uw[0]));
            r[19].ud[0] = sx(DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8));
            r[2].ud[0] = 0x80;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = r[2].uw[0];
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x21b364)) // fptosi
                return;
        L21b364:
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[19].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[18].uw[0];
            r[4].ud[0] = sx(w.atoraCompleteTexture);
            r[5].ud[0] = sx(call.sp() + 0x100);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x21b388)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_i
                return;
        L21b388:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(menuAtoraSel(call.ram).step);
            r[2].ud[0] = 4;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = sx(call.sp() + 0x1b0);
                DC_FIELD(GsAlphaReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7408));
                r[3].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x1b0);
                r[6].ud[0] = 0 & 0x3;
                r[2].ud[0] = (r[3].ud[0] & sx(0xfffffffc)) | r[6].ud[0];
                DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x1b0) = static_cast<uint8_t>(r[2].uw[0]);
                r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x1b0);
                r[3].ud[0] = 0 + 0x8;
                r[2].ud[0] = (r[5].ud[0] & sx(0xfffffff3)) | r[3].ud[0];
                DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x1b0) = static_cast<uint8_t>(r[2].uw[0]);
                r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x1b0);
                r[2].ud[0] = (r[5].ud[0] & sx(0xffffffcf)) | sx(r[6].uw[0] << 4);
                DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x1b0) = static_cast<uint8_t>(r[2].uw[0]);
                r[5].ud[0] = DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x1b0);
                r[3].ud[0] = 0 + 0x40;
                r[2].ud[0] = (r[5].ud[0] & sx(0xffffff3f)) | r[3].ud[0];
                DC_MEMBER(GsAlphaFields, blend, call.ram, call.sp() + 0x1b0) = static_cast<uint8_t>(r[2].uw[0]);
                if (call.callGuest(8, 0x12ef90, 0x21b410))
                    return;
            L21b410:
                r[1].ud[0] = 0x1db0000;
                f[1] = bozo::fmul(call.ctx, 0x40400000u, bozo::ps2f::fromInt(menuAtoraSel(call.ram).frames));
                r[2].ud[0] = 0x43000000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fsub(call.ctx, f[0], f[1]);
                if (call.callGuest(8, 0x1110b0, 0x21b440)) // fptosi
                    return;
            L21b440:
                r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2] = {};
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).step = 0;
                }
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = 0x8c;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = 0x1c0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = 0x74;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = 0x40;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = 0x34;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = 0x8b;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = 0x10c;
                r[3].ud[0] = 0x82;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[3].uw[0];
                r[4].ud[0] = sx(w.atoraPlateTexture);
                r[5].ud[0] = sx(call.sp() + 0x110);
                r[6].ud[0] = sx(call.sp() + 0x120);
                r[7] = r[2];
                if (call.callGuest(8, 0x22cf20, 0x21b4b0)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_i
                    return;
            L21b4b0:
                r[4] = {};
                if (call.callGuest(8, 0x12ef90, 0x21b4bc))
                    return;
            }
        L21b4bc:
            if (call.callGuest(8, 0x21d890, 0x21b4c4)) // AtoraBoardFadeEffect__Fv
                return;
        }
    L21b4c4:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(menuAtoraSel(call.ram).boardKind);
        if (call.callGuest(8, 0x22f760, 0x21b4d4)) // PersonalRetMax__Fi
            return;
    L21b4d4:
        r[18] = r[2];
        r[6].ud[0] = 0x7f;
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(menuAtoraSel(call.ram).boardScroll);
        r[19].ud[0] = sx(r[6].uw[0] - (((r[3].uw[0] << 2) + r[3].uw[0]) << 3));
        r[1].ud[0] = 0x1db0000;
        f[2] = menuAtoraSel(call.ram).boardListY;
        f[1] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[19].uw[0]), f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = bozo::fadd(call.ctx, f[2], bozo::fdiv(call.ctx, f[1], r[2].uw[0]));
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).boardListY = f[0];
        f[12] = f[0];
        if (call.callGuest(8, 0x1110b0, 0x21b534)) // fptosi
            return;
    L21b534:
        r[19] = r[2];
        r[2].ud[0] = sx(world().perBrdTexture);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x22d0e0, 0x21b548))
            return;
    L21b548:
        r[4] = {};
        r[5] = r[18];
        r[6].ud[0] = 0x168;
        r[7] = r[19];
        r[8].ud[0] = 0x81;
        r[9].ud[0] = 0x121;
        r[10].ud[0] = sx(world().perBrdTexture);
        r[11].ud[0] = 0x80;
        if (call.callGuest(8, 0x230dc0, 0x21b570)) // DrawPerBoardDraw__FiiiiiiP8CTexturei
            return;
    L21b570:
        r[2].ud[0] = sx(w.atoraSelectLoaded);
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(w.atoraPartsBlock);
            if (call.callGuest(8, 0x22d0e0, 0x21b588))
                return;
        L21b588:
            r[7].ud[0] = sx(r[19].uw[0] + 0x1);
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(menuAtoraSel(call.ram).boardKind);
            r[5] = r[18];
            r[6].ud[0] = 0x168;
            r[8].ud[0] = 0x81;
            r[9].ud[0] = 0x121;
            r[10] = r[16];
            if (call.callGuest(8, 0x22fad0, 0x21b5b0))
                return;
        }
    L21b5b0:
        r[2].ud[0] = sx(world().perBrdTexture);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x22d0e0, 0x21b5c0))
            return;
    L21b5c0:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(menuAtoraSel(call.ram).boardKind);
        r[5].ud[0] = 0x154;
        r[6].ud[0] = 0x78;
        r[7].ud[0] = sx(world().perBrdTexture);
        r[8] = {};
        r[9].ud[0] = 0x80;
        if (call.callGuest(8, 0x230210, 0x21b5e4))
            return;
    L21b5e4:
        r[2].ud[0] = sx(world().perBrdTexture);
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
            if (call.callGuest(8, 0x22d0e0, 0x21b5fc))
                return;
        L21b5fc:
            r[4].ud[0] = 0x154;
            r[5].ud[0] = 0x78;
            r[6].ud[0] = sx(world().perBrdTexture);
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x22ffc0, 0x21b614)) // PersonalBoardDrawWaku__FiiP8CTexturei
                return;
        L21b614:
            r[1].ud[0] = 0x1db0000;
            r[8].ud[0] = static_cast<uint8_t>(menuAtoraSel(call.ram).boardScroll);
            r[4] = r[18];
            r[5].ud[0] = 0x154;
            r[6].ud[0] = 0x78;
            r[2].ud[0] = 0x1db0000;
            r[7].ud[0] = 0x1da80f8;
            r[9].ud[0] = sx(world().perBrdTexture);
            r[10].ud[0] = 0x80;
            if (call.callGuest(8, 0x230720, 0x21b640)) // PersonalBoardScrlBarDraw__FiiiRfUcP8CTexturei
                return;
        L21b640:
            r[4] = r[18];
            r[5].ud[0] = 0x154;
            r[6].ud[0] = 0x78;
            r[7].ud[0] = sx(world().perBrdTexture);
            r[8].ud[0] = 0x80;
            if (call.callGuest(8, 0x2309c0, 0x21b65c)) // PersonalBoardMaxDraw__FiiiP8CTexturei
                return;
        }
    L21b65c:
        r[4] = {};
        if (call.callGuest(8, 0x21dc60, 0x21b668)) // AtoraNameDraw__Fi
            return;
    L21b668:
        if (call.callGuest(8, 0x22bc40, 0x21b670)) // GetAtoraMaxVillage__Fv
            return;
    L21b670:
        r[3].ud[0] = sx(r[2].uw[0] - 0x3);
        r[1].ud[0] = sd(r[0].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(world().cursorVibeCnt);
            r[2].ud[0] = 0x4f;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = call.ctx->hi;
            f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7f50), bozo::ps2f::fromInt(r[2].uw[0] - 0x28));
            r[2].ud[0] = 0x42200000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x11d8a0, 0x21b6c8)) // sinf
                return;
        L21b6c8:
            f[1] = bozo::fmul(call.ctx, 0x40800000u, f[0]);
            r[2].ud[0] = 0x42840000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x1110b0, 0x21b6f0)) // fptosi
                return;
        L21b6f0:
            r[16] = r[2];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = 0x62;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = 0x14;
            r[4].ud[0] = 0x1a;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[4].uw[0];
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[3].uw[0];
            r[2].ud[0] = 0x146;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[2].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = r[16].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[3].uw[0];
            r[4].ud[0] = sx(world().perBrdTexture);
            r[5].ud[0] = sx(call.sp() + 0x130);
            r[6].ud[0] = sx(call.sp() + 0x140);
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x22cf20, 0x21b740)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_i
                return;
        L21b740:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x160) = 0x7c;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x164) = 0x14;
            r[4].ud[0] = 0x1a;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x168) = r[4].uw[0];
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x16c) = r[3].uw[0];
            r[2].ud[0] = 0x20c;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[2].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = r[16].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[3].uw[0];
            r[4].ud[0] = sx(world().perBrdTexture);
            r[5].ud[0] = sx(call.sp() + 0x150);
            r[6].ud[0] = sx(call.sp() + 0x160);
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x22cf20, 0x21b78c)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_i
                return;
        }
    L21b78c:
        r[3].ud[0] = sx(world().perBrdTexture);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[3].uw[0])));
            if (call.callGuest(8, 0x22d0e0, 0x21b7a4))
                return;
        }
    L21b7a4:
        r[1].ud[0] = 0x1db0000;
        r[6].ud[0] = sx(menuAtoraSel(call.ram).page);
        r[3].ud[0] = 1;
        if (r[6].ud[0] != r[3].ud[0])
        {
            if (r[6].ud[0] != 0)
            {
                goto L21b99c;
            }
            if (r[17].ud[0] == 0)
            {
                f[21] = 0x42980000;
                r[3].ud[0] = 0x43300000;
                f[22] = r[3].uw[0];
                goto L21b99c;
            }
            r[1].ud[0] = 0x1db0000;
            r[6].ud[0] = sx(menuAtoraSel(call.ram).row);
            if (r[6].ud[0] == 0)
            {
                f[21] = 0x42600000;
                f[22] = 0x43300000;
                r[2].ud[0] = 0x42680000;
                f[12] = r[2].uw[0];
                if (call.callGuest(8, 0x1110b0, 0x21b818)) // fptosi
                    return;
            L21b818:
                r[30] = r[2];
                r[2].ud[0] = 0x43210000;
                f[12] = r[2].uw[0];
                if (call.callGuest(8, 0x1110b0, 0x21b82c)) // fptosi
                    return;
            L21b82c:
                r[23] = r[2];
                r[21].ud[0] = 0x56;
                goto L21b99c;
            }
            r[21].ud[0] = 0x24;
            r[3].ud[0] = sx(r[6].uw[0] + 0x2);
            r[2].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[2].ud[0] = sx((((((r[3].uw[0] << 2) + r[3].uw[0]) << 1) + r[3].uw[0]) << 2) + 0x92);
            f[0] = r[2].uw[0];
            f[21] = bozo::ps2f::fromInt(f[0]);
            if (sd(r[6].ud[0]) > 0)
            {
                r[1].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 0x43270000;
                    f[22] = r[2].uw[0];
                    goto L21b8a8;
                }
            }
            r[2].ud[0] = 0x43520000;
            f[22] = r[2].uw[0];
        L21b8a8:
            r[2].ud[0] = 0x40400000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[0], f[21]);
            if (call.callGuest(8, 0x1110b0, 0x21b8c0)) // fptosi
                return;
        L21b8c0:
            r[30] = r[2];
            r[2].ud[0] = 0x40a00000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fsub(call.ctx, f[22], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x21b8dc)) // fptosi
                return;
        L21b8dc:
            r[23] = r[2];
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[7].ud[0] = sx(menuAtoraSel(call.ram).row);
            r[6].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[6].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[2].ud[0] = sx((((r[3].uw[0] << 2) + r[3].uw[0]) << 3) + 0x14e);
            f[0] = r[2].uw[0];
            f[21] = bozo::ps2f::fromInt(f[0]);
            bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[6].uw[0]);
            if (r[6].ud[0] == 0)
            {
                call.ctx->pc = 0x21b92c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[3].ud[0] = call.ctx->lo;
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(menuAtoraSel(call.ram).boardScroll);
            r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            if (sd(r[3].ud[0]) < 0)
            {
                r[3] = {};
            }
            r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = 3;
            }
            r[2].ud[0] = sx((((r[3].uw[0] << 2) + r[3].uw[0]) << 3) + 0x8a);
            f[0] = r[2].uw[0];
            f[22] = bozo::ps2f::fromInt(f[0]);
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x21b984)) // fptosi
                return;
        L21b984:
            r[30] = r[2];
            f[12] = f[22];
            if (call.callGuest(8, 0x1110b0, 0x21b994)) // fptosi
                return;
        L21b994:
            r[23] = r[2];
            r[21].ud[0] = 0x24;
        }
    L21b99c:
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).vibeSpriteX = 0x40;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, world().atoraTipInfo)));
        r[1].ud[0] = sd(r[3].ud[0]) < 0 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[1].ud[0] = 0x1db0000;
            menuAtoraSel(call.ram).vibeSpriteX = 0x80;
            f[21] = bozo::fadd(call.ctx, f[21], 0x41c80000u);
            r[3].ud[0] = 0x41400000;
            f[0] = r[3].uw[0];
            f[22] = bozo::fadd(call.ctx, f[22], f[0]);
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(menuAtoraSel(call.ram).page);
            r[3].ud[0] = 1;
            if (r[4].ud[0] != r[3].ud[0])
            {
                if (r[4].ud[0] != 0)
                {
                    goto L21baec;
                }
                if (r[17].ud[0] == 0)
                    goto L21baec;
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx(word(call, ((r[3].uw[0] << 5) + r[17].uw[0]) + 0xc));
                    if (r[3].ud[0] != 0)
                    {
                        f[21] = bozo::fadd(call.ctx, f[21], 0x41d80000u);
                        f[0] = 0x41400000;
                        f[22] = bozo::fadd(call.ctx, f[22], f[0]);
                        r[3].ud[0] = 0x60;
                        r[1].ud[0] = 0x1db0000;
                        menuAtoraSel(call.ram).vibeSpriteX = r[3].uw[0];
                        goto L21baec;
                    }
                }
                r[3].ud[0] = 0x40;
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).vibeSpriteX = r[3].uw[0];
                goto L21baec;
            }
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
            r[1].ud[0] = sd(r[3].ud[0]) < 0 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4].ud[0] = sx(r[3].uw[0] << 1);
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, menuAtoraSel(call.ram).tipList + r[4].uw[0])));
                r[1].ud[0] = sd(r[3].ud[0]) < 0 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    f[21] = bozo::fadd(call.ctx, f[21], 0x41c80000u);
                    f[0] = 0x41400000;
                    f[22] = bozo::fadd(call.ctx, f[22], f[0]);
                    r[3].ud[0] = 0x60;
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).vibeSpriteX = r[3].uw[0];
                }
            }
        }
    L21baec:
        r[1].ud[0] = 0x1db0000;
        f[1] = menuAtoraSel(call.ram).vibeX;
        f[2] = 0x40800000;
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).vibeX = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, bozo::fsub(call.ctx, f[21], f[1]), f[2]));
        r[1].ud[0] = 0x1db0000;
        f[1] = menuAtoraSel(call.ram).vibeY;
        f[0] = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, bozo::fsub(call.ctx, f[22], f[1]), f[2]));
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).vibeY = f[0];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(menuAtoraSel(call.ram).step);
        if (r[3].ud[0] == 0)
        {
            r[4].ud[0] = sx(w.atoraPartsBlock);
            if (call.callGuest(8, 0x22d0e0, 0x21bb4c))
                return;
        L21bb4c:
            r[3].ud[0] = sx(world().atoraTipInfo);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
            r[1].ud[0] = sd(r[4].ud[0]) < 0 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x1b8);
                r[6].ud[0] = sx(call.sp() + 0x1bc);
                if (call.callGuest(8, 0x2181e0, 0x21bb70))
                    return;
            L21bb70:
                r[16] = r[2];
                if (r[16].ud[0] != 0)
                {
                    f[1] = bozo::ps2f::fromInt(world().cursorVibeCnt);
                    f[0] = gpWord(call, -0x7e4c);
                    f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                    if (call.callGuest(8, 0x11d6b0, 0x21bb94)) // cosf
                        return;
                L21bb94:
                    r[2].ud[0] = 0x40e00000;
                    f[20] = bozo::fmul(call.ctx, r[2].uw[0], f[0]);
                    f[1] = bozo::ps2f::fromInt(world().cursorVibeCnt);
                    f[0] = gpWord(call, -0x7cf0);
                    f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                    if (call.callGuest(8, 0x11d8a0, 0x21bbbc)) // sinf
                        return;
                L21bbbc:
                    f[21] = bozo::fmul(call.ctx, 0x40a00000u, f[0]);
                    r[1].ud[0] = 0x1db0000;
                    f[1] = bozo::fadd(call.ctx, menuAtoraSel(call.ram).vibeX, f[20]);
                    r[2].ud[0] = 0x40000000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                    if (call.callGuest(8, 0x1110b0, 0x21bbf0)) // fptosi
                        return;
                L21bbf0:
                    r[19] = r[2];
                    r[1].ud[0] = 0x1db0000;
                    f[1] = bozo::fadd(call.ctx, menuAtoraSel(call.ram).vibeY, f[21]);
                    r[2].ud[0] = 0x41600000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x21bc18)) // fptosi
                        return;
                L21bc18:
                    r[18] = r[2];
                    r[3].ud[0] = sx(DC_MEMBER(DrawAtoraSelectFrame, chipV, call.ram, call.sp() + 0x1bc));
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = DC_MEMBER(DrawAtoraSelectFrame, chipU, call.ram, call.sp() + 0x1b8);
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[3].uw[0];
                    r[3].ud[0] = 0x24;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[3].uw[0];
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x170) = r[19].uw[0] + 0x5;
                    r[2].ud[0] = sx(r[18].uw[0] + 0x3);
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x174) = r[2].uw[0];
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x178) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x17c) = r[3].uw[0];
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0x170);
                    r[6].ud[0] = sx(call.sp() + 0xe0);
                    r[7].ud[0] = 0xa;
                    r[8] = r[7];
                    r[9] = r[7];
                    r[10].ud[0] = 0x50;
                    if (call.callGuest(8, 0x22cf90, 0x21bc74)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_UcUcUci
                        return;
                L21bc74:
                    r[1].ud[0] = 0x1db0000;
                    f[0] = menuAtoraSel(call.ram).vibeX;
                    f[20] = bozo::fadd(call.ctx, f[0], f[20]);
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x21bc8c)) // fptosi
                        return;
                L21bc8c:
                    r[1].ud[0] = 0x1db0000;
                    f[0] = menuAtoraSel(call.ram).vibeY;
                    f[21] = bozo::fadd(call.ctx, f[0], f[21]);
                    f[12] = f[21];
                    if (call.callGuest(8, 0x1110b0, 0x21bca4)) // fptosi
                        return;
                L21bca4:
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x190) = 0x80;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x194) = 0x28;
                    r[2].ud[0] = 0x20;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x198) = r[2].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x19c) = r[2].uw[0];
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x21bccc)) // fptosi
                        return;
                L21bccc:
                    r[2].ud[0] = sx(r[2].uw[0] + 0x6);
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = r[2].uw[0];
                    f[12] = f[21];
                    if (call.callGuest(8, 0x1110b0, 0x21bce0)) // fptosi
                        return;
                L21bce0:
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = r[2].uw[0] + 0x3;
                    r[2].ud[0] = 0x20;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = r[2].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = r[2].uw[0];
                    r[4].ud[0] = sx(world().stayTexture);
                    r[5].ud[0] = sx(call.sp() + 0x180);
                    r[6].ud[0] = sx(call.sp() + 0x190);
                    r[7].ud[0] = 0xa;
                    r[8] = r[7];
                    r[9] = r[7];
                    r[10].ud[0] = 0x50;
                    if (call.callGuest(8, 0x22cf90, 0x21bd18)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_UcUcUci
                        return;
                L21bd18:
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1a0) = r[19].uw[0];
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1a4) = r[18].uw[0];
                    r[2].ud[0] = 0x24;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1a8) = r[2].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ac) = r[2].uw[0];
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0x1a0);
                    r[6].ud[0] = sx(call.sp() + 0xe0);
                    r[7].ud[0] = 0x80;
                    if (call.callGuest(8, 0x22cf20, 0x21bd44)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_i
                        return;
                }
            }
        L21bd44:
            r[5].ud[0] = 1;
            r[1].ud[0] = 0x1db0000;
            r[6].ud[0] = sx(menuAtoraSel(call.ram).page);
            if (r[6].ud[0] != 0)
            {
            }
            else
            {
                if (r[17].ud[0] == 0)
                {
                    r[5] = {};
                }
                r[4].ud[0] = 2;
                r[3].ud[0] = sx(DC_MEMBER(DrawAtoraSelectFrame, mode, call.ram, call.sp() + 0xb0));
                if (r[3].ud[0] == r[4].ud[0])
                {
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
                    r[1].ud[0] = sd(r[0].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(DC_MEMBER(DrawAtoraSelectFrame, compOrEvent, call.ram, call.sp() + 0xcc));
                        if (r[3].ud[0] != 0)
                        {
                            r[5] = {};
                        }
                    }
                }
            }
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(menuAtoraSel(call.ram).step);
            r[3].ud[0] = 3;
            if (r[4].ud[0] == r[3].ud[0])
                goto L21bde0;
            if (r[6].ud[0] == 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1db0000;
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
                    r[3].ud[0] = 5;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                    L21bde0:
                        r[5] = {};
                    }
                }
            }
            if (r[5].ud[0] != 0)
            {
                f[12] = bozo::ps2f::fromInt(r[30].uw[0] + 0x15);
                r[2].ud[0] = sx(r[23].uw[0] - 0xe);
                f[0] = r[2].uw[0];
                f[13] = bozo::ps2f::fromInt(f[0]);
                r[4] = r[21];
                r[5] = r[21];
                r[6] = {};
                r[7].ud[0] = sx(world().stayTexture);
                r[8].ud[0] = 0x80;
                if (call.callGuest(8, 0x217b00, 0x21be28))
                    return;
            }
        }
    L21be28:
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x1c0, saves);
    }
    DC_RESUMES(0x21ae80, 0x21aec8, 0x21af50, 0x21af70, 0x21af80, 0x21af90, 0x21afec, 0x21b03c, 0x21b060, 0x21b06c,
               0x21b10c, 0x21b120, 0x21b15c, 0x21b174, 0x21b184, 0x21b150, 0x21b1bc, 0x21b1d0, 0x21b1b0, 0x21b274,
               0x21b308, 0x21b344, 0x21b364, 0x21b388, 0x21b410, 0x21b440, 0x21b4b0, 0x21b4bc, 0x21b4c4, 0x21b4d4,
               0x21b534, 0x21b548, 0x21b570, 0x21b588, 0x21b5b0, 0x21b5c0, 0x21b5e4, 0x21b5fc, 0x21b614, 0x21b640,
               0x21b65c, 0x21b668, 0x21b670, 0x21b6c8, 0x21b6f0, 0x21b740, 0x21b78c, 0x21b7a4, 0x21b818, 0x21b82c,
               0x21b8c0, 0x21b8dc, 0x21b984, 0x21b994, 0x21bb4c, 0x21bb70, 0x21bb94, 0x21bbbc, 0x21bbf0, 0x21bc18,
               0x21bc74, 0x21bc8c, 0x21bca4, 0x21bccc, 0x21bce0, 0x21bd18, 0x21bd44, 0x21be28);

    // void DrawMenuAtoraSelect(): the Atla menu's parts page (the town at 0x1DA825C, 0 none): the village's parts
    // (DrawAtoraSelect), the board's object shaking (DrawMenuObjectVibe at 0x1DA8250 / 54 / 58); once its textures are
    // in (atoraSelectLoaded) the cursor's blink (0x1DA8260) and the page's sprites (DrawMenu2DSprite between two
    // MGSetGsTEXA calls: a GS register setter the original calls, run as guest code here as there), the fade
    // (AllFadeForMenu), the warning message (DrawMsgAtraWarning) and the East King's event (EastKingEventDraw).
    DC_FUNCTION(0x21aa80, "DrawMenuAtoraSelect__Fv", void, DrawMenuAtoraSelect, ())
    {
        Frame<0x90> frame;
        int n = 128;
        int step = menuAtoraSel().step;
        if (step != 2)
        {
            if (step == 1)
                n = menuAtoraSel().frames << 3;
        }
        else
            n = 128 - (menuAtoraSel().frames << 3);
        if (n < 0)
            n = 0;
        if (n >= 129)
            n = 128;
        if (step != 8)
        {
            DrawAtoraSelect(n);
            if (!menuAtoraSel().step)
            {
                int fptosi2 = fptosi(asFloat(menuAtoraSel().vibeX));
                int fptosi3 = fptosi(asFloat(menuAtoraSel().vibeY));
                DrawMenuObjectVibe(fptosi2, fptosi3, 1, menuAtoraSel().vibeSpriteX);
            }
            if (menuAtoraSel().step && world().atoraSelectLoaded)
                menuAtoraSel().frames++;
            else
                menuAtoraSel().frames = 0;
            Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x29ea68, -1));
            Pointer<CTexture>(frame + 0x20)->group = texture2->group;
            Member(CTexture, width, frame + 0x22) = texture2->width;
            Member(CTexture, height, frame + 0x24) = texture2->height;
            Member(CTexture, kind, frame + 0x26) = texture2->kind;
            int i = texture2.address + 8;
            int i2 = frame + 0x28;
            int i3 = 4;
            do
            {
                int n2 = *Pointer<uint32_t>(i);
                int n3 = *Pointer<uint32_t>(i + 4);
                i += 8;
                i3--;
                *Pointer<uint32_t>(i2) = n2;
                *Pointer<uint32_t>(i2 + 4) = n3;
                i2 += 8;
            } while (turn(i3 > 0));
            int n4 = frame + 0x48;
            Member(CTexture, tex0, uint32_t(n4)) = texture2->tex0;
            Member(CTexture, tex1, frame + 0x50) = texture2->tex1;
            int n5 = frame + 0x58;
            Member(CTexture, pixels, uint32_t(n5)) = texture2->pixels;
            Member(CTexture, pixels1, uint32_t(n5 + 4)) = texture2->pixels1;
            Member(CTexture, pixels2, uint32_t(n5 + 8)) = texture2->pixels2;
            Member(CTexture, pixels3, uint32_t(n5 + 12)) = texture2->pixels3;
            Member(CTexture, palette, frame + 0x68) = texture2->palette;
            Member(CTexture, preSwizzled, frame + 0x6c) = texture2->preSwizzled;
            *Pointer<uint8_t>(n4 + 4) &= -5;
            Pointer<GsTexaReg> gsTexaReg(frame + 0x88);
            gsTexaReg->value = *Pointer<uint64_t>(0x2a23f0);
            *Pointer<uint8_t>(frame + 0x89) = (*Pointer<uint8_t>(frame + 0x89) & -129) | 128;
            *Pointer<uint8_t>(frame + 0x88) = 128;
            MGSetGsTEXA(gsTexaReg);
            int n6 = 0;
            int n7 = 0;
            int step2 = menuAtoraSel().step;
            if (step2 != 2)
            {
                if (step2 != 9)
                {
                    if (step2 != 7)
                    {
                        if (step2 == 1)
                        {
                            int frames = menuAtoraSel().frames;
                            n6 = 128 - ((frames << 3) - frames);
                        }
                    }
                    else
                        n7 = menuAtoraSel().frames << 1;
                }
                else
                    n7 = 128 - (menuAtoraSel().frames << 1);
            }
            else
            {
                int frames2 = menuAtoraSel().frames;
                n6 = (frames2 << 2) + frames2 + 64;
            }
            if (n6 < 0)
                n6 = 0;
            if (n6 >= 129)
                n6 = 128;
            if (n7 < 0)
                n7 = 0;
            if (n7 >= 129)
                n7 = 128;
            Pointer<IntRect>(frame + 0x70)->x = 320;
            Member(IntRect, y, frame + 0x74) = 0;
            Member(IntRect, w, frame + 0x78) = 320;
            Member(IntRect, h, frame + 0x7c) = 448;
            int n8 = frame + 0x70;
            DrawMenu2DSprite2(frame + 0x20, n8, n8, 64, 64, 64, n6);
            MGSetGsTEXA(0);
            int step3 = menuAtoraSel().step;
            if (step3 == 7 || step3 == 9)
                AllFadeForMenu(n7);
            if (menuAtoraSel().step == 10)
            {
                commonMenuMes3().anchorMode = 5;
                commonMenuMes3().alpha = 128;
                DrawMsgAtraWarning(0x1da3b10, 184, 150);
            }
            else
                commonMenuMes3().mesId = -1;
        }
        if (menuAtoraSel().step != 8)
            return;
        EastKingEventDraw();
    }

    // void AtoraTipInfoInit(): the Atla tips' info set (atoraTipInfo).
    DC_FUNCTION(0x21a060, "AtoraTipInfoInit__Fv", void, AtoraTipInfoInit, ())
    {
        World &w = world();
        Pointer<HaveItem>(w.atoraTipInfo)->source = 0;
        Pointer<HaveItem>(w.atoraTipInfo)->menuPart = -1;
        Pointer<HaveItem>(w.atoraTipInfo)->fromSlot = -1;
        Pointer<HaveItem>(w.atoraTipInfo)->itemId = 65535;
    }

    // int AtoraBoardKey(): the Atla board's keys: the cursor, the tips, the choice.
    DC_FUNCTION(0x21ca90, "AtoraBoardKey__Fv", int, AtoraBoardKey, ())
    {
        Frame<0xa0> frame;
        World &w = world();
        int mode = menuAtoraSel().mode;
        int atraBoardMaxNum = AtraBoardMaxNum(int16_t(menuAtoraSel().village));
        int row = menuAtoraSel().row;
        int part = int16_t(menuAtoraSel().part);
        int n = 0;
        int n2 = 0;
        int n3 = -1;
        if (CGamePad_Down(0x1cbc540, 4096))
        {
            n = 1;
            int row2 = menuAtoraSel().row;
            if (!row2)
            {
                int part2 = int16_t(menuAtoraSel().part);
                if (part2 > 0)
                    menuAtoraSel().part = part2 - 1;
                menuAtoraSel().row = 0;
            }
            else if (row2 >= 4 && row2 < 7)
                menuAtoraSel().row = row2 - 3;
            else
            {
                int part3 = int16_t(menuAtoraSel().part);
                if (part3 > 0)
                {
                    menuAtoraSel().part = part3 - 1;
                    AtoraBoardEnableMovePos(int16_t(menuAtoraSel().part), frame + 0x80);
                    menuAtoraSel().row += 3;
                    int n4 = frame + 0x80;
                    int atoraBoardGoToPos = AtoraBoardGoToPos(n4, menuAtoraSel().row - 1, 3);
                    if (Pointer<AtoraBoardKeyFrame>(frame + 0)->movable[atoraBoardGoToPos])
                        menuAtoraSel().row = atoraBoardGoToPos + 1;
                    else
                    {
                        menuAtoraSel().row -= 3;
                        int atoraBoardGoToPos2 = AtoraBoardGoToPos(n4, menuAtoraSel().row - 1, 0);
                        if (Pointer<AtoraBoardKeyFrame>(frame + 0)->movable[atoraBoardGoToPos2])
                            menuAtoraSel().row = atoraBoardGoToPos2 + 1;
                        else
                            menuAtoraSel().row = 0;
                    }
                }
            }
        }
        else if (CGamePad_Down(0x1cbc540, 16384))
        {
            n = 1;
            int row3 = menuAtoraSel().row;
            if (!row3)
            {
                int part4 = int16_t(menuAtoraSel().part);
                if (part4 < atraBoardMaxNum - 1)
                    menuAtoraSel().part = part4 + 1;
            }
            else if (row3 >= 4 && row3 < 7)
            {
                int part5 = int16_t(menuAtoraSel().part);
                if (part5 < atraBoardMaxNum - 1)
                {
                    menuAtoraSel().part = part5 + 1;
                    menuAtoraSel().row -= 3;
                    AtoraBoardEnableMovePos(int16_t(menuAtoraSel().part), frame + 0x80);
                    int atoraBoardGoToPos3 = AtoraBoardGoToPos(frame + 0x80, menuAtoraSel().row - 1, 0);
                    if (Pointer<AtoraBoardKeyFrame>(frame + 0)->movable[atoraBoardGoToPos3])
                        menuAtoraSel().row = atoraBoardGoToPos3 + 1;
                    else
                        menuAtoraSel().row = 0;
                }
            }
            else
            {
                AtoraBoardEnableMovePos(int16_t(menuAtoraSel().part), frame + 0x80);
                menuAtoraSel().row += 3;
                int atoraBoardGoToPos4 = AtoraBoardGoToPos(frame + 0x80, menuAtoraSel().row - 1, 3);
                if (Pointer<AtoraBoardKeyFrame>(frame + 0)->movable[atoraBoardGoToPos4])
                    menuAtoraSel().row = atoraBoardGoToPos4 + 1;
                else
                {
                    int part6 = int16_t(menuAtoraSel().part);
                    if (part6 < atraBoardMaxNum - 1)
                    {
                        menuAtoraSel().part = part6 + 1;
                        menuAtoraSel().row -= 3;
                        AtoraBoardEnableMovePos(int16_t(menuAtoraSel().part), frame + 0x80);
                        int atoraBoardGoToPos5 = AtoraBoardGoToPos(frame + 0x80, menuAtoraSel().row - 1, 0);
                        if (Pointer<AtoraBoardKeyFrame>(frame + 0)->movable[atoraBoardGoToPos5])
                            menuAtoraSel().row = atoraBoardGoToPos5 + 1;
                        else
                            menuAtoraSel().row = 0;
                    }
                }
            }
        }
        else if (CGamePad_Down(0x1cbc540, 32768))
        {
            n = 1;
            menuAtoraSel().row--;
            int row4 = menuAtoraSel().row;
            if (row4 <= 0 || row4 == 3)
                menuAtoraSel().row = 0;
        }
        else if (CGamePad_Down(0x1cbc540, 8192))
        {
            n = 1;
            int atoraInfo = SearchAtoraInfo(int16_t(menuAtoraSel().part));
            AtoraBoardEnableMovePos(int16_t(menuAtoraSel().part), frame + 0x80);
            int atoraCompOrEvent = 0;
            if (atoraInfo)
                atoraCompOrEvent = AtoraCompOrEvent(atoraInfo);
            int n5 = 0;
            if (atoraInfo && !atoraCompOrEvent)
            {
                int row5 = menuAtoraSel().row;
                if (Pointer<AtoraBoardKeyFrame>(frame + 0)->movable[row5])
                {
                    menuAtoraSel().row = row5 + 1;
                    int row6 = menuAtoraSel().row;
                    if (row6 == 4 || row6 == 7)
                        n5 = 1;
                }
                else
                    n5 = 1;
            }
            else
                n5 = 1;
            if (n5)
            {
                menuAtoraSel().page = 1;
                int boardScroll = menuAtoraSel().boardScroll;
                menuAtoraSel().row = (boardScroll << 2) + boardScroll + 5;
            }
            if (menuAtoraSel().page == 1)
                menuAtoraSel().boardPage = 1;
        }
        if (!menuAtoraSel().page)
        {
            int atoraInfo2 = SearchAtoraInfo(int16_t(menuAtoraSel().part));
            int atoraCompOrEvent2 = 0;
            if (atoraInfo2)
                atoraCompOrEvent2 = AtoraCompOrEvent(atoraInfo2);
            if (atoraCompOrEvent2)
                menuAtoraSel().row = 0;
        }
        if (!n)
        {
            if (CGamePad_Down(0x1cbc540, 64))
            {
                Pointer<EditPartRecord> atoraInfo3(SearchAtoraInfo(int16_t(menuAtoraSel().part)));
                if (atoraInfo3)
                {
                    int n6 = 0;
                    if (atoraInfo3->placedCount == atoraInfo3->totalCount)
                        n6 = 1;
                    AtoraCompOrEvent(atoraInfo3);
                    int atoraAllTipGet = AtoraAllTipGet(atoraInfo3->partNo);
                    if (menuAtoraSel().mode == 1)
                    {
                        menuAtoraSel().step = 10;
                        n3 = 2;
                    }
                    else if (!menuAtoraSel().row)
                    {
                        int itemId = int16_t(Pointer<HaveItem>(w.atoraTipInfo)->itemId);
                        if (itemId >= 0)
                            n3 = 2;
                        else
                        {
                            if (!n6 && itemId < 0 && mode == 2 && w.edNowMap == int16_t(menuAtoraSel().village))
                            {
                                menuAtoraSel().choicePart = menuAtoraSel().part;
                                ComMenuSePlay(1);
                                return 10;
                            }
                            if (atoraAllTipGet && int16_t(menuAtoraSel().village) == 5)
                            {
                                menuAtoraSel().step = 3;
                                menuAtoraSel().frames = 0;
                                menuAtoraSel().choicePart = menuAtoraSel().part;
                            }
                            else
                                n3 = 2;
                        }
                    }
                    else
                    {
                        if (atoraAllTipGet)
                        {
                            ComMenuSePlay(2);
                            return 0;
                        }
                        AtoraBoardEnableMovePos(int16_t(menuAtoraSel().part), frame + 0x80);
                        int n7 = menuAtoraSel().row - 1;
                        Pointer<HaveItem> atoraTipInfo(w.atoraTipInfo);
                        int n8 = atoraTipInfo.address + 16;
                        if (int16_t(atoraTipInfo->itemId) < 0)
                        {
                            int n9 = n7 << 5;
                            int n10 = n9 + atoraInfo3.address;
                            int n11 = n10 + 44;
                            if (!Member(EditPartPiece, got, uint32_t(n10 + 44)))
                                n3 = 2;
                            else
                            {
                                int n12 = 1;
                                for (int i = n7; turn(i < 6); i++)
                                {
                                    int n13 = (i << 5) + atoraInfo3.address;
                                    if (n7 == Member(EditPartPiece, word04, uint32_t(n13 + 40)) && Member(EditPartPiece, got, uint32_t(n13 + 44)))
                                        n12 = 0;
                                }
                                if (n12)
                                {
                                    Member(HaveItem, itemId, uint32_t(n8)) = Pointer<EditPartPiece>(n9 + atoraInfo3.address + 36)->tipId;
                                    Member(EditPartPiece, got, uint32_t(n11)) = 0;
                                    Pointer<HaveItem>(w.atoraTipInfo)->fromSlot = n7;
                                    Pointer<HaveItem>(w.atoraTipInfo)->source = 0;
                                    Pointer<HaveItem>(w.atoraTipInfo)->menuPart = int16_t(menuAtoraSel().part);
                                    n3 = 6;
                                }
                                else
                                    n3 = 2;
                            }
                        }
                        else
                        {
                            Pointer<EditPartPiece> editPartPiece(atoraInfo3.address + (n7 << 5) + 36);
                            int n14 = GetEditAtraPartsData(int16_t(menuAtoraSel().village), atoraInfo3->partNo) + (((n7 << 3) - n7) << 2) + 20;
                            int n15 = 1;
                            if (int16_t(Pointer<HaveItem>(w.atoraTipInfo)->itemId) != editPartPiece->tipId)
                                n15 = 0;
                            if (editPartPiece->got)
                                n15 = 0;
                            int word04 = editPartPiece->word04;
                            if (word04 >= 0 && !Member(EditPartPiece, got, uint32_t((word04 << 5) + atoraInfo3.address + 44)))
                                n15 = 0;
                            if (!AtraTipCanDisplay(n14))
                                n15 = 0;
                            if (n15)
                            {
                                editPartPiece->got = 1;
                                if (!atoraInfo3)
                                    return 0;
                                if (AtoraAllTipGet(atoraInfo3->partNo))
                                {
                                    ComMenuSePlay(15);
                                    menuAtoraSel().step = 4;
                                    menuAtoraSel().row = 0;
                                    menuAtoraSel().frames = 0;
                                }
                                else
                                    n3 = 5;
                                AtoraTipInfoInit();
                            }
                            else
                                n3 = 2;
                        }
                    }
                }
            }
            else if (CGamePad_Down(0x1cbc540, 32))
            {
                n3 = 2;
                if (int16_t(Pointer<HaveItem>(w.atoraTipInfo)->itemId) < 0)
                {
                    menuAtoraSel().choicePart = menuAtoraSel().part;
                    n2 = 100;
                }
                else
                    AtoraMenuTipCancel();
            }
        }
        if (row != menuAtoraSel().row || part != int16_t(menuAtoraSel().part))
            n3 = 0;
        ComMenuSePlay(n3);
        return n2;
    }

    // int AtoraTipKey(): the Atla tips' keys.
    DC_FUNCTION(0x21d4c0, "AtoraTipKey__Fv", int, AtoraTipKey, ())
    {
        Frame<0x90> frame;
        World &w = world();
        int n = 0;
        int row = menuAtoraSel().row;
        int page = menuAtoraSel().page;
        int boardKind = menuAtoraSel().boardKind;
        if (PersonalBoardKey() == 1)
        {
            int atoraInfo = SearchAtoraInfo(int16_t(menuAtoraSel().part));
            int atoraCompOrEvent = 0;
            if (atoraInfo)
                atoraCompOrEvent = AtoraCompOrEvent(atoraInfo);
            AtoraBoardEnableMovePos(int16_t(menuAtoraSel().part), frame + 0x70);
            menuAtoraSel().page = 0;
            if (atoraInfo && !atoraCompOrEvent)
            {
                int boardScroll = menuAtoraSel().boardScroll;
                int n2;
                if (int(menuAtoraSel().row) < (boardScroll << 2) + boardScroll + 10)
                    n2 = 2;
                else
                    n2 = 5;
                int atoraBoardGoToPos = AtoraBoardGoToPos(frame + 0x70, n2, 0);
                if (Pointer<AtoraTipKeyFrame>(frame + 0)->movable[atoraBoardGoToPos])
                    menuAtoraSel().row = atoraBoardGoToPos + 1;
                else
                    menuAtoraSel().row = 0;
            }
            else
                menuAtoraSel().row = 0;
            ComMenuSePlay(0);
        }
        int page2 = menuAtoraSel().page;
        if (page2 == 1)
        {
            if (row != menuAtoraSel().row || page != page2 || boardKind != menuAtoraSel().boardKind)
                ComMenuSePlay(0);
            if (CGamePad_Down(0x1cbc540, 64))
            {
                int n3 = menuAtoraSel().tipList + (menuAtoraSel().row << 1);
                if (int16_t(Pointer<HaveItem>(w.atoraTipInfo)->itemId) == int16_t(*Pointer<uint16_t>(n3)))
                    ComMenuSePlay(2);
                else
                {
                    ComMenuSePlay(1);
                    int n4 = int16_t(*Pointer<uint16_t>(n3));
                    *Pointer<uint16_t>(n3) = Pointer<HaveItem>(w.atoraTipInfo)->itemId;
                    Pointer<HaveItem>(w.atoraTipInfo)->itemId = n4;
                    Pointer<HaveItem>(w.atoraTipInfo)->fromSlot = menuAtoraSel().row;
                    Pointer<HaveItem>(w.atoraTipInfo)->source = 1;
                    Pointer<HaveItem>(w.atoraTipInfo)->menuPart = -1;
                }
                return 0;
            }
            if (CGamePad_Down(0x1cbc540, 32))
            {
                ComMenuSePlay(2);
                if (int16_t(Pointer<HaveItem>(w.atoraTipInfo)->itemId) < 0)
                    n = 100;
                else
                    AtoraMenuTipCancel();
            }
            else if (CGamePad_Down(0x1cbc540, 128))
            {
                ComMenuSePlay(1);
                SeitonAtoraTipBoard();
            }
        }
        return n;
    }

    // void AtoraMenuTipCancel(): the tip chosen given back (its part -1).
    DC_FUNCTION(0x21d7c0, "AtoraMenuTipCancel__Fv", void, AtoraMenuTipCancel, ())
    {
        World &w = world();
        Pointer<HaveItem> atoraTipInfo(w.atoraTipInfo);
        int source = atoraTipInfo->source;
        if (source)
        {
            if (source != 1)
                return;
            int n = menuAtoraSel().tipList + (atoraTipInfo->fromSlot << 1);
            int n2 = int16_t(*Pointer<uint16_t>(n));
            *Pointer<uint16_t>(n) = atoraTipInfo->itemId;
            Pointer<HaveItem>(w.atoraTipInfo)->itemId = n2;
            return;
        }
        int atoraInfo = SearchAtoraInfo(atoraTipInfo->menuPart);
        Pointer<HaveItem> atoraTipInfo2(w.atoraTipInfo);
        int n3 = atoraInfo + (atoraTipInfo2->fromSlot << 5);
        int n4 = n3 + 36;
        if (*Pointer<uint32_t>(n3 + 36) == int16_t(atoraTipInfo2->itemId) && !*Pointer<uint32_t>(n4 + 8))
            *Pointer<uint32_t>(n4 + 8) = 1;
        Pointer<HaveItem> atoraTipInfo3(w.atoraTipInfo);
        menuAtoraSel().part = atoraTipInfo3->menuPart;
        atoraTipInfo3->itemId = 65535;
    }

    // DrawMsgAtraWarning(ClsMes *, int, int): it calls ClsMes::MakeMesWin, MenuTextureReload, ClsMes::Step,
    // ClsMes::DrawMesWin.
    DC_FUNCTION(0x219fc0, "DrawMsgAtraWarning__FP6ClsMesii", void, DrawMsgAtraWarning, (Pointer<ClsMes> a0, int a1, int a2))
    {
        if (!a0)
            return;
        if (a0->mesId != 200)
            ClsMes_MakeMesWin(a0, 200);
        ClsMes_MakeMesWin(a0, 200);
        MenuTextureReload(a0->fontTexture);
        a0->fitToText = 1;
        a0->x = a1;
        a0->y = a2;
        ClsMes_Step(a0);
        ClsMes_DrawMesWin(a0);
    }

    // GetMenuAtraEventFlag(): a leaf (no calls).
    DC_FUNCTION(0x21a090, "GetMenuAtraEventFlag__Fv", int, GetMenuAtraEventFlag, ())
    {
        return int16_t(menuAtoraSel().eventFlag);
    }

    // SetMenuAtraEventFlag(int): a leaf (no calls).
    DC_FUNCTION(0x21a0a0, "SetMenuAtraEventFlag__Fi", void, SetMenuAtraEventFlag, (int a0))
    {
        menuAtoraSel().eventFlag = a0;
    }

    // AtoraBoardFadeEffect(): it calls CTextureManager::GetTexture, MGSetGsTEXA, set2DSprite.
    DC_ROUTINE(0x21d890, "AtoraBoardFadeEffect__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x21d8bc: goto L21d8bc;
        case 0x21d8e8: goto L21d8e8;
        case 0x21d9b0: goto L21d9b0;
        case 0x21da34: goto L21da34;
        case 0x21da90: goto L21da90;
        case 0x21dafc: goto L21dafc;
        case 0x21db6c: goto L21db6c;
        case 0x21dbd0: goto L21dbd0;
        case 0x21dc34: goto L21dc34;
        case 0x21dc40: goto L21dc40;
        default: break;
        }
        call.open(0x160, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29ea68;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x21d8bc)) // CTextureManager::GetTexture
            return;
    L21d8bc:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
        DC_MEMBER(CTexture, group, call.ram, call.sp() + 0x40) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, width, call.ram, r[2].uw[0])));
        DC_MEMBER(CTexture, width, call.ram, call.sp() + 0x42) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, height, call.ram, r[2].uw[0])));
        DC_MEMBER(CTexture, height, call.ram, call.sp() + 0x44) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, kind, call.ram, r[2].uw[0])));
        DC_MEMBER(CTexture, kind, call.ram, call.sp() + 0x46) = static_cast<uint16_t>(r[3].uw[0]);
        r[7].ud[0] = sx(r[2].uw[0] + 0x8);
        r[6].ud[0] = sx(call.sp() + 0x48);
        r[5].ud[0] = 4;
        for (;;)
        {
        L21d8e8:
            r[4].ud[0] = sx(word(call, r[7].uw[0]));
            r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
            r[7].ud[0] = sx(r[7].uw[0] + 0x8);
            r[5].ud[0] = sx(r[5].uw[0] - 0x1);
            word(call, r[6].uw[0]) = r[4].uw[0];
            word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            if (sd(r[5].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x21d8e8))
                return;
        }
        r[5].ud[0] = sx(call.sp() + 0x68);
        DC_MEMBER(CTexture, tex0, call.ram, r[5].uw[0]) = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        DC_MEMBER(CTexture, tex1, call.ram, call.sp() + 0x70) = DC_FIELD(CTexture, tex1, call.ram, r[2].uw[0]);
        r[3].ud[0] = sx(call.sp() + 0x78);
        f[3] = DC_FIELD(CTexture, pixels, call.ram, r[2].uw[0]);
        f[2] = DC_FIELD(CTexture, pixels1, call.ram, r[2].uw[0]);
        f[1] = DC_FIELD(CTexture, pixels2, call.ram, r[2].uw[0]);
        f[0] = DC_FIELD(CTexture, pixels3, call.ram, r[2].uw[0]);
        DC_MEMBER(CTexture, pixels, call.ram, r[3].uw[0]) = f[3];
        DC_MEMBER(CTexture, pixels1, call.ram, r[3].uw[0] + 0x4) = f[2];
        DC_MEMBER(CTexture, pixels2, call.ram, r[3].uw[0] + 0x8) = f[1];
        DC_MEMBER(CTexture, pixels3, call.ram, r[3].uw[0] + 0xc) = f[0];
        DC_MEMBER(CTexture, palette, call.ram, call.sp() + 0x88) = DC_FIELD(CTexture, palette, call.ram, r[2].uw[0]);
        DC_MEMBER(CTexture, preSwizzled, call.ram, call.sp() + 0x8c) = DC_FIELD(CTexture, preSwizzled, call.ram, r[2].uw[0]);
        r[3].ud[0] = sx(call.sp() + 0x40);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = byte(call, r[5].uw[0] + 0x4);
            r[2].ud[0] = 0 & 0x1;
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = (r[4].ud[0] & sx(0xfffffffb)) | r[3].ud[0];
            byte(call, r[5].uw[0] + 0x4) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x150);
            DC_FIELD(GsTexaReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7400));
            r[5].ud[0] = byte(call, call.sp() + 0x151);
            r[3].ud[0] = 0 + 0x80;
            r[2].ud[0] = (r[5].ud[0] & sx(0xffffff7f)) | r[3].ud[0];
            byte(call, call.sp() + 0x151) = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = 0x80;
            byte(call, call.sp() + 0x150) = static_cast<uint8_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x12f060, 0x21d9b0)) // MGSetGsTEXA
                return;
        L21d9b0:
            r[2].ud[0] = 0x40;
            DC_MEMBER(SpriteRgba, blue, call.ram, call.sp() + 0x15e) = static_cast<uint8_t>(r[2].uw[0]);
            DC_MEMBER(SpriteRgba, green, call.ram, call.sp() + 0x15d) = static_cast<uint8_t>(r[2].uw[0]);
            DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0x15c) = static_cast<uint8_t>(r[2].uw[0]);
            DC_MEMBER(SpriteRgba, blue, call.ram, call.sp() + 0x15a) = static_cast<uint8_t>(r[2].uw[0]);
            DC_MEMBER(SpriteRgba, green, call.ram, call.sp() + 0x159) = static_cast<uint8_t>(r[2].uw[0]);
            DC_MEMBER(SpriteRgba, red, call.ram, call.sp() + 0x158) = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = 0x80;
            r[17].ud[0] = sx(call.sp() + 0x15f);
            DC_MEMBER(SpriteRgba, alpha, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            r[16].ud[0] = sx(call.sp() + 0x15b);
            DC_MEMBER(SpriteRgba, alpha, call.ram, r[16].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = 0;
            r[3].ud[0] = 0x140;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[3].uw[0];
            r[2].ud[0] = 1;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = 0;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[2].uw[0];
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0x90);
            r[7].ud[0] = sx(call.sp() + 0xa0);
            r[8].ud[0] = sx(call.sp() + 0x158);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x15c);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x21da34)) // set2DSprite
                return;
        L21da34:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = 0;
            r[4].ud[0] = 0x140;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = 0x3d;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = 0;
            r[3].ud[0] = 1;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[3].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[4].uw[0];
            r[2].ud[0] = 0x3c;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[2].uw[0];
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[3].ud[0];
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0xb0);
            r[7].ud[0] = sx(call.sp() + 0xc0);
            r[8].ud[0] = sx(call.sp() + 0x158);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x15c);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x21da90)) // set2DSprite
                return;
        L21da90:
            DC_MEMBER(SpriteRgba, alpha, call.ram, r[16].uw[0]) = static_cast<uint8_t>(0x80);
            DC_MEMBER(SpriteRgba, alpha, call.ram, r[17].uw[0]) = static_cast<uint8_t>(0);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = 0;
            r[2].ud[0] = 0x3c;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[2].uw[0];
            r[3].ud[0] = 0x140;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = 0x3d;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = 0x3b;
            r[2].ud[0] = 1;
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7].ud[0] = sx(call.sp() + 0xe0);
            r[8].ud[0] = sx(call.sp() + 0x158);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x15c);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x21dafc)) // set2DSprite
                return;
        L21dafc:
            DC_MEMBER(SpriteRgba, alpha, call.ram, r[16].uw[0]) = static_cast<uint8_t>(0);
            DC_MEMBER(SpriteRgba, alpha, call.ram, r[17].uw[0]) = static_cast<uint8_t>(0x80);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = 0x114;
            r[3].ud[0] = 0x140;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = 0x5a;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = 0x115;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = 0x59;
            r[2].ud[0] = 1;
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0xf0);
            r[7].ud[0] = sx(call.sp() + 0x100);
            r[8].ud[0] = sx(call.sp() + 0x158);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x15c);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x21db6c)) // set2DSprite
                return;
        L21db6c:
            r[2].ud[0] = 0x80;
            DC_MEMBER(SpriteRgba, alpha, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            DC_MEMBER(SpriteRgba, alpha, call.ram, r[16].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = 0;
            r[4].ud[0] = 0x16e;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[4].uw[0];
            r[3].ud[0] = 0x140;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[3].uw[0];
            r[2].ud[0] = 1;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = r[4].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[2].uw[0];
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0x110);
            r[7].ud[0] = sx(call.sp() + 0x120);
            r[8].ud[0] = sx(call.sp() + 0x158);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x15c);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x21dbd0)) // set2DSprite
                return;
        L21dbd0:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = 0x16e;
            r[3].ud[0] = 0x140;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = 0x52;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = 0x16f;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = 0x51;
            r[2].ud[0] = 1;
            DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0x130);
            r[7].ud[0] = sx(call.sp() + 0x140);
            r[8].ud[0] = sx(call.sp() + 0x158);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x15c);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x21dc34)) // set2DSprite
                return;
        L21dc34:
            r[4] = {};
            if (call.callGuest(8, 0x12f060, 0x21dc40)) // MGSetGsTEXA
                return;
        }
    L21dc40:
    out:
        call.close(0x160, saves);
    }
    DC_RESUMES(0x21d890, 0x21d8bc, 0x21d8e8, 0x21d9b0, 0x21da34, 0x21da90, 0x21dafc, 0x21db6c, 0x21dbd0, 0x21dc34,
               0x21dc40);
}
