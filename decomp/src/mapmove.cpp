// The menus' map move (InitMenuMove): the move screen opened by its mode (0 / 2 from the town, 1 / 5 the world map
// with the dungeons visited and cleared checked, 10 the end): its cursor and message presets, the map the party is
// on (MapNoTransFunc) and the one whose map loads (IsLoadMapNo: the furthest visited town, or a dungeon), the map's
// table entry, the world map's load into the buffer (StartLoadWorldMap). GetVisitInfo says whether a map was
// visited (a town) or its dungeon reached (QuestDungeon), with the story flags for the two towns that need them.
// The save data they read (the menu's copy of saveDataPtr) left guest RAM for the native world (world.h:
// menuSaveData).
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

    // void InitMenuMove(int mode, int arg, void *buffer). s0 the buffer, s1 arg, s2 mode.
    DC_FUNCTION(0x207ef0, "InitMenuMove__FiiP1", void, InitMenuMove, (int mode, int arg, int buffer2))
    {
        World &w = world();
        Pointer<CSaveData> configData;
        int argument = arg;
        int n = buffer2;
        w.menuSaveData = w.saveDataPtr;
        w.menuMove.mode = mode;
        if (mode != 10)
        {
            switch (mode)
            {
            case 0:
            case 2:
            {
                // From the town: the first map, the cursor on it.
                w.mapEscape = 0;
                w.menuMove.map = 1;
                w.menuMove.message = 1;
                ClsMes_Preset(CommonMenuMes3, 1);
                commonMenuMes3().maxRows = 3;
                commonMenuMes3().anchorMode = -1;
                int map = w.menuMove.map;
                w.sysCur.y = Float(map * 26 + 174);
                w.worldMapFrame = 0;
                w.worldMapTexture = 0;
                goto L1;
            }
            case 1:
                break;
            case 5:
                w.menuUserStatus = CSaveData_GetDngStatus(w.menuSaveData);
                w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29db68 /* "stayfram" */, -1).address;
                CGamePad_MenuModeOn(GamePad, 120);
                arg = 61440;
                buffer2 = 30;
                CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
                break;
            default:
                goto L1;
            }
            // The world map: the game cleared (the config's + 0x38) opens the demon shaft once its map is visited.
            Pointer<CSaveData> configData2 = CSaveData_GetConfigData(w.saveDataPtr);
            if (configData2->config14)
            {
                arg = menuGrobalMapNoTbl().mapNos[13];
                buffer2 = 0;
                if (CSaveData_VisitMap(w.saveDataPtr, arg, 0) > 0)
                {
                    printf(0x29db78 /* "clear!!!!\n" */, arg, 0);
                    if (!CSaveData_VisitMap(w.saveDataPtr, menuGrobalMapNoTbl().mapNos[15] <= 0, 0))
                        goto L2;
                    int mapNos = menuGrobalMapNoTbl().mapNos[15];
                    CSaveData_VisitMap(w.saveDataPtr, mapNos, 1);
                    printf(0x29db90 /* "demon shaft On!!!!!\n" */, mapNos, 1);
                    goto L2;
                }
            }
            configData = CSaveData_GetConfigData(w.saveDataPtr);
            if (!configData->config14)
                printf(0x29dba8 /* "not clear \n" */, arg, buffer2);
            if (CSaveData_QuestDungeon(w.saveDataPtr, 5, 0) <= 0)
                printf(0x29dbc0 /* "not toki no kairou\n" */, 5, 0);
        L2:
            printf(0x29dbd8 /* "MapNo = %d\n" */, w.mapNo);
            w.mapEscape = -1;
            w.menuMove.map = MapNoTransFunc(w.mapNo);
            w.menuMove.mapHalf = w.menuMove.map;
            w.menuMove.loadedMap = IsLoadMapNo();
            printf(0x29dbf0 /* "Now select map = %d\n" */, w.menuMove.map);
            printf(0x29dc10 /* "Now Load MapNo = %d\n" */, w.menuMove.loadedMap);
            w.worldMapEntry = TownOrDngPos + w.menuMove.map;
            w.menuMove.argument = argument;
            int menuCalcBufAlignment = MenuCalcBufAlignment(n);
            w.menuMove.speed = 15;
            StartLoadWorldMap(w.menuMove.loadedMap, menuCalcBufAlignment);
            if (mode == 5)
            {
                do
                {
                } while (turn(ReadBGSync()));
            }
            w.menuMove.message = 0;
            ClsMes_Preset(CommonMenuMes3, 4);
            commonMenuMes3().maxRows = 1;
            w.worldMapFrame = 0;
        }
        else
        {
            // The end (mode 10): the first map, the cursor on it.
            w.menuMove.map = 1;
            w.mapEscape = -1;
            ClsMes_Preset(CommonMenuMes3, 1);
            commonMenuMes3().maxRows = 3;
            int map = w.menuMove.map;
            w.sysCur.y = Float(map * 26 + 174);
        }
    L1:
        w.menuMove.step = 1;
        w.menuMove.frames = 1;
        commonMenuMes2().mesId = -1;
        commonMenuMes3().mesId = -1;
    }

    // int GetVisitInfo(int map, int flag): a town (its entry at 0x2935A0, less 200 past it) visited (VisitMap; the
    // story flag's 1 or 5 with the town's map 1 makes it 1), or a dungeon reached (QuestDungeon).
    DC_FUNCTION(0x20ab00, "GetVisitInfo__Fii", int, GetVisitInfo, (int map, int flag))
    {
        World &w = world();
        static constexpr uint32_t kTowns[] = {15, 13, 11, 10, 8, 7, 5, 4, 2};
        int mapNos = g_MenuGrobalMapNoTbl->mapNos[map];
        if (mapNos >= 200)
            mapNos -= 200;
        bool c = false;
        for (uint32_t n = 0; n < 9 && !c; n++)
            c = uint64_t(map) == uint64_t(kTowns[int(n)]);
        if (!c && map)
            return CSaveData_QuestDungeon(w.menuSaveData, mapNos, 0);
        int visitMap = CSaveData_VisitMap(w.menuSaveData, mapNos, 0);
        int nowGetGameFlagForBtlMenu = NowGetGameFlagForBtlMenu(flag);
        if (nowGetGameFlagForBtlMenu != 5 && nowGetGameFlagForBtlMenu != 1)
            return visitMap;
        if (mapNos == 1)
            return 1;
        return visitMap;
    }

    // int IsLoadMapNo(): the map whose world map loads: the furthest of the 80 towns visited (their order at
    // 0x2938A0), then of the five dungeons reached (their order at gp - 0x7728).
    DC_FUNCTION(0x20ac70, "IsLoadMapNo__Fv", int, IsLoadMapNo, ())
    {
        Frame<0x90> frame;
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<uint32_t> values(frame + 0x30);
        World &w = world();
        int n = -1;
        copyBlock(values, 0x2938a0, 80, 16);
        for (int i = 0; turn(i < 80); i++)
        {
            if (CSaveData_VisitMap(w.menuSaveData, i, 0))
            {
                int townMaps = Pointer<IsLoadMapNoFrame>(i + bytes.address)->townMaps[0];
                if (n < townMaps)
                    n = townMaps;
            }
        }
        int n2 = int16_t(*Pointer<uint16_t>(0x2a20cc));
        values[22] = *Pointer<uint32_t>(0x2a20c8);
        *Pointer<uint16_t>(frame + 0x88 + 4) = n2;
        for (int i = 1; turn(i < 6); i++)
        {
            if (CSaveData_QuestDungeon(w.menuSaveData, i, 0))
            {
                int dungeonMaps = Element(IsLoadMapNoFrame, dungeonMaps, i + bytes.address + 135);
                if (n < dungeonMaps)
                    n = dungeonMaps;
            }
        }
        return n;
    }

    // int MenuMoveKey(): the world map's keys: the place chosen (worldMapEntry), the marker moved; the choice or 0.
    DC_FUNCTION(0x208490, "MenuMoveKey__Fv", int, MenuMoveKey, ())
    {
        Frame<0xd0> frame;
        Pointer<MenuMoveKeyFrame> menuMoveKeyFrame(frame + 0x0);
        Pointer<FVector> out(frame + 0x60);
        Pointer<FVector> local(frame + 0x70);
        Pointer<uint16_t> values(frame + 0xc8);
        World &w = world();
        int flag = 1;
        int flag2 = 0;
        int mesId = commonMenuMes3().mesId;
        int mesId2 = 0;
        int step = w.menuMove.step;
        if (uint32_t(step) < 8)
        {
            jumpTable();
            switch (step)
            {
            case 0:
            {
                int map = w.menuMove.map;
                int mode = w.menuMove.mode;
                if (mode != 5 && mode != 1)
                {
                    if (mode == 2 || mode == 10 || !mode)
                    {
                        if (CGamePad_Down(GamePad, 20480))
                        {
                            if (w.menuMove.map)
                                w.menuMove.map = 0;
                            else
                                w.menuMove.map = 1;
                        }
                        if (CGamePad_Down(GamePad, 64))
                        {
                            flag2 = 1;
                            if (!w.menuMove.map)
                            {
                                flag = 0;
                                switch (w.menuMove.mode)
                                {
                                case 0:
                                {
                                    CMonstorUnit_GetMonstorNum(w.nowMonstorUnit);
                                    int escapeDungeonMode = EscapeDungeonMode();
                                    if (escapeDungeonMode)
                                    {
                                        if (escapeDungeonMode == 1)
                                            CDngStatusData_LostItem(w.menuUserStatus, 175);
                                    }
                                    else
                                    {
                                        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
                                        int money = menuUserStatus->money;
                                        int n = money >> 1;
                                        if (money - n >= 65535)
                                            menuUserStatus->money = 65535;
                                        else
                                            menuUserStatus->money = money + (0 - n);
                                    }
                                    w.mapEscape = 1;
                                    break;
                                }
                                case 2:
                                    SetInteriorOutFlag(1);
                                    w.battleEffectCount = 0.0f;
                                    w.menuMove.step = 7;
                                    w.menuMove.frames = 0;
                                    flag = 1;
                                    break;
                                case 10:
                                    w.mapEscape = 200;
                                    break;
                                }
                                ComMenuSePlay(1);
                            }
                            else
                            {
                                w.menuMove.step = 2;
                                w.battleMenuFlag = 21;
                                ComMenuSePlay(2);
                            }
                        }
                        switch (w.menuMove.mode)
                        {
                        case 0:
                        {
                            int escapeDungeonMode = EscapeDungeonMode();
                            int n = int16_t(*Pointer<uint16_t>(0x2a20bc));
                            *values.as<uint32_t>() = *Pointer<uint32_t>(0x2a20b8);
                            values[2] = n;
                            mesId = int16_t(values[escapeDungeonMode]);
                            break;
                        }
                        case 2:
                            mesId = 311;
                            break;
                        case 10:
                            mesId = 310;
                            break;
                        }
                    }
                }
                else
                {
                    WorldMapMoveKey();
                    if (w.menuMove.map < 0)
                        w.menuMove.map = 4;
                    if (CGamePad_Down(GamePad, 64))
                    {
                        flag2 = 1;
                        w.mapEscape = g_MenuGrobalMapNoTbl->mapNos[w.menuMove.map];
                        if (w.menuMove.mode != 5 && w.mapNo == w.mapEscape)
                        {
                            flag = 1;
                            ComMenuSePlay(2);
                        }
                        else
                        {
                            ComMenuSePlay(1);
                            w.menuMove.step = 3;
                            copyBytes(local, 0x293700, 16);
                            CFrame_GetWorldPosition(w.worldMapFrame, out, local);
                            mapMoveStep().x = -out->x / 15.0f;
                            mapMoveStep().y = -out->y / 15.0f;
                            mapMoveStep().z = 2.4f;
                        }
                    }
                    mesId = 312;
                }
                if (map != w.menuMove.map)
                    ComMenuSePlay(0);
                if (!flag2 && CGamePad_Down(GamePad, 32))
                {
                    int mode2 = w.menuMove.mode;
                    if (mode2 != 2)
                    {
                        if (mode2 != 10 && mode2 != 1)
                        {
                            if (mode2 != 5 && !mode2)
                                w.mapEscape = 0;
                        }
                        else
                            w.mapEscape = -1;
                    }
                    else
                        SetInteriorOutFlag(0);
                    if (w.menuMove.mode != 5)
                    {
                        w.menuMove.step = 2;
                        if (w.menuMove.mode != 5)
                            w.battleMenuFlag = 21;
                    }
                    ComMenuSePlay(2);
                }
                break;
            }
            case 1:
            {
                int toFromSelect = ToFromSelect(0);
                int flag3 = 1;
                int mode = w.menuMove.mode;
                if (mode != 5 && mode != 1)
                {
                    if (mode == 2 || mode == 10 || !mode)
                        w.menuMove.message = 1;
                }
                else if (!w.menuMove.message)
                {
                    w.menuMove.message = LoadWorldMap();
                    if (w.menuMove.message)
                        ComMenuSePlay(155);
                    flag3 = 0;
                }
                else
                {
                    flag3 = 0;
                    if (menuCharaFrame().motionState == 3)
                    {
                        flag3 = 1;
                        w.sysCur.x = 328.0f;
                        w.sysCur.y = 164.0f;
                        GetTownOrDngPos();
                    }
                }
                if (toFromSelect && w.menuMove.frames >= 21 && w.menuMove.message && flag3)
                {
                    if (w.menuMove.mode != 5)
                        w.battleMenuFlag = 5;
                    w.menuMove.step = 0;
                    int mode2 = w.menuMove.mode;
                    if (mode2 == 1 || mode2 == 5)
                    {
                        w.sysCur.x = 328.0f;
                        w.sysCur.y = 164.0f;
                    }
                }
                break;
            }
            case 2:
            {
                int toFromSelect = ToFromSelect(1);
                if ((w.menuMove.mode == 5 || toFromSelect) && w.menuMove.frames >= 21)
                {
                    w.menuMove.message = 0;
                    ForBackMenu();
                    if (w.menuMove.mode != 5)
                        w.battleMenuFlag = 0;
                    else
                    {
                        CGamePad_AutoRepeatOff(GamePad);
                        CGamePad_MenuModeOff(GamePad);
                        CTextureManager_DeleteTextureBlock(TexManager, w.menuMove.argument);
                    }
                    for (int i = 0; turn(i < 10); i++)
                        CommonMenuMes3->textVars[i] = -1;
                }
                break;
            }
            case 3:
                mapMovePos().x += mapMoveStep().x;
                mapMovePos().y += mapMoveStep().y;
                mapMovePos().z += mapMoveStep().z;
                if (w.menuMove.frames >= 16)
                    w.menuMove.step = 4;
                break;
            case 4:
            {
                int map = w.menuMove.map - 3;
                if (uint32_t(map) < 11)
                {
                    jumpTable();
                    switch (map)
                    {
                    case 2:
                    case 3:
                    case 9:
                        break;
                    default:
                        mesId2 = 314;
                        goto L1;
                    }
                }
                mesId2 = 313;
            L1:
                if (CGamePad_Down(GamePad, 64))
                {
                    w.mapEscape = g_MenuGrobalMapNoTbl->mapNos[w.menuMove.map];
                    int mapNo = w.mapNo;
                    if (mapNo != w.mapEscape)
                    {
                        flag = 0;
                        ComMenuSePlay(1);
                    }
                    else if (w.menuMove.mode == 5)
                    {
                        flag = 0;
                        w.mapEscape = mapNo;
                    }
                    else
                    {
                        flag = 1;
                        ComMenuSePlay(2);
                    }
                }
                else if (CGamePad_Down(GamePad, 32))
                {
                    w.menuMove.step = 6;
                    w.menuMove.frames = 0;
                    mapMoveStep().x = -mapMoveStep().x;
                    mapMoveStep().y = -mapMoveStep().y;
                    mapMoveStep().z = -mapMoveStep().z;
                }
                break;
            }
            case 5:
                break;
            case 6:
                mapMovePos().x += mapMoveStep().x;
                mapMovePos().y += mapMoveStep().y;
                mapMovePos().z += mapMoveStep().z;
                if (w.menuMove.frames >= 16)
                {
                    mapMovePos().x = 0.0f;
                    mapMovePos().y = 0.0f;
                    mapMovePos().z = 0.0f;
                    w.menuMove.step = 0;
                }
                break;
            default:
                if (w.battleEffectCount > 44.0f)
                {
                    ExitBattleMenu(1);
                    flag = 0;
                }
                break;
            }
        }
        copyBlock(AddressOf(menuMoveKeyFrame, mapNumbers[0]), 0x293710, 64, 16);
        int textVars = menuMoveKeyFrame->mapNumbers[w.menuMove.map] + 10;
        if (mesId == 312 && commonMenuMes3().textVars[0] != textVars)
        {
            commonMenuMes3().textVars[0] = textVars;
            commonMenuMes3().mesId = -1;
        }
        if (uint32_t(mesId2 - 313) < 2 && commonMenuMes2().textVars[0] != textVars)
        {
            commonMenuMes2().textVars[0] = textVars;
            GetMsgLengthMenu(CommonMenuMes2, textVars);
            mesId2 = 314;
            commonMenuMes2().textVars[0] = textVars;
            commonMenuMes2().mesId = -1;
        }
        if (commonMenuMes3().mesId != mesId)
            ClsMes_MakeMesWin(CommonMenuMes3, mesId);
        if (commonMenuMes2().mesId == mesId2)
            return flag;
        ClsMes_MakeMesWin(CommonMenuMes2, mesId2);
        return flag;
    }

    // void DrawMenuMove(): the world map drawn: its texture, the places, the marker, the names.
    DC_FUNCTION(0x208ff0, "DrawMenuMove__Fv", void, DrawMenuMove, ())
    {
        Frame<0x120> frame;
        Pointer<DrawMenuMoveFrame> drawMenuMoveFrame(frame + 0x0);
        Pointer<MesWinSize> mesWinSize(frame + 0x80);
        Pointer<IntRect> intRect(frame + 0xd0);
        if (world().menuMove.mode == 5)
        {
            MenuWorldTrans(MenuCamera);
            FrameImageDraw(64, 128);
        }
        BtlMenuTexBlockEnter();
        int alpha = 128;
        int step = world().menuMove.step;
        if (step != 2)
        {
            if (step == 1)
            {
                int frames = world().menuMove.frames;
                alpha = frames * 6;
            }
        }
        else
            alpha = 128 - (world().menuMove.frames << 3);
        if (alpha >= 129)
            alpha = 128;
        if (alpha < 0)
            alpha = 0;
        Float f = 4.0f;
        int x = 0;
        int y = 0;
        switch (world().menuMove.mode)
        {
        case 0:
        {
            DrawEscapeItem(50, 320, alpha);
            int cellW = 320 - (commonMenuMes3().cellW >> 1);
            ClsMes_NeedMesWinWH(CommonMenuMes3, commonMenuMes3().mesId, mesWinSize);
            commonMenuMes3().x = cellW - (mesWinSize->widthPx >> 1) + 10;
            commonMenuMes3().y = 126;
            commonMenuMes3().fitToText = 1;
            if (world().menuMove.step == 2)
                commonMenuMes3().fitToText = 0;
            commonMenuMes3().alpha = alpha;
            MenuTextureReload(world().battleMenuReadBlock);
            DrawDngYesNoDialog(280, 220, alpha);
            x = 246;
            int map = world().menuMove.map;
            y = map * 28 + 210;
            break;
        }
        case 1:
        case 5:
        {
            Pointer<WorldMapPlace> worldMapEntry = world().worldMapEntry;
            if (worldMapEntry)
            {
                x = worldMapEntry->x;
                y = worldMapEntry->y;
            }
            else
            {
                int mapNoTransFunc = MapNoTransFunc(world().mapNo);
                copyBlock(AddressOf(drawMenuMoveFrame, placeXY[0]), 0x293750, 60, 16);
                x = drawMenuMoveFrame->placeXY[mapNoTransFunc * 2];
                y = drawMenuMoveFrame->placeXY[mapNoTransFunc * 2 + 1];
                world().sysCur.x = Float(x);
                world().sysCur.y = Float(y);
            }
            f = 3.0f;
            int n = 128;
            if (world().menuMove.step == 2)
                n = alpha;
            if (world().menuMove.message && menuCharaFrame().rootFrame)
                DrawWorldMap(n);
            break;
        }
        case 2:
        case 10:
        {
            int cellW = 320 - (commonMenuMes3().cellW >> 1);
            ClsMes_NeedMesWinWH(CommonMenuMes3, commonMenuMes3().mesId, mesWinSize);
            int widthPx = mesWinSize->widthPx;
            commonMenuMes3().x = cellW - (widthPx >> 1) + 10;
            if (world().menuMove.mode == 10 && commonMenuMes3().mesId > 0 && widthPx >= 40)
            {
                int heightPx = mesWinSize->heightPx;
                if (heightPx < 201)
                {
                    commonMenuMes3().y = 148;
                    MenuHelpWinDraw23(commonMenuMes3().x - 26, commonMenuMes3().y - 4, 8.0f + Float(widthPx), 2.0f + Float(heightPx), alpha, 0, 0, world().stayTexture);
                }
            }
            if (world().menuMove.mode == 2 && commonMenuMes3().mesId > 0)
            {
                int widthPx2 = mesWinSize->widthPx;
                if (widthPx2 >= 40)
                {
                    int heightPx = mesWinSize->heightPx;
                    if (heightPx < 201)
                    {
                        commonMenuMes3().y = 146;
                        MenuHelpWinDraw23(commonMenuMes3().x - 26, commonMenuMes3().y - 4, 8.0f + Float(widthPx2), 2.0f + Float(heightPx), alpha, 0, 0, world().stayTexture);
                    }
                }
            }
            commonMenuMes3().fitToText = 0;
            commonMenuMes3().alpha = alpha;
            MenuTextureReload(world().battleMenuReadBlock);
            DrawDngYesNoDialog(280, 216, alpha);
            x = 246;
            int map = world().menuMove.map;
            y = map * 28 + 210;
            break;
        }
        }
        Float x2 = world().sysCur.x;
        world().sysCur.x = x2 + (Float(x) - x2) / f;
        Float y2 = world().sysCur.y;
        world().sysCur.y = y2 + (Float(y) - y2) / f;
        int flag = 1;
        int mode = world().menuMove.mode;
        if (mode == 5 || mode == 1)
        {
            if (Float(abs(fptosi(world().sysCur.x - Float(x)))) > 4.0f && Float(abs(fptosi(world().sysCur.y - Float(y)))) > 4.0f)
                flag = 0;
            int step2 = world().menuMove.step;
            if (step2 != 4 || step2 != 2)
                commonMenuMes3().fitToText = 0;
        }
        int n = x + 26;
        int n2 = y - 2;
        Float f2 = 1.0f;
        int mode2 = world().menuMove.mode;
        if (mode2 != 5 && mode2 != 1)
        {
            if (mode2 == 2 || mode2 == 10 || !mode2)
                f2 = 98.0f;
        }
        else
        {
            GetMenuLangFlag();
            f2 = Float(ClsMes_GetMesWidth_system(CommonMenuMes3, commonMenuMes3().textVars[0]));
            uint64_t litodp2 = litodp(x);
            commonMenuMes3().x = dptoli(dpsub(litodp2, dpdiv(fptodp(f2), 0x4000000000000000)));
            commonMenuMes3().y = y - 34;
        }
        int x3 = fptosi(world().sysCur.x);
        int y3 = fptosi(world().sysCur.y);
        int step2 = world().menuMove.step;
        if (step2 != 4)
        {
            if (step2 != 2 && step2 != 1 && !step2)
            {
                int mode3 = world().menuMove.mode;
                if (mode3 != 5 && mode3 != 1)
                {
                    if (mode3 == 2 || mode3 == 10 || !mode3)
                    {
                        int w = fptosi(f2);
                        DrawMenuWaku(Float(n), Float(n2), w, 26, 0, world().stayTexture, 128);
                        DrawMenuObjectVibe(x3, y3, 1, 64);
                    }
                }
                else
                {
                    MenuTextureReload(world().menuMove.argument);
                    DrawMapCheck(128);
                    *intRect = {224, 0, 32, 32};
                    DrawObjectVibe(x3 + 2, y3 + 2, world().worldMapTexture, intRect, 10, 80);
                    DrawObjectVibe(x3, y3, world().worldMapTexture, intRect, 128, 128);
                    commonMenuMes3().fitToText = 0;
                    MenuHelpWinDraw23(commonMenuMes3().x - 24, commonMenuMes3().y - 14, 1.0f + f2, 0.0f, 128, 0, 0, world().stayTexture);
                }
            }
        }
        else
            MenuHelpWinDraw23(commonMenuMes3().x - 24, commonMenuMes3().y - 14, 1.0f + f2, 0.0f, 128, 0, 0, world().stayTexture);
        MenuTextureReload(commonMenuMes3().fontTexture);
        if (flag)
        {
            int step3 = world().menuMove.step;
            if (step3 != 4 || step3 != 2)
            {
                if (step3 != 6)
                {
                    if (step3 == 3)
                    {
                        int frames = world().menuMove.frames;
                        alpha = 128 - frames * 10;
                    }
                }
                else
                {
                    int frames = world().menuMove.frames;
                    alpha = frames * 6;
                }
                if (alpha < 0)
                    alpha = 0;
                if (alpha >= 129)
                    alpha = 128;
                commonMenuMes3().alpha = alpha;
                ClsMes_Step(CommonMenuMes3);
                ClsMes_DrawMesWin(CommonMenuMes3);
            }
        }
        if (world().menuMove.step == 4)
        {
            GetMainMenuRightHelpWinLangOffset(AddressOf(drawMenuMoveFrame, helpX), AddressOf(drawMenuMoveFrame, helpY), AddressOf(drawMenuMoveFrame, helpW), AddressOf(drawMenuMoveFrame, helpH));
            if (GetMenuLangFlag() > 0)
            {
                drawMenuMoveFrame->helpX -= 12.0f;
                drawMenuMoveFrame->helpW = 1.2f + drawMenuMoveFrame->helpW;
            }
            int x4 = fptosi(drawMenuMoveFrame->helpX);
            int y4 = fptosi(drawMenuMoveFrame->helpY);
            MenuHelpWinDraw(x4, y4, drawMenuMoveFrame->helpW, drawMenuMoveFrame->helpH, 128);
            GetMainMenuRightHelpMsgLangOffset(AddressOf(drawMenuMoveFrame, msgX), AddressOf(drawMenuMoveFrame, msgY));
            commonMenuMes2().x = fptosi(drawMenuMoveFrame->helpX + Float(drawMenuMoveFrame->msgX));
            commonMenuMes2().y = fptosi(drawMenuMoveFrame->helpY + Float(drawMenuMoveFrame->msgY));
            ClsMes_Step(CommonMenuMes2);
            ClsMes_DrawMesWin(CommonMenuMes2);
        }
        if (world().menuMove.mode == 5)
        {
            MenuTextureReload(world().menuMove.argument);
            int w = 216;
            if (GetMenuLangFlag() > 0)
                w = 222;
            DrawMenu2DSprite(world().worldMapTexture, Rect(60, 40, w, 40), Rect(0, 0, w, 40), 128);
        }
        if (world().menuMove.step == 7 && GetInteriorOutFlag())
        {
            int frames = world().menuMove.frames;
            int frames2 = frames * 3;
            if (frames2 >= 129)
                frames2 = 128;
            AllFadeForMenu(frames2);
        }
        int step3 = world().menuMove.step;
        if (step3 != 4 && step3)
            world().menuMove.frames++;
        else
            world().menuMove.frames = 0;
    }

    // int LoadWorldMap(): the world map's texture and marker loaded; 1 when done.
    DC_FUNCTION(0x20a040, "LoadWorldMap__Fv", int, LoadWorldMap, ())
    {
        Frame<0x100> frame;
        Pointer<uint32_t> values(frame + 0x30);
        Pointer<uint8_t> bytes(frame + 0x50);
        Pointer<char> packFile(frame + 0x70);
        Pointer<char> name(frame + 0x90);
        Pointer<TextureFileEntry> textureFileEntry(frame + 0xb0);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0xbc);
        Pointer<TextureFileEntry> textureFileEntry3(frame + 0xc8);
        Pointer<TextureFileEntry> textureFileEntry4(frame + 0xd4);
        Pointer<int> values2(frame + 0xf8);
        World &w = world();
        if (ReadBGSync())
            return 0;
        Pointer<ReadBGRequest> readBGFile = GetReadBGFile(0);
        copyBytes(values, 0x2937e0 /* "w_map_1%d.img" */, 64);
        sprintf(packFile, values, w.menuMove.loadedMap + 1);
        sprintf(name, bytes, w.menuMove.loadedMap + 1);
        copyBlock(textureFileEntry, 0x293820, 60, 16);
        int argument = w.menuMove.argument;
        textureFileEntry->slot = argument;
        textureFileEntry2->slot = argument;
        textureFileEntry3->slot = argument;
        textureFileEntry4->slot = argument;
        textureFileEntry2->name = GetPackFile2(readBGFile->data, 0x29dd30 /* "w_map_02.img" */, 0);
        textureFileEntry3->name = GetPackFile2(readBGFile->data, packFile, 0);
        textureFileEntry4->name = GetPackFile2(readBGFile->data, 0x29dd40 /* "menumove.img" */, 0);
        CTextureManager_DeleteTextureBlock(TexManager, w.menuMove.argument);
        copyBytes(values2, 0x2a20c0, 8);
        values2[0] = w.menuMove.argument;
        MenuTextureDelete(values2);
        CTextureManager_CleanUpTextureList(TexManager);
        BtlMenuTexBlockEnter();
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        w.worldMapTexture = CTextureManager_GetTexture2(TexManager, 0x29dd50 /* "menumove" */, -1).address;
        if (w.menuMove.mode == 5)
            InitMenuMesSet(5, GetPackFile2(readBGFile->data, 0x29d5b8 /* "allmenu.mes" */, 0));
        int base = readBGFile->data + (((((readBGFile->size >> 6) + 1) << 6) >> 4) << 4);
        CCharacter_Initialize(MenuCharaFrame);
        menuExCashBuffer().base = base;
        menuExCashBuffer().size = 53120;
        menuExCashBuffer().used = 0;
        CCharacter_LoadPackData2(MenuCharaFrame, readBGFile->data, name, MenuExCashBuffer, MenuExCashBuffer, 0);
        mapMovePos().z = 0.0f;
        mapMovePos().y = 0.0f;
        mapMovePos().x = 0.0f;
        mapMovePos().w = 1.0f;
        CCharacter_SetPosition(MenuCharaFrame, mapo);
        menuCharaFrame().motionNo = 0;
        menuCharaFrame().motionFlags = 2;
        menuCharaFrame().motionOverride = -1.0f;
        w.worldMapFrame = CFrame_SearchFrame(menuCharaFrame().rootFrame, TownOrDngPos + w.menuMove.map).address;
        return 1;
    }

    // int WorldMapMoveKey(): the world map's frame: its keys; 1.
    DC_FUNCTION(0x20a860, "WorldMapMoveKey__Fv", void, WorldMapMoveKey, ())
    {
        Frame<0x30> frame;
        Pointer<IntPoint> nearWorldPos2(frame + 0x28);
        World &w = world();
        *nearWorldPos2 = {fptosi(w.sysCur.x), fptosi(w.sysCur.y)};
        int n = 0;
        if (CGamePad_Down(GamePad, 4096))
            n = 1;
        if (CGamePad_Down(GamePad, 16384))
            n = n | 2;
        if (CGamePad_Down(GamePad, 8192))
            n = n | 8;
        if (CGamePad_Down(GamePad, 32768))
            n = n | 4;
        if (n <= 0)
            return;
        int nearWorldPos = GetNearWorldPos(n, nearWorldPos2);
        if (nearWorldPos >= 16)
            return;
        if (nearWorldPos < 0)
            return;
        w.worldMapEntry = TownOrDngPos + nearWorldPos;
        w.menuMove.map = nearWorldPos;
        w.worldMapFrame = CFrame_SearchFrame(menuCharaFrame().rootFrame, TownOrDngPos + w.menuMove.map).address;
    }

    // void DrawMapCheck(int): the world map's places' marks drawn (16).
    DC_FUNCTION(0x20a9b0, "DrawMapCheck__Fi", void, DrawMapCheck, (int a0))
    {
        Frame<0xa0> frame;
        Pointer<DrawMapCheckFrame> drawMapCheckFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<IntRect> intRect2(frame + 0x80);
        World &w = world();
        copyBlock(AddressOf(drawMapCheckFrame, markOffsets[0]), 0x293860, 64, 16);
        *intRect = {0, 0, 16, 15};
        *intRect2 = {0, 104, 21, 21};
        for (int markOffset = 0; turn(markOffset < 16); markOffset++)
        {
            if ((TownOrDngPos + markOffset).address && TownOrDngPos[markOffset].open > 0)
            {
                Pointer<CFrame> frame2 = CFrame_SearchFrame(menuCharaFrame().rootFrame, TownOrDngPos + markOffset);
                if (frame2)
                {
                    Get3DPosTo2DPos(frame2, AddressOf(drawMapCheckFrame, screenPos));
                    intRect->x = drawMapCheckFrame->screenPos.x + drawMapCheckFrame->markOffsets[markOffset].x;
                    intRect->y = drawMapCheckFrame->screenPos.y + drawMapCheckFrame->markOffsets[markOffset].y;
                    intRect2->x = 0;
                    if (w.menuMove.mapHalf == markOffset)
                        intRect2->x += 20;
                    DrawMenu2DSprite(w.worldMapTexture, intRect, intRect2, 128);
                }
            }
        }
    }

    // GetTownOrDngPos(): it calls MenuWorldTrans, CCharacter::SetScale, CCharacter::SetPosition, CCamera::SetRef,
    // CCamera::SetPos, GetVisitInfo, CFrame::SearchFrame, printf and others.
    DC_FUNCTION(0x208310, "GetTownOrDngPos__Fv", void, GetTownOrDngPos, ())
    {
        Frame<0x60> frame;
        Pointer<GetTownOrDngPosFrame> getTownOrDngPosFrame(frame + 0x0);
        Pointer<FVector> ref(frame + 0x30);
        Pointer<FVector> pos(frame + 0x40);
        MenuWorldTrans(MenuCamera);
        CCharacter_SetScale2(MenuCharaFrame, 2.2f, 2.2f, 2.2f);
        CCharacter_SetPosition(MenuCharaFrame, mapo);
        copyBytes(ref, 0x2936e0, 32);
        CCamera_SetRef(MenuCamera, ref);
        CCamera_SetPos(MenuCamera, pos);
        for (int map = 0; turn(map < 16); map++)
        {
            if ((TownOrDngPos + map).address)
            {
                if (!GetVisitInfo(map, world().menuMove.mode))
                    TownOrDngPos[map].open = -1;
                else
                    TownOrDngPos[map].open = 1;
                Pointer<CFrame> frame2 = CFrame_SearchFrame(menuCharaFrame().rootFrame, TownOrDngPos + map);
                if (!frame2)
                    printf(0x29dc30 /* "%d is NULL nothing\n" */, map);
                else
                {
                    Get3DPosTo2DPos(frame2, AddressOf(getTownOrDngPosFrame, screen[0]));
                    TownOrDngPos[map].x = getTownOrDngPosFrame->screen[0] - 4;
                    TownOrDngPos[map].y = getTownOrDngPosFrame->screen[1] - 42;
                }
            }
        }
    }

    // StartLoadWorldMap(int, ...): it calls GetPathReadDifferntLang, strcat, StartReadBG, LoadFileBG.
    DC_FUNCTION(0x209f80, "StartLoadWorldMap__FiP1", void, StartLoadWorldMap, (int loadedMap, int dest))
    {
        Frame<0x90> frame;
        Pointer<char> path(frame + 0x30);
        Pointer<uint32_t> values(frame + 0x70);
        Pointer<uint8_t> size(frame + 0x8c);
        if (loadedMap < 0)
            return;
        if (loadedMap >= 6)
            return;
        GetPathReadDifferntLang(path);
        strcat(path, 0x29dd00 /* "map/" */);
        uint64_t pack45 = worldMapPacks().pack45;
        copyBytes(values, 0x2937c0, 16);
        *Pointer<uint64_t>(values.address + 16) = pack45;
        strcat(path, values[loadedMap]);
        StartReadBG();
        LoadFileBG(path, dest, size);
    }

    // LocalDrawWorldMap(): it calls CCharacter::SetScale, CCharacter::SetPosition, CCharacter::Step, CCharacter::Draw.
    DC_FUNCTION(0x20a370, "LocalDrawWorldMap__Fv", void, LocalDrawWorldMap, ())
    {
        CCharacter_SetScale2(MenuCharaFrame, 2.2f, 2.2f, 2.2f);
        CCharacter_SetPosition(MenuCharaFrame, mapo);
        CCharacter_Step(MenuCharaFrame);
        CCharacter_Draw(MenuCharaFrame);
    }

    // DrawWorldMap(int): it calls MenuTextureReload, MenuPolygonDraw.
    DC_FUNCTION(0x20a3e0, "DrawWorldMap__Fi", void, DrawWorldMap, (int alpha))
    {
        MenuTextureReload(world().menuMove.argument);
        MenuPolygonDraw(alpha, 0x20a370);
    }

    // MenuDataSwap(MAP_JUMP_COMPARE *, MAP_JUMP_COMPARE *): it calls memcpy.
    DC_FUNCTION(0x20a430, "MenuDataSwap__FP16MAP_JUMP_COMPAREP16MAP_JUMP_COMPARE", void, MenuDataSwap, (Pointer<MapJumpCompare> mapJumpCompare, Pointer<MapJumpCompare> mapJumpCompare2))
    {
        Frame<0x50> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        memcpy(bytes, mapJumpCompare, 20);
        memcpy(mapJumpCompare, mapJumpCompare2, 20);
        memcpy(mapJumpCompare2, bytes, 20);
    }

    // GetNearWorldPos(int, int *): a leaf (no calls).
    DC_FUNCTION(0x20a4a0, "GetNearWorldPos__FiPi", int, GetNearWorldPos, (int a0, Pointer<int> a1))
    {
        Frame<0x1d0> frame;
        Pointer<MapJumpCompare> mapJumpCompare(frame + 0x90);
        World &w = world();
        if (!a0)
            return -1;
        int map = w.menuMove.map;
        Float f = 0.0f;
        Float f2 = 0.0f;
        int n = a0 & 1;
        if (n)
            f2 = -1.0f;
        int n2 = a0 & 2;
        if (n2)
            f2 += 1.0f;
        int n3 = a0 & 8;
        if (n3)
            f = 1.0f;
        int n4 = a0 & 4;
        if (n4)
            f -= 1.0f;
        Float dptofp2 = dptofp(sqrt(fptodp(f * f + f2 * f2)));
        if (0.0f != dptofp2)
            f /= dptofp2;
        if (0.0f != dptofp2)
            f2 /= dptofp2;
        for (int place = 0; turn(place < 16); place++)
        {
            mapJumpCompare[place].place = place;
            if (TownOrDngPos[place].open > 0 && place != w.menuMove.map)
                mapJumpCompare[place].usable = 1;
            else
                mapJumpCompare[place].usable = 0;
            mapJumpCompare[place].dx = TownOrDngPos[place].x - TownOrDngPos[map].x;
            mapJumpCompare[place].dy = TownOrDngPos[place].y - TownOrDngPos[map].y;
            int dx = mapJumpCompare[place].dx;
            int dy = mapJumpCompare[place].dy;
            mapJumpCompare[place].distance2 = dx * dx + dy * dy;
            Float dptofp3 = dptofp(sqrt(litodp(mapJumpCompare[place].distance2)));
            Float dx2 = Float(mapJumpCompare[place].dx);
            Float dy2 = Float(mapJumpCompare[place].dy);
            if (0.0f != dptofp3)
            {
                dx2 /= dptofp3;
                dy2 /= dptofp3;
            }
            mapJumpCompare[place].score = dx2 * f + dy2 * f2;
        }
        int i = 0;
        while (turn(i < 16))
        {
            int i2;
            for (i2 = i + 1; turn(i2 < 16); i2++)
            {
                if (mapJumpCompare[i].score < mapJumpCompare[i2].score)
                    break;
            }
            if (i2 < 16)
            {
                MenuDataSwap(mapJumpCompare + i, mapJumpCompare + i2);
                continue;
            }
            i++;
        }
        int place = -1;
        int n5 = 600000;
        for (int i2 = 0; turn(i2 < 16); i2++)
        {
            if (mapJumpCompare[i2].usable > 0 && (!n || mapJumpCompare[i2].dy < 0) && (!n2 || mapJumpCompare[i2].dy > 0) && (!n3 || mapJumpCompare[i2].dx > 0) && (!n4 || mapJumpCompare[i2].dx < 0))
            {
                int distance2 = mapJumpCompare[i2].distance2;
                if (distance2 < n5)
                {
                    place = mapJumpCompare[i2].place;
                    n5 = distance2;
                }
            }
        }
        return place;
    }
}
