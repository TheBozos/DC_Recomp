// CSaveData, the game's save data (save_data at 0x1CD4140, 0x131C0 bytes; reached through its pointer, world.h:
// saveDataPtr): its accessors and small setters. Its layout (records.h: CSaveData) as these read it: the config (18 ints
// from +0x0), the characters' names (64 bytes each from +0x48), the time (+0x1D0 now, +0x1D4 the play time, +0x1D8 the
// day), the fishing points and ranks (+0x1DC, 16 bytes each from +0x1E0), the menu cursor (+0x650), the towns' Georamas
// (0xBB8 bytes each from +0x67C: their parts' infos at + 0x68, parts placed at + 0x2A8, villagers at + 0xAC8), the
// element data (256 bytes each from +0x4CCC), more villagers (+0x52CC), the dungeon status (CDngStatusData, +0x540C),
// the stock (CStockItem, +0xE0A8), the game flags (bits from +0x10268), the int flags (+0x10668), the map flags
// (+0x106E8) and map-init flags (+0x11AE8), the map visits (+0x12EE8) and the dungeons' quest counts (+0x12F88).
#include "dc/decomp/ps2float.h"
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // CSaveData::CSaveData(): the menu cursor placed (InitPos), then Initialize.
    DC_FUNCTION(0x158d30, "__ct__9CSaveDataFv", int, CSaveData_construct, (Pointer<CSaveData> self))
    {
        self->menuCursor.reset = 0;
        CMenuCursor_InitPos(self.address + 1616);
        CSaveData_Initialize(self);
        return self.address;
    }

    // SV_CONFIG_SYS *CSaveData::GetConfigData(): the config (at the data's start).
    DC_FUNCTION(0x157b30, "GetConfigData__9CSaveDataFv", int, CSaveData_GetConfigData, (int self))
    {
        return self;
    }

    // void CSaveData::ConvertConfig(SV_CONFIG_SYS *): the config to the system's copy.
    DC_FUNCTION(0x158940, "ConvertConfig__9CSaveDataFP13SV_CONFIG_SYS", void, CSaveData_ConvertConfig, (Pointer<CSaveData> self, int a1))
    {
        self->configCursorPos = int16_t(self->menuCursor.reset);
        self->config15 = self->dngStatus.minimapMode;
        at_103568(a1, 0, 64);
        int i = 0;
        for (;;)
        {
            if (i >= 3)
                return;
            loopTurned();
            for (int i2 = 0; turn(i2 < 18); i2++)
                *Pointer<uint8_t>(a1 + (((i << 3) + i) << 1) + i2) = *Pointer<uint8_t>(self.address + (i2 << 2));
            i++;
        }
    }

    // void CSaveData::InvertConfig(SV_CONFIG_SYS *): the config from the system's copy, the menu cursor placed.
    DC_FUNCTION(0x158a00, "InvertConfig__9CSaveDataFP13SV_CONFIG_SYS", int, CSaveData_InvertConfig, (Pointer<CSaveData> self, int a1))
    {
        for (int i = 0; turn(i < 18); i++)
        {
            int n = i + a1;
            int n2 = int8_t(*Pointer<uint8_t>(n));
            if (int8_t(*Pointer<uint8_t>(n + 18)) != n2)
                return 0;
            if (int8_t(*Pointer<uint8_t>(n + 36)) != n2)
                return 0;
        }
        for (int i2 = 0; turn(i2 < 18); i2++)
            *Pointer<uint32_t>(self.address + (i2 << 2)) = int8_t(*Pointer<uint8_t>(a1 + i2));
        self->menuCursor.reset = self->configCursorPos;
        if (self->menuCursor.reset)
            CMenuCursor_InitPos(self.address + 1616);
        self->dngStatus.minimapMode = self->config15;
        return 1;
    }

    // CMenuCursor *CSaveData::GetMenuCursor(): the menu cursor (+0x650).
    DC_FUNCTION(0x157b40, "GetMenuCursor__9CSaveDataFv", int, CSaveData_GetMenuCursor, (int self))
    {
        return self + 1616;
    }

    // char *CSaveData::GetCharaName(int): a character's name (64 bytes each from +0x48).
    DC_FUNCTION(0x157b50, "GetCharaName__9CSaveDataFi", int, CSaveData_GetCharaName, (int self, int a1))
    {
        if (a1 >= 0 && a1 < 6)
            return self + (a1 << 6) + 72;
        return 0;
    }

    // float CSaveData::GetNowTime(): the time of day (+0x1D0).
    DC_FUNCTION(0x157bd0, "GetNowTime__9CSaveDataFv", Float, CSaveData_GetNowTime, (Pointer<CSaveData> self))
    {
        return asFloat(self->nowTime);
    }

    // void CSaveData::SetNowTime(float): the time of day set.
    DC_FUNCTION(0x157bc0, "SetNowTime__9CSaveDataFf", void, CSaveData_SetNowTime, (Pointer<CSaveData> self, Float a1))
    {
        self->nowTime = a1.bits;
    }

    // void CSaveData::AddNowTime(float): the time of day moved on; past its day, the day turns (AddDay).
    DC_FUNCTION(0x157be0, "AddNowTime__9CSaveDataFf", void, CSaveData_AddNowTime, (Pointer<CSaveData> self, Float a1))
    {
        Float nowTime = asFloat(self->nowTime);
        self->nowTime = (nowTime + a1).bits;
        if (nowTime < 8.5f && game_dpfge(fptodp(asFloat(self->nowTime)), 0x4021000000000000))
            CSaveData_AddDay(self, 1);
        Float nowTime2 = asFloat(self->nowTime);
        if (nowTime2 >= 12.0f)
            self->nowTime = (nowTime2 - 12.0f).bits;
        Float nowTime3 = asFloat(self->nowTime);
        if (nowTime3 >= 0.0f)
            return;
        self->nowTime = (nowTime3 + 12.0f).bits;
    }

    // int CSaveData::GetPlayTime(): the play time in frames (+0x1D4).
    DC_FUNCTION(0x157bb0, "GetPlayTime__9CSaveDataFv", int, CSaveData_GetPlayTime, (Pointer<CSaveData> self))
    {
        return self->playTime;
    }

    // int CSaveData::GetDay(): the day (+0x1D8).
    DC_FUNCTION(0x157d00, "GetDay__9CSaveDataFv", int, CSaveData_GetDay, (Pointer<CSaveData> self))
    {
        return self->day;
    }

    // void CSaveData::SetDay(int): the day set.
    DC_FUNCTION(0x157cc0, "SetDay__9CSaveDataFi", void, CSaveData_SetDay, (Pointer<CSaveData> self, int a1))
    {
        self->day = a1;
        if (int(self->day) >= 9999)
            self->day = 9998;
        if (int(self->day) >= 0)
            return;
        self->day = 0;
    }

    // int CSaveData::AddDay(int): days added (SetDay).
    DC_FUNCTION(0x157d10, "AddDay__9CSaveDataFi", int, CSaveData_AddDay, (Pointer<CSaveData> self, int a1))
    {
        int n = self->day + a1;
        self->day = n;
        CSaveData_SetDay(self, self->day);
        return n;
    }

    // void CSaveData::SetFishingPoint(int): the fishing points (+0x1DC) set.
    DC_FUNCTION(0x157d80, "SetFishingPoint__9CSaveDataFi", void, CSaveData_SetFishingPoint, (Pointer<CSaveData> self, int a1))
    {
        self->fishingPoints = a1;
        if (int(self->fishingPoints) >= 10000)
            self->fishingPoints = 9999;
        if (int(self->fishingPoints) >= 0)
            return;
        self->fishingPoints = 0;
    }

    // void CSaveData::AddFishingPoint(int): fishing points added.
    DC_FUNCTION(0x157d40, "AddFishingPoint__9CSaveDataFi", void, CSaveData_AddFishingPoint, (Pointer<CSaveData> self, int a1))
    {
        self->fishingPoints += a1;
        if (int(self->fishingPoints) >= 10000)
            self->fishingPoints = 9999;
        if (int(self->fishingPoints) >= 0)
            return;
        self->fishingPoints = 0;
    }

    // int CSaveData::GetFishingRank(int): a fish's rank (16 bytes each from +0x1E0).
    DC_FUNCTION(0x157f40, "GetFishingRank__9CSaveDataFi", int, CSaveData_GetFishingRank, (int self, int a1))
    {
        if (a1 < 0 || a1 >= 64)
            return 0;
        int n = (a1 << 4) + self;
        if (asFloat(Member(SaveFishRank, size, uint32_t(n + 484))) > 0.0f && int(Pointer<SaveFishRank>(n + 480)->fish) >= 0)
            return n + 480;
        return 0;
    }

    // int CSaveData::GetGameFlag(int): a game flag (a bit from +0x10268).
    DC_FUNCTION(0x158200, "GetGameFlag__9CSaveDataFi", int, CSaveData_GetGameFlag, (Pointer<CSaveData> self, int a1))
    {
        if (a1 < 0)
            return 0;
        int n = a1 >> 5;
        if (n >= 256)
            return 0;
        int i = a1 & 31;
        if (a1 < 0 && i)
            i -= 32;
        return self->gameFlags[n] & (1 << (i & 31));
    }

    // int CSaveData::SetGameFlag(int, int): a game flag set or cleared.
    DC_FUNCTION(0x158280, "SetGameFlag__9CSaveDataFii", int, CSaveData_SetGameFlag, (int self, int a1, int a2))
    {
        if (a1 < 0)
            return 0;
        int n = a1 >> 5;
        if (n >= 256)
            return 0;
        int i = a1 & 31;
        if (a1 < 0 && i)
            i -= 32;
        int n2 = 1 << (i & 31);
        int n3 = (n << 2) + self + 0x10268;
        Element(CSaveData, gameFlags, uint32_t(n3)) &= ~n2;
        if (a2)
            Element(CSaveData, gameFlags, uint32_t(n3)) |= n2;
        return a2;
    }

    // int CSaveData::GetGameIntFlag(int): an int flag (+0x10668).
    DC_FUNCTION(0x158320, "GetGameIntFlag__9CSaveDataFi", int, CSaveData_GetGameIntFlag, (Pointer<CSaveData> self, int a1))
    {
        if (a1 >= 32)
            return 0;
        return self->gameIntFlags[a1];
    }

    // int CSaveData::SetGameIntFlag(int, int): an int flag set.
    DC_FUNCTION(0x158360, "SetGameIntFlag__9CSaveDataFii", int, CSaveData_SetGameIntFlag, (Pointer<CSaveData> self, int a1, int a2))
    {
        if (a1 >= 32)
            return 0;
        self->gameIntFlags[a1] = a2;
        return a2;
    }

    // void *CSaveData::GetGrdData(int): the ground data (+0x67C).
    DC_FUNCTION(0x157fb0, "GetGrdData__9CSaveDataFi", int, CSaveData_GetGrdData, (int self, int a1))
    {
        if (a1 >= 0 && a1 < 6)
            return self + a1 * 3000 + 1660;
        return 0;
    }

    // CEditPartsInfo *CSaveData::GetEditPartsInfo(int, int): a village's edit parts info (from +0x6E4).
    DC_FUNCTION(0x157ff0, "GetEditPartsInfo__9CSaveDataFii", int, CSaveData_GetEditPartsInfo, (int self, int a1, int a2))
    {
        if (a1 < 0 || a1 >= 6)
            return 0;
        if (a2 >= 0 && a2 < 24)
            return self + a1 * 3000 + (((a2 << 1) + a2) << 3) + 1764;
        return 0;
    }

    // int CSaveData::GetMapFlag(int, int): a map flag (bits from +0x106E8, 16 words a map).
    DC_FUNCTION(0x1583a0, "GetMapFlag__9CSaveDataFii", int, CSaveData_GetMapFlag, (Pointer<CSaveData> self, int a1, int a2))
    {
        if (a1 < 0 || a1 >= 80)
            return 0;
        if (a2 < 0)
            return 0;
        int n = a2 >> 5;
        if (n >= 16)
            return 0;
        int i = a2 & 31;
        if (a2 < 0 && i)
            i -= 32;
        return self->mapFlags[a1 * 16 + n] & (1 << (i & 31));
    }

    // int CSaveData::SetMapFlag(int, int, int): a map flag set or cleared.
    DC_FUNCTION(0x158440, "SetMapFlag__9CSaveDataFiii", int, CSaveData_SetMapFlag, (int self, int a1, int a2, int a3))
    {
        if (a1 < 0 || a1 >= 80)
            return 0;
        if (a2 < 0)
            return 0;
        int n = a2 >> 5;
        if (n >= 16)
            return 0;
        int i = a2 & 31;
        if (a2 < 0 && i)
            i -= 32;
        int n2 = 1 << (i & 31);
        int n3 = (n << 2) + ((a1 << 6) + self) + 0x106e8;
        Element(CSaveData, mapFlags, uint32_t(n3)) &= ~n2;
        if (a3)
            Element(CSaveData, mapFlags, uint32_t(n3)) |= n2;
        return a3;
    }

    // int CSaveData::GetMapInitFlag(int, int): a map-init flag (bits from +0x11AE8, 16 words a map).
    DC_FUNCTION(0x158500, "GetMapInitFlag__9CSaveDataFii", int, CSaveData_GetMapInitFlag, (Pointer<CSaveData> self, int a1, int a2))
    {
        if (a1 < 0 || a1 >= 80)
            return 0;
        if (a2 < 0)
            return 0;
        int n = a2 >> 5;
        if (n >= 16)
            return 0;
        int i = a2 & 31;
        if (a2 < 0 && i)
            i -= 32;
        return self->mapInitFlags[a1 * 16 + n] & (1 << (i & 31));
    }

    // int CSaveData::SetMapInitFlag(int, int, int): a map-init flag set or cleared.
    DC_FUNCTION(0x1585a0, "SetMapInitFlag__9CSaveDataFiii", int, CSaveData_SetMapInitFlag, (int self, int a1, int a2, int a3))
    {
        if (a1 < 0 || a1 >= 80)
            return 0;
        if (a2 < 0)
            return 0;
        int n = a2 >> 5;
        if (n >= 16)
            return 0;
        int i = a2 & 31;
        if (a2 < 0 && i)
            i -= 32;
        int n2 = 1 << (i & 31);
        int n3 = (n << 2) + ((a1 << 6) + self) + 0x11ae8;
        Element(CSaveData, mapInitFlags, uint32_t(n3)) &= ~n2;
        if (a3)
            Element(CSaveData, mapInitFlags, uint32_t(n3)) |= n2;
        return a3;
    }

    // void CSaveData::GetParts(int, int *): a part's counts (16 bytes each from +0x924).
    DC_FUNCTION(0x158060, "GetParts__9CSaveDataFiPi", int, CSaveData_GetParts, (int self, int a1, int a2))
    {
        if (a1 < 0 || a1 >= 6)
            return 0;
        Pointer<TownPartsRecord> townPartsRecord(self + a1 * 3000 + 2340);
        int i;
        for (i = 0; turn(i < 130); i++)
        {
            if (int16_t(townPartsRecord[i].partsNo) < 0)
                break;
        }
        *Pointer<uint32_t>(a2) = i;
        return townPartsRecord.address;
    }

    // void *CSaveData::GetGrdNPCData(int, int): an NPC's data (from +0x1144).
    DC_FUNCTION(0x1580d0, "GetGrdNPCData__9CSaveDataFii", int, CSaveData_GetGrdNPCData, (int self, int a1, int a2))
    {
        if (a1 < 11)
        {
            if (a1 < 0 || a1 >= 6)
                return 0;
            if (a2 >= 0 && a2 < 20)
                return self + a1 * 3000 + (((a2 << 1) + a2) << 2) + 4420;
            return 0;
        }
        int i = 0;
        while (turn(true))
        {
            int n = *Pointer<uint32_t>((i << 2) + 2482000);
            if (n < 0)
                return 0;
            if (a1 == n)
                return self + (((i << 1) + i) << 2) + 21196;
            i++;
        }
    }

    // int CSaveData::VisitMap(int, int): whether a map was visited, or marks it.
    DC_FUNCTION(0x158800, "VisitMap__9CSaveDataFii", int, CSaveData_VisitMap, (int self, int a1, int a2))
    {
        if (a1 < 0 || a1 >= 80)
            return 0;
        int n = (a1 << 1) + self + 0x12ee8;
        Element(CSaveData, mapVisits, uint32_t(n)) += a2;
        if (int16_t(Element(CSaveData, mapVisits, uint32_t(n))) >= 10000)
            Element(CSaveData, mapVisits, uint32_t(n)) = 9999;
        return int16_t(Element(CSaveData, mapVisits, uint32_t(n)));
    }

    // int CSaveData::QuestDungeon(int, int): a dungeon's quest count (int16s from +0x12F88; the Demon Shaft's an int at +0x12F98), added to, capped at 9999.
    DC_FUNCTION(0x158870, "QuestDungeon__9CSaveDataFii", int, CSaveData_QuestDungeon, (Pointer<CSaveData> self, int a1, int a2))
    {
        if (a1 == 6)
        {
            self->demonShaftQuest += a2;
            if (int(self->demonShaftQuest) >= 10000)
                self->demonShaftQuest = 9999;
            return self->demonShaftQuest;
        }
        if (a1 < 0 || a1 >= 6)
            return 0;
        int n = (a1 << 1) + self.address + 0x12f88;
        Element(CSaveData, dungeonQuests, uint32_t(n)) += a2;
        if (int16_t(Element(CSaveData, dungeonQuests, uint32_t(n))) >= 10000)
            Element(CSaveData, dungeonQuests, uint32_t(n)) = 9999;
        return int16_t(Element(CSaveData, dungeonQuests, uint32_t(n)));
    }

    // void *CSaveData::GetElemData(int): an element's data (256 bytes each from +0x4CCC).
    DC_FUNCTION(0x1581a0, "GetElemData__9CSaveDataFi", int, CSaveData_GetElemData, (int self, int a1))
    {
        if (a1 >= 0 && a1 < 6)
            return self + (a1 << 8) + 19660;
        return 0;
    }

    // int CSaveData::AtraChipGet(int, int): an Atla chip got (its element data).
    DC_FUNCTION(0x158760, "AtraChipGet__9CSaveDataFii", int, CSaveData_AtraChipGet, (int self, int a1, int a2))
    {
        Pointer<SaveElemData> elemData(CSaveData_GetElemData(self, a1));
        if (a2 < 0)
            return 0;
        if (!elemData)
            return 0;
        int i = 0;
        for (;;)
        {
            if (i >= 128)
                return 0;
            loopTurned();
            if (int16_t(elemData->chips[0]) < 0)
            {
                elemData->chips[0] = a2;
                return 1;
            }
            i++;
            elemData = Pointer<SaveElemData>(elemData.address + 2);
        }
    }

    // CDngStatusData *CSaveData::GetDngStatus(): the dungeon status (+0x540C).
    DC_FUNCTION(0x1581e0, "GetDngStatus__9CSaveDataFv", int, CSaveData_GetDngStatus, (int self))
    {
        return self + 21516;
    }

    // CStockItem *CSaveData::GetStockItem(): the stock (+0xE0A8: + 0x60B0 + 0x7FF8).
    DC_FUNCTION(0x1581f0, "GetStockItem__9CSaveDataFv", int, CSaveData_GetStockItem, (int self))
    {
        return self + 57512;
    }

    // void CSaveData::Initialize(): the save data cleared (memset), the dungeon status and the stock set up.
    DC_FUNCTION(0x158b60, "Initialize__9CSaveDataFv", void, CSaveData_Initialize, (Pointer<CSaveData> self))
    {
        at_103568(self.address, 0, 0x131c0);
        self->word1CC = -1;
        self->nowTime = 0;
        for (int i = 0; turn(i < 6); i++)
        {
            for (int i2 = 0; turn(i2 < 128); i2++)
                Element(SaveElemData, chips, uint32_t((i2 << 1) + ((i << 8) + self.address) + 19660)) = 65535;
        }
        Pointer<SaveGround> saveGround(self.address + 1660);
        int i3 = 0;
        Pointer<SavePartInfo> savePartInfo;
        int i5;
        while (turn(i3 < 6))
        {
            at_103568(saveGround.address, 0, 3000);
            for (int i4 = 0; turn(i4 < 24); i4++)
            {
                savePartInfo = Pointer<SavePartInfo>(saveGround.address + (((i4 << 1) + i4) << 3) + 104);
                for (i5 = 0; turn(i5 < 6); i5++)
                    savePartInfo->piecesGot[i5] = 0;
            }
            for (int i6 = 0; turn(i6 < 130); i6++)
                saveGround->placed[i6].partsNo = 65535;
            i3++;
            saveGround = Pointer<SaveGround>(saveGround.address + 3000);
        }
        CDngStatusData_Initialize(self.address + 21516);
        CStockItem_Initialize(self.address + 57512);
        at_103568(self.address, 0, 72);
        at_103568(self.address + 0x10268, 0, 1024);
        at_103568(self.address + 0x106e8, 0, 4);
    }

    // void CSaveData::SetFishingRank(int, float): a fish's rank set by its size.
    DC_FUNCTION(0x157dc0, "SetFishingRank__9CSaveDataFif", void, CSaveData_SetFishingRank, (int self, int a1, Float a2))
    {
        Frame<0x10> frame;
        Float f, size, size2, word08, word0C, size3, word082, word0C2;
        int n, i, n2, n3, n4, i2, i3, n5, n6;
        Pointer<SetFishingRankFrame> setFishingRankFrame;
        f = -1.0f;
        n = -1;
        i = 0;
        for (;;)
        {
            if (i >= 64)
                goto L1;
            loopTurned();
            n2 = (i << 4) + self;
            n3 = n2 + 484;
            size = asFloat(Member(SaveFishRank, size, uint32_t(n2 + 484)));
            if (size <= 0.0f)
                break;
            if (f < 0.0f || f > size)
            {
                n = i;
                f = size;
            }
            i++;
        }
        Member(SaveFishRank, size, uint32_t(n3)) = a2.bits;
        Pointer<SaveFishRank>(n2 + 480)->fish = a1;
    L1:
        if (i == 64 && n >= 0)
        {
            n4 = (n << 4) + self;
            Member(SaveFishRank, size, uint32_t(n4 + 484)) = a2.bits;
            Pointer<SaveFishRank>(n4 + 480)->fish = a1;
        }
        i2 = 0;
        for (;;)
        {
            if (i2 >= 63)
                return;
            loopTurned();
            for (i3 = i2 + 1; turn(i3 < 64); i3++)
            {
                n5 = (i2 << 4) + self;
                n6 = (i3 << 4) + self;
                if (asFloat(Member(SaveFishRank, size, uint32_t(n5 + 484))) < asFloat(Member(SaveFishRank, size, uint32_t(n6 + 484))))
                {
                    setFishingRankFrame = Pointer<SetFishingRankFrame>(frame + 0);
                    size2 = asFloat(Member(SaveFishRank, size, uint32_t(n5 + 484)));
                    word08 = asFloat(Member(SaveFishRank, word08, uint32_t(n5 + 488)));
                    word0C = asFloat(Member(SaveFishRank, word0C, uint32_t(n5 + 492)));
                    setFishingRankFrame->swap.fish = Pointer<SaveFishRank>(n5 + 480)->fish;
                    setFishingRankFrame->swap.size = size2.bits;
                    setFishingRankFrame->swap.word08 = word08.bits;
                    setFishingRankFrame->swap.word0C = word0C.bits;
                    Pointer<SaveFishRank>(n5 + 480)->fish = Pointer<SaveFishRank>(n6 + 480)->fish;
                    Member(SaveFishRank, size, uint32_t(n5 + 484)) = Member(SaveFishRank, size, uint32_t(n6 + 484));
                    Member(SaveFishRank, word08, uint32_t(n5 + 488)) = Member(SaveFishRank, word08, uint32_t(n6 + 488));
                    Member(SaveFishRank, word0C, uint32_t(n5 + 492)) = Member(SaveFishRank, word0C, uint32_t(n6 + 492));
                    size3 = asFloat(setFishingRankFrame->swap.size);
                    word082 = asFloat(setFishingRankFrame->swap.word08);
                    word0C2 = asFloat(setFishingRankFrame->swap.word0C);
                    Pointer<SaveFishRank>(n6 + 480)->fish = setFishingRankFrame->swap.fish;
                    Member(SaveFishRank, size, uint32_t(n6 + 484)) = size3.bits;
                    Member(SaveFishRank, word08, uint32_t(n6 + 488)) = word082.bits;
                    Member(SaveFishRank, word0C, uint32_t(n6 + 492)) = word0C2.bits;
                }
            }
            i2++;
        }
    }

    // int CSaveData::AtraPartsGet(int, int): an Atla part got (its village's edit parts info).
    DC_FUNCTION(0x158660, "AtraPartsGet__9CSaveDataFii", int, CSaveData_AtraPartsGet, (int self, int a1, int a2))
    {
        Pointer<SavePartInfo> editPartsInfo2(CSaveData_GetEditPartsInfo(self, a1, a2));
        if (!editPartsInfo2)
            return 0;
        int editAtraPartsData = GetEditAtraPartsData(a1, a2);
        if (!editAtraPartsData)
            return 0;
        if (int(*Pointer<uint32_t>(editAtraPartsData + 4)) > 0)
        {
            if (!editPartsInfo2->inUse)
                editPartsInfo2->totalCount = 5;
            else
            {
                editPartsInfo2->totalCount += 5;
                if (int(*Pointer<uint32_t>(editAtraPartsData)) < int16_t(editPartsInfo2->totalCount))
                    editPartsInfo2->totalCount = *Pointer<uint16_t>(editAtraPartsData);
            }
            editPartsInfo2->inUse = 1;
        }
        else
        {
            if (editPartsInfo2->inUse)
                return 0;
            editPartsInfo2->inUse = 1;
        }
        return 1;
    }

    // void CMenuCursor::InitPos(): the menus' cursors put back at their first places.
    DC_FUNCTION(0x158ae0, "InitPos__11CMenuCursorFv", void, CMenuCursor_InitPos, (Pointer<CMenuCursor> self))
    {
        for (int i = 0; turn(i < 10); i++)
            self->cursor[i] = 0;
        for (int i2 = 0; turn(i2 < 10); i2++)
            self->screen[i2] = 65535;
        self->screen[0] = 4;
        self->screen[2] = 6;
        self->screen[3] = 0;
        self->itemCategory = 0;
    }

    // CObject::SetPosition(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x157b00, "SetPosition__7CObjectFPf", void, CObject_SetPosition2, (int self, int a1))
    {
        sceVu0CopyVector(self + 16, a1);
    }

    // GetEditAtraData(int, int): a leaf (no calls).
    DC_FUNCTION(0x158d80, "GetEditAtraData__Fii", int, GetEditAtraData, (int a0, int a1))
    {
        if (a0 < 0 || a0 >= 6)
            return 0;
        if (a1 < 0 || a1 >= 100)
            return 0;
        int n = (a0 << 4) - a0;
        return (((a1 << 1) + a1) << 2) + (((n + (n << 2)) << 4) + 0x25af00);
    }

    // GetEditAtraPartsData(int, int): a leaf (no calls).
    DC_FUNCTION(0x158e00, "GetEditAtraPartsData__Fii", int, GetEditAtraPartsData, (int a0, int a1))
    {
        if (a0 < 0 || a0 >= 6)
            return 0;
        if (a1 >= 0 && a1 < 24)
            return (((((a1 << 1) + a1) << 4) - a1) << 2) + (a0 * 4700 + 0x2540d0);
        return 0;
    }

    // GetEditAtraChipData(int, int): it calls GetEditAtraData.
    DC_FUNCTION(0x158e80, "GetEditAtraChipData__Fii", int, GetEditAtraChipData, (int a0, int a1))
    {
        return GetEditAtraData(a0, a1 + 40);
    }

    // LensFlare(CTexture *, float *, unsigned char, unsigned char, unsigned char): it calls MGRotTransPers2D, fptosi,
    // setbilinear, set2DSprite, MGFillBox.
    DC_FUNCTION(0x158eb0, "LensFlare__FP8CTexturePfUcUcUc", void, LensFlare, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x140> frame;
        Member(LensFlareFrame, red, frame + 0xbf) = a2;
        Member(LensFlareFrame, green, frame + 0xbe) = a3;
        Member(LensFlareFrame, blue, frame + 0xbd) = a4;
        if (!a0)
            return;
        int mGRotTransPers2D = MGRotTransPers2D(frame + 0xc0, a1, 0);
        int x = Member(LensFlareFrame, screen.x, frame + 0xc0);
        int y = Member(LensFlareFrame, screen.y, frame + 0xc4);
        int n = frame + 0xd0;
        Quad quad = *Pointer<Quad>(0x25df80);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x25df70);
        *Pointer<Quad>(n + 16) = quad;
        int n2 = frame + 0xf0;
        Quad quad2 = *Pointer<Quad>(0x25dfa0);
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x25df90);
        *Pointer<Quad>(n2 + 16) = quad2;
        for (int i = 0; turn(i < 8); i++)
        {
            Pointer<LensFlareFrame> lensFlareFrame((i << 2) + (frame + 0));
            Float ghostPlaces = asFloat(lensFlareFrame->ghostPlaces[0]);
            int fptosi2 = fptosi(64.0f * asFloat(lensFlareFrame->ghostSizes[0]));
            int fptosi3 = fptosi(Float(320 - x) * ghostPlaces);
            int n3 = fptosi2 >> 1;
            int n4 = fptosi3 + x - n3;
            int n5 = fptosi(Float(224 - y) * ghostPlaces) + y - n3;
            if (mGRotTransPers2D && x >= 0 && x < 640 && y >= 0 && y < 448)
            {
                setbilinear(1);
                Pointer<IntRect>(frame + 0x120)->x = 0;
                Member(IntRect, y, frame + 0x124) = 0;
                Member(IntRect, w, frame + 0x128) = 64;
                Member(IntRect, h, frame + 0x12c) = 64;
                Pointer<IntRect>(frame + 0x110)->x = n4;
                Member(IntRect, y, frame + 0x114) = n5;
                Member(IntRect, w, frame + 0x118) = fptosi2;
                Member(IntRect, h, frame + 0x11c) = fptosi2;
                set2DSprite(0, a0, frame + 0x110, frame + 0x120);
            }
        }
        if (!mGRotTransPers2D)
            return;
        if (x < 0)
            return;
        if (x >= 640)
            return;
        if (y < 0)
            return;
        if (y >= 448)
            return;
        int n6 = 0;
        int n7 = 0;
        if (x >= 320)
            n6 = 320 - (x - 320);
        if (x < 320)
            n6 = x;
        if (y >= 224)
            n7 = 224 - (y - 224);
        if (y < 224)
            n7 = y;
        Float f = Float((n6 + n7) >> 1) / asFloat(*Pointer<uint32_t>(0x2a1b6c));
        fptosi(f);
        Pointer<IntRect>(frame + 0x130)->x = 0;
        Member(IntRect, y, frame + 0x134) = 0;
        Member(IntRect, w, frame + 0x138) = 10240;
        Member(IntRect, h, frame + 0x13c) = 3584;
        int n8 = fptosi(f) & 255;
        MGFillBox(frame + 0x130, Member(LensFlareFrame, red, frame + 0xbf), Member(LensFlareFrame, green, frame + 0xbe), Member(LensFlareFrame, blue, frame + 0xbd), n8);
    }

    // CObjectFrame::SetRotAcceleration(CVector3<f>): a leaf (no calls).
    DC_FUNCTION(0x157ac0, "SetRotAcceleration__12CObjectFrameF11CVector3<f>", void, CObjectFrame_SetRotAcceleration, (Pointer<CObjectFrame> self, int a1))
    {
        Frame<0x20> frame;
        int n = frame + 0x10;
        *Pointer<Quad>(n) = *Pointer<Quad>(a1);
        *Pointer<Quad>(frame + 0) = *Pointer<Quad>(n);
        *Pointer<Quad>(self.address + 128) = *Pointer<Quad>(n);
        self->changed = 1;
    }
}
