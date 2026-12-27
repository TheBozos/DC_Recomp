// The debug start menu (MenuLoop): "Dark Cloud Ver2.17 2001/05/11" and nine rows (0x251F50's names: game start,
// a town e01..e05, a dungeon floor, the interior, dungeon and opening starts, an event, the memory card's slot, the
// language), moved through with the pad and printed with the debug font (its text at 0x1CE735C, its length at
// 0x1CE7358, drawn through GetVif1Packet's packet, ReloadTexture and CDebugFont::Draw, which the port runs natively).
// Its cursor, the town, the floor, the event and its first-call byte are native (world.h: debugMenu...), as are the
// memory card's slot (saveMenuMode) and main's mode and floor it sets (mainMode, mainSubMap); the language (gp -
// 0x7968) and main's map word (mapNo) stay in guest RAM; its dungeon word is native (mainDungeon).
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

    // int MenuLoop(): one frame of the debug start menu. The first call puts the cursor on game start. The rows are
    // counted (to the empty name); the pad moves the cursor (down 0x4000, up 0x1000, kept on the rows) and the row's
    // value: the town (0x2000 / 0x8000 one, 0..4), the floor (and 8 / 4 ten, wrapping 0..98), the event (0..2,
    // wrapping), the memory card (0..3, wrapping), the language (0..6, kept). The text (the version, then each row
    // with its "> " or blank mark from gp - 0x7958) is printed and drawn. With 0x20 or 0x10 down (debugMenuPickedAlt: 0x10)
    // the row is picked: the auto repeat off, two words -1 (mainOldMap, gp - 0x7960), the row's mode (0x251F80's) and
    // the next state 2: the town's map or the floor plus 11 as the map, the event's map jump (0x251FA8 / 0x251FB8's
    // pair), the memory card (state 13), or by the mode 200 (state 9), 800 (the title: state 1, the counter at gp -
    // 0x72D8 counted, "title" copied to 0x1CBC440) or 400 (state 5). 1 when picked, else 0.
    DC_FUNCTION(0x141e60, "MenuLoop__Fv", int, MenuLoop, ())
    {
        World &w = world();
        constexpr uint32_t kPad = 0x1cbc540, kFont = 0x1ce7340, kNames = 0x251f50, kMarks = 0x2a1e98;
        const auto name = [](int row) { return int(*Pointer<uint32_t>(kNames + 4 * row)); };
        menuDebugFont().textLen = 0;
        if (!w.debugMenuStarted)
        {
            w.debugMenuCursor = 0;
            w.debugMenuStarted = 1;
        }
        int rows = 0;
        while (turn(*Pointer<int8_t>(uint32_t(name(rows))) != 0))
            rows++;
        // The pad: up and down move the cursor; on a row with a value, left and right change it (R1 and L1 by ten).
        const auto pressed = [](auto &value, int button, int change) {
            if (CGamePad_Down(kPad, button))
                value += change;
        };
        pressed(w.debugMenuCursor, 0x4000, 1);
        pressed(w.debugMenuCursor, 0x1000, -1);
        if (w.debugMenuCursor < 0)
            w.debugMenuCursor = 0;
        if (w.debugMenuCursor >= rows)
            w.debugMenuCursor = rows - 1;
        if (w.debugMenuCursor == 1)
        {
            pressed(w.debugMenuTown, 0x2000, 1);
            pressed(w.debugMenuTown, 0x8000, -1);
            if (w.debugMenuTown < 0)
                w.debugMenuTown = 0;
            if (w.debugMenuTown >= 5)
                w.debugMenuTown = 4;
        }
        if (w.debugMenuCursor == 2)
        {
            pressed(w.debugMenuFloor, 0x2000, 1);
            pressed(w.debugMenuFloor, 0x8000, -1);
            pressed(w.debugMenuFloor, 8, 10);
            pressed(w.debugMenuFloor, 4, -10);
            if (w.debugMenuFloor < 0)
                w.debugMenuFloor = 98;
            if (w.debugMenuFloor >= 99)
                w.debugMenuFloor = 0;
        }
        if (w.debugMenuCursor == 6)
        {
            pressed(w.debugMenuEvent, 0x2000, 1);
            pressed(w.debugMenuEvent, 0x8000, -1);
            pressed(w.debugMenuEvent, 8, 10);
            pressed(w.debugMenuEvent, 4, -10);
            if (w.debugMenuEvent < 0)
                w.debugMenuEvent = 2;
            if (w.debugMenuEvent >= 3)
                w.debugMenuEvent = 0;
        }
        if (w.debugMenuCursor == 7)
        {
            pressed(w.saveMenuMode, 0x2000, 1);
            pressed(w.saveMenuMode, 0x8000, -1);
            if (w.saveMenuMode < 0)
                w.saveMenuMode = 3;
            if (w.saveMenuMode >= 4)
                w.saveMenuMode = 0;
        }
        if (w.debugMenuCursor == 8)
        {
            pressed(w.languageCode, 0x2000, 1);
            pressed(w.languageCode, 0x8000, -1);
            if (int(w.languageCode) < 0)
                w.languageCode = 0;
            if (int(w.languageCode) >= 7)
                w.languageCode = 6;
        }
        // The text: the banner, then each row after its mark (the cursor's row has the other one).
        const auto print = [](auto... text) {
            const int count = sprintf(int(kFont + menuDebugFont().textLen + 0x1c), text...);
            menuDebugFont().textLen += count;
        };
        const auto mark = [&](int row) { return int(*Pointer<uint32_t>(kMarks + (row == w.debugMenuCursor ? 4 : 0))); };
        print(int(0x299540)); // "Dark Cloud Ver2.17 2001/05/11\n"
        print(int(0x299560), mark(0), name(0)); // "%s%s\n"
        print(name(1), mark(1), w.debugMenuTown + 1);
        print(name(2), mark(2), w.debugMenuFloor + 1);
        for (int row = 3; turn(row < 6); row++)
            print(int(0x299560), mark(row), name(row));
        print(name(6), mark(6), w.debugMenuEvent);
        print(name(7), mark(7), w.saveMenuMode);
        print(name(8), mark(8), int(w.languageCode));
        CTextureManager_ReloadTexture(0x1c75870, GetVif1Packet(), 0);
        CDebugFont_Draw(kFont);
        // The choice: circle or triangle (which one is noted).
        if (!CGamePad_Down(kPad, 0x20) && !CGamePad_Down(kPad, 0x10))
            return 0;
        w.debugMenuPickedAlt = 0;
        if (CGamePad_Down(kPad, 0x10))
            w.debugMenuPickedAlt = 1;
        w.mainOldMap = -1;
        w.nextMapNo = -1;
        CGamePad_AutoRepeatOff(kPad);
        w.mainDungeon = *Pointer<uint32_t>(0x251f80 + 4 * w.debugMenuCursor);
        w.mainMode = 2;
        if (w.debugMenuCursor == 1)
            w.mainSubMap = w.mainDungeon = w.debugMenuTown;
        if (w.debugMenuCursor == 2)
            w.mainSubMap = w.mainDungeon = w.debugMenuFloor + 11;
        if (w.debugMenuCursor == 6)
        {
            MapJump(*Pointer<uint32_t>(0x251fa8 + 4 * w.debugMenuEvent), *Pointer<uint32_t>(0x251fb8 + 4 * w.debugMenuEvent));
            return 1;
        }
        if (w.debugMenuCursor == 7)
        {
            w.mainMode = 13;
            return 1;
        }
        w.mapNo = w.mainDungeon;
        if (w.mainDungeon == 200)
        {
            w.mainDungeon = 0;
            w.mainMode = 9;
        }
        if (w.mainDungeon == 800)
        {
            w.mapNo++;
            w.mainDungeon = 0;
            strcpy(0x1cbc440, 0x2993e0); // "title"
            w.mainMode = 1;
        }
        if (w.mainDungeon == 400)
        {
            w.mainDungeon = 0;
            w.mainMode = 5;
        }
        return 1;
    }

    // int DebugInfomationIF(): the debug information's keys: its page (debugInfoPage) and the switches.
    DC_FUNCTION(0x1b47c0, "DebugInfomationIF__Fv", int, DebugInfomationIF, ())
    {
        World &w = world();
        if (CGamePad_Down(GamePad, 1024))
        {
            w.debugStatus.page = 0;
            CGamePad_AutoRepeatOff(GamePad);
            CGamePad_MenuModeOff(GamePad);
            return 1;
        }
        if (CGamePad_Down(GamePad, 16) && DebugInfoCode->codes[int(w.debugInfoPage)] == 90)
        {
            w.debugStatus.page = 0;
            w.debugStatus.eventReload = 1;
            CGamePad_AutoRepeatOff(GamePad);
            CGamePad_MenuModeOff(GamePad);
            return 40;
        }
        if (CGamePad_Down(GamePad, 32))
        {
            if (DebugInfoCode->codes[int(w.debugInfoPage)] == 140)
            {
                w.debugStatus.page = 0;
                CGamePad_AutoRepeatOff(GamePad);
                CGamePad_MenuModeOff(GamePad);
                int dunEventMan = w.dunEventMan;
                for (int i = 0; turn(i < 96); i++)
                {
                    Pointer<CDungeonEventData>(dunEventMan + i * 64 + 4096)->event = nullptr;
                    Member(CDungeonEventData, active, uint32_t(dunEventMan + i * 64 + 4148)) = 0;
                    Member(CDungeonEventData, used, uint32_t(dunEventMan + i * 64 + 4152)) = 0;
                    Member(CDungeonEventData, word30, uint32_t(dunEventMan + i * 64 + 4144)) = 0;
                    Member(CDungeonEventData, triggeredBy, uint32_t(dunEventMan + i * 64 + 4156)) = -1;
                }
                printf("trap num = %d\n", CDungeonMap_SetCharaDoor(w.nowDngMap, w.debugStatus.charaKey));
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                for (int event = 0; turn(event < 48); event++)
                {
                    nowDngMap->events[event].kind = -1;
                    nowDngMap->events[event].word2C = 0;
                }
                for (int chest = 0; turn(chest < 24); chest++)
                {
                    nowDngMap->treasureBoxes[chest].used = 0;
                    nowDngMap->treasureBoxes[chest].angle = 0.0f;
                    nowDngMap->treasureBoxes[chest].itemTrap = 0;
                }
                nowDngMap->treasureBoxCount = 0;
                for (int atlaBall = 0; turn(atlaBall < 8); atlaBall++)
                    nowDngMap->atlaBalls[atlaBall].active = 0;
                nowDngMap->atlaBallCount = 0;
                for (int roomLink = 0; turn(roomLink < 4); roomLink++)
                    nowDngMap->roomLinks[roomLink].boxSet = 0;
                CDungeonEventMan_SetupEvent(w.dunEventMan, w.nowDngMap, w.nowDngMap->mapNumber);
                return 140;
            }
            switch (DebugInfoCode->codes[int(w.debugInfoPage)])
            {
            case 40:
                w.debugStatus.page = 0;
                CGamePad_AutoRepeatOff(GamePad);
                CGamePad_MenuModeOff(GamePad);
                return 40;
            case 60:
                w.debugStatus.page = 0;
                CGamePad_AutoRepeatOff(GamePad);
                CGamePad_MenuModeOff(GamePad);
                return 60;
            case 80:
                w.debugStatus.page = 0;
                CGamePad_AutoRepeatOff(GamePad);
                CGamePad_MenuModeOff(GamePad);
                return 80;
            case 90:
                w.debugStatus.page = 0;
                w.debugStatus.eventReload = 0;
                CGamePad_AutoRepeatOff(GamePad);
                CGamePad_MenuModeOff(GamePad);
                return 90;
            case 100:
                w.debugStatus.page = 0;
                CGamePad_AutoRepeatOff(GamePad);
                CGamePad_MenuModeOff(GamePad);
                return 100;
            case 120:
                w.debugStatus.page = 0;
                CGamePad_AutoRepeatOff(GamePad);
                CGamePad_MenuModeOff(GamePad);
                return 120;
            case 130:
                SndSePlay(w.debugStatus.sePlay, -1, 0);
                break;
            }
        }
        int code;
        for (code = 0; turn(DebugInfoCode->codes[code] != 0xffffffff); code++)
        {
        }
        if (!w.debugStatus.setting08)
        {
            if (CGamePad_Down(GamePad, 16384))
            {
                int debugInfoPage = w.debugInfoPage;
                if (debugInfoPage == code - 1)
                    w.debugInfoPage = 0;
                else
                    w.debugInfoPage = debugInfoPage + 1;
            }
            if (CGamePad_Down(GamePad, 4096))
            {
                if (!w.debugInfoPage)
                    w.debugInfoPage = code - 1;
                else
                    w.debugInfoPage--;
            }
            if (CGamePad_Down(GamePad, 8192))
            {
                switch (int(DebugInfoCode->codes[int(w.debugInfoPage)]))
                {
                case 10:
                    if (!w.debugStatus.miniMapView)
                        w.debugStatus.miniMapView = 1;
                    else
                        w.debugStatus.miniMapView = 0;
                    break;
                case 20:
                    if (!w.debugStatus.collision)
                        w.debugStatus.collision = 1;
                    else
                        w.debugStatus.collision = 0;
                    break;
                case 30:
                    if (!w.debugStatus.itemPutZone)
                        w.debugStatus.itemPutZone = 1;
                    else
                        w.debugStatus.itemPutZone = 0;
                    break;
                case 41:
                {
                    w.debugStatus.bgm++;
                    if (w.debugStatus.bgm != -1)
                    {
                        SndBgmLoad(w.debugStatus.bgm * 10 + 100);
                        SndBgmPlay(0);
                    }
                    else
                        SndBgmStop();
                    break;
                }
                case 50:
                    if (!w.debugStatus.viewInfo)
                        w.debugStatus.viewInfo = 1;
                    else
                        w.debugStatus.viewInfo = 0;
                    break;
                case 70:
                    if (!w.debugStatus.parameter)
                        w.debugStatus.parameter = 1;
                    else
                        w.debugStatus.parameter = 0;
                    break;
                case 90:
                    w.debugStatus.eventTest++;
                    break;
                case 100:
                {
                    if (w.debugStatus.reloadEnemyId < 4)
                        w.debugStatus.reloadEnemyId++;
                    else
                        w.debugStatus.reloadEnemyId = 0;
                    break;
                }
                case 110:
                    if (!w.debugStatus.lightMode)
                        w.debugStatus.lightMode = 1;
                    else
                        w.debugStatus.lightMode = 0;
                    break;
                case 120:
                {
                    if (w.debugStatus.setStatus == 5)
                        w.debugStatus.setStatus = 0;
                    else
                        w.debugStatus.setStatus++;
                    break;
                }
                case 130:
                    w.debugStatus.sePlay++;
                    break;
                case 140:
                {
                    if (w.debugStatus.charaKey >= 5)
                        w.debugStatus.charaKey = 0;
                    else
                        w.debugStatus.charaKey++;
                    break;
                }
                case 150:
                {
                    if (w.debugStatus.ultraMan == 2)
                        w.debugStatus.ultraMan = 0;
                    else
                        w.debugStatus.ultraMan++;
                    break;
                }
                }
            }
            if (CGamePad_Down(GamePad, 32768))
            {
                switch (int(DebugInfoCode->codes[int(w.debugInfoPage)]))
                {
                case 10:
                    if (!w.debugStatus.miniMapView)
                        w.debugStatus.miniMapView = 1;
                    else
                        w.debugStatus.miniMapView = 0;
                    break;
                case 20:
                    if (!w.debugStatus.collision)
                        w.debugStatus.collision = 1;
                    else
                        w.debugStatus.collision = 0;
                    break;
                case 30:
                    if (!w.debugStatus.itemPutZone)
                        w.debugStatus.itemPutZone = 1;
                    else
                        w.debugStatus.itemPutZone = 0;
                    break;
                case 41:
                {
                    if (w.debugStatus.bgm >= 0)
                        w.debugStatus.bgm--;
                    if (w.debugStatus.bgm != -1)
                    {
                        SndBgmLoad(w.debugStatus.bgm * 10 + 100);
                        SndBgmPlay(0);
                    }
                    else
                        SndBgmStop();
                    break;
                }
                case 50:
                    if (!w.debugStatus.viewInfo)
                        w.debugStatus.viewInfo = 1;
                    else
                        w.debugStatus.viewInfo = 0;
                    break;
                case 70:
                    if (!w.debugStatus.parameter)
                        w.debugStatus.parameter = 1;
                    else
                        w.debugStatus.parameter = 0;
                    break;
                case 90:
                {
                    if (w.debugStatus.eventTest > 0)
                        w.debugStatus.eventTest--;
                    break;
                }
                case 100:
                {
                    if (w.debugStatus.reloadEnemyId > 0)
                        w.debugStatus.reloadEnemyId--;
                    else
                        w.debugStatus.reloadEnemyId = 4;
                    break;
                }
                case 110:
                    if (!w.debugStatus.lightMode)
                        w.debugStatus.lightMode = 1;
                    else
                        w.debugStatus.lightMode = 0;
                    break;
                case 120:
                {
                    if (!w.debugStatus.setStatus)
                        w.debugStatus.setStatus = 5;
                    else
                        w.debugStatus.setStatus--;
                    break;
                }
                case 130:
                    w.debugStatus.sePlay--;
                    break;
                case 140:
                {
                    if (w.debugStatus.charaKey <= 0)
                        w.debugStatus.charaKey = 5;
                    else
                        w.debugStatus.charaKey--;
                    break;
                }
                case 150:
                {
                    if (!w.debugStatus.ultraMan)
                        w.debugStatus.ultraMan = 2;
                    else
                        w.debugStatus.ultraMan--;
                    break;
                }
                }
            }
            if (CGamePad_Down(GamePad, 4))
            {
                switch (int(DebugInfoCode->codes[int(w.debugInfoPage)]))
                {
                case 90:
                {
                    if (w.debugStatus.eventTest > 0)
                        w.debugStatus.eventTest -= 10;
                    if (w.debugStatus.eventTest < 0)
                        w.debugStatus.eventTest = 0;
                    break;
                }
                case 100:
                {
                    if (w.debugStatus.reloadEnemyNum > 0)
                        w.debugStatus.reloadEnemyNum--;
                    else
                        w.debugStatus.reloadEnemyNum = 16;
                    break;
                }
                case 130:
                {
                    if (w.debugStatus.sePlay > 0)
                        w.debugStatus.sePlay -= 10;
                    if (w.debugStatus.sePlay < 0)
                        w.debugStatus.sePlay = 0;
                    break;
                }
                }
            }
            if (CGamePad_Down(GamePad, 8))
            {
                switch (int(DebugInfoCode->codes[int(w.debugInfoPage)]))
                {
                case 90:
                    w.debugStatus.eventTest += 10;
                    break;
                case 100:
                {
                    if (w.debugStatus.reloadEnemyNum < 16)
                        w.debugStatus.reloadEnemyNum++;
                    else
                        w.debugStatus.reloadEnemyNum = 0;
                    break;
                }
                case 130:
                    w.debugStatus.sePlay += 10;
                    break;
                }
            }
        }
        return 0;
    }

    // void DebugInfomationDraw(): the debug information drawn by its page.
    DC_FUNCTION(0x1b3780, "DebugInfomationDraw__Fv", void, DebugInfomationDraw, ())
    {
        Frame<0x170> frame;
        Pointer<DebugInfoDrawFrame> debugInfoDrawFrame(frame + 0x0);
        Pointer<Float> values(frame + 0x0);
        Pointer<FVector> dataSlotPos(frame + 0xb0);
        Pointer<FVector> rotation(frame + 0xc0);
        Pointer<FVector> pos(frame + 0xd0);
        Pointer<FVector> ref(frame + 0xe0);
        Pointer<uint8_t> text(frame + 0x110);
        World &w = world();
        if (w.debugStatus.page != 1)
        {
            if (w.debugStatus.viewInfo)
            {
                dbgMsg().textLen = sprintf(AddressOf(DbgMsg, text), " ---Infomation---\n");
                sceVu0CopyVector(dataSlotPos, AddressOf(CharaMain, position));
                CObject_GetRotation2(CharaMain, rotation);
                CCamera_GetPos(w.dunCamera, pos);
                CCamera_GetRef(w.dunCamera, ref);
                values[42] = CCameraFollow_GetAngle(w.dunCamera);
                values[43] = CCameraFollow_GetDistance(w.dunCamera);
                Float height = CCameraFollow_GetHeight(w.dunCamera);
                Float x = dataSlotPos->x;
                int cellX = fptosi((x - 80.0f) / 160.0f);
                cellX *= 160;
                Float y = dataSlotPos->y;
                Float z = dataSlotPos->z;
                int cellZ = fptosi((z - 80.0f) / 160.0f);
                Float cellPosZ = Float(cellZ * 160);
                Float x2 = pos->x - Float(cellX) - 160.0f;
                Float y2 = pos->y;
                Float z2 = pos->z - cellPosZ - 160.0f;
                Float x3 = ref->x - Float(cellX) - 160.0f;
                Float y3 = ref->y;
                Float z3 = ref->z - cellPosZ - 160.0f;
                int length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), "gpos %.2f/ %.2f/ %.2f\n", Double(x), Double(y), Double(z));
                dbgMsg().textLen += length;
                length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), "lpos %.2f/ %.2f/ %.2f\n", Double(x - Float(cellX) - 160.0f), Double(y), Double(z - cellPosZ - 160.0f));
                dbgMsg().textLen += length;
                length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), "rot %.2f/ %.2f/ %.2f\n", Double(rotation->x), Double(rotation->y), Double(rotation->z));
                dbgMsg().textLen += length;
                length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, "CAM\n");
                dbgMsg().textLen += length;
                length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), "cpos %.2f/ %.2f/ %.2f\n", Double(pos->x), Double(pos->y), Double(pos->z));
                dbgMsg().textLen += length;
                length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), "cref %.2f/ %.2f/ %.2f\n", Double(ref->x), Double(ref->y), Double(ref->z));
                dbgMsg().textLen += length;
                length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), "lcpos %.2f/ %.2f/ %.2f\n", Double(x2), Double(y2), Double(z2));
                dbgMsg().textLen += length;
                length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), "lcref %.2f/ %.2f/ %.2f\n", Double(x3), Double(y3), Double(z3));
                dbgMsg().textLen += length;
                length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), "Angle = %.3f\n", Double(values[42]));
                dbgMsg().textLen += length;
                length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), "Dist = %.3f\n", Double(values[43]));
                dbgMsg().textLen += length;
                length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), "Height = %.3f\n", Double(height));
                dbgMsg().textLen += length;
                length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), "RANDOM MAP CODE = %d\n", w.nowDngMap->randomSeed);
                dbgMsg().textLen += length;
                length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, "WeaponList Ver 2000/%d\n", *VERSION_VOL);
                dbgMsg().textLen += length;
                CDungeonEventMan_SearchDataSlotPos(w.dunEventMan, dataSlotPos);
                int dataNum = CDungeonEventMan_GetDataNum(w.dunEventMan);
                length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, "EventID = %d\n", dataNum);
                dbgMsg().textLen += length;
                MGFillBox(Rect(512, 640, 4096, 1792), 8, 8, 8, 96);
                CDebugFont_Draw(DbgMsg);
            }
        }
        else
        {
            dbgMsg().textLen = sprintf(AddressOf(DbgMsg, text), 0x29bac8);
            copyBytes(AddressOf(debugInfoDrawFrame, switchNames[0]), 0x2a1fa8, 16);
            uint64_t names = debugSetting44Names().names45;
            copyBytes(AddressOf(debugInfoDrawFrame, statusNames[0]), 0x26b160, 16);
            *AddressOf(debugInfoDrawFrame, statusNames[4]).as<uint64_t>() = names;
            uint32_t name = debugSetting50Names().name2;
            copyBytes(AddressOf(debugInfoDrawFrame, ultraManNames[0]), 0x26b178, 8);
            debugInfoDrawFrame->ultraManNames[2] = name;
            for (int code = 0; turn(DebugInfoMsg[code]); code++)
            {
                if (w.debugInfoPage == code)
                {
                    int length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, 0x29bad0);
                    dbgMsg().textLen += length;
                }
                else
                {
                    int length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, 0x29bad8);
                    dbgMsg().textLen += length;
                }
                switch (int(DebugInfoCode->codes[code]))
                {
                case 0:
                {
                    int length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, DebugInfoMsg[code]);
                    dbgMsg().textLen += length;
                    break;
                }
                case 10:
                {
                    int length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), DebugInfoMsg[code], debugInfoDrawFrame->switchNames[w.debugStatus.miniMapView]);
                    dbgMsg().textLen += length;
                    break;
                }
                case 20:
                {
                    int length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), DebugInfoMsg[code], debugInfoDrawFrame->switchNames[w.debugStatus.collision]);
                    dbgMsg().textLen += length;
                    break;
                }
                case 30:
                {
                    int length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), DebugInfoMsg[code], debugInfoDrawFrame->switchNames[w.debugStatus.itemPutZone]);
                    dbgMsg().textLen += length;
                    break;
                }
                case 40:
                {
                    int length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, DebugInfoMsg[code], w.debugStatus.setting20);
                    dbgMsg().textLen += length;
                    break;
                }
                case 41:
                {
                    if (w.debugStatus.bgm == -1)
                    {
                        int length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, DebugInfoMsg[code], Address("OFF"));
                        dbgMsg().textLen += length;
                    }
                    else
                    {
                        sprintf(text, "%d", w.debugStatus.bgm + 1);
                        int length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, DebugInfoMsg[code], text);
                        dbgMsg().textLen += length;
                    }
                    break;
                }
                case 50:
                {
                    int length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), DebugInfoMsg[code], debugInfoDrawFrame->switchNames[w.debugStatus.viewInfo]);
                    dbgMsg().textLen += length;
                    break;
                }
                case 70:
                {
                    int length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), DebugInfoMsg[code], debugInfoDrawFrame->switchNames[w.debugStatus.parameter]);
                    dbgMsg().textLen += length;
                    break;
                }
                case 80:
                {
                    int length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, DebugInfoMsg[code]);
                    dbgMsg().textLen += length;
                    break;
                }
                case 90:
                {
                    int length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, DebugInfoMsg[code], w.debugStatus.eventTest);
                    dbgMsg().textLen += length;
                    break;
                }
                case 100:
                {
                    int length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, DebugInfoMsg[code], w.debugStatus.reloadEnemyId, w.debugStatus.reloadEnemyNum);
                    dbgMsg().textLen += length;
                    break;
                }
                case 110:
                {
                    int length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), DebugInfoMsg[code], debugInfoDrawFrame->lightModeNames[w.debugStatus.lightMode]);
                    dbgMsg().textLen += length;
                    break;
                }
                case 120:
                {
                    int length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), DebugInfoMsg[code], debugInfoDrawFrame->statusNames[w.debugStatus.setStatus]);
                    dbgMsg().textLen += length;
                    break;
                }
                case 130:
                {
                    int length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, DebugInfoMsg[code], w.debugStatus.sePlay);
                    dbgMsg().textLen += length;
                    break;
                }
                case 140:
                {
                    int length = sprintf(dbgMsg().textLen + AddressOf(DbgMsg, text).address, DebugInfoMsg[code], w.debugStatus.charaKey);
                    dbgMsg().textLen += length;
                    break;
                }
                case 150:
                {
                    int length = sprintf(AddressOf(DbgMsg, text[dbgMsg().textLen]), DebugInfoMsg[code], debugInfoDrawFrame->ultraManNames[w.debugStatus.ultraMan]);
                    dbgMsg().textLen += length;
                    break;
                }
                }
            }
            MGFillBox(Rect(512, 640, 4096, 1792), 8, 8, 8, 96);
            CDebugFont_Draw(DbgMsg);
        }
    }

    // DebugInfomationInit(): a leaf (no calls).
    DC_FUNCTION(0x1b46f0, "DebugInfomationInit__Fv", void, DebugInfomationInit, ())
    {
        World &w = world();
        w.debugStatus.page = 0;
        w.debugStatus.setting04 = 0;
        w.debugStatus.setting08 = 0;
        w.debugStatus.miniMapView = 0;
        w.debugStatus.collision = 1;
        w.debugStatus.itemPutZone = 0;
        w.debugStatus.viewInfo = 0;
        w.debugStatus.setting1C = 0;
        w.debugStatus.setting20 = 150;
        w.debugStatus.bgm = -1;
        w.debugStatus.parameter = 0;
        w.debugStatus.eventTest = 100;
        w.debugStatus.eventReload = 0;
        w.debugStatus.enemyNum = 16;
        w.debugStatus.reloadEnemyId = 0;
        w.debugStatus.reloadEnemyNum = 16;
        w.debugStatus.lightMode = 0;
        w.debugStatus.setStatus = 0;
        w.debugStatus.sePlay = 400;
        w.debugStatus.charaKey = 1;
        w.debugStatus.ultraMan = 0;
    }
}
