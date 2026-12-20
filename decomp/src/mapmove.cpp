// The menus' map move (InitMenuMove): the move screen opened by its mode (0 / 2 from the town, 1 / 5 the world map
// with the dungeons visited and cleared checked, 10 the end): its cursor and message presets, the map the party is
// on (MapNoTransFunc) and the one whose map loads (IsLoadMapNo: the furthest visited town, or a dungeon), the map's
// table entry, the world map's load into the buffer (StartLoadWorldMap). GetVisitInfo says whether a map was
// visited (a town) or its dungeon reached (QuestDungeon), with the story flags for the two towns that need them.
// The save data they read (the menu's copy of saveDataPtr) left guest RAM for the native world (world.h:
// menuSaveData).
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
        uint64_t shalf(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(half(call, a))));
        }
        uint64_t sbyte(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, a}));
        }

        // The move screen's work (0x1D9EDB0..0x1D9EDCC) is the typed record world().menuMove (world.h: MenuMove).
        constexpr uint32_t kMes = 0x1da3b10, kPad = 0x1cbc540, kTextures = 0x1c75870;
        constexpr uint32_t kPrintf = 0x104698, kVisitMap = 0x158800, kQuestDungeon = 0x158870;
    }

    // void InitMenuMove(int mode, int arg, void *buffer). s0 the buffer, s1 arg, s2 mode.
    DC_ROUTINE(0x207ef0, "InitMenuMove__FiiP1", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        // A field of the move screen's work (world().menuMove), with r1 the upper half the original's access leaves.
        const auto mv = [&](auto &field) -> auto & {
            r[1].ud[0] = 0x1da0000;
            return field;
        };
        const auto saveData = [&] { r[4].ud[0] = sx(world().saveDataPtr); };
        const auto print = [&](uint32_t text, uint32_t ret) {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(text);
            return call.callGuest(8, kPrintf, ret);
        };
        const auto preset = [&](uint32_t ret) {
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(kMes);
            return call.callGuest(8, 0x14da60, ret); // ClsMes::Preset
        };
        // The cursor's y by the map: 26 a row from 174.
        const auto cursorY = [&] {
            r[4].ud[0] = sx(mv(w.menuMove.map));
            r[3].ud[0] = sx(r[4].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + 0xae);
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1d90000;
            world().sysCur.y = f[0];
        };
        switch (call.from)
        {
        case 0x207f88: goto townPreset;
        case 0x207ff0: goto status;
        case 0x208010: goto stay;
        case 0x208028: goto menuMode;
        case 0x208044: goto worldMap;
        case 0x208050: goto config;
        case 0x208074: goto visited;
        case 0x20808c: goto clearPrinted;
        case 0x2080ac: goto shaft;
        case 0x2080cc: goto shaftOn;
        case 0x2080dc: goto mapNo;
        case 0x2080f0: goto config2;
        case 0x20810c: goto quest;
        case 0x208120: goto quested;
        case 0x208138: goto mapNo;
        case 0x20814c: goto mapPrinted;
        case 0x208160: goto transformed;
        case 0x208180: goto loadMap;
        case 0x2081a0: goto selectPrinted;
        case 0x2081b8: goto loadPrinted;
        case 0x2081e8: goto aligned;
        case 0x20820c: goto loading;
        case 0x208218: goto sync;
        case 0x208220: goto synced;
        case 0x208244: goto worldPreset;
        case 0x208280: goto endPreset;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[3].ud[0] = sx(world().saveDataPtr);
        w.menuSaveData = r[3].uw[0];
        mv(w.menuMove.mode) = r[18].uw[0];
        r[3].ud[0] = 0xa;
        if (r[18].ud[0] != 0xa)
        {
            r[3].ud[0] = 1;
            if (r[18].ud[0] != 1)
            {
                r[3].ud[0] = 5;
                if (r[18].ud[0] != 5)
                {
                    r[3].ud[0] = 2;
                    if (r[18].ud[0] != 2 && r[18].ud[0] != 0)
                        goto out;
                    // From the town: the first map, the cursor on it.
                    world().mapEscape = 0;
                    r[5].ud[0] = 1;
                    mv(w.menuMove.map) = 1;
                    mv(w.menuMove.message) = 1;
                    if (preset(0x207f88))
                        return;
                townPreset:
                    r[3].ud[0] = 3;
                    r[1].ud[0] = 0x1da0000;
                    commonMenuMes3(call.ram).maxRows = 3;
                    r[3].ud[0] = sx(0xffffffff);
                    r[1].ud[0] = 0x1da0000;
                    commonMenuMes3(call.ram).anchorMode = 0xffffffff;
                    cursorY();
                    world().worldMapFrame = 0;
                    world().worldMapTexture = 0;
                    goto out;
                }
                r[4].ud[0] = sx(w.menuSaveData);
                if (call.callGuest(8, 0x1581e0, 0x207ff0)) // CSaveData::GetDngStatus
                    return;
            status:
                world().menuUserStatus = r[2].uw[0];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = sx(kTextures);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = sx(0x29db68); // "stayfram"
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x208010)) // CTextureManager::GetTexture
                    return;
            stay:
                world().stayTexture = r[2].uw[0];
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = sx(kPad);
                r[5].ud[0] = 0x78;
                if (call.callGuest(8, 0x12b920, 0x208028)) // CGamePad::MenuModeOn
                    return;
            menuMode:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = sx(kPad);
                r[5].ud[0] = 0xf000;
                r[6].ud[0] = 0x1e;
                r[7].ud[0] = 5;
                if (call.callGuest(8, 0x12b560, 0x208044)) // CGamePad::SetAutoRepeat
                    return;
            }
        worldMap:
            // The world map: the game cleared (the config's + 0x38) opens the demon shaft once its map is visited.
            saveData();
            if (call.callGuest(8, 0x157b30, 0x208050)) // CSaveData::GetConfigData
                return;
        config:
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x38));
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x290000;
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(menuGrobalMapNoTbl(call.ram).mapNo13)));
                saveData();
                r[6] = {};
                if (call.callGuest(8, kVisitMap, 0x208074))
                    return;
            visited:
                if (sd(r[2].ud[0]) > 0)
                {
                    if (print(0x29db78, 0x20808c)) // "clear!!!!\n"
                        return;
                clearPrinted:
                    r[1].ud[0] = 0x290000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(menuGrobalMapNoTbl(call.ram).shaftMapNo)));
                    r[5].ud[0] = 0 < sd(r[2].ud[0]) ? 1 : 0;
                    r[5].ud[0] = r[5].ud[0] ^ 1;
                    saveData();
                    r[6] = {};
                    if (call.callGuest(8, kVisitMap, 0x2080ac))
                        return;
                shaft:
                    if (r[2].ud[0] == 0)
                        goto mapNo;
                    r[1].ud[0] = 0x290000;
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(menuGrobalMapNoTbl(call.ram).shaftMapNo)));
                    saveData();
                    r[6].ud[0] = 1;
                    if (call.callGuest(8, kVisitMap, 0x2080cc))
                        return;
                shaftOn:
                    if (print(0x29db90, 0x2080dc)) // "demon shaft On!!!!!\n"
                        return;
                    goto mapNo;
                }
            }
            saveData();
            if (call.callGuest(8, 0x157b30, 0x2080f0))
                return;
        config2:
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x38));
            if (r[2].ud[0] == 0)
            {
                if (print(0x29dba8, 0x20810c)) // "not clear \n"
                    return;
            }
        quest:
            saveData();
            r[5].ud[0] = 5;
            r[6] = {};
            if (call.callGuest(8, kQuestDungeon, 0x208120))
                return;
        quested:
            if (sd(r[2].ud[0]) <= 0)
            {
                if (print(0x29dbc0, 0x208138)) // "not toki no kairou\n"
                    return;
            }
        mapNo:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x29dbd8); // "MapNo = %d\n"
            r[5].ud[0] = sx(world().mapNo);
            if (call.callGuest(8, kPrintf, 0x20814c))
                return;
        mapPrinted:
            r[2].ud[0] = sx(0xffffffff);
            world().mapEscape = 0xffffffff;
            r[4].ud[0] = sx(world().mapNo);
            if (call.callGuest(8, 0x20ad80, 0x208160)) // MapNoTransFunc
                return;
        transformed:
            mv(w.menuMove.map) = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(w.menuMove.map)));
            mv(w.menuMove.mapHalf) = static_cast<uint16_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x20ac70, 0x208180)) // IsLoadMapNo
                return;
        loadMap:
            mv(w.menuMove.loadedMap) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x29dbf0); // "Now select map = %d\n"
            r[5].ud[0] = sx(mv(w.menuMove.map));
            if (call.callGuest(8, kPrintf, 0x2081a0))
                return;
        selectPrinted:
            r[1].ud[0] = 0x1da0000;
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(w.menuMove.loadedMap)));
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x29dc10); // "Now Load MapNo = %d\n"
            if (call.callGuest(8, kPrintf, 0x2081b8))
                return;
        loadPrinted:
            r[2].ud[0] = sx(mv(w.menuMove.map));
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x2935c0);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            world().worldMapEntry = r[2].uw[0];
            mv(w.menuMove.argument) = r[17].uw[0];
            r[4] = r[16];
            if (call.callGuest(8, 0x22bc00, 0x2081e8)) // MenuCalcBufAlignment
                return;
        aligned:
            r[16] = r[2];
            r[2].ud[0] = 0xf;
            mv(w.menuMove.speed) = 0xf;
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(w.menuMove.loadedMap)));
            r[5] = r[16];
            if (call.callGuest(8, 0x209f80, 0x20820c)) // StartLoadWorldMap
                return;
        loading:
            r[2].ud[0] = 5;
            if (r[18].ud[0] == 5)
            {
            sync:
                if (call.callGuest(8, 0x13ee30, 0x208220)) // ReadBGSync
                    return;
            synced:
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x208218))
                        return;
                    goto sync;
                }
            }
            mv(w.menuMove.message) = 0;
            r[5].ud[0] = 4;
            if (preset(0x208244))
                return;
        worldPreset:
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).maxRows = 1;
            world().worldMapFrame = 0;
            goto out;
        }
        // The end (mode 10): the first map, the cursor on it.
        r[5].ud[0] = 1;
        mv(w.menuMove.map) = 1;
        r[2].ud[0] = sx(0xffffffff);
        world().mapEscape = 0xffffffff;
        if (preset(0x208280))
            return;
    endPreset:
        r[3].ud[0] = 3;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).maxRows = 3;
        cursorY();
    out:
        r[3].ud[0] = 1;
        mv(w.menuMove.step) = 1;
        mv(w.menuMove.frames) = 1;
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).mesId = 0xffffffff;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).mesId = 0xffffffff;
        call.close(0x40, saves);
    }
    DC_RESUMES(0x207ef0, 0x207f88, 0x207ff0, 0x208010, 0x208028, 0x208044, 0x208050, 0x208074, 0x20808c, 0x2080ac,
               0x2080cc, 0x2080dc, 0x2080f0, 0x20810c, 0x208120, 0x208138, 0x20814c, 0x208160, 0x208180, 0x2081a0,
               0x2081b8, 0x2081e8, 0x20820c, 0x208218, 0x208220, 0x208244, 0x208280);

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
        r[2].ud[0] = sx(0x2935a0);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[16].ud[0] = shalf(call, r[2].uw[0]);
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
    DC_ROUTINE(0x20ac70, "IsLoadMapNo__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        const auto ask = [&](uint32_t target, uint32_t ret) {
            r[4].ud[0] = sx(w.menuSaveData);
            r[5] = r[17];
            r[6] = {};
            return call.callGuest(8, target, ret);
        };
        switch (call.from)
        {
        case 0x20ac94: goto copy;
        case 0x20acbc: goto town;
        case 0x20acd0: goto visited;
        case 0x20ad20: goto dungeon;
        case 0x20ad34: goto quested;
        default: break;
        }
        call.open(0x90, saves);
        r[16].ud[0] = sx(0xffffffff);
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x2938a0);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[3].ud[0] = 5;
    copy:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x20ac94))
                return;
            goto copy;
        }
        r[17] = {};
        goto townTest;
    town:
        if (ask(kVisitMap, 0x20acd0))
            return;
    visited:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[17].uw[0] + call.sp());
            r[2].ud[0] = sbyte(call, r[2].uw[0] + 0x30);
            r[1].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
                r[16] = r[2];
        }
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    townTest:
        r[2].ud[0] = sd(r[17].ud[0]) < 80 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20acbc))
                return;
            goto town;
        }
        r[3].ud[0] = sx(call.sp() + 0x88);
        f[0] = gpWord(call, -0x7728);
        r[2].ud[0] = shalf(call, call.gpRelative(-0x7724));
        word(call, r[3].uw[0]) = f[0];
        half(call, r[3].uw[0] + 4) = static_cast<uint16_t>(r[2].uw[0]);
        r[17].ud[0] = 1;
        goto dungeonTest;
    dungeon:
        if (ask(kQuestDungeon, 0x20ad34))
            return;
    quested:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[17].uw[0] + call.sp());
            r[2].ud[0] = sbyte(call, r[2].uw[0] + 0x87);
            r[1].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
                r[16] = r[2];
        }
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    dungeonTest:
        r[1].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20ad20))
                return;
            goto dungeon;
        }
        r[2] = r[16];
        call.close(0x90, saves);
    }
    DC_RESUMES(0x20ac70, 0x20ac94, 0x20acbc, 0x20acd0, 0x20ad20, 0x20ad34);

    // int MenuMoveKey(): the world map's keys: the place chosen (worldMapEntry), the marker moved; the choice or 0.
    DC_ROUTINE(0x208490, "MenuMoveKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2089f8: goto L2089f8;
        case 0x2084f0: goto L2084f0;
        case 0x2086a4: goto L2086a4;
        case 0x208794: goto L208794;
        case 0x2088a0: goto L2088a0;
        case 0x208eac: goto L208eac;
        case 0x208810: goto L208810;
        case 0x208e7c: goto L208e7c;
        case 0x2084fc: goto L2084fc;
        case 0x208574: goto L208574;
        case 0x208598: goto L208598;
        case 0x2085e0: goto L2085e0;
        case 0x2086b0: goto L2086b0;
        case 0x2086f8: goto L2086f8;
        case 0x208724: goto L208724;
        case 0x208734: goto L208734;
        case 0x20874c: goto L20874c;
        case 0x208764: goto L208764;
        case 0x2088d4: goto L2088d4;
        case 0x2088e0: goto L2088e0;
        case 0x2088f8: goto L2088f8;
        case 0x208940: goto L208940;
        case 0x20897c: goto L20897c;
        case 0x208998: goto L208998;
        case 0x208a58: goto L208a58;
        case 0x208aa0: goto L208aa0;
        case 0x208afc: goto L208afc;
        case 0x208b04: goto L208b04;
        case 0x208b30: goto L208b30;
        case 0x208b9c: goto L208b9c;
        case 0x208bc4: goto L208bc4;
        case 0x208be8: goto L208be8;
        case 0x208c20: goto L208c20;
        case 0x208c68: goto L208c68;
        case 0x208c98: goto L208c98;
        case 0x208cf8: goto L208cf8;
        case 0x208d0c: goto L208d0c;
        case 0x208d3c: goto L208d3c;
        case 0x208d9c: goto L208d9c;
        case 0x208db8: goto L208db8;
        case 0x208e30: goto L208e30;
        case 0x208e74: goto L208e74;
        case 0x208ea8: goto L208ea8;
        case 0x208ebc: goto L208ebc;
        case 0x208f5c: goto L208f5c;
        case 0x208f98: goto L208f98;
        case 0x208fbc: goto L208fbc;
        default: break;
        }
        call.open(0xd0, saves);
        r[16].ud[0] = 1;
        r[17] = {};
        r[1].ud[0] = 0x1da0000;
        r[18].ud[0] = sx(commonMenuMes3(call.ram).mesId);
        r[19] = {};
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.step));
        r[1].ud[0] = r[4].ud[0] < 0x8 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29dc80;
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            {
                const uint32_t target = r[2].uw[0];
                if (call.checkpoint(8, target))
                    return;
                if (call.jump(target))
                    return;
                switch (target)
                {
                case 0x2089f8: goto L2089f8;
                case 0x2084f0: goto L2084f0;
                case 0x2086a4: goto L2086a4;
                case 0x208794: goto L208794;
                case 0x2088a0: goto L2088a0;
                case 0x208eac: goto L208eac;
                case 0x208810: goto L208810;
                case 0x208e7c: goto L208e7c;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L2084f0:
            r[4] = {};
            if (call.callGuest(8, 0x1f6f60, 0x2084fc)) // ToFromSelect
                return;
        L2084fc:
            r[17] = r[2];
            r[20].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(world().menuMove.mode);
            r[2].ud[0] = 5;
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (r[3].ud[0] != r[20].ud[0])
                {
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0xa;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            if (r[3].ud[0] != 0)
                            {
                                goto L2085e0;
                            }
                        }
                    }
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x1da0000;
                    world().menuMove.message = static_cast<uint16_t>(r[2].uw[0]);
                    goto L2085e0;
                }
            }
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.message));
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x20a040, 0x208574)) // LoadWorldMap
                    return;
            L208574:
                r[1].ud[0] = 0x1da0000;
                world().menuMove.message = static_cast<uint16_t>(r[2].uw[0]);
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.message));
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 0x9b;
                    if (call.callGuest(8, 0x22cef0, 0x208598)) // ComMenuSePlay
                        return;
                }
            L208598:
                r[20] = {};
            }
            else
            {
                r[20] = {};
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = sx(menuCharaFrame(call.ram).motionState);
                r[2].ud[0] = 3;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[20].ud[0] = 1;
                    r[2].ud[0] = 0x43a40000;
                    r[1].ud[0] = 0x1d90000;
                    world().sysCur.x = r[2].uw[0];
                    r[2].ud[0] = 0x43240000;
                    r[1].ud[0] = 0x1d90000;
                    world().sysCur.y = r[2].uw[0];
                    if (call.callGuest(8, 0x208310, 0x2085e0)) // GetTownOrDngPos
                        return;
                }
            }
        L2085e0:
            if (r[17].ud[0] != 0)
            {
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(world().menuMove.frames);
                r[1].ud[0] = sd(r[2].ud[0]) < 21 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.message));
                    if (r[2].ud[0] != 0)
                    {
                        if (r[20].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x1da0000;
                            r[3].ud[0] = sx(world().menuMove.mode);
                            r[2].ud[0] = 5;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                goto L208630;
                            L208630:
                                world().battleMenuFlag = r[2].uw[0];
                            }
                            r[1].ud[0] = 0x1da0000;
                            world().menuMove.step = static_cast<uint16_t>(0);
                            r[1].ud[0] = 0x1da0000;
                            r[3].ud[0] = sx(world().menuMove.mode);
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 5;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 2;
                                    if (r[3].ud[0] == r[2].ud[0])
                                        goto L208eac;
                                    r[2].ud[0] = 0xa;
                                    if (r[3].ud[0] == r[2].ud[0])
                                        goto L208eac;
                                    if (r[3].ud[0] == 0)
                                        goto L208eac;
                                    goto L208eac;
                                }
                            }
                            r[2].ud[0] = 0x43a40000;
                            r[1].ud[0] = 0x1d90000;
                            world().sysCur.x = r[2].uw[0];
                            r[2].ud[0] = 0x43240000;
                            r[1].ud[0] = 0x1d90000;
                            world().sysCur.y = r[2].uw[0];
                            goto L208eac;
                        L2086a4:
                            r[4] = r[16];
                            if (call.callGuest(8, 0x1f6f60, 0x2086b0)) // ToFromSelect
                                return;
                        L2086b0:
                            r[17] = r[2];
                            r[1].ud[0] = 0x1da0000;
                            r[3].ud[0] = sx(world().menuMove.mode);
                            r[2].ud[0] = 5;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[17] = r[16];
                            }
                            if (r[17].ud[0] != 0)
                            {
                                r[1].ud[0] = 0x1da0000;
                                r[2].ud[0] = sx(world().menuMove.frames);
                                r[1].ud[0] = sd(r[2].ud[0]) < 21 ? 1 : 0;
                                if (r[1].ud[0] == 0)
                                {
                                    r[1].ud[0] = 0x1da0000;
                                    world().menuMove.message = static_cast<uint16_t>(0);
                                    if (call.callGuest(8, 0x1f7200, 0x2086f8)) // ForBackMenu
                                        return;
                                L2086f8:
                                    r[1].ud[0] = 0x1da0000;
                                    r[3].ud[0] = sx(world().menuMove.mode);
                                    r[2].ud[0] = 5;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                    }
                                    else
                                    {
                                        r[2].ud[0] = 0x1cc0000;
                                        r[4].ud[0] = 0x1cbc540;
                                        if (call.callGuest(8, 0x12b8f0, 0x208724)) // CGamePad::AutoRepeatOff
                                            return;
                                    L208724:
                                        r[2].ud[0] = 0x1cc0000;
                                        r[4].ud[0] = 0x1cbc540;
                                        if (call.callGuest(8, 0x12b930, 0x208734)) // CGamePad::MenuModeOff
                                            return;
                                    L208734:
                                        r[2].ud[0] = 0x1c70000;
                                        r[4].ud[0] = 0x1c75870;
                                        r[1].ud[0] = 0x1da0000;
                                        r[5].ud[0] = sx(world().menuMove.argument);
                                        if (call.callGuest(8, 0x133700, 0x20874c)) // CTextureManager::DeleteTextureBlock
                                            return;
                                    L20874c:
                                        goto L208758;
                                    }
                                    world().battleMenuFlag = 0;
                                L208758:
                                    r[5] = {};
                                    goto L208780;
                                L208764:
                                    r[4].ud[0] = sx(0xffffffff);
                                    r[3].ud[0] = sx(r[5].uw[0] << 2);
                                    r[2].ud[0] = 0x1da0000;
                                    r[2].ud[0] = 0x1da51f0;
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    word(call, r[2].uw[0]) = r[4].uw[0];
                                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                                L208780:
                                    r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                                    if (r[2].ud[0] != 0)
                                    {
                                        if (call.checkpoint(32, 0x208764))
                                            return;
                                        goto L208764;
                                    }
                                    goto L208eac;
                                L208794:
                                    r[1].ud[0] = 0x290000;
                                    f[1] = mapMovePos(call.ram).x;
                                    r[1].ud[0] = 0x290000;
                                    f[0] = mapMoveStep(call.ram).x;
                                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                                    r[1].ud[0] = 0x290000;
                                    mapMovePos(call.ram).x = f[0];
                                    r[1].ud[0] = 0x290000;
                                    f[1] = mapMovePos(call.ram).y;
                                    r[1].ud[0] = 0x290000;
                                    f[0] = mapMoveStep(call.ram).y;
                                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                                    r[1].ud[0] = 0x290000;
                                    mapMovePos(call.ram).y = f[0];
                                    r[1].ud[0] = 0x290000;
                                    f[1] = mapMovePos(call.ram).z;
                                    r[1].ud[0] = 0x290000;
                                    f[0] = mapMoveStep(call.ram).z;
                                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                                    r[1].ud[0] = 0x290000;
                                    mapMovePos(call.ram).z = f[0];
                                    r[1].ud[0] = 0x1da0000;
                                    r[2].ud[0] = sx(world().menuMove.frames);
                                    r[1].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
                                    if (r[1].ud[0] == 0)
                                    {
                                        r[2].ud[0] = 4;
                                        r[1].ud[0] = 0x1da0000;
                                        world().menuMove.step = static_cast<uint16_t>(r[2].uw[0]);
                                        goto L208eac;
                                    L208810:
                                        r[1].ud[0] = 0x290000;
                                        f[1] = mapMovePos(call.ram).x;
                                        r[1].ud[0] = 0x290000;
                                        f[0] = mapMoveStep(call.ram).x;
                                        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                                        r[1].ud[0] = 0x290000;
                                        mapMovePos(call.ram).x = f[0];
                                        r[1].ud[0] = 0x290000;
                                        f[1] = mapMovePos(call.ram).y;
                                        r[1].ud[0] = 0x290000;
                                        f[0] = mapMoveStep(call.ram).y;
                                        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                                        r[1].ud[0] = 0x290000;
                                        mapMovePos(call.ram).y = f[0];
                                        r[1].ud[0] = 0x290000;
                                        f[1] = mapMovePos(call.ram).z;
                                        r[1].ud[0] = 0x290000;
                                        f[0] = mapMoveStep(call.ram).z;
                                        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                                        r[1].ud[0] = 0x290000;
                                        mapMovePos(call.ram).z = f[0];
                                        r[1].ud[0] = 0x1da0000;
                                        r[2].ud[0] = sx(world().menuMove.frames);
                                        r[1].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
                                        if (r[1].ud[0] == 0)
                                        {
                                            r[1].ud[0] = 0x290000;
                                            mapMovePos(call.ram).x = 0;
                                            r[1].ud[0] = 0x290000;
                                            mapMovePos(call.ram).y = 0;
                                            r[1].ud[0] = 0x290000;
                                            mapMovePos(call.ram).z = 0;
                                            r[1].ud[0] = 0x1da0000;
                                            world().menuMove.step = static_cast<uint16_t>(0);
                                            goto L208eac;
                                        L2088a0:
                                            r[1].ud[0] = 0x1da0000;
                                            r[2].ud[0] = sx(world().menuMove.map);
                                            r[4].ud[0] = sx(r[2].uw[0] - 0x3);
                                            r[1].ud[0] = r[4].ud[0] < 0xb ? 1 : 0;
                                            if (r[1].ud[0] != 0)
                                            {
                                                r[2].ud[0] = 0x2a0000;
                                                r[3].ud[0] = 0x29dc50;
                                                r[2].ud[0] = sx(r[4].uw[0] << 2);
                                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                                                {
                                                    const uint32_t target = r[2].uw[0];
                                                    if (call.checkpoint(8, target))
                                                        return;
                                                    if (call.jump(target))
                                                        return;
                                                    switch (target)
                                                    {
                                                    case 0x2088d4: goto L2088d4;
                                                    case 0x2088e0: goto L2088e0;
                                                    default: break;
                                                    }
                                                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                                                    return;
                                                }
                                            L2088d4:
                                                r[19].ud[0] = 0x13a;
                                            }
                                            else
                                            {
                                            L2088e0:
                                                r[19].ud[0] = 0x139;
                                            }
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x40;
                                            if (call.callGuest(8, 0x12b870, 0x2088f8)) // CGamePad::Down
                                                return;
                                        L2088f8:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[1].ud[0] = 0x1da0000;
                                                r[2].ud[0] = sx(world().menuMove.map);
                                                r[3].ud[0] = sx(r[2].uw[0] << 1);
                                                r[2].ud[0] = 0x290000;
                                                r[2].ud[0] = 0x2935a0;
                                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                                                world().mapEscape = r[2].uw[0];
                                                r[4].ud[0] = sx(world().mapNo);
                                                r[2].ud[0] = sx(world().mapEscape);
                                                if (r[4].ud[0] != r[2].ud[0])
                                                {
                                                    r[16] = {};
                                                    r[4].ud[0] = 1;
                                                    if (call.callGuest(8, 0x22cef0, 0x208940)) // ComMenuSePlay
                                                        return;
                                                L208940:
                                                    goto L208eac;
                                                }
                                                r[1].ud[0] = 0x1da0000;
                                                r[3].ud[0] = sx(world().menuMove.mode);
                                                r[2].ud[0] = 5;
                                                if (r[3].ud[0] == r[2].ud[0])
                                                {
                                                    r[16] = {};
                                                    world().mapEscape = r[4].uw[0];
                                                    goto L208eac;
                                                }
                                                r[16].ud[0] = 1;
                                                r[4].ud[0] = 2;
                                                if (call.callGuest(8, 0x22cef0, 0x20897c)) // ComMenuSePlay
                                                    return;
                                            L20897c:
                                                goto L208eac;
                                            }
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            r[5].ud[0] = 0x20;
                                            if (call.callGuest(8, 0x12b870, 0x208998)) // CGamePad::Down
                                                return;
                                        L208998:
                                            if (r[2].ud[0] != 0)
                                            {
                                                r[2].ud[0] = 6;
                                                r[1].ud[0] = 0x1da0000;
                                                world().menuMove.step = static_cast<uint16_t>(r[2].uw[0]);
                                                r[1].ud[0] = 0x1da0000;
                                                world().menuMove.frames = 0;
                                                r[1].ud[0] = 0x290000;
                                                f[0] = mapMoveStep(call.ram).x;
                                                f[0] = f[0] ^ 0x80000000;
                                                r[1].ud[0] = 0x290000;
                                                mapMoveStep(call.ram).x = f[0];
                                                r[1].ud[0] = 0x290000;
                                                f[0] = mapMoveStep(call.ram).y;
                                                f[0] = f[0] ^ 0x80000000;
                                                r[1].ud[0] = 0x290000;
                                                mapMoveStep(call.ram).y = f[0];
                                                r[1].ud[0] = 0x290000;
                                                f[0] = mapMoveStep(call.ram).z;
                                                f[0] = f[0] ^ 0x80000000;
                                                r[1].ud[0] = 0x290000;
                                                mapMoveStep(call.ram).z = f[0];
                                                goto L208eac;
                                            L2089f8:
                                                r[1].ud[0] = 0x1da0000;
                                                r[20].ud[0] = sx(world().menuMove.map);
                                                r[1].ud[0] = 0x1da0000;
                                                r[3].ud[0] = sx(world().menuMove.mode);
                                                r[2].ud[0] = 5;
                                                if (r[3].ud[0] != r[2].ud[0])
                                                {
                                                    if (r[3].ud[0] != r[16].ud[0])
                                                    {
                                                        r[2].ud[0] = 2;
                                                        if (r[3].ud[0] != r[2].ud[0])
                                                        {
                                                            r[2].ud[0] = 0xa;
                                                            if (r[3].ud[0] != r[2].ud[0])
                                                            {
                                                                if (r[3].ud[0] != 0)
                                                                {
                                                                    goto L208d80;
                                                                }
                                                            }
                                                        }
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 0x5000;
                                                        if (call.callGuest(8, 0x12b870, 0x208a58)) // CGamePad::Down
                                                            return;
                                                    L208a58:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[2].ud[0] = sx(world().menuMove.map);
                                                            if (r[2].ud[0] != 0)
                                                            {
                                                                r[1].ud[0] = 0x1da0000;
                                                                world().menuMove.map = 0;
                                                                goto L208a8c;
                                                            }
                                                            r[2].ud[0] = 1;
                                                            r[1].ud[0] = 0x1da0000;
                                                            world().menuMove.map = r[2].uw[0];
                                                        }
                                                    L208a8c:
                                                        r[2].ud[0] = 0x1cc0000;
                                                        r[4].ud[0] = 0x1cbc540;
                                                        r[5].ud[0] = 0x40;
                                                        if (call.callGuest(8, 0x12b870, 0x208aa0)) // CGamePad::Down
                                                            return;
                                                    L208aa0:
                                                        if (r[2].ud[0] != 0)
                                                        {
                                                            r[17].ud[0] = 1;
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[2].ud[0] = sx(world().menuMove.map);
                                                            if (r[2].ud[0] == 0)
                                                            {
                                                                r[16] = {};
                                                                r[1].ud[0] = 0x1da0000;
                                                                r[3].ud[0] = sx(world().menuMove.mode);
                                                                r[2].ud[0] = 2;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                {
                                                                    r[2].ud[0] = 0xa;
                                                                    if (r[3].ud[0] != r[2].ud[0])
                                                                    {
                                                                        if (r[3].ud[0] != 0)
                                                                        {
                                                                            goto L208bb8;
                                                                        }
                                                                        r[4].ud[0] = sx(world().nowMonstorUnit);
                                                                        if (call.callGuest(8, 0x1d7a40, 0x208afc)) // CMonstorUnit::GetMonstorNum
                                                                            return;
                                                                    L208afc:
                                                                        if (call.callGuest(8, 0x1f3f40, 0x208b04)) // EscapeDungeonMode
                                                                            return;
                                                                    L208b04:
                                                                        if (r[2].ud[0] != 0)
                                                                        {
                                                                            r[3] = r[17];
                                                                            if (r[2].ud[0] != r[3].ud[0])
                                                                            {
                                                                                goto L208b70;
                                                                            }
                                                                            r[4].ud[0] = sx(world().menuUserStatus);
                                                                            r[5].ud[0] = 0xaf;
                                                                            if (call.callGuest(8, 0x1bdb60, 0x208b30)) // CDngStatusData::LostItem
                                                                                return;
                                                                        L208b30:
                                                                        }
                                                                        else
                                                                        {
                                                                            r[6].ud[0] = sx(world().menuUserStatus);
                                                                            r[4].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[6].uw[0]);
                                                                            r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 1));
                                                                            r[2].ud[0] = sx(r[4].uw[0] - r[5].uw[0]);
                                                                            r[3].ud[0] = 0xffff;
                                                                            r[2].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                                                            if (r[2].ud[0] == 0)
                                                                            {
                                                                                DC_FIELD(CDngStatusData, money, call.ram, r[6].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                                                                                goto L208b70;
                                                                            }
                                                                            r[2].ud[0] = sx(0 - r[5].uw[0]);
                                                                            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                                                                            half(call, r[6].uw[0] + 0x4346) = static_cast<uint16_t>(r[2].uw[0]);
                                                                        }
                                                                    L208b70:
                                                                        r[2].ud[0] = 1;
                                                                        world().mapEscape = r[2].uw[0];
                                                                        goto L208bb8;
                                                                    }
                                                                    r[2].ud[0] = 0xc8;
                                                                    world().mapEscape = r[2].uw[0];
                                                                }
                                                                else
                                                                {
                                                                    r[4] = r[17];
                                                                    if (call.callGuest(8, 0x1f3fc0, 0x208b9c)) // SetInteriorOutFlag
                                                                        return;
                                                                L208b9c:
                                                                    world().battleEffectCount = 0;
                                                                    r[2].ud[0] = 7;
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    world().menuMove.step = static_cast<uint16_t>(r[2].uw[0]);
                                                                    r[1].ud[0] = 0x1da0000;
                                                                    world().menuMove.frames = 0;
                                                                    r[16] = r[17];
                                                                }
                                                            L208bb8:
                                                                r[4].ud[0] = 1;
                                                                if (call.callGuest(8, 0x22cef0, 0x208bc4)) // ComMenuSePlay
                                                                    return;
                                                            L208bc4:
                                                                goto L208be8;
                                                            }
                                                            r[4].ud[0] = 2;
                                                            r[1].ud[0] = 0x1da0000;
                                                            world().menuMove.step = static_cast<uint16_t>(r[4].uw[0]);
                                                            r[2].ud[0] = 0x15;
                                                            world().battleMenuFlag = r[2].uw[0];
                                                            if (call.callGuest(8, 0x22cef0, 0x208be8)) // ComMenuSePlay
                                                                return;
                                                        }
                                                    L208be8:
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[3].ud[0] = sx(world().menuMove.mode);
                                                        r[2].ud[0] = 2;
                                                        if (r[3].ud[0] != r[2].ud[0])
                                                        {
                                                            r[2].ud[0] = 0xa;
                                                            if (r[3].ud[0] != r[2].ud[0])
                                                            {
                                                                if (r[3].ud[0] != 0)
                                                                {
                                                                    goto L208d80;
                                                                }
                                                                if (call.callGuest(8, 0x1f3f40, 0x208c20)) // EscapeDungeonMode
                                                                    return;
                                                            L208c20:
                                                                r[4].ud[0] = sx(call.sp() + 0xc8);
                                                                f[0] = gpWord(call, -0x7738);
                                                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7734))));
                                                                word(call, r[4].uw[0]) = f[0];
                                                                half(call, r[4].uw[0] + 0x4) = static_cast<uint16_t>(r[3].uw[0]);
                                                                r[2].ud[0] = sx(r[2].uw[0] << 1);
                                                                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                                                                r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xc8)));
                                                                goto L208d80;
                                                            }
                                                            r[18].ud[0] = 0x136;
                                                            goto L208d80;
                                                        }
                                                        r[18].ud[0] = 0x137;
                                                        goto L208d80;
                                                    }
                                                }
                                                if (call.callGuest(8, 0x20a860, 0x208c68)) // WorldMapMoveKey
                                                    return;
                                            L208c68:
                                                r[1].ud[0] = 0x1da0000;
                                                r[2].ud[0] = sx(world().menuMove.map);
                                                if (sd(r[2].ud[0]) < 0)
                                                {
                                                    r[2].ud[0] = 4;
                                                    r[1].ud[0] = 0x1da0000;
                                                    world().menuMove.map = r[2].uw[0];
                                                }
                                                r[2].ud[0] = 0x1cc0000;
                                                r[4].ud[0] = 0x1cbc540;
                                                r[5].ud[0] = 0x40;
                                                if (call.callGuest(8, 0x12b870, 0x208c98)) // CGamePad::Down
                                                    return;
                                            L208c98:
                                                if (r[2].ud[0] != 0)
                                                {
                                                    r[17].ud[0] = 1;
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[2].ud[0] = sx(world().menuMove.map);
                                                    r[3].ud[0] = sx(r[2].uw[0] << 1);
                                                    r[2].ud[0] = 0x290000;
                                                    r[2].ud[0] = 0x2935a0;
                                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                                                    world().mapEscape = r[2].uw[0];
                                                    r[1].ud[0] = 0x1da0000;
                                                    r[3].ud[0] = sx(world().menuMove.mode);
                                                    r[2].ud[0] = 5;
                                                    if (r[3].ud[0] != r[2].ud[0])
                                                    {
                                                        r[3].ud[0] = sx(world().mapNo);
                                                        r[2].ud[0] = sx(world().mapEscape);
                                                        if (r[3].ud[0] == r[2].ud[0])
                                                        {
                                                            r[16] = r[17];
                                                            r[4].ud[0] = 2;
                                                            if (call.callGuest(8, 0x22cef0, 0x208cf8)) // ComMenuSePlay
                                                                return;
                                                        L208cf8:
                                                            goto L208d7c;
                                                        }
                                                    }
                                                    r[4].ud[0] = 1;
                                                    if (call.callGuest(8, 0x22cef0, 0x208d0c)) // ComMenuSePlay
                                                        return;
                                                L208d0c:
                                                    r[2].ud[0] = 3;
                                                    r[1].ud[0] = 0x1da0000;
                                                    world().menuMove.step = static_cast<uint16_t>(r[2].uw[0]);
                                                    r[2].ud[0] = 0x290000;
                                                    r[2].ud[0] = 0x293700;
                                                    r[6].ud[0] = sx(call.sp() + 0x70);
                                                    lq(call.ram, r[2].uw[0], &r[2]);
                                                    sq(call.ram, r[6].uw[0], &r[2]);
                                                    r[4].ud[0] = sx(w.worldMapFrame);
                                                    r[5].ud[0] = sx(call.sp() + 0x60);
                                                    if (call.callGuest(8, 0x128d60, 0x208d3c)) // CFrame::GetWorldPosition
                                                        return;
                                                L208d3c:
                                                    f[0] = word(call, call.sp() + 0x60);
                                                    f[0] = f[0] ^ 0x80000000;
                                                    r[2].ud[0] = 0x41700000;
                                                    f[1] = r[2].uw[0];
                                                    f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
                                                    r[1].ud[0] = 0x290000;
                                                    mapMoveStep(call.ram).x = f[0];
                                                    f[0] = word(call, call.sp() + 0x64);
                                                    f[0] = f[0] ^ 0x80000000;
                                                    f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
                                                    r[1].ud[0] = 0x290000;
                                                    mapMoveStep(call.ram).y = f[0];
                                                    f[0] = gpWord(call, -0x7d20);
                                                    r[1].ud[0] = 0x290000;
                                                    mapMoveStep(call.ram).z = f[0];
                                                }
                                            L208d7c:
                                                r[18].ud[0] = 0x138;
                                            L208d80:
                                                r[1].ud[0] = 0x1da0000;
                                                r[2].ud[0] = sx(world().menuMove.map);
                                                if (r[20].ud[0] != r[2].ud[0])
                                                {
                                                    r[4] = {};
                                                    if (call.callGuest(8, 0x22cef0, 0x208d9c)) // ComMenuSePlay
                                                        return;
                                                }
                                            L208d9c:
                                                if (r[17].ud[0] == 0)
                                                {
                                                    r[2].ud[0] = 0x1cc0000;
                                                    r[4].ud[0] = 0x1cbc540;
                                                    r[5].ud[0] = 0x20;
                                                    if (call.callGuest(8, 0x12b870, 0x208db8)) // CGamePad::Down
                                                        return;
                                                L208db8:
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[3].ud[0] = sx(world().menuMove.mode);
                                                        r[2].ud[0] = 2;
                                                        if (r[3].ud[0] != r[2].ud[0])
                                                        {
                                                            r[2].ud[0] = 0xa;
                                                            if (r[3].ud[0] != r[2].ud[0])
                                                            {
                                                                r[2].ud[0] = 1;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                {
                                                                    r[2].ud[0] = 5;
                                                                    if (r[3].ud[0] == r[2].ud[0])
                                                                        goto L208e30;
                                                                    if (r[3].ud[0] != 0)
                                                                    {
                                                                        goto L208e30;
                                                                    }
                                                                    world().mapEscape = 0;
                                                                    goto L208e30;
                                                                }
                                                            }
                                                            r[2].ud[0] = sx(0xffffffff);
                                                            world().mapEscape = r[2].uw[0];
                                                        }
                                                        else
                                                        {
                                                            r[4] = {};
                                                            if (call.callGuest(8, 0x1f3fc0, 0x208e30)) // SetInteriorOutFlag
                                                                return;
                                                        }
                                                    L208e30:
                                                        r[1].ud[0] = 0x1da0000;
                                                        r[2].ud[0] = sx(world().menuMove.mode);
                                                        r[3].ud[0] = 5;
                                                        if (r[2].ud[0] != r[3].ud[0])
                                                        {
                                                            r[2].ud[0] = 2;
                                                            r[1].ud[0] = 0x1da0000;
                                                            world().menuMove.step = static_cast<uint16_t>(r[2].uw[0]);
                                                            r[1].ud[0] = 0x1da0000;
                                                            r[2].ud[0] = sx(world().menuMove.mode);
                                                            if (r[2].ud[0] != r[3].ud[0])
                                                            {
                                                                r[2].ud[0] = 0x15;
                                                                world().battleMenuFlag = r[2].uw[0];
                                                            }
                                                        }
                                                        r[4].ud[0] = 2;
                                                        if (call.callGuest(8, 0x22cef0, 0x208e74)) // ComMenuSePlay
                                                            return;
                                                    L208e74:
                                                        goto L208eac;
                                                    L208e7c:
                                                        f[1] = world().battleEffectCount;
                                                        r[2].ud[0] = 0x42300000;
                                                        f[0] = r[2].uw[0];
                                                        {
                                                            const bool c = bozo::ps2f::le(f[1], f[0]);
                                                            call.leaveCondition(c);
                                                            if (c)
                                                                goto L208eac;
                                                        }
                                                        r[4] = r[16];
                                                        if (call.callGuest(8, 0x1f5b00, 0x208ea8)) // ExitBattleMenu
                                                            return;
                                                    L208ea8:
                                                        r[16] = {};
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    L208eac:
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x293710;
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[3].ud[0] = 4;
    L208ebc:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x208ebc))
                return;
            goto L208ebc;
        }
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(world().menuMove.map);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x80));
        r[17].ud[0] = sx(r[2].uw[0] + 0xa);
        r[2].ud[0] = 0x138;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes3(call.ram).textVar0);
            if (r[2].ud[0] != r[17].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).textVar0 = r[17].uw[0];
                r[2].ud[0] = sx(0xffffffff);
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).mesId = r[2].uw[0];
            }
        }
        r[2].ud[0] = sx(r[19].uw[0] - 0x139);
        r[1].ud[0] = r[2].ud[0] < 0x2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes2(call.ram).textVar0);
            if (r[2].ud[0] != r[17].ud[0])
            {
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).textVar0 = r[17].uw[0];
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da2350;
                r[5] = r[17];
                if (call.callGuest(8, 0x218170, 0x208f5c)) // GetMsgLengthMenu
                    return;
            L208f5c:
                r[19].ud[0] = 0x13a;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).textVar0 = r[17].uw[0];
                r[2].ud[0] = sx(0xffffffff);
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).mesId = r[2].uw[0];
            }
        }
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(commonMenuMes3(call.ram).mesId);
        if (r[2].ud[0] != r[18].ud[0])
        {
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            r[5] = r[18];
            if (call.callGuest(8, 0x150550, 0x208f98)) // ClsMes::MakeMesWin
                return;
        }
    L208f98:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(commonMenuMes2(call.ram).mesId);
        if (r[2].ud[0] != r[19].ud[0])
        {
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            r[5] = r[19];
            if (call.callGuest(8, 0x150550, 0x208fbc)) // ClsMes::MakeMesWin
                return;
        }
    L208fbc:
        r[2] = r[16];
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x208490, 0x2089f8, 0x2084f0, 0x2086a4, 0x208794, 0x2088a0, 0x208eac, 0x208810, 0x208e7c, 0x2084fc,
               0x208574, 0x208598, 0x2085e0, 0x2086b0, 0x2086f8, 0x208724, 0x208734, 0x20874c, 0x208764, 0x2088d4,
               0x2088e0, 0x2088f8, 0x208940, 0x20897c, 0x208998, 0x208a58, 0x208aa0, 0x208afc, 0x208b04, 0x208b30,
               0x208b9c, 0x208bc4, 0x208be8, 0x208c20, 0x208c68, 0x208c98, 0x208cf8, 0x208d0c, 0x208d3c, 0x208d9c,
               0x208db8, 0x208e30, 0x208e74, 0x208ea8, 0x208ebc, 0x208f5c, 0x208f98, 0x208fbc);

    // void DrawMenuMove(): the world map drawn: its texture, the places, the marker, the names.
    DC_ROUTINE(0x208ff0, "DrawMenuMove__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x209040: goto L209040;
        case 0x209050: goto L209050;
        case 0x209058: goto L209058;
        case 0x209160: goto L209160;
        case 0x209190: goto L209190;
        case 0x2091f0: goto L2091f0;
        case 0x209204: goto L209204;
        case 0x209258: goto L209258;
        case 0x209320: goto L209320;
        case 0x2093d0: goto L2093d0;
        case 0x2093ec: goto L2093ec;
        case 0x209400: goto L209400;
        case 0x20944c: goto L20944c;
        case 0x20945c: goto L20945c;
        case 0x209518: goto L209518;
        case 0x2095b0: goto L2095b0;
        case 0x2095bc: goto L2095bc;
        case 0x209604: goto L209604;
        case 0x209610: goto L209610;
        case 0x2096f4: goto L2096f4;
        case 0x20970c: goto L20970c;
        case 0x209724: goto L209724;
        case 0x209734: goto L209734;
        case 0x209748: goto L209748;
        case 0x209758: goto L209758;
        case 0x209764: goto L209764;
        case 0x209788: goto L209788;
        case 0x20979c: goto L20979c;
        case 0x209840: goto L209840;
        case 0x209864: goto L209864;
        case 0x20987c: goto L20987c;
        case 0x209894: goto L209894;
        case 0x2098a0: goto L2098a0;
        case 0x2098d8: goto L2098d8;
        case 0x2098f8: goto L2098f8;
        case 0x209944: goto L209944;
        case 0x209990: goto L209990;
        case 0x2099a0: goto L2099a0;
        case 0x209a54: goto L209a54;
        case 0x209a64: goto L209a64;
        case 0x209a90: goto L209a90;
        case 0x209a98: goto L209a98;
        case 0x209ad4: goto L209ad4;
        case 0x209ae4: goto L209ae4;
        case 0x209b00: goto L209b00;
        case 0x209b10: goto L209b10;
        case 0x209b28: goto L209b28;
        case 0x209b48: goto L209b48;
        case 0x209b60: goto L209b60;
        case 0x209b70: goto L209b70;
        case 0x209b94: goto L209b94;
        case 0x209ba0: goto L209ba0;
        case 0x209bec: goto L209bec;
        case 0x209c08: goto L209c08;
        case 0x209c3c: goto L209c3c;
        default: break;
        }
        call.open(0x120, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(world().menuMove.mode);
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da08d0;
            if (call.callGuest(8, 0x22bdf0, 0x209040)) // MenuWorldTrans
                return;
        L209040:
            r[4].ud[0] = 0x40;
            r[5].ud[0] = 0x80;
            if (call.callGuest(8, 0x22d2b0, 0x209050)) // FrameImageDraw
                return;
        }
    L209050:
        if (call.callGuest(8, 0x1f58a0, 0x209058)) // BtlMenuTexBlockEnter
            return;
    L209058:
        r[21].ud[0] = 0x80;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.step));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                goto L2090b0;
            }
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(world().menuMove.frames);
            r[2].ud[0] = sx(r[3].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[21].ud[0] = sx(r[2].uw[0] << 1);
        }
        else
        {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(world().menuMove.frames);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[21].ud[0] = sx(r[21].uw[0] - r[2].uw[0]);
        }
    L2090b0:
        r[1].ud[0] = sd(r[21].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[21].ud[0] = 0x80;
        }
        if (sd(r[21].ud[0]) < 0)
        {
            r[21] = {};
        }
        r[2].ud[0] = 0x40800000;
        f[20] = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(world().menuMove.mode);
        r[2].ud[0] = 0xa;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (r[3].ud[0] != 0)
                {
                    goto L20910c;
                }
            }
            goto L20910c;
        }
    L20910c:
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 5;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0xa;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                        {
                            goto L209518;
                        }
                        r[4].ud[0] = 0x32;
                        r[5].ud[0] = 0x140;
                        r[6] = r[21];
                        if (call.callGuest(8, 0x209cc0, 0x209160)) // DrawEscapeItem
                            return;
                    L209160:
                        r[1].ud[0] = 0x1da0000;
                        r[2].ud[0] = sx(commonMenuMes3(call.ram).cellW);
                        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                        r[2].ud[0] = 0x140;
                        r[16].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                        r[2].ud[0] = 0x1da0000;
                        r[4].ud[0] = 0x1da3b10;
                        r[1].ud[0] = 0x1da0000;
                        r[5].ud[0] = sx(commonMenuMes3(call.ram).mesId);
                        r[6].ud[0] = sx(call.sp() + 0x80);
                        if (call.callGuest(8, 0x14fd60, 0x209190)) // ClsMes::NeedMesWinWH
                            return;
                    L209190:
                        r[2].ud[0] = sx(word(call, call.sp() + 0x88));
                        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                        r[2].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] + 0xa);
                        r[1].ud[0] = 0x1da0000;
                        commonMenuMes3(call.ram).x = r[2].uw[0];
                        r[2].ud[0] = 0x7e;
                        r[1].ud[0] = 0x1da0000;
                        commonMenuMes3(call.ram).y = r[2].uw[0];
                        r[2].ud[0] = 1;
                        r[1].ud[0] = 0x1da0000;
                        commonMenuMes3(call.ram).fitToText = r[2].uw[0];
                        r[1].ud[0] = 0x1da0000;
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.step));
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[1].ud[0] = 0x1da0000;
                            commonMenuMes3(call.ram).fitToText = 0;
                        }
                        r[1].ud[0] = 0x1da0000;
                        commonMenuMes3(call.ram).alpha = r[21].uw[0];
                        r[4].ud[0] = sx(world().battleMenuReadBlock);
                        if (call.callGuest(8, 0x22d0e0, 0x2091f0)) // MenuTextureReload
                            return;
                    L2091f0:
                        r[4].ud[0] = 0x118;
                        r[5].ud[0] = 0xdc;
                        r[6] = r[21];
                        if (call.callGuest(8, 0x1f3fe0, 0x209204)) // DrawDngYesNoDialog
                            return;
                    L209204:
                        r[20].ud[0] = 0xf6;
                        r[1].ud[0] = 0x1da0000;
                        r[3].ud[0] = sx(world().menuMove.map);
                        r[2].ud[0] = sx(r[3].uw[0] << 3);
                        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[16].ud[0] = sx(r[2].uw[0] + 0xd2);
                        goto L209518;
                    }
                }
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(commonMenuMes3(call.ram).cellW);
                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                r[2].ud[0] = 0x140;
                r[16].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da3b10;
                r[1].ud[0] = 0x1da0000;
                r[5].ud[0] = sx(commonMenuMes3(call.ram).mesId);
                r[6].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x14fd60, 0x209258)) // ClsMes::NeedMesWinWH
                    return;
            L209258:
                r[17].ud[0] = sx(call.sp() + 0x88);
                r[4].ud[0] = sx(word(call, r[17].uw[0]));
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 1));
                r[2].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + 0xa);
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).x = r[2].uw[0];
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(world().menuMove.mode);
                r[2].ud[0] = 0xa;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(commonMenuMes3(call.ram).mesId);
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = sd(r[4].ud[0]) < 40 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(word(call, call.sp() + 0x8c));
                            r[1].ud[0] = sd(r[3].ud[0]) < 201 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = 0x94;
                                r[1].ud[0] = 0x1da0000;
                                commonMenuMes3(call.ram).y = r[2].uw[0];
                                r[2].ud[0] = 0x41000000;
                                f[1] = r[2].uw[0];
                                f[0] = r[4].uw[0];
                                f[0] = bozo::ps2f::fromInt(f[0]);
                                f[12] = bozo::fadd(call.ctx, f[1], f[0]);
                                r[2].ud[0] = 0x40000000;
                                f[1] = r[2].uw[0];
                                f[0] = r[3].uw[0];
                                f[0] = bozo::ps2f::fromInt(f[0]);
                                f[13] = bozo::fadd(call.ctx, f[1], f[0]);
                                r[1].ud[0] = 0x1da0000;
                                r[2].ud[0] = sx(commonMenuMes3(call.ram).x);
                                r[4].ud[0] = sx(r[2].uw[0] - 0x1a);
                                r[1].ud[0] = 0x1da0000;
                                r[2].ud[0] = sx(commonMenuMes3(call.ram).y);
                                r[5].ud[0] = sx(r[2].uw[0] - 0x4);
                                r[6] = r[21];
                                r[7] = {};
                                r[8] = {};
                                r[9].ud[0] = sx(world().stayTexture);
                                if (call.callGuest(8, 0x217710, 0x209320)) // MenuHelpWinDraw2
                                    return;
                            }
                        }
                    }
                }
            L209320:
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(world().menuMove.mode);
                r[2].ud[0] = 2;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(commonMenuMes3(call.ram).mesId);
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[4].ud[0] = sx(word(call, r[17].uw[0]));
                        r[2].ud[0] = sd(r[4].ud[0]) < 40 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(word(call, call.sp() + 0x8c));
                            r[1].ud[0] = sd(r[3].ud[0]) < 201 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = 0x92;
                                r[1].ud[0] = 0x1da0000;
                                commonMenuMes3(call.ram).y = r[2].uw[0];
                                r[2].ud[0] = 0x41000000;
                                f[1] = r[2].uw[0];
                                f[0] = r[4].uw[0];
                                f[0] = bozo::ps2f::fromInt(f[0]);
                                f[12] = bozo::fadd(call.ctx, f[1], f[0]);
                                r[2].ud[0] = 0x40000000;
                                f[1] = r[2].uw[0];
                                f[0] = r[3].uw[0];
                                f[0] = bozo::ps2f::fromInt(f[0]);
                                f[13] = bozo::fadd(call.ctx, f[1], f[0]);
                                r[1].ud[0] = 0x1da0000;
                                r[2].ud[0] = sx(commonMenuMes3(call.ram).x);
                                r[4].ud[0] = sx(r[2].uw[0] - 0x1a);
                                r[1].ud[0] = 0x1da0000;
                                r[2].ud[0] = sx(commonMenuMes3(call.ram).y);
                                r[5].ud[0] = sx(r[2].uw[0] - 0x4);
                                r[6] = r[21];
                                r[7] = {};
                                r[8] = {};
                                r[9].ud[0] = sx(world().stayTexture);
                                if (call.callGuest(8, 0x217710, 0x2093d0)) // MenuHelpWinDraw2
                                    return;
                            }
                        }
                    }
                }
            L2093d0:
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).fitToText = 0;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).alpha = r[21].uw[0];
                r[4].ud[0] = sx(world().battleMenuReadBlock);
                if (call.callGuest(8, 0x22d0e0, 0x2093ec)) // MenuTextureReload
                    return;
            L2093ec:
                r[4].ud[0] = 0x118;
                r[5].ud[0] = 0xd8;
                r[6] = r[21];
                if (call.callGuest(8, 0x1f3fe0, 0x209400)) // DrawDngYesNoDialog
                    return;
            L209400:
                r[20].ud[0] = 0xf6;
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(world().menuMove.map);
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[16].ud[0] = sx(r[2].uw[0] + 0xd2);
                goto L209518;
            }
        }
        r[2].ud[0] = sx(w.worldMapEntry);
        if (r[2].ud[0] != 0)
        {
            r[20].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
            r[16].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
        }
        else
        {
            r[4].ud[0] = sx(world().mapNo);
            if (call.callGuest(8, 0x20ad80, 0x20944c)) // MapNoTransFunc
                return;
        L20944c:
            r[3].ud[0] = 0x290000;
            r[8].ud[0] = 0x293750;
            r[7].ud[0] = sx(call.sp() + 0x90);
            r[6].ud[0] = 3;
        L20945c:
            lq(call.ram, r[8].uw[0], &r[3]);
            r[8].ud[0] = sx(r[8].uw[0] + 0x10);
            r[6].ud[0] = sx(r[6].uw[0] - 0x1);
            sq(call.ram, r[7].uw[0], &r[3]);
            r[7].ud[0] = sx(r[7].uw[0] + 0x10);
            if (sd(r[6].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x20945c))
                    return;
                goto L20945c;
            }
            r[6].ud[0] = dword(call, r[8].uw[0]);
            f[3] = word(call, r[8].uw[0] + 0x8);
            dword(call, r[7].uw[0]) = r[6].ud[0];
            word(call, r[7].uw[0] + 0x8) = f[3];
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x90)));
            r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x92)));
            f[0] = r[20].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1d90000;
            world().sysCur.x = f[0];
            f[0] = r[16].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1d90000;
            world().sysCur.y = f[0];
        }
        r[2].ud[0] = 0x40400000;
        f[20] = r[2].uw[0];
        r[6].ud[0] = 0x80;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.step));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
        }
        else
        {
            r[6] = r[21];
        }
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.message));
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = sx(menuCharaFrame(call.ram).rootFrame);
            if (r[2].ud[0] != 0)
            {
                r[4] = r[6];
                if (call.callGuest(8, 0x20a3e0, 0x209518)) // DrawWorldMap
                    return;
            }
        }
    L209518:
        f[0] = r[20].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = 0x1d90000;
        f[1] = world().sysCur.x;
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[20]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1d90000;
        world().sysCur.x = f[0];
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = 0x1d90000;
        f[1] = world().sysCur.y;
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[20]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1d90000;
        world().sysCur.y = f[0];
        r[17].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(world().menuMove.mode);
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (r[3].ud[0] != r[17].ud[0])
            {
                goto L209664;
            }
        }
        r[1].ud[0] = 0x1d90000;
        f[1] = world().sysCur.x;
        f[0] = r[20].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x2095b0)) // fptosi
            return;
    L2095b0:
        r[4] = r[2];
        if (call.callGuest(8, 0x1001c8, 0x2095bc)) // abs
            return;
    L2095bc:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L20963c;
        }
        r[1].ud[0] = 0x1d90000;
        f[1] = world().sysCur.y;
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x209604)) // fptosi
            return;
    L209604:
        r[4] = r[2];
        if (call.callGuest(8, 0x1001c8, 0x209610)) // abs
            return;
    L209610:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L20963c;
        }
        r[17] = {};
    L20963c:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.step));
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
                goto L209664;
        }
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).fitToText = 0;
    L209664:
        r[18].ud[0] = sx(r[20].uw[0] + 0x1a);
        r[19].ud[0] = sx(r[16].uw[0] - 0x2);
        r[2].ud[0] = 0x3f800000;
        f[22] = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(world().menuMove.mode);
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0xa;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                        {
                            goto L209778;
                        }
                    }
                }
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(world().menuMove.map);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x42c40000;
                    f[22] = r[2].uw[0];
                    goto L209778;
                }
                r[2].ud[0] = 0x42c40000;
                f[22] = r[2].uw[0];
                goto L209778;
            }
        }
        if (call.callGuest(8, 0x22ba00, 0x2096f4)) // GetMenuLangFlag
            return;
    L2096f4:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = sx(commonMenuMes3(call.ram).textVar0);
        if (call.callGuest(8, 0x14f320, 0x20970c)) // ClsMes::GetMesWidth_system
            return;
    L20970c:
        f[0] = r[2].uw[0];
        f[22] = bozo::ps2f::fromInt(f[0]);
        r[4] = r[20];
        if (call.callGuest(8, 0x1103f0, 0x209724)) // litodp
            return;
    L209724:
        r[20] = r[2];
        f[12] = f[22];
        if (call.callGuest(8, 0x111240, 0x209734)) // fptodp
            return;
    L209734:
        r[3].ud[0] = 0x40000000;
        r[5].ud[0] = r[3].ud[0] << 32;
        r[4] = r[2];
        if (call.callGuest(8, 0x110120, 0x209748)) // dpdiv
            return;
    L209748:
        r[4] = r[20];
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe10, 0x209758)) // dpsub
            return;
    L209758:
        r[4] = r[2];
        if (call.callGuest(8, 0x1104a8, 0x209764)) // dptoli
            return;
    L209764:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).x = r[2].uw[0];
        r[2].ud[0] = sx(r[16].uw[0] - 0x22);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).y = r[2].uw[0];
    L209778:
        r[1].ud[0] = 0x1d90000;
        f[12] = world().sysCur.x;
        if (call.callGuest(8, 0x1110b0, 0x209788)) // fptosi
            return;
    L209788:
        r[20] = r[2];
        r[1].ud[0] = 0x1d90000;
        f[12] = world().sysCur.y;
        if (call.callGuest(8, 0x1110b0, 0x20979c)) // fptosi
            return;
    L20979c:
        r[16] = r[2];
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.step));
        r[2].ud[0] = 4;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[7].ud[0] = 2;
            if (r[3].ud[0] == r[7].ud[0])
                goto L209990;
            r[6].ud[0] = 1;
            if (r[3].ud[0] == r[6].ud[0])
                goto L209990;
            if (r[3].ud[0] != 0)
            {
                goto L209990;
            }
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(world().menuMove.mode);
            r[2].ud[0] = 5;
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (r[3].ud[0] != r[6].ud[0])
                {
                    if (r[3].ud[0] != r[7].ud[0])
                    {
                        r[2].ud[0] = 0xa;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            if (r[3].ud[0] != 0)
                            {
                                goto L209990;
                            }
                        }
                    }
                    f[0] = r[18].uw[0];
                    f[21] = bozo::ps2f::fromInt(f[0]);
                    f[0] = r[19].uw[0];
                    f[20] = bozo::ps2f::fromInt(f[0]);
                    f[12] = f[22];
                    if (call.callGuest(8, 0x1110b0, 0x209840)) // fptosi
                        return;
                L209840:
                    f[12] = f[21];
                    f[13] = f[20];
                    r[4] = r[2];
                    r[5].ud[0] = 0x1a;
                    r[6] = {};
                    r[7].ud[0] = sx(world().stayTexture);
                    r[8].ud[0] = 0x80;
                    if (call.callGuest(8, 0x217b00, 0x209864)) // DrawMenuWaku
                        return;
                L209864:
                    r[4] = r[20];
                    r[5] = r[16];
                    r[6].ud[0] = 1;
                    r[7].ud[0] = 0x40;
                    if (call.callGuest(8, 0x216f40, 0x20987c)) // DrawMenuObjectVibe
                        return;
                L20987c:
                    goto L209990;
                }
            }
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(world().menuMove.argument);
            if (call.callGuest(8, 0x22d0e0, 0x209894)) // MenuTextureReload
                return;
        L209894:
            r[4].ud[0] = 0x80;
            if (call.callGuest(8, 0x20a9b0, 0x2098a0)) // DrawMapCheck
                return;
        L2098a0:
            r[2].ud[0] = 0xe0;
            word(call, call.sp() + 0xd0) = r[2].uw[0];
            word(call, call.sp() + 0xd4) = 0;
            r[2].ud[0] = 0x20;
            word(call, call.sp() + 0xd8) = r[2].uw[0];
            word(call, call.sp() + 0xdc) = r[2].uw[0];
            r[4].ud[0] = sx(r[20].uw[0] + 0x2);
            r[5].ud[0] = sx(r[16].uw[0] + 0x2);
            r[6].ud[0] = sx(w.worldMapTexture);
            r[7].ud[0] = sx(call.sp() + 0xd0);
            r[8].ud[0] = 0xa;
            r[9].ud[0] = 0x50;
            if (call.callGuest(8, 0x216d90, 0x2098d8)) // DrawObjectVibe
                return;
        L2098d8:
            r[4] = r[20];
            r[5] = r[16];
            r[6].ud[0] = sx(w.worldMapTexture);
            r[7].ud[0] = sx(call.sp() + 0xd0);
            r[8].ud[0] = 0x80;
            r[9] = r[8];
            if (call.callGuest(8, 0x216d90, 0x2098f8)) // DrawObjectVibe
                return;
        L2098f8:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).fitToText = 0;
            r[2].ud[0] = 0x3f800000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[0], f[22]);
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes3(call.ram).x);
            r[4].ud[0] = sx(r[2].uw[0] - 0x18);
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes3(call.ram).y);
            r[5].ud[0] = sx(r[2].uw[0] - 0xe);
            f[13] = 0;
            r[6].ud[0] = 0x80;
            r[7] = {};
            r[8] = {};
            r[9].ud[0] = sx(world().stayTexture);
            if (call.callGuest(8, 0x217710, 0x209944)) // MenuHelpWinDraw2
                return;
        L209944:
        }
        else
        {
            r[2].ud[0] = 0x3f800000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[0], f[22]);
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes3(call.ram).x);
            r[4].ud[0] = sx(r[2].uw[0] - 0x18);
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes3(call.ram).y);
            r[5].ud[0] = sx(r[2].uw[0] - 0xe);
            f[13] = 0;
            r[6].ud[0] = 0x80;
            r[7] = {};
            r[8] = {};
            r[9].ud[0] = sx(world().stayTexture);
            if (call.callGuest(8, 0x217710, 0x209990)) // MenuHelpWinDraw2
                return;
        }
    L209990:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(commonMenuMes3(call.ram).fontTexture);
        if (call.callGuest(8, 0x22d0e0, 0x2099a0)) // MenuTextureReload
            return;
    L2099a0:
        if (r[17].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.step));
            r[3].ud[0] = 4;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[4].ud[0] == r[3].ud[0])
                    goto L209a64;
            }
            r[2].ud[0] = 6;
            if (r[4].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[4].ud[0] != r[2].ud[0])
                {
                    goto L209a20;
                }
                r[4].ud[0] = 0x80;
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(world().menuMove.frames);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[21].ud[0] = sx(r[4].uw[0] - r[2].uw[0]);
            }
            else
            {
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(world().menuMove.frames);
                r[2].ud[0] = sx(r[3].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[21].ud[0] = sx(r[2].uw[0] << 1);
            }
        L209a20:
            if (sd(r[21].ud[0]) < 0)
            {
                r[21] = {};
            }
            r[1].ud[0] = sd(r[21].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[21].ud[0] = 0x80;
            }
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).alpha = r[21].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            if (call.callGuest(8, 0x14dd90, 0x209a54)) // ClsMes::Step
                return;
        L209a54:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            if (call.callGuest(8, 0x153310, 0x209a64)) // ClsMes::DrawMesWin
                return;
        }
    L209a64:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.step));
        r[3].ud[0] = 4;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0x108);
            r[5].ud[0] = sx(call.sp() + 0x10c);
            r[6].ud[0] = sx(call.sp() + 0x110);
            r[7].ud[0] = sx(call.sp() + 0x114);
            if (call.callGuest(8, 0x22e310, 0x209a90)) // GetMainMenuRightHelpWinLangOffset
                return;
        L209a90:
            if (call.callGuest(8, 0x22ba00, 0x209a98)) // GetMenuLangFlag
                return;
        L209a98:
            if (sd(r[2].ud[0]) > 0)
            {
                f[1] = word(call, call.sp() + 0x108);
                r[2].ud[0] = 0x41400000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0x108) = f[0];
                f[1] = gpWord(call, -0x7cf8);
                f[0] = word(call, call.sp() + 0x110);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0x110) = f[0];
            }
            f[12] = word(call, call.sp() + 0x108);
            if (call.callGuest(8, 0x1110b0, 0x209ad4)) // fptosi
                return;
        L209ad4:
            r[16] = r[2];
            f[12] = word(call, call.sp() + 0x10c);
            if (call.callGuest(8, 0x1110b0, 0x209ae4)) // fptosi
                return;
        L209ae4:
            r[4] = r[16];
            r[5] = r[2];
            f[12] = word(call, call.sp() + 0x110);
            f[13] = word(call, call.sp() + 0x114);
            r[6].ud[0] = 0x80;
            if (call.callGuest(8, 0x217a60, 0x209b00)) // MenuHelpWinDraw
                return;
        L209b00:
            r[4].ud[0] = sx(call.sp() + 0x118);
            r[5].ud[0] = sx(call.sp() + 0x11c);
            if (call.callGuest(8, 0x22e3c0, 0x209b10)) // GetMainMenuRightHelpMsgLangOffset
                return;
        L209b10:
            f[1] = word(call, call.sp() + 0x108);
            f[0] = word(call, call.sp() + 0x118);
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x209b28)) // fptosi
                return;
        L209b28:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).x = r[2].uw[0];
            f[1] = word(call, call.sp() + 0x10c);
            f[0] = word(call, call.sp() + 0x11c);
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x209b48)) // fptosi
                return;
        L209b48:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).y = r[2].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            if (call.callGuest(8, 0x14dd90, 0x209b60)) // ClsMes::Step
                return;
        L209b60:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            if (call.callGuest(8, 0x153310, 0x209b70)) // ClsMes::DrawMesWin
                return;
        }
    L209b70:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(world().menuMove.mode);
        r[3].ud[0] = 5;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(world().menuMove.argument);
            if (call.callGuest(8, 0x22d0e0, 0x209b94)) // MenuTextureReload
                return;
        L209b94:
            r[16].ud[0] = 0xd8;
            if (call.callGuest(8, 0x22ba00, 0x209ba0)) // GetMenuLangFlag
                return;
        L209ba0:
            if (sd(r[2].ud[0]) > 0)
            {
                r[16].ud[0] = 0xde;
            }
            word(call, call.sp() + 0xf0) = 0;
            word(call, call.sp() + 0xf4) = 0;
            word(call, call.sp() + 0xf8) = r[16].uw[0];
            r[3].ud[0] = 0x28;
            word(call, call.sp() + 0xfc) = r[3].uw[0];
            r[2].ud[0] = 0x3c;
            word(call, call.sp() + 0xe0) = r[2].uw[0];
            word(call, call.sp() + 0xe4) = r[3].uw[0];
            word(call, call.sp() + 0xe8) = r[16].uw[0];
            word(call, call.sp() + 0xec) = r[3].uw[0];
            r[4].ud[0] = sx(w.worldMapTexture);
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[6].ud[0] = sx(call.sp() + 0xf0);
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x22cf20, 0x209bec)) // DrawMenu2DSprite
                return;
        }
    L209bec:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.step));
        r[3].ud[0] = 7;
        if (r[4].ud[0] == r[3].ud[0])
        {
            if (call.callGuest(8, 0x1f3fd0, 0x209c08)) // GetInteriorOutFlag
                return;
        L209c08:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1da0000;
                r[3].ud[0] = sx(world().menuMove.frames);
                r[2].ud[0] = sx(r[3].uw[0] << 1);
                r[21].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[1].ud[0] = sd(r[21].ud[0]) < 129 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[21].ud[0] = 0x80;
                }
                r[4] = r[21];
                if (call.callGuest(8, 0x22d280, 0x209c3c)) // AllFadeForMenu
                    return;
            }
        }
    L209c3c:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.step));
        r[3].ud[0] = 4;
        if (r[4].ud[0] != r[3].ud[0])
        {
            if (r[4].ud[0] != 0)
            {
                goto L209c70;
            }
        }
        r[1].ud[0] = 0x1da0000;
        world().menuMove.frames = 0;
        goto L209c84;
    L209c70:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(world().menuMove.frames);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[1].ud[0] = 0x1da0000;
        world().menuMove.frames = r[3].uw[0];
    L209c84:
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x120, saves);
    }
    DC_RESUMES(0x208ff0, 0x209040, 0x209050, 0x209058, 0x209160, 0x209190, 0x2091f0, 0x209204, 0x209258, 0x209320,
               0x2093d0, 0x2093ec, 0x209400, 0x20944c, 0x20945c, 0x209518, 0x2095b0, 0x2095bc, 0x209604, 0x209610,
               0x2096f4, 0x20970c, 0x209724, 0x209734, 0x209748, 0x209758, 0x209764, 0x209788, 0x20979c, 0x209840,
               0x209864, 0x20987c, 0x209894, 0x2098a0, 0x2098d8, 0x2098f8, 0x209944, 0x209990, 0x2099a0, 0x209a54,
               0x209a64, 0x209a90, 0x209a98, 0x209ad4, 0x209ae4, 0x209b00, 0x209b10, 0x209b28, 0x209b48, 0x209b60,
               0x209b70, 0x209b94, 0x209ba0, 0x209bec, 0x209c08, 0x209c3c);

    // int LoadWorldMap(): the world map's texture and marker loaded; 1 when done.
    DC_ROUTINE(0x20a040, "LoadWorldMap__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20a058: goto L20a058;
        case 0x20a06c: goto L20a06c;
        case 0x20a0c0: goto L20a0c0;
        case 0x20a0dc: goto L20a0dc;
        case 0x20a0ec: goto L20a0ec;
        case 0x20a148: goto L20a148;
        case 0x20a160: goto L20a160;
        case 0x20a17c: goto L20a17c;
        case 0x20a198: goto L20a198;
        case 0x20a1b8: goto L20a1b8;
        case 0x20a1c8: goto L20a1c8;
        case 0x20a1d0: goto L20a1d0;
        case 0x20a1e8: goto L20a1e8;
        case 0x20a204: goto L20a204;
        case 0x20a234: goto L20a234;
        case 0x20a244: goto L20a244;
        case 0x20a274: goto L20a274;
        case 0x20a2bc: goto L20a2bc;
        case 0x20a2f8: goto L20a2f8;
        case 0x20a340: goto L20a340;
        default: break;
        }
        call.open(0x100, saves);
        if (call.callGuest(8, 0x13ee30, 0x20a058)) // ReadBGSync
            return;
    L20a058:
        if (r[2].ud[0] == 0)
        {
            r[4] = {};
            if (call.callGuest(8, 0x13ec60, 0x20a06c)) // GetReadBGFile
                return;
        L20a06c:
            r[16] = r[2];
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x2937e0;
            r[5].ud[0] = sx(call.sp() + 0x30);
            lq(call.ram, r[2].uw[0], &r[3]);
            lq(call.ram, (r[2].uw[0] + 0x10), &r[2]);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x293800;
            r[4].ud[0] = sx(call.sp() + 0x50);
            lq(call.ram, r[2].uw[0], &r[3]);
            lq(call.ram, (r[2].uw[0] + 0x10), &r[2]);
            sq(call.ram, r[4].uw[0], &r[3]);
            sq(call.ram, (r[4].uw[0] + 0x10), &r[2]);
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.loadedMap));
            r[6].ud[0] = sx(r[2].uw[0] + 0x1);
            r[4].ud[0] = sx(call.sp() + 0x70);
            if (call.callGuest(8, 0x105058, 0x20a0c0)) // sprintf
                return;
        L20a0c0:
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.loadedMap));
            r[6].ud[0] = sx(r[2].uw[0] + 0x1);
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x105058, 0x20a0dc)) // sprintf
                return;
        L20a0dc:
            r[2].ud[0] = 0x290000;
            r[5].ud[0] = 0x293820;
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[3].ud[0] = 3;
        L20a0ec:
            lq(call.ram, r[5].uw[0], &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[4].uw[0], &r[2]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x10);
            if (sd(r[3].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x20a0ec))
                    return;
                goto L20a0ec;
            }
            r[3].ud[0] = dword(call, r[5].uw[0]);
            f[2] = word(call, r[5].uw[0] + 0x8);
            dword(call, r[4].uw[0]) = r[3].ud[0];
            word(call, r[4].uw[0] + 0x8) = f[2];
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(world().menuMove.argument);
            word(call, call.sp() + 0xb4) = r[2].uw[0];
            word(call, call.sp() + 0xc0) = r[2].uw[0];
            word(call, call.sp() + 0xcc) = r[2].uw[0];
            word(call, call.sp() + 0xd8) = r[2].uw[0];
            r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29dd30;
            r[6] = {};
            if (call.callGuest(8, 0x13f720, 0x20a148)) // GetPackFile
                return;
        L20a148:
            word(call, call.sp() + 0xbc) = r[2].uw[0];
            r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
            r[5].ud[0] = sx(call.sp() + 0x70);
            r[6] = {};
            if (call.callGuest(8, 0x13f720, 0x20a160)) // GetPackFile
                return;
        L20a160:
            word(call, call.sp() + 0xc8) = r[2].uw[0];
            r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29dd40;
            r[6] = {};
            if (call.callGuest(8, 0x13f720, 0x20a17c)) // GetPackFile
                return;
        L20a17c:
            word(call, call.sp() + 0xd4) = r[2].uw[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[1].ud[0] = 0x1da0000;
            r[5].ud[0] = sx(world().menuMove.argument);
            if (call.callGuest(8, 0x133700, 0x20a198)) // CTextureManager::DeleteTextureBlock
                return;
        L20a198:
            r[4].ud[0] = sx(call.sp() + 0xf8);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7730));
            dword(call, r[4].uw[0]) = r[2].ud[0];
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(world().menuMove.argument);
            word(call, call.sp() + 0xf8) = r[2].uw[0];
            if (call.callGuest(8, 0x22d130, 0x20a1b8)) // MenuTextureDelete
                return;
        L20a1b8:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x133a60, 0x20a1c8)) // CTextureManager::CleanUpTextureList
                return;
        L20a1c8:
            if (call.callGuest(8, 0x1f58a0, 0x20a1d0)) // BtlMenuTexBlockEnter
                return;
        L20a1d0:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = sx(0xffffffff);
            r[6].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x1340c0, 0x20a1e8)) // CTextureManager::LoadTextureBlockEX
                return;
        L20a1e8:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29dd50;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x20a204)) // CTextureManager::GetTexture
                return;
        L20a204:
            w.worldMapTexture = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(world().menuMove.mode);
            r[2].ud[0] = 5;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29d5b8;
                r[6] = {};
                if (call.callGuest(8, 0x13f720, 0x20a234)) // GetPackFile
                    return;
            L20a234:
                r[4].ud[0] = 5;
                r[5] = r[2];
                if (call.callGuest(8, 0x22c140, 0x20a244)) // InitMenuMesSet
                    return;
            }
        L20a244:
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x90));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = sx(r[2].uw[0] << 6);
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
            r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = 0x1d90000;
            r[4].ud[0] = 0x1d90480;
            if (call.callGuest(8, 0x1399d0, 0x20a274)) // CCharacter::Initialize
                return;
        L20a274:
            r[1].ud[0] = 0x1d90000;
            menuExCashBuffer(call.ram).base = r[17].uw[0];
            r[2].ud[0] = 0xcf80;
            r[1].ud[0] = 0x1d90000;
            menuExCashBuffer(call.ram).size = r[2].uw[0];
            r[1].ud[0] = 0x1d90000;
            menuExCashBuffer(call.ram).used = 0;
            r[5].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
            r[2].ud[0] = 0x1d90000;
            r[4].ud[0] = 0x1d90480;
            r[6].ud[0] = sx(call.sp() + 0x90);
            r[2].ud[0] = 0x1d90000;
            r[7].ud[0] = 0x1d90410;
            r[2].ud[0] = 0x1d90000;
            r[8].ud[0] = 0x1d90410;
            r[9] = {};
            if (call.callGuest(8, 0x139820, 0x20a2bc)) // CCharacter::LoadPackData
                return;
        L20a2bc:
            r[1].ud[0] = 0x290000;
            mapMovePos(call.ram).z = 0;
            r[1].ud[0] = 0x290000;
            mapMovePos(call.ram).y = 0;
            r[1].ud[0] = 0x290000;
            mapMovePos(call.ram).x = 0;
            r[2].ud[0] = 0x3f800000;
            r[1].ud[0] = 0x290000;
            mapMovePos(call.ram).w = r[2].uw[0];
            r[2].ud[0] = 0x1d90000;
            r[4].ud[0] = 0x1d90480;
            r[2].ud[0] = 0x290000;
            r[5].ud[0] = 0x2936c0;
            if (call.callGuest(8, 0x1390e0, 0x20a2f8)) // CCharacter::SetPosition
                return;
        L20a2f8:
            r[1].ud[0] = 0x1d90000;
            menuCharaFrame(call.ram).motionNo = 0;
            r[2].ud[0] = 2;
            r[1].ud[0] = 0x1d90000;
            menuCharaFrame(call.ram).motionFlags = r[2].uw[0];
            r[2].ud[0] = 0xffffffffbf800000ull;
            r[1].ud[0] = 0x1d90000;
            menuCharaFrame(call.ram).motionOverride = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(world().menuMove.map);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x2935c0;
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = sx(menuCharaFrame(call.ram).rootFrame);
            if (call.callGuest(8, 0x128700, 0x20a340)) // CFrame::SearchFrame
                return;
        L20a340:
            w.worldMapFrame = r[2].uw[0];
            r[2].ud[0] = 1;
        }
        else
        {
            r[2] = {};
        }
        call.close(0x100, saves);
    }
    DC_RESUMES(0x20a040, 0x20a058, 0x20a06c, 0x20a0c0, 0x20a0dc, 0x20a0ec, 0x20a148, 0x20a160, 0x20a17c, 0x20a198,
               0x20a1b8, 0x20a1c8, 0x20a1d0, 0x20a1e8, 0x20a204, 0x20a234, 0x20a244, 0x20a274, 0x20a2bc, 0x20a2f8,
               0x20a340);

    // int WorldMapMoveKey(): the world map's frame: its keys; 1.
    DC_ROUTINE(0x20a860, "WorldMapMoveKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20a87c: goto L20a87c;
        case 0x20a890: goto L20a890;
        case 0x20a8ac: goto L20a8ac;
        case 0x20a8cc: goto L20a8cc;
        case 0x20a8ec: goto L20a8ec;
        case 0x20a90c: goto L20a90c;
        case 0x20a930: goto L20a930;
        case 0x20a98c: goto L20a98c;
        default: break;
        }
        call.open(0x30, saves);
        r[1].ud[0] = 0x1d90000;
        f[12] = world().sysCur.x;
        if (call.callGuest(8, 0x1110b0, 0x20a87c)) // fptosi
            return;
    L20a87c:
        word(call, call.sp() + 0x28) = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        f[12] = world().sysCur.y;
        if (call.callGuest(8, 0x1110b0, 0x20a890)) // fptosi
            return;
    L20a890:
        word(call, call.sp() + 0x2c) = r[2].uw[0];
        r[16] = {};
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x1000;
        if (call.callGuest(8, 0x12b870, 0x20a8ac)) // CGamePad::Down
            return;
    L20a8ac:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = r[16].ud[0] | 0x1;
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x4000;
        if (call.callGuest(8, 0x12b870, 0x20a8cc)) // CGamePad::Down
            return;
    L20a8cc:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = r[16].ud[0] | 0x2;
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x2000;
        if (call.callGuest(8, 0x12b870, 0x20a8ec)) // CGamePad::Down
            return;
    L20a8ec:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = r[16].ud[0] | 0x8;
        }
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x8000;
        if (call.callGuest(8, 0x12b870, 0x20a90c)) // CGamePad::Down
            return;
    L20a90c:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = r[16].ud[0] | 0x4;
        }
        if (sd(r[16].ud[0]) > 0)
        {
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x28);
            if (call.callGuest(8, 0x20a4a0, 0x20a930)) // GetNearWorldPos
                return;
        L20a930:
            r[16] = r[2];
            r[1].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                if (sd(r[16].ud[0]) >= 0)
                {
                    r[3].ud[0] = sx(r[16].uw[0] << 4);
                    r[2].ud[0] = 0x290000;
                    r[2].ud[0] = 0x2935c0;
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    w.worldMapEntry = r[2].uw[0];
                    r[1].ud[0] = 0x1da0000;
                    world().menuMove.map = r[16].uw[0];
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(world().menuMove.map);
                    r[3].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = 0x290000;
                    r[2].ud[0] = 0x2935c0;
                    r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[1].ud[0] = 0x1d90000;
                    r[4].ud[0] = sx(menuCharaFrame(call.ram).rootFrame);
                    if (call.callGuest(8, 0x128700, 0x20a98c)) // CFrame::SearchFrame
                        return;
                L20a98c:
                    w.worldMapFrame = r[2].uw[0];
                }
            }
        }
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x20a860, 0x20a87c, 0x20a890, 0x20a8ac, 0x20a8cc, 0x20a8ec, 0x20a90c, 0x20a930, 0x20a98c);

    // void DrawMapCheck(int): the world map's places' marks drawn (16).
    DC_ROUTINE(0x20a9b0, "DrawMapCheck__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20a9d0: goto L20a9d0;
        case 0x20aa60: goto L20aa60;
        case 0x20aa78: goto L20aa78;
        case 0x20aad8: goto L20aad8;
        case 0x20aa2c: goto L20aa2c;
        default: break;
        }
        call.open(0xa0, saves);
        r[3].ud[0] = 0x290000;
        r[6].ud[0] = 0x293860;
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[4].ud[0] = 4;
    L20a9d0:
        lq(call.ram, r[6].uw[0], &r[3]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x10);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[3]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x20a9d0))
                return;
            goto L20a9d0;
        }
        word(call, call.sp() + 0x70) = 0;
        r[17].ud[0] = sx(call.sp() + 0x74);
        word(call, r[17].uw[0]) = 0;
        r[3].ud[0] = 0x10;
        word(call, call.sp() + 0x78) = r[3].uw[0];
        r[3].ud[0] = 0xf;
        word(call, call.sp() + 0x7c) = r[3].uw[0];
        word(call, call.sp() + 0x80) = 0;
        r[3].ud[0] = 0x68;
        word(call, call.sp() + 0x84) = r[3].uw[0];
        r[3].ud[0] = 0x15;
        word(call, call.sp() + 0x88) = r[3].uw[0];
        word(call, call.sp() + 0x8c) = r[3].uw[0];
        r[16] = {};
        goto L20aadc;
    L20aa2c:
        r[4].ud[0] = sx(r[16].uw[0] << 4);
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x2935c0;
        r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        if (r[5].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0] + 0x6)));
            if (sd(r[3].ud[0]) > 0)
            {
                r[1].ud[0] = 0x1d90000;
                r[4].ud[0] = sx(menuCharaFrame(call.ram).rootFrame);
                if (call.callGuest(8, 0x128700, 0x20aa60)) // CFrame::SearchFrame
                    return;
            L20aa60:
                r[4] = r[2];
                if (r[4].ud[0] != 0)
                {
                    r[5].ud[0] = sx(call.sp() + 0x98);
                    if (call.callGuest(8, 0x22c020, 0x20aa78)) // Get3DPosTo2DPos
                        return;
                L20aa78:
                    r[2].ud[0] = sx(r[16].uw[0] << 2);
                    r[4].ud[0] = sx(r[2].uw[0] + call.sp());
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x30)));
                    r[2].ud[0] = sx(word(call, call.sp() + 0x98));
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    word(call, call.sp() + 0x70) = r[2].uw[0];
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x32)));
                    r[2].ud[0] = sx(word(call, call.sp() + 0x9c));
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    word(call, r[17].uw[0]) = r[2].uw[0];
                    word(call, call.sp() + 0x80) = 0;
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().menuMove.mapHalf));
                    if (r[2].ud[0] == r[16].ud[0])
                    {
                        r[2].ud[0] = sx(word(call, call.sp() + 0x80));
                        r[2].ud[0] = sx(r[2].uw[0] + 0x14);
                        word(call, call.sp() + 0x80) = r[2].uw[0];
                    }
                    r[4].ud[0] = sx(w.worldMapTexture);
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    r[6].ud[0] = sx(call.sp() + 0x80);
                    r[7].ud[0] = 0x80;
                    if (call.callGuest(8, 0x22cf20, 0x20aad8)) // DrawMenu2DSprite
                        return;
                }
            }
        }
    L20aad8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L20aadc:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20aa2c))
                return;
            goto L20aa2c;
        }
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x20a9b0, 0x20a9d0, 0x20aa60, 0x20aa78, 0x20aad8, 0x20aa2c);

    // GetTownOrDngPos(): it calls MenuWorldTrans, CCharacter::SetScale, CCharacter::SetPosition, CCamera::SetRef,
    // CCamera::SetPos, GetVisitInfo, CFrame::SearchFrame, printf and others.
    DC_ROUTINE(0x208310, "GetTownOrDngPos__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x208330: goto L208330;
        case 0x20834c: goto L20834c;
        case 0x208364: goto L208364;
        case 0x20839c: goto L20839c;
        case 0x2083b0: goto L2083b0;
        case 0x2083e8: goto L2083e8;
        case 0x20841c: goto L20841c;
        case 0x208438: goto L208438;
        case 0x208450: goto L208450;
        case 0x2083bc: goto L2083bc;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da08d0;
        if (call.callGuest(8, 0x22bdf0, 0x208330)) // MenuWorldTrans
            return;
    L208330:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d90480;
        f[12] = gpWord(call, -0x7d24);
        f[13] = f[12];
        f[14] = f[12];
        if (call.callGuest(8, 0x139250, 0x20834c)) // CCharacter::SetScale
            return;
    L20834c:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d90480;
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x2936c0;
        if (call.callGuest(8, 0x1390e0, 0x208364)) // CCharacter::SetPosition
            return;
    L208364:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2936e0;
        r[5].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2936f0;
        r[3].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da08d0;
        if (call.callGuest(8, 0x124310, 0x20839c)) // CCamera::SetRef
            return;
    L20839c:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da08d0;
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x124290, 0x2083b0)) // CCamera::SetPos
            return;
    L2083b0:
        r[16] = {};
        goto L20846c;
    L2083bc:
        r[4].ud[0] = sx(r[16].uw[0] << 4);
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x2935c0;
        r[17].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        if (r[17].ud[0] != 0)
        {
            r[4] = r[16];
            r[1].ud[0] = 0x1da0000;
            r[5].ud[0] = sx(world().menuMove.mode);
            if (call.callGuest(8, 0x20ab00, 0x2083e8)) // GetVisitInfo
                return;
        L2083e8:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                half(call, r[17].uw[0] + 0x6) = static_cast<uint16_t>(r[2].uw[0]);
            }
            else
            {
                r[2].ud[0] = 1;
                half(call, r[17].uw[0] + 0x6) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = sx(menuCharaFrame(call.ram).rootFrame);
            r[5] = r[17];
            if (call.callGuest(8, 0x128700, 0x20841c)) // CFrame::SearchFrame
                return;
        L20841c:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29dc30;
                r[5] = r[16];
                if (call.callGuest(8, 0x104698, 0x208438)) // printf
                    return;
            L208438:
                goto L208468;
            }
            r[4] = r[2];
            r[5].ud[0] = sx(call.sp() + 0x58);
            if (call.callGuest(8, 0x22c020, 0x208450)) // Get3DPosTo2DPos
                return;
        L208450:
            r[3].ud[0] = sx(word(call, call.sp() + 0x58));
            r[3].ud[0] = sx(r[3].uw[0] - 0x4);
            word(call, r[17].uw[0] + 0x8) = r[3].uw[0];
            r[3].ud[0] = sx(word(call, call.sp() + 0x5c));
            r[3].ud[0] = sx(r[3].uw[0] - 0x2a);
            word(call, r[17].uw[0] + 0xc) = r[3].uw[0];
        }
    L208468:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L20846c:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2083bc))
                return;
            goto L2083bc;
        }
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x208310, 0x208330, 0x20834c, 0x208364, 0x20839c, 0x2083b0, 0x2083e8, 0x20841c, 0x208438, 0x208450,
               0x2083bc);

    // StartLoadWorldMap(int, ...): it calls GetPathReadDifferntLang, strcat, StartReadBG, LoadFileBG.
    DC_ROUTINE(0x209f80, "StartLoadWorldMap__FiP1", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x209fc0: goto L209fc0;
        case 0x209fd4: goto L209fd4;
        case 0x20a008: goto L20a008;
        case 0x20a010: goto L20a010;
        case 0x20a024: goto L20a024;
        default: break;
        }
        call.open(0x90, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (sd(r[17].ud[0]) < 0)
            goto L209fac;
        r[1].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L209fac:
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x22ba50, 0x209fc0)) // GetPathReadDifferntLang
                return;
        L209fc0:
            r[4].ud[0] = sx(call.sp() + 0x30);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29dd00;
            if (call.callGuest(8, 0x1052f0, 0x209fd4)) // strcat
                return;
        L209fd4:
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x2937c0;
            r[4].ud[0] = sx(call.sp() + 0x70);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = worldMapPacks(call.ram).pack45;
            sq(call.ram, r[4].uw[0], &r[3]);
            dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
            r[2].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[4].ud[0] = sx(call.sp() + 0x30);
            r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x70));
            if (call.callGuest(8, 0x1052f0, 0x20a008)) // strcat
                return;
        L20a008:
            if (call.callGuest(8, 0x13ecc0, 0x20a010)) // StartReadBG
                return;
        L20a010:
            r[4].ud[0] = sx(call.sp() + 0x30);
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x8c);
            if (call.callGuest(8, 0x13eab0, 0x20a024)) // LoadFileBG
                return;
        }
    L20a024:
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x209f80, 0x209fc0, 0x209fd4, 0x20a008, 0x20a010, 0x20a024);

    // LocalDrawWorldMap(): it calls CCharacter::SetScale, CCharacter::SetPosition, CCharacter::Step, CCharacter::Draw.
    DC_ROUTINE(0x20a370, "LocalDrawWorldMap__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20a394: goto L20a394;
        case 0x20a3ac: goto L20a3ac;
        case 0x20a3bc: goto L20a3bc;
        case 0x20a3cc: goto L20a3cc;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d90480;
        f[12] = gpWord(call, -0x7d24);
        f[13] = f[12];
        f[14] = f[12];
        if (call.callGuest(8, 0x139250, 0x20a394)) // CCharacter::SetScale
            return;
    L20a394:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d90480;
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x2936c0;
        if (call.callGuest(8, 0x1390e0, 0x20a3ac)) // CCharacter::SetPosition
            return;
    L20a3ac:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d90480;
        if (call.callGuest(8, 0x138530, 0x20a3bc)) // CCharacter::Step
            return;
    L20a3bc:
        r[2].ud[0] = 0x1d90000;
        r[4].ud[0] = 0x1d90480;
        if (call.callGuest(8, 0x139310, 0x20a3cc)) // CCharacter::Draw
            return;
    L20a3cc:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x20a370, 0x20a394, 0x20a3ac, 0x20a3bc, 0x20a3cc);

    // DrawWorldMap(int): it calls MenuTextureReload, MenuPolygonDraw.
    DC_ROUTINE(0x20a3e0, "DrawWorldMap__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20a400: goto L20a400;
        case 0x20a414: goto L20a414;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(world().menuMove.argument);
        if (call.callGuest(8, 0x22d0e0, 0x20a400)) // MenuTextureReload
            return;
    L20a400:
        r[4] = r[16];
        r[2].ud[0] = 0x210000;
        r[5].ud[0] = 0x20a370;
        if (call.callGuest(8, 0x22be90, 0x20a414)) // MenuPolygonDraw
            return;
    L20a414:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x20a3e0, 0x20a400, 0x20a414);

    // MenuDataSwap(MAP_JUMP_COMPARE *, MAP_JUMP_COMPARE *): it calls memcpy.
    DC_ROUTINE(0x20a430, "MenuDataSwap__FP16MAP_JUMP_COMPAREP16MAP_JUMP_COMPARE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20a45c: goto L20a45c;
        case 0x20a470: goto L20a470;
        case 0x20a484: goto L20a484;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[17];
        r[6].ud[0] = 0x14;
        if (call.callGuest(8, 0x1033b0, 0x20a45c)) // memcpy
            return;
    L20a45c:
        r[4] = r[17];
        r[5] = r[16];
        r[6].ud[0] = 0x14;
        if (call.callGuest(8, 0x1033b0, 0x20a470)) // memcpy
            return;
    L20a470:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6].ud[0] = 0x14;
        if (call.callGuest(8, 0x1033b0, 0x20a484)) // memcpy
            return;
    L20a484:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x20a430, 0x20a45c, 0x20a470, 0x20a484);

    // GetNearWorldPos(int, int *): a leaf (no calls).
    DC_ROUTINE(0x20a4a0, "GetNearWorldPos__FiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x20a584: goto L20a584;
        case 0x20a590: goto L20a590;
        case 0x20a59c: goto L20a59c;
        case 0x20a67c: goto L20a67c;
        case 0x20a688: goto L20a688;
        case 0x20a694: goto L20a694;
        case 0x20a5e0: goto L20a5e0;
        case 0x20a744: goto L20a744;
        case 0x20a710: goto L20a710;
        case 0x20a6ec: goto L20a6ec;
        case 0x20a790: goto L20a790;
        default: break;
        }
        call.open(0x1d0, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        if (r[4].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(world().menuMove.map);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x2935c0;
            r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            f[20] = 0;
            f[21] = f[20];
            r[16].ud[0] = r[4].ud[0] & 0x1;
            if (r[16].ud[0] != 0)
            {
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                f[21] = bozo::fsub(call.ctx, f[20], f[0]);
            }
            r[17].ud[0] = r[4].ud[0] & 0x2;
            if (r[17].ud[0] != 0)
            {
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                f[21] = bozo::fadd(call.ctx, f[21], f[0]);
            }
            r[18].ud[0] = r[4].ud[0] & 0x8;
            if (r[18].ud[0] != 0)
            {
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                f[20] = bozo::fadd(call.ctx, f[20], f[0]);
            }
            r[19].ud[0] = r[4].ud[0] & 0x4;
            if (r[19].ud[0] != 0)
            {
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                f[20] = bozo::fsub(call.ctx, f[20], f[0]);
            }
            call.ctx->facc = bozo::fmul(call.ctx, f[20], f[20]);
            f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[21], f[21]);
            if (call.callGuest(8, 0x111240, 0x20a584)) // fptodp
                return;
        L20a584:
            r[4] = r[2];
            if (call.callGuest(8, 0x11db30, 0x20a590)) // sqrt
                return;
        L20a590:
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x20a59c)) // dptofp
                return;
        L20a59c:
            f[1] = 0;
            {
                const bool c = bozo::ps2f::eq(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L20a5b8;
            }
            f[20] = bozo::fdiv(call.ctx, f[20], f[0]);
        L20a5b8:
            f[1] = 0;
            {
                const bool c = bozo::ps2f::eq(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L20a5d4;
            }
            f[21] = bozo::fdiv(call.ctx, f[21], f[0]);
        L20a5d4:
            r[21] = {};
            goto L20a6d4;
        L20a5e0:
            r[2].ud[0] = sx(r[21].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[22].ud[0] = sx(r[2].uw[0] + 0x90);
            byte(call, r[22].uw[0]) = static_cast<uint8_t>(r[21].uw[0]);
            r[3].ud[0] = sx(r[21].uw[0] << 4);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x2935c0;
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x6)));
            if (sd(r[2].ud[0]) <= 0)
                goto L20a624;
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(world().menuMove.map);
            if (r[21].ud[0] == r[2].ud[0])
            {
            L20a624:
                byte(call, r[22].uw[0] + 0x1) = static_cast<uint8_t>(0);
            }
            else
            {
                r[2].ud[0] = 1;
                byte(call, r[22].uw[0] + 0x1) = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
            r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            word(call, r[22].uw[0] + 0x8) = r[2].uw[0];
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
            r[2].ud[0] = sx(word(call, r[20].uw[0] + 0xc));
            r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            word(call, r[22].uw[0] + 0xc) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[22].uw[0] + 0x8));
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[22].uw[0] + 0xc));
            r[2].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[2].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            word(call, r[22].uw[0] + 0x10) = r[2].uw[0];
            r[4].ud[0] = sx(word(call, r[22].uw[0] + 0x10));
            if (call.callGuest(8, 0x1103f0, 0x20a67c)) // litodp
                return;
        L20a67c:
            r[4] = r[2];
            if (call.callGuest(8, 0x11db30, 0x20a688)) // sqrt
                return;
        L20a688:
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x20a694)) // dptofp
                return;
        L20a694:
            f[1] = word(call, r[22].uw[0] + 0x8);
            f[2] = bozo::ps2f::fromInt(f[1]);
            f[1] = word(call, r[22].uw[0] + 0xc);
            f[3] = bozo::ps2f::fromInt(f[1]);
            f[1] = 0;
            {
                const bool c = bozo::ps2f::eq(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L20a6c4;
            }
            f[2] = bozo::fdiv(call.ctx, f[2], f[0]);
            f[3] = bozo::fdiv(call.ctx, f[3], f[0]);
        L20a6c4:
            call.ctx->facc = bozo::fmul(call.ctx, f[2], f[20]);
            f[0] = bozo::fmadd(call.ctx, call.ctx->facc, f[3], f[21]);
            word(call, r[22].uw[0] + 0x4) = f[0];
            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
        L20a6d4:
            r[2].ud[0] = sd(r[21].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x20a5e0))
                    return;
                goto L20a5e0;
            }
            r[20] = {};
            goto L20a76c;
        L20a6ec:
            r[3] = {};
            r[2].ud[0] = sx(r[20].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[4].ud[0] = sx(r[2].uw[0] + 0x90);
            r[6].ud[0] = sx(r[20].uw[0] + 0x1);
            goto L20a754;
        L20a710:
            r[2].ud[0] = sx(r[6].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[5].ud[0] = sx(r[2].uw[0] + 0x90);
            f[1] = word(call, r[4].uw[0] + 0x4);
            f[0] = word(call, r[5].uw[0] + 0x4);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L20a750;
            }
            if (call.callGuest(8, 0x20a430, 0x20a744)) // MenuDataSwap
                return;
        L20a744:
            r[3].ud[0] = 1;
            goto L20a760;
        L20a750:
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L20a754:
            r[2].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x20a710))
                    return;
                goto L20a710;
            }
        L20a760:
            if (r[3].ud[0] == 0)
            {
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            }
        L20a76c:
            r[2].ud[0] = sd(r[20].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x20a6ec))
                    return;
                goto L20a6ec;
            }
            r[2].ud[0] = sx(0xffffffff);
            r[3].ud[0] = 0x90000;
            r[4].ud[0] = r[3].ud[0] | 0x27c0;
            r[5] = {};
            goto L20a81c;
        L20a790:
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + call.sp());
            r[6].ud[0] = sx(r[3].uw[0] + 0x90);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0] + 0x1)));
            if (sd(r[3].ud[0]) > 0)
            {
                if (r[16].ud[0] != 0)
                {
                    r[3].ud[0] = sx(word(call, r[6].uw[0] + 0xc));
                    if (sd(r[3].ud[0]) >= 0)
                        goto L20a818;
                }
                if (r[17].ud[0] != 0)
                {
                    r[3].ud[0] = sx(word(call, r[6].uw[0] + 0xc));
                    if (sd(r[3].ud[0]) <= 0)
                        goto L20a818;
                }
                if (r[18].ud[0] != 0)
                {
                    r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
                    if (sd(r[3].ud[0]) <= 0)
                        goto L20a818;
                }
                if (r[19].ud[0] != 0)
                {
                    r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x8));
                    if (sd(r[3].ud[0]) >= 0)
                        goto L20a818;
                }
                r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x10));
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0])));
                    r[4] = r[3];
                }
            }
        L20a818:
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L20a81c:
            r[3].ud[0] = sd(r[5].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x20a790))
                    return;
                goto L20a790;
            }
        }
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x1d0, saves);
    }
    DC_RESUMES(0x20a4a0, 0x20a584, 0x20a590, 0x20a59c, 0x20a67c, 0x20a688, 0x20a694, 0x20a5e0, 0x20a744, 0x20a710,
               0x20a6ec, 0x20a790);
}
