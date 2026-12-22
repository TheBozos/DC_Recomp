// The menus' map move (InitMenuMove): the move screen opened by its mode (0 / 2 from the town, 1 / 5 the world map
// with the dungeons visited and cleared checked, 10 the end): its cursor and message presets, the map the party is
// on (MapNoTransFunc) and the one whose map loads (IsLoadMapNo: the furthest visited town, or a dungeon), the map's
// table entry, the world map's load into the buffer (StartLoadWorldMap). GetVisitInfo says whether a map was
// visited (a town) or its dungeon reached (QuestDungeon), with the story flags for the two towns that need them.
// The save data they read (the menu's copy of saveDataPtr) left guest RAM for the native world (world.h:
// menuSaveData).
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        // The move screen's work (0x1D9EDB0..0x1D9EDCC) is the typed record world().menuMove (world.h: MenuMove).
        constexpr uint32_t kMes = 0x1da3b10, kPad = 0x1cbc540, kTextures = 0x1c75870;
        constexpr uint32_t kPrintf = 0x104698, kVisitMap = 0x158800, kQuestDungeon = 0x158870;
    }

    // void InitMenuMove(int mode, int arg, void *buffer). s0 the buffer, s1 arg, s2 mode.
    DC_FUNCTION(0x207ef0, "InitMenuMove__FiiP1", void, InitMenuMove, (int mode, int arg, int buffer))
    {
        World &w = world();
        int map, menuCalcBufAlignment, map2;
        Pointer<CSaveData> configData, configData2;
        w.menuSaveData = w.saveDataPtr;
        w.menuMove.mode = mode;
        if (mode != 10)
        {
            if (mode != 1)
            {
                if (mode != 5)
                {
                    if (mode != 2 && mode)
                        goto L1;
                    // From the town: the first map, the cursor on it.
                    w.mapEscape = 0;
                    w.menuMove.map = 1;
                    w.menuMove.message = 1;
                    ClsMes_Preset(kMes, 1);
                    commonMenuMes3().maxRows = 3;
                    commonMenuMes3().anchorMode = -1;
                    map = w.menuMove.map;
                    w.sysCur.y = Float((((((map << 1) + map) << 2) + map) << 1) + 174).bits;
                    w.worldMapFrame = 0;
                    w.worldMapTexture = 0;
                    goto L1;
                }
                w.menuUserStatus = CSaveData_GetDngStatus(w.menuSaveData);
                w.stayTexture = CTextureManager_GetTexture2(kTextures, 0x29db68 /* "stayfram" */, -1);
                CGamePad_MenuModeOn(kPad, 120);
                CGamePad_SetAutoRepeat(kPad, 61440, 30, 5);
            }
            // The world map: the game cleared (the config's + 0x38) opens the demon shaft once its map is visited.
            configData = Pointer<CSaveData>(CSaveData_GetConfigData(w.saveDataPtr));
            if (configData->config14 && CSaveData_VisitMap(w.saveDataPtr, int16_t(menuGrobalMapNoTbl().mapNos[13]), 0) > 0)
            {
                at_104698(0x29db78);
                if (CSaveData_VisitMap(w.saveDataPtr, int16_t(menuGrobalMapNoTbl().mapNos[15]) > 0 ^ 1, 0))
                {
                    CSaveData_VisitMap(w.saveDataPtr, int16_t(menuGrobalMapNoTbl().mapNos[15]), 1);
                    at_104698(0x29db90);
                }
            }
            else
            {
                configData2 = Pointer<CSaveData>(CSaveData_GetConfigData(w.saveDataPtr));
                if (!configData2->config14)
                    at_104698(0x29dba8);
                if (CSaveData_QuestDungeon(w.saveDataPtr, 5, 0) <= 0)
                    at_104698(0x29dbc0);
            }
            at_104698(0x29dbd8 /* "MapNo = %d\n" */);
            w.mapEscape = -1;
            w.menuMove.map = MapNoTransFunc(w.mapNo);
            w.menuMove.mapHalf = w.menuMove.map;
            w.menuMove.loadedMap = IsLoadMapNo();
            at_104698(0x29dbf0 /* "Now select map = %d\n" */);
            at_104698(0x29dc10 /* "Now Load MapNo = %d\n" */);
            w.worldMapEntry = (w.menuMove.map << 4) + 0x2935c0;
            w.menuMove.argument = arg;
            menuCalcBufAlignment = MenuCalcBufAlignment(buffer);
            w.menuMove.speed = 15;
            StartLoadWorldMap(w.menuMove.loadedMap, menuCalcBufAlignment);
            if (mode == 5)
            {
                do
                {
                } while (turn(ReadBGSync()));
            }
            w.menuMove.message = 0;
            ClsMes_Preset(kMes, 4);
            commonMenuMes3().maxRows = 1;
            w.worldMapFrame = 0;
        }
        else
        {
            // The end (mode 10): the first map, the cursor on it.
            w.menuMove.map = 1;
            w.mapEscape = -1;
            ClsMes_Preset(kMes, 1);
            commonMenuMes3().maxRows = 3;
            map2 = w.menuMove.map;
            w.sysCur.y = Float((((((map2 << 1) + map2) << 2) + map2) << 1) + 174).bits;
        }
    L1:
        w.menuMove.step = 1;
        w.menuMove.frames = 1;
        commonMenuMes2().mesId = -1;
        commonMenuMes3().mesId = -1;
    }

    // int GetVisitInfo(int map, int flag): a town (its entry at 0x2935A0, less 200 past it) visited (VisitMap; the
    // story flag's 1 or 5 with the town's map 1 makes it 1), or a dungeon reached (QuestDungeon).
    DC_ROUTINE(0x20ab00, "GetVisitInfo__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        static constexpr uint32_t kTowns[9] = {15, 13, 11, 10, 8, 7, 5, 4, 2};
        switch (call.from)
        {
        case 0x20abe4: goto visited;
        case 0x20abf4: goto flagged;
        case 0x20ac40: goto quested;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[3].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x2935a0u + r[3].uw[0]);
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(MenuGrobalMapNoTbl, mapNos, call.ram, r[2].uw[0])));
        r[2].ud[0] = sd(r[16].ud[0]) < 200 ? 1 : 0;
        if (r[2].ud[0] == 0)
            r[16].ud[0] = sx(r[16].uw[0] - 200);
        {
            bool town = false;
            for (uint32_t i = 0; i < 9 && !town; ++i)
            {
                r[2].ud[0] = kTowns[i];
                town = r[4].ud[0] == kTowns[i];
            }
            town = town || r[4].ud[0] == 0;
            if (town)
                r[2] = {};
            else
                r[2].ud[0] = 1;
        }
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(w.menuSaveData);
            r[5] = r[16];
            r[6] = {};
            if (call.callGuest(8, kQuestDungeon, 0x20ac40))
                return;
            goto quested;
        }
        r[4].ud[0] = sx(w.menuSaveData);
        r[5] = r[16];
        r[6] = {};
        if (call.callGuest(8, kVisitMap, 0x20abe4))
            return;
    visited:
        r[18] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x20bec0, 0x20abf4)) // NowGetGameFlagForBtlMenu
            return;
    flagged:
        r[3].ud[0] = 5;
        if (r[2].ud[0] != 5)
        {
            r[3].ud[0] = 1;
            if (r[2].ud[0] != 1)
                goto out;
        }
        r[2].ud[0] = 1;
        if (r[16].ud[0] == 1)
            r[18] = r[2];
        goto out;
    quested:
        r[18] = r[2];
    out:
        r[2] = r[18];
        call.close(0x40, saves);
    }
    DC_RESUMES(0x20ab00, 0x20abe4, 0x20abf4, 0x20ac40);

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
                int townMaps = int8_t(Pointer<IsLoadMapNoFrame>(i4 + (frame + 0))->townMaps[0]);
                if (n < townMaps)
                    n = townMaps;
            }
        }
        int n2 = frame + 0x88;
        int n3 = int16_t(*Pointer<uint16_t>(0x2a20cc));
        *Pointer<uint32_t>(n2) = *Pointer<uint32_t>(0x2a20c8);
        *Pointer<uint16_t>(n2 + 4) = n3;
        int i5 = 1;
        for (;;)
        {
            if (i5 >= 6)
                return n;
            loopTurned();
            if (CSaveData_QuestDungeon(w.menuSaveData, i5, 0))
            {
                int dungeonMaps = int8_t(Element(IsLoadMapNoFrame, dungeonMaps, uint32_t(i5 + (frame + 0) + 135)));
                if (n < dungeonMaps)
                    n = dungeonMaps;
            }
            i5++;
        }
    }

    // int MenuMoveKey(): the world map's keys: the place chosen (worldMapEntry), the marker moved; the choice or 0.
    DC_FUNCTION(0x208490, "MenuMoveKey__Fv", int, MenuMoveKey, ())
    {
        Frame<0xd0> frame;
        World &w = world();
        int n, n2, mesId, n3, step, map, mode, mode2, escapeDungeonMode, money;
        int n4, mode3, escapeDungeonMode2, n5, n6, n7, mode4, toFromSelect, n8, mode5;
        int mode6, toFromSelect2, i, n9, mapNo, i2, i3, i4, n10;
        Pointer<CDngStatusData> menuUserStatus;
        Quad quad;
        n = 1;
        n2 = 0;
        mesId = commonMenuMes3().mesId;
        n3 = 0;
        step = w.menuMove.step;
        if (uint32_t(step) < 8)
        {
            jumpTable();
            switch (step)
            {
            case 0:
                map = w.menuMove.map;
                mode = w.menuMove.mode;
                if (mode != 5 && mode != 1)
                {
                    if (mode == 2 || mode == 10 || !mode)
                    {
                        if (CGamePad_Down(0x1cbc540, 20480))
                        {
                            if (w.menuMove.map)
                                w.menuMove.map = 0;
                            else
                                w.menuMove.map = 1;
                        }
                        if (CGamePad_Down(0x1cbc540, 64))
                        {
                            n2 = 1;
                            if (!w.menuMove.map)
                            {
                                n = 0;
                                mode2 = w.menuMove.mode;
                                if (mode2 != 2)
                                {
                                    if (mode2 != 10)
                                    {
                                        if (!mode2)
                                        {
                                            CMonstorUnit_GetMonstorNum(w.nowMonstorUnit);
                                            escapeDungeonMode = EscapeDungeonMode();
                                            if (escapeDungeonMode)
                                            {
                                                if (escapeDungeonMode == 1)
                                                    CDngStatusData_LostItem(w.menuUserStatus, 175);
                                            }
                                            else
                                            {
                                                menuUserStatus = Pointer<CDngStatusData>(w.menuUserStatus);
                                                money = menuUserStatus->money;
                                                n4 = money >> 1;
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
                                    w.battleEffectCount = 0;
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
                        mode3 = w.menuMove.mode;
                        if (mode3 != 2)
                        {
                            if (mode3 != 10)
                            {
                                if (!mode3)
                                {
                                    escapeDungeonMode2 = EscapeDungeonMode();
                                    n5 = frame + 0xc8;
                                    n6 = int16_t(*Pointer<uint16_t>(0x2a20bc));
                                    *Pointer<uint32_t>(n5) = *Pointer<uint32_t>(0x2a20b8);
                                    *Pointer<uint16_t>(n5 + 4) = n6;
                                    mesId = int16_t(*Pointer<uint16_t>((escapeDungeonMode2 << 1) + (frame + 0) + 200));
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
                    if (CGamePad_Down(0x1cbc540, 64))
                    {
                        n2 = 1;
                        w.mapEscape = int16_t(Element(MenuGrobalMapNoTbl, mapNos, uint32_t((w.menuMove.map << 1) + 0x2935a0)));
                        if (w.menuMove.mode != 5 && w.mapNo == w.mapEscape)
                        {
                            n = 1;
                            ComMenuSePlay(2);
                        }
                        else
                        {
                            ComMenuSePlay(1);
                            w.menuMove.step = 3;
                            n7 = frame + 0x70;
                            *Pointer<Quad>(n7) = *Pointer<Quad>(0x293700);
                            CFrame_GetWorldPosition(w.worldMapFrame, frame + 0x60, n7);
                            mapMoveStep().x = (-asFloat(Pointer<FVector>(frame + 0x60)->x) / 15.0f).bits;
                            mapMoveStep().y = (-asFloat(Member(FVector, y, frame + 0x64)) / 15.0f).bits;
                            mapMoveStep().z = *Pointer<uint32_t>(0x2a1ad0);
                        }
                    }
                    mesId = 312;
                }
                if (map != w.menuMove.map)
                    ComMenuSePlay(0);
                if (!n2 && CGamePad_Down(0x1cbc540, 32))
                {
                    mode4 = w.menuMove.mode;
                    if (mode4 != 2)
                    {
                        if (mode4 != 10 && mode4 != 1)
                        {
                            if (mode4 != 5 && !mode4)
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
            case 1:
                toFromSelect = ToFromSelect(0);
                n8 = 1;
                mode5 = w.menuMove.mode;
                if (mode5 != 5 && mode5 != 1)
                {
                    if (mode5 == 2 || mode5 == 10 || !mode5)
                        w.menuMove.message = 1;
                }
                else if (!w.menuMove.message)
                {
                    w.menuMove.message = LoadWorldMap();
                    if (w.menuMove.message)
                        ComMenuSePlay(155);
                    n8 = 0;
                }
                else
                {
                    n8 = 0;
                    if (menuCharaFrame().motionState == 3)
                    {
                        n8 = 1;
                        w.sysCur.x = Float(328.0f).bits;
                        w.sysCur.y = Float(164.0f).bits;
                        GetTownOrDngPos();
                    }
                }
                if (toFromSelect && w.menuMove.frames >= 21 && w.menuMove.message && n8)
                {
                    if (w.menuMove.mode != 5)
                        w.battleMenuFlag = 5;
                    w.menuMove.step = 0;
                    mode6 = w.menuMove.mode;
                    if (mode6 == 1 || mode6 == 5)
                    {
                        w.sysCur.x = Float(328.0f).bits;
                        w.sysCur.y = Float(164.0f).bits;
                    }
                }
                break;
            case 2:
                toFromSelect2 = ToFromSelect(1);
                if (w.menuMove.mode == 5)
                    toFromSelect2 = 1;
                if (toFromSelect2 && w.menuMove.frames >= 21)
                {
                    w.menuMove.message = 0;
                    ForBackMenu();
                    if (w.menuMove.mode != 5)
                        w.battleMenuFlag = 0;
                    else
                    {
                        CGamePad_AutoRepeatOff(0x1cbc540);
                        CGamePad_MenuModeOff(0x1cbc540);
                        CTextureManager_DeleteTextureBlock(0x1c75870, w.menuMove.argument);
                    }
                    for (i = 0; turn(i < 10); i++)
                        Element(ClsMes, textVars, uint32_t((i << 2) + 0x1da51f0)) = -1;
                }
                break;
            case 3:
                mapMovePos().x = (asFloat(mapMovePos().x) + asFloat(mapMoveStep().x)).bits;
                mapMovePos().y = (asFloat(mapMovePos().y) + asFloat(mapMoveStep().y)).bits;
                mapMovePos().z = (asFloat(mapMovePos().z) + asFloat(mapMoveStep().z)).bits;
                if (w.menuMove.frames >= 16)
                    w.menuMove.step = 4;
                break;
            case 4:
                n9 = w.menuMove.map - 3;
                if (uint32_t(n9) < 11)
                {
                    jumpTable();
                    switch (n9)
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
                if (CGamePad_Down(0x1cbc540, 64))
                {
                    w.mapEscape = int16_t(Element(MenuGrobalMapNoTbl, mapNos, uint32_t((w.menuMove.map << 1) + 0x2935a0)));
                    mapNo = w.mapNo;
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
                else if (CGamePad_Down(0x1cbc540, 32))
                {
                    w.menuMove.step = 6;
                    w.menuMove.frames = 0;
                    mapMoveStep().x = mapMoveStep().x ^ 0x80000000;
                    mapMoveStep().y = mapMoveStep().y ^ 0x80000000;
                    mapMoveStep().z = mapMoveStep().z ^ 0x80000000;
                }
                break;
            case 5:
                break;
            case 6:
                mapMovePos().x = (asFloat(mapMovePos().x) + asFloat(mapMoveStep().x)).bits;
                mapMovePos().y = (asFloat(mapMovePos().y) + asFloat(mapMoveStep().y)).bits;
                mapMovePos().z = (asFloat(mapMovePos().z) + asFloat(mapMoveStep().z)).bits;
                if (w.menuMove.frames >= 16)
                {
                    mapMovePos().x = 0;
                    mapMovePos().y = 0;
                    mapMovePos().z = 0;
                    w.menuMove.step = 0;
                }
                break;
            default:
                if (asFloat(w.battleEffectCount) > 44.0f)
                {
                    ExitBattleMenu(1);
                    n = 0;
                }
                break;
            }
        }
        i2 = 0x293710;
        i3 = frame + 0x80;
        i4 = 4;
        do
        {
            quad = *Pointer<Quad>(i2);
            i2 += 16;
            i4--;
            *Pointer<Quad>(i3) = quad;
            i3 += 16;
        } while (turn(i4 > 0));
        n10 = Pointer<MenuMoveKeyFrame>(frame + 0)->mapNumbers[w.menuMove.map] + 10;
        if (mesId == 312 && commonMenuMes3().textVars[0] != n10)
        {
            commonMenuMes3().textVars[0] = n10;
            commonMenuMes3().mesId = -1;
        }
        if (uint32_t(n3 - 313) < 2 && commonMenuMes2().textVars[0] != n10)
        {
            commonMenuMes2().textVars[0] = n10;
            GetMsgLengthMenu(0x1da2350, n10);
            n3 = 314;
            commonMenuMes2().textVars[0] = n10;
            commonMenuMes2().mesId = -1;
        }
        if (commonMenuMes3().mesId != mesId)
            ClsMes_MakeMesWin(0x1da3b10, mesId);
        if (commonMenuMes2().mesId == n3)
            return n;
        ClsMes_MakeMesWin(0x1da2350, n3);
        return n;
    }

    // void DrawMenuMove(): the world map drawn: its texture, the places, the marker, the names.
    DC_FUNCTION(0x208ff0, "DrawMenuMove__Fv", void, DrawMenuMove, ())
    {
        Frame<0x120> frame;
        World &w = world();
        if (w.menuMove.mode == 5)
        {
            MenuWorldTrans(0x1da08d0);
            FrameImageDraw(64, 128);
        }
        BtlMenuTexBlockEnter();
        int n = 128;
        int step = w.menuMove.step;
        if (step != 2)
        {
            if (step == 1)
            {
                int frames = w.menuMove.frames;
                n = ((frames << 1) + frames) << 1;
            }
        }
        else
            n = 128 - (w.menuMove.frames << 3);
        if (n >= 129)
            n = 128;
        if (n < 0)
            n = 0;
        Float f = 4.0f;
        int mode = w.menuMove.mode;
        int x = 0;
        int y = 0;
        if (mode != 1 && mode != 5)
        {
            if (mode != 10 && mode != 2)
            {
                if (!mode)
                {
                    DrawEscapeItem(50, 320, n);
                    int n2 = 320 - (int(commonMenuMes3().cellW) >> 1);
                    ClsMes_NeedMesWinWH(0x1da3b10, commonMenuMes3().mesId, frame + 0x80);
                    commonMenuMes3().x = n2 - (int(Member(MesWinSize, widthPx, frame + 0x88)) >> 1) + 10;
                    commonMenuMes3().y = 126;
                    commonMenuMes3().fitToText = 1;
                    if (w.menuMove.step == 2)
                        commonMenuMes3().fitToText = 0;
                    commonMenuMes3().alpha = n;
                    MenuTextureReload(w.battleMenuReadBlock);
                    DrawDngYesNoDialog(280, 220, n);
                    x = 246;
                    int map = w.menuMove.map;
                    y = (((map << 3) - map) << 2) + 210;
                }
            }
            else
            {
                int n3 = 320 - (int(commonMenuMes3().cellW) >> 1);
                ClsMes_NeedMesWinWH(0x1da3b10, commonMenuMes3().mesId, frame + 0x80);
                int n4 = frame + 0x88;
                int widthPx = Member(MesWinSize, widthPx, uint32_t(n4));
                commonMenuMes3().x = n3 - (widthPx >> 1) + 10;
                if (w.menuMove.mode == 10 && int(commonMenuMes3().mesId) > 0 && widthPx >= 40)
                {
                    int heightPx = Member(MesWinSize, heightPx, frame + 0x8c);
                    if (heightPx < 201)
                    {
                        commonMenuMes3().y = 148;
                        MenuHelpWinDraw23(commonMenuMes3().x - 26, commonMenuMes3().y - 4, 8.0f + Float(widthPx), 2.0f + Float(heightPx), n, 0, 0, w.stayTexture);
                    }
                }
                if (w.menuMove.mode == 2 && int(commonMenuMes3().mesId) > 0)
                {
                    int widthPx2 = Member(MesWinSize, widthPx, uint32_t(n4));
                    if (widthPx2 >= 40)
                    {
                        int heightPx2 = Member(MesWinSize, heightPx, frame + 0x8c);
                        if (heightPx2 < 201)
                        {
                            commonMenuMes3().y = 146;
                            MenuHelpWinDraw23(commonMenuMes3().x - 26, commonMenuMes3().y - 4, 8.0f + Float(widthPx2), 2.0f + Float(heightPx2), n, 0, 0, w.stayTexture);
                        }
                    }
                }
                commonMenuMes3().fitToText = 0;
                commonMenuMes3().alpha = n;
                MenuTextureReload(w.battleMenuReadBlock);
                DrawDngYesNoDialog(280, 216, n);
                x = 246;
                int map2 = w.menuMove.map;
                y = (((map2 << 3) - map2) << 2) + 210;
            }
        }
        else
        {
            Pointer<WorldMapPlace> worldMapEntry(w.worldMapEntry);
            if (worldMapEntry)
            {
                x = worldMapEntry->x;
                y = worldMapEntry->y;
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
                Float f2 = asFloat(*Pointer<uint32_t>(i + 8));
                *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
                *Pointer<uint32_t>(i2 + 8) = f2.bits;
                Pointer<DrawMenuMoveFrame> drawMenuMoveFrame((mapNoTransFunc << 2) + (frame + 0));
                x = int16_t(drawMenuMoveFrame->placeXY[0]);
                y = int16_t(drawMenuMoveFrame->placeXY[1]);
                w.sysCur.x = Float(x).bits;
                w.sysCur.y = Float(y).bits;
            }
            f = 3.0f;
            int n5 = 128;
            if (w.menuMove.step == 2)
                n5 = n;
            if (w.menuMove.message && menuCharaFrame().rootFrame)
                DrawWorldMap(n5);
        }
        Float x2 = asFloat(w.sysCur.x);
        w.sysCur.x = (x2 + (Float(x) - x2) / f).bits;
        Float y2 = asFloat(w.sysCur.y);
        w.sysCur.y = (y2 + (Float(y) - y2) / f).bits;
        int n6 = 1;
        int mode2 = w.menuMove.mode;
        if (mode2 == 5 || mode2 == 1)
        {
            if (Float(abs(fptosi(asFloat(w.sysCur.x) - Float(x)))) > 4.0f && Float(abs(fptosi(asFloat(w.sysCur.y) - Float(y)))) > 4.0f)
                n6 = 0;
            int step2 = w.menuMove.step;
            if (step2 != 4 || step2 != 2)
                commonMenuMes3().fitToText = 0;
        }
        int n7 = x + 26;
        int n8 = y - 2;
        Float f3 = 1.0f;
        int mode3 = w.menuMove.mode;
        if (mode3 != 5 && mode3 != 1)
        {
            if (mode3 == 2 || mode3 == 10 || !mode3)
                f3 = 98.0f;
        }
        else
        {
            GetMenuLangFlag();
            f3 = Float(ClsMes_GetMesWidth_system(0x1da3b10, commonMenuMes3().textVars[0]));
            uint64_t litodp2 = litodp(x);
            commonMenuMes3().x = dptoli(dpsub(litodp2, dpdiv(fptodp(f3), 0x4000000000000000)));
            commonMenuMes3().y = y - 34;
        }
        int fptosi2 = fptosi(asFloat(w.sysCur.x));
        int fptosi3 = fptosi(asFloat(w.sysCur.y));
        int step3 = w.menuMove.step;
        if (step3 != 4)
        {
            if (step3 != 2 && step3 != 1 && !step3)
            {
                int mode4 = w.menuMove.mode;
                if (mode4 != 5 && mode4 != 1)
                {
                    if (mode4 == 2 || mode4 == 10 || !mode4)
                    {
                        int fptosi4 = fptosi(f3);
                        DrawMenuWaku(Float(n7), Float(n8), fptosi4, 26, 0, w.stayTexture, 128);
                        DrawMenuObjectVibe(fptosi2, fptosi3, 1, 64);
                    }
                }
                else
                {
                    MenuTextureReload(w.menuMove.argument);
                    DrawMapCheck(128);
                    Pointer<IntRect>(frame + 0xd0)->x = 224;
                    Member(IntRect, y, frame + 0xd4) = 0;
                    Member(IntRect, w, frame + 0xd8) = 32;
                    Member(IntRect, h, frame + 0xdc) = 32;
                    DrawObjectVibe(fptosi2 + 2, fptosi3 + 2, w.worldMapTexture, frame + 0xd0, 10, 80);
                    DrawObjectVibe(fptosi2, fptosi3, w.worldMapTexture, frame + 0xd0, 128, 128);
                    commonMenuMes3().fitToText = 0;
                    MenuHelpWinDraw23(commonMenuMes3().x - 24, commonMenuMes3().y - 14, 1.0f + f3, 0.0f, 128, 0, 0, w.stayTexture);
                }
            }
        }
        else
            MenuHelpWinDraw23(commonMenuMes3().x - 24, commonMenuMes3().y - 14, 1.0f + f3, 0.0f, 128, 0, 0, w.stayTexture);
        MenuTextureReload(commonMenuMes3().fontTexture);
        if (n6)
        {
            int step4 = w.menuMove.step;
            if (step4 != 4 || step4 != 2)
            {
                if (step4 != 6)
                {
                    if (step4 == 3)
                    {
                        int frames2 = w.menuMove.frames;
                        n = 128 - (((frames2 << 2) + frames2) << 1);
                    }
                }
                else
                {
                    int frames3 = w.menuMove.frames;
                    n = ((frames3 << 1) + frames3) << 1;
                }
                if (n < 0)
                    n = 0;
                if (n >= 129)
                    n = 128;
                commonMenuMes3().alpha = n;
                ClsMes_Step(0x1da3b10);
                ClsMes_DrawMesWin(0x1da3b10);
            }
        }
        if (w.menuMove.step == 4)
        {
            GetMainMenuRightHelpWinLangOffset(frame + 0x108, frame + 0x10c, frame + 0x110, frame + 0x114);
            if (GetMenuLangFlag() > 0)
            {
                Member(DrawMenuMoveFrame, helpX, frame + 0x108) = (asFloat(Member(DrawMenuMoveFrame, helpX, frame + 0x108)) - 12.0f).bits;
                Member(DrawMenuMoveFrame, helpW, frame + 0x110) = (asFloat(*Pointer<uint32_t>(0x2a1af8)) + asFloat(Member(DrawMenuMoveFrame, helpW, frame + 0x110))).bits;
            }
            int fptosi5 = fptosi(asFloat(Member(DrawMenuMoveFrame, helpX, frame + 0x108)));
            int fptosi6 = fptosi(asFloat(Member(DrawMenuMoveFrame, helpY, frame + 0x10c)));
            MenuHelpWinDraw(fptosi5, fptosi6, asFloat(Member(DrawMenuMoveFrame, helpW, frame + 0x110)), asFloat(Member(DrawMenuMoveFrame, helpH, frame + 0x114)), 128);
            GetMainMenuRightHelpMsgLangOffset(frame + 0x118, frame + 0x11c);
            commonMenuMes2().x = fptosi(asFloat(Member(DrawMenuMoveFrame, helpX, frame + 0x108)) + Float(int(Member(DrawMenuMoveFrame, msgX, frame + 0x118))));
            commonMenuMes2().y = fptosi(asFloat(Member(DrawMenuMoveFrame, helpY, frame + 0x10c)) + Float(int(Member(DrawMenuMoveFrame, msgY, frame + 0x11c))));
            ClsMes_Step(0x1da2350);
            ClsMes_DrawMesWin(0x1da2350);
        }
        if (w.menuMove.mode == 5)
        {
            MenuTextureReload(w.menuMove.argument);
            int n9 = 216;
            if (GetMenuLangFlag() > 0)
                n9 = 222;
            Pointer<IntRect>(frame + 0xf0)->x = 0;
            Member(IntRect, y, frame + 0xf4) = 0;
            Member(IntRect, w, frame + 0xf8) = n9;
            Member(IntRect, h, frame + 0xfc) = 40;
            Pointer<IntRect>(frame + 0xe0)->x = 60;
            Member(IntRect, y, frame + 0xe4) = 40;
            Member(IntRect, w, frame + 0xe8) = n9;
            Member(IntRect, h, frame + 0xec) = 40;
            DrawMenu2DSprite(w.worldMapTexture, frame + 0xe0, frame + 0xf0, 128);
        }
        if (w.menuMove.step == 7 && GetInteriorOutFlag())
        {
            int frames4 = w.menuMove.frames;
            int n10 = (frames4 << 1) + frames4;
            if (n10 >= 129)
                n10 = 128;
            AllFadeForMenu(n10);
        }
        int step5 = w.menuMove.step;
        if (step5 != 4 && step5)
            w.menuMove.frames++;
        else
            w.menuMove.frames = 0;
    }

    // int LoadWorldMap(): the world map's texture and marker loaded; 1 when done.
    DC_FUNCTION(0x20a040, "LoadWorldMap__Fv", int, LoadWorldMap, ())
    {
        Frame<0x100> frame;
        World &w = world();
        if (ReadBGSync())
            return 0;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        int n = frame + 0x30;
        Quad quad = *Pointer<Quad>(0x2937f0);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x2937e0);
        *Pointer<Quad>(n + 16) = quad;
        int n2 = frame + 0x50;
        Quad quad2 = *Pointer<Quad>(0x293810);
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x293800);
        *Pointer<Quad>(n2 + 16) = quad2;
        at_105058(frame + 0x70, n);
        at_105058(frame + 0x90, frame + 0x50);
        int i = 0x293820;
        int i2 = frame + 0xb0;
        int i3 = 3;
        do
        {
            Quad quad3 = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad3;
            i2 += 16;
        } while (turn(i3 > 0));
        Float f = asFloat(*Pointer<uint32_t>(i + 8));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        *Pointer<uint32_t>(i2 + 8) = f.bits;
        int argument = w.menuMove.argument;
        Member(TextureFileEntry, slot, frame + 0xb4) = argument;
        Member(TextureFileEntry, slot, frame + 0xc0) = argument;
        Member(TextureFileEntry, slot, frame + 0xcc) = argument;
        Member(TextureFileEntry, slot, frame + 0xd8) = argument;
        Pointer<TextureFileEntry>(frame + 0xbc)->name = GetPackFile2(readBGFile->data, 0x29dd30, 0);
        Pointer<TextureFileEntry>(frame + 0xc8)->name = GetPackFile2(readBGFile->data, frame + 0x70, 0);
        Pointer<TextureFileEntry>(frame + 0xd4)->name = GetPackFile2(readBGFile->data, 0x29dd40, 0);
        CTextureManager_DeleteTextureBlock(0x1c75870, w.menuMove.argument);
        int n3 = frame + 0xf8;
        *Pointer<uint64_t>(n3) = *Pointer<uint64_t>(0x2a20c0);
        *Pointer<uint32_t>(frame + 0xf8) = w.menuMove.argument;
        MenuTextureDelete(n3);
        CTextureManager_CleanUpTextureList(0x1c75870);
        BtlMenuTexBlockEnter();
        CTextureManager_LoadTextureBlockEX(0x1c75870, -1, frame + 0xb0);
        w.worldMapTexture = CTextureManager_GetTexture2(0x1c75870, 0x29dd50, -1);
        if (w.menuMove.mode == 5)
            InitMenuMesSet(5, GetPackFile2(readBGFile->data, 0x29d5b8, 0));
        int n4 = readBGFile->data + (((((int(readBGFile->size) >> 6) + 1) << 6) >> 4) << 4);
        CCharacter_Initialize(0x1d90480);
        menuExCashBuffer().base = n4;
        menuExCashBuffer().size = 53120;
        menuExCashBuffer().used = 0;
        CCharacter_LoadPackData2(0x1d90480, readBGFile->data, frame + 0x90, 0x1d90410, 0x1d90410, 0);
        mapMovePos().z = 0;
        mapMovePos().y = 0;
        mapMovePos().x = 0;
        mapMovePos().w = Float(1.0f).bits;
        CCharacter_SetPosition(0x1d90480, 0x2936c0);
        menuCharaFrame().motionNo = 0;
        menuCharaFrame().motionFlags = 2;
        menuCharaFrame().motionOverride = Float(-1.0f).bits;
        w.worldMapFrame = CFrame_SearchFrame(menuCharaFrame().rootFrame, (w.menuMove.map << 4) + 0x2935c0);
        return 1;
    }

    // int WorldMapMoveKey(): the world map's frame: its keys; 1.
    DC_FUNCTION(0x20a860, "WorldMapMoveKey__Fv", int, WorldMapMoveKey, ())
    {
        Frame<0x30> frame;
        World &w = world();
        Pointer<IntPoint>(frame + 0x28)->x = fptosi(asFloat(w.sysCur.x));
        Member(IntPoint, y, frame + 0x2c) = fptosi(asFloat(w.sysCur.y));
        int n = 0;
        if (CGamePad_Down(0x1cbc540, 4096))
            n = 1;
        if (CGamePad_Down(0x1cbc540, 16384))
            n = n | 2;
        if (CGamePad_Down(0x1cbc540, 8192))
            n = n | 8;
        if (CGamePad_Down(0x1cbc540, 32768))
            n = n | 4;
        if (n <= 0)
            return 1;
        int nearWorldPos = GetNearWorldPos(n, frame + 0x28);
        if (nearWorldPos >= 16)
            return 1;
        if (nearWorldPos < 0)
            return 1;
        w.worldMapEntry = (nearWorldPos << 4) + 0x2935c0;
        w.menuMove.map = nearWorldPos;
        w.worldMapFrame = CFrame_SearchFrame(menuCharaFrame().rootFrame, (w.menuMove.map << 4) + 0x2935c0);
        return 1;
    }

    // void DrawMapCheck(int): the world map's places' marks drawn (16).
    DC_FUNCTION(0x20a9b0, "DrawMapCheck__Fi", void, DrawMapCheck, (int a0))
    {
        Frame<0xa0> frame;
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
        Pointer<IntRect>(frame + 0x70)->x = 0;
        int n = frame + 0x74;
        Member(IntRect, y, uint32_t(n)) = 0;
        Member(IntRect, w, frame + 0x78) = 16;
        Member(IntRect, h, frame + 0x7c) = 15;
        Pointer<IntRect>(frame + 0x80)->x = 0;
        Member(IntRect, y, frame + 0x84) = 104;
        Member(IntRect, w, frame + 0x88) = 21;
        Member(IntRect, h, frame + 0x8c) = 21;
        int i4 = 0;
        for (;;)
        {
            if (i4 >= 16)
                return;
            loopTurned();
            Pointer<WorldMapPlace> worldMapPlace((i4 << 4) + 0x2935c0);
            if (worldMapPlace && worldMapPlace->open > 0)
            {
                int frame2 = CFrame_SearchFrame(menuCharaFrame().rootFrame, worldMapPlace);
                if (frame2)
                {
                    Get3DPosTo2DPos(frame2, frame + 0x98);
                    Pointer<DrawMapCheckFrame> drawMapCheckFrame((i4 << 2) + (frame + 0));
                    Pointer<IntRect>(frame + 0x70)->x = Member(DrawMapCheckFrame, screenPos.x, frame + 0x98) + int16_t(drawMapCheckFrame->markOffsets[0].x);
                    Member(IntRect, y, uint32_t(n)) = Member(DrawMapCheckFrame, screenPos.y, frame + 0x9c) + int16_t(drawMapCheckFrame->markOffsets[0].y);
                    Pointer<IntRect>(frame + 0x80)->x = 0;
                    if (w.menuMove.mapHalf == i4)
                        Pointer<IntRect>(frame + 0x80)->x += 20;
                    DrawMenu2DSprite(w.worldMapTexture, frame + 0x70, frame + 0x80, 128);
                }
            }
            i4++;
        }
    }

    // GetTownOrDngPos(): it calls MenuWorldTrans, CCharacter::SetScale, CCharacter::SetPosition, CCamera::SetRef,
    // CCamera::SetPos, GetVisitInfo, CFrame::SearchFrame, printf and others.
    DC_FUNCTION(0x208310, "GetTownOrDngPos__Fv", void, GetTownOrDngPos, ())
    {
        Frame<0x60> frame;
        MenuWorldTrans(0x1da08d0);
        Float f = asFloat(*Pointer<uint32_t>(0x2a1acc));
        CCharacter_SetScale2(0x1d90480, f, f, f);
        CCharacter_SetPosition(0x1d90480, 0x2936c0);
        int n = frame + 0x30;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x2936e0);
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x2936f0);
        CCamera_SetRef(0x1da08d0, n);
        CCamera_SetPos(0x1da08d0, frame + 0x40);
        int i = 0;
        for (;;)
        {
            if (i >= 16)
                return;
            loopTurned();
            Pointer<WorldMapPlace> worldMapPlace((i << 4) + 0x2935c0);
            if (worldMapPlace)
            {
                if (!GetVisitInfo(i, world().menuMove.mode))
                    worldMapPlace->open = -1;
                else
                    worldMapPlace->open = 1;
                int frame2 = CFrame_SearchFrame(menuCharaFrame().rootFrame, worldMapPlace);
                if (!frame2)
                    at_104698(0x29dc30);
                else
                {
                    Get3DPosTo2DPos(frame2, frame + 0x58);
                    worldMapPlace->x = Member(GetTownOrDngPosFrame, screen[0], frame + 0x58) - 4;
                    worldMapPlace->y = Member(GetTownOrDngPosFrame, screen[1], frame + 0x5c) - 42;
                }
            }
            i++;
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
        strcat(frame + 0x30, 0x29dd00);
        int n = frame + 0x70;
        uint64_t pack45 = worldMapPacks().pack45;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x2937c0);
        *Pointer<uint64_t>(n + 16) = pack45;
        strcat(frame + 0x30, *Pointer<uint32_t>((a0 << 2) + (frame + 0) + 112));
        StartReadBG();
        LoadFileBG(frame + 0x30, a1, frame + 0x8c);
    }

    // LocalDrawWorldMap(): it calls CCharacter::SetScale, CCharacter::SetPosition, CCharacter::Step, CCharacter::Draw.
    DC_FUNCTION(0x20a370, "LocalDrawWorldMap__Fv", void, LocalDrawWorldMap, ())
    {
        Float f = asFloat(*Pointer<uint32_t>(0x2a1acc));
        CCharacter_SetScale2(0x1d90480, f, f, f);
        CCharacter_SetPosition(0x1d90480, 0x2936c0);
        CCharacter_Step(0x1d90480);
        CCharacter_Draw(0x1d90480);
    }

    // DrawWorldMap(int): it calls MenuTextureReload, MenuPolygonDraw.
    DC_FUNCTION(0x20a3e0, "DrawWorldMap__Fi", void, DrawWorldMap, (int a0))
    {
        MenuTextureReload(world().menuMove.argument);
        MenuPolygonDraw(a0, 0x20a370);
    }

    // MenuDataSwap(MAP_JUMP_COMPARE *, MAP_JUMP_COMPARE *): it calls memcpy.
    DC_FUNCTION(0x20a430, "MenuDataSwap__FP16MAP_JUMP_COMPAREP16MAP_JUMP_COMPARE", int, MenuDataSwap, (int a0, int a1))
    {
        Frame<0x50> frame;
        at_1033b0(frame + 0x30, a0, 20);
        at_1033b0(a0, a1, 20);
        return at_1033b0(a1, frame + 0x30, 20);
    }

    // GetNearWorldPos(int, int *): a leaf (no calls).
    DC_FUNCTION(0x20a4a0, "GetNearWorldPos__FiPi", int, GetNearWorldPos, (int a0, int a1))
    {
        Frame<0x1d0> frame;
        World &w = world();
        Pointer<WorldMapPlace> worldMapPlace, worldMapPlace2;
        Float f, f2, dptofp2, dptofp3, f3, f4;
        int n, n2, n3, n4, i, dx, dy, i2, n5, i3;
        int place, n6, i4, distance2;
        Pointer<MapJumpCompare> mapJumpCompare, mapJumpCompare2, mapJumpCompare3, mapJumpCompare4;
        if (!a0)
            return -1;
        worldMapPlace = Pointer<WorldMapPlace>((w.menuMove.map << 4) + 0x2935c0);
        f = 0.0f;
        f2 = 0.0f;
        n = a0 & 1;
        if (n)
            f2 = Float(0.0f) - 1.0f;
        n2 = a0 & 2;
        if (n2)
            f2 += 1.0f;
        n3 = a0 & 8;
        if (n3)
            f = Float(0.0f) + 1.0f;
        n4 = a0 & 4;
        if (n4)
            f -= 1.0f;
        dptofp2 = dptofp(sqrt(fptodp(f * f + f2 * f2)));
        if (0.0f != dptofp2)
            f /= dptofp2;
        if (0.0f != dptofp2)
            f2 /= dptofp2;
        for (i = 0; turn(i < 16); i++)
        {
            mapJumpCompare = Pointer<MapJumpCompare>((((i << 2) + i) << 2) + (frame + 0) + 144);
            mapJumpCompare->place = i;
            worldMapPlace2 = Pointer<WorldMapPlace>((i << 4) + 0x2935c0);
            if (worldMapPlace2->open > 0 && i != w.menuMove.map)
                mapJumpCompare->usable = 1;
            else
                mapJumpCompare->usable = 0;
            mapJumpCompare->dx = worldMapPlace2->x - worldMapPlace->x;
            mapJumpCompare->dy = worldMapPlace2->y - worldMapPlace->y;
            dx = mapJumpCompare->dx;
            dy = mapJumpCompare->dy;
            mapJumpCompare->distance2 = dx * dx + dy * dy;
            dptofp3 = dptofp(sqrt(litodp(mapJumpCompare->distance2)));
            f3 = Float(mapJumpCompare->dx);
            f4 = Float(mapJumpCompare->dy);
            if (0.0f != dptofp3)
            {
                f3 /= dptofp3;
                f4 /= dptofp3;
            }
            mapJumpCompare->score = (f3 * f + f4 * f2).bits;
        }
        i2 = 0;
        while (turn(i2 < 16))
        {
            n5 = 0;
            mapJumpCompare2 = Pointer<MapJumpCompare>((((i2 << 2) + i2) << 2) + (frame + 0) + 144);
            i3 = i2 + 1;
            for (;;)
            {
                if (i3 >= 16)
                    goto L1;
                loopTurned();
                mapJumpCompare3 = Pointer<MapJumpCompare>((((i3 << 2) + i3) << 2) + (frame + 0) + 144);
                if (asFloat(mapJumpCompare2->score) < asFloat(mapJumpCompare3->score))
                    break;
                i3++;
            }
            MenuDataSwap(mapJumpCompare2, mapJumpCompare3);
            n5 = 1;
        L1:
            if (!n5)
                i2++;
        }
        place = -1;
        n6 = 600000;
        i4 = 0;
        for (;;)
        {
            if (i4 >= 16)
                return place;
            loopTurned();
            mapJumpCompare4 = Pointer<MapJumpCompare>((((i4 << 2) + i4) << 2) + (frame + 0) + 144);
            if (mapJumpCompare4->usable > 0 && (!n || mapJumpCompare4->dy < 0) && (!n2 || mapJumpCompare4->dy > 0) && (!n3 || mapJumpCompare4->dx > 0) && (!n4 || mapJumpCompare4->dx < 0))
            {
                distance2 = mapJumpCompare4->distance2;
                if (distance2 < n6)
                {
                    place = mapJumpCompare4->place;
                    n6 = distance2;
                }
            }
            i4++;
        }
    }
}
