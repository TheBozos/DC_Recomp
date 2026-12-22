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
    DC_FUNCTION(0x207ef0, "InitMenuMove__FiiP1", void, InitMenuMove, (int mode2, int arg, int buffer2))
    {
        World &w = world();
        Pointer<CSaveData> configData;
        int n = arg;
        int n2 = buffer2;
        w.menuSaveData = w.saveDataPtr.address;
        w.menuMove.mode = mode2;
        if (mode2 != 10)
        {
            if (mode2 != 1)
            {
                if (mode2 != 5)
                {
                    if (mode2 != 2 && mode2)
                        goto L1;
                    // From the town: the first map, the cursor on it.
                    w.mapEscape = 0;
                    w.menuMove.map = 1;
                    w.menuMove.message = 1;
                    ClsMes_Preset(CommonMenuMes3, 1);
                    commonMenuMes3().maxRows = 3;
                    commonMenuMes3().anchorMode = -1;
                    int map2 = w.menuMove.map;
                    w.sysCur.y = Float(map2 * 26 + 174);
                    w.worldMapFrame = 0;
                    w.worldMapTexture = 0;
                    goto L1;
                }
                w.menuUserStatus = Pointer<CDngStatusData>(CSaveData_GetDngStatus(w.menuSaveData));
                w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29db68 /* "stayfram" */, -1);
                CGamePad_MenuModeOn(GamePad, 120);
                arg = 61440;
                buffer2 = 30;
                CGamePad_SetAutoRepeat(GamePad, 61440, 30, 5);
            }
            // The world map: the game cleared (the config's + 0x38) opens the demon shaft once its map is visited.
            Pointer<CSaveData> configData2(CSaveData_GetConfigData(w.saveDataPtr));
            if (configData2->config14)
            {
                arg = menuGrobalMapNoTbl().mapNos[13];
                buffer2 = 0;
                if (CSaveData_VisitMap(w.saveDataPtr, arg, 0) > 0)
                {
                    printf(int(0x29db78 /* "clear!!!!\n" */), arg, 0);
                    if (!CSaveData_VisitMap(w.saveDataPtr, menuGrobalMapNoTbl().mapNos[15] > 0 ^ 1, 0))
                        goto L2;
                    int mapNos = menuGrobalMapNoTbl().mapNos[15];
                    CSaveData_VisitMap(w.saveDataPtr, mapNos, 1);
                    printf(int(0x29db90 /* "demon shaft On!!!!!\n" */), mapNos, 1);
                    goto L2;
                }
            }
            configData = Pointer<CSaveData>(CSaveData_GetConfigData(w.saveDataPtr));
            if (!configData->config14)
                printf(int(0x29dba8 /* "not clear \n" */), arg, buffer2);
            if (CSaveData_QuestDungeon(w.saveDataPtr, 5, 0) <= 0)
                printf(int(0x29dbc0 /* "not toki no kairou\n" */), 5, 0);
        L2:
            printf(int(0x29dbd8 /* "MapNo = %d\n" */), int(w.mapNo));
            w.mapEscape = -1;
            w.menuMove.map = MapNoTransFunc(w.mapNo);
            w.menuMove.mapHalf = w.menuMove.map;
            w.menuMove.loadedMap = IsLoadMapNo();
            printf(int(0x29dbf0 /* "Now select map = %d\n" */), int(w.menuMove.map));
            printf(int(0x29dc10 /* "Now Load MapNo = %d\n" */), int(w.menuMove.loadedMap));
            w.worldMapEntry = TownOrDngPos + w.menuMove.map;
            w.menuMove.argument = n;
            int menuCalcBufAlignment = MenuCalcBufAlignment(n2);
            w.menuMove.speed = 15;
            StartLoadWorldMap(w.menuMove.loadedMap, menuCalcBufAlignment);
            if (mode2 == 5)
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
            int map2 = w.menuMove.map;
            w.sysCur.y = Float(map2 * 26 + 174);
        }
    L1:
        w.menuMove.step = 1;
        w.menuMove.frames = 1;
        commonMenuMes2().mesId = -1;
        commonMenuMes3().mesId = -1;
    }

    // int GetVisitInfo(int map, int flag): a town (its entry at 0x2935A0, less 200 past it) visited (VisitMap; the
    // story flag's 1 or 5 with the town's map 1 makes it 1), or a dungeon reached (QuestDungeon).
    DC_FUNCTION(0x20ab00, "GetVisitInfo__Fii", int, GetVisitInfo, (int map2, int flag2))
    {
        World &w = world();
        static constexpr uint32_t kTowns[] = {15, 13, 11, 10, 8, 7, 5, 4, 2};
        int mapNos = g_MenuGrobalMapNoTbl->mapNos[map2];
        if (mapNos >= 200)
            mapNos -= 200;
        bool c = false;
        for (uint32_t n = 0; n < 9 && !c; n++)
            c = uint64_t(map2) == uint64_t(kTowns[int(n)]);
        int n;
        if (c || !map2)
            n = 0;
        else
            n = 1;
        if (n)
            return CSaveData_QuestDungeon(w.menuSaveData, mapNos, 0);
        int visitMap = CSaveData_VisitMap(w.menuSaveData, mapNos, 0);
        int nowGetGameFlagForBtlMenu = NowGetGameFlagForBtlMenu(flag2);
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
        World &w = world();
        int n = -1;
        int i = 0x2938a0;
        int i2 = frame + 0x30;
        int i3 = 5;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        for (int i4 = 0; turn(i4 < 80); i4++)
        {
            if (CSaveData_VisitMap(w.menuSaveData, i4, 0))
            {
                int townMaps = Pointer<IsLoadMapNoFrame>(i4 + (frame + 0))->townMaps[0];
                if (n < townMaps)
                    n = townMaps;
            }
        }
        int n2 = int16_t(*Pointer<uint16_t>(0x2a20cc));
        *Pointer<uint32_t>(frame + 0x88) = *Pointer<uint32_t>(0x2a20c8);
        *Pointer<uint16_t>(frame + 0x88 + 4) = n2;
        for (int i4 = 1; turn(i4 < 6); i4++)
        {
            if (CSaveData_QuestDungeon(w.menuSaveData, i4, 0))
            {
                int dungeonMaps = Element(IsLoadMapNoFrame, dungeonMaps, i4 + (frame + 0) + 135);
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
        Pointer<FVector> vector(frame + 0x60);
        World &w = world();
        int n = 1;
        int n2 = 0;
        int mesId = commonMenuMes3().mesId;
        int n3 = 0;
        int step2 = w.menuMove.step;
        if (uint32_t(step2) < 8)
        {
            jumpTable();
            switch (step2)
            {
            case 0:
            {
                int map2 = w.menuMove.map;
                int mode2 = w.menuMove.mode;
                if (mode2 != 5 && mode2 != 1)
                {
                    if (mode2 == 2 || mode2 == 10 || !mode2)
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
                            n2 = 1;
                            if (!w.menuMove.map)
                            {
                                n = 0;
                                int mode3 = w.menuMove.mode;
                                if (mode3 != 2)
                                {
                                    if (mode3 != 10)
                                    {
                                        if (!mode3)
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
                                                int n4 = money >> 1;
                                                if (money - n4 >= 65535)
                                                    menuUserStatus->money = 65535;
                                                else
                                                    menuUserStatus->money = money + (0 - n4);
                                            }
                                            w.mapEscape = 1;
                                        }
                                    }
                                    else
                                        w.mapEscape = 200;
                                }
                                else
                                {
                                    SetInteriorOutFlag(1);
                                    w.battleEffectCount = 0.0f;
                                    w.menuMove.step = 7;
                                    w.menuMove.frames = 0;
                                    n = 1;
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
                        int mode3 = w.menuMove.mode;
                        if (mode3 != 2)
                        {
                            if (mode3 != 10)
                            {
                                if (!mode3)
                                {
                                    int escapeDungeonMode = EscapeDungeonMode();
                                    int n4 = int16_t(*Pointer<uint16_t>(0x2a20bc));
                                    *Pointer<uint32_t>(frame + 0xc8) = *Pointer<uint32_t>(0x2a20b8);
                                    *Pointer<uint16_t>(frame + 0xc8 + 4) = n4;
                                    mesId = int16_t(*Pointer<uint16_t>(escapeDungeonMode * 2 + menuMoveKeyFrame.address + 200));
                                }
                            }
                            else
                                mesId = 310;
                        }
                        else
                            mesId = 311;
                    }
                }
                else
                {
                    WorldMapMoveKey();
                    if (w.menuMove.map < 0)
                        w.menuMove.map = 4;
                    if (CGamePad_Down(GamePad, 64))
                    {
                        n2 = 1;
                        w.mapEscape = g_MenuGrobalMapNoTbl->mapNos[w.menuMove.map];
                        if (w.menuMove.mode != 5 && w.mapNo == w.mapEscape)
                        {
                            n = 1;
                            ComMenuSePlay(2);
                        }
                        else
                        {
                            ComMenuSePlay(1);
                            w.menuMove.step = 3;
                            *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x293700);
                            CFrame_GetWorldPosition(w.worldMapFrame, vector, frame + 0x70);
                            mapMoveStep().x = -vector->x / 15.0f;
                            mapMoveStep().y = -vector->y / 15.0f;
                            mapMoveStep().z = 2.4f;
                        }
                    }
                    mesId = 312;
                }
                if (map2 != w.menuMove.map)
                    ComMenuSePlay(0);
                if (!n2 && CGamePad_Down(GamePad, 32))
                {
                    int mode3 = w.menuMove.mode;
                    if (mode3 != 2)
                    {
                        if (mode3 != 10 && mode3 != 1)
                        {
                            if (mode3 != 5 && !mode3)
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
                int n4 = 1;
                int mode2 = w.menuMove.mode;
                if (mode2 != 5 && mode2 != 1)
                {
                    if (mode2 == 2 || mode2 == 10 || !mode2)
                        w.menuMove.message = 1;
                }
                else if (!w.menuMove.message)
                {
                    w.menuMove.message = LoadWorldMap();
                    if (w.menuMove.message)
                        ComMenuSePlay(155);
                    n4 = 0;
                }
                else
                {
                    n4 = 0;
                    if (menuCharaFrame().motionState == 3)
                    {
                        n4 = 1;
                        w.sysCur.x = 328.0f;
                        w.sysCur.y = 164.0f;
                        GetTownOrDngPos();
                    }
                }
                if (toFromSelect && w.menuMove.frames >= 21 && w.menuMove.message && n4)
                {
                    if (w.menuMove.mode != 5)
                        w.battleMenuFlag = 5;
                    w.menuMove.step = 0;
                    int mode3 = w.menuMove.mode;
                    if (mode3 == 1 || mode3 == 5)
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
                if (w.menuMove.mode == 5)
                    toFromSelect = 1;
                if (toFromSelect && w.menuMove.frames >= 21)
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
                int n4 = w.menuMove.map - 3;
                if (uint32_t(n4) < 11)
                {
                    jumpTable();
                    switch (n4)
                    {
                    case 2:
                    case 3:
                    case 9:
                        break;
                    default:
                        n3 = 314;
                        goto L1;
                    }
                }
                n3 = 313;
            L1:
                if (CGamePad_Down(GamePad, 64))
                {
                    w.mapEscape = g_MenuGrobalMapNoTbl->mapNos[w.menuMove.map];
                    int mapNo = w.mapNo;
                    if (mapNo != w.mapEscape)
                    {
                        n = 0;
                        ComMenuSePlay(1);
                    }
                    else if (w.menuMove.mode == 5)
                    {
                        n = 0;
                        w.mapEscape = mapNo;
                    }
                    else
                    {
                        n = 1;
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
                    n = 0;
                }
                break;
            }
        }
        int i = 0x293710;
        int i2 = frame + 0x80;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        int n4 = menuMoveKeyFrame->mapNumbers[w.menuMove.map] + 10;
        if (mesId == 312 && commonMenuMes3().textVars[0] != n4)
        {
            commonMenuMes3().textVars[0] = n4;
            commonMenuMes3().mesId = -1;
        }
        if (uint32_t(n3 - 313) < 2 && commonMenuMes2().textVars[0] != n4)
        {
            commonMenuMes2().textVars[0] = n4;
            GetMsgLengthMenu(CommonMenuMes2, n4);
            n3 = 314;
            commonMenuMes2().textVars[0] = n4;
            commonMenuMes2().mesId = -1;
        }
        if (commonMenuMes3().mesId != mesId)
            ClsMes_MakeMesWin(CommonMenuMes3, mesId);
        if (commonMenuMes2().mesId == n3)
            return n;
        ClsMes_MakeMesWin(CommonMenuMes2, n3);
        return n;
    }

    // void DrawMenuMove(): the world map drawn: its texture, the places, the marker, the names.
    DC_FUNCTION(0x208ff0, "DrawMenuMove__Fv", void, DrawMenuMove, ())
    {
        Frame<0x120> frame;
        Pointer<DrawMenuMoveFrame> drawMenuMoveFrame(frame + 0x0);
        Pointer<MesWinSize> mesWinSize(frame + 0x80);
        Pointer<IntRect> intRect(frame + 0xd0);
        Pointer<IntRect> intRect2(frame + 0xe0);
        Pointer<IntRect> intRect3(frame + 0xf0);
        World &w = world();
        if (w.menuMove.mode == 5)
        {
            MenuWorldTrans(MenuCamera);
            FrameImageDraw(64, 128);
        }
        BtlMenuTexBlockEnter();
        int n = 128;
        int step2 = w.menuMove.step;
        if (step2 != 2)
        {
            if (step2 == 1)
            {
                int frames = w.menuMove.frames;
                n = frames * 6;
            }
        }
        else
            n = 128 - (w.menuMove.frames << 3);
        if (n >= 129)
            n = 128;
        if (n < 0)
            n = 0;
        Float f2 = 4.0f;
        int mode2 = w.menuMove.mode;
        int x4 = 0;
        int y4 = 0;
        if (mode2 != 1 && mode2 != 5)
        {
            if (mode2 != 10 && mode2 != 2)
            {
                if (!mode2)
                {
                    DrawEscapeItem(50, 320, n);
                    int n2 = 320 - (commonMenuMes3().cellW >> 1);
                    ClsMes_NeedMesWinWH(CommonMenuMes3, commonMenuMes3().mesId, mesWinSize);
                    commonMenuMes3().x = n2 - (mesWinSize->widthPx >> 1) + 10;
                    commonMenuMes3().y = 126;
                    commonMenuMes3().fitToText = 1;
                    if (w.menuMove.step == 2)
                        commonMenuMes3().fitToText = 0;
                    commonMenuMes3().alpha = n;
                    MenuTextureReload(w.battleMenuReadBlock);
                    DrawDngYesNoDialog(280, 220, n);
                    x4 = 246;
                    int map2 = w.menuMove.map;
                    y4 = map2 * 28 + 210;
                }
            }
            else
            {
                int n2 = 320 - (commonMenuMes3().cellW >> 1);
                ClsMes_NeedMesWinWH(CommonMenuMes3, commonMenuMes3().mesId, mesWinSize);
                int widthPx = mesWinSize->widthPx;
                commonMenuMes3().x = n2 - (widthPx >> 1) + 10;
                if (w.menuMove.mode == 10 && commonMenuMes3().mesId > 0 && widthPx >= 40)
                {
                    int heightPx = mesWinSize->heightPx;
                    if (heightPx < 201)
                    {
                        commonMenuMes3().y = 148;
                        MenuHelpWinDraw23(commonMenuMes3().x - 26, commonMenuMes3().y - 4, 8.0f + Float(widthPx), 2.0f + Float(heightPx), n, 0, 0, w.stayTexture);
                    }
                }
                if (w.menuMove.mode == 2 && commonMenuMes3().mesId > 0)
                {
                    int widthPx2 = mesWinSize->widthPx;
                    if (widthPx2 >= 40)
                    {
                        int heightPx = mesWinSize->heightPx;
                        if (heightPx < 201)
                        {
                            commonMenuMes3().y = 146;
                            MenuHelpWinDraw23(commonMenuMes3().x - 26, commonMenuMes3().y - 4, 8.0f + Float(widthPx2), 2.0f + Float(heightPx), n, 0, 0, w.stayTexture);
                        }
                    }
                }
                commonMenuMes3().fitToText = 0;
                commonMenuMes3().alpha = n;
                MenuTextureReload(w.battleMenuReadBlock);
                DrawDngYesNoDialog(280, 216, n);
                x4 = 246;
                int map2 = w.menuMove.map;
                y4 = map2 * 28 + 210;
            }
        }
        else
        {
            Pointer<WorldMapPlace> worldMapEntry = w.worldMapEntry;
            if (worldMapEntry)
            {
                x4 = worldMapEntry->x;
                y4 = worldMapEntry->y;
            }
            else
            {
                int mapNoTransFunc = MapNoTransFunc(w.mapNo);
                int i = 0x293750;
                int i2 = frame + 0x90;
                int i3 = 3;
                do
                {
                    Quad quad = *Pointer<Quad>(i);
                    i += 16;
                    i3--;
                    *Pointer<Quad>(i2) = quad;
                    i2 += 16;
                } while (turn(i3 > 0));
                Float f3 = asFloat(*Pointer<uint32_t>(i + 8));
                *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
                *Pointer<uint32_t>(i2 + 8) = f3.bits;
                x4 = drawMenuMoveFrame->placeXY[mapNoTransFunc * 2];
                y4 = drawMenuMoveFrame->placeXY[mapNoTransFunc * 2 + 1];
                w.sysCur.x = Float(x4);
                w.sysCur.y = Float(y4);
            }
            f2 = 3.0f;
            int n2 = 128;
            if (w.menuMove.step == 2)
                n2 = n;
            if (w.menuMove.message && menuCharaFrame().rootFrame)
                DrawWorldMap(n2);
        }
        Float x5 = w.sysCur.x;
        w.sysCur.x = x5 + (Float(x4) - x5) / f2;
        Float y5 = w.sysCur.y;
        w.sysCur.y = y5 + (Float(y4) - y5) / f2;
        int n2 = 1;
        int mode3 = w.menuMove.mode;
        if (mode3 == 5 || mode3 == 1)
        {
            if (Float(abs(fptosi(w.sysCur.x - Float(x4)))) > 4.0f && Float(abs(fptosi(w.sysCur.y - Float(y4)))) > 4.0f)
                n2 = 0;
            int step3 = w.menuMove.step;
            if (step3 != 4 || step3 != 2)
                commonMenuMes3().fitToText = 0;
        }
        int n3 = x4 + 26;
        int n4 = y4 - 2;
        Float f3 = 1.0f;
        int mode4 = w.menuMove.mode;
        if (mode4 != 5 && mode4 != 1)
        {
            if (mode4 == 2 || mode4 == 10 || !mode4)
                f3 = 98.0f;
        }
        else
        {
            GetMenuLangFlag();
            f3 = Float(ClsMes_GetMesWidth_system(CommonMenuMes3, commonMenuMes3().textVars[0]));
            uint64_t litodp2 = litodp(x4);
            commonMenuMes3().x = dptoli(dpsub(litodp2, dpdiv(fptodp(f3), 0x4000000000000000)));
            commonMenuMes3().y = y4 - 34;
        }
        int fptosi2 = fptosi(w.sysCur.x);
        int fptosi3 = fptosi(w.sysCur.y);
        int step3 = w.menuMove.step;
        if (step3 != 4)
        {
            if (step3 != 2 && step3 != 1 && !step3)
            {
                int mode5 = w.menuMove.mode;
                if (mode5 != 5 && mode5 != 1)
                {
                    if (mode5 == 2 || mode5 == 10 || !mode5)
                    {
                        int fptosi4 = fptosi(f3);
                        DrawMenuWaku(Float(n3), Float(n4), fptosi4, 26, 0, w.stayTexture, 128);
                        DrawMenuObjectVibe(fptosi2, fptosi3, 1, 64);
                    }
                }
                else
                {
                    MenuTextureReload(w.menuMove.argument);
                    DrawMapCheck(128);
                    intRect->x = 224;
                    intRect->y = 0;
                    intRect->w = 32;
                    intRect->h = 32;
                    DrawObjectVibe(fptosi2 + 2, fptosi3 + 2, w.worldMapTexture, intRect, 10, 80);
                    DrawObjectVibe(fptosi2, fptosi3, w.worldMapTexture, intRect, 128, 128);
                    commonMenuMes3().fitToText = 0;
                    MenuHelpWinDraw23(commonMenuMes3().x - 24, commonMenuMes3().y - 14, 1.0f + f3, 0.0f, 128, 0, 0, w.stayTexture);
                }
            }
        }
        else
            MenuHelpWinDraw23(commonMenuMes3().x - 24, commonMenuMes3().y - 14, 1.0f + f3, 0.0f, 128, 0, 0, w.stayTexture);
        MenuTextureReload(commonMenuMes3().fontTexture);
        if (n2)
        {
            int step4 = w.menuMove.step;
            if (step4 != 4 || step4 != 2)
            {
                if (step4 != 6)
                {
                    if (step4 == 3)
                    {
                        int frames = w.menuMove.frames;
                        n = 128 - frames * 10;
                    }
                }
                else
                {
                    int frames = w.menuMove.frames;
                    n = frames * 6;
                }
                if (n < 0)
                    n = 0;
                if (n >= 129)
                    n = 128;
                commonMenuMes3().alpha = n;
                ClsMes_Step(CommonMenuMes3);
                ClsMes_DrawMesWin(CommonMenuMes3);
            }
        }
        if (w.menuMove.step == 4)
        {
            GetMainMenuRightHelpWinLangOffset(frame + 0x108, frame + 0x10c, frame + 0x110, frame + 0x114);
            if (GetMenuLangFlag() > 0)
            {
                drawMenuMoveFrame->helpX -= 12.0f;
                drawMenuMoveFrame->helpW = 1.2f + drawMenuMoveFrame->helpW;
            }
            int fptosi4 = fptosi(drawMenuMoveFrame->helpX);
            int fptosi5 = fptosi(drawMenuMoveFrame->helpY);
            MenuHelpWinDraw(fptosi4, fptosi5, drawMenuMoveFrame->helpW, drawMenuMoveFrame->helpH, 128);
            GetMainMenuRightHelpMsgLangOffset(frame + 0x118, frame + 0x11c);
            commonMenuMes2().x = fptosi(drawMenuMoveFrame->helpX + Float(drawMenuMoveFrame->msgX));
            commonMenuMes2().y = fptosi(drawMenuMoveFrame->helpY + Float(drawMenuMoveFrame->msgY));
            ClsMes_Step(CommonMenuMes2);
            ClsMes_DrawMesWin(CommonMenuMes2);
        }
        if (w.menuMove.mode == 5)
        {
            MenuTextureReload(w.menuMove.argument);
            int n5 = 216;
            if (GetMenuLangFlag() > 0)
                n5 = 222;
            intRect3->x = 0;
            intRect3->y = 0;
            intRect3->w = n5;
            intRect3->h = 40;
            intRect2->x = 60;
            intRect2->y = 40;
            intRect2->w = n5;
            intRect2->h = 40;
            DrawMenu2DSprite(w.worldMapTexture, intRect2, intRect3, 128);
        }
        if (w.menuMove.step == 7 && GetInteriorOutFlag())
        {
            int frames = w.menuMove.frames;
            int n5 = frames * 3;
            if (n5 >= 129)
                n5 = 128;
            AllFadeForMenu(n5);
        }
        int step4 = w.menuMove.step;
        if (step4 != 4 && step4)
            w.menuMove.frames++;
        else
            w.menuMove.frames = 0;
    }

    // int LoadWorldMap(): the world map's texture and marker loaded; 1 when done.
    DC_FUNCTION(0x20a040, "LoadWorldMap__Fv", int, LoadWorldMap, ())
    {
        Frame<0x100> frame;
        Pointer<TextureFileEntry> textureFileEntry(frame + 0xb0);
        Pointer<TextureFileEntry> textureFileEntry2(frame + 0xbc);
        Pointer<TextureFileEntry> textureFileEntry3(frame + 0xc8);
        Pointer<TextureFileEntry> textureFileEntry4(frame + 0xd4);
        World &w = world();
        if (ReadBGSync())
            return 0;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        Quad quad = *Pointer<Quad>(0x2937f0);
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x2937e0 /* "w_map_1%d.img" */);
        *Pointer<Quad>(frame + 0x30 + 16) = quad;
        Quad quad2 = *Pointer<Quad>(0x293810);
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x293800 /* "w_map1%d.cfg" */);
        *Pointer<Quad>(frame + 0x50 + 16) = quad2;
        sprintf(int(frame + 0x70), int(frame + 0x30), int(w.menuMove.loadedMap + 1));
        sprintf(int(frame + 0x90), int(frame + 0x50), int(w.menuMove.loadedMap + 1));
        int i = 0x293820;
        int i2 = textureFileEntry.address;
        int i3 = 3;
        do
        {
            Quad quad3 = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad3;
            i2 += 16;
        } while (turn(i3 > 0));
        Float f2 = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f2.bits;
        int argument = w.menuMove.argument;
        textureFileEntry->slot = argument;
        textureFileEntry2->slot = argument;
        textureFileEntry3->slot = argument;
        textureFileEntry4->slot = argument;
        textureFileEntry2->name = GetPackFile2(readBGFile->data, 0x29dd30 /* "w_map_02.img" */, 0);
        textureFileEntry3->name = GetPackFile2(readBGFile->data, frame + 0x70, 0);
        textureFileEntry4->name = GetPackFile2(readBGFile->data, 0x29dd40 /* "menumove.img" */, 0);
        CTextureManager_DeleteTextureBlock(TexManager, w.menuMove.argument);
        *Pointer<uint64_t>(frame + 0xf8) = *Pointer<uint64_t>(0x2a20c0);
        *Pointer<uint32_t>(frame + 0xf8) = w.menuMove.argument;
        MenuTextureDelete(frame + 0xf8);
        CTextureManager_CleanUpTextureList(TexManager);
        BtlMenuTexBlockEnter();
        CTextureManager_LoadTextureBlockEX(TexManager, -1, textureFileEntry);
        w.worldMapTexture = CTextureManager_GetTexture2(TexManager, 0x29dd50 /* "menumove" */, -1);
        if (w.menuMove.mode == 5)
            InitMenuMesSet(5, GetPackFile2(readBGFile->data, 0x29d5b8 /* "allmenu.mes" */, 0));
        int n = readBGFile->data + (((((readBGFile->size >> 6) + 1) << 6) >> 4) << 4);
        CCharacter_Initialize(MenuCharaFrame);
        menuExCashBuffer().base = n;
        menuExCashBuffer().size = 53120;
        menuExCashBuffer().used = 0;
        CCharacter_LoadPackData2(MenuCharaFrame, readBGFile->data, frame + 0x90, MenuExCashBuffer, MenuExCashBuffer, 0);
        mapMovePos().z = 0.0f;
        mapMovePos().y = 0.0f;
        mapMovePos().x = 0.0f;
        mapMovePos().w = 1.0f;
        CCharacter_SetPosition(MenuCharaFrame, mapo);
        menuCharaFrame().motionNo = 0;
        menuCharaFrame().motionFlags = 2;
        menuCharaFrame().motionOverride = -1.0f;
        w.worldMapFrame = CFrame_SearchFrame(menuCharaFrame().rootFrame, TownOrDngPos + w.menuMove.map);
        return 1;
    }

    // int WorldMapMoveKey(): the world map's frame: its keys; 1.
    DC_FUNCTION(0x20a860, "WorldMapMoveKey__Fv", void, WorldMapMoveKey, ())
    {
        Frame<0x30> frame;
        Pointer<IntPoint> intPoint(frame + 0x28);
        World &w = world();
        intPoint->x = fptosi(w.sysCur.x);
        intPoint->y = fptosi(w.sysCur.y);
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
        int nearWorldPos = GetNearWorldPos(n, intPoint);
        if (nearWorldPos >= 16)
            return;
        if (nearWorldPos < 0)
            return;
        w.worldMapEntry = TownOrDngPos + nearWorldPos;
        w.menuMove.map = nearWorldPos;
        w.worldMapFrame = CFrame_SearchFrame(menuCharaFrame().rootFrame, TownOrDngPos + w.menuMove.map);
    }

    // void DrawMapCheck(int): the world map's places' marks drawn (16).
    DC_FUNCTION(0x20a9b0, "DrawMapCheck__Fi", void, DrawMapCheck, (int a0))
    {
        Frame<0xa0> frame;
        Pointer<DrawMapCheckFrame> drawMapCheckFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<IntRect> intRect2(frame + 0x80);
        World &w = world();
        int i = 0x293860;
        int i2 = frame + 0x30;
        int i3 = 4;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        intRect->x = 0;
        intRect->y = 0;
        intRect->w = 16;
        intRect->h = 15;
        intRect2->x = 0;
        intRect2->y = 104;
        intRect2->w = 21;
        intRect2->h = 21;
        for (int i4 = 0; turn(i4 < 16); i4++)
        {
            if ((TownOrDngPos + i4).address && TownOrDngPos[i4].open > 0)
            {
                int frame2 = CFrame_SearchFrame(menuCharaFrame().rootFrame, TownOrDngPos + i4);
                if (frame2)
                {
                    Get3DPosTo2DPos(frame2, frame + 0x98);
                    intRect->x = drawMapCheckFrame->screenPos.x + drawMapCheckFrame->markOffsets[i4].x;
                    intRect->y = drawMapCheckFrame->screenPos.y + drawMapCheckFrame->markOffsets[i4].y;
                    intRect2->x = 0;
                    if (w.menuMove.mapHalf == i4)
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
        MenuWorldTrans(MenuCamera);
        CCharacter_SetScale2(MenuCharaFrame, 2.2f, 2.2f, 2.2f);
        CCharacter_SetPosition(MenuCharaFrame, mapo);
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x2936e0);
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x2936f0);
        CCamera_SetRef(MenuCamera, frame + 0x30);
        CCamera_SetPos(MenuCamera, frame + 0x40);
        for (int i = 0; turn(i < 16); i++)
        {
            if ((TownOrDngPos + i).address)
            {
                if (!GetVisitInfo(i, world().menuMove.mode))
                    TownOrDngPos[i].open = -1;
                else
                    TownOrDngPos[i].open = 1;
                int frame2 = CFrame_SearchFrame(menuCharaFrame().rootFrame, TownOrDngPos + i);
                if (!frame2)
                    printf(int(0x29dc30 /* "%d is NULL nothing\n" */), i);
                else
                {
                    Get3DPosTo2DPos(frame2, frame + 0x58);
                    TownOrDngPos[i].x = getTownOrDngPosFrame->screen[0] - 4;
                    TownOrDngPos[i].y = getTownOrDngPosFrame->screen[1] - 42;
                }
            }
        }
    }

    // StartLoadWorldMap(int, ...): it calls GetPathReadDifferntLang, strcat, StartReadBG, LoadFileBG.
    DC_FUNCTION(0x209f80, "StartLoadWorldMap__FiP1", void, StartLoadWorldMap, (int a0, int a1))
    {
        Frame<0x90> frame;
        if (a0 < 0)
            return;
        if (a0 >= 6)
            return;
        GetPathReadDifferntLang(frame + 0x30);
        strcat(frame + 0x30, 0x29dd00 /* "map/" */);
        uint64_t pack45 = worldMapPacks().pack45;
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x2937c0);
        *Pointer<uint64_t>(frame + 0x70 + 16) = pack45;
        strcat(frame + 0x30, *Pointer<uint32_t>(a0 * 4 + (frame + 0) + 112));
        StartReadBG();
        LoadFileBG(frame + 0x30, a1, frame + 0x8c);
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
    DC_FUNCTION(0x20a3e0, "DrawWorldMap__Fi", void, DrawWorldMap, (int a0))
    {
        MenuTextureReload(world().menuMove.argument);
        MenuPolygonDraw(a0, 0x20a370);
    }

    // MenuDataSwap(MAP_JUMP_COMPARE *, MAP_JUMP_COMPARE *): it calls memcpy.
    DC_FUNCTION(0x20a430, "MenuDataSwap__FP16MAP_JUMP_COMPAREP16MAP_JUMP_COMPARE", void, MenuDataSwap, (int a0, int a1))
    {
        Frame<0x50> frame;
        memcpy(frame + 0x30, a0, 20);
        memcpy(a0, a1, 20);
        memcpy(a1, frame + 0x30, 20);
    }

    // GetNearWorldPos(int, int *): a leaf (no calls).
    DC_FUNCTION(0x20a4a0, "GetNearWorldPos__FiPi", int, GetNearWorldPos, (int a0, int a1))
    {
        Frame<0x1d0> frame;
        World &w = world();
        if (!a0)
            return -1;
        Pointer<WorldMapPlace> worldMapPlace = TownOrDngPos + w.menuMove.map;
        Float f2 = 0.0f;
        Float f3 = 0.0f;
        int n = a0 & 1;
        if (n)
            f3 = Float(0.0f) - 1.0f;
        int n2 = a0 & 2;
        if (n2)
            f3 += 1.0f;
        int n3 = a0 & 8;
        if (n3)
            f2 = Float(0.0f) + 1.0f;
        int n4 = a0 & 4;
        if (n4)
            f2 -= 1.0f;
        Float dptofp2 = dptofp(sqrt(fptodp(f2 * f2 + f3 * f3)));
        if (0.0f != dptofp2)
            f2 /= dptofp2;
        if (0.0f != dptofp2)
            f3 /= dptofp2;
        for (int i = 0; turn(i < 16); i++)
        {
            Pointer<MapJumpCompare>(i * 20 + (frame + 0) + 144)->place = i;
            if (TownOrDngPos[i].open > 0 && i != w.menuMove.map)
                Pointer<MapJumpCompare>(i * 20 + (frame + 0) + 144)->usable = 1;
            else
                Pointer<MapJumpCompare>(i * 20 + (frame + 0) + 144)->usable = 0;
            Pointer<MapJumpCompare>(i * 20 + (frame + 0) + 144)->dx = TownOrDngPos[i].x - worldMapPlace->x;
            Pointer<MapJumpCompare>(i * 20 + (frame + 0) + 144)->dy = TownOrDngPos[i].y - worldMapPlace->y;
            int dx2 = Pointer<MapJumpCompare>(i * 20 + (frame + 0) + 144)->dx;
            int dy = Pointer<MapJumpCompare>(i * 20 + (frame + 0) + 144)->dy;
            Pointer<MapJumpCompare>(i * 20 + (frame + 0) + 144)->distance2 = dx2 * dx2 + dy * dy;
            Float dptofp3 = dptofp(sqrt(litodp(Pointer<MapJumpCompare>(i * 20 + (frame + 0) + 144)->distance2)));
            Float f4 = Float(Pointer<MapJumpCompare>(i * 20 + (frame + 0) + 144)->dx);
            Float f5 = Float(Pointer<MapJumpCompare>(i * 20 + (frame + 0) + 144)->dy);
            if (0.0f != dptofp3)
            {
                f4 /= dptofp3;
                f5 /= dptofp3;
            }
            Pointer<MapJumpCompare>(i * 20 + (frame + 0) + 144)->score = f4 * f2 + f5 * f3;
        }
        int i = 0;
        while (turn(i < 16))
        {
            int n5 = 0;
            for (int i2 = i + 1; turn(i2 < 16); i2++)
            {
                if (Pointer<MapJumpCompare>(i * 20 + (frame + 0) + 144)->score < Pointer<MapJumpCompare>(i2 * 20 + (frame + 0) + 144)->score)
                {
                    MenuDataSwap(i * 20 + (frame + 0) + 144, i2 * 20 + (frame + 0) + 144);
                    n5 = 1;
                    break;
                }
            }
            if (!n5)
                i++;
        }
        int place = -1;
        int n5 = 600000;
        for (int i2 = 0; turn(i2 < 16); i2++)
        {
            if (Pointer<MapJumpCompare>(i2 * 20 + (frame + 0) + 144)->usable > 0 && (!n || Pointer<MapJumpCompare>(i2 * 20 + (frame + 0) + 144)->dy < 0) && (!n2 || Pointer<MapJumpCompare>(i2 * 20 + (frame + 0) + 144)->dy > 0) && (!n3 || Pointer<MapJumpCompare>(i2 * 20 + (frame + 0) + 144)->dx > 0) && (!n4 || Pointer<MapJumpCompare>(i2 * 20 + (frame + 0) + 144)->dx < 0))
            {
                int distance2 = Pointer<MapJumpCompare>(i2 * 20 + (frame + 0) + 144)->distance2;
                if (distance2 < n5)
                {
                    place = Pointer<MapJumpCompare>(i2 * 20 + (frame + 0) + 144)->place;
                    n5 = distance2;
                }
            }
        }
        return place;
    }
}
