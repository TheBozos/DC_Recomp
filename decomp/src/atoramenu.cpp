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
        InitPersonalBoardMode(CSaveData_GetDngStatus(w.saveDataPtr), AddressOf(g_MenuAtoraSel, board), 2, town + 3);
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
        copyBytes(values + 18, 0x2a2140 /* 16, 12, 12, 12, 12, 12, 12 */, 7);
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
        w.atoraTipInfo = AddressOf(g_MenuAtoraSel, board.held);
        menuAtoraSel().choicePart = 0;
        menuAtoraSel().board.cursor = 0;
        menuAtoraSel().step = 1;
        menuAtoraSel().frames = 0;
        SetMenuAtraEventFlag(0);
        Pointer<CMenuCursor> menuCursor = CSaveData_GetMenuCursor(w.saveDataPtr);
        if (menuCursor->reset)
        {
            menuAtoraSel().page = 0;
            menuAtoraSel().part = 0;
            menuAtoraSel().board.cursor = 0;
        }
        else
        {
            menuAtoraSel().page = menuCursor->screen[3];
            if (menuAtoraSel().page < 0 || menuAtoraSel().page >= 2)
                menuAtoraSel().page = 0;
            int cursor = menuCursor->cursor[3];
            int page = menuAtoraSel().page;
            if (page == 1)
            {
                menuAtoraSel().board.cursor = cursor;
                menuAtoraSel().board.topRow = menuAtoraSel().board.cursor / 5 - 2;
                if (menuAtoraSel().board.topRow < 0)
                    menuAtoraSel().board.topRow = 0;
            }
            else if (!page)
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
        int messageNo = AtoraMsgNoGet(menuAtoraSel().village, menuAtoraSel().part, 0);
        int mesId;
        if (messageNo < 0)
            mesId = 0;
        else
            mesId = messageNo + 1000;
        ClsMes_MakeMesWin(CommonMenuMes2, mesId);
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
            strcat(path, "a%d.pak");
            sprintf(path, path, village2 + 1);
            if (ReadBGSync())
                BreakReadBG();
            StartReadBG();
            LoadFileBG(path, w.atoraSelectBuffer, 0);
            menuAtoraSel().half1A8 = 0;
            if ((menuAtoraSel().mode == 2 || menuAtoraSel().mode == 1) && menuAtoraSel().village == w.mapNo)
                w.edPartsInfo = g_EditPartsInfo;
            else
            {
                w.edPartsInfo = BtEditPartsInfo;
                CEditPartsInfo_Load(w.edPartsInfo, menuAtoraSel().village, w.saveDataPtr, 1);
            }
        }
        menuAtoraSel().board.atoraParts = Pointer<uint16_t>(CSaveData_GetElemData(w.saveDataPtr, village2));
        int nextPartsNum = CEditPartsInfo_GetNextPartsNum(w.edPartsInfo, -1);
        AtoraTipInfoInit();
        int part = AtraBoardMaxNum(menuAtoraSel().village) - 1;
        if (part < menuAtoraSel().part)
            menuAtoraSel().part = part;
        Pointer<int> atoraInfo(SearchAtoraInfo(menuAtoraSel().part));
        if (!menuAtoraSel().page)
        {
            if (!atoraInfo)
                menuAtoraSel().board.cursor = 0;
            else
            {
                int row = menuAtoraSel().board.cursor;
                if (row > 0 && atoraInfo[row * 8 + 1] < 0)
                    menuAtoraSel().board.cursor = 0;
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
            int row = menuAtoraSel().board.cursor;
            int i = row & 3;
            if (row < 0 && i)
                i -= 4;
            menuAtoraSel().vibeX = Float(i * 58 + 334);
            int visibleRow = (menuAtoraSel().board.cursor >> 2) - menuAtoraSel().board.topRow;
            if (visibleRow < 0)
                visibleRow = 0;
            if (visibleRow >= 4)
                visibleRow = 3;
            menuAtoraSel().vibeY = Float(visibleRow * 5 * 10 + 118);
        }
        if (nextPartsNum <= 0)
            return;
        // The three parts after the chosen one: their message numbers and the y of the first.
        int atla = menuAtoraSel().part - 1;
        int y = fptosi(Float(menuAtoraSel().listY + 80) + 130.0f * Float(atla));
        for (int i = 0; turn(i < 3); i++)
        {
            atoraInfo = Pointer<int>(SearchAtoraInfo(atla));
            if (!atoraInfo)
                AtoraNameMes->textVars[i] = 999;
            else
            {
                AtoraNameMes->textVars[i] = *atoraInfo + (menuAtoraSel().village * 5 * 40 + 1000);
                atoraNameMes().lines[0].x = 134;
                atoraNameMes().lines[0].y = y;
                y = fptosi(Float(y) + 130.0f);
            }
            atla++;
        }
        atoraNameMes().mesId = -1;
        ClsMes_MakeMesWin(AtoraNameMes, 210);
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
                if (menuAtoraSel().page == 1)
                    atoraTipKey = AtoraTipKey();
                else if (!menuAtoraSel().page)
                    atoraTipKey = AtoraBoardKey();
                int atoraMaxVillage = GetAtoraMaxVillage();
                // R1 / L1 (unless a tip's part is shown): the next / previous village, 3..the last, wrapping.
                int boardKind = menuAtoraSel().board.tab;
                if (CGamePad_Down(GamePad, 10))
                {
                    if (w.atoraTipInfo->itemId >= 0)
                        ComMenuSePlay(2);
                    else
                    {
                        menuAtoraSel().board.tab++;
                        if (atoraMaxVillage < menuAtoraSel().board.tab)
                            menuAtoraSel().board.tab = 3;
                    }
                }
                if (CGamePad_Down(GamePad, 5))
                {
                    if (w.atoraTipInfo->itemId >= 0)
                        ComMenuSePlay(2);
                    else
                    {
                        menuAtoraSel().board.tab--;
                        if (menuAtoraSel().board.tab < 3)
                            menuAtoraSel().board.tab = atoraMaxVillage;
                    }
                }
                if (boardKind != menuAtoraSel().board.tab)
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
                    // 20: another village (not while a tip's part is shown): the parts saved, the menuAtoraSel().page anew.
                    if (w.atoraTipInfo->itemId >= 0)
                        ComMenuSePlay(2);
                    else
                    {
                        CEditPartsInfo_Save(w.edPartsInfo, menuAtoraSel().village, w.saveDataPtr);
                        menuAtoraSel().village = int16_t(uint16_t(menuAtoraSel().board.tab)) - 3;
                        w.atoraSelectLoaded = 0;
                        int boardMax = AtraBoardMaxNum(menuAtoraSel().village);
                        if (menuAtoraSel().part >= boardMax)
                            menuAtoraSel().part = boardMax;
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
        if (menuAtoraSel().page != 1)
        {
            if (!menuAtoraSel().page)
            {
                int messageNo = AtoraMsgNoGet(menuAtoraSel().village, menuAtoraSel().part, menuAtoraSel().board.cursor);
                mesId = messageNo + 1000;
                if (messageNo < 0)
                    mesId = 0;
                if (messageNo == -788)
                    mesId = 212;
            }
        }
        else
        {
            int itemId = int16_t(menuAtoraSel().board.atoraParts[menuAtoraSel().board.cursor]);
            int firstMes = menuAtoraSel().village * 5;
            firstMes = firstMes * 40 + 1000;
            // The element's part, or (none) the tip's shown part.
            if (itemId < 0)
            {
                itemId = w.atoraTipInfo->itemId;
                if (itemId >= 0)
                    mesId = firstMes + AtoraTipOnlyMsgNoGet(menuAtoraSel().village, itemId);
            }
            else
                mesId = firstMes + AtoraTipOnlyMsgNoGet(menuAtoraSel().village, itemId);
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
        Pointer<IntRect> source(frame + 0xd0);
        Pointer<IntRect> source2(frame + 0xe0);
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
            alpha = menuAtoraSel().frames * 5;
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
        int cursorX = fptosi(listY);
        int i = cursorX & 1;
        if (cursorX < 0 && i)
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
        int boardMax = AtraBoardMaxNum(village);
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
                boardMax--;
            }
            for (; turn(boardMax > 0); y += 130.0f, boardMax--)
                DrawAtoraNothing(56, fptosi(y), alpha);
            if (world().atoraTalkFrame >= 10000001)
                world().atoraTalkFrame = 0;
            if (flag || (menuAtoraSel().village == 5 && atoraAllTipGet))
            {
                y = 208.0f + 8.0f * sinf(3.1415927f * (Float(world().cursorVibeCnt % 89) - 45.0f) / 45.0f);
                *source = {0, 0, 80, 32};
                if (menuAtoraSel().village == 5 && atoraAllTipGet)
                    source->x += 80;
                int h = source->h;
                int w = source->w;
                DrawMenu2DSprite2(world().atoraCompleteTexture, Rect(131, fptosi(1.0f + y), w, h), source, 6, 6, 6, (alpha * 80) >> 7);
                h = source->h;
                w = source->w;
                DrawMenu2DSprite(world().atoraCompleteTexture, Rect(128, fptosi(y), w, h), source, alpha);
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
        int limit = PersonalRetMax(menuAtoraSel().board.tab);
        int boardScroll = menuAtoraSel().board.topRow;
        Float boardListY = menuAtoraSel().board.scrollY;
        boardListY = boardListY + (Float(127 - boardScroll * 40) - boardListY) / 4.0f;
        menuAtoraSel().board.scrollY = boardListY;
        int bagScrollY = fptosi(boardListY);
        MenuTextureReload(world().perBrdTexture->group);
        DrawPerBoardDraw(0, limit, 360, bagScrollY, 129, 289, world().perBrdTexture, 128);
        if (world().atoraSelectLoaded)
        {
            MenuTextureReload(world().atoraPartsBlock);
            CommonIconDraw(menuAtoraSel().board.tab, limit, 360, bagScrollY + 1, 129, 289, alpha);
        }
        MenuTextureReload(world().perBrdTexture->group);
        PersonalBoardTagDraw(menuAtoraSel().board.tab, 340, 120, world().perBrdTexture, 0, 128);
        Pointer<CTexture> perBrdTexture = world().perBrdTexture;
        if (perBrdTexture)
        {
            MenuTextureReload(perBrdTexture->group);
            PersonalBoardDrawWaku(340, 120, world().perBrdTexture, 128);
            PersonalBoardScrlBarDraw(limit, 340, 120, AddressOf(g_MenuAtoraSel, board.barY), uint8_t(menuAtoraSel().board.topRow), world().perBrdTexture, 128);
            PersonalBoardMaxDraw(limit, 340, 120, world().perBrdTexture, 128);
        }
        AtoraNameDraw(0);
        if (GetAtoraMaxVillage() - 3 > 0)
        {
            int y2 = fptosi(66.0f + 4.0f * sinf(3.1415927f * Float(world().cursorVibeCnt % 79 - 40) / 40.0f));
            DrawMenu2DSprite(world().perBrdTexture, Rect(326, y2, 26, 24), Rect(98, 20, 26, 24), 128);
            DrawMenu2DSprite(world().perBrdTexture, Rect(524, y2, 26, 24), Rect(124, 20, 26, 24), 128);
        }
        perBrdTexture = world().perBrdTexture;
        if (perBrdTexture)
            MenuTextureReload(perBrdTexture->group);
        int page2 = menuAtoraSel().page;
        Float targetX = 0;
        Float targetY = 0;
        cursorX = 0;
        int cursorY = 0;
        int h = 0;
        if (page2 != 1)
        {
            if (!page2)
            {
                if (!atoraInfo)
                {
                    targetX = 76.0f;
                    targetY = 176.0f;
                }
                else
                {
                    int row = menuAtoraSel().board.cursor;
                    if (!row)
                    {
                        targetX = 56.0f;
                        targetY = 176.0f;
                        cursorX = fptosi(58.0f);
                        cursorY = fptosi(161.0f);
                        h = 86;
                    }
                    else
                    {
                        h = 36;
                        targetX = Float(((row + 2) % 3) * 44 + 146);
                        if (row > 0 && row < 4)
                            targetY = 167.0f;
                        else
                            targetY = 210.0f;
                        cursorX = fptosi(3.0f + targetX);
                        cursorY = fptosi(targetY - 5.0f);
                    }
                }
            }
        }
        else
        {
            int row = menuAtoraSel().board.cursor;
            targetX = Float((row % 5) * 40 + 334);
            boardScroll = row / 5 - menuAtoraSel().board.topRow;
            if (boardScroll < 0)
                boardScroll = 0;
            if (boardScroll >= 4)
                boardScroll = 3;
            targetY = Float(boardScroll * 40 + 138);
            cursorX = fptosi(targetX);
            cursorY = fptosi(targetY);
            h = 36;
        }
        menuAtoraSel().vibeSpriteX = 64;
        if (world().atoraTipInfo->itemId >= 0)
        {
            menuAtoraSel().vibeSpriteX = 128;
            targetX += 25.0f;
            targetY += 12.0f;
        }
        else
        {
            if (menuAtoraSel().page != 1)
            {
                if (!menuAtoraSel().page && atoraInfo)
                {
                    int row = menuAtoraSel().board.cursor;
                    if (row > 0 && *Pointer<uint32_t>(row * 32 + atoraInfo.address + 12))
                    {
                        targetX += 27.0f;
                        targetY += 12.0f;
                        menuAtoraSel().vibeSpriteX = 96;
                    }
                    else
                        menuAtoraSel().vibeSpriteX = 64;
                }
            }
            else
            {
                int row = menuAtoraSel().board.cursor;
                if (row >= 0 && int16_t(menuAtoraSel().board.atoraParts[row]) >= 0)
                {
                    targetX += 25.0f;
                    targetY += 12.0f;
                    menuAtoraSel().vibeSpriteX = 96;
                }
            }
        }
        menuAtoraSel().vibeX = menuAtoraSel().vibeX + (targetX - menuAtoraSel().vibeX) / 4.0f;
        menuAtoraSel().vibeY = menuAtoraSel().vibeY + (targetY - menuAtoraSel().vibeY) / 4.0f;
        if (!menuAtoraSel().step)
        {
            MenuTextureReload(world().atoraPartsBlock);
            int itemId = world().atoraTipInfo->itemId;
            if (itemId >= 0)
            {
                Pointer<CTexture> atoraTexture = RetCTexAtora(itemId, AddressOf(drawAtoraSelectFrame, chipU), AddressOf(drawAtoraSelectFrame, chipV));
                if (atoraTexture)
                {
                    targetX = 7.0f * cosf(0.08055366f * Float(world().cursorVibeCnt));
                    targetY = 5.0f * sinf(0.116355285f * Float(world().cursorVibeCnt));
                    int x = fptosi(2.0f + (menuAtoraSel().vibeX + targetX));
                    int y2 = fptosi(menuAtoraSel().vibeY + targetY - 14.0f);
                    *source2 = {drawAtoraSelectFrame->chipU, drawAtoraSelectFrame->chipV, 36, 36};
                    DrawMenu2DSprite2(atoraTexture, Rect(x + 5, y2 + 3, 36, 36), source2, 10, 10, 10, 80);
                    Float vibeX = menuAtoraSel().vibeX + targetX;
                    fptosi(vibeX);
                    Float vibeY = menuAtoraSel().vibeY + targetY;
                    fptosi(vibeY);
                    DrawMenu2DSprite2(world().stayTexture, Rect(fptosi(vibeX) + 6, fptosi(vibeY) + 3, 32, 32), Rect(128, 40, 32, 32), 10, 10, 10, 80);
                    DrawMenu2DSprite(atoraTexture, Rect(x, y2, 36, 36), source2, 128);
                }
            }
            flag = 1;
            if (!menuAtoraSel().page)
            {
                if (!atoraInfo)
                    flag = 0;
                if (mode == 2 && menuAtoraSel().board.cursor > 0 && atoraCompOrEvent)
                    flag = 0;
            }
            if (menuAtoraSel().step == 3 || (!menuAtoraSel().page && !menuAtoraSel().board.cursor && menuAtoraSel().village == 5))
                flag = 0;
            if (flag)
                DrawMenuWaku(Float(cursorX + 21), Float(cursorY - 14), h, h, 0, world().stayTexture, 128);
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
            Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, "frame_image", -1);
            texture->group = uint16_t(texture2->group);
            texture->width = uint16_t(texture2->width);
            texture->height = uint16_t(texture2->height);
            texture->kind = uint16_t(texture2->kind);
            copyBlock(AddressOf(texture, name), AddressOf(texture2, name), 32, 8);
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
            *gsTexaReg.as<uint8_t>() = 128;
            MGSetGsTEXA(gsTexaReg);
            int shade = 0;
            int frames = 0;
            switch (int(menuAtoraSel().step))
            {
            case 1:
            {
                shade = 128 - menuAtoraSel().frames * 7;
                break;
            }
            case 2:
            {
                shade = menuAtoraSel().frames * 5 + 64;
                break;
            }
            case 7:
                frames = menuAtoraSel().frames << 1;
                break;
            case 9:
                frames = 128 - (menuAtoraSel().frames << 1);
                break;
            }
            if (shade < 0)
                shade = 0;
            if (shade >= 129)
                shade = 128;
            if (frames < 0)
                frames = 0;
            if (frames >= 129)
                frames = 128;
            *intRect = {320, 0, 320, 448};
            DrawMenu2DSprite2(texture, intRect, intRect, 64, 64, 64, shade);
            MGSetGsTEXA(0);
            step = menuAtoraSel().step;
            if (step == 7 || step == 9)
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
        int boardMax = AtraBoardMaxNum(menuAtoraSel().village);
        int row = menuAtoraSel().board.cursor;
        int part = menuAtoraSel().part;
        int flag = 0;
        int result = 0;
        int se = -1;
        if (CGamePad_Down(GamePad, 4096))
        {
            flag = 1;
            int row2 = menuAtoraSel().board.cursor;
            if (!row2)
            {
                if (menuAtoraSel().part > 0)
                    menuAtoraSel().part--;
                menuAtoraSel().board.cursor = 0;
            }
            else if (row2 >= 4 && row2 < 7)
                menuAtoraSel().board.cursor = row2 - 3;
            else
            {
                if (menuAtoraSel().part > 0)
                {
                    menuAtoraSel().part--;
                    AtoraBoardEnableMovePos(menuAtoraSel().part, AddressOf(atoraBoardKeyFrame, movable[0]));
                    menuAtoraSel().board.cursor += 3;
                    int atoraBoardGoToPos = AtoraBoardGoToPos(AddressOf(atoraBoardKeyFrame, movable[0]), menuAtoraSel().board.cursor - 1, 3);
                    if (atoraBoardKeyFrame->movable[atoraBoardGoToPos])
                        menuAtoraSel().board.cursor = atoraBoardGoToPos + 1;
                    else
                    {
                        menuAtoraSel().board.cursor -= 3;
                        atoraBoardGoToPos = AtoraBoardGoToPos(AddressOf(atoraBoardKeyFrame, movable[0]), menuAtoraSel().board.cursor - 1, 0);
                        if (atoraBoardKeyFrame->movable[atoraBoardGoToPos])
                            menuAtoraSel().board.cursor = atoraBoardGoToPos + 1;
                        else
                            menuAtoraSel().board.cursor = 0;
                    }
                }
            }
        }
        else if (CGamePad_Down(GamePad, 16384))
        {
            flag = 1;
            int row2 = menuAtoraSel().board.cursor;
            if (!row2)
            {
                if (menuAtoraSel().part < boardMax - 1)
                    menuAtoraSel().part++;
            }
            else if (row2 >= 4 && row2 < 7)
            {
                if (menuAtoraSel().part < boardMax - 1)
                {
                    menuAtoraSel().part++;
                    menuAtoraSel().board.cursor -= 3;
                    AtoraBoardEnableMovePos(menuAtoraSel().part, AddressOf(atoraBoardKeyFrame, movable[0]));
                    int atoraBoardGoToPos = AtoraBoardGoToPos(AddressOf(atoraBoardKeyFrame, movable[0]), menuAtoraSel().board.cursor - 1, 0);
                    if (atoraBoardKeyFrame->movable[atoraBoardGoToPos])
                        menuAtoraSel().board.cursor = atoraBoardGoToPos + 1;
                    else
                        menuAtoraSel().board.cursor = 0;
                }
            }
            else
            {
                AtoraBoardEnableMovePos(menuAtoraSel().part, AddressOf(atoraBoardKeyFrame, movable[0]));
                menuAtoraSel().board.cursor += 3;
                int atoraBoardGoToPos = AtoraBoardGoToPos(AddressOf(atoraBoardKeyFrame, movable[0]), menuAtoraSel().board.cursor - 1, 3);
                if (atoraBoardKeyFrame->movable[atoraBoardGoToPos])
                    menuAtoraSel().board.cursor = atoraBoardGoToPos + 1;
                else
                {
                    int part2 = menuAtoraSel().part;
                    if (part2 < boardMax - 1)
                    {
                        menuAtoraSel().part = part2 + 1;
                        menuAtoraSel().board.cursor -= 3;
                        AtoraBoardEnableMovePos(menuAtoraSel().part, AddressOf(atoraBoardKeyFrame, movable[0]));
                        atoraBoardGoToPos = AtoraBoardGoToPos(AddressOf(atoraBoardKeyFrame, movable[0]), menuAtoraSel().board.cursor - 1, 0);
                        if (atoraBoardKeyFrame->movable[atoraBoardGoToPos])
                            menuAtoraSel().board.cursor = atoraBoardGoToPos + 1;
                        else
                            menuAtoraSel().board.cursor = 0;
                    }
                }
            }
        }
        else if (CGamePad_Down(GamePad, 32768))
        {
            flag = 1;
            menuAtoraSel().board.cursor--;
            int row2 = menuAtoraSel().board.cursor;
            if (row2 <= 0 || row2 == 3)
                menuAtoraSel().board.cursor = 0;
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
                if (atoraBoardKeyFrame->movable[menuAtoraSel().board.cursor])
                {
                    menuAtoraSel().board.cursor++;
                    int row2 = menuAtoraSel().board.cursor;
                    if (row2 == 4 || row2 == 7)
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
                int boardScroll = menuAtoraSel().board.topRow;
                menuAtoraSel().board.cursor = boardScroll * 5 + 5;
            }
            if (menuAtoraSel().page == 1)
                menuAtoraSel().board.keyMode = 1;
        }
        if (!menuAtoraSel().page)
        {
            Pointer<EditPartsInfo> atoraInfo(SearchAtoraInfo(menuAtoraSel().part));
            int atoraCompOrEvent = 0;
            if (atoraInfo)
                atoraCompOrEvent = AtoraCompOrEvent(atoraInfo);
            if (atoraCompOrEvent)
                menuAtoraSel().board.cursor = 0;
        }
        if (!flag)
        {
            if (CGamePad_Down(GamePad, 64))
            {
                Pointer<EditPartPiece> atoraInfo(SearchAtoraInfo(menuAtoraSel().part));
                if (atoraInfo)
                {
                    flag = 0;
                    if (atoraInfo.as<EditPartRecord>()->placedCount == atoraInfo.as<EditPartRecord>()->totalCount)
                        flag = 1;
                    AtoraCompOrEvent(atoraInfo);
                    int allTips = AtoraAllTipGet(atoraInfo.as<EditPartRecord>()->partNo);
                    if (menuAtoraSel().mode == 1)
                    {
                        menuAtoraSel().step = 10;
                        se = 2;
                    }
                    else if (!menuAtoraSel().board.cursor)
                    {
                        if (w.atoraTipInfo->itemId >= 0)
                            se = 2;
                        else
                        {
                            if (!flag && w.atoraTipInfo->itemId < 0 && mode == 2 && w.edNowMap == menuAtoraSel().village)
                            {
                                menuAtoraSel().choicePart = uint16_t(menuAtoraSel().part);
                                ComMenuSePlay(1);
                                return 10;
                            }
                            if (allTips && menuAtoraSel().village == 5)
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
                        if (allTips)
                        {
                            ComMenuSePlay(2);
                            return 0;
                        }
                        AtoraBoardEnableMovePos(menuAtoraSel().part, AddressOf(atoraBoardKeyFrame, movable[0]));
                        int fromSlot = menuAtoraSel().board.cursor - 1;
                        Pointer<HaveItem> atoraTipInfo = w.atoraTipInfo;
                        if (atoraTipInfo->itemId < 0)
                        {
                            if (!Member(EditPartPiece, got, int(AddressOf(atoraInfo + fromSlot + 1, names[0]).address)))
                                se = 2;
                            else
                            {
                                flag = 1;
                                for (int i = fromSlot; turn(i < 6); i++)
                                {
                                    if (fromSlot == Member(EditPartPiece, linkedPiece, int(AddressOf(atoraInfo + i + 1, got).address)) && Member(EditPartPiece, got, int(AddressOf(atoraInfo + i + 1, names[0]).address)))
                                        flag = 0;
                                }
                                if (flag)
                                {
                                    atoraTipInfo->itemId = AddressOf(atoraInfo + fromSlot + 1, linkedPiece).as<EditPartPiece>()->tipId;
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
                            int chip = GetEditAtraPartsData(menuAtoraSel().village, atoraInfo.as<EditPartRecord>()->partNo) + fromSlot * 28 + 20;
                            flag = 1;
                            if (w.atoraTipInfo->itemId != AddressOf(atoraInfo + fromSlot + 1, linkedPiece).as<EditPartPiece>()->tipId)
                                flag = 0;
                            if (Member(EditPartPiece, got, int(AddressOf(atoraInfo + fromSlot + 1, names[0]).address)))
                                flag = 0;
                            int linked = Member(EditPartPiece, linkedPiece, int(AddressOf(atoraInfo + fromSlot + 1, got).address));
                            if (linked >= 0 && !Member(EditPartPiece, got, int(AddressOf(atoraInfo + linked + 1, names[0]).address)))
                                flag = 0;
                            if (AtraTipCanDisplay(chip) && flag)
                            {
                                Member(EditPartPiece, got, int(AddressOf(atoraInfo + fromSlot + 1, names[0]).address)) = 1;
                                if (!atoraInfo)
                                    return 0;
                                if (AtoraAllTipGet(atoraInfo.as<EditPartRecord>()->partNo))
                                {
                                    ComMenuSePlay(15);
                                    menuAtoraSel().step = 4;
                                    menuAtoraSel().board.cursor = 0;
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
                    result = 100;
                }
                else
                    AtoraMenuTipCancel();
            }
        }
        if (row != menuAtoraSel().board.cursor || part != menuAtoraSel().part)
            se = 0;
        ComMenuSePlay(se);
        return result;
    }

    // int AtoraTipKey(): the Atla tips' keys.
    DC_FUNCTION(0x21d4c0, "AtoraTipKey__Fv", int, AtoraTipKey, ())
    {
        Frame<0x90> frame;
        Pointer<AtoraTipKeyFrame> atoraTipKeyFrame(frame + 0x0);
        World &w = world();
        int result = 0;
        int row = menuAtoraSel().board.cursor;
        int page = menuAtoraSel().page;
        int boardKind = menuAtoraSel().board.tab;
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
                int boardScroll = menuAtoraSel().board.topRow;
                int fromPos;
                if (menuAtoraSel().board.cursor < boardScroll * 5 + 10)
                    fromPos = 2;
                else
                    fromPos = 5;
                int atoraBoardGoToPos = AtoraBoardGoToPos(AddressOf(atoraTipKeyFrame, movable[0]), fromPos, 0);
                if (atoraTipKeyFrame->movable[atoraBoardGoToPos])
                    menuAtoraSel().board.cursor = atoraBoardGoToPos + 1;
                else
                    menuAtoraSel().board.cursor = 0;
            }
            else
                menuAtoraSel().board.cursor = 0;
            ComMenuSePlay(0);
        }
        if (menuAtoraSel().page == 1)
        {
            if (row != menuAtoraSel().board.cursor || page != menuAtoraSel().page || boardKind != menuAtoraSel().board.tab)
                ComMenuSePlay(0);
            if (CGamePad_Down(GamePad, 64))
            {
                Pointer<uint16_t> tipList = menuAtoraSel().board.atoraParts;
                row = menuAtoraSel().board.cursor;
                if (w.atoraTipInfo->itemId == int16_t(tipList[row]))
                    ComMenuSePlay(2);
                else
                {
                    ComMenuSePlay(1);
                    int itemId = int16_t(tipList[row]);
                    tipList[row] = uint16_t(w.atoraTipInfo->itemId);
                    w.atoraTipInfo->itemId = itemId;
                    w.atoraTipInfo->fromSlot = menuAtoraSel().board.cursor;
                    w.atoraTipInfo->source = 1;
                    w.atoraTipInfo->menuPart = -1;
                }
                return 0;
            }
            if (CGamePad_Down(GamePad, 32))
            {
                ComMenuSePlay(2);
                if (w.atoraTipInfo->itemId < 0)
                    result = 100;
                else
                    AtoraMenuTipCancel();
            }
            else if (CGamePad_Down(GamePad, 128))
            {
                ComMenuSePlay(1);
                SeitonAtoraTipBoard();
            }
        }
        return result;
    }

    // void AtoraMenuTipCancel(): the tip chosen given back (its part -1).
    DC_FUNCTION(0x21d7c0, "AtoraMenuTipCancel__Fv", void, AtoraMenuTipCancel, ())
    {
        World &w = world();
        Pointer<HaveItem> atoraTipInfo = w.atoraTipInfo;
        if (atoraTipInfo->source)
        {
            if (atoraTipInfo->source != 1)
                return;
            Pointer<uint16_t> tipList = menuAtoraSel().board.atoraParts;
            int itemId = int16_t(tipList[atoraTipInfo->fromSlot]);
            tipList[atoraTipInfo->fromSlot] = uint16_t(atoraTipInfo->itemId);
            w.atoraTipInfo->itemId = itemId;
            return;
        }
        Pointer<int> atoraInfo(SearchAtoraInfo(atoraTipInfo->menuPart));
        if (atoraInfo[w.atoraTipInfo->fromSlot * 8 + 9] == w.atoraTipInfo->itemId && !atoraInfo[w.atoraTipInfo->fromSlot * 8 + 11])
            atoraInfo[w.atoraTipInfo->fromSlot * 8 + 11] = 1;
        atoraTipInfo = w.atoraTipInfo;
        menuAtoraSel().part = atoraTipInfo->menuPart;
        atoraTipInfo->itemId = -1;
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
        Pointer<CTexture> texture(frame + 0x40);
        Pointer<GsTexaReg> gsTexaReg(frame + 0x150);
        Pointer<SpriteRgba> spriteRgba(frame + 0x158);
        Pointer<SpriteRgba> spriteRgba2(frame + 0x15c);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, "frame_image", -1);
        texture->group = uint16_t(texture2->group);
        texture->width = uint16_t(texture2->width);
        texture->height = uint16_t(texture2->height);
        texture->kind = uint16_t(texture2->kind);
        copyBlock(AddressOf(texture, name), AddressOf(texture2, name), 32, 8);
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
        set2DSprite7(0, texture, Rect(0, 0, 320, 1), Rect(0, 0, 320, 1), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, texture, Rect(0, 1, 320, 60), Rect(0, 0, 320, 61), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        spriteRgba->alpha = 128;
        spriteRgba2->alpha = 0;
        set2DSprite7(0, texture, Rect(0, 61, 320, 59), Rect(0, 60, 320, 60), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        spriteRgba->alpha = 0;
        spriteRgba2->alpha = 128;
        set2DSprite7(0, texture, Rect(0, 277, 320, 89), Rect(0, 276, 320, 90), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        spriteRgba2->alpha = 128;
        spriteRgba->alpha = 128;
        set2DSprite7(0, texture, Rect(0, 366, 320, 1), Rect(0, 366, 320, 1), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        set2DSprite7(0, texture, Rect(0, 367, 320, 81), Rect(0, 366, 320, 82), spriteRgba, spriteRgba, spriteRgba2, spriteRgba2, 1);
        MGSetGsTEXA(0);
    }
}
