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
    DC_FUNCTION(0x21a130, "InitMenuAtora1__FiiPiP1", void, InitMenuAtora1, (int mode, int town, Pointer<int> blocks, int buffer2))
    {
        Frame<0x50> frame;
        Pointer<uint32_t> values(frame + 0x0);
        World &w = world();
        menuAtoraSel().mode = mode;
        InitPersonalBoardMode(CSaveData_GetDngStatus(w.saveDataPtr), AddressOf(g_MenuAtoraSel, gap014[0]), 2, town + 3);
        menuAtoraSel().savedMesBuff = commonMenuMes2().textBuf;
        w.atoraVillageBlock = *blocks;
        w.atoraPartsBlock = blocks[1];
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
        atoraNameMes().glyphBuf = MesWinTexBuff_12.as<char>();
        memset(atoraNameMes().glyphBuf, 0, 256);
        atoraNameMes().maxRows = 4;
        int n = int16_t(*Pointer<uint16_t>(0x2a2144));
        int n2 = *Pointer<uint8_t>(0x2a2146);
        values[18] = *Pointer<uint32_t>(0x2a2140);
        *Pointer<uint16_t>(frame + 0x48 + 4) = n;
        *Pointer<uint8_t>(frame + 0x48 + 6) = n2;
        Pointer<char> text(GetMenuLangFlag() + values.address);
        atoraNameMes().cellW = int8_t(text[72]);
        atoraNameMes().glyphWidthMode = 2;
        for (int number = 0; turn(number < 10); number++)
        {
            AtoraNameMes->textVars[number] = 999;
            AtoraNameMes->numbers[number] = -1;
        }
        atoraNameMes().mesId = -1;
        atoraNameMes().shiftPunct = 1;
        w.atoraTipInfo = AddressOf(g_MenuAtoraSel, gap044[0]).as<HaveItem>();
        menuAtoraSel().choicePart = 0;
        menuAtoraSel().row = 0;
        menuAtoraSel().step = 1;
        menuAtoraSel().frames = 0;
        SetMenuAtraEventFlag(0);
        Pointer<CMenuCursor> menuCursor = CSaveData_GetMenuCursor(w.saveDataPtr);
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
        Pointer<char> path(frame + 0x40);
        World &w = world();
        menuAtoraSel().village = village;
        int village2 = menuAtoraSel().village;
        if (!w.atoraSelectLoaded)
        {
            GetPathReadDifferntLang(path);
            strcat(path, 0x29ea00 /* "a%d.pak" */);
            sprintf(path, path, village2 + 1);
            if (ReadBGSync())
                BreakReadBG();
            StartReadBG();
            LoadFileBG(path, w.atoraSelectBuffer, 0);
            menuAtoraSel().half1A8 = 0;
            int mode = menuAtoraSel().mode;
            if ((mode == 2 || mode == 1) && menuAtoraSel().village == w.mapNo)
                w.edPartsInfo = g_EditPartsInfo;
            else
            {
                w.edPartsInfo = BtEditPartsInfo;
                CEditPartsInfo_Load(w.edPartsInfo, menuAtoraSel().village, w.saveDataPtr, 1);
            }
        }
        menuAtoraSel().tipList = Pointer<uint16_t>(CSaveData_GetElemData(w.saveDataPtr, village2));
        int nextPartsNum = CEditPartsInfo_GetNextPartsNum(w.edPartsInfo, -1);
        AtoraTipInfoInit();
        int part = AtraBoardMaxNum(menuAtoraSel().village) - 1;
        if (part < menuAtoraSel().part)
            menuAtoraSel().part = part;
        Pointer<int> atoraInfo(SearchAtoraInfo(menuAtoraSel().part));
        if (!menuAtoraSel().page)
        {
            if (!atoraInfo)
                menuAtoraSel().row = 0;
            else
            {
                int row = menuAtoraSel().row;
                if (row > 0 && atoraInfo[row * 8 + 1] < 0)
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
            int n = (menuAtoraSel().row >> 2) - menuAtoraSel().boardScroll;
            if (n < 0)
                n = 0;
            if (n >= 4)
                n = 3;
            int n2 = n * 5;
            menuAtoraSel().vibeY = Float(n2 * 10 + 118);
        }
        if (nextPartsNum <= 0)
            return;
        // The three parts after the chosen one: their message numbers and the y of the first.
        int atla = menuAtoraSel().part - 1;
        int y = fptosi(Float(menuAtoraSel().listY + 80) + 130.0f * Float(atla));
        int i = 0;
        for (;;)
        {
            if (i >= 3)
            {
                atoraNameMes().mesId = -1;
                ClsMes_MakeMesWin(AtoraNameMes, 210);
                return;
            }
            loopTurned();
            Pointer<int> atoraInfo2(SearchAtoraInfo(atla));
            if (!atoraInfo2)
                AtoraNameMes->textVars[i] = 999;
            else
            {
                int village3 = menuAtoraSel().village;
                int n = village3 * 5;
                AtoraNameMes->textVars[i] = *atoraInfo2 + (n * 40 + 1000);
                atoraNameMes().lines[0].x = 134;
                atoraNameMes().lines[0].y = y;
                y = fptosi(Float(y) + 130.0f);
            }
            atla++;
            i++;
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
        Pointer<int> record(frame + 0x4c);
        World &w = world();
        // The tips' part (atoraTipInfo's + 0x10, a half).
        int atoraTipKey = 0;
        if (!ReadBGSync() && !w.atoraSelectLoaded)
            w.atoraSelectLoaded = AtoraTextureEnter();
        int step = menuAtoraSel().step;
        if (uint32_t(step) < 11)
        {
            jumpTable();
            switch (step)
            {
            case 1:
                // 1: after 16 frames with the textures in, Atla's window.
                if (menuAtoraSel().frames < 16 || !w.atoraSelectLoaded)
                    break;
                menuAtoraSel().step = 0;
                MenuAtoraAfterFadeIn();
                break;
            case 2:
                // 2: after 19 frames, the exit.
                if (menuAtoraSel().frames < 19)
                    break;
                ExitAtoraSelect();
                menuAtoraSel().step = 0;
                break;
            case 3:
            {
                // 3: the fifth village's part: Atla's event; else in mode 2 the part to build.
                if (menuAtoraSel().village == 5)
                {
                    SetMenuAtraEventFlag(1);
                    menuAtoraSel().step = 7;
                    GetPrevEastKingSndVol();
                    SndBgmFadeOut(45, 0);
                    break;
                }
                if (menuAtoraSel().mode != 2)
                    break;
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
                    break;
                menuAtoraSel().step = 0;
                break;
            case 5:
                break;
            case 7:
            {
                // 7: the music faded (stopped at 50), after 71 frames the parts saved and Atla's event started.
                if (menuAtoraSel().frames < 50)
                    SndStep();
                if (menuAtoraSel().frames == 50)
                    SndBgmStop();
                if (menuAtoraSel().frames < 71)
                    break;
                CEditPartsInfo_Save(w.edPartsInfo, menuAtoraSel().village, w.saveDataPtr);
                menuAtoraSel().step = 8;
                *record = *Pointer<uint32_t>(0x2a214c);
                *record = w.atoraPartsBlock;
                Pointer<int> atoraInfo(SearchAtoraInfo(menuAtoraSel().part));
                int which = *atoraInfo;
                menuAtoraSel().eventPart = uint16_t(menuAtoraSel().part);
                menuAtoraSel().choicePart = uint16_t(menuAtoraSel().part);
                InitEastKingEvent(which, record, w.atoraSelectBuffer);
                break;
            }
            case 8:
                // 8: Atla's event; done (1): the page anew.
                if (EastKingEventKey() != 1)
                    break;
                menuAtoraSel().step = 9;
                w.atoraSelectLoaded = 0;
                InitMenuAtoraSelect(menuAtoraSel().village);
                SetMenuAtraEventFlag(0);
                menuAtoraSel().frames = 0;
                break;
            case 9:
                // 9: the music on for 65 frames.
                SndStep();
                if (menuAtoraSel().frames < 65)
                    break;
                menuAtoraSel().step = 0;
                break;
            default:
                if (!CGamePad_Down(GamePad, 96))
                    break;
                menuAtoraSel().step = 0;
                break;
            case 6:
                if (menuAtoraSel().frames >= 25 && w.atoraSelectLoaded)
                    menuAtoraSel().step = 0;
                [[fallthrough]];
            case 0:
            {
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
                switch (atoraTipKey)
                {
                case 10:
                {
                    // 10: a part to build: the editor's mode 0 with it.
                    Pointer<int> atoraInfo(SearchAtoraInfo(menuAtoraSel().part));
                    w.editMenuStatus.mode = 0;
                    w.editMenuStatus.part = *atoraInfo;
                    menuAtoraSel().choicePart = uint16_t(menuAtoraSel().part);
                    ExitAtoraSelect();
                    ComMenuSePlay(1);
                    break;
                }
                case 20:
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
                    break;
                case 100:
                    // 100: the exit, the parts saved.
                    menuAtoraSel().step = 2;
                    menuAtoraSel().frames = 0;
                    CEditPartsInfo_Save(w.edPartsInfo, menuAtoraSel().village, w.saveDataPtr);
                    ExitAtoraSelect();
                    break;
                }
                break;
            }
            }
        }
        // Atla's window: the board's part message (1000 +, -0x314: 212), the tip's (1000 + 200 x village +), none
        // until the textures are in or while the fade in waits.
        int mesId = 0;
        int page = menuAtoraSel().page;
        if (page != 1)
        {
            if (!page)
            {
                int atoraMsgNoGet = AtoraMsgNoGet(menuAtoraSel().village, menuAtoraSel().part, menuAtoraSel().row);
                mesId = atoraMsgNoGet + 1000;
                if (atoraMsgNoGet < 0)
                    mesId = 0;
                if (atoraMsgNoGet == -788)
                    mesId = 212;
            }
        }
        else
        {
            int itemId = int16_t(menuAtoraSel().tipList[menuAtoraSel().row]);
            int village = menuAtoraSel().village;
            int n = village * 5;
            int n2 = n * 40 + 1000;
            // The element's part, or (none) the tip's shown part.
            if (itemId < 0)
            {
                itemId = w.atoraTipInfo->itemId;
                if (itemId >= 0)
                    mesId = n2 + AtoraTipOnlyMsgNoGet(village, itemId);
            }
            else
                mesId = n2 + AtoraTipOnlyMsgNoGet(village, itemId);
            if (mesId < 0)
                mesId = 0;
        }
        if (!w.atoraSelectLoaded || menuAtoraSel().step == 1)
            mesId = 0;
        if (commonMenuMes2().mesId != mesId)
            ClsMes_MakeMesWin(CommonMenuMes2, mesId);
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
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0x1b0);
        AtoraTexInfoGet();
        int alpha = 128;
        int step = menuAtoraSel().step;
        if (step != 6)
        {
            if (step == 2 || step == 1)
                alpha = page;
        }
        else
        {
            int frames = menuAtoraSel().frames;
            alpha = frames * 5;
        }
        if (alpha >= 129)
            alpha = 128;
        uint32_t mode = menuAtoraSel().mode;
        menuAtoraSel().plateAlpha = alpha;
        Pointer<EditPartRecord> atoraInfo(SearchAtoraInfo(menuAtoraSel().part));
        uint32_t atoraCompOrEvent = 0;
        int atoraAllTipGet = 0;
        if (atoraInfo)
        {
            atoraCompOrEvent = AtoraCompOrEvent(atoraInfo);
            atoraAllTipGet = AtoraAllTipGet(atoraInfo->partNo);
        }
        MenuTextureReload(world().atoraPartsBlock);
        Float part = 146.0f - 130.0f * Float(menuAtoraSel().part);
        Float listY = (part - Float(menuAtoraSel().listY)) / 2.0f;
        int n = fptosi(listY);
        int i = n & 1;
        if (n < 0 && i)
            i -= 2;
        menuAtoraSel().listY = fptosi(Float(menuAtoraSel().listY) + (listY / 2.0f + Float(i)));
        int flag = 1;
        if (Float(abs(fptosi(Float(menuAtoraSel().listY) - part))) > 4.0f)
        {
            flag = 0;
            atoraCompOrEvent = 0;
            atoraAllTipGet = 0;
        }
        if (menuAtoraSel().page || mode != 2)
            flag = 0;
        int village = menuAtoraSel().village;
        if (world().edNowMap != village)
            flag = 0;
        if (!atoraInfo)
            flag = 0;
        else if (atoraInfo->placedCount == atoraInfo->totalCount)
            flag = 0;
        int atraBoardMaxNum = AtraBoardMaxNum(village);
        int nextParts = CEditPartsInfo_GetNextParts(world().edPartsInfo, -1);
        Float y = Float(menuAtoraSel().listY);
        if (world().atoraSelectLoaded)
        {
            world().atoraTalkFrame++;
            while (turn(nextParts >= 0))
            {
                DrawAtora(56, fptosi(y), nextParts, alpha);
                nextParts = CEditPartsInfo_GetNextParts(world().edPartsInfo, nextParts);
                y += 130.0f;
                atraBoardMaxNum--;
            }
            while (turn(atraBoardMaxNum > 0))
            {
                DrawAtoraNothing(56, fptosi(y), alpha);
                y += 130.0f;
                atraBoardMaxNum--;
            }
            if (world().atoraTalkFrame >= (GlobalDataBuffer + (GlobalDataBuffer + (GlobalDataBuffer + 0x188501).address).address).address)
                world().atoraTalkFrame = 0;
            if (flag || (menuAtoraSel().village == 5 && atoraAllTipGet))
            {
                Float y2 = 208.0f + 8.0f * sinf(3.1415927f * (Float(world().cursorVibeCnt % 89) - 45.0f) / 45.0f);
                *intRect = {0, 0, 80, 32};
                if (menuAtoraSel().village == 5 && atoraAllTipGet)
                    intRect->x += 80;
                int h = intRect->h;
                int w = intRect->w;
                DrawMenu2DSprite2(world().atoraCompleteTexture, Rect(131, fptosi(1.0f + y2), w, h), intRect, 6, 6, 6, (alpha * 80) >> 7);
                int h2 = intRect->h;
                int w2 = intRect->w;
                DrawMenu2DSprite(world().atoraCompleteTexture, Rect(128, fptosi(y2), w2, h2), intRect, alpha);
            }
            if (menuAtoraSel().step == 4)
            {
                gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
                gsAlphaFields->blend &= -4;
                gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
                gsAlphaFields->blend &= -49;
                gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
                MGSetGsALPHA(gsAlphaFields);
                int frames = fptosi(128.0f - 3.0f * Float(menuAtoraSel().frames));
                if (frames < 5)
                {
                    frames = 0;
                    menuAtoraSel().step = 0;
                }
                DrawMenu2DSprite(world().atoraPlateTexture, Rect(52, 139, 268, 130), Rect(140, 448, 116, 64), frames);
                MGSetGsALPHA(0);
            }
            AtoraBoardFadeEffect();
        }
        int personalRetMax = PersonalRetMax(menuAtoraSel().boardKind);
        int boardScroll = menuAtoraSel().boardScroll;
        Float boardListY = menuAtoraSel().boardListY;
        Float boardListY2 = boardListY + (Float(127 - boardScroll * 40) - boardListY) / 4.0f;
        menuAtoraSel().boardListY = boardListY2;
        int bagScrollY = fptosi(boardListY2);
        MenuTextureReload(world().perBrdTexture->group);
        DrawPerBoardDraw(0, personalRetMax, 360, bagScrollY, 129, 289, world().perBrdTexture, 128);
        if (world().atoraSelectLoaded)
        {
            MenuTextureReload(world().atoraPartsBlock);
            CommonIconDraw(menuAtoraSel().boardKind, personalRetMax, 360, bagScrollY + 1, 129, 289, alpha);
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
            int y2 = fptosi(66.0f + 4.0f * sinf(3.1415927f * Float(world().cursorVibeCnt % 79 - 40) / 40.0f));
            DrawMenu2DSprite(world().perBrdTexture, Rect(326, y2, 26, 24), Rect(98, 20, 26, 24), 128);
            DrawMenu2DSprite(world().perBrdTexture, Rect(524, y2, 26, 24), Rect(124, 20, 26, 24), 128);
        }
        Pointer<CTexture> perBrdTexture2 = world().perBrdTexture;
        if (perBrdTexture2)
            MenuTextureReload(perBrdTexture2->group);
        int page2 = menuAtoraSel().page;
        Float f = 0;
        Float f2 = 0;
        int n2 = 0;
        int n3 = 0;
        int h = 0;
        if (page2 != 1)
        {
            if (!page2)
            {
                if (!atoraInfo)
                {
                    f = 76.0f;
                    f2 = 176.0f;
                }
                else
                {
                    int row = menuAtoraSel().row;
                    if (!row)
                    {
                        f = 56.0f;
                        f2 = 176.0f;
                        n2 = fptosi(58.0f);
                        n3 = fptosi(161.0f);
                        h = 86;
                    }
                    else
                    {
                        h = 36;
                        int n4 = (row + 2) % 3;
                        f = Float(n4 * 44 + 146);
                        if (row > 0 && row < 4)
                            f2 = 167.0f;
                        else
                            f2 = 210.0f;
                        n2 = fptosi(3.0f + f);
                        n3 = fptosi(f2 - 5.0f);
                    }
                }
            }
        }
        else
        {
            int row = menuAtoraSel().row;
            int n4 = row % 5;
            f = Float(n4 * 40 + 334);
            int boardScroll2 = row / 5 - menuAtoraSel().boardScroll;
            if (boardScroll2 < 0)
                boardScroll2 = 0;
            if (boardScroll2 >= 4)
                boardScroll2 = 3;
            f2 = Float(boardScroll2 * 40 + 138);
            n2 = fptosi(f);
            n3 = fptosi(f2);
            h = 36;
        }
        menuAtoraSel().vibeSpriteX = 64;
        if (world().atoraTipInfo->itemId >= 0)
        {
            menuAtoraSel().vibeSpriteX = 128;
            f += 25.0f;
            f2 += 12.0f;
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
                        f += 27.0f;
                        f2 += 12.0f;
                        menuAtoraSel().vibeSpriteX = 96;
                    }
                    else
                        menuAtoraSel().vibeSpriteX = 64;
                }
            }
            else
            {
                int row = menuAtoraSel().row;
                if (row >= 0 && int16_t(menuAtoraSel().tipList[row]) >= 0)
                {
                    f += 25.0f;
                    f2 += 12.0f;
                    menuAtoraSel().vibeSpriteX = 96;
                }
            }
        }
        Float vibeX = menuAtoraSel().vibeX;
        menuAtoraSel().vibeX = vibeX + (f - vibeX) / 4.0f;
        Float vibeY = menuAtoraSel().vibeY;
        menuAtoraSel().vibeY = vibeY + (f2 - vibeY) / 4.0f;
        if (!menuAtoraSel().step)
        {
            MenuTextureReload(world().atoraPartsBlock);
            int itemId = world().atoraTipInfo->itemId;
            if (itemId >= 0)
            {
                Pointer<CTexture> retCTexAtora = RetCTexAtora(itemId, AddressOf(drawAtoraSelectFrame, chipU), AddressOf(drawAtoraSelectFrame, chipV));
                if (retCTexAtora)
                {
                    Float f3 = 7.0f * cosf(0.08055366f * Float(world().cursorVibeCnt));
                    Float f4 = 5.0f * sinf(0.116355285f * Float(world().cursorVibeCnt));
                    int x = fptosi(2.0f + (menuAtoraSel().vibeX + f3));
                    int y2 = fptosi(menuAtoraSel().vibeY + f4 - 14.0f);
                    int chipV = drawAtoraSelectFrame->chipV;
                    *intRect2 = {drawAtoraSelectFrame->chipU, chipV, 36, 36};
                    DrawMenu2DSprite2(retCTexAtora, Rect(x + 5, y2 + 3, 36, 36), intRect2, 10, 10, 10, 80);
                    Float vibeX2 = menuAtoraSel().vibeX + f3;
                    fptosi(vibeX2);
                    Float vibeY2 = menuAtoraSel().vibeY + f4;
                    fptosi(vibeY2);
                    DrawMenu2DSprite2(world().stayTexture, Rect(fptosi(vibeX2) + 6, fptosi(vibeY2) + 3, 32, 32), Rect(128, 40, 32, 32), 10, 10, 10, 80);
                    DrawMenu2DSprite(retCTexAtora, Rect(x, y2, 36, 36), intRect2, 128);
                }
            }
            int flag2 = 1;
            int page3 = menuAtoraSel().page;
            if (!page3)
            {
                if (!atoraInfo)
                    flag2 = 0;
                if (mode == 2 && menuAtoraSel().row > 0 && atoraCompOrEvent)
                    flag2 = 0;
            }
            if (menuAtoraSel().step == 3 || (!page3 && !menuAtoraSel().row && menuAtoraSel().village == 5))
                flag2 = 0;
            if (flag2)
                DrawMenuWaku(Float(n2 + 21), Float(n3 - 14), h, h, 0, world().stayTexture, 128);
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
        Pointer<CTexture> texture2(frame + 0x20);
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<GsTexaReg> gsTexaReg(frame + 0x88);
        int page = 128;
        int step = menuAtoraSel().step;
        if (step != 2)
        {
            if (step == 1)
                page = menuAtoraSel().frames << 3;
        }
        else
            page = 128 - (menuAtoraSel().frames << 3);
        if (page < 0)
            page = 0;
        if (page >= 129)
            page = 128;
        if (step != 8)
        {
            DrawAtoraSelect(page);
            if (!menuAtoraSel().step)
            {
                int x = fptosi(menuAtoraSel().vibeX);
                int vibeY = fptosi(menuAtoraSel().vibeY);
                DrawMenuObjectVibe(x, vibeY, 1, menuAtoraSel().vibeSpriteX);
            }
            if (menuAtoraSel().step && world().atoraSelectLoaded)
                menuAtoraSel().frames++;
            else
                menuAtoraSel().frames = 0;
            Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29ea68 /* "frame_image" */, -1);
            texture2->group = uint16_t(texture->group);
            texture2->width = uint16_t(texture->width);
            texture2->height = uint16_t(texture->height);
            texture2->kind = uint16_t(texture->kind);
            copyBlock(AddressOf(texture2, name), AddressOf(texture, name), 32, 8);
            texture2->tex0 = texture->tex0;
            texture2->tex1 = texture->tex1;
            texture2->pixels = texture->pixels;
            texture2->pixels1 = texture->pixels1;
            texture2->pixels2 = texture->pixels2;
            texture2->pixels3 = texture->pixels3;
            texture2->palette = texture->palette;
            texture2->preSwizzled = texture->preSwizzled;
            *Pointer<uint8_t>(frame + 0x48 + 4) &= -5;
            gsTexaReg->value = *mgTexa;
            *Pointer<uint8_t>(frame + 0x89) = (*Pointer<uint8_t>(frame + 0x89) & -129) | 128;
            *gsTexaReg.as<uint8_t>() = 128;
            MGSetGsTEXA(gsTexaReg);
            int n = 0;
            int frames = 0;
            switch (int(menuAtoraSel().step))
            {
            case 1:
            {
                int frames2 = menuAtoraSel().frames;
                n = 128 - frames2 * 7;
                break;
            }
            case 2:
            {
                int frames2 = menuAtoraSel().frames;
                n = frames2 * 5 + 64;
                break;
            }
            case 7:
                frames = menuAtoraSel().frames << 1;
                break;
            case 9:
                frames = 128 - (menuAtoraSel().frames << 1);
                break;
            }
            if (n < 0)
                n = 0;
            if (n >= 129)
                n = 128;
            if (frames < 0)
                frames = 0;
            if (frames >= 129)
                frames = 128;
            *intRect = {320, 0, 320, 448};
            DrawMenu2DSprite2(texture2, intRect, intRect, 64, 64, 64, n);
            MGSetGsTEXA(0);
            int step2 = menuAtoraSel().step;
            if (step2 == 7 || step2 == 9)
                AllFadeForMenu(frames);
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
        int mode = menuAtoraSel().mode;
        int atraBoardMaxNum = AtraBoardMaxNum(menuAtoraSel().village);
        int row = menuAtoraSel().row;
        int part = menuAtoraSel().part;
        int flag = 0;
        int n = 0;
        int se = -1;
        if (CGamePad_Down(GamePad, 4096))
        {
            flag = 1;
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
                    AtoraBoardEnableMovePos(menuAtoraSel().part, AddressOf(atoraBoardKeyFrame, movable[0]));
                    menuAtoraSel().row += 3;
                    int atoraBoardGoToPos = AtoraBoardGoToPos(AddressOf(atoraBoardKeyFrame, movable[0]), menuAtoraSel().row - 1, 3);
                    if (atoraBoardKeyFrame->movable[atoraBoardGoToPos])
                        menuAtoraSel().row = atoraBoardGoToPos + 1;
                    else
                    {
                        menuAtoraSel().row -= 3;
                        int atoraBoardGoToPos2 = AtoraBoardGoToPos(AddressOf(atoraBoardKeyFrame, movable[0]), menuAtoraSel().row - 1, 0);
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
            flag = 1;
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
                    AtoraBoardEnableMovePos(menuAtoraSel().part, AddressOf(atoraBoardKeyFrame, movable[0]));
                    int atoraBoardGoToPos = AtoraBoardGoToPos(AddressOf(atoraBoardKeyFrame, movable[0]), menuAtoraSel().row - 1, 0);
                    if (atoraBoardKeyFrame->movable[atoraBoardGoToPos])
                        menuAtoraSel().row = atoraBoardGoToPos + 1;
                    else
                        menuAtoraSel().row = 0;
                }
            }
            else
            {
                AtoraBoardEnableMovePos(menuAtoraSel().part, AddressOf(atoraBoardKeyFrame, movable[0]));
                menuAtoraSel().row += 3;
                int atoraBoardGoToPos = AtoraBoardGoToPos(AddressOf(atoraBoardKeyFrame, movable[0]), menuAtoraSel().row - 1, 3);
                if (atoraBoardKeyFrame->movable[atoraBoardGoToPos])
                    menuAtoraSel().row = atoraBoardGoToPos + 1;
                else
                {
                    int part2 = menuAtoraSel().part;
                    if (part2 < atraBoardMaxNum - 1)
                    {
                        menuAtoraSel().part = part2 + 1;
                        menuAtoraSel().row -= 3;
                        AtoraBoardEnableMovePos(menuAtoraSel().part, AddressOf(atoraBoardKeyFrame, movable[0]));
                        int atoraBoardGoToPos2 = AtoraBoardGoToPos(AddressOf(atoraBoardKeyFrame, movable[0]), menuAtoraSel().row - 1, 0);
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
            flag = 1;
            menuAtoraSel().row--;
            int row2 = menuAtoraSel().row;
            if (row2 <= 0 || row2 == 3)
                menuAtoraSel().row = 0;
        }
        else if (CGamePad_Down(GamePad, 8192))
        {
            flag = 1;
            Pointer<EditPartsInfo> atoraInfo(SearchAtoraInfo(menuAtoraSel().part));
            AtoraBoardEnableMovePos(menuAtoraSel().part, AddressOf(atoraBoardKeyFrame, movable[0]));
            int atoraCompOrEvent = 0;
            if (atoraInfo)
                atoraCompOrEvent = AtoraCompOrEvent(atoraInfo);
            int flag2 = 0;
            if (atoraInfo && !atoraCompOrEvent)
            {
                int row2 = menuAtoraSel().row;
                if (atoraBoardKeyFrame->movable[row2])
                {
                    menuAtoraSel().row = row2 + 1;
                    int row3 = menuAtoraSel().row;
                    if (row3 == 4 || row3 == 7)
                        flag2 = 1;
                }
                else
                    flag2 = 1;
            }
            else
                flag2 = 1;
            if (flag2)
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
            Pointer<EditPartsInfo> atoraInfo(SearchAtoraInfo(menuAtoraSel().part));
            int atoraCompOrEvent = 0;
            if (atoraInfo)
                atoraCompOrEvent = AtoraCompOrEvent(atoraInfo);
            if (atoraCompOrEvent)
                menuAtoraSel().row = 0;
        }
        if (!flag)
        {
            if (CGamePad_Down(GamePad, 64))
            {
                Pointer<EditPartPiece> atoraInfo(SearchAtoraInfo(menuAtoraSel().part));
                if (atoraInfo)
                {
                    int flag2 = 0;
                    if (atoraInfo.as<EditPartRecord>()->placedCount == atoraInfo.as<EditPartRecord>()->totalCount)
                        flag2 = 1;
                    AtoraCompOrEvent(atoraInfo);
                    int atoraAllTipGet = AtoraAllTipGet(atoraInfo.as<EditPartRecord>()->partNo);
                    if (menuAtoraSel().mode == 1)
                    {
                        menuAtoraSel().step = 10;
                        se = 2;
                    }
                    else if (!menuAtoraSel().row)
                    {
                        int itemId = w.atoraTipInfo->itemId;
                        if (itemId >= 0)
                            se = 2;
                        else
                        {
                            if (!flag2 && itemId < 0 && mode == 2 && w.edNowMap == menuAtoraSel().village)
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
                                se = 2;
                        }
                    }
                    else
                    {
                        if (atoraAllTipGet)
                        {
                            ComMenuSePlay(2);
                            return 0;
                        }
                        AtoraBoardEnableMovePos(menuAtoraSel().part, AddressOf(atoraBoardKeyFrame, movable[0]));
                        int fromSlot = menuAtoraSel().row - 1;
                        Pointer<HaveItem> atoraTipInfo = w.atoraTipInfo;
                        if (atoraTipInfo->itemId < 0)
                        {
                            if (!Member(EditPartPiece, got, int(AddressOf(atoraInfo + fromSlot + 1, names[0]).address)))
                                se = 2;
                            else
                            {
                                int flag3 = 1;
                                for (int i = fromSlot; turn(i < 6); i++)
                                {
                                    if (fromSlot == Member(EditPartPiece, word04, int(AddressOf(atoraInfo + i + 1, got).address)) && Member(EditPartPiece, got, int(AddressOf(atoraInfo + i + 1, names[0]).address)))
                                        flag3 = 0;
                                }
                                if (flag3)
                                {
                                    atoraTipInfo->itemId = AddressOf(atoraInfo + fromSlot + 1, word04).as<EditPartPiece>()->tipId;
                                    Member(EditPartPiece, got, int(AddressOf(atoraInfo + fromSlot + 1, names[0]).address)) = 0;
                                    w.atoraTipInfo->fromSlot = fromSlot;
                                    w.atoraTipInfo->source = 0;
                                    w.atoraTipInfo->menuPart = menuAtoraSel().part;
                                    se = 6;
                                }
                                else
                                    se = 2;
                            }
                        }
                        else
                        {
                            int n2 = GetEditAtraPartsData(menuAtoraSel().village, atoraInfo.as<EditPartRecord>()->partNo) + fromSlot * 28 + 20;
                            int flag3 = 1;
                            if (w.atoraTipInfo->itemId != AddressOf(atoraInfo + fromSlot + 1, word04).as<EditPartPiece>()->tipId)
                                flag3 = 0;
                            if (Member(EditPartPiece, got, int(AddressOf(atoraInfo + fromSlot + 1, names[0]).address)))
                                flag3 = 0;
                            int word04 = Member(EditPartPiece, word04, int(AddressOf(atoraInfo + fromSlot + 1, got).address));
                            if (word04 >= 0 && !Member(EditPartPiece, got, int(AddressOf(atoraInfo + word04 + 1, names[0]).address)))
                                flag3 = 0;
                            if (AtraTipCanDisplay(n2) && flag3)
                            {
                                Member(EditPartPiece, got, int(AddressOf(atoraInfo + fromSlot + 1, names[0]).address)) = 1;
                                if (!atoraInfo)
                                    return 0;
                                if (AtoraAllTipGet(atoraInfo.as<EditPartRecord>()->partNo))
                                {
                                    ComMenuSePlay(15);
                                    menuAtoraSel().step = 4;
                                    menuAtoraSel().row = 0;
                                    menuAtoraSel().frames = 0;
                                }
                                else
                                    se = 5;
                                AtoraTipInfoInit();
                            }
                            else
                                se = 2;
                        }
                    }
                }
            }
            else if (CGamePad_Down(GamePad, 32))
            {
                se = 2;
                if (w.atoraTipInfo->itemId < 0)
                {
                    menuAtoraSel().choicePart = uint16_t(menuAtoraSel().part);
                    n = 100;
                }
                else
                    AtoraMenuTipCancel();
            }
        }
        if (row != menuAtoraSel().row || part != menuAtoraSel().part)
            se = 0;
        ComMenuSePlay(se);
        return n;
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
            Pointer<EditPartsInfo> atoraInfo(SearchAtoraInfo(menuAtoraSel().part));
            int atoraCompOrEvent = 0;
            if (atoraInfo)
                atoraCompOrEvent = AtoraCompOrEvent(atoraInfo);
            AtoraBoardEnableMovePos(menuAtoraSel().part, AddressOf(atoraTipKeyFrame, movable[0]));
            menuAtoraSel().page = 0;
            if (atoraInfo && !atoraCompOrEvent)
            {
                int boardScroll = menuAtoraSel().boardScroll;
                int n2;
                if (menuAtoraSel().row < boardScroll * 5 + 10)
                    n2 = 2;
                else
                    n2 = 5;
                int atoraBoardGoToPos = AtoraBoardGoToPos(AddressOf(atoraTipKeyFrame, movable[0]), n2, 0);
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
                Pointer<uint16_t> tipList = menuAtoraSel().tipList;
                int row2 = menuAtoraSel().row;
                if (w.atoraTipInfo->itemId == int16_t(tipList[row2]))
                    ComMenuSePlay(2);
                else
                {
                    ComMenuSePlay(1);
                    int itemId = int16_t(tipList[row2]);
                    tipList[row2] = uint16_t(w.atoraTipInfo->itemId);
                    w.atoraTipInfo->itemId = itemId;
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
            Pointer<uint16_t> tipList = menuAtoraSel().tipList;
            int fromSlot = atoraTipInfo->fromSlot;
            int itemId = int16_t(tipList[fromSlot]);
            tipList[fromSlot] = uint16_t(atoraTipInfo->itemId);
            w.atoraTipInfo->itemId = itemId;
            return;
        }
        Pointer<int> atoraInfo(SearchAtoraInfo(atoraTipInfo->menuPart));
        Pointer<HaveItem> atoraTipInfo2 = w.atoraTipInfo;
        int fromSlot = atoraTipInfo2->fromSlot;
        if (atoraInfo[fromSlot * 8 + 9] == atoraTipInfo2->itemId && !atoraInfo[fromSlot * 8 + 11])
            atoraInfo[fromSlot * 8 + 11] = 1;
        Pointer<HaveItem> atoraTipInfo3 = w.atoraTipInfo;
        menuAtoraSel().part = atoraTipInfo3->menuPart;
        atoraTipInfo3->itemId = -1;
    }

    // DrawMsgAtraWarning(ClsMes *, int, int): it calls ClsMes::MakeMesWin, MenuTextureReload, ClsMes::Step,
    // ClsMes::DrawMesWin.
    DC_FUNCTION(0x219fc0, "DrawMsgAtraWarning__FP6ClsMesii", void, DrawMsgAtraWarning, (Pointer<ClsMes> clsMes, int x, int y))
    {
        if (!clsMes)
            return;
        if (clsMes->mesId != 200)
            ClsMes_MakeMesWin(clsMes, 200);
        ClsMes_MakeMesWin(clsMes, 200);
        MenuTextureReload(clsMes->fontTexture);
        clsMes->fitToText = 1;
        clsMes->x = x;
        clsMes->y = y;
        ClsMes_Step(clsMes);
        ClsMes_DrawMesWin(clsMes);
    }

    // GetMenuAtraEventFlag(): a leaf (no calls).
    DC_FUNCTION(0x21a090, "GetMenuAtraEventFlag__Fv", int, GetMenuAtraEventFlag, ())
    {
        return menuAtoraSel().eventFlag;
    }

    // SetMenuAtraEventFlag(int): a leaf (no calls).
    DC_FUNCTION(0x21a0a0, "SetMenuAtraEventFlag__Fi", void, SetMenuAtraEventFlag, (int eventFlag))
    {
        menuAtoraSel().eventFlag = eventFlag;
    }

    // AtoraBoardFadeEffect(): it calls CTextureManager::GetTexture, MGSetGsTEXA, set2DSprite.
    DC_FUNCTION(0x21d890, "AtoraBoardFadeEffect__Fv", void, AtoraBoardFadeEffect, ())
    {
        Frame<0x160> frame;
        Pointer<CTexture> texture2(frame + 0x40);
        Pointer<GsTexaReg> gsTexaReg(frame + 0x150);
        Pointer<SpriteRgba> spriteRgba(frame + 0x158);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x15c);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29ea68 /* "frame_image" */, -1);
        texture2->group = uint16_t(texture->group);
        texture2->width = uint16_t(texture->width);
        texture2->height = uint16_t(texture->height);
        texture2->kind = uint16_t(texture->kind);
        copyBlock(AddressOf(texture2, name), AddressOf(texture, name), 32, 8);
        texture2->tex0 = texture->tex0;
        texture2->tex1 = texture->tex1;
        texture2->pixels = texture->pixels;
        texture2->pixels1 = texture->pixels1;
        texture2->pixels2 = texture->pixels2;
        texture2->pixels3 = texture->pixels3;
        texture2->palette = texture->palette;
        texture2->preSwizzled = texture->preSwizzled;
        if (!texture2.address)
            return;
        *Pointer<uint8_t>(frame + 0x68 + 4) &= -5;
        gsTexaReg->value = *mgTexa;
        *Pointer<uint8_t>(frame + 0x151) = (*Pointer<uint8_t>(frame + 0x151) & -129) | 128;
        *gsTexaReg.as<uint8_t>() = 128;
        MGSetGsTEXA(gsTexaReg);
        spriteRgba2->blue = 64;
        spriteRgba2->green = 64;
        spriteRgba2->red = 64;
        spriteRgba->blue = 64;
        spriteRgba->green = 64;
        spriteRgba->red = 64;
        spriteRgba2->alpha = 128;
        spriteRgba->alpha = 128;
        set2DSprite7(0, texture2, Rect(0, 0, 320, 1), Rect(0, 0, 320, 1), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, texture2, Rect(0, 1, 320, 60), Rect(0, 0, 320, 61), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        spriteRgba->alpha = 128;
        spriteRgba2->alpha = 0;
        set2DSprite7(0, texture2, Rect(0, 61, 320, 59), Rect(0, 60, 320, 60), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        spriteRgba->alpha = 0;
        spriteRgba2->alpha = 128;
        set2DSprite7(0, texture2, Rect(0, 277, 320, 89), Rect(0, 276, 320, 90), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        spriteRgba2->alpha = 128;
        spriteRgba->alpha = 128;
        set2DSprite7(0, texture2, Rect(0, 366, 320, 1), Rect(0, 366, 320, 1), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, texture2, Rect(0, 367, 320, 81), Rect(0, 366, 320, 82), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        MGSetGsTEXA(0);
    }
}
