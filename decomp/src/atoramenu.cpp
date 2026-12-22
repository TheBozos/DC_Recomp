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
        memset(atoraNameMes().glyphBuf, 0, 256);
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
            sprintf(n, n, int(village2 + 1));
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
            menuAtoraSel().vibeX = Float(i * 58 + 334).bits;
            int n3 = (int(menuAtoraSel().row) >> 2) - menuAtoraSel().boardScroll;
            if (n3 < 0)
                n3 = 0;
            if (n3 >= 4)
                n3 = 3;
            int n4 = n3 * 5;
            menuAtoraSel().vibeY = Float(n4 * 10 + 118).bits;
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
                int n5 = village3 * 5;
                Element(ClsMes, textVars, uint32_t((i3 << 2) + 0x1da69b0)) = *Pointer<uint32_t>(atoraInfo2) + (n5 * 40 + 1000);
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
            n3 = village * 5;
            n4 = n3 * 40 + 1000;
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
    DC_FUNCTION(0x21ae80, "DrawAtoraSelect__Fi", void, DrawAtoraSelect, (int page))
    {
        Frame<0x1c0> frame;
        AtoraTexInfoGet();
        int n = 128;
        int step = menuAtoraSel().step;
        if (step != 6)
        {
            if (step == 2 || step == 1)
                n = page;
        }
        else
        {
            int frames = menuAtoraSel().frames;
            n = frames * 5;
        }
        if (n >= 129)
            n = 128;
        uint32_t mode = menuAtoraSel().mode;
        menuAtoraSel().plateAlpha = n;
        Pointer<EditPartRecord> atoraInfo(SearchAtoraInfo(int16_t(menuAtoraSel().part)));
        uint32_t atoraCompOrEvent = 0;
        int atoraAllTipGet = 0;
        if (atoraInfo)
        {
            atoraCompOrEvent = AtoraCompOrEvent(atoraInfo);
            atoraAllTipGet = AtoraAllTipGet(atoraInfo->partNo);
        }
        MenuTextureReload(world().atoraPartsBlock);
        Float f = 146.0f - 130.0f * Float(int16_t(menuAtoraSel().part));
        Float f2 = (f - Float(int(menuAtoraSel().listY))) / 2.0f;
        int fptosi2 = fptosi(f2);
        int i = fptosi2 & 1;
        if (fptosi2 < 0 && i)
            i -= 2;
        menuAtoraSel().listY = fptosi(Float(int(menuAtoraSel().listY)) + (f2 / 2.0f + Float(i)));
        int n2 = 1;
        if (Float(abs(fptosi(Float(int(menuAtoraSel().listY)) - f))) > 4.0f)
        {
            n2 = 0;
            atoraCompOrEvent = 0;
            atoraAllTipGet = 0;
        }
        if (menuAtoraSel().page || mode != 2)
            n2 = 0;
        int village = int16_t(menuAtoraSel().village);
        if (world().edNowMap != village)
            n2 = 0;
        if (!atoraInfo)
            n2 = 0;
        else if (atoraInfo->placedCount == atoraInfo->totalCount)
            n2 = 0;
        int atraBoardMaxNum = AtraBoardMaxNum(village);
        int nextParts = CEditPartsInfo_GetNextParts(world().edPartsInfo, -1);
        Float f3 = Float(int(menuAtoraSel().listY));
        if (world().atoraSelectLoaded)
        {
            world().atoraTalkFrame++;
            while (turn(nextParts >= 0))
            {
                DrawAtora(56, fptosi(f3), nextParts, n);
                nextParts = CEditPartsInfo_GetNextParts(world().edPartsInfo, nextParts);
                f3 += 130.0f;
                atraBoardMaxNum--;
            }
            while (turn(atraBoardMaxNum > 0))
            {
                DrawAtoraNothing(56, fptosi(f3), n);
                f3 += 130.0f;
                atraBoardMaxNum--;
            }
            if (world().atoraTalkFrame >= 0x989681)
                world().atoraTalkFrame = 0;
            if (n2 || (int16_t(menuAtoraSel().village) == 5 && atoraAllTipGet))
            {
                Float f4 = 208.0f + 8.0f * sinf(asFloat(*Pointer<uint32_t>(0x2a18a0)) * (Float(int(world().cursorVibeCnt) % 89) - 45.0f) / 45.0f);
                Pointer<IntRect>(frame + 0xd0)->x = 0;
                Member(IntRect, y, frame + 0xd4) = 0;
                Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x50)).bits;
                int n3 = frame + 0xdc;
                Member(IntRect, h, uint32_t(n3)) = Float(Float::raw(0x20)).bits;
                if (int16_t(menuAtoraSel().village) == 5 && atoraAllTipGet)
                    Pointer<IntRect>(frame + 0xd0)->x += 80;
                int h = Member(IntRect, h, uint32_t(n3));
                int w = Member(IntRect, w, frame + 0xd8);
                Pointer<IntRect>(frame + 0xf0)->x = Float(Float::raw(0x83)).bits;
                Member(IntRect, y, frame + 0xf4) = fptosi(1.0f + f4);
                Member(IntRect, w, frame + 0xf8) = w;
                Member(IntRect, h, frame + 0xfc) = h;
                DrawMenu2DSprite2(world().atoraCompleteTexture, frame + 0xf0, frame + 0xd0, 6, 6, 6, (n * 80) >> 7);
                int h2 = Member(IntRect, h, uint32_t(n3));
                int w2 = Member(IntRect, w, frame + 0xd8);
                Pointer<IntRect>(frame + 0x100)->x = Float(Float::raw(0x80)).bits;
                Member(IntRect, y, frame + 0x104) = fptosi(f4);
                Member(IntRect, w, frame + 0x108) = w2;
                Member(IntRect, h, frame + 0x10c) = h2;
                DrawMenu2DSprite(world().atoraCompleteTexture, frame + 0x100, frame + 0xd0, n);
            }
            if (menuAtoraSel().step == 4)
            {
                Pointer<GsAlphaReg> gsAlphaReg(frame + 0x1b0);
                gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
                Pointer<GsAlphaFields>(frame + 0x1b0)->blend &= -4;
                Pointer<GsAlphaFields>(frame + 0x1b0)->blend = (Pointer<GsAlphaFields>(frame + 0x1b0)->blend & -13) | 8;
                Pointer<GsAlphaFields>(frame + 0x1b0)->blend &= -49;
                Pointer<GsAlphaFields>(frame + 0x1b0)->blend = (Pointer<GsAlphaFields>(frame + 0x1b0)->blend & -193) | 64;
                MGSetGsALPHA(gsAlphaReg);
                int fptosi3 = fptosi(128.0f - 3.0f * Float(int(menuAtoraSel().frames)));
                if (fptosi3 < 5)
                {
                    fptosi3 = 0;
                    menuAtoraSel().step = 0;
                }
                Pointer<IntRect>(frame + 0x120)->x = Float(Float::raw(0x8c)).bits;
                Member(IntRect, y, frame + 0x124) = Float(Float::raw(0x1c0)).bits;
                Member(IntRect, w, frame + 0x128) = Float(Float::raw(0x74)).bits;
                Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x40)).bits;
                Pointer<IntRect>(frame + 0x110)->x = Float(Float::raw(0x34)).bits;
                Member(IntRect, y, frame + 0x114) = Float(Float::raw(0x8b)).bits;
                Member(IntRect, w, frame + 0x118) = Float(Float::raw(0x10c)).bits;
                Member(IntRect, h, frame + 0x11c) = Float(Float::raw(0x82)).bits;
                DrawMenu2DSprite(world().atoraPlateTexture, frame + 0x110, frame + 0x120, fptosi3);
                MGSetGsALPHA(0);
            }
            AtoraBoardFadeEffect();
        }
        int personalRetMax = PersonalRetMax(menuAtoraSel().boardKind);
        int boardScroll = menuAtoraSel().boardScroll;
        Float boardListY = asFloat(menuAtoraSel().boardListY);
        Float f5 = boardListY + (Float(127 - boardScroll * 40) - boardListY) / 4.0f;
        menuAtoraSel().boardListY = f5.bits;
        int fptosi4 = fptosi(f5);
        MenuTextureReload(int16_t(Pointer<CTexture>(world().perBrdTexture)->group));
        DrawPerBoardDraw(0, personalRetMax, 360, fptosi4, 129, 289, world().perBrdTexture, 128);
        if (world().atoraSelectLoaded)
        {
            MenuTextureReload(world().atoraPartsBlock);
            CommonIconDraw(menuAtoraSel().boardKind, personalRetMax, 360, fptosi4 + 1, 129, 289, n);
        }
        MenuTextureReload(int16_t(Pointer<CTexture>(world().perBrdTexture)->group));
        PersonalBoardTagDraw(menuAtoraSel().boardKind, 340, 120, world().perBrdTexture, 0, 128);
        Pointer<CTexture> perBrdTexture(world().perBrdTexture);
        if (perBrdTexture)
        {
            MenuTextureReload(int16_t(perBrdTexture->group));
            PersonalBoardDrawWaku(340, 120, world().perBrdTexture, 128);
            PersonalBoardScrlBarDraw(personalRetMax, 340, 120, 0x1da80f8, uint8_t(menuAtoraSel().boardScroll), world().perBrdTexture, 128);
            PersonalBoardMaxDraw(personalRetMax, 340, 120, world().perBrdTexture, 128);
        }
        AtoraNameDraw(0);
        if (GetAtoraMaxVillage() - 3 > 0)
        {
            int fptosi5 = fptosi(66.0f + 4.0f * sinf(asFloat(*Pointer<uint32_t>(0x2a18a0)) * Float(int(world().cursorVibeCnt) % 79 - 40) / 40.0f));
            Pointer<IntRect>(frame + 0x140)->x = Float(Float::raw(0x62)).bits;
            Member(IntRect, y, frame + 0x144) = Float(Float::raw(0x14)).bits;
            Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x1a)).bits;
            Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x18)).bits;
            Pointer<IntRect>(frame + 0x130)->x = Float(Float::raw(0x146)).bits;
            Member(IntRect, y, frame + 0x134) = fptosi5;
            Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x1a)).bits;
            Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x18)).bits;
            DrawMenu2DSprite(world().perBrdTexture, frame + 0x130, frame + 0x140, 128);
            Pointer<IntRect>(frame + 0x160)->x = Float(Float::raw(0x7c)).bits;
            Member(IntRect, y, frame + 0x164) = Float(Float::raw(0x14)).bits;
            Member(IntRect, w, frame + 0x168) = Float(Float::raw(0x1a)).bits;
            Member(IntRect, h, frame + 0x16c) = Float(Float::raw(0x18)).bits;
            Pointer<IntRect>(frame + 0x150)->x = Float(Float::raw(0x20c)).bits;
            Member(IntRect, y, frame + 0x154) = fptosi5;
            Member(IntRect, w, frame + 0x158) = Float(Float::raw(0x1a)).bits;
            Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0x18)).bits;
            DrawMenu2DSprite(world().perBrdTexture, frame + 0x150, frame + 0x160, 128);
        }
        Pointer<CTexture> perBrdTexture2(world().perBrdTexture);
        if (perBrdTexture2)
            MenuTextureReload(int16_t(perBrdTexture2->group));
        int page2 = menuAtoraSel().page;
        Float f6 = 0;
        Float f7 = 0;
        int fptosi6 = 0;
        int fptosi7 = 0;
        int n4 = 0;
        if (page2 != 1)
        {
            if (!page2)
            {
                if (!atoraInfo)
                {
                    f6 = 76.0f;
                    f7 = 176.0f;
                }
                else
                {
                    int row = menuAtoraSel().row;
                    if (!row)
                    {
                        f6 = 56.0f;
                        f7 = 176.0f;
                        fptosi6 = fptosi(58.0f);
                        fptosi7 = fptosi(161.0f);
                        n4 = 86;
                    }
                    else
                    {
                        n4 = 36;
                        int n5 = (row + 2) % 3;
                        f6 = Float(n5 * 44 + 146);
                        if (row > 0 && row < 4)
                            f7 = 167.0f;
                        else
                            f7 = 210.0f;
                        fptosi6 = fptosi(3.0f + f6);
                        fptosi7 = fptosi(f7 - 5.0f);
                    }
                }
            }
        }
        else
        {
            int row2 = menuAtoraSel().row;
            int n6 = row2 % 5;
            f6 = Float(n6 * 40 + 334);
            int n7 = row2 / 5 - menuAtoraSel().boardScroll;
            if (n7 < 0)
                n7 = 0;
            if (n7 >= 4)
                n7 = 3;
            f7 = Float(n7 * 40 + 138);
            fptosi6 = fptosi(f6);
            fptosi7 = fptosi(f7);
            n4 = 36;
        }
        menuAtoraSel().vibeSpriteX = 64;
        if (int16_t(Pointer<HaveItem>(world().atoraTipInfo)->itemId) >= 0)
        {
            menuAtoraSel().vibeSpriteX = 128;
            f6 += 25.0f;
            f7 += 12.0f;
        }
        else
        {
            int page3 = menuAtoraSel().page;
            if (page3 != 1)
            {
                if (!page3 && atoraInfo)
                {
                    int row3 = menuAtoraSel().row;
                    if (row3 > 0 && *Pointer<uint32_t>((row3 << 5) + atoraInfo.address + 12))
                    {
                        f6 += 27.0f;
                        f7 += 12.0f;
                        menuAtoraSel().vibeSpriteX = 96;
                    }
                    else
                        menuAtoraSel().vibeSpriteX = 64;
                }
            }
            else
            {
                int row4 = menuAtoraSel().row;
                if (row4 >= 0 && int16_t(*Pointer<uint16_t>(menuAtoraSel().tipList + (row4 << 1))) >= 0)
                {
                    f6 += 25.0f;
                    f7 += 12.0f;
                    menuAtoraSel().vibeSpriteX = 96;
                }
            }
        }
        Float vibeX = asFloat(menuAtoraSel().vibeX);
        menuAtoraSel().vibeX = (vibeX + (f6 - vibeX) / 4.0f).bits;
        Float vibeY = asFloat(menuAtoraSel().vibeY);
        menuAtoraSel().vibeY = (vibeY + (f7 - vibeY) / 4.0f).bits;
        if (!menuAtoraSel().step)
        {
            MenuTextureReload(world().atoraPartsBlock);
            int itemId = int16_t(Pointer<HaveItem>(world().atoraTipInfo)->itemId);
            if (itemId >= 0)
            {
                int retCTexAtora = RetCTexAtora(itemId, frame + 0x1b8, frame + 0x1bc);
                if (retCTexAtora)
                {
                    Float f8 = 7.0f * cosf(asFloat(*Pointer<uint32_t>(0x2a19a4)) * Float(int(world().cursorVibeCnt)));
                    Float f9 = 5.0f * sinf(asFloat(*Pointer<uint32_t>(0x2a1b00)) * Float(int(world().cursorVibeCnt)));
                    int fptosi8 = fptosi(2.0f + (asFloat(menuAtoraSel().vibeX) + f8));
                    int fptosi9 = fptosi(asFloat(menuAtoraSel().vibeY) + f9 - 14.0f);
                    int chipV = Member(DrawAtoraSelectFrame, chipV, frame + 0x1bc);
                    Pointer<IntRect>(frame + 0xe0)->x = Member(DrawAtoraSelectFrame, chipU, frame + 0x1b8);
                    Member(IntRect, y, frame + 0xe4) = chipV;
                    Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x24)).bits;
                    Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x24)).bits;
                    Pointer<IntRect>(frame + 0x170)->x = fptosi8 + 5;
                    Member(IntRect, y, frame + 0x174) = fptosi9 + 3;
                    Member(IntRect, w, frame + 0x178) = Float(Float::raw(0x24)).bits;
                    Member(IntRect, h, frame + 0x17c) = Float(Float::raw(0x24)).bits;
                    DrawMenu2DSprite2(retCTexAtora, frame + 0x170, frame + 0xe0, 10, 10, 10, 80);
                    Float f10 = asFloat(menuAtoraSel().vibeX) + f8;
                    fptosi(f10);
                    Float f11 = asFloat(menuAtoraSel().vibeY) + f9;
                    fptosi(f11);
                    Pointer<IntRect>(frame + 0x190)->x = Float(Float::raw(0x80)).bits;
                    Member(IntRect, y, frame + 0x194) = Float(Float::raw(0x28)).bits;
                    Member(IntRect, w, frame + 0x198) = Float(Float::raw(0x20)).bits;
                    Member(IntRect, h, frame + 0x19c) = Float(Float::raw(0x20)).bits;
                    Pointer<IntRect>(frame + 0x180)->x = fptosi(f10) + 6;
                    Member(IntRect, y, frame + 0x184) = fptosi(f11) + 3;
                    Member(IntRect, w, frame + 0x188) = Float(Float::raw(0x20)).bits;
                    Member(IntRect, h, frame + 0x18c) = Float(Float::raw(0x20)).bits;
                    DrawMenu2DSprite2(world().stayTexture, frame + 0x180, frame + 0x190, 10, 10, 10, 80);
                    Pointer<IntRect>(frame + 0x1a0)->x = fptosi8;
                    Member(IntRect, y, frame + 0x1a4) = fptosi9;
                    Member(IntRect, w, frame + 0x1a8) = Float(Float::raw(0x24)).bits;
                    Member(IntRect, h, frame + 0x1ac) = Float(Float::raw(0x24)).bits;
                    DrawMenu2DSprite(retCTexAtora, frame + 0x1a0, frame + 0xe0, 128);
                }
            }
            int n8 = 1;
            int page4 = menuAtoraSel().page;
            if (!page4)
            {
                if (!atoraInfo)
                    n8 = 0;
                if (mode == 2 && int(menuAtoraSel().row) > 0 && atoraCompOrEvent)
                    n8 = 0;
            }
            if (menuAtoraSel().step == 3 || (!page4 && !menuAtoraSel().row && int16_t(menuAtoraSel().village) == 5))
                n8 = 0;
            if (n8)
                DrawMenuWaku(Float(fptosi6 + 21), Float(fptosi7 - 14), n4, n4, 0, world().stayTexture, 128);
        }
    }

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
                            n6 = 128 - frames * 7;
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
                n6 = frames2 * 5 + 64;
            }
            if (n6 < 0)
                n6 = 0;
            if (n6 >= 129)
                n6 = 128;
            if (n7 < 0)
                n7 = 0;
            if (n7 >= 129)
                n7 = 128;
            Pointer<IntRect>(frame + 0x70)->x = Float(Float::raw(0x140)).bits;
            Member(IntRect, y, frame + 0x74) = 0;
            Member(IntRect, w, frame + 0x78) = Float(Float::raw(0x140)).bits;
            Member(IntRect, h, frame + 0x7c) = Float(Float::raw(0x1c0)).bits;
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
                menuAtoraSel().row = boardScroll * 5 + 5;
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
                            int n14 = GetEditAtraPartsData(int16_t(menuAtoraSel().village), atoraInfo3->partNo) + n7 * 28 + 20;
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
                if (int(menuAtoraSel().row) < boardScroll * 5 + 10)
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
    DC_FUNCTION(0x21d890, "AtoraBoardFadeEffect__Fv", void, AtoraBoardFadeEffect, ())
    {
        Frame<0x160> frame;
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x29ea68, -1));
        Pointer<CTexture>(frame + 0x40)->group = texture2->group;
        Member(CTexture, width, frame + 0x42) = texture2->width;
        Member(CTexture, height, frame + 0x44) = texture2->height;
        Member(CTexture, kind, frame + 0x46) = texture2->kind;
        int i = texture2.address + 8;
        int i2 = frame + 0x48;
        int i3 = 4;
        do
        {
            int n = *Pointer<uint32_t>(i);
            int n2 = *Pointer<uint32_t>(i + 4);
            i += 8;
            i3--;
            *Pointer<uint32_t>(i2) = n;
            *Pointer<uint32_t>(i2 + 4) = n2;
            i2 += 8;
        } while (turn(i3 > 0));
        int n3 = frame + 0x68;
        Member(CTexture, tex0, uint32_t(n3)) = texture2->tex0;
        Member(CTexture, tex1, frame + 0x70) = texture2->tex1;
        int n4 = frame + 0x78;
        Member(CTexture, pixels, uint32_t(n4)) = texture2->pixels;
        Member(CTexture, pixels1, uint32_t(n4 + 4)) = texture2->pixels1;
        Member(CTexture, pixels2, uint32_t(n4 + 8)) = texture2->pixels2;
        Member(CTexture, pixels3, uint32_t(n4 + 12)) = texture2->pixels3;
        Member(CTexture, palette, frame + 0x88) = texture2->palette;
        Member(CTexture, preSwizzled, frame + 0x8c) = texture2->preSwizzled;
        if (!(frame + 0x40))
            return;
        *Pointer<uint8_t>(n3 + 4) &= -5;
        Pointer<GsTexaReg> gsTexaReg(frame + 0x150);
        gsTexaReg->value = *Pointer<uint64_t>(0x2a23f0);
        *Pointer<uint8_t>(frame + 0x151) = (*Pointer<uint8_t>(frame + 0x151) & -129) | 128;
        *Pointer<uint8_t>(frame + 0x150) = 128;
        MGSetGsTEXA(gsTexaReg);
        Member(SpriteRgba, blue, frame + 0x15e) = 64;
        Member(SpriteRgba, green, frame + 0x15d) = 64;
        Pointer<SpriteRgba>(frame + 0x15c)->red = 64;
        Member(SpriteRgba, blue, frame + 0x15a) = 64;
        Member(SpriteRgba, green, frame + 0x159) = 64;
        Pointer<SpriteRgba>(frame + 0x158)->red = 64;
        int n5 = frame + 0x15f;
        Member(SpriteRgba, alpha, uint32_t(n5)) = 128;
        int n6 = frame + 0x15b;
        Member(SpriteRgba, alpha, uint32_t(n6)) = 128;
        Pointer<IntRect>(frame + 0xa0)->x = 0;
        Member(IntRect, y, frame + 0xa4) = 0;
        Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x140)).bits;
        Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x1)).bits;
        Pointer<IntRect>(frame + 0x90)->x = 0;
        Member(IntRect, y, frame + 0x94) = 0;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x140)).bits;
        Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x1)).bits;
        Pointer<StackArgs>(frame + 0)->arg9 = 1;
        int n7 = frame + 0x158;
        int n8 = frame + 0x15c;
        set2DSprite7(0, frame + 0x40, frame + 0x90, frame + 0xa0, n7, n7, n8, n8, *Pointer<uint32_t>(frame + 0));
        Pointer<IntRect>(frame + 0xc0)->x = 0;
        Member(IntRect, y, frame + 0xc4) = 0;
        Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x140)).bits;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x3d)).bits;
        Pointer<IntRect>(frame + 0xb0)->x = 0;
        Member(IntRect, y, frame + 0xb4) = Float(Float::raw(0x1)).bits;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x140)).bits;
        Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x3c)).bits;
        Pointer<StackArgs>(frame + 0)->arg9 = 1;
        int n9 = frame + 0x158;
        int n10 = frame + 0x15c;
        set2DSprite7(0, frame + 0x40, frame + 0xb0, frame + 0xc0, n9, n9, n10, n10, *Pointer<uint32_t>(frame + 0));
        Member(SpriteRgba, alpha, uint32_t(n6)) = 128;
        Member(SpriteRgba, alpha, uint32_t(n5)) = 0;
        Pointer<IntRect>(frame + 0xe0)->x = 0;
        Member(IntRect, y, frame + 0xe4) = Float(Float::raw(0x3c)).bits;
        Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x140)).bits;
        Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x3c)).bits;
        Pointer<IntRect>(frame + 0xd0)->x = 0;
        Member(IntRect, y, frame + 0xd4) = Float(Float::raw(0x3d)).bits;
        Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x140)).bits;
        Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x3b)).bits;
        Pointer<StackArgs>(frame + 0)->arg9 = 1;
        int n11 = frame + 0x158;
        int n12 = frame + 0x15c;
        set2DSprite7(0, frame + 0x40, frame + 0xd0, frame + 0xe0, n11, n11, n12, n12, *Pointer<uint32_t>(frame + 0));
        Member(SpriteRgba, alpha, uint32_t(n6)) = 0;
        Member(SpriteRgba, alpha, uint32_t(n5)) = 128;
        Pointer<IntRect>(frame + 0x100)->x = 0;
        Member(IntRect, y, frame + 0x104) = Float(Float::raw(0x114)).bits;
        Member(IntRect, w, frame + 0x108) = Float(Float::raw(0x140)).bits;
        Member(IntRect, h, frame + 0x10c) = Float(Float::raw(0x5a)).bits;
        Pointer<IntRect>(frame + 0xf0)->x = 0;
        Member(IntRect, y, frame + 0xf4) = Float(Float::raw(0x115)).bits;
        Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x140)).bits;
        Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x59)).bits;
        Pointer<StackArgs>(frame + 0)->arg9 = 1;
        int n13 = frame + 0x158;
        int n14 = frame + 0x15c;
        set2DSprite7(0, frame + 0x40, frame + 0xf0, frame + 0x100, n13, n13, n14, n14, *Pointer<uint32_t>(frame + 0));
        Member(SpriteRgba, alpha, uint32_t(n5)) = 128;
        Member(SpriteRgba, alpha, uint32_t(n6)) = 128;
        Pointer<IntRect>(frame + 0x120)->x = 0;
        Member(IntRect, y, frame + 0x124) = Float(Float::raw(0x16e)).bits;
        Member(IntRect, w, frame + 0x128) = Float(Float::raw(0x140)).bits;
        Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x1)).bits;
        Pointer<IntRect>(frame + 0x110)->x = 0;
        Member(IntRect, y, frame + 0x114) = Float(Float::raw(0x16e)).bits;
        Member(IntRect, w, frame + 0x118) = Float(Float::raw(0x140)).bits;
        Member(IntRect, h, frame + 0x11c) = Float(Float::raw(0x1)).bits;
        Pointer<StackArgs>(frame + 0)->arg9 = 1;
        int n15 = frame + 0x158;
        int n16 = frame + 0x15c;
        set2DSprite7(0, frame + 0x40, frame + 0x110, frame + 0x120, n15, n15, n16, n16, *Pointer<uint32_t>(frame + 0));
        Pointer<IntRect>(frame + 0x140)->x = 0;
        Member(IntRect, y, frame + 0x144) = Float(Float::raw(0x16e)).bits;
        Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x140)).bits;
        Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x52)).bits;
        Pointer<IntRect>(frame + 0x130)->x = 0;
        Member(IntRect, y, frame + 0x134) = Float(Float::raw(0x16f)).bits;
        Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x140)).bits;
        Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x51)).bits;
        Pointer<StackArgs>(frame + 0)->arg9 = 1;
        int n17 = frame + 0x158;
        int n18 = frame + 0x15c;
        set2DSprite7(0, frame + 0x40, frame + 0x130, frame + 0x140, n17, n17, n18, n18, *Pointer<uint32_t>(frame + 0));
        MGSetGsTEXA(0);
    }
}
