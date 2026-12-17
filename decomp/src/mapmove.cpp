// The menus' map move (InitMenuMove): the move screen opened by its mode (0 / 2 from the town, 1 / 5 the world map
// with the dungeons visited and cleared checked, 10 the end): its cursor and message presets, the map the party is
// on (MapNoTransFunc) and the one whose map loads (IsLoadMapNo: the furthest visited town, or a dungeon), the map's
// table entry, the world map's load into the buffer (StartLoadWorldMap). GetVisitInfo says whether a map was
// visited (a town) or its dungeon reached (QuestDungeon), with the story flags for the two towns that need them.
// The save data they read (the menu's copy of gp - 0x72E4) left guest RAM for the native world (world.h:
// menuSaveData).
#include "dc/decomp/routine.h"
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

        // The move screen's work (0x1D9EDB0..0x1D9EDCC): + 0 its mode, + 4 the map, + 8 the loaded map (a half),
        // + 0xA its speed, + 0xC the map (a half), + 0xE the message shown, + 0x14 the second argument, + 0x18 /
        // + 0x1C its fade.
        constexpr uint32_t kMove = 0x1d9edb0, kMes = 0x1da3b10, kPad = 0x1cbc540, kTextures = 0x1c75870;
        constexpr uint32_t kPrintf = 0x104698, kVisitMap = 0x158800, kQuestDungeon = 0x158870;
        constexpr int16_t kSaveData = -0x72e4, kMapNo = -0x72d8, kStatus = -0x6b2c, kEscape = -0x6b34;
    }

    // void InitMenuMove(int mode, int arg, void *buffer). s0 the buffer, s1 arg, s2 mode.
    DC_ROUTINE(0x207ef0, "InitMenuMove__FiiP1", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        // The move work's words and halves (r1 its upper half, as the original addresses them).
        const auto mw = [&](uint32_t off) -> uint32_t & {
            r[1].ud[0] = 0x1da0000;
            return word(call, kMove + off);
        };
        const auto mh = [&](uint32_t off) -> uint16_t & {
            r[1].ud[0] = 0x1da0000;
            return half(call, kMove + off);
        };
        const auto saveData = [&] { r[4].ud[0] = sx(gpWord(call, kSaveData)); };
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
            r[4].ud[0] = sx(mw(4));
            r[3].ud[0] = sx(r[4].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + 0xae);
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1d90000;
            word(call, 0x1d90464) = f[0];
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
        r[3].ud[0] = sx(gpWord(call, kSaveData));
        w.menuSaveData = r[3].uw[0];
        mw(0) = r[18].uw[0];
        r[3].ud[0] = 0xa;
        if (r[18].ud[0] == 0xa)
            goto end;
        r[3].ud[0] = 1;
        if (r[18].ud[0] == 1)
            goto worldMap;
        r[3].ud[0] = 5;
        if (r[18].ud[0] == 5)
            goto worldOpen;
        r[3].ud[0] = 2;
        if (r[18].ud[0] != 2 && r[18].ud[0] != 0)
            goto out;
        // From the town: the first map, the cursor on it.
        gpWord(call, kEscape) = 0;
        r[5].ud[0] = 1;
        mw(4) = 1;
        mh(0xe) = 1;
        if (preset(0x207f88))
            return;
    townPreset:
        r[3].ud[0] = 3;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3b24) = 3;
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3b64) = 0xffffffff;
        cursorY();
        gpWord(call, -0x6a30) = 0;
        gpWord(call, -0x6a2c) = 0;
        goto out;
    worldOpen:
        r[4].ud[0] = sx(w.menuSaveData);
        if (call.callGuest(8, 0x1581e0, 0x207ff0)) // CSaveData::GetDngStatus
            return;
    status:
        gpWord(call, kStatus) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29db68); // "stayfram"
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x208010)) // CTextureManager::GetTexture
            return;
    stay:
        gpWord(call, -0x6960) = r[2].uw[0];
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
    worldMap:
        // The world map: the game cleared (the config's + 0x38) opens the demon shaft once its map is visited.
        saveData();
        if (call.callGuest(8, 0x157b30, 0x208050)) // CSaveData::GetConfigData
            return;
    config:
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x38));
        if (r[2].ud[0] == 0)
            goto notClear;
        r[1].ud[0] = 0x290000;
        r[5].ud[0] = shalf(call, 0x2935ba);
        saveData();
        r[6] = {};
        if (call.callGuest(8, kVisitMap, 0x208074))
            return;
    visited:
        if (sd(r[2].ud[0]) <= 0)
            goto notClear;
        if (print(0x29db78, 0x20808c)) // "clear!!!!\n"
            return;
    clearPrinted:
        r[1].ud[0] = 0x290000;
        r[2].ud[0] = shalf(call, 0x2935be);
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
        r[5].ud[0] = shalf(call, 0x2935be);
        saveData();
        r[6].ud[0] = 1;
        if (call.callGuest(8, kVisitMap, 0x2080cc))
            return;
    shaftOn:
        if (print(0x29db90, 0x2080dc)) // "demon shaft On!!!!!\n"
            return;
        goto mapNo;
    notClear:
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
        r[5].ud[0] = sx(gpWord(call, kMapNo));
        if (call.callGuest(8, kPrintf, 0x20814c))
            return;
    mapPrinted:
        r[2].ud[0] = sx(0xffffffff);
        gpWord(call, kEscape) = 0xffffffff;
        r[4].ud[0] = sx(gpWord(call, kMapNo));
        if (call.callGuest(8, 0x20ad80, 0x208160)) // MapNoTransFunc
            return;
    transformed:
        mw(4) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = shalf(call, kMove + 4);
        mh(0xc) = static_cast<uint16_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x20ac70, 0x208180)) // IsLoadMapNo
            return;
    loadMap:
        mh(8) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29dbf0); // "Now select map = %d\n"
        r[5].ud[0] = sx(mw(4));
        if (call.callGuest(8, kPrintf, 0x2081a0))
            return;
    selectPrinted:
        r[1].ud[0] = 0x1da0000;
        r[5].ud[0] = shalf(call, kMove + 8);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29dc10); // "Now Load MapNo = %d\n"
        if (call.callGuest(8, kPrintf, 0x2081b8))
            return;
    loadPrinted:
        r[2].ud[0] = sx(mw(4));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x2935c0);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        gpWord(call, -0x6a34) = r[2].uw[0];
        mw(0x14) = r[17].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x22bc00, 0x2081e8)) // MenuCalcBufAlignment
            return;
    aligned:
        r[16] = r[2];
        r[2].ud[0] = 0xf;
        mh(0xa) = 0xf;
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = shalf(call, kMove + 8);
        r[5] = r[16];
        if (call.callGuest(8, 0x209f80, 0x20820c)) // StartLoadWorldMap
            return;
    loading:
        r[2].ud[0] = 5;
        if (r[18].ud[0] != 5)
            goto loaded;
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
    loaded:
        mh(0xe) = 0;
        r[5].ud[0] = 4;
        if (preset(0x208244))
            return;
    worldPreset:
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3b24) = 1;
        gpWord(call, -0x6a30) = 0;
        goto out;
    end:
        // The end (mode 10): the first map, the cursor on it.
        r[5].ud[0] = 1;
        mw(4) = 1;
        r[2].ud[0] = sx(0xffffffff);
        gpWord(call, kEscape) = 0xffffffff;
        if (preset(0x208280))
            return;
    endPreset:
        r[3].ud[0] = 3;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3b24) = 3;
        cursorY();
    out:
        r[3].ud[0] = 1;
        mh(0x18) = 1;
        mw(0x1c) = 1;
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3a0c) = 0xffffffff;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da51cc) = 0xffffffff;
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
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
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
}
