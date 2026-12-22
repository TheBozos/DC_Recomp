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
            w.debugStatus.setting30 = 1;
            CGamePad_AutoRepeatOff(GamePad);
            CGamePad_MenuModeOff(GamePad);
            return 40;
        }
        if (CGamePad_Down(GamePad, 32))
        {
            int codes = DebugInfoCode->codes[int(w.debugInfoPage)];
            if (codes == 140)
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
                    Member(CDungeonEventData, word3C, uint32_t(dunEventMan + i * 64 + 4156)) = -1;
                }
                printf(int(0x29bae8 /* "trap num = %d\n" */), int(CDungeonMap_SetCharaDoor(w.nowDngMap, w.debugStatus.setting4C)));
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                for (int i = 0; turn(i < 48); i++)
                {
                    nowDngMap->events[i].kind = -1;
                    nowDngMap->events[i].word2C = 0;
                }
                for (int i = 0; turn(i < 24); i++)
                {
                    nowDngMap->treasureBoxes[i].used = 0;
                    nowDngMap->treasureBoxes[i].angle = 0.0f;
                    nowDngMap->treasureBoxes[i].itemTrap = 0;
                }
                nowDngMap->treasureBoxCount = 0;
                for (int i = 0; turn(i < 8); i++)
                    nowDngMap->atlaBalls[i].active = 0;
                nowDngMap->atlaBallCount = 0;
                int i = 0;
                for (;;)
                {
                    if (i >= 4)
                    {
                        Pointer<DngMap> nowDngMap2 = w.nowDngMap;
                        CDungeonEventMan_SetupEvent(w.dunEventMan, nowDngMap2, nowDngMap2->mapNumber);
                        return 140;
                    }
                    loopTurned();
                    nowDngMap->roomLinks[i].boxSet = 0;
                    i++;
                }
            }
            if (codes != 130)
            {
                if (codes == 120)
                {
                    w.debugStatus.page = 0;
                    CGamePad_AutoRepeatOff(GamePad);
                    CGamePad_MenuModeOff(GamePad);
                    return 120;
                }
                if (codes == 90)
                {
                    w.debugStatus.page = 0;
                    w.debugStatus.setting30 = 0;
                    CGamePad_AutoRepeatOff(GamePad);
                    CGamePad_MenuModeOff(GamePad);
                    return 90;
                }
                if (codes == 80)
                {
                    w.debugStatus.page = 0;
                    CGamePad_AutoRepeatOff(GamePad);
                    CGamePad_MenuModeOff(GamePad);
                    return 80;
                }
                if (codes == 100)
                {
                    w.debugStatus.page = 0;
                    CGamePad_AutoRepeatOff(GamePad);
                    CGamePad_MenuModeOff(GamePad);
                    return 100;
                }
                if (codes == 60)
                {
                    w.debugStatus.page = 0;
                    CGamePad_AutoRepeatOff(GamePad);
                    CGamePad_MenuModeOff(GamePad);
                    return 60;
                }
                if (codes == 40)
                {
                    w.debugStatus.page = 0;
                    CGamePad_AutoRepeatOff(GamePad);
                    CGamePad_MenuModeOff(GamePad);
                    return 40;
                }
            }
            else
                SndSePlay(w.debugStatus.setting48, -1, 0);
        }
        int i;
        for (i = 0; turn(DebugInfoCode->codes[i] != 0xffffffff); i++)
        {
        }
        if (!w.debugStatus.setting08)
        {
            if (CGamePad_Down(GamePad, 16384))
            {
                int debugInfoPage = w.debugInfoPage;
                if (debugInfoPage == i - 1)
                    w.debugInfoPage = 0;
                else
                    w.debugInfoPage = debugInfoPage + 1;
            }
            if (CGamePad_Down(GamePad, 4096))
            {
                int debugInfoPage = w.debugInfoPage;
                if (!debugInfoPage)
                    w.debugInfoPage = i - 1;
                else
                    w.debugInfoPage = debugInfoPage - 1;
            }
            if (CGamePad_Down(GamePad, 8192))
            {
                int codes = DebugInfoCode->codes[int(w.debugInfoPage)];
                if (codes != 140)
                {
                    if (codes != 130)
                    {
                        if (codes != 120)
                        {
                            if (codes != 110)
                            {
                                if (codes != 90)
                                {
                                    if (codes != 41)
                                    {
                                        if (codes != 100)
                                        {
                                            if (codes != 150)
                                            {
                                                if (codes != 70)
                                                {
                                                    if (codes != 50)
                                                    {
                                                        if (codes != 30)
                                                        {
                                                            if (codes != 20)
                                                            {
                                                                if (codes == 10)
                                                                {
                                                                    if (!w.debugStatus.setting0C)
                                                                        w.debugStatus.setting0C = 1;
                                                                    else
                                                                        w.debugStatus.setting0C = 0;
                                                                }
                                                            }
                                                            else if (!w.debugStatus.setting14)
                                                                w.debugStatus.setting14 = 1;
                                                            else
                                                                w.debugStatus.setting14 = 0;
                                                        }
                                                        else if (!w.debugStatus.setting18)
                                                            w.debugStatus.setting18 = 1;
                                                        else
                                                            w.debugStatus.setting18 = 0;
                                                    }
                                                    else if (!w.debugStatus.setting10)
                                                        w.debugStatus.setting10 = 1;
                                                    else
                                                        w.debugStatus.setting10 = 0;
                                                }
                                                else if (!w.debugStatus.setting28)
                                                    w.debugStatus.setting28 = 1;
                                                else
                                                    w.debugStatus.setting28 = 0;
                                            }
                                            else
                                            {
                                                int setting50 = w.debugStatus.setting50;
                                                if (setting50 == 2)
                                                    w.debugStatus.setting50 = 0;
                                                else
                                                    w.debugStatus.setting50 = setting50 + 1;
                                            }
                                        }
                                        else
                                        {
                                            int setting38 = w.debugStatus.setting38;
                                            if (setting38 < 4)
                                                w.debugStatus.setting38 = setting38 + 1;
                                            else
                                                w.debugStatus.setting38 = 0;
                                        }
                                    }
                                    else
                                    {
                                        w.debugStatus.setting24++;
                                        int setting24 = w.debugStatus.setting24;
                                        if (setting24 != -1)
                                        {
                                            SndBgmLoad(setting24 * 10 + 100);
                                            SndBgmPlay(0);
                                        }
                                        else
                                            SndBgmStop();
                                    }
                                }
                                else
                                    w.debugStatus.setting2C++;
                            }
                            else if (!w.debugStatus.setting40)
                                w.debugStatus.setting40 = 1;
                            else
                                w.debugStatus.setting40 = 0;
                        }
                        else
                        {
                            int setting44 = w.debugStatus.setting44;
                            if (setting44 == 5)
                                w.debugStatus.setting44 = 0;
                            else
                                w.debugStatus.setting44 = setting44 + 1;
                        }
                    }
                    else
                        w.debugStatus.setting48++;
                }
                else
                {
                    int setting4C = w.debugStatus.setting4C;
                    if (setting4C >= 5)
                        w.debugStatus.setting4C = 0;
                    else
                        w.debugStatus.setting4C = setting4C + 1;
                }
            }
            if (CGamePad_Down(GamePad, 32768))
            {
                int codes = DebugInfoCode->codes[int(w.debugInfoPage)];
                if (codes == 140)
                {
                    int setting4C = w.debugStatus.setting4C;
                    if (setting4C <= 0)
                        w.debugStatus.setting4C = 5;
                    else
                        w.debugStatus.setting4C = setting4C - 1;
                }
                else if (codes == 130)
                    w.debugStatus.setting48--;
                else if (codes == 120)
                {
                    int setting44 = w.debugStatus.setting44;
                    if (!setting44)
                        w.debugStatus.setting44 = 5;
                    else
                        w.debugStatus.setting44 = setting44 - 1;
                }
                else if (codes == 110)
                {
                    if (!w.debugStatus.setting40)
                        w.debugStatus.setting40 = 1;
                    else
                        w.debugStatus.setting40 = 0;
                }
                else if (codes != 90)
                {
                    if (codes != 41)
                    {
                        if (codes != 100)
                        {
                            if (codes != 150)
                            {
                                if (codes != 70)
                                {
                                    if (codes != 50)
                                    {
                                        if (codes != 30)
                                        {
                                            if (codes != 20)
                                            {
                                                if (codes == 10)
                                                {
                                                    if (!w.debugStatus.setting0C)
                                                        w.debugStatus.setting0C = 1;
                                                    else
                                                        w.debugStatus.setting0C = 0;
                                                }
                                            }
                                            else if (!w.debugStatus.setting14)
                                                w.debugStatus.setting14 = 1;
                                            else
                                                w.debugStatus.setting14 = 0;
                                        }
                                        else if (!w.debugStatus.setting18)
                                            w.debugStatus.setting18 = 1;
                                        else
                                            w.debugStatus.setting18 = 0;
                                    }
                                    else if (!w.debugStatus.setting10)
                                        w.debugStatus.setting10 = 1;
                                    else
                                        w.debugStatus.setting10 = 0;
                                }
                                else if (!w.debugStatus.setting28)
                                    w.debugStatus.setting28 = 1;
                                else
                                    w.debugStatus.setting28 = 0;
                            }
                            else
                            {
                                int setting50 = w.debugStatus.setting50;
                                if (!setting50)
                                    w.debugStatus.setting50 = 2;
                                else
                                    w.debugStatus.setting50 = setting50 - 1;
                            }
                        }
                        else
                        {
                            int setting38 = w.debugStatus.setting38;
                            if (setting38 > 0)
                                w.debugStatus.setting38 = setting38 - 1;
                            else
                                w.debugStatus.setting38 = 4;
                        }
                    }
                    else
                    {
                        int setting24 = w.debugStatus.setting24;
                        if (setting24 >= 0)
                            w.debugStatus.setting24 = setting24 - 1;
                        int setting242 = w.debugStatus.setting24;
                        if (setting242 != -1)
                        {
                            SndBgmLoad(setting242 * 10 + 100);
                            SndBgmPlay(0);
                        }
                        else
                            SndBgmStop();
                    }
                }
                else
                {
                    int setting2C = w.debugStatus.setting2C;
                    if (setting2C > 0)
                        w.debugStatus.setting2C = setting2C - 1;
                }
            }
            if (CGamePad_Down(GamePad, 4))
            {
                int codes = DebugInfoCode->codes[int(w.debugInfoPage)];
                if (codes != 130)
                {
                    if (codes != 100)
                    {
                        if (codes == 90)
                        {
                            int setting2C = w.debugStatus.setting2C;
                            if (setting2C > 0)
                                w.debugStatus.setting2C = setting2C - 10;
                            if (w.debugStatus.setting2C < 0)
                                w.debugStatus.setting2C = 0;
                        }
                    }
                    else
                    {
                        int setting3C = w.debugStatus.setting3C;
                        if (setting3C > 0)
                            w.debugStatus.setting3C = setting3C - 1;
                        else
                            w.debugStatus.setting3C = 16;
                    }
                }
                else
                {
                    int setting48 = w.debugStatus.setting48;
                    if (setting48 > 0)
                        w.debugStatus.setting48 = setting48 - 10;
                    if (w.debugStatus.setting48 < 0)
                        w.debugStatus.setting48 = 0;
                }
            }
            if (CGamePad_Down(GamePad, 8))
            {
                int codes = DebugInfoCode->codes[int(w.debugInfoPage)];
                if (codes != 130)
                {
                    if (codes != 100)
                    {
                        if (codes == 90)
                            w.debugStatus.setting2C += 10;
                    }
                    else
                    {
                        int setting3C = w.debugStatus.setting3C;
                        if (setting3C < 16)
                            w.debugStatus.setting3C = setting3C + 1;
                        else
                            w.debugStatus.setting3C = 0;
                    }
                }
                else
                    w.debugStatus.setting48 += 10;
            }
        }
        return 0;
    }

    // void DebugInfomationDraw(): the debug information drawn by its page.
    DC_FUNCTION(0x1b3780, "DebugInfomationDraw__Fv", void, DebugInfomationDraw, ())
    {
        Frame<0x170> frame;
        Pointer<DebugInfoDrawFrame> debugInfoDrawFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xb0);
        Pointer<FVector> vector2(frame + 0xc0);
        Pointer<FVector> vector3(frame + 0xd0);
        Pointer<FVector> vector4(frame + 0xe0);
        Pointer<IntRect> intRect(frame + 0x130);
        Pointer<IntRect> intRect2(frame + 0x140);
        World &w = world();
        if (w.debugStatus.page != 1)
        {
            if (w.debugStatus.setting10)
            {
                dbgMsg().textLen = sprintf(int(0x1eb60ec), int(0x29b950 /* " ---Infomation---\n" */));
                sceVu0CopyVector(vector.address, 0x1ea1d30);
                CObject_GetRotation2(CharaMain, vector2);
                CCamera_GetPos(w.dunCamera, vector3);
                CCamera_GetRef(w.dunCamera, vector4);
                *Pointer<uint32_t>(frame + 0xa8) = CCameraFollow_GetAngle(w.dunCamera).bits;
                *Pointer<uint32_t>(frame + 0xac) = CCameraFollow_GetDistance(w.dunCamera).bits;
                Float height = CCameraFollow_GetHeight(w.dunCamera);
                Float x4 = vector->x;
                int fptosi2 = fptosi((x4 - 80.0f) / 160.0f);
                int n = fptosi2 * 160;
                Float y4 = vector->y;
                Float z = vector->z;
                int fptosi3 = fptosi((z - 80.0f) / 160.0f);
                Float f2 = Float(fptosi3 * 160);
                Float f3 = Float(n);
                Float f4 = vector3->x - f3 - 160.0f;
                Float y5 = vector3->y;
                Float f5 = vector3->z - f2 - 160.0f;
                Float f6 = vector4->x - f3 - 160.0f;
                Float y6 = vector4->y;
                Float f7 = vector4->z - f2 - 160.0f;
                int fptodp2 = fptodp(x4);
                int fptodp3 = fptodp(y4);
                int fptodp4 = fptodp(z);
                int sprintf2 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(0x29b970 /* "gpos %.2f/ %.2f/ %.2f\n" */), fptodp2, fptodp3, fptodp4);
                dbgMsg().textLen += sprintf2;
                int fptodp5 = fptodp(x4 - Float(n) - 160.0f);
                int fptodp6 = fptodp(y4);
                int fptodp7 = fptodp(z - f2 - 160.0f);
                int sprintf3 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(0x29b990 /* "lpos %.2f/ %.2f/ %.2f\n" */), fptodp5, fptodp6, fptodp7);
                dbgMsg().textLen += sprintf3;
                int fptodp8 = fptodp(vector2->x);
                int fptodp9 = fptodp(vector2->y);
                int fptodp10 = fptodp(vector2->z);
                int sprintf4 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(0x29b9b0 /* "rot %.2f/ %.2f/ %.2f\n" */), fptodp8, fptodp9, fptodp10);
                dbgMsg().textLen += sprintf4;
                int sprintf5 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(0x29b9c8 /* "CAM\n" */));
                dbgMsg().textLen += sprintf5;
                int fptodp11 = fptodp(vector3->x);
                int fptodp12 = fptodp(vector3->y);
                int fptodp13 = fptodp(vector3->z);
                int sprintf6 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(0x29b9d0 /* "cpos %.2f/ %.2f/ %.2f\n" */), fptodp11, fptodp12, fptodp13);
                dbgMsg().textLen += sprintf6;
                int fptodp14 = fptodp(vector4->x);
                int fptodp15 = fptodp(vector4->y);
                int fptodp16 = fptodp(vector4->z);
                int sprintf7 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(0x29b9f0 /* "cref %.2f/ %.2f/ %.2f\n" */), fptodp14, fptodp15, fptodp16);
                dbgMsg().textLen += sprintf7;
                int fptodp17 = fptodp(f4);
                int fptodp18 = fptodp(y5);
                int fptodp19 = fptodp(f5);
                int sprintf8 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(0x29ba10 /* "lcpos %.2f/ %.2f/ %.2f\n" */), fptodp17, fptodp18, fptodp19);
                dbgMsg().textLen += sprintf8;
                int fptodp20 = fptodp(f6);
                int fptodp21 = fptodp(y6);
                int fptodp22 = fptodp(f7);
                int sprintf9 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(0x29ba30 /* "lcref %.2f/ %.2f/ %.2f\n" */), fptodp20, fptodp21, fptodp22);
                dbgMsg().textLen += sprintf9;
                int fptodp23 = fptodp(asFloat(*Pointer<uint32_t>(frame + 0xa8)));
                int sprintf10 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(0x29ba48 /* "Angle = %.3f\n" */), fptodp23);
                dbgMsg().textLen += sprintf10;
                int fptodp24 = fptodp(asFloat(*Pointer<uint32_t>(frame + 0xac)));
                int sprintf11 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(0x29ba58 /* "Dist = %.3f\n" */), fptodp24);
                dbgMsg().textLen += sprintf11;
                int fptodp25 = fptodp(height);
                int sprintf12 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(0x29ba68 /* "Height = %.3f\n" */), fptodp25);
                dbgMsg().textLen += sprintf12;
                int sprintf13 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(0x29ba80 /* "RANDOM MAP CODE = %d\n" */), int(w.nowDngMap->randomSeed));
                dbgMsg().textLen += sprintf13;
                int sprintf14 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(0x29baa0 /* "WeaponList Ver 2000/%d\n" */), int(*VERSION_VOL));
                dbgMsg().textLen += sprintf14;
                CDungeonEventMan_SearchDataSlotPos(w.dunEventMan, vector);
                int dataNum = CDungeonEventMan_GetDataNum(w.dunEventMan);
                int sprintf15 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(0x29bab8 /* "EventID = %d\n" */), dataNum);
                dbgMsg().textLen += sprintf15;
                intRect->x = 512;
                intRect->y = 640;
                intRect->w = 4096;
                intRect->h = 1792;
                MGFillBox(intRect, 8, 8, 8, 96);
                CDebugFont_Draw(DbgMsg);
            }
        }
        else
        {
            dbgMsg().textLen = sprintf(int(0x1eb60ec), int(0x29bac8));
            *Pointer<uint64_t>(frame + 0x150) = *Pointer<uint64_t>(0x2a1fa8);
            *Pointer<uint64_t>(frame + 0x158) = *Pointer<uint64_t>(0x2a1fb0);
            uint64_t names45 = debugSetting44Names().names45;
            *Pointer<Quad>(frame + 0xf0) = *Pointer<Quad>(0x26b160);
            *Pointer<uint64_t>(frame + 0xf0 + 16) = names45;
            Float name2 = asFloat(debugSetting50Names().name2);
            *Pointer<uint64_t>(frame + 0x160) = *Pointer<uint64_t>(0x26b178);
            debugInfoDrawFrame->setting50Names[2] = name2.bits;
            for (int i = 0; turn(DebugInfoMsg[i]); i++)
            {
                if (w.debugInfoPage == i)
                {
                    int sprintf2 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(0x29bad0));
                    dbgMsg().textLen += sprintf2;
                }
                else
                {
                    int sprintf2 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(0x29bad8));
                    dbgMsg().textLen += sprintf2;
                }
                int codes = DebugInfoCode->codes[i];
                if (codes != 140)
                {
                    if (codes != 130)
                    {
                        if (codes != 120)
                        {
                            if (codes != 90)
                            {
                                if (codes != 110)
                                {
                                    if (codes != 80)
                                    {
                                        if (codes != 100)
                                        {
                                            if (codes != 150)
                                            {
                                                if (codes != 10)
                                                {
                                                    if (codes != 30)
                                                    {
                                                        if (codes != 50)
                                                        {
                                                            if (codes != 20)
                                                            {
                                                                if (codes != 70)
                                                                {
                                                                    if (codes != 41)
                                                                    {
                                                                        if (codes != 40)
                                                                        {
                                                                            if (!codes)
                                                                            {
                                                                                int sprintf2 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(DebugInfoMsg[i]));
                                                                                dbgMsg().textLen += sprintf2;
                                                                            }
                                                                        }
                                                                        else
                                                                        {
                                                                            int sprintf2 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(DebugInfoMsg[i]), int(w.debugStatus.setting20));
                                                                            dbgMsg().textLen += sprintf2;
                                                                        }
                                                                    }
                                                                    else
                                                                    {
                                                                        int setting24 = w.debugStatus.setting24;
                                                                        if (setting24 == -1)
                                                                        {
                                                                            int sprintf2 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(DebugInfoMsg[i]), int(0x29b8c8 /* "OFF" */));
                                                                            dbgMsg().textLen += sprintf2;
                                                                        }
                                                                        else
                                                                        {
                                                                            sprintf(int(frame + 0x110), int(0x29bae0 /* "%d" */), int(setting24 + 1));
                                                                            int sprintf2 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(DebugInfoMsg[i]), int(frame + 0x110));
                                                                            dbgMsg().textLen += sprintf2;
                                                                        }
                                                                    }
                                                                }
                                                                else
                                                                {
                                                                    int sprintf2 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(DebugInfoMsg[i]), int(debugInfoDrawFrame->switchNames[w.debugStatus.setting28]));
                                                                    dbgMsg().textLen += sprintf2;
                                                                }
                                                            }
                                                            else
                                                            {
                                                                int sprintf2 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(DebugInfoMsg[i]), int(debugInfoDrawFrame->switchNames[w.debugStatus.setting14]));
                                                                dbgMsg().textLen += sprintf2;
                                                            }
                                                        }
                                                        else
                                                        {
                                                            int sprintf2 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(DebugInfoMsg[i]), int(debugInfoDrawFrame->switchNames[w.debugStatus.setting10]));
                                                            dbgMsg().textLen += sprintf2;
                                                        }
                                                    }
                                                    else
                                                    {
                                                        int sprintf2 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(DebugInfoMsg[i]), int(debugInfoDrawFrame->switchNames[w.debugStatus.setting18]));
                                                        dbgMsg().textLen += sprintf2;
                                                    }
                                                }
                                                else
                                                {
                                                    int sprintf2 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(DebugInfoMsg[i]), int(debugInfoDrawFrame->switchNames[w.debugStatus.setting0C]));
                                                    dbgMsg().textLen += sprintf2;
                                                }
                                            }
                                            else
                                            {
                                                int sprintf2 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(DebugInfoMsg[i]), int(debugInfoDrawFrame->setting50Names[w.debugStatus.setting50]));
                                                dbgMsg().textLen += sprintf2;
                                            }
                                        }
                                        else
                                        {
                                            int sprintf2 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(DebugInfoMsg[i]), int(w.debugStatus.setting38), int(w.debugStatus.setting3C));
                                            dbgMsg().textLen += sprintf2;
                                        }
                                    }
                                    else
                                    {
                                        int sprintf2 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(DebugInfoMsg[i]));
                                        dbgMsg().textLen += sprintf2;
                                    }
                                }
                                else
                                {
                                    int sprintf2 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(DebugInfoMsg[i]), int(debugInfoDrawFrame->switchNames2[w.debugStatus.setting40]));
                                    dbgMsg().textLen += sprintf2;
                                }
                            }
                            else
                            {
                                int sprintf2 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(DebugInfoMsg[i]), int(w.debugStatus.setting2C));
                                dbgMsg().textLen += sprintf2;
                            }
                        }
                        else
                        {
                            int sprintf2 = sprintf(int(dbgMsg().textLen + DbgMsg.address + 28), int(DebugInfoMsg[i]), int(debugInfoDrawFrame->setting44Names[w.debugStatus.setting44]));
                            dbgMsg().textLen += sprintf2;
                        }
                    }
                    else
                    {
                        int sprintf2 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(DebugInfoMsg[i]), int(w.debugStatus.setting48));
                        dbgMsg().textLen += sprintf2;
                    }
                }
                else
                {
                    int sprintf2 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(DebugInfoMsg[i]), int(w.debugStatus.setting4C));
                    dbgMsg().textLen += sprintf2;
                }
            }
            intRect2->x = 512;
            intRect2->y = 640;
            intRect2->w = 4096;
            intRect2->h = 1792;
            MGFillBox(intRect2, 8, 8, 8, 96);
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
        w.debugStatus.setting0C = 0;
        w.debugStatus.setting14 = 1;
        w.debugStatus.setting18 = 0;
        w.debugStatus.setting10 = 0;
        w.debugStatus.setting1C = 0;
        w.debugStatus.setting20 = 150;
        w.debugStatus.setting24 = -1;
        w.debugStatus.setting28 = 0;
        w.debugStatus.setting2C = 100;
        w.debugStatus.setting30 = 0;
        w.debugStatus.setting34 = 16;
        w.debugStatus.setting38 = 0;
        w.debugStatus.setting3C = 16;
        w.debugStatus.setting40 = 0;
        w.debugStatus.setting44 = 0;
        w.debugStatus.setting48 = 400;
        w.debugStatus.setting4C = 1;
        w.debugStatus.setting50 = 0;
    }
}
