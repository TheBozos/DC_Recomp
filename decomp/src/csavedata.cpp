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
    DC_FUNCTION(0x157b30, "GetConfigData__9CSaveDataFv", int, CSaveData_GetConfigData, (int self))
    {
        return self;
    }

    // void CSaveData::ConvertConfig(SV_CONFIG_SYS *): the config to the system's copy.
    DC_FUNCTION(0x158940, "ConvertConfig__9CSaveDataFP13SV_CONFIG_SYS", void, CSaveData_ConvertConfig, (Pointer<CSaveData> self, int a1))
    {
        self->configCursorPos = self->menuCursor.reset;
        self->config15 = self->dngStatus.minimapMode;
        memset(a1, 0, 64);
        for (int i = 0; turn(i < 3); i++)
        {
            for (int i2 = 0; turn(i2 < 18); i2++)
                *Pointer<uint8_t>(a1 + i * 18 + i2) = uint8_t(self->gap000[i2 * 4]);
        }
    }

    // void CSaveData::InvertConfig(SV_CONFIG_SYS *): the config from the system's copy, the menu cursor placed.
    DC_FUNCTION(0x158a00, "InvertConfig__9CSaveDataFP13SV_CONFIG_SYS", int, CSaveData_InvertConfig, (Pointer<CSaveData> self, int a1))
    {
        for (int i = 0; turn(i < 18); i++)
        {
            int n = int8_t(*Pointer<uint8_t>(i + a1));
            if (int8_t(*Pointer<uint8_t>(i + a1 + 18)) != n)
                return 0;
            if (int8_t(*Pointer<uint8_t>(i + a1 + 36)) != n)
                return 0;
        }
        for (int i = 0; turn(i < 18); i++)
            *Pointer<uint32_t>(self.address + i * 4) = int8_t(*Pointer<uint8_t>(a1 + i));
        self->menuCursor.reset = self->configCursorPos;
        if (self->menuCursor.reset)
            CMenuCursor_InitPos(AddressOf(self, menuCursor));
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
        return self->nowTime;
    }

    // void CSaveData::SetNowTime(float): the time of day set.
    DC_FUNCTION(0x157bc0, "SetNowTime__9CSaveDataFf", void, CSaveData_SetNowTime, (Pointer<CSaveData> self, Float a1))
    {
        self->nowTime = a1;
    }

    // void CSaveData::AddNowTime(float): the time of day moved on; past its day, the day turns (AddDay).
    DC_FUNCTION(0x157be0, "AddNowTime__9CSaveDataFf", void, CSaveData_AddNowTime, (Pointer<CSaveData> self, Float a1))
    {
        Float nowTime = self->nowTime;
        self->nowTime = nowTime + a1;
        if (nowTime < 8.5f && game_dpfge(fptodp(self->nowTime), 0x4021000000000000))
            CSaveData_AddDay(self, 1);
        Float nowTime2 = self->nowTime;
        if (nowTime2 >= 12.0f)
            self->nowTime = nowTime2 - 12.0f;
        Float nowTime3 = self->nowTime;
        if (nowTime3 >= 0.0f)
            return;
        self->nowTime = nowTime3 + 12.0f;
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
        if (self->day >= 9999)
            self->day = 9998;
        if (self->day >= 0)
            return;
        self->day = 0;
    }

    // int CSaveData::AddDay(int): days added (SetDay).
    DC_FUNCTION(0x157d10, "AddDay__9CSaveDataFi", void, CSaveData_AddDay, (Pointer<CSaveData> self, int a1))
    {
        self->day += a1;
        CSaveData_SetDay(self, self->day);
    }

    // void CSaveData::SetFishingPoint(int): the fishing points (+0x1DC) set.
    DC_FUNCTION(0x157d80, "SetFishingPoint__9CSaveDataFi", void, CSaveData_SetFishingPoint, (Pointer<CSaveData> self, int a1))
    {
        self->fishingPoints = a1;
        if (self->fishingPoints >= 10000)
            self->fishingPoints = 9999;
        if (self->fishingPoints >= 0)
            return;
        self->fishingPoints = 0;
    }

    // void CSaveData::AddFishingPoint(int): fishing points added.
    DC_FUNCTION(0x157d40, "AddFishingPoint__9CSaveDataFi", void, CSaveData_AddFishingPoint, (Pointer<CSaveData> self, int a1))
    {
        self->fishingPoints += a1;
        if (self->fishingPoints >= 10000)
            self->fishingPoints = 9999;
        if (self->fishingPoints >= 0)
            return;
        self->fishingPoints = 0;
    }

    // int CSaveData::GetFishingRank(int): a fish's rank (16 bytes each from +0x1E0).
    DC_FUNCTION(0x157f40, "GetFishingRank__9CSaveDataFi", int, CSaveData_GetFishingRank, (int self, int a1))
    {
        if (a1 < 0 || a1 >= 64)
            return 0;
        if (Member(SaveFishRank, size, uint32_t(a1 * 16 + self + 484)) > 0.0f && Pointer<SaveFishRank>(a1 * 16 + self + 480)->fish >= 0)
            return a1 * 16 + self + 480;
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
        return (self->gameFlags[n] & (1 << (i & 31))) != 0;
    }

    // int CSaveData::SetGameFlag(int, int): a game flag set or cleared.
    DC_FUNCTION(0x158280, "SetGameFlag__9CSaveDataFii", void, CSaveData_SetGameFlag, (Pointer<CSaveData> self, int a1, int a2))
    {
        if (a1 < 0)
            return;
        int n = a1 >> 5;
        if (n >= 256)
            return;
        int i = a1 & 31;
        if (a1 < 0 && i)
            i -= 32;
        int n2 = 1 << (i & 31);
        self->gameFlags[n] &= ~n2;
        if (a2)
            self->gameFlags[n] |= n2;
    }

    // int CSaveData::GetGameIntFlag(int): an int flag (+0x10668).
    DC_FUNCTION(0x158320, "GetGameIntFlag__9CSaveDataFi", int, CSaveData_GetGameIntFlag, (Pointer<CSaveData> self, int a1))
    {
        if (a1 >= 32)
            return 0;
        return self->gameIntFlags[a1];
    }

    // int CSaveData::SetGameIntFlag(int, int): an int flag set.
    DC_FUNCTION(0x158360, "SetGameIntFlag__9CSaveDataFii", void, CSaveData_SetGameIntFlag, (Pointer<CSaveData> self, int a1, int a2))
    {
        if (a1 >= 32)
            return;
        self->gameIntFlags[a1] = a2;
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
            return self + a1 * 3000 + a2 * 24 + 1764;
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
        return (self->mapFlags[a1 * 16 + n] & (1 << (i & 31))) != 0;
    }

    // int CSaveData::SetMapFlag(int, int, int): a map flag set or cleared.
    DC_FUNCTION(0x158440, "SetMapFlag__9CSaveDataFiii", void, CSaveData_SetMapFlag, (Pointer<CSaveData> self, int a1, int a2, int a3))
    {
        if (a1 < 0 || a1 >= 80)
            return;
        if (a2 < 0)
            return;
        int n = a2 >> 5;
        if (n >= 16)
            return;
        int i = a2 & 31;
        if (a2 < 0 && i)
            i -= 32;
        int n2 = 1 << (i & 31);
        self->mapFlags[a1 * 16 + n] &= ~n2;
        if (a3)
            self->mapFlags[a1 * 16 + n] |= n2;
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
        return (Field(CSaveData, mapInitFlags[a1 * 16 + n], self.address) & (1 << (i & 31))) != 0;
    }

    // int CSaveData::SetMapInitFlag(int, int, int): a map-init flag set or cleared.
    DC_FUNCTION(0x1585a0, "SetMapInitFlag__9CSaveDataFiii", void, CSaveData_SetMapInitFlag, (Pointer<CSaveData> self, int a1, int a2, int a3))
    {
        if (a1 < 0 || a1 >= 80)
            return;
        if (a2 < 0)
            return;
        int n = a2 >> 5;
        if (n >= 16)
            return;
        int i = a2 & 31;
        if (a2 < 0 && i)
            i -= 32;
        int n2 = 1 << (i & 31);
        Field(CSaveData, mapInitFlags[a1 * 16 + n], self.address) &= ~n2;
        if (a3)
            Field(CSaveData, mapInitFlags[a1 * 16 + n], self.address) |= n2;
    }

    // void CSaveData::GetParts(int, int *): a part's counts (16 bytes each from +0x924).
    DC_FUNCTION(0x158060, "GetParts__9CSaveDataFiPi", int, CSaveData_GetParts, (int self, int a1, int a2))
    {
        if (a1 < 0 || a1 >= 6)
            return 0;
        int i;
        for (i = 0; turn(i < 130); i++)
        {
            if (Pointer<TownPartsRecord>(self + a1 * 3000 + 2340 + i * 16)->partsNo < 0)
                break;
        }
        *Pointer<uint32_t>(a2) = i;
        return self + a1 * 3000 + 2340;
    }

    // void *CSaveData::GetGrdNPCData(int, int): an NPC's data (from +0x1144).
    DC_FUNCTION(0x1580d0, "GetGrdNPCData__9CSaveDataFii", int, CSaveData_GetGrdNPCData, (int self, int a1, int a2))
    {
        if (a1 < 11)
        {
            if (a1 < 0 || a1 >= 6)
                return 0;
            if (a2 >= 0 && a2 < 20)
                return self + a1 * 3000 + a2 * 12 + 4420;
            return 0;
        }
        int i = 0;
        do
        {
            int n = sub_map[i];
            if (n < 0)
                return 0;
            if (a1 == n)
                return self + i * 12 + 21196;
            i++;
        } while (turn(true));
    }

    // int CSaveData::VisitMap(int, int): whether a map was visited, or marks it.
    DC_FUNCTION(0x158800, "VisitMap__9CSaveDataFii", int, CSaveData_VisitMap, (Pointer<CSaveData> self, int a1, int a2))
    {
        if (a1 < 0 || a1 >= 80)
            return 0;
        Field(CSaveData, mapVisits[a1], self.address) += a2;
        if (Field(CSaveData, mapVisits[a1], self.address) >= 10000)
            Field(CSaveData, mapVisits[a1], self.address) = 9999;
        return Field(CSaveData, mapVisits[a1], self.address);
    }

    // int CSaveData::QuestDungeon(int, int): a dungeon's quest count (int16s from +0x12F88; the Demon Shaft's an int at +0x12F98), added to, capped at 9999.
    DC_FUNCTION(0x158870, "QuestDungeon__9CSaveDataFii", int, CSaveData_QuestDungeon, (Pointer<CSaveData> self, int a1, int a2))
    {
        if (a1 == 6)
        {
            Field(CSaveData, demonShaftQuest, self.address) += a2;
            if (Field(CSaveData, demonShaftQuest, self.address) >= 10000)
                Field(CSaveData, demonShaftQuest, self.address) = 9999;
            return Field(CSaveData, demonShaftQuest, self.address);
        }
        if (a1 < 0 || a1 >= 6)
            return 0;
        Field(CSaveData, dungeonQuests[a1], self.address) += a2;
        if (Field(CSaveData, dungeonQuests[a1], self.address) >= 10000)
            Field(CSaveData, dungeonQuests[a1], self.address) = 9999;
        return Field(CSaveData, dungeonQuests[a1], self.address);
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
        while (turn(i < 128))
        {
            if (elemData->chips[0] < 0)
            {
                elemData->chips[0] = a2;
                return 1;
            }
            i++;
            elemData = AddressOf(elemData, chips[1]).as<SaveElemData>();
        }
        return 0;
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
        memset(self.address, 0, 0x131c0);
        self->word1CC = -1;
        self->nowTime = 0.0f;
        for (int i = 0; turn(i < 6); i++)
        {
            for (int i2 = 0; turn(i2 < 128); i2++)
                self->elems[i].chips[i2] = -1;
        }
        Pointer<SavePartInfo> savePartInfo = AddressOf(self, grounds[0]).as<SavePartInfo>();
        int i = 0;
        while (turn(i < 6))
        {
            memset(savePartInfo.address, 0, 3000);
            for (int i2 = 0; turn(i2 < 24); i2++)
            {
                for (int i3 = 0; turn(i3 < 6); i3++)
                    savePartInfo->piecesGot[i2 * 12 + i3 + 52] = 0;
            }
            for (int i2 = 0; turn(i2 < 130); i2++)
                Pointer<SaveGround>(savePartInfo.address)->placed[i2].partsNo = -1;
            i++;
            savePartInfo = Pointer<SavePartInfo>(savePartInfo.address + 3000);
        }
        CDngStatusData_Initialize(AddressOf(self, dngStatus));
        CStockItem_Initialize(AddressOf(self, stock));
        memset(self.address, 0, 72);
        memset(int(AddressOf(self, gameFlags[0]).address), 0, 1024);
        memset(int(AddressOf(self, mapFlags[0]).address), 0, 4);
    }

    // void CSaveData::SetFishingRank(int, float): a fish's rank set by its size.
    DC_FUNCTION(0x157dc0, "SetFishingRank__9CSaveDataFif", void, CSaveData_SetFishingRank, (int self, int a1, Float a2))
    {
        Frame<0x10> frame;
        Pointer<SetFishingRankFrame> setFishingRankFrame(frame + 0x0);
        Float f2 = -1.0f;
        int n = -1;
        int i;
        for (i = 0; turn(i < 64); i++)
        {
            Float size = Member(SaveFishRank, size, uint32_t(i * 16 + self + 484));
            if (size <= 0.0f)
            {
                Member(SaveFishRank, size, uint32_t(i * 16 + self + 484)) = a2;
                Pointer<SaveFishRank>(i * 16 + self + 480)->fish = a1;
                break;
            }
            if (f2 < 0.0f || f2 > size)
            {
                n = i;
                f2 = size;
            }
        }
        if (i == 64 && n >= 0)
        {
            Member(SaveFishRank, size, uint32_t(n * 16 + self + 484)) = a2;
            Pointer<SaveFishRank>(n * 16 + self + 480)->fish = a1;
        }
        for (int i2 = 0; turn(i2 < 63); i2++)
        {
            for (int i3 = i2 + 1; turn(i3 < 64); i3++)
            {
                if (Member(SaveFishRank, size, uint32_t(i2 * 16 + self + 484)) < Member(SaveFishRank, size, uint32_t(i3 * 16 + self + 484)))
                {
                    Float size = Member(SaveFishRank, size, uint32_t(i2 * 16 + self + 484));
                    Float word08 = asFloat(Member(SaveFishRank, word08, uint32_t(i2 * 16 + self + 488)));
                    Float word0C = asFloat(Member(SaveFishRank, word0C, uint32_t(i2 * 16 + self + 492)));
                    setFishingRankFrame->swap.fish = Pointer<SaveFishRank>(i2 * 16 + self + 480)->fish;
                    setFishingRankFrame->swap.size = size;
                    setFishingRankFrame->swap.word08 = word08.bits;
                    setFishingRankFrame->swap.word0C = word0C.bits;
                    Pointer<SaveFishRank>(i2 * 16 + self + 480)->fish = Pointer<SaveFishRank>(i3 * 16 + self + 480)->fish;
                    Member(SaveFishRank, size, uint32_t(i2 * 16 + self + 484)) = Member(SaveFishRank, size, uint32_t(i3 * 16 + self + 484));
                    Member(SaveFishRank, word08, uint32_t(i2 * 16 + self + 488)) = Member(SaveFishRank, word08, uint32_t(i3 * 16 + self + 488));
                    Member(SaveFishRank, word0C, uint32_t(i2 * 16 + self + 492)) = Member(SaveFishRank, word0C, uint32_t(i3 * 16 + self + 492));
                    Float size2 = setFishingRankFrame->swap.size;
                    Float word082 = asFloat(setFishingRankFrame->swap.word08);
                    Float word0C2 = asFloat(setFishingRankFrame->swap.word0C);
                    Pointer<SaveFishRank>(i3 * 16 + self + 480)->fish = setFishingRankFrame->swap.fish;
                    Member(SaveFishRank, size, uint32_t(i3 * 16 + self + 484)) = size2;
                    Member(SaveFishRank, word08, uint32_t(i3 * 16 + self + 488)) = word082.bits;
                    Member(SaveFishRank, word0C, uint32_t(i3 * 16 + self + 492)) = word0C2.bits;
                }
            }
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
                if (int(*Pointer<uint32_t>(editAtraPartsData)) < editPartsInfo2->totalCount)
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
        for (int i = 0; turn(i < 10); i++)
            self->screen[i] = -1;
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
        int n = a0 * 15;
        return (EditElementData + (a1 * 12 + n * 80)).address;
    }

    // GetEditAtraPartsData(int, int): a leaf (no calls).
    DC_FUNCTION(0x158e00, "GetEditAtraPartsData__Fii", int, GetEditAtraPartsData, (int a0, int a1))
    {
        if (a0 < 0 || a0 >= 6)
            return 0;
        if (a1 >= 0 && a1 < 24)
            return (EditPartsData + (a1 * 188 + a0 * 4700)).address;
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
        Pointer<LensFlareFrame> lensFlareFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0x110);
        Pointer<IntRect> intRect2(frame + 0x120);
        Pointer<IntRect> intRect3(frame + 0x130);
        lensFlareFrame->red = a2;
        lensFlareFrame->green = a3;
        lensFlareFrame->blue = a4;
        if (!a0)
            return;
        int mGRotTransPers2D = MGRotTransPers2D(frame + 0xc0, a1, 0);
        int x4 = lensFlareFrame->screen.x;
        int y4 = lensFlareFrame->screen.y;
        Quad quad = *Pointer<Quad>(0x25df80);
        *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x25df70);
        *Pointer<Quad>(frame + 0xd0 + 16) = quad;
        Quad quad2 = *Pointer<Quad>(0x25dfa0);
        *Pointer<Quad>(frame + 0xf0) = *Pointer<Quad>(0x25df90);
        *Pointer<Quad>(frame + 0xf0 + 16) = quad2;
        for (int i = 0; turn(i < 8); i++)
        {
            Float ghostPlaces = lensFlareFrame->ghostPlaces[i];
            int fptosi2 = fptosi(64.0f * lensFlareFrame->ghostSizes[i]);
            int fptosi3 = fptosi(Float(320 - x4) * ghostPlaces);
            int n = fptosi2 >> 1;
            int n2 = fptosi3 + x4 - n;
            int n3 = fptosi(Float(224 - y4) * ghostPlaces) + y4 - n;
            if (mGRotTransPers2D && x4 >= 0 && x4 < 640 && y4 >= 0 && y4 < 448)
            {
                setbilinear(1);
                intRect2->x = 0;
                intRect2->y = 0;
                intRect2->w = 64;
                intRect2->h = 64;
                intRect->x = n2;
                intRect->y = n3;
                intRect->w = fptosi2;
                intRect->h = fptosi2;
                set2DSprite(0, a0, intRect, intRect2);
            }
        }
        if (!mGRotTransPers2D)
            return;
        if (x4 < 0)
            return;
        if (x4 >= 640)
            return;
        if (y4 < 0)
            return;
        if (y4 >= 448)
            return;
        int n = 0;
        int n2 = 0;
        if (x4 >= 320)
            n = 320 - (x4 - 320);
        if (x4 < 320)
            n = x4;
        if (y4 >= 224)
            n2 = 224 - (y4 - 224);
        if (y4 < 224)
            n2 = y4;
        Float f2 = Float((n + n2) >> 1) / 2.7f;
        fptosi(f2);
        intRect3->x = 0;
        intRect3->y = 0;
        intRect3->w = 10240;
        intRect3->h = 3584;
        int n3 = fptosi(f2) & 255;
        MGFillBox(intRect3, lensFlareFrame->red, lensFlareFrame->green, lensFlareFrame->blue, n3);
    }

    // CObjectFrame::SetRotAcceleration(CVector3<f>): a leaf (no calls).
    DC_FUNCTION(0x157ac0, "SetRotAcceleration__12CObjectFrameF11CVector3<f>", void, CObjectFrame_SetRotAcceleration, (Pointer<CObjectFrame> self, int a1))
    {
        Frame<0x20> frame;
        *Pointer<Quad>(frame + 0x10) = *Pointer<Quad>(a1);
        *Pointer<Quad>(frame + 0) = *Pointer<Quad>(frame + 0x10);
        *Pointer<Quad>(int(AddressOf(self, rotAcceleration).address)) = *Pointer<Quad>(frame + 0x10);
        self->changed = 1;
    }
}
