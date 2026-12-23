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

    // CSaveData::CSaveData(): the menu cursor placed (InitPos), then Initialize.
    DC_FUNCTION(0x158d30, "__ct__9CSaveDataFv", void, CSaveData_construct, (Pointer<CSaveData> self))
    {
        self->menuCursor.reset = 0;
        CMenuCursor_InitPos(AddressOf(self, menuCursor));
        CSaveData_Initialize(self);
    }

    // SV_CONFIG_SYS *CSaveData::GetConfigData(): the config (at the data's start).
    DC_FUNCTION(0x157b30, "GetConfigData__9CSaveDataFv", Pointer<CSaveData>, CSaveData_GetConfigData, (Pointer<CSaveData> self))
    {
        return self;
    }

    // void CSaveData::ConvertConfig(SV_CONFIG_SYS *): the config to the system's copy.
    DC_FUNCTION(0x158940, "ConvertConfig__9CSaveDataFP13SV_CONFIG_SYS", void, CSaveData_ConvertConfig, (Pointer<CSaveData> self, Pointer<SvConfigSys> svConfigSys))
    {
        self->configCursorPos = self->menuCursor.reset;
        self->minimapMode = self->dngStatus.minimapMode;
        memset(svConfigSys, 0, 64);
        for (int i = 0; turn(i < 3); i++)
        {
            for (int i2 = 0; turn(i2 < 18); i2++)
                svConfigSys->config[i][i2] = self.as<int>()[i2];
        }
    }

    // void CSaveData::InvertConfig(SV_CONFIG_SYS *): the config from the system's copy, the menu cursor placed.
    DC_FUNCTION(0x158a00, "InvertConfig__9CSaveDataFP13SV_CONFIG_SYS", int, CSaveData_InvertConfig, (Pointer<CSaveData> self, Pointer<SvConfigSys> svConfigSys))
    {
        for (int i = 0; turn(i < 18); i++)
        {
            int saved = svConfigSys->config[0][i];
            if (svConfigSys->config[1][i] != saved)
                return 0;
            if (svConfigSys->config[2][i] != saved)
                return 0;
        }
        for (int i = 0; turn(i < 18); i++)
            self.as<int>()[i] = svConfigSys->config[0][i];
        self->menuCursor.reset = self->configCursorPos;
        if (self->menuCursor.reset)
            CMenuCursor_InitPos(AddressOf(self, menuCursor));
        self->dngStatus.minimapMode = self->minimapMode;
        return 1;
    }

    // CMenuCursor *CSaveData::GetMenuCursor(): the menu cursor (+0x650).
    DC_FUNCTION(0x157b40, "GetMenuCursor__9CSaveDataFv", Pointer<CMenuCursor>, CSaveData_GetMenuCursor, (Pointer<CSaveData> self))
    {
        return AddressOf(self, menuCursor);
    }

    // char *CSaveData::GetCharaName(int): a character's name (64 bytes each from +0x48).
    DC_FUNCTION(0x157b50, "GetCharaName__9CSaveDataFi", int, CSaveData_GetCharaName, (Pointer<CSaveData> self, int chara2))
    {
        if (chara2 >= 0 && chara2 < 6)
            return int(AddressOf(self, charaNames[chara2]).address);
        return 0;
    }

    // float CSaveData::GetNowTime(): the time of day (+0x1D0).
    DC_FUNCTION(0x157bd0, "GetNowTime__9CSaveDataFv", Float, CSaveData_GetNowTime, (Pointer<CSaveData> self))
    {
        return self->nowTime;
    }

    // void CSaveData::SetNowTime(float): the time of day set.
    DC_FUNCTION(0x157bc0, "SetNowTime__9CSaveDataFf", void, CSaveData_SetNowTime, (Pointer<CSaveData> self, Float nowTime))
    {
        self->nowTime = nowTime;
    }

    // void CSaveData::AddNowTime(float): the time of day moved on; past its day, the day turns (AddDay).
    DC_FUNCTION(0x157be0, "AddNowTime__9CSaveDataFf", void, CSaveData_AddNowTime, (Pointer<CSaveData> self, Float hours))
    {
        Float nowTime = self->nowTime;
        self->nowTime = nowTime + hours;
        if (nowTime < 8.5f && Double(self->nowTime) >= 8.5)
            CSaveData_AddDay(self, 1);
        nowTime = self->nowTime;
        if (nowTime >= 12.0f)
            self->nowTime = nowTime - 12.0f;
        nowTime = self->nowTime;
        if (nowTime >= 0.0f)
            return;
        self->nowTime = nowTime + 12.0f;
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
    DC_FUNCTION(0x157cc0, "SetDay__9CSaveDataFi", void, CSaveData_SetDay, (Pointer<CSaveData> self, int day))
    {
        self->day = day;
        if (self->day >= 9999)
            self->day = 9998;
        if (self->day >= 0)
            return;
        self->day = 0;
    }

    // int CSaveData::AddDay(int): days added (SetDay).
    DC_FUNCTION(0x157d10, "AddDay__9CSaveDataFi", void, CSaveData_AddDay, (Pointer<CSaveData> self, int days))
    {
        self->day += days;
        CSaveData_SetDay(self, self->day);
    }

    // void CSaveData::SetFishingPoint(int): the fishing points (+0x1DC) set.
    DC_FUNCTION(0x157d80, "SetFishingPoint__9CSaveDataFi", void, CSaveData_SetFishingPoint, (Pointer<CSaveData> self, int fishingPoints))
    {
        self->fishingPoints = fishingPoints;
        if (self->fishingPoints >= 10000)
            self->fishingPoints = 9999;
        if (self->fishingPoints >= 0)
            return;
        self->fishingPoints = 0;
    }

    // void CSaveData::AddFishingPoint(int): fishing points added.
    DC_FUNCTION(0x157d40, "AddFishingPoint__9CSaveDataFi", void, CSaveData_AddFishingPoint, (Pointer<CSaveData> self, int fishFp))
    {
        self->fishingPoints += fishFp;
        if (self->fishingPoints >= 10000)
            self->fishingPoints = 9999;
        if (self->fishingPoints >= 0)
            return;
        self->fishingPoints = 0;
    }

    // int CSaveData::GetFishingRank(int): a fish's rank (16 bytes each from +0x1E0).
    DC_FUNCTION(0x157f40, "GetFishingRank__9CSaveDataFi", int, CSaveData_GetFishingRank, (Pointer<CSaveData> self, int fishRank))
    {
        if (fishRank < 0 || fishRank >= 64)
            return 0;
        if (self->fishRanks[fishRank].size > 0.0f && self->fishRanks[fishRank].fish >= 0)
            return int(AddressOf(self, fishRanks[fishRank]).address);
        return 0;
    }

    // int CSaveData::GetGameFlag(int): a game flag (a bit from +0x10268).
    DC_FUNCTION(0x158200, "GetGameFlag__9CSaveDataFi", int, CSaveData_GetGameFlag, (Pointer<CSaveData> self, int gameFlag))
    {
        if (gameFlag < 0)
            return 0;
        int gameFlag2 = gameFlag >> 5;
        if (gameFlag2 >= 256)
            return 0;
        int i = gameFlag & 31;
        if (gameFlag < 0 && i)
            i -= 32;
        return (self->gameFlags[gameFlag2] & (1 << (i & 31))) != 0;
    }

    // int CSaveData::SetGameFlag(int, int): a game flag set or cleared.
    DC_FUNCTION(0x158280, "SetGameFlag__9CSaveDataFii", void, CSaveData_SetGameFlag, (Pointer<CSaveData> self, int gameFlag, int on))
    {
        if (gameFlag < 0)
            return;
        int gameFlag2 = gameFlag >> 5;
        if (gameFlag2 >= 256)
            return;
        int i = gameFlag & 31;
        if (gameFlag < 0 && i)
            i -= 32;
        int bit = 1 << (i & 31);
        self->gameFlags[gameFlag2] &= ~bit;
        if (on)
            self->gameFlags[gameFlag2] |= bit;
    }

    // int CSaveData::GetGameIntFlag(int): an int flag (+0x10668).
    DC_FUNCTION(0x158320, "GetGameIntFlag__9CSaveDataFi", int, CSaveData_GetGameIntFlag, (Pointer<CSaveData> self, int gameIntFlag))
    {
        if (gameIntFlag >= 32)
            return 0;
        return self->gameIntFlags[gameIntFlag];
    }

    // int CSaveData::SetGameIntFlag(int, int): an int flag set.
    DC_FUNCTION(0x158360, "SetGameIntFlag__9CSaveDataFii", void, CSaveData_SetGameIntFlag, (Pointer<CSaveData> self, int gameIntFlag, int gameIntFlags))
    {
        if (gameIntFlag >= 32)
            return;
        self->gameIntFlags[gameIntFlag] = gameIntFlags;
    }

    // void *CSaveData::GetGrdData(int): the ground data (+0x67C).
    DC_FUNCTION(0x157fb0, "GetGrdData__9CSaveDataFi", Pointer<SaveGround>, CSaveData_GetGrdData, (Pointer<CSaveData> self, int groundNo))
    {
        if (groundNo >= 0 && groundNo < 6)
            return AddressOf(self, grounds[groundNo]);
        return nullptr;
    }

    // CEditPartsInfo *CSaveData::GetEditPartsInfo(int, int): a village's edit parts info (from +0x6E4).
    DC_FUNCTION(0x157ff0, "GetEditPartsInfo__9CSaveDataFii", Pointer<SavePartInfo>, CSaveData_GetEditPartsInfo, (Pointer<CSaveData> self, int dungeon, int record))
    {
        if (dungeon < 0 || dungeon >= 6)
            return nullptr;
        if (record >= 0 && record < 24)
            return AddressOf(self, grounds[dungeon].parts[record]);
        return nullptr;
    }

    // int CSaveData::GetMapFlag(int, int): a map flag (bits from +0x106E8, 16 words a map).
    DC_FUNCTION(0x1583a0, "GetMapFlag__9CSaveDataFii", int, CSaveData_GetMapFlag, (Pointer<CSaveData> self, int mapNo, int mapFlag))
    {
        if (mapNo < 0 || mapNo >= 80)
            return 0;
        if (mapFlag < 0)
            return 0;
        int wordNo = mapFlag >> 5;
        if (wordNo >= 16)
            return 0;
        int i = mapFlag & 31;
        if (mapFlag < 0 && i)
            i -= 32;
        return (self->mapFlags[wordNo + mapNo * 16] & (1 << (i & 31))) != 0;
    }

    // int CSaveData::SetMapFlag(int, int, int): a map flag set or cleared.
    DC_FUNCTION(0x158440, "SetMapFlag__9CSaveDataFiii", void, CSaveData_SetMapFlag, (Pointer<CSaveData> self, int mapNo, int mapFlag, int on))
    {
        if (mapNo < 0 || mapNo >= 80)
            return;
        if (mapFlag < 0)
            return;
        int wordNo = mapFlag >> 5;
        if (wordNo >= 16)
            return;
        int i = mapFlag & 31;
        if (mapFlag < 0 && i)
            i -= 32;
        int bit = 1 << (i & 31);
        self->mapFlags[wordNo + mapNo * 16] &= ~bit;
        if (on)
            self->mapFlags[wordNo + mapNo * 16] |= bit;
    }

    // int CSaveData::GetMapInitFlag(int, int): a map-init flag (bits from +0x11AE8, 16 words a map).
    DC_FUNCTION(0x158500, "GetMapInitFlag__9CSaveDataFii", int, CSaveData_GetMapInitFlag, (Pointer<CSaveData> self, int mapNo, int mapFlag))
    {
        if (mapNo < 0 || mapNo >= 80)
            return 0;
        if (mapFlag < 0)
            return 0;
        int wordNo = mapFlag >> 5;
        if (wordNo >= 16)
            return 0;
        int i = mapFlag & 31;
        if (mapFlag < 0 && i)
            i -= 32;
        return (Field(CSaveData, mapInitFlags[wordNo + mapNo * 16], self.address) & (1 << (i & 31))) != 0;
    }

    // int CSaveData::SetMapInitFlag(int, int, int): a map-init flag set or cleared.
    DC_FUNCTION(0x1585a0, "SetMapInitFlag__9CSaveDataFiii", void, CSaveData_SetMapInitFlag, (Pointer<CSaveData> self, int mapNo, int mapFlag, int on))
    {
        if (mapNo < 0 || mapNo >= 80)
            return;
        if (mapFlag < 0)
            return;
        int wordNo = mapFlag >> 5;
        if (wordNo >= 16)
            return;
        int i = mapFlag & 31;
        if (mapFlag < 0 && i)
            i -= 32;
        int bit = 1 << (i & 31);
        Field(CSaveData, mapInitFlags[wordNo + mapNo * 16], self.address) &= ~bit;
        if (on)
            Field(CSaveData, mapInitFlags[wordNo + mapNo * 16], self.address) |= bit;
    }

    // void CSaveData::GetParts(int, int *): a part's counts (16 bytes each from +0x924).
    DC_FUNCTION(0x158060, "GetParts__9CSaveDataFiPi", Pointer<TownPartsRecord>, CSaveData_GetParts, (Pointer<CSaveData> self, int ground, Pointer<int> out))
    {
        if (ground < 0 || ground >= 6)
            return nullptr;
        int i;
        for (i = 0; turn(i < 130); i++)
        {
            if (self->grounds[ground].placed[i].partsNo < 0)
                break;
        }
        *out = i;
        return AddressOf(self, grounds[ground].placed[0]);
    }

    // void *CSaveData::GetGrdNPCData(int, int): an NPC's data (from +0x1144).
    DC_FUNCTION(0x1580d0, "GetGrdNPCData__9CSaveDataFii", Pointer<SaveGrdNpc>, CSaveData_GetGrdNPCData, (Pointer<CSaveData> self, int npcNo, int edNowTalkCharaInfoID))
    {
        if (npcNo < 11)
        {
            if (npcNo < 0 || npcNo >= 6)
                return nullptr;
            if (edNowTalkCharaInfoID >= 0 && edNowTalkCharaInfoID < 20)
                return AddressOf(self, grounds[npcNo].npcs[edNowTalkCharaInfoID]);
            return nullptr;
        }
        int mapNpc = 0;
        for (;; loopTurned())
        {
            int npc = sub_map[mapNpc];
            if (npc < 0)
                return nullptr;
            if (npcNo == npc)
                return AddressOf(self, mapNpcs[mapNpc]);
            mapNpc++;
        }
    }

    // int CSaveData::VisitMap(int, int): whether a map was visited, or marks it.
    DC_FUNCTION(0x158800, "VisitMap__9CSaveDataFii", int, CSaveData_VisitMap, (Pointer<CSaveData> self, int mapVisit, int visits))
    {
        if (mapVisit < 0 || mapVisit >= 80)
            return 0;
        Field(CSaveData, mapVisits[mapVisit], self.address) += visits;
        if (Field(CSaveData, mapVisits[mapVisit], self.address) >= 10000)
            Field(CSaveData, mapVisits[mapVisit], self.address) = 9999;
        return Field(CSaveData, mapVisits[mapVisit], self.address);
    }

    // int CSaveData::QuestDungeon(int, int): a dungeon's quest count (int16s from +0x12F88; the Demon Shaft's an int at +0x12F98), added to, capped at 9999.
    DC_FUNCTION(0x158870, "QuestDungeon__9CSaveDataFii", int, CSaveData_QuestDungeon, (Pointer<CSaveData> self, int dungeonQuest, int stackInt))
    {
        if (dungeonQuest == 6)
        {
            Field(CSaveData, demonShaftQuest, self.address) += stackInt;
            if (Field(CSaveData, demonShaftQuest, self.address) >= 10000)
                Field(CSaveData, demonShaftQuest, self.address) = 9999;
            return Field(CSaveData, demonShaftQuest, self.address);
        }
        if (dungeonQuest < 0 || dungeonQuest >= 6)
            return 0;
        Field(CSaveData, dungeonQuests[dungeonQuest], self.address) += stackInt;
        if (Field(CSaveData, dungeonQuests[dungeonQuest], self.address) >= 10000)
            Field(CSaveData, dungeonQuests[dungeonQuest], self.address) = 9999;
        return Field(CSaveData, dungeonQuests[dungeonQuest], self.address);
    }

    // void *CSaveData::GetElemData(int): an element's data (256 bytes each from +0x4CCC).
    DC_FUNCTION(0x1581a0, "GetElemData__9CSaveDataFi", int, CSaveData_GetElemData, (Pointer<CSaveData> self, int groundNo))
    {
        if (groundNo >= 0 && groundNo < 6)
            return int(AddressOf(self, elems[groundNo]).address);
        return 0;
    }

    // int CSaveData::AtraChipGet(int, int): an Atla chip got (its element data).
    DC_FUNCTION(0x158760, "AtraChipGet__9CSaveDataFii", int, CSaveData_AtraChipGet, (Pointer<CSaveData> self, int chara2, int chips))
    {
        Pointer<SaveElemData> elemData(CSaveData_GetElemData(self, chara2));
        if (chips < 0)
            return 0;
        if (!elemData)
            return 0;
        int count = 0;
        while (turn(count < 128))
        {
            if (elemData->chips[0] < 0)
            {
                elemData->chips[0] = chips;
                return 1;
            }
            count++;
            elemData = AddressOf(elemData, chips[1]).as<SaveElemData>();
        }
        return 0;
    }

    // CDngStatusData *CSaveData::GetDngStatus(): the dungeon status (+0x540C).
    DC_FUNCTION(0x1581e0, "GetDngStatus__9CSaveDataFv", Pointer<CDngStatusData>, CSaveData_GetDngStatus, (Pointer<CSaveData> self))
    {
        return AddressOf(self, dngStatus);
    }

    // CStockItem *CSaveData::GetStockItem(): the stock (+0xE0A8: + 0x60B0 + 0x7FF8).
    DC_FUNCTION(0x1581f0, "GetStockItem__9CSaveDataFv", Pointer<CStockItem>, CSaveData_GetStockItem, (Pointer<CSaveData> self))
    {
        return AddressOf(self, stock);
    }

    // void CSaveData::Initialize(): the save data cleared (memset), the dungeon status and the stock set up.
    DC_FUNCTION(0x158b60, "Initialize__9CSaveDataFv", void, CSaveData_Initialize, (Pointer<CSaveData> self))
    {
        memset(self, 0, 0x131c0);
        self->word1CC = -1;
        self->nowTime = 0.0f;
        for (int elem = 0; turn(elem < 6); elem++)
        {
            for (int chip = 0; turn(chip < 128); chip++)
                self->elems[elem].chips[chip] = -1;
        }
        Pointer<SaveGround> saveGround = AddressOf(self, grounds[0]);
        for (int i = 0; turn(i < 6); i++, saveGround++)
        {
            memset(saveGround, 0, 3000);
            for (int part = 0; turn(part < 24); part++)
            {
                for (int i2 = 0; turn(i2 < 6); i2++)
                    saveGround->parts[part].piecesGot[i2] = 0;
            }
            for (int i2 = 0; turn(i2 < 130); i2++)
                saveGround->placed[i2].partsNo = -1;
        }
        CDngStatusData_Initialize(AddressOf(self, dngStatus));
        CStockItem_Initialize(AddressOf(self, stock));
        memset(self, 0, 72);
        memset(AddressOf(self, gameFlags[0]), 0, 1024);
        memset(AddressOf(self, mapFlags[0]), 0, 4);
    }

    // void CSaveData::SetFishingRank(int, float): a fish's rank set by its size.
    DC_FUNCTION(0x157dc0, "SetFishingRank__9CSaveDataFif", void, CSaveData_SetFishingRank, (Pointer<CSaveData> self, int fish, Float size))
    {
        Frame<0x10> frame;
        Pointer<SetFishingRankFrame> setFishingRankFrame(frame + 0x0);
        Float worst = -1.0f;
        int fishRank = -1;
        int fishRank2;
        for (fishRank2 = 0; turn(fishRank2 < 64); fishRank2++)
        {
            Float size2 = self->fishRanks[fishRank2].size;
            if (size2 <= 0.0f)
            {
                self->fishRanks[fishRank2].size = size;
                self->fishRanks[fishRank2].fish = fish;
                break;
            }
            if (worst < 0.0f || worst > size2)
            {
                fishRank = fishRank2;
                worst = size2;
            }
        }
        if (fishRank2 == 64 && fishRank >= 0)
        {
            self->fishRanks[fishRank].size = size;
            self->fishRanks[fishRank].fish = fish;
        }
        for (int fishRank3 = 0; turn(fishRank3 < 63); fishRank3++)
        {
            for (int fishRank4 = fishRank3 + 1; turn(fishRank4 < 64); fishRank4++)
            {
                if (self->fishRanks[fishRank3].size < self->fishRanks[fishRank4].size)
                {
                    Float size2 = self->fishRanks[fishRank3].size;
                    Float rankWord = asFloat(self->fishRanks[fishRank3].word08);
                    Float word0C = asFloat(self->fishRanks[fishRank3].word0C);
                    setFishingRankFrame->swap.fish = self->fishRanks[fishRank3].fish;
                    setFishingRankFrame->swap.size = size2;
                    setFishingRankFrame->swap.word08 = rankWord.bits;
                    setFishingRankFrame->swap.word0C = word0C.bits;
                    self->fishRanks[fishRank3].fish = self->fishRanks[fishRank4].fish;
                    self->fishRanks[fishRank3].size = self->fishRanks[fishRank4].size;
                    self->fishRanks[fishRank3].word08 = self->fishRanks[fishRank4].word08;
                    self->fishRanks[fishRank3].word0C = self->fishRanks[fishRank4].word0C;
                    size2 = setFishingRankFrame->swap.size;
                    rankWord = asFloat(setFishingRankFrame->swap.word08);
                    word0C = asFloat(setFishingRankFrame->swap.word0C);
                    self->fishRanks[fishRank4].fish = setFishingRankFrame->swap.fish;
                    self->fishRanks[fishRank4].size = size2;
                    self->fishRanks[fishRank4].word08 = rankWord.bits;
                    self->fishRanks[fishRank4].word0C = word0C.bits;
                }
            }
        }
    }

    // int CSaveData::AtraPartsGet(int, int): an Atla part got (its village's edit parts info).
    DC_FUNCTION(0x158660, "AtraPartsGet__9CSaveDataFii", int, CSaveData_AtraPartsGet, (Pointer<CSaveData> self, int village, int partNo))
    {
        Pointer<SavePartInfo> editPartsInfo = CSaveData_GetEditPartsInfo(self, village, partNo);
        if (!editPartsInfo)
            return 0;
        int editAtraPartsData = GetEditAtraPartsData(village, partNo);
        if (!editAtraPartsData)
            return 0;
        if (int(*Pointer<uint32_t>(editAtraPartsData + 4)) > 0)
        {
            if (!editPartsInfo->inUse)
                editPartsInfo->totalCount = 5;
            else
            {
                editPartsInfo->totalCount += 5;
                if (int(*Pointer<uint32_t>(editAtraPartsData)) < editPartsInfo->totalCount)
                    editPartsInfo->totalCount = *Pointer<uint16_t>(editAtraPartsData);
            }
            editPartsInfo->inUse = 1;
        }
        else
        {
            if (editPartsInfo->inUse)
                return 0;
            editPartsInfo->inUse = 1;
        }
        return 1;
    }

    // void CMenuCursor::InitPos(): the menus' cursors put back at their first places.
    DC_FUNCTION(0x158ae0, "InitPos__11CMenuCursorFv", void, CMenuCursor_InitPos, (Pointer<CMenuCursor> self))
    {
        for (int i = 0; turn(i < 10); i++)
            self->cursor[i] = 0;
        for (int i = 0; turn(i < 10); i++)
            self->screen[i] = -1;
        self->screen[0] = 4;
        self->screen[2] = 6;
        self->screen[3] = 0;
        self->itemCategory = 0;
    }

    // CObject::SetPosition(float *): it calls sceVu0CopyVector.
    DC_FUNCTION(0x157b00, "SetPosition__7CObjectFPf", void, CObject_SetPosition2, (Pointer<CObject> self, Pointer<Float> pos))
    {
        sceVu0CopyVector(AddressOf(self, position), pos);
    }

    // GetEditAtraData(int, int): a leaf (no calls).
    DC_FUNCTION(0x158d80, "GetEditAtraData__Fii", Pointer<int>, GetEditAtraData, (int mapNo, int atraNo))
    {
        if (mapNo < 0 || mapNo >= 6)
            return nullptr;
        if (atraNo < 0 || atraNo >= 100)
            return nullptr;
        return (EditElementData + (atraNo * 12 + (mapNo * 15) * 80)).as<int>();
    }

    // GetEditAtraPartsData(int, int): a leaf (no calls).
    DC_FUNCTION(0x158e00, "GetEditAtraPartsData__Fii", int, GetEditAtraPartsData, (int village, int partNo))
    {
        if (village < 0 || village >= 6)
            return 0;
        if (partNo >= 0 && partNo < 24)
            return (EditPartsData + (partNo * 188 + village * 4700)).address;
        return 0;
    }

    // GetEditAtraChipData(int, int): it calls GetEditAtraData.
    DC_FUNCTION(0x158e80, "GetEditAtraChipData__Fii", Pointer<int>, GetEditAtraChipData, (int village, int chip))
    {
        return GetEditAtraData(village, chip + 40);
    }

    // LensFlare(CTexture *, float *, unsigned char, unsigned char, unsigned char): it calls MGRotTransPers2D, fptosi,
    // setbilinear, set2DSprite, MGFillBox.
    DC_FUNCTION(0x158eb0, "LensFlare__FP8CTexturePfUcUcUc", void, LensFlare, (Pointer<CTexture> texture, Pointer<Float> lightPos, int red, int green, int blue))
    {
        Frame<0x140> frame;
        Pointer<LensFlareFrame> lensFlareFrame(frame + 0x0);
        Pointer<IntRect> box(frame + 0x130);
        lensFlareFrame->red = red;
        lensFlareFrame->green = green;
        lensFlareFrame->blue = blue;
        if (!texture)
            return;
        int mGRotTransPers2D = MGRotTransPers2D(AddressOf(lensFlareFrame, screen), lightPos, 0);
        int x = lensFlareFrame->screen.x;
        int y = lensFlareFrame->screen.y;
        copyBytes(AddressOf(lensFlareFrame, ghostPlaces[0]), 0x25df70, 64);
        for (int ghostPlace = 0; turn(ghostPlace < 8); ghostPlace++)
        {
            Float ghostPlaces = lensFlareFrame->ghostPlaces[ghostPlace];
            int h = fptosi(64.0f * lensFlareFrame->ghostSizes[ghostPlace]);
            int ghostX = fptosi(Float(320 - x) * ghostPlaces);
            int halfH = h >> 1;
            int x2 = ghostX + x - halfH;
            int y2 = fptosi(Float(224 - y) * ghostPlaces) + y - halfH;
            if (mGRotTransPers2D && x >= 0 && x < 640 && y >= 0 && y < 448)
            {
                setbilinear(1);
                set2DSprite(0, texture, Rect(x2, y2, h, h), Rect(0, 0, 64, 64));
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
        int dx = 0;
        int dy = 0;
        if (x >= 320)
            dx = 320 - (x - 320);
        if (x < 320)
            dx = x;
        if (y >= 224)
            dy = 224 - (y - 224);
        if (y < 224)
            dy = y;
        Float glare = Float((dx + dy) >> 1) / 2.7f;
        fptosi(glare);
        *box = {0, 0, 10240, 3584};
        int alpha = fptosi(glare) & 255;
        MGFillBox(box, lensFlareFrame->red, lensFlareFrame->green, lensFlareFrame->blue, alpha);
    }

    // CObjectFrame::SetRotAcceleration(CVector3<f>): a leaf (no calls).
    DC_FUNCTION(0x157ac0, "SetRotAcceleration__12CObjectFrameF11CVector3<f>", void, CObjectFrame_SetRotAcceleration, (Pointer<CObjectFrame> self, int vector))
    {
        Frame<0x20> frame;
        Pointer<Quad> values(frame + 0x0);
        values[1] = *Pointer<Quad>(vector);
        values[0] = values[1];
        *AddressOf(self, rotAcceleration).as<Quad>() = values[1];
        self->changed = 1;
    }
}
