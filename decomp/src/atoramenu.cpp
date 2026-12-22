// The Atla menu's first page (the town's "Georama" parts menu): InitMenuAtora1 sets it up: the personal board, the
// texture blocks given (the village block, the parts block, the buffer aligned), its two message objects preset, the
// select slots emptied, the event flag off and the cursor (the save's menu cursor) restored. The village texture block
// left guest RAM for the native world (world.h: atoraVillageBlock); the rest of its record stays. MenuAtoraAfterFadeIn
// opens Atla's message window once the menu has faded in. The parts page (InitMenuAtoraSelect, MenuAtoraSelectKey): its
// village's pack read into the buffer InitMenuAtora1 aligned, which left guest RAM (world.h: atoraSelectBuffer).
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

    // void InitMenuAtora1(int mode, int town, int *blocks, uchar *buffer): the mode and town kept, the personal
    // board (the save's dungeon status, town + 3, 2); the blocks (the village's, the parts'), the buffer (aligned),
    // nothing used of it; both message objects preset (4), the slots' marks -1, the third object's text 256 bytes
    // cleared, its colour the language's of gp - 0x76B0's, ten slots 999 / -1. The page's cursor from the save's
    // menu cursor when its first half is 0 (its + 0x1C: 0 or 1, the part at + 8 for 0, the row (+ 8) / 5 - 2 at
    // least 0 for 1), else all 0; with the event flag, the part from 0x1DA8268.
    DC_FUNCTION(0x21a130, "InitMenuAtora1__FiiPiP1", void, InitMenuAtora1, (int mode2, int town, int blocks, int buffer2))
    {
        Frame<0x50> frame;
        World &w = world();
        menuAtoraSel().mode = mode2;
        InitPersonalBoardMode(CSaveData_GetDngStatus(w.saveDataPtr), AddressOf(g_MenuAtoraSel, gap014[0]), 2, town + 3);
        menuAtoraSel().savedMesBuff = commonMenuMes2().textBuf;
        w.atoraVillageBlock = *Pointer<uint32_t>(blocks);
        w.atoraPartsBlock = *Pointer<uint32_t>(blocks + 4);
        w.atoraSelectBuffer = buffer2;
        w.atoraSelectBuffer = MenuCalcBufAlignment(buffer2);
        w.atoraSelectLoaded = 0;
        menuAtoraSel().town = town;
        ClsMes_Preset(CommonMenuMes3, 4);
        commonMenuMes3().frameStyle = 0;
        commonMenuMes3().bottomMark = 0;
        commonMenuMes3().anchorMode = -1;
        commonMenuMes3().mesId = -1;
        ClsMes_Preset(AtoraNameMes, 4);
        atoraNameMes().glyphBuf = MesWinTexBuff_12.address;
        memset(atoraNameMes().glyphBuf, 0, 256);
        atoraNameMes().maxRows = 4;
        int n = int16_t(*Pointer<uint16_t>(0x2a2144));
        int n2 = *Pointer<uint8_t>(0x2a2146);
        *Pointer<uint32_t>(frame + 0x48) = *Pointer<uint32_t>(0x2a2140);
        *Pointer<uint16_t>(frame + 0x48 + 4) = n;
        *Pointer<uint8_t>(frame + 0x48 + 6) = n2;
        int n3 = GetMenuLangFlag() + (frame + 0);
        atoraNameMes().cellW = *Pointer<int8_t>(n3 + 72);
        atoraNameMes().glyphWidthMode = 2;
        for (int i = 0; turn(i < 10); i++)
        {
            AtoraNameMes->textVars[i] = 999;
            AtoraNameMes->numbers[i] = -1;
        }
        atoraNameMes().mesId = -1;
        atoraNameMes().shiftPunct = 1;
        w.atoraTipInfo = AddressOf(g_MenuAtoraSel, gap044[0]).as<HaveItem>();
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
            menuAtoraSel().page = menuCursor->screen[3];
            int page = menuAtoraSel().page;
            if (page < 0 || page >= 2)
                menuAtoraSel().page = 0;
            int cursor = menuCursor->cursor[3];
            int page2 = menuAtoraSel().page;
            if (page2 == 1)
            {
                menuAtoraSel().row = cursor;
                menuAtoraSel().boardScroll = menuAtoraSel().row / 5 - 2;
                if (menuAtoraSel().boardScroll < 0)
                    menuAtoraSel().boardScroll = 0;
            }
            else if (!page2)
                menuAtoraSel().part = cursor;
        }
        if (!GetMenuAtraEventFlag())
            return;
        menuAtoraSel().part = uint16_t(menuAtoraSel().eventPart);
    }

    // void MenuAtoraAfterFadeIn(): Atla's message window (0x1DA2350) given Atla's messages (world.h: atoraMesFile),
    // 0x1DA3A0C -1, and opened on the message of the cursor's part (AtoraMsgNoGet of the halves at 0x1DA80DC, + 1000;
    // 0 when there is none).
    DC_FUNCTION(0x21a0b0, "MenuAtoraAfterFadeIn__Fv", void, MenuAtoraAfterFadeIn, ())
    {
        ClsMes_SetBuff(CommonMenuMes2, world().atoraMesFile);
        commonMenuMes2().mesId = -1;
        int atoraMsgNoGet = AtoraMsgNoGet(menuAtoraSel().village, menuAtoraSel().part, 0);
        int n;
        if (atoraMsgNoGet < 0)
            n = 0;
        else
            n = atoraMsgNoGet + 1000;
        ClsMes_MakeMesWin(CommonMenuMes2, n);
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
        int village2 = menuAtoraSel().village;
        if (!w.atoraSelectLoaded)
        {
            GetPathReadDifferntLang(frame + 0x40);
            strcat(frame + 0x40, 0x29ea00 /* "a%d.pak" */);
            sprintf(int(frame + 0x40), int(frame + 0x40), int(village2 + 1));
            if (ReadBGSync())
                BreakReadBG();
            StartReadBG();
            LoadFileBG(frame + 0x40, w.atoraSelectBuffer, 0);
            menuAtoraSel().half1A8 = 0;
            int mode2 = menuAtoraSel().mode;
            if ((mode2 == 2 || mode2 == 1) && menuAtoraSel().village == w.mapNo)
                w.edPartsInfo = g_EditPartsInfo;
            else
            {
                w.edPartsInfo = BtEditPartsInfo;
                CEditPartsInfo_Load(w.edPartsInfo, menuAtoraSel().village, w.saveDataPtr, 1);
            }
        }
        menuAtoraSel().tipList = CSaveData_GetElemData(w.saveDataPtr, village2);
        int nextPartsNum = CEditPartsInfo_GetNextPartsNum(w.edPartsInfo, -1);
        AtoraTipInfoInit();
        int n = AtraBoardMaxNum(menuAtoraSel().village) - 1;
        if (n < menuAtoraSel().part)
            menuAtoraSel().part = n;
        int atoraInfo = SearchAtoraInfo(menuAtoraSel().part);
        if (!menuAtoraSel().page)
        {
            if (!atoraInfo)
                menuAtoraSel().row = 0;
            else
            {
                int row = menuAtoraSel().row;
                if (row > 0 && int(*Pointer<uint32_t>(row * 32 + atoraInfo + 4)) < 0)
                    menuAtoraSel().row = 0;
            }
        }
        menuAtoraSel().listY = fptosi(146.0f - 130.0f * Float(menuAtoraSel().part));
        if (nextPartsNum > 0)
        {
            menuAtoraSel().vibeX = 38.0f;
            menuAtoraSel().vibeY = 175.0f;
        }
        else
        {
            // The cursor by the row: x 334 + 58 x (row mod 4), y 118 + 50 x (row / 4 - the top, 0..3).
            int row = menuAtoraSel().row;
            int i = row & 3;
            if (row < 0 && i)
                i -= 4;
            menuAtoraSel().vibeX = Float(i * 58 + 334);
            int n2 = (menuAtoraSel().row >> 2) - menuAtoraSel().boardScroll;
            if (n2 < 0)
                n2 = 0;
            if (n2 >= 4)
                n2 = 3;
            int n3 = n2 * 5;
            menuAtoraSel().vibeY = Float(n3 * 10 + 118);
        }
        if (nextPartsNum <= 0)
            return;
        // The three parts after the chosen one: their message numbers and the y of the first.
        int i = menuAtoraSel().part - 1;
        int fptosi2 = fptosi(Float(menuAtoraSel().listY + 80) + 130.0f * Float(i));
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 3)
            {
                atoraNameMes().mesId = -1;
                ClsMes_MakeMesWin(AtoraNameMes, 210);
                return;
            }
            loopTurned();
            int atoraInfo2 = SearchAtoraInfo(i);
            if (!atoraInfo2)
                AtoraNameMes->textVars[i2] = 999;
            else
            {
                int village3 = menuAtoraSel().village;
                int n2 = village3 * 5;
                AtoraNameMes->textVars[i2] = *Pointer<uint32_t>(atoraInfo2) + (n2 * 40 + 1000);
                atoraNameMes().lines[0].x = 134;
                atoraNameMes().lines[0].y = fptosi2;
                fptosi2 = fptosi(Float(fptosi2) + 130.0f);
            }
            i++;
            i2++;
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
        // The tips' part (atoraTipInfo's + 0x10, a half).
        int atoraTipKey = 0;
        if (!ReadBGSync() && !w.atoraSelectLoaded)
            w.atoraSelectLoaded = AtoraTextureEnter();
        int step2 = menuAtoraSel().step;
        if (uint32_t(step2) < 11)
        {
            jumpTable();
            switch (step2)
            {
            case 0:
                break;
            case 1:
                // 1: after 16 frames with the textures in, Atla's window.
                if (menuAtoraSel().frames < 16 || !w.atoraSelectLoaded)
                    goto L1;
                menuAtoraSel().step = 0;
                MenuAtoraAfterFadeIn();
                goto L1;
            case 2:
                // 2: after 19 frames, the exit.
                if (menuAtoraSel().frames < 19)
                    goto L1;
                ExitAtoraSelect();
                menuAtoraSel().step = 0;
                goto L1;
            case 3:
            {
                // 3: the fifth village's part: Atla's event; else in mode 2 the part to build.
                if (menuAtoraSel().village == 5)
                {
                    SetMenuAtraEventFlag(1);
                    menuAtoraSel().step = 7;
                    GetPrevEastKingSndVol();
                    SndBgmFadeOut(45, 0);
                    goto L1;
                }
                if (menuAtoraSel().mode != 2)
                    goto L1;
                CEditPartsInfo_GetPartsInfo(w.edPartsInfo, menuAtoraSel().part);
                menuAtoraSel().step = 0;
                w.editMenuStatus.mode = 5;
                int part = menuAtoraSel().part;
                w.editMenuStatus.atla = part;
                menuAtoraSel().choicePart = part;
                ExitAtoraSelect();
                CGamePad_AutoRepeatOff(GamePad);
                CGamePad_MenuModeOff(GamePad);
                return 110;
            }
            case 4:
                if (menuAtoraSel().frames < 41)
                    goto L1;
                menuAtoraSel().step = 0;
                goto L1;
            case 5:
                goto L1;
            case 6:
                if (menuAtoraSel().frames >= 25 && w.atoraSelectLoaded)
                    menuAtoraSel().step = 0;
                break;
            case 7:
            {
                // 7: the music faded (stopped at 50), after 71 frames the parts saved and Atla's event started.
                if (menuAtoraSel().frames < 50)
                    SndStep();
                if (menuAtoraSel().frames == 50)
                    SndBgmStop();
                if (menuAtoraSel().frames < 71)
                    goto L1;
                CEditPartsInfo_Save(w.edPartsInfo, menuAtoraSel().village, w.saveDataPtr);
                menuAtoraSel().step = 8;
                *Pointer<uint32_t>(frame + 0x4c) = *Pointer<uint32_t>(0x2a214c);
                *Pointer<uint32_t>(frame + 0x4c) = w.atoraPartsBlock;
                int atoraInfo = SearchAtoraInfo(menuAtoraSel().part);
                int n = *Pointer<uint32_t>(atoraInfo);
                menuAtoraSel().eventPart = uint16_t(menuAtoraSel().part);
                menuAtoraSel().choicePart = uint16_t(menuAtoraSel().part);
                InitEastKingEvent(n, frame + 0x4c, w.atoraSelectBuffer);
                goto L1;
            }
            case 8:
                // 8: Atla's event; done (1): the page anew.
                if (EastKingEventKey() != 1)
                    goto L1;
                menuAtoraSel().step = 9;
                w.atoraSelectLoaded = 0;
                InitMenuAtoraSelect(menuAtoraSel().village);
                SetMenuAtraEventFlag(0);
                menuAtoraSel().frames = 0;
                goto L1;
            case 9:
                // 9: the music on for 65 frames.
                SndStep();
                if (menuAtoraSel().frames < 65)
                    goto L1;
                menuAtoraSel().step = 0;
                goto L1;
            default:
                if (!CGamePad_Down(GamePad, 96))
                    goto L1;
                menuAtoraSel().step = 0;
                goto L1;
            }
            int page = menuAtoraSel().page;
            if (page == 1)
                atoraTipKey = AtoraTipKey();
            else if (!page)
                atoraTipKey = AtoraBoardKey();
            int atoraMaxVillage = GetAtoraMaxVillage();
            // R1 / L1 (unless a tip's part is shown): the next / previous village, 3..the last, wrapping.
            int boardKind = menuAtoraSel().boardKind;
            if (CGamePad_Down(GamePad, 10))
            {
                if (w.atoraTipInfo->itemId >= 0)
                    ComMenuSePlay(2);
                else
                {
                    menuAtoraSel().boardKind++;
                    if (atoraMaxVillage < menuAtoraSel().boardKind)
                        menuAtoraSel().boardKind = 3;
                }
            }
            if (CGamePad_Down(GamePad, 5))
            {
                if (w.atoraTipInfo->itemId >= 0)
                    ComMenuSePlay(2);
                else
                {
                    menuAtoraSel().boardKind--;
                    if (menuAtoraSel().boardKind < 3)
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
                        int atoraInfo = SearchAtoraInfo(menuAtoraSel().part);
                        w.editMenuStatus.mode = 0;
                        w.editMenuStatus.part = *Pointer<uint32_t>(atoraInfo);
                        menuAtoraSel().choicePart = uint16_t(menuAtoraSel().part);
                        ExitAtoraSelect();
                        ComMenuSePlay(1);
                    }
                }
                else
                {
                    // 20: another village (not while a tip's part is shown): the parts saved, the page anew.
                    if (w.atoraTipInfo->itemId >= 0)
                        ComMenuSePlay(2);
                    else
                    {
                        CEditPartsInfo_Save(w.edPartsInfo, menuAtoraSel().village, w.saveDataPtr);
                        menuAtoraSel().village = int16_t(uint16_t(menuAtoraSel().boardKind)) - 3;
                        w.atoraSelectLoaded = 0;
                        int atraBoardMaxNum = AtraBoardMaxNum(menuAtoraSel().village);
                        if (menuAtoraSel().part >= atraBoardMaxNum)
                            menuAtoraSel().part = atraBoardMaxNum;
                        menuAtoraSel().choicePart = uint16_t(menuAtoraSel().part);
                        InitMenuAtoraSelect(menuAtoraSel().village);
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
                CEditPartsInfo_Save(w.edPartsInfo, menuAtoraSel().village, w.saveDataPtr);
                ExitAtoraSelect();
            }
        }
    L1:
        // Atla's window: the board's part message (1000 +, -0x314: 212), the tip's (1000 + 200 x village +), none
        // until the textures are in or while the fade in waits.
        int n = 0;
        int page = menuAtoraSel().page;
        if (page != 1)
        {
            if (!page)
            {
                int atoraMsgNoGet = AtoraMsgNoGet(menuAtoraSel().village, menuAtoraSel().part, menuAtoraSel().row);
                n = atoraMsgNoGet + 1000;
                if (atoraMsgNoGet < 0)
                    n = 0;
                if (atoraMsgNoGet == -788)
                    n = 212;
            }
        }
        else
        {
            int itemId = int16_t(*Pointer<uint16_t>(menuAtoraSel().tipList + (menuAtoraSel().row << 1)));
            int village = menuAtoraSel().village;
            int n2 = village * 5;
            int n3 = n2 * 40 + 1000;
            // The element's part, or (none) the tip's shown part.
            if (itemId < 0)
            {
                itemId = w.atoraTipInfo->itemId;
                if (itemId < 0)
                    goto L2;
            }
            n = n3 + AtoraTipOnlyMsgNoGet(village, itemId);
        L2:
            if (n < 0)
                n = 0;
        }
        if (!w.atoraSelectLoaded || menuAtoraSel().step == 1)
            n = 0;
        if (commonMenuMes2().mesId != n)
            ClsMes_MakeMesWin(CommonMenuMes2, n);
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
        Pointer<DrawAtoraSelectFrame> drawAtoraSelectFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xd0);
        Pointer<IntRect> intRect2(frame + 0xe0);
        Pointer<IntRect> intRect3(frame + 0xf0);
        Pointer<IntRect> intRect4(frame + 0x100);
        Pointer<IntRect> intRect5(frame + 0x110);
        Pointer<IntRect> intRect6(frame + 0x120);
        Pointer<IntRect> intRect7(frame + 0x130);
        Pointer<IntRect> intRect8(frame + 0x140);
        Pointer<IntRect> intRect9(frame + 0x150);
        Pointer<IntRect> intRect10(frame + 0x160);
        Pointer<IntRect> intRect11(frame + 0x170);
        Pointer<IntRect> intRect12(frame + 0x180);
        Pointer<IntRect> intRect13(frame + 0x190);
        Pointer<IntRect> intRect14(frame + 0x1a0);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x1b0);
        AtoraTexInfoGet();
        int n = 128;
        int step2 = menuAtoraSel().step;
        if (step2 != 6)
        {
            if (step2 == 2 || step2 == 1)
                n = page;
        }
        else
        {
            int frames = menuAtoraSel().frames;
            n = frames * 5;
        }
        if (n >= 129)
            n = 128;
        uint32_t mode2 = menuAtoraSel().mode;
        menuAtoraSel().plateAlpha = n;
        Pointer<EditPartRecord> atoraInfo(SearchAtoraInfo(menuAtoraSel().part));
        uint32_t atoraCompOrEvent = 0;
        int atoraAllTipGet = 0;
        if (atoraInfo)
        {
            atoraCompOrEvent = AtoraCompOrEvent(atoraInfo);
            atoraAllTipGet = AtoraAllTipGet(atoraInfo->partNo);
        }
        MenuTextureReload(world().atoraPartsBlock);
        Float f2 = 146.0f - 130.0f * Float(menuAtoraSel().part);
        Float f3 = (f2 - Float(menuAtoraSel().listY)) / 2.0f;
        int fptosi2 = fptosi(f3);
        int i = fptosi2 & 1;
        if (fptosi2 < 0 && i)
            i -= 2;
        menuAtoraSel().listY = fptosi(Float(menuAtoraSel().listY) + (f3 / 2.0f + Float(i)));
        int n2 = 1;
        if (Float(abs(fptosi(Float(menuAtoraSel().listY) - f2))) > 4.0f)
        {
            n2 = 0;
            atoraCompOrEvent = 0;
            atoraAllTipGet = 0;
        }
        if (menuAtoraSel().page || mode2 != 2)
            n2 = 0;
        int village = menuAtoraSel().village;
        if (world().edNowMap != village)
            n2 = 0;
        if (!atoraInfo)
            n2 = 0;
        else if (atoraInfo->placedCount == atoraInfo->totalCount)
            n2 = 0;
        int atraBoardMaxNum = AtraBoardMaxNum(village);
        int nextParts = CEditPartsInfo_GetNextParts(world().edPartsInfo, -1);
        Float f4 = Float(menuAtoraSel().listY);
        if (world().atoraSelectLoaded)
        {
            world().atoraTalkFrame++;
            while (turn(nextParts >= 0))
            {
                DrawAtora(56, fptosi(f4), nextParts, n);
                nextParts = CEditPartsInfo_GetNextParts(world().edPartsInfo, nextParts);
                f4 += 130.0f;
                atraBoardMaxNum--;
            }
            while (turn(atraBoardMaxNum > 0))
            {
                DrawAtoraNothing(56, fptosi(f4), n);
                f4 += 130.0f;
                atraBoardMaxNum--;
            }
            if (world().atoraTalkFrame >= 0x989681)
                world().atoraTalkFrame = 0;
            if (n2 || (menuAtoraSel().village == 5 && atoraAllTipGet))
            {
                Float f5 = 208.0f + 8.0f * sinf(3.1415927f * (Float(world().cursorVibeCnt % 89) - 45.0f) / 45.0f);
                intRect->x = 0;
                intRect->y = 0;
                intRect->w = 80;
                intRect->h = 32;
                if (menuAtoraSel().village == 5 && atoraAllTipGet)
                    intRect->x += 80;
                int h = intRect->h;
                int w = intRect->w;
                intRect3->x = 131;
                intRect3->y = fptosi(1.0f + f5);
                intRect3->w = w;
                intRect3->h = h;
                DrawMenu2DSprite2(world().atoraCompleteTexture, intRect3, intRect, 6, 6, 6, (n * 80) >> 7);
                int h2 = intRect->h;
                int w2 = intRect->w;
                intRect4->x = 128;
                intRect4->y = fptosi(f5);
                intRect4->w = w2;
                intRect4->h = h2;
                DrawMenu2DSprite(world().atoraCompleteTexture, intRect4, intRect, n);
            }
            if (menuAtoraSel().step == 4)
            {
                Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
                gsAlphaFields->blend &= -4;
                gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
                gsAlphaFields->blend &= -49;
                gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
                MGSetGsALPHA(gsAlphaFields);
                int fptosi3 = fptosi(128.0f - 3.0f * Float(menuAtoraSel().frames));
                if (fptosi3 < 5)
                {
                    fptosi3 = 0;
                    menuAtoraSel().step = 0;
                }
                intRect6->x = 140;
                intRect6->y = 448;
                intRect6->w = 116;
                intRect6->h = 64;
                intRect5->x = 52;
                intRect5->y = 139;
                intRect5->w = 268;
                intRect5->h = 130;
                DrawMenu2DSprite(world().atoraPlateTexture, intRect5, intRect6, fptosi3);
                MGSetGsALPHA(0);
            }
            AtoraBoardFadeEffect();
        }
        int personalRetMax = PersonalRetMax(menuAtoraSel().boardKind);
        int boardScroll = menuAtoraSel().boardScroll;
        Float boardListY = menuAtoraSel().boardListY;
        Float f5 = boardListY + (Float(127 - boardScroll * 40) - boardListY) / 4.0f;
        menuAtoraSel().boardListY = f5;
        int fptosi3 = fptosi(f5);
        MenuTextureReload(world().perBrdTexture->group);
        DrawPerBoardDraw(0, personalRetMax, 360, fptosi3, 129, 289, world().perBrdTexture, 128);
        if (world().atoraSelectLoaded)
        {
            MenuTextureReload(world().atoraPartsBlock);
            CommonIconDraw(menuAtoraSel().boardKind, personalRetMax, 360, fptosi3 + 1, 129, 289, n);
        }
        MenuTextureReload(world().perBrdTexture->group);
        PersonalBoardTagDraw(menuAtoraSel().boardKind, 340, 120, world().perBrdTexture, 0, 128);
        Pointer<CTexture> perBrdTexture = world().perBrdTexture;
        if (perBrdTexture)
        {
            MenuTextureReload(perBrdTexture->group);
            PersonalBoardDrawWaku(340, 120, world().perBrdTexture, 128);
            PersonalBoardScrlBarDraw(personalRetMax, 340, 120, AddressOf(g_MenuAtoraSel, gap028[0]), uint8_t(menuAtoraSel().boardScroll), world().perBrdTexture, 128);
            PersonalBoardMaxDraw(personalRetMax, 340, 120, world().perBrdTexture, 128);
        }
        AtoraNameDraw(0);
        if (GetAtoraMaxVillage() - 3 > 0)
        {
            int fptosi4 = fptosi(66.0f + 4.0f * sinf(3.1415927f * Float(world().cursorVibeCnt % 79 - 40) / 40.0f));
            intRect8->x = 98;
            intRect8->y = 20;
            intRect8->w = 26;
            intRect8->h = 24;
            intRect7->x = 326;
            intRect7->y = fptosi4;
            intRect7->w = 26;
            intRect7->h = 24;
            DrawMenu2DSprite(world().perBrdTexture, intRect7, intRect8, 128);
            intRect10->x = 124;
            intRect10->y = 20;
            intRect10->w = 26;
            intRect10->h = 24;
            intRect9->x = 524;
            intRect9->y = fptosi4;
            intRect9->w = 26;
            intRect9->h = 24;
            DrawMenu2DSprite(world().perBrdTexture, intRect9, intRect10, 128);
        }
        Pointer<CTexture> perBrdTexture2 = world().perBrdTexture;
        if (perBrdTexture2)
            MenuTextureReload(perBrdTexture2->group);
        int page2 = menuAtoraSel().page;
        Float f6 = 0;
        Float f7 = 0;
        int fptosi4 = 0;
        int fptosi5 = 0;
        int n3 = 0;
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
                        fptosi4 = fptosi(58.0f);
                        fptosi5 = fptosi(161.0f);
                        n3 = 86;
                    }
                    else
                    {
                        n3 = 36;
                        int n4 = (row + 2) % 3;
                        f6 = Float(n4 * 44 + 146);
                        if (row > 0 && row < 4)
                            f7 = 167.0f;
                        else
                            f7 = 210.0f;
                        fptosi4 = fptosi(3.0f + f6);
                        fptosi5 = fptosi(f7 - 5.0f);
                    }
                }
            }
        }
        else
        {
            int row = menuAtoraSel().row;
            int n4 = row % 5;
            f6 = Float(n4 * 40 + 334);
            int n5 = row / 5 - menuAtoraSel().boardScroll;
            if (n5 < 0)
                n5 = 0;
            if (n5 >= 4)
                n5 = 3;
            f7 = Float(n5 * 40 + 138);
            fptosi4 = fptosi(f6);
            fptosi5 = fptosi(f7);
            n3 = 36;
        }
        menuAtoraSel().vibeSpriteX = 64;
        if (world().atoraTipInfo->itemId >= 0)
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
                    int row = menuAtoraSel().row;
                    if (row > 0 && *Pointer<uint32_t>(row * 32 + atoraInfo.address + 12))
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
                int row = menuAtoraSel().row;
                if (row >= 0 && int16_t(*Pointer<uint16_t>(menuAtoraSel().tipList + row * 2)) >= 0)
                {
                    f6 += 25.0f;
                    f7 += 12.0f;
                    menuAtoraSel().vibeSpriteX = 96;
                }
            }
        }
        Float vibeX = menuAtoraSel().vibeX;
        menuAtoraSel().vibeX = vibeX + (f6 - vibeX) / 4.0f;
        Float vibeY = menuAtoraSel().vibeY;
        menuAtoraSel().vibeY = vibeY + (f7 - vibeY) / 4.0f;
        if (!menuAtoraSel().step)
        {
            MenuTextureReload(world().atoraPartsBlock);
            int itemId = world().atoraTipInfo->itemId;
            if (itemId >= 0)
            {
                int retCTexAtora = RetCTexAtora(itemId, frame + 0x1b8, frame + 0x1bc);
                if (retCTexAtora)
                {
                    Float f8 = 7.0f * cosf(0.08055366f * Float(world().cursorVibeCnt));
                    Float f9 = 5.0f * sinf(0.116355285f * Float(world().cursorVibeCnt));
                    int fptosi6 = fptosi(2.0f + (menuAtoraSel().vibeX + f8));
                    int fptosi7 = fptosi(menuAtoraSel().vibeY + f9 - 14.0f);
                    int chipV = drawAtoraSelectFrame->chipV;
                    intRect2->x = drawAtoraSelectFrame->chipU;
                    intRect2->y = chipV;
                    intRect2->w = 36;
                    intRect2->h = 36;
                    intRect11->x = fptosi6 + 5;
                    intRect11->y = fptosi7 + 3;
                    intRect11->w = 36;
                    intRect11->h = 36;
                    DrawMenu2DSprite2(retCTexAtora, intRect11, intRect2, 10, 10, 10, 80);
                    Float f10 = menuAtoraSel().vibeX + f8;
                    fptosi(f10);
                    Float f11 = menuAtoraSel().vibeY + f9;
                    fptosi(f11);
                    intRect13->x = 128;
                    intRect13->y = 40;
                    intRect13->w = 32;
                    intRect13->h = 32;
                    intRect12->x = fptosi(f10) + 6;
                    intRect12->y = fptosi(f11) + 3;
                    intRect12->w = 32;
                    intRect12->h = 32;
                    DrawMenu2DSprite2(world().stayTexture, intRect12, intRect13, 10, 10, 10, 80);
                    intRect14->x = fptosi6;
                    intRect14->y = fptosi7;
                    intRect14->w = 36;
                    intRect14->h = 36;
                    DrawMenu2DSprite(retCTexAtora, intRect14, intRect2, 128);
                }
            }
            int n4 = 1;
            int page3 = menuAtoraSel().page;
            if (!page3)
            {
                if (!atoraInfo)
                    n4 = 0;
                if (mode2 == 2 && menuAtoraSel().row > 0 && atoraCompOrEvent)
                    n4 = 0;
            }
            if (menuAtoraSel().step == 3 || (!page3 && !menuAtoraSel().row && menuAtoraSel().village == 5))
                n4 = 0;
            if (n4)
                DrawMenuWaku(Float(fptosi4 + 21), Float(fptosi5 - 14), n3, n3, 0, world().stayTexture, 128);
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
        Pointer<CTexture> texture(frame + 0x20);
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<GsTexaReg> gsTexaReg(frame + 0x88);
        int n = 128;
        int step2 = menuAtoraSel().step;
        if (step2 != 2)
        {
            if (step2 == 1)
                n = menuAtoraSel().frames << 3;
        }
        else
            n = 128 - (menuAtoraSel().frames << 3);
        if (n < 0)
            n = 0;
        if (n >= 129)
            n = 128;
        if (step2 != 8)
        {
            DrawAtoraSelect(n);
            if (!menuAtoraSel().step)
            {
                int fptosi2 = fptosi(menuAtoraSel().vibeX);
                int fptosi3 = fptosi(menuAtoraSel().vibeY);
                DrawMenuObjectVibe(fptosi2, fptosi3, 1, menuAtoraSel().vibeSpriteX);
            }
            if (menuAtoraSel().step && world().atoraSelectLoaded)
                menuAtoraSel().frames++;
            else
                menuAtoraSel().frames = 0;
            Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29ea68 /* "frame_image" */, -1));
            texture->group = uint16_t(texture2->group);
            texture->width = uint16_t(texture2->width);
            texture->height = uint16_t(texture2->height);
            texture->kind = uint16_t(texture2->kind);
            int i = int(AddressOf(texture2, name).address);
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
            texture->tex0 = texture2->tex0;
            texture->tex1 = texture2->tex1;
            texture->pixels = texture2->pixels;
            texture->pixels1 = texture2->pixels1;
            texture->pixels2 = texture2->pixels2;
            texture->pixels3 = texture2->pixels3;
            texture->palette = texture2->palette;
            texture->preSwizzled = texture2->preSwizzled;
            *Pointer<uint8_t>(frame + 0x48 + 4) &= -5;
            gsTexaReg->value = *mgTexa;
            *Pointer<uint8_t>(frame + 0x89) = (*Pointer<uint8_t>(frame + 0x89) & -129) | 128;
            *Pointer<uint8_t>(gsTexaReg.address) = 128;
            MGSetGsTEXA(gsTexaReg);
            int n2 = 0;
            int n3 = 0;
            int step3 = menuAtoraSel().step;
            if (step3 != 2)
            {
                if (step3 != 9)
                {
                    if (step3 != 7)
                    {
                        if (step3 == 1)
                        {
                            int frames = menuAtoraSel().frames;
                            n2 = 128 - frames * 7;
                        }
                    }
                    else
                        n3 = menuAtoraSel().frames << 1;
                }
                else
                    n3 = 128 - (menuAtoraSel().frames << 1);
            }
            else
            {
                int frames = menuAtoraSel().frames;
                n2 = frames * 5 + 64;
            }
            if (n2 < 0)
                n2 = 0;
            if (n2 >= 129)
                n2 = 128;
            if (n3 < 0)
                n3 = 0;
            if (n3 >= 129)
                n3 = 128;
            intRect->x = 320;
            intRect->y = 0;
            intRect->w = 320;
            intRect->h = 448;
            DrawMenu2DSprite2(texture, intRect, intRect, 64, 64, 64, n2);
            MGSetGsTEXA(0);
            int step4 = menuAtoraSel().step;
            if (step4 == 7 || step4 == 9)
                AllFadeForMenu(n3);
            if (menuAtoraSel().step == 10)
            {
                commonMenuMes3().anchorMode = 5;
                commonMenuMes3().alpha = 128;
                DrawMsgAtraWarning(CommonMenuMes3, 184, 150);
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
        w.atoraTipInfo->source = 0;
        w.atoraTipInfo->menuPart = -1;
        w.atoraTipInfo->fromSlot = -1;
        w.atoraTipInfo->itemId = -1;
    }

    // int AtoraBoardKey(): the Atla board's keys: the cursor, the tips, the choice.
    DC_FUNCTION(0x21ca90, "AtoraBoardKey__Fv", int, AtoraBoardKey, ())
    {
        Frame<0xa0> frame;
        Pointer<AtoraBoardKeyFrame> atoraBoardKeyFrame(frame + 0x0);
        World &w = world();
        int mode2 = menuAtoraSel().mode;
        int atraBoardMaxNum = AtraBoardMaxNum(menuAtoraSel().village);
        int row = menuAtoraSel().row;
        int part = menuAtoraSel().part;
        int n = 0;
        int n2 = 0;
        int n3 = -1;
        if (CGamePad_Down(GamePad, 4096))
        {
            n = 1;
            int row2 = menuAtoraSel().row;
            if (!row2)
            {
                int part2 = menuAtoraSel().part;
                if (part2 > 0)
                    menuAtoraSel().part = part2 - 1;
                menuAtoraSel().row = 0;
            }
            else if (row2 >= 4 && row2 < 7)
                menuAtoraSel().row = row2 - 3;
            else
            {
                int part2 = menuAtoraSel().part;
                if (part2 > 0)
                {
                    menuAtoraSel().part = part2 - 1;
                    AtoraBoardEnableMovePos(menuAtoraSel().part, frame + 0x80);
                    menuAtoraSel().row += 3;
                    int atoraBoardGoToPos = AtoraBoardGoToPos(frame + 0x80, menuAtoraSel().row - 1, 3);
                    if (atoraBoardKeyFrame->movable[atoraBoardGoToPos])
                        menuAtoraSel().row = atoraBoardGoToPos + 1;
                    else
                    {
                        menuAtoraSel().row -= 3;
                        int atoraBoardGoToPos2 = AtoraBoardGoToPos(frame + 0x80, menuAtoraSel().row - 1, 0);
                        if (atoraBoardKeyFrame->movable[atoraBoardGoToPos2])
                            menuAtoraSel().row = atoraBoardGoToPos2 + 1;
                        else
                            menuAtoraSel().row = 0;
                    }
                }
            }
        }
        else if (CGamePad_Down(GamePad, 16384))
        {
            n = 1;
            int row2 = menuAtoraSel().row;
            if (!row2)
            {
                int part2 = menuAtoraSel().part;
                if (part2 < atraBoardMaxNum - 1)
                    menuAtoraSel().part = part2 + 1;
            }
            else if (row2 >= 4 && row2 < 7)
            {
                int part2 = menuAtoraSel().part;
                if (part2 < atraBoardMaxNum - 1)
                {
                    menuAtoraSel().part = part2 + 1;
                    menuAtoraSel().row -= 3;
                    AtoraBoardEnableMovePos(menuAtoraSel().part, frame + 0x80);
                    int atoraBoardGoToPos = AtoraBoardGoToPos(frame + 0x80, menuAtoraSel().row - 1, 0);
                    if (atoraBoardKeyFrame->movable[atoraBoardGoToPos])
                        menuAtoraSel().row = atoraBoardGoToPos + 1;
                    else
                        menuAtoraSel().row = 0;
                }
            }
            else
            {
                AtoraBoardEnableMovePos(menuAtoraSel().part, frame + 0x80);
                menuAtoraSel().row += 3;
                int atoraBoardGoToPos = AtoraBoardGoToPos(frame + 0x80, menuAtoraSel().row - 1, 3);
                if (atoraBoardKeyFrame->movable[atoraBoardGoToPos])
                    menuAtoraSel().row = atoraBoardGoToPos + 1;
                else
                {
                    int part2 = menuAtoraSel().part;
                    if (part2 < atraBoardMaxNum - 1)
                    {
                        menuAtoraSel().part = part2 + 1;
                        menuAtoraSel().row -= 3;
                        AtoraBoardEnableMovePos(menuAtoraSel().part, frame + 0x80);
                        int atoraBoardGoToPos2 = AtoraBoardGoToPos(frame + 0x80, menuAtoraSel().row - 1, 0);
                        if (atoraBoardKeyFrame->movable[atoraBoardGoToPos2])
                            menuAtoraSel().row = atoraBoardGoToPos2 + 1;
                        else
                            menuAtoraSel().row = 0;
                    }
                }
            }
        }
        else if (CGamePad_Down(GamePad, 32768))
        {
            n = 1;
            menuAtoraSel().row--;
            int row2 = menuAtoraSel().row;
            if (row2 <= 0 || row2 == 3)
                menuAtoraSel().row = 0;
        }
        else if (CGamePad_Down(GamePad, 8192))
        {
            n = 1;
            int atoraInfo = SearchAtoraInfo(menuAtoraSel().part);
            AtoraBoardEnableMovePos(menuAtoraSel().part, frame + 0x80);
            int atoraCompOrEvent = 0;
            if (atoraInfo)
                atoraCompOrEvent = AtoraCompOrEvent(atoraInfo);
            int n4 = 0;
            if (atoraInfo && !atoraCompOrEvent)
            {
                int row2 = menuAtoraSel().row;
                if (atoraBoardKeyFrame->movable[row2])
                {
                    menuAtoraSel().row = row2 + 1;
                    int row3 = menuAtoraSel().row;
                    if (row3 == 4 || row3 == 7)
                        n4 = 1;
                }
                else
                    n4 = 1;
            }
            else
                n4 = 1;
            if (n4)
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
            int atoraInfo = SearchAtoraInfo(menuAtoraSel().part);
            int atoraCompOrEvent = 0;
            if (atoraInfo)
                atoraCompOrEvent = AtoraCompOrEvent(atoraInfo);
            if (atoraCompOrEvent)
                menuAtoraSel().row = 0;
        }
        if (!n)
        {
            if (CGamePad_Down(GamePad, 64))
            {
                Pointer<EditPartRecord> atoraInfo(SearchAtoraInfo(menuAtoraSel().part));
                if (atoraInfo)
                {
                    int n4 = 0;
                    if (atoraInfo->placedCount == atoraInfo->totalCount)
                        n4 = 1;
                    AtoraCompOrEvent(atoraInfo);
                    int atoraAllTipGet = AtoraAllTipGet(atoraInfo->partNo);
                    if (menuAtoraSel().mode == 1)
                    {
                        menuAtoraSel().step = 10;
                        n3 = 2;
                    }
                    else if (!menuAtoraSel().row)
                    {
                        int itemId = w.atoraTipInfo->itemId;
                        if (itemId >= 0)
                            n3 = 2;
                        else
                        {
                            if (!n4 && itemId < 0 && mode2 == 2 && w.edNowMap == menuAtoraSel().village)
                            {
                                menuAtoraSel().choicePart = uint16_t(menuAtoraSel().part);
                                ComMenuSePlay(1);
                                return 10;
                            }
                            if (atoraAllTipGet && menuAtoraSel().village == 5)
                            {
                                menuAtoraSel().step = 3;
                                menuAtoraSel().frames = 0;
                                menuAtoraSel().choicePart = uint16_t(menuAtoraSel().part);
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
                        AtoraBoardEnableMovePos(menuAtoraSel().part, frame + 0x80);
                        int n5 = menuAtoraSel().row - 1;
                        Pointer<HaveItem> atoraTipInfo = w.atoraTipInfo;
                        if (atoraTipInfo->itemId < 0)
                        {
                            if (!atoraInfo->pieces[n5].got)
                                n3 = 2;
                            else
                            {
                                int n6 = 1;
                                for (int i = n5; turn(i < 6); i++)
                                {
                                    if (n5 == atoraInfo->pieces[i].word04 && atoraInfo->pieces[i].got)
                                        n6 = 0;
                                }
                                if (n6)
                                {
                                    atoraTipInfo->itemId = atoraInfo->pieces[n5].tipId;
                                    atoraInfo->pieces[n5].got = 0;
                                    w.atoraTipInfo->fromSlot = n5;
                                    w.atoraTipInfo->source = 0;
                                    w.atoraTipInfo->menuPart = menuAtoraSel().part;
                                    n3 = 6;
                                }
                                else
                                    n3 = 2;
                            }
                        }
                        else
                        {
                            int n6 = GetEditAtraPartsData(menuAtoraSel().village, atoraInfo->partNo) + n5 * 28 + 20;
                            int n7 = 1;
                            if (w.atoraTipInfo->itemId != atoraInfo->pieces[n5].tipId)
                                n7 = 0;
                            if (atoraInfo->pieces[n5].got)
                                n7 = 0;
                            int word04 = atoraInfo->pieces[n5].word04;
                            if (word04 >= 0 && !atoraInfo->pieces[word04].got)
                                n7 = 0;
                            if (!AtraTipCanDisplay(n6))
                                n7 = 0;
                            if (n7)
                            {
                                atoraInfo->pieces[n5].got = 1;
                                if (!atoraInfo)
                                    return 0;
                                if (AtoraAllTipGet(atoraInfo->partNo))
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
            else if (CGamePad_Down(GamePad, 32))
            {
                n3 = 2;
                if (w.atoraTipInfo->itemId < 0)
                {
                    menuAtoraSel().choicePart = uint16_t(menuAtoraSel().part);
                    n2 = 100;
                }
                else
                    AtoraMenuTipCancel();
            }
        }
        if (row != menuAtoraSel().row || part != menuAtoraSel().part)
            n3 = 0;
        ComMenuSePlay(n3);
        return n2;
    }

    // int AtoraTipKey(): the Atla tips' keys.
    DC_FUNCTION(0x21d4c0, "AtoraTipKey__Fv", int, AtoraTipKey, ())
    {
        Frame<0x90> frame;
        Pointer<AtoraTipKeyFrame> atoraTipKeyFrame(frame + 0x0);
        World &w = world();
        int n = 0;
        int row = menuAtoraSel().row;
        int page = menuAtoraSel().page;
        int boardKind = menuAtoraSel().boardKind;
        if (PersonalBoardKey() == 1)
        {
            int atoraInfo = SearchAtoraInfo(menuAtoraSel().part);
            int atoraCompOrEvent = 0;
            if (atoraInfo)
                atoraCompOrEvent = AtoraCompOrEvent(atoraInfo);
            AtoraBoardEnableMovePos(menuAtoraSel().part, frame + 0x70);
            menuAtoraSel().page = 0;
            if (atoraInfo && !atoraCompOrEvent)
            {
                int boardScroll = menuAtoraSel().boardScroll;
                int n2;
                if (menuAtoraSel().row < boardScroll * 5 + 10)
                    n2 = 2;
                else
                    n2 = 5;
                int atoraBoardGoToPos = AtoraBoardGoToPos(frame + 0x70, n2, 0);
                if (atoraTipKeyFrame->movable[atoraBoardGoToPos])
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
            if (CGamePad_Down(GamePad, 64))
            {
                int n2 = menuAtoraSel().tipList + (menuAtoraSel().row << 1);
                if (w.atoraTipInfo->itemId == int16_t(*Pointer<uint16_t>(n2)))
                    ComMenuSePlay(2);
                else
                {
                    ComMenuSePlay(1);
                    int n3 = int16_t(*Pointer<uint16_t>(n2));
                    *Pointer<uint16_t>(n2) = uint16_t(w.atoraTipInfo->itemId);
                    w.atoraTipInfo->itemId = n3;
                    w.atoraTipInfo->fromSlot = menuAtoraSel().row;
                    w.atoraTipInfo->source = 1;
                    w.atoraTipInfo->menuPart = -1;
                }
                return 0;
            }
            if (CGamePad_Down(GamePad, 32))
            {
                ComMenuSePlay(2);
                if (w.atoraTipInfo->itemId < 0)
                    n = 100;
                else
                    AtoraMenuTipCancel();
            }
            else if (CGamePad_Down(GamePad, 128))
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
        Pointer<HaveItem> atoraTipInfo = w.atoraTipInfo;
        int source = atoraTipInfo->source;
        if (source)
        {
            if (source != 1)
                return;
            int n = menuAtoraSel().tipList + (atoraTipInfo->fromSlot << 1);
            int n2 = int16_t(*Pointer<uint16_t>(n));
            *Pointer<uint16_t>(n) = uint16_t(atoraTipInfo->itemId);
            w.atoraTipInfo->itemId = n2;
            return;
        }
        int atoraInfo = SearchAtoraInfo(atoraTipInfo->menuPart);
        Pointer<HaveItem> atoraTipInfo2 = w.atoraTipInfo;
        int n = atoraInfo + (atoraTipInfo2->fromSlot << 5);
        if (*Pointer<uint32_t>(n + 36) == atoraTipInfo2->itemId && !*Pointer<uint32_t>(n + 44))
            *Pointer<uint32_t>(n + 44) = 1;
        Pointer<HaveItem> atoraTipInfo3 = w.atoraTipInfo;
        menuAtoraSel().part = atoraTipInfo3->menuPart;
        atoraTipInfo3->itemId = -1;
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
        return menuAtoraSel().eventFlag;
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
        Pointer<CTexture> texture(frame + 0x40);
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<IntRect> intRect2(frame + 0xa0);
        Pointer<IntRect> intRect3(frame + 0xb0);
        Pointer<IntRect> intRect4(frame + 0xc0);
        Pointer<IntRect> intRect5(frame + 0xd0);
        Pointer<IntRect> intRect6(frame + 0xe0);
        Pointer<IntRect> intRect7(frame + 0xf0);
        Pointer<IntRect> intRect8(frame + 0x100);
        Pointer<IntRect> intRect9(frame + 0x110);
        Pointer<IntRect> intRect10(frame + 0x120);
        Pointer<IntRect> intRect11(frame + 0x130);
        Pointer<IntRect> intRect12(frame + 0x140);
        Pointer<GsTexaReg> gsTexaReg(frame + 0x150);
        Pointer<SpriteRgba> spriteRgba(frame + 0x158);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x15c);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, 0x29ea68 /* "frame_image" */, -1));
        texture->group = uint16_t(texture2->group);
        texture->width = uint16_t(texture2->width);
        texture->height = uint16_t(texture2->height);
        texture->kind = uint16_t(texture2->kind);
        int i = int(AddressOf(texture2, name).address);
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
        texture->tex0 = texture2->tex0;
        texture->tex1 = texture2->tex1;
        texture->pixels = texture2->pixels;
        texture->pixels1 = texture2->pixels1;
        texture->pixels2 = texture2->pixels2;
        texture->pixels3 = texture2->pixels3;
        texture->palette = texture2->palette;
        texture->preSwizzled = texture2->preSwizzled;
        if (!texture.address)
            return;
        *Pointer<uint8_t>(frame + 0x68 + 4) &= -5;
        gsTexaReg->value = *mgTexa;
        *Pointer<uint8_t>(frame + 0x151) = (*Pointer<uint8_t>(frame + 0x151) & -129) | 128;
        *Pointer<uint8_t>(gsTexaReg.address) = 128;
        MGSetGsTEXA(gsTexaReg);
        spriteRgba2->blue = 64;
        spriteRgba2->green = 64;
        spriteRgba2->red = 64;
        spriteRgba->blue = 64;
        spriteRgba->green = 64;
        spriteRgba->red = 64;
        spriteRgba2->alpha = 128;
        spriteRgba->alpha = 128;
        intRect2->x = 0;
        intRect2->y = 0;
        intRect2->w = 320;
        intRect2->h = 1;
        intRect->x = 0;
        intRect->y = 0;
        intRect->w = 320;
        intRect->h = 1;
        set2DSprite7(0, texture, intRect, intRect2, spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        intRect4->x = 0;
        intRect4->y = 0;
        intRect4->w = 320;
        intRect4->h = 61;
        intRect3->x = 0;
        intRect3->y = 1;
        intRect3->w = 320;
        intRect3->h = 60;
        set2DSprite7(0, texture, intRect3, intRect4, spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        spriteRgba->alpha = 128;
        spriteRgba2->alpha = 0;
        intRect6->x = 0;
        intRect6->y = 60;
        intRect6->w = 320;
        intRect6->h = 60;
        intRect5->x = 0;
        intRect5->y = 61;
        intRect5->w = 320;
        intRect5->h = 59;
        set2DSprite7(0, texture, intRect5, intRect6, spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        spriteRgba->alpha = 0;
        spriteRgba2->alpha = 128;
        intRect8->x = 0;
        intRect8->y = 276;
        intRect8->w = 320;
        intRect8->h = 90;
        intRect7->x = 0;
        intRect7->y = 277;
        intRect7->w = 320;
        intRect7->h = 89;
        set2DSprite7(0, texture, intRect7, intRect8, spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        spriteRgba2->alpha = 128;
        spriteRgba->alpha = 128;
        intRect10->x = 0;
        intRect10->y = 366;
        intRect10->w = 320;
        intRect10->h = 1;
        intRect9->x = 0;
        intRect9->y = 366;
        intRect9->w = 320;
        intRect9->h = 1;
        set2DSprite7(0, texture, intRect9, intRect10, spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        intRect12->x = 0;
        intRect12->y = 366;
        intRect12->w = 320;
        intRect12->h = 82;
        intRect11->x = 0;
        intRect11->y = 367;
        intRect11->w = 320;
        intRect11->h = 81;
        set2DSprite7(0, texture, intRect11, intRect12, spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        MGSetGsTEXA(0);
    }
}
