// The save data's users (CSaveData through its pointer, world.h: saveDataPtr): the Mardan sword and the fishing
// records, the game flags the menus check, the dungeon status's items (check, get, add, lose), the NPCs' talk, the Atla
// tips and messages, the characters' names, the town editor's load and save, the menus' cursors on exit, the default
// weapon.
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // int GetMardanGareyanFlag(): the Mardan sword's flag (a word of the save data).
    DC_ROUTINE(0x1f1270, "GetMardanGareyanFlag__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(world().saveDataPtr);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] + 0x2f94));
        return;
    }

    // int AlreadyGetMardanWeapon(): whether the Mardan sword was got (a game flag and its own flag).
    DC_ROUTINE(0x1f13a0, "AlreadyGetMardanWeapon__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f13b8: goto L1f13b8;
        case 0x1f13c8: goto L1f13c8;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = 0xca;
        if (call.callGuest(8, 0x158200, 0x1f13b8)) // CSaveData::GetGameFlag
            return;
    L1f13b8:
        if (r[2].ud[0] != 0)
            goto L1f13e8;
        if (call.callGuest(8, 0x1f1270, 0x1f13c8)) // GetMardanGareyanFlag
            return;
    L1f13c8:
        if (sd(r[2].ud[0]) <= 0)
            goto L1f13dc;
        r[2].ud[0] = 1;
        goto L1f13e0;
    L1f13dc:
        r[2].ud[0] = 2;
    L1f13e0:
        goto L1f1400;
    L1f13e8:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
            goto L1f1400;
        r[2] = {};
        goto L1f1400;
    L1f1400:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1f13a0, 0x1f13b8, 0x1f13c8);

    // void SetAlreadyGetMardanWeapon(int): the Mardan sword's game flag set.
    DC_ROUTINE(0x1f1290, "SetAlreadyGetMardanWeapon__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f12ac: goto L1f12ac;
        default: break;
        }
        call.open(0x10, saves);
        r[6] = r[4];
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = 0xca;
        if (call.callGuest(8, 0x158280, 0x1f12ac)) // CSaveData::SetGameFlag
            return;
    L1f12ac:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1f1290, 0x1f12ac);

    // int GetFishMardanGarayanNum(): the Mardan Garayan fish count (an int flag).
    DC_ROUTINE(0x1f1340, "GetFishMardanGarayanNum__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f1358: goto L1f1358;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = 0x14;
        if (call.callGuest(8, 0x158320, 0x1f1358)) // CSaveData::GetGameIntFlag
            return;
    L1f1358:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1f1340, 0x1f1358);

    // void SetFishMardanGarayanNum(int): the Mardan Garayan fish count set (an int flag; printed).
    DC_ROUTINE(0x1f12c0, "SetFishMardanGarayanNum__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f12d8: goto L1f12d8;
        case 0x1f1308: goto L1f1308;
        case 0x1f1310: goto L1f1310;
        case 0x1f1324: goto L1f1324;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x1f1340, 0x1f12d8)) // GetFishMardanGarayanNum
            return;
    L1f12d8:
        r[6].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        if (sd(r[6].ud[0]) >= 0)
            goto L1f12e8;
        r[6] = {};
    L1f12e8:
        r[1].ud[0] = sd(r[6].ud[0]) < 10001 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1f12f8;
        r[6].ud[0] = 0x2710;
    L1f12f8:
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = 0x14;
        if (call.callGuest(8, 0x158360, 0x1f1308)) // CSaveData::SetGameIntFlag
            return;
    L1f1308:
        if (call.callGuest(8, 0x1f1340, 0x1f1310)) // GetFishMardanGarayanNum
            return;
    L1f1310:
        r[3].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d3e0;
        r[5] = r[2];
        if (call.callGuest(8, 0x104698, 0x1f1324)) // printf
            return;
    L1f1324:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1f12c0, 0x1f12d8, 0x1f1308, 0x1f1310, 0x1f1324);

    // void ClearFishMardanGarayanNum(): the Mardan Garayan fish count cleared.
    DC_ROUTINE(0x1f1370, "ClearFishMardanGarayanNum__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f138c: goto L1f138c;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = 0x14;
        r[6] = {};
        if (call.callGuest(8, 0x158360, 0x1f138c)) // CSaveData::SetGameIntFlag
            return;
    L1f138c:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1f1370, 0x1f138c);

    // int GetFishingRankData(int): a fishing rank (GetFishingRank).
    DC_ROUTINE(0x1f2e50, "GetFishingRankData__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f2e68: goto L1f2e68;
        default: break;
        }
        call.open(0x10, saves);
        r[5] = r[4];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157f40, 0x1f2e68)) // CSaveData::GetFishingRank
            return;
    L1f2e68:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1f2e50, 0x1f2e68);

    // void ExitFishingExchange(): the fishing exchange left: the points saved, its textures freed, the pad back.
    DC_ROUTINE(0x1f2d30, "ExitFishingExchange__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1f2d58: goto L1f2d58;
        case 0x1f2d70: goto L1f2d70;
        case 0x1f2d80: goto L1f2d80;
        case 0x1f2d90: goto L1f2d90;
        case 0x1f2da0: goto L1f2da0;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da0be4) = r[2].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        r[1].ud[0] = 0x1d90000;
        r[5].ud[0] = sx(word(call, 0x1d90398));
        if (call.callGuest(8, 0x157d80, 0x1f2d58)) // CSaveData::SetFishingPoint
            return;
    L1f2d58:
        r[1].ud[0] = 0x1d90000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d90390)));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133700, 0x1f2d70)) // CTextureManager::DeleteTextureBlock
            return;
    L1f2d70:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133a60, 0x1f2d80)) // CTextureManager::CleanUpTextureList
            return;
    L1f2d80:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b8f0, 0x1f2d90)) // CGamePad::AutoRepeatOff
            return;
    L1f2d90:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b930, 0x1f2da0)) // CGamePad::MenuModeOff
            return;
    L1f2da0:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1f2d30, 0x1f2d58, 0x1f2d70, 0x1f2d80, 0x1f2d90, 0x1f2da0);

    // int GetMenuHebikiriFlag(): a game flag the menu checks.
    DC_ROUTINE(0x20bf80, "GetMenuHebikiriFlag__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20bf98: goto L20bf98;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = 0x30;
        if (call.callGuest(8, 0x158200, 0x20bf98)) // CSaveData::GetGameFlag
            return;
    L20bf98:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x20bf80, 0x20bf98);

    // int EastKingCheckComplete(): whether the east king's request is done (game flags).
    DC_ROUTINE(0x20eae0, "EastKingCheckComplete__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20eb28: goto L20eb28;
        case 0x20eb18: goto L20eb18;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = sx(world().saveDataPtr);
        if (r[2].ud[0] != 0)
            goto L20eb08;
        r[2] = {};
        goto L20eb48;
    L20eb08:
        r[16].ud[0] = 1;
        r[17] = {};
        goto L20eb38;
    L20eb18:
        r[5].ud[0] = sx(r[17].uw[0] + 0xe6);
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x158200, 0x20eb28)) // CSaveData::GetGameFlag
            return;
    L20eb28:
        if (r[2].ud[0] != 0)
            goto L20eb34;
        r[16] = {};
    L20eb34:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L20eb38:
        r[2].ud[0] = sd(r[17].ud[0]) < 12 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20eb18))
                return;
            goto L20eb18;
        }
        r[2] = r[16];
    L20eb48:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x20eae0, 0x20eb28, 0x20eb18);

    // int GetGameFlagForManualMenu(): whether the manual menu shows (an item in the dungeon status).
    DC_ROUTINE(0x233560, "GetGameFlagForManualMenu__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x233578: goto L233578;
        case 0x2335a0: goto L2335a0;
        default: break;
        }
        call.open(0x20, saves);
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x233578)) // CSaveData::GetDngStatus
            return;
    L233578:
        if (r[2].ud[0] != 0)
            goto L23358c;
        r[2].ud[0] = 1;
        goto L2335b0;
    L23358c:
        r[16] = {};
        r[4] = r[2];
        r[5].ud[0] = 0xfd;
        if (call.callGuest(8, 0x1bd940, 0x2335a0)) // CDngStatusData::SearchItemIndexNo
            return;
    L2335a0:
        if (sd(r[2].ud[0]) < 0)
            goto L2335ac;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L2335ac:
        r[2] = r[16];
    L2335b0:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x233560, 0x233578, 0x2335a0);

    // int AlreadyPeopleTalk(int, int): whether an NPC talked (GetGrdNPCData).
    DC_ROUTINE(0x2185a0, "AlreadyPeopleTalk__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2185c8: goto L2185c8;
        default: break;
        }
        call.open(0x20, saves);
        r[2] = r[4];
        r[16] = r[5];
        r[6].ud[0] = sx(r[16].uw[0] - 0x28);
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5] = r[2];
        if (call.callGuest(8, 0x1580d0, 0x2185c8)) // CSaveData::GetGrdNPCData
            return;
    L2185c8:
        if (r[2].ud[0] == 0)
            goto L2185dc;
        r[3].ud[0] = sx(r[16].uw[0] - 0x28);
        if (sd(r[3].ud[0]) >= 0)
            goto L2185e8;
    L2185dc:
        r[2].ud[0] = 1;
        goto L2185f0;
    L2185e8:
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
    L2185f0:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x2185a0, 0x2185c8);

    // int AtraTipCanDisplay(EDIT_CHIP_ATTACH_DATA *): whether an Atla tip can show (GetGrdNPCData).
    DC_ROUTINE(0x2188e0, "AtraTipCanDisplay__FP21EDIT_CHIP_ATTACH_DATA", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x218928: goto L218928;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = 1;
        if (r[4].ud[0] == 0)
            goto L21893c;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < 40 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L21893c;
        r[6].ud[0] = sx(word(call, r[4].uw[0] + 0x18));
        if (sd(r[6].ud[0]) < 0)
            goto L21893c;
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1da80dc)));
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1580d0, 0x218928)) // CSaveData::GetGrdNPCData
            return;
    L218928:
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = r[2].ud[0] & 0x2;
        if (r[2].ud[0] != 0)
            goto L21893c;
        r[16] = {};
    L21893c:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x2188e0, 0x218928);

    // int GetAtraMsgNo(int, int): an Atla's message number (its edit data, an int flag).
    DC_ROUTINE(0x218cc0, "GetAtraMsgNo__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x218d04: goto L218d04;
        case 0x218d50: goto L218d50;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        if (sd(r[16].ud[0]) < 0)
            goto L218cf0;
        r[2].ud[0] = sd(r[16].ud[0]) < 100 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L218cfc;
    L218cf0:
        r[18].ud[0] = 0x3e7;
        goto L218d80;
    L218cfc:
        if (call.callGuest(8, 0x158d80, 0x218d04)) // GetEditAtraData
            return;
    L218d04:
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + 0x3e8);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 2;
        if (r[17].ud[0] == r[2].ud[0])
            goto L218d38;
        goto L218d60;
    L218d38:
        r[5].ud[0] = 1;
        if (r[16].ud[0] != r[5].ud[0])
            goto L218d60;
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x158320, 0x218d50)) // CSaveData::GetGameIntFlag
            return;
    L218d50:
        if (sd(r[2].ud[0]) <= 0)
            goto L218d60;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1c);
        r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
    L218d60:
        r[2].ud[0] = sd(r[16].ud[0]) < 40 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L218d70;
        r[18].ud[0] = sx(r[18].uw[0] + 0x28);
    L218d70:
        r[2].ud[0] = sd(r[16].ud[0]) < 80 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L218d80;
        r[18].ud[0] = sx(r[18].uw[0] + 0x28);
    L218d80:
        r[2] = r[18];
        call.close(0x40, saves);
    }
    DC_RESUMES(0x218cc0, 0x218d04, 0x218d50);

    // int GetAtoraMaxVillage(): the last village with Atlas (VisitMap, QuestDungeon).
    DC_ROUTINE(0x22bc40, "GetAtoraMaxVillage__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22bc74: goto L22bc74;
        case 0x22bc90: goto L22bc90;
        case 0x22bc60: goto L22bc60;
        case 0x22bcc4: goto L22bcc4;
        default: break;
        }
        call.open(0x30, saves);
        r[16].ud[0] = 3;
        r[17].ud[0] = 4;
        goto L22bca8;
    L22bc60:
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5] = r[17];
        r[6] = {};
        if (call.callGuest(8, 0x158800, 0x22bc74)) // CSaveData::VisitMap
            return;
    L22bc74:
        if (r[2].ud[0] != 0)
            goto L22bc98;
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5] = r[17];
        r[6] = {};
        if (call.callGuest(8, 0x158870, 0x22bc90)) // CSaveData::QuestDungeon
            return;
    L22bc90:
        if (r[2].ud[0] == 0)
            goto L22bca4;
    L22bc98:
        r[16].ud[0] = sx(r[17].uw[0] + 0x3);
        goto L22bcb0;
    L22bca4:
        r[17].ud[0] = sx(r[17].uw[0] - 0x1);
    L22bca8:
        if (sd(r[17].ud[0]) >= 0)
        {
            if (call.checkpoint(32, 0x22bc60))
                return;
            goto L22bc60;
        }
    L22bcb0:
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = 5;
        r[6] = {};
        if (call.callGuest(8, 0x158870, 0x22bcc4)) // CSaveData::QuestDungeon
            return;
    L22bcc4:
        if (r[2].ud[0] == 0)
            goto L22bcd0;
        r[16].ud[0] = 8;
    L22bcd0:
        r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L22bce8;
        r[1].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L22bcec;
    L22bce8:
        r[16].ud[0] = 8;
    L22bcec:
        r[2] = r[16];
        call.close(0x30, saves);
    }
    DC_RESUMES(0x22bc40, 0x22bc74, 0x22bc90, 0x22bc60, 0x22bcc4);

    // int GetMsgLengthCharaName(int): a character's name length (GetCharaName).
    DC_ROUTINE(0x23cde0, "GetMsgLengthCharaName__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x23ce18: goto L23ce18;
        case 0x23ce24: goto L23ce24;
        default: break;
        }
        call.open(0x10, saves);
        r[5] = r[4];
        if (sd(r[5].ud[0]) < 0)
            goto L23ce00;
        r[1].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L23ce0c;
    L23ce00:
        r[2] = {};
        goto L23ce48;
    L23ce0c:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b50, 0x23ce18)) // CSaveData::GetCharaName
            return;
    L23ce18:
        r[4] = {};
        goto L23ce2c;
    L23ce24:
        r[2].ud[0] = sx(r[2].uw[0] + 0x2);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L23ce2c:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        if (r[3].ud[0] == 0)
            goto L23ce44;
        r[3].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x23ce24))
                return;
            goto L23ce24;
        }
    L23ce44:
        r[2] = r[4];
    L23ce48:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x23cde0, 0x23ce18, 0x23ce24);

    // int ClsMes::GetNameLen(int): a character's name length for the messages (GetCharaName).
    DC_ROUTINE(0x14cbd0, "GetNameLen__6ClsMesFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x14cc10: goto L14cc10;
        case 0x14cc1c: goto L14cc1c;
        default: break;
        }
        call.open(0x10, saves);
        if (sd(r[5].ud[0]) >= 0)
            goto L14cbec;
        r[2].ud[0] = sx(0xffffffff);
        goto L14cc50;
    L14cbec:
        r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L14cc04;
        r[2].ud[0] = sx(0xffffffff);
        goto L14cc50;
    L14cc04:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b50, 0x14cc10)) // CSaveData::GetCharaName
            return;
    L14cc10:
        r[4] = {};
        goto L14cc40;
    L14cc1c:
        r[3].ud[0] = sx(r[4].uw[0] << 1);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = half(call, r[3].uw[0]);
        if (r[3].ud[0] != 0)
            goto L14cc3c;
        r[2] = r[4];
        goto L14cc50;
    L14cc3c:
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L14cc40:
        r[3].ud[0] = sd(r[4].ud[0]) < 11 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14cc1c))
                return;
            goto L14cc1c;
        }
        r[2].ud[0] = sx(0xffffffff);
    L14cc50:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x14cbd0, 0x14cc10, 0x14cc1c);

    // void EdClearItemOverFlag(): the dungeon status's item-over flag cleared.
    DC_ROUTINE(0x173240, "EdClearItemOverFlag__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x173254: goto L173254;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x173254)) // CSaveData::GetDngStatus
            return;
    L173254:
        word(call, r[2].uw[0] + 0x431c) = 0;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x173240, 0x173254);

    // int EdCheckItem(int): an item's index in the dungeon status (SearchItemIndexNo), -1 if none.
    DC_ROUTINE(0x173270, "EdCheckItem__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x173290: goto L173290;
        case 0x1732a0: goto L1732a0;
        case 0x1732b8: goto L1732b8;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x173290)) // CSaveData::GetDngStatus
            return;
    L173290:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x172b90, 0x1732a0)) // ConvertItemNo
            return;
    L1732a0:
        if (sd(r[2].ud[0]) < 0)
            goto L1732c0;
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x1bd940, 0x1732b8)) // CDngStatusData::SearchItemIndexNo
            return;
    L1732b8:
        goto L1732c4;
    L1732c0:
        r[2].ud[0] = sx(0xffffffff);
    L1732c4:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x173270, 0x173290, 0x1732a0, 0x1732b8);

    // int EdCheckGetItem(int): whether an item can be got (CheckItemGet).
    DC_ROUTINE(0x1732e0, "EdCheckGetItem__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x173300: goto L173300;
        case 0x173310: goto L173310;
        case 0x173328: goto L173328;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x173300)) // CSaveData::GetDngStatus
            return;
    L173300:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x172b90, 0x173310)) // ConvertItemNo
            return;
    L173310:
        if (sd(r[2].ud[0]) < 0)
            goto L173330;
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x1bdd40, 0x173328)) // CDngStatusData::CheckItemGet
            return;
    L173328:
        goto L173334;
    L173330:
        r[2] = {};
    L173334:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1732e0, 0x173300, 0x173310, 0x173328);

    // void EdGetItem(int, int, int): an item got (CDngStatusData::GetItem).
    DC_ROUTINE(0x1730a0, "EdGetItem__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1730e0: goto L1730e0;
        case 0x1730f0: goto L1730f0;
        case 0x173124: goto L173124;
        case 0x173140: goto L173140;
        case 0x173108: goto L173108;
        default: break;
        }
        call.open(0x60, saves);
        r[17] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        if (sd(r[20].ud[0]) >= 0)
            goto L1730d4;
        r[20].ud[0] = 1;
    L1730d4:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x1730e0)) // CSaveData::GetDngStatus
            return;
    L1730e0:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x172b90, 0x1730f0)) // ConvertItemNo
            return;
    L1730f0:
        r[17] = r[2];
        if (sd(r[17].ud[0]) < 0)
            goto L173150;
        r[18] = {};
        goto L173144;
    L173108:
        if (sd(r[19].ud[0]) <= 0)
            goto L17312c;
        r[4] = r[16];
        r[5] = r[17];
        r[6] = r[19];
        if (call.callGuest(8, 0x1be060, 0x173124)) // CDngStatusData::GetItem
            return;
    L173124:
        goto L173140;
    L17312c:
        r[4] = r[16];
        r[5] = r[17];
        r[6] = {};
        if (call.callGuest(8, 0x1be060, 0x173140)) // CDngStatusData::GetItem
            return;
    L173140:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L173144:
        r[3].ud[0] = sd(r[18].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x173108))
                return;
            goto L173108;
        }
    L173150:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1730a0, 0x1730e0, 0x1730f0, 0x173124, 0x173140, 0x173108);

    // void EdAddMaxItem(int): the dungeon status's item capacity raised.
    DC_ROUTINE(0x173180, "EdAddMaxItem__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x17319c: goto L17319c;
        case 0x1731cc: goto L1731cc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x17319c)) // CSaveData::GetDngStatus
            return;
    L17319c:
        r[5].ud[0] = sx(r[2].uw[0] + 0x4360);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4360)));
        r[2].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
        if (sd(r[2].ud[0]) >= 0)
            goto L1731b4;
        r[2] = {};
    L1731b4:
        r[1].ud[0] = sd(r[2].ud[0]) < 101 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1731c4;
        r[2].ud[0] = 0x64;
    L1731c4:
        goto L1731e0;
    L1731cc:
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[6].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        half(call, r[3].uw[0] + 0xe) = static_cast<uint16_t>(r[4].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1731e0:
        r[3].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1731cc))
                return;
            goto L1731cc;
        }
        byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        call.close(0x20, saves);
    }
    DC_RESUMES(0x173180, 0x17319c, 0x1731cc);

    // int PlayerAllItemCheck(int): an item's count over the bag and the stock (SearchItemIndexNo, SearchItem).
    DC_ROUTINE(0x225530, "PlayerAllItemCheck__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x225558: goto L225558;
        case 0x225568: goto L225568;
        case 0x225580: goto L225580;
        case 0x22559c: goto L22559c;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x225558)) // CSaveData::GetDngStatus
            return;
    L225558:
        r[16] = r[2];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581f0, 0x225568)) // CSaveData::GetStockItem
            return;
    L225568:
        r[17] = r[2];
        r[18] = {};
        r[4] = r[16];
        r[5] = r[19];
        if (call.callGuest(8, 0x1bd940, 0x225580)) // CDngStatusData::SearchItemIndexNo
            return;
    L225580:
        if (sd(r[2].ud[0]) < 0)
            goto L22558c;
        r[18].ud[0] = 1;
    L22558c:
        r[4] = r[17];
        r[5] = r[19];
        if (call.callGuest(8, 0x23f890, 0x22559c)) // CStockItem::SearchItem
            return;
    L22559c:
        if (r[2].ud[0] == 0)
            goto L2255a8;
        r[18].ud[0] = 1;
    L2255a8:
        r[2] = r[18];
        call.close(0x50, saves);
    }
    DC_RESUMES(0x225530, 0x225558, 0x225568, 0x225580, 0x22559c);

    // void EquipDefaultWeapon(int): a character's default weapon equipped (GetDefaultWeaponNo).
    DC_ROUTINE(0x20bfb0, "EquipDefaultWeapon__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20bfd4: goto L20bfd4;
        case 0x20bff4: goto L20bff4;
        case 0x20c000: goto L20c000;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x20bfd4)) // CSaveData::GetDngStatus
            return;
    L20bfd4:
        r[16] = r[2];
        r[3].ud[0] = 0xaa8;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] + 0x450c);
        r[4] = r[18];
        if (call.callGuest(8, 0x1f3da0, 0x20bff4)) // GetDefaultWeaponNo
            return;
    L20bff4:
        r[5] = {};
        goto L20c03c;
    L20c000:
        r[3].ud[0] = sx(r[5].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
        if (r[2].ud[0] == r[4].ud[0])
            goto L20c028;
        r[3].ud[0] = sx(r[2].uw[0] + 0x1);
        if (r[3].ud[0] != r[4].ud[0])
            goto L20c038;
    L20c028:
        r[3].ud[0] = sx(r[18].uw[0] + r[16].uw[0]);
        byte(call, r[3].uw[0] + 0x4340) = static_cast<uint8_t>(r[5].uw[0]);
        goto L20c048;
    L20c038:
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L20c03c:
        r[3].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x20c000))
                return;
            goto L20c000;
        }
    L20c048:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x20bfb0, 0x20bfd4, 0x20bff4, 0x20c000);

    // void SetWeaponAttachStatus(WEAPON_HAVE *): a weapon's values with its attachments (WeaponAllValueSet).
    DC_ROUTINE(0x225aa0, "SetWeaponAttachStatus__FP11WEAPON_HAVE", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x225ac4: goto L225ac4;
        case 0x225adc: goto L225adc;
        case 0x225b28: goto L225b28;
        case 0x225b40: goto L225b40;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (r[16].ud[0] == 0)
            goto L225b40;
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x225ac4)) // CSaveData::GetDngStatus
            return;
    L225ac4:
        if (r[2].ud[0] != 0)
            goto L225ae4;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29ee50;
        if (call.callGuest(8, 0x104698, 0x225adc)) // printf
            return;
    L225adc:
        goto L225b40;
    L225ae4:
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4)));
        r[3].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x4340)));
        r[3].ud[0] = 0xaa8;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + 0x450c);
        r[2].ud[0] = sx(r[4].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        if (r[4].ud[0] != 0)
            goto L225b30;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29ee70;
        if (call.callGuest(8, 0x104698, 0x225b28)) // printf
            return;
    L225b28:
        goto L225b40;
    L225b30:
        r[5] = r[16];
        r[6] = {};
        if (call.callGuest(8, 0x225b60, 0x225b40)) // WeaponAllValueSet
            return;
    L225b40:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x225aa0, 0x225ac4, 0x225adc, 0x225b28, 0x225b40);

    // void EdDeleteE05RoboParts(): the E05 robot parts taken from the edit parts info.
    DC_ROUTINE(0x17ecf0, "EdDeleteE05RoboParts__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x17ed1c: goto L17ed1c;
        case 0x17ed08: goto L17ed08;
        case 0x17ed50: goto L17ed50;
        case 0x17ed64: goto L17ed64;
        case 0x17ed94: goto L17ed94;
        case 0x17eda4: goto L17eda4;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = {};
        goto L17ed34;
    L17ed08:
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = 4;
        r[6] = r[16];
        if (call.callGuest(8, 0x157ff0, 0x17ed1c)) // CSaveData::GetEditPartsInfo
            return;
    L17ed1c:
        if (r[2].ud[0] == 0)
            goto L17ed30;
        half(call, r[2].uw[0] + 0x4) = static_cast<uint16_t>(0);
        half(call, r[2].uw[0] + 0x6) = static_cast<uint16_t>(0);
        half(call, r[2].uw[0] + 0x8) = static_cast<uint16_t>(0);
    L17ed30:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L17ed34:
        r[2].ud[0] = sd(r[16].ud[0]) < 14 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x17ed08))
                return;
            goto L17ed08;
        }
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x1581a0, 0x17ed50)) // CSaveData::GetElemData
            return;
    L17ed50:
        if (r[2].ud[0] == 0)
            goto L17ed80;
        r[4] = {};
        goto L17ed74;
    L17ed64:
        r[3].ud[0] = sx(0xffffffff);
        half(call, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x2);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L17ed74:
        r[3].ud[0] = sd(r[4].ud[0]) < 128 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x17ed64))
                return;
            goto L17ed64;
        }
    L17ed80:
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = 4;
        r[6].ud[0] = sx(call.sp() + 0x2c);
        if (call.callGuest(8, 0x158060, 0x17ed94)) // CSaveData::GetParts
            return;
    L17ed94:
        r[4] = r[2];
        r[5] = {};
        goto L17edb4;
    L17eda4:
        r[3].ud[0] = sx(0xffffffff);
        half(call, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
    L17edb4:
        r[3].ud[0] = sx(word(call, call.sp() + 0x2c));
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x17eda4))
                return;
            goto L17eda4;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x17ecf0, 0x17ed1c, 0x17ed08, 0x17ed50, 0x17ed64, 0x17ed94, 0x17eda4);

    // void EdSetMapFlag(int, int): a map flag set (SetMapFlag, with the map number).
    DC_ROUTINE(0x178090, "EdSetMapFlag__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1780c4: goto L1780c4;
        default: break;
        }
        call.open(0x10, saves);
        r[6] = r[4];
        r[7] = r[5];
        if (sd(r[6].ud[0]) > 0)
            goto L1780b4;
        r[2] = {};
        goto L1780c4;
    L1780b4:
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = sx(world().mapNo);
        if (call.callGuest(8, 0x158440, 0x1780c4)) // CSaveData::SetMapFlag
            return;
    L1780c4:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x178090, 0x1780c4);

    // void EditLoad(): the town editor's ground and parts loaded from the save data, the time from it.
    DC_ROUTINE(0x177c80, "EditLoad__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x177cb4: goto L177cb4;
        case 0x177cc8: goto L177cc8;
        case 0x177cd0: goto L177cd0;
        case 0x177cdc: goto L177cdc;
        case 0x177ce8: goto L177ce8;
        case 0x177d00: goto L177d00;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(world().mapNo);
        r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L177cc8;
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d19bf0;
        r[5].ud[0] = sx(world().edNowMap);
        r[6].ud[0] = sx(world().saveDataPtr);
        r[7] = {};
        if (call.callGuest(8, 0x19a3f0, 0x177cb4)) // CEditPartsInfo::Load
            return;
    L177cb4:
        r[4].ud[0] = sx(world().editGround);
        r[5].ud[0] = sx(world().edNowMap);
        r[6].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1a4e10, 0x177cc8)) // CEditGround::Load
            return;
    L177cc8:
        if (call.callGuest(8, 0x17ddb0, 0x177cd0)) // EditPartsObjectOnOff
            return;
    L177cd0:
        r[4].ud[0] = sx(world().editGround);
        if (call.callGuest(8, 0x1a2c10, 0x177cdc)) // CEditGround::MakePartsBox
            return;
    L177cdc:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157bd0, 0x177ce8)) // CSaveData::GetNowTime
            return;
    L177ce8:
        r[2].ud[0] = 0x42c80000;
        f[1] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x177d00)) // fptosi
            return;
    L177d00:
        r[3].ud[0] = 0x4b0;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[3].ud[0] = call.ctx->hi;
        f[0] = r[3].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7f34);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        gpWord(call, -0x6efc) = f[0];
        call.close(0x10, saves);
    }
    DC_RESUMES(0x177c80, 0x177cb4, 0x177cc8, 0x177cd0, 0x177cdc, 0x177ce8, 0x177d00);

    // void EditSave(): the town editor's ground and parts saved to the save data, the time to it.
    DC_ROUTINE(0x177bf0, "EditSave__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x177c24: goto L177c24;
        case 0x177c3c: goto L177c3c;
        case 0x177c64: goto L177c64;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(world().mapNo);
        r[1].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L177c3c;
        if (sd(r[3].ud[0]) < 0)
            goto L177c3c;
        r[4].ud[0] = sx(world().editGround);
        r[5].ud[0] = sx(world().edNowMap);
        r[6].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1a4c90, 0x177c24)) // CEditGround::Save
            return;
    L177c24:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d19bf0;
        r[5].ud[0] = sx(world().edNowMap);
        r[6].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x19a2c0, 0x177c3c)) // CEditPartsInfo::Save
            return;
    L177c3c:
        r[3].ud[0] = sx(gpWord(call, -0x6fa0));
        if (r[3].ud[0] == 0)
            goto L177c64;
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x40));
        if (r[3].ud[0] != 0)
            goto L177c64;
        r[4].ud[0] = sx(world().saveDataPtr);
        f[12] = gpWord(call, -0x6efc);
        if (call.callGuest(8, 0x157bc0, 0x177c64)) // CSaveData::SetNowTime
            return;
    L177c64:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x177bf0, 0x177c24, 0x177c3c, 0x177c64);

    // void ExitItemSelect(): the item select left (its menu cursor kept).
    DC_ROUTINE(0x202420, "ExitItemSelect__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x202468: goto L202468;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3b24) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da51ec) = 0;
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3b18) = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da5368) = 0;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da5324) = r[2].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b40, 0x202468)) // CSaveData::GetMenuCursor
            return;
    L202468:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        if (r[3].ud[0] != 0)
            goto L202498;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ec1c));
        half(call, r[2].uw[0] + 0x2) = static_cast<uint16_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d9ebf0)));
        half(call, r[2].uw[0] + 0x16) = static_cast<uint16_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1d9ec14));
        half(call, r[2].uw[0] + 0x2a) = static_cast<uint16_t>(r[3].uw[0]);
    L202498:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x202420, 0x202468);

    // void ExitAtoraSelect(): the Atla select left (its menu cursor kept, the message back).
    DC_ROUTINE(0x21a890, "ExitAtoraSelect__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21a8a8: goto L21a8a8;
        case 0x21a91c: goto L21a91c;
        case 0x21a93c: goto L21a93c;
        default: break;
        }
        call.open(0x20, saves);
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b40, 0x21a8a8)) // CSaveData::GetMenuCursor
            return;
    L21a8a8:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        if (r[3].ud[0] != 0)
            goto L21a904;
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(word(call, 0x1da80d0));
        half(call, r[2].uw[0] + 0x1c) = static_cast<uint16_t>(r[3].uw[0]);
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(word(call, 0x1da80d0));
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L21a8f4;
        if (r[4].ud[0] == 0)
            goto L21a8e4;
        goto L21a900;
    L21a8e4:
        r[1].ud[0] = 0x1db0000;
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1da80de)));
        goto L21a900;
    L21a8f4:
        r[1].ud[0] = 0x1db0000;
        r[16].ud[0] = sx(word(call, 0x1da80f0));
    L21a900:
        half(call, r[2].uw[0] + 0x8) = static_cast<uint16_t>(r[16].uw[0]);
    L21a904:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da2350;
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = sx(word(call, 0x1da8274));
        if (call.callGuest(8, 0x14da00, 0x21a91c)) // ClsMes::SetBuff
            return;
    L21a91c:
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3b64) = r[2].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x14da60, 0x21a93c)) // ClsMes::Preset
            return;
    L21a93c:
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da69ac) = 0;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x21a890, 0x21a8a8, 0x21a91c, 0x21a93c);

    // void ExitItemShop2(): the second shop left: the goods back, a game flag by an item.
    DC_ROUTINE(0x1eb980, "ExitItemShop2__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1eb990: goto L1eb990;
        case 0x1eb998: goto L1eb998;
        case 0x1eb9c4: goto L1eb9c4;
        case 0x1eb9d8: goto L1eb9d8;
        case 0x1eb9f0: goto L1eb9f0;
        case 0x1eba0c: goto L1eba0c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1ecf90, 0x1eb990)) // ShopCancelGoodReturn2
            return;
    L1eb990:
        if (call.callGuest(8, 0x1e7ba0, 0x1eb998)) // ShopMenuExit
            return;
    L1eb998:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (r[4].ud[0] == 0)
            goto L1eba0c;
        r[1].ud[0] = 0x1d90000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d900d0)));
        r[3].ud[0] = 1;
        if (r[5].ud[0] != r[3].ud[0])
            goto L1eba0c;
        r[5].ud[0] = 0xc8;
        if (call.callGuest(8, 0x158200, 0x1eb9c4)) // CSaveData::GetGameFlag
            return;
    L1eb9c4:
        if (r[2].ud[0] != 0)
            goto L1eba0c;
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x1eb9d8)) // CSaveData::GetDngStatus
            return;
    L1eb9d8:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
            goto L1eba0c;
        r[5].ud[0] = 5;
        if (call.callGuest(8, 0x1bd940, 0x1eb9f0)) // CDngStatusData::SearchItemIndexNo
            return;
    L1eb9f0:
        if (sd(r[2].ud[0]) < 0)
            goto L1eba0c;
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = 0xc8;
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x158280, 0x1eba0c)) // CSaveData::SetGameFlag
            return;
    L1eba0c:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1eb980, 0x1eb990, 0x1eb998, 0x1eb9c4, 0x1eb9d8, 0x1eb9f0, 0x1eba0c);

    // int SaveMenuKeySaveDecide(): the save menu's decision (the card's function, the config).
    DC_ROUTINE(0x2218a0, "SaveMenuKeySaveDecide__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2218c0: goto L2218c0;
        case 0x2218dc: goto L2218dc;
        case 0x2218f8: goto L2218f8;
        case 0x221914: goto L221914;
        case 0x221934: goto L221934;
        case 0x221954: goto L221954;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x2218c0)) // CGamePad::Down
            return;
    L2218c0:
        if (r[2].ud[0] == 0)
            goto L221920;
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        r[5] = {};
        if (call.callGuest(8, 0x213b90, 0x2218dc)) // CMemoryCardAccess::SetFuncNo
            return;
    L2218dc:
        r[1].ud[0] = 0x1db0000;
        r[16].ud[0] = sx(word(call, 0x1da8adc));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8284) = r[16].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x2218f8)) // CSaveData::GetConfigData
            return;
    L2218f8:
        word(call, r[2].uw[0] + 0x44) = r[16].uw[0];
        r[2].ud[0] = 0xa;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8ad4) = r[2].uw[0];
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x22cef0, 0x221914)) // ComMenuSePlay
            return;
    L221914:
        r[2].ud[0] = 1;
        goto L22196c;
    L221920:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x221934)) // CGamePad::Down
            return;
    L221934:
        if (r[2].ud[0] == 0)
            goto L221968;
        r[2].ud[0] = 7;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8ad4) = r[2].uw[0];
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x221954)) // ComMenuSePlay
            return;
    L221954:
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8af8) = 0;
        r[2].ud[0] = 1;
        goto L22196c;
    L221968:
        r[2].ud[0] = 1;
    L22196c:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x2218a0, 0x2218c0, 0x2218dc, 0x2218f8, 0x221914, 0x221934, 0x221954);

    // void NameDefaultSet(int): a character's default name set (by the language).
    DC_ROUTINE(0x23c770, "NameDefaultSet__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23c78c: goto L23c78c;
        case 0x23c7a0: goto L23c7a0;
        case 0x23c7dc: goto L23c7dc;
        case 0x23c7e8: goto L23c7e8;
        case 0x23c84c: goto L23c84c;
        default: break;
        }
        call.open(0x3d0, saves);
        r[17] = r[4];
        if (call.callGuest(8, 0x22ba00, 0x23c78c)) // GetMenuLangFlag
            return;
    L23c78c:
        r[16] = r[2];
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x295b50;
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[3].ud[0] = 0x39;
    L23c7a0:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x23c7a0))
                return;
            goto L23c7a0;
        }
        r[3].ud[0] = dword(call, r[5].uw[0]);
        f[2] = word(call, r[5].uw[0] + 0x8);
        dword(call, r[4].uw[0]) = r[3].ud[0];
        word(call, r[4].uw[0] + 0x8) = f[2];
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5] = r[17];
        if (call.callGuest(8, 0x157b50, 0x23c7dc)) // CSaveData::GetCharaName
            return;
    L23c7dc:
        r[5] = {};
        goto L23c7f4;
    L23c7e8:
        r[3].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        half(call, r[3].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L23c7f4:
        r[3].ud[0] = sx(r[16].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + call.sp());
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[6].ud[0] = sx(r[5].uw[0] << 1);
        r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x30)));
        if (r[4].ud[0] == 0)
            goto L23c83c;
        r[3].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x23c7e8))
                return;
            goto L23c7e8;
        }
    L23c83c:
        r[1].ud[0] = 0x1db0000;
        half(call, 0x1dabc44) = static_cast<uint16_t>(r[5].uw[0]);
        goto L23c85c;
    L23c84c:
        r[3].ud[0] = sx(r[5].uw[0] << 1);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        half(call, r[3].uw[0]) = static_cast<uint16_t>(0);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L23c85c:
        r[3].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x23c84c))
                return;
            goto L23c84c;
        }
        call.close(0x3d0, saves);
    }
    DC_RESUMES(0x23c770, 0x23c78c, 0x23c7a0, 0x23c7dc, 0x23c7e8, 0x23c84c);

    // int SetAndGetNameRegistTbl(int): a character's name in the name entry's table (NameRegistCodeJtoE).
    DC_ROUTINE(0x14e580, "SetAndGetNameRegistTbl__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x14e5d4: goto L14e5d4;
        case 0x14e624: goto L14e624;
        case 0x14e688: goto L14e688;
        case 0x14e634: goto L14e634;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        if (sd(r[19].ud[0]) >= 0)
            goto L14e5b0;
        r[2] = {};
        goto L14e6e0;
    L14e5b0:
        r[2].ud[0] = sd(r[19].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L14e5c8;
        r[2] = {};
        goto L14e6e0;
    L14e5c8:
        r[5] = {};
        goto L14e608;
    L14e5d4:
        r[4].ud[0] = sx(0xffffff00);
        r[2].ud[0] = sx(r[19].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = 0x1d00000;
        r[2].ud[0] = 0x1cf8f40;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        half(call, r[2].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L14e608:
        r[2].ud[0] = sd(r[5].ud[0]) < 11 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14e5d4))
                return;
            goto L14e5d4;
        }
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5] = r[19];
        if (call.callGuest(8, 0x157b50, 0x14e624)) // CSaveData::GetCharaName
            return;
    L14e624:
        r[16] = r[2];
        r[17] = {};
        goto L14e6b4;
    L14e634:
        r[18].ud[0] = sx(r[17].uw[0] << 1);
        r[2].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
        r[2].ud[0] = half(call, r[2].uw[0]);
        if (r[2].ud[0] != 0)
            goto L14e67c;
        r[4].ud[0] = sx(0xffffff00);
        r[2].ud[0] = sx(r[19].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = 0x1d00000;
        r[2].ud[0] = 0x1cf8f40;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        half(call, r[2].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
        goto L14e6b0;
    L14e67c:
        r[4].ud[0] = sx(r[2].uw[0] - 0x1);
        if (call.callGuest(8, 0x14ca60, 0x14e688)) // NameRegistCodeJtoE
            return;
    L14e688:
        r[3].ud[0] = sx(r[19].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = 0x1d00000;
        r[3].ud[0] = 0x1cf8f40;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
        half(call, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
    L14e6b0:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L14e6b4:
        r[2].ud[0] = sd(r[17].ud[0]) < 11 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14e634))
                return;
            goto L14e634;
        }
        r[2].ud[0] = sx(r[19].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = 0x1d00000;
        r[2].ud[0] = 0x1cf8f40;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
    L14e6e0:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x14e580, 0x14e5d4, 0x14e624, 0x14e688, 0x14e634);

    // int ClsMes::GetNameWidth(int): a character's name's width for the messages.
    DC_ROUTINE(0x14cc60, "GetNameWidth__6ClsMesFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x14ccb4: goto L14ccb4;
        case 0x14ccf8: goto L14ccf8;
        case 0x14cd20: goto L14cd20;
        case 0x14ccc8: goto L14ccc8;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        if (sd(r[5].ud[0]) >= 0)
            goto L14cc90;
        r[2].ud[0] = sx(0xffffffff);
        goto L14cd58;
    L14cc90:
        r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L14cca8;
        r[2].ud[0] = sx(0xffffffff);
        goto L14cd58;
    L14cca8:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b50, 0x14ccb4)) // CSaveData::GetCharaName
            return;
    L14ccb4:
        r[16] = r[2];
        r[17] = {};
        r[18] = {};
        goto L14cd48;
    L14ccc8:
        r[2].ud[0] = sx(r[18].uw[0] << 1);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = half(call, r[2].uw[0]);
        if (r[2].ud[0] != 0)
            goto L14ccec;
        r[2].ud[0] = r[17].ud[0] << 48;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 48);
        goto L14cd58;
    L14ccec:
        r[4].ud[0] = sx(r[2].uw[0] - 0x1);
        if (call.callGuest(8, 0x14ca60, 0x14ccf8)) // NameRegistCodeJtoE
            return;
    L14ccf8:
        r[3].ud[0] = sd(r[2].ud[0]) < -768 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L14cd34;
        r[1].ud[0] = sd(r[2].ud[0]) < -610 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L14cd34;
        r[4] = r[19];
        r[5] = r[2];
        if (call.callGuest(8, 0x14cb30, 0x14cd20)) // ClsMes::GetGaijiW
            return;
    L14cd20:
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[17].ud[0] = r[2].ud[0] << 48;
        r[17].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0]) >> 48);
        goto L14cd44;
    L14cd34:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x8)));
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[17].ud[0] = r[2].ud[0] << 48;
        r[17].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0]) >> 48);
    L14cd44:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L14cd48:
        r[2].ud[0] = sd(r[18].ud[0]) < 11 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14ccc8))
                return;
            goto L14ccc8;
        }
        r[2].ud[0] = sx(0xffffffff);
    L14cd58:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x14cc60, 0x14ccb4, 0x14ccf8, 0x14cd20, 0x14ccc8);

    // void EdInitMesParam(): the town's message parameters (the config's speed).
    DC_ROUTINE(0x1781d0, "EdInitMesParam__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1781e4: goto L1781e4;
        case 0x1782c8: goto L1782c8;
        case 0x17833c: goto L17833c;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x1781e4)) // CSaveData::GetConfigData
            return;
    L1781e4:
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
        if (r[2].ud[0] == 0)
            goto L1781fc;
        f[1] = gpWord(call, -0x7f60);
        goto L178204;
    L1781fc:
        f[1] = gpWord(call, -0x7f84);
    L178204:
        r[4].ud[0] = 0x15;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1b560) = r[4].uw[0];
        r[3].ud[0] = 4;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1b564) = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1b5f4) = f[1];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1b5f8) = f[1];
        r[2].ud[0] = 0x1a;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1cc9c) = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1cc10) = 0;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1cc14) = 0;
        r[5].ud[0] = 1;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1cc1c) = r[5].uw[0];
        f[0] = gpWord(call, -0x7f80);
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1b5dc) = f[0];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1cc14) = r[5].uw[0];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1e4e0) = r[4].uw[0];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1e4e4) = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1e574) = f[1];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1e578) = f[1];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1fc1c) = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1fb90) = 0;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1fb94) = 0;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1fb9c) = r[5].uw[0];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1e55c) = f[0];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1fb94) = r[5].uw[0];
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d22c10;
        if (call.callGuest(8, 0x14da60, 0x1782c8)) // ClsMes::Preset
            return;
    L1782c8:
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d22c44) = 0;
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d22ca8) = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d22cb4) = 0;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d22cb8) = 0;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d242d4) = 0;
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d22c9c) = r[2].uw[0];
        r[2].ud[0] = 0x1a;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d22c20) = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d22c24) = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d242dc) = 0;
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d242d0) = r[2].uw[0];
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d21450;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x14da60, 0x17833c)) // ClsMes::Preset
            return;
    L17833c:
        r[3].ud[0] = 0x1a;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d22b9c) = r[3].uw[0];
        r[3].ud[0] = 4;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d21464) = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d21484) = 0;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d214e8) = 0;
        r[3].ud[0] = 3;
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d22b10) = r[3].uw[0];
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1781d0, 0x1781e4, 0x1782c8, 0x17833c);

    // int GetNumHowManyItemsHave(int): how many of an item the party has.
    DC_ROUTINE(0x2101d0, "GetNumHowManyItemsHave__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x2101f4: goto L2101f4;
        case 0x210218: goto L210218;
        case 0x210258: goto L210258;
        case 0x210280: goto L210280;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        if (call.callGuest(8, 0x1d0dd0, 0x2101f4)) // GetCommonItemInfo
            return;
    L2101f4:
        r[19] = r[2];
        if (r[19].ud[0] != 0)
            goto L21020c;
        r[2] = {};
        goto L2102b4;
    L21020c:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x210218)) // CSaveData::GetDngStatus
            return;
    L210218:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
            goto L210230;
        r[2] = {};
        goto L2102b4;
    L210230:
        r[17] = {};
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[19].uw[0])));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L21024c;
        goto L2102b0;
    L21024c:
        r[4] = r[18];
        if (call.callGuest(8, 0x1d0f50, 0x210258)) // GetWeaponData
            return;
    L210258:
        if (r[2].ud[0] == 0)
            goto L2102b0;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0xa)));
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x450c);
        r[3] = {};
        goto L2102a4;
    L210280:
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        if (r[18].ud[0] != r[2].ud[0])
            goto L2102a0;
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L2102a0:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L2102a4:
        r[2].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x210280))
                return;
            goto L210280;
        }
    L2102b0:
        r[2] = r[17];
    L2102b4:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x2101d0, 0x2101f4, 0x210218, 0x210258, 0x210280);

    // int GetNowModeMaxNum(int, int *): the bag's capacity in a mode.
    DC_ROUTINE(0x232290, "GetNowModeMaxNum__FiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2322b4: goto L2322b4;
        case 0x2322f0: goto L2322f0;
        case 0x232330: goto L232330;
        case 0x2323ac: goto L2323ac;
        case 0x232390: goto L232390;
        case 0x232428: goto L232428;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x2322b4)) // CSaveData::GetDngStatus
            return;
    L2322b4:
        r[3] = {};
        r[4].ud[0] = 2;
        if (r[17].ud[0] == r[4].ud[0])
            goto L232414;
        r[4].ud[0] = 1;
        if (r[17].ud[0] == r[4].ud[0])
            goto L232384;
        if (r[17].ud[0] == 0)
            goto L2322e0;
        goto L232470;
    L2322e0:
        r[6].ud[0] = sx(r[2].uw[0] + 0x4360);
        r[4] = {};
        goto L232310;
    L2322f0:
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xe)));
        r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L23230c;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L23230c:
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L232310:
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0])));
        r[2].ud[0] = sx(r[7].uw[0] + 0x3);
        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2322f0))
                return;
            goto L2322f0;
        }
        r[5] = {};
        goto L232354;
    L232330:
        r[2].ud[0] = sx(r[5].uw[0] << 1);
        r[4].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x2)));
        r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L232350;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x8)));
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
    L232350:
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L232354:
        r[2].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x232330))
                return;
            goto L232330;
        }
        if (r[16].ud[0] == 0)
            goto L232470;
        r[1].ud[0] = sd(r[7].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L232470;
        r[2].ud[0] = 1;
        word(call, r[16].uw[0]) = r[2].uw[0];
        goto L232470;
    L232384:
        r[5] = {};
        goto L232400;
    L232390:
        r[4].ud[0] = 0xaa8;
        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[4].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[7].ud[0] = sx(r[4].uw[0] + 0x450c);
        r[6] = {};
        goto L2323f0;
    L2323ac:
        r[4].ud[0] = sx(r[6].uw[0] << 5);
        r[4].ud[0] = sx(r[4].uw[0] - r[6].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] << 3);
        r[4].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0])));
        r[4].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
        if (r[4].ud[0] != 0)
            goto L2323ec;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[4].ud[0] = 0xa;
        if (r[6].ud[0] != r[4].ud[0])
            goto L2323ec;
        if (r[16].ud[0] == 0)
            goto L2323ec;
        r[4].ud[0] = sx(r[5].uw[0] + 0x1);
        word(call, r[16].uw[0]) = r[4].uw[0];
    L2323ec:
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L2323f0:
        r[4].ud[0] = sd(r[6].ud[0]) < 11 ? 1 : 0;
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2323ac))
                return;
            goto L2323ac;
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L232400:
        r[4].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
        if (r[4].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x232390))
                return;
            goto L232390;
        }
        goto L232470;
    L232414:
        r[5].ud[0] = sx(r[2].uw[0] + 0x504);
        r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
        r[4] = {};
        goto L232448;
    L232428:
        r[2].ud[0] = sx(r[4].uw[0] << 5);
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L232444;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L232444:
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L232448:
        r[2].ud[0] = sd(r[4].ud[0]) < 43 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x232428))
                return;
            goto L232428;
        }
        if (r[16].ud[0] == 0)
            goto L232470;
        r[1].ud[0] = sd(r[3].ud[0]) < 41 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L232470;
        r[2].ud[0] = 1;
        word(call, r[16].uw[0]) = r[2].uw[0];
    L232470:
        r[2] = r[3];
        call.close(0x30, saves);
    }
    DC_RESUMES(0x232290, 0x2322b4, 0x2322f0, 0x232330, 0x2323ac, 0x232390, 0x232428);

    // int SetAttachMentValue(int, int, short, ATTACH_LIST *): an attachment's values from its data.
    DC_ROUTINE(0x225f50, "SetAttachMentValue__FiisP11ATTACH_LIST", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x225fa4: goto L225fa4;
        case 0x225fc0: goto L225fc0;
        case 0x226000: goto L226000;
        case 0x226018: goto L226018;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[18] = r[6];
        r[2].ud[0] = sd(r[17].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L225f8c;
        r[2].ud[0] = sd(r[17].ud[0]) < 132 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L225f98;
    L225f8c:
        r[2].ud[0] = sx(0xffffffff);
        goto L226084;
    L225f98:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x225fa4)) // CSaveData::GetDngStatus
            return;
    L225fa4:
        r[3].ud[0] = sx(r[16].uw[0] << 5);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] + 0x504);
        r[16].ud[0] = sx(r[16].uw[0] + 0x7ff8);
        r[4] = r[17];
        if (call.callGuest(8, 0x1d0ef0, 0x225fc0)) // GetAttachData
            return;
    L225fc0:
        r[19] = r[2];
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
        r[2].ud[0] = sd(r[17].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L225fe0;
        r[2].ud[0] = sd(r[17].ud[0]) < 132 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L225fec;
    L225fe0:
        r[2].ud[0] = sx(0xffffffff);
        goto L226084;
    L225fec:
        r[4] = r[16];
        r[5] = {};
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x103568, 0x226000)) // memset
            return;
    L226000:
        half(call, r[16].uw[0]) = static_cast<uint16_t>(r[17].uw[0]);
        r[4] = r[16];
        r[5] = r[19];
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x226018)) // memcpy
            return;
    L226018:
        r[2].ud[0] = r[18].ud[0] << 48;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 48);
        if (sd(r[2].ud[0]) > 0)
            goto L226034;
        r[2].ud[0] = 1;
        r[18].ud[0] = r[2].ud[0] << 48;
        r[18].ud[0] = static_cast<uint64_t>(sd(r[18].ud[0]) >> 48);
    L226034:
        r[2].ud[0] = r[18].ud[0] << 48;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 48);
        r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L226054;
        r[2].ud[0] = 3;
        r[18].ud[0] = r[2].ud[0] << 48;
        r[18].ud[0] = static_cast<uint64_t>(sd(r[18].ud[0]) >> 48);
    L226054:
        r[2].ud[0] = sd(r[17].ud[0]) < 91 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L226080;
        r[1].ud[0] = sd(r[17].ud[0]) < 95 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L226080;
        r[2].ud[0] = sx(r[17].uw[0] << 1);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] - 0xae)));
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        half(call, r[3].uw[0] - 0xae) = static_cast<uint16_t>(r[2].uw[0]);
    L226080:
        r[2] = {};
    L226084:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x225f50, 0x225fa4, 0x225fc0, 0x226000, 0x226018);

    // int GetAtraTipNowHave(int, int): the Atla tips had (the element data, the edit parts info).
    DC_ROUTINE(0x22aa40, "GetAtraTipNowHave__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22aa84: goto L22aa84;
        case 0x22aab0: goto L22aab0;
        case 0x22aabc: goto L22aabc;
        case 0x22ab14: goto L22ab14;
        case 0x22ab28: goto L22ab28;
        case 0x22ab34: goto L22ab34;
        case 0x22ab00: goto L22ab00;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[16] = {};
        r[1].ud[0] = sd(r[20].ud[0]) < 40 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L22aaa4;
        r[4].ud[0] = sx(world().saveDataPtr);
        r[6] = r[20];
        if (call.callGuest(8, 0x157ff0, 0x22aa84)) // CSaveData::GetEditPartsInfo
            return;
    L22aa84:
        if (r[2].ud[0] == 0)
            goto L22ab94;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4)));
        if (r[2].ud[0] == 0)
            goto L22ab94;
        r[16].ud[0] = 1;
        goto L22ab94;
    L22aaa4:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581a0, 0x22aab0)) // CSaveData::GetElemData
            return;
    L22aab0:
        r[5] = {};
        goto L22aae0;
    L22aabc:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[3].ud[0] = sx(r[20].uw[0] - 0x28);
        if (r[4].ud[0] != r[3].ud[0])
            goto L22aad8;
        r[16].ud[0] = 1;
        goto L22aaec;
    L22aad8:
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] + 0x2);
    L22aae0:
        r[3].ud[0] = sd(r[5].ud[0]) < 128 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x22aabc))
                return;
            goto L22aabc;
        }
    L22aaec:
        if (r[16].ud[0] != 0)
            goto L22ab94;
        r[17] = {};
        goto L22ab88;
    L22ab00:
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5] = r[19];
        r[6] = r[17];
        if (call.callGuest(8, 0x157ff0, 0x22ab14)) // CSaveData::GetEditPartsInfo
            return;
    L22ab14:
        r[18] = r[2];
        r[4] = r[19];
        r[5] = r[17];
        if (call.callGuest(8, 0x158e00, 0x22ab28)) // GetEditAtraPartsData
            return;
    L22ab28:
        r[4] = {};
        goto L22ab78;
    L22ab34:
        r[3].ud[0] = sx(r[4].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x14));
        if (sd(r[5].ud[0]) < 0)
            goto L22ab74;
        r[3].ud[0] = sx(r[20].uw[0] - 0x28);
        if (r[5].ud[0] != r[3].ud[0])
            goto L22ab74;
        r[3].ud[0] = sx(r[4].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xa)));
        if (r[3].ud[0] == 0)
            goto L22ab74;
        r[16].ud[0] = 1;
    L22ab74:
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L22ab78:
        r[3].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x22ab34))
                return;
            goto L22ab34;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L22ab88:
        r[2].ud[0] = sd(r[17].ud[0]) < 24 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x22ab00))
                return;
            goto L22ab00;
        }
    L22ab94:
        r[2] = r[16];
        call.close(0x60, saves);
    }
    DC_RESUMES(0x22aa40, 0x22aa84, 0x22aab0, 0x22aabc, 0x22ab14, 0x22ab28, 0x22ab34, 0x22ab00);

    // int AtoraMsgNoGet(int, int, int): an Atla's message number (its chip and parts data, an int flag).
    DC_ROUTINE(0x218da0, "AtoraMsgNoGet__Fiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x218dd0: goto L218dd0;
        case 0x218df8: goto L218df8;
        case 0x218e7c: goto L218e7c;
        case 0x218eb8: goto L218eb8;
        case 0x218ed0: goto L218ed0;
        case 0x218f60: goto L218f60;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[19] = r[6];
        r[4] = r[5];
        if (call.callGuest(8, 0x218470, 0x218dd0)) // SearchAtoraInfo
            return;
    L218dd0:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
            goto L218de8;
        r[2].ud[0] = sx(0xffffffff);
        goto L218f70;
    L218de8:
        r[4] = r[20];
        r[5].ud[0] = sx(word(call, r[16].uw[0]));
        if (call.callGuest(8, 0x158e00, 0x218df8)) // GetEditAtraPartsData
            return;
    L218df8:
        if (r[2].ud[0] != 0)
            goto L218e0c;
        r[2].ud[0] = sx(0xffffffff);
        goto L218f70;
    L218e0c:
        if (r[19].ud[0] == 0)
            goto L218e1c;
        goto L218e94;
    L218e1c:
        r[6].ud[0] = sx(word(call, r[16].uw[0]));
        if (sd(r[6].ud[0]) >= 0)
            goto L218e34;
        r[17].ud[0] = sx(0xfffffc18);
        goto L218f6c;
    L218e34:
        r[3].ud[0] = sx(r[20].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 2;
        if (r[20].ud[0] == r[2].ud[0])
            goto L218e64;
        goto L218f6c;
    L218e64:
        r[5].ud[0] = 1;
        if (r[6].ud[0] != r[5].ud[0])
            goto L218f6c;
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x158320, 0x218e7c)) // CSaveData::GetGameIntFlag
            return;
    L218e7c:
        if (sd(r[2].ud[0]) <= 0)
            goto L218f6c;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1c);
        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        goto L218f6c;
    L218e94:
        r[3].ud[0] = sx(r[19].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] - r[19].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] - 0x8);
        r[4] = r[20];
        r[5].ud[0] = sx(word(call, r[2].uw[0] - 0x8));
        if (call.callGuest(8, 0x158e80, 0x218eb8)) // GetEditAtraChipData
            return;
    L218eb8:
        r[17] = r[2];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1da80dc)));
        r[5].ud[0] = sx(word(call, r[16].uw[0]));
        if (call.callGuest(8, 0x158e00, 0x218ed0)) // GetEditAtraPartsData
            return;
    L218ed0:
        r[4].ud[0] = sx(r[19].uw[0] - 0x1);
        r[3].ud[0] = sx(r[4].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x14);
        r[2].ud[0] = sx(r[20].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + 0x28);
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[2].ud[0] = sd(r[2].ud[0]) < 40 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L218f1c;
        r[17].ud[0] = sx(r[17].uw[0] + 0x28);
    L218f1c:
        r[3].ud[0] = sx(r[19].uw[0] << 5);
        r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
        if (r[2].ud[0] != 0)
            goto L218f34;
        r[17].ud[0] = sx(r[17].uw[0] + 0x3c);
    L218f34:
        r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
        if (sd(r[2].ud[0]) < 0)
            goto L218f58;
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2c));
        if (r[2].ud[0] == 0)
            goto L218f68;
    L218f58:
        if (call.callGuest(8, 0x2188e0, 0x218f60)) // AtraTipCanDisplay
            return;
    L218f60:
        if (r[2].ud[0] != 0)
            goto L218f6c;
    L218f68:
        r[17].ud[0] = sx(0xfffffcec);
    L218f6c:
        r[2] = r[17];
    L218f70:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x218da0, 0x218dd0, 0x218df8, 0x218e7c, 0x218eb8, 0x218ed0, 0x218f60);

    // int CMenuIconAutoGet::IconAutoMove(): the menu icons placed by the bag's items.
    DC_ROUTINE(0x2381d0, "IconAutoMove__16CMenuIconAutoGetFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x238200: goto L238200;
        case 0x238324: goto L238324;
        case 0x238230: goto L238230;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[4];
        r[16] = {};
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x238200)) // CSaveData::GetDngStatus
            return;
    L238200:
        r[17] = r[2];
        r[19].ud[0] = sx(r[17].uw[0] + 0x4360);
        r[2].ud[0] = 0x290000;
        r[4].ud[0] = 0x2959a0;
        r[3].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = dword(call, r[4].uw[0]);
        f[0] = word(call, 0x2959a8);
        dword(call, r[3].uw[0]) = r[2].ud[0];
        word(call, r[3].uw[0] + 0x8) = f[0];
        r[18] = {};
        goto L238328;
    L238230:
        r[2].ud[0] = sx(r[18].uw[0] << 4);
        r[4].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[6].ud[0] = sx(r[4].uw[0] + 0x8);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x8)));
        if (sd(r[2].ud[0]) <= 0)
            goto L238324;
        r[16].ud[0] = 1;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0xa)));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        f[0] = word(call, r[2].uw[0] + 0x60);
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = word(call, r[4].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x40800000;
        f[2] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[4].uw[0]) = f[0];
        r[2].ud[0] = 0x42d20000;
        f[0] = r[2].uw[0];
        f[1] = word(call, r[4].uw[0] + 0x4);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[4].uw[0] + 0x4) = f[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0xa)));
        r[5].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[5].uw[0] + call.sp());
        f[0] = word(call, r[2].uw[0] + 0x60);
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = word(call, r[4].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[2]);
            call.leaveCondition(c);
            if (!c)
                goto L238324;
        }
        r[2].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[7].ud[0] = sx(r[3].uw[0] + 0x2);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x2)));
        if (sd(r[2].ud[0]) > 0)
            goto L238308;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
        half(call, r[7].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        half(call, r[3].uw[0] + 0x8) = static_cast<uint16_t>(r[16].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0xc)));
        r[2].ud[0] = sx(r[5].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x74ec) = r[3].uw[0];
        goto L238314;
    L238308:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x8)));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        half(call, r[3].uw[0] + 0x8) = static_cast<uint16_t>(r[2].uw[0]);
    L238314:
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = 0x10;
        if (call.callGuest(8, 0x103568, 0x238324)) // memset
            return;
    L238324:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L238328:
        r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x238230))
                return;
            goto L238230;
        }
        r[2] = r[16];
        call.close(0x70, saves);
    }
    DC_RESUMES(0x2381d0, 0x238200, 0x238324, 0x238230);

    // void CMenuItemStep::CheckItemVolume(): the items' volumes checked in the menu.
    DC_ROUTINE(0x235720, "CheckItemVolume__13CMenuItemStepFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x235764: goto L235764;
        case 0x235770: goto L235770;
        case 0x2358e0: goto L2358e0;
        case 0x235784: goto L235784;
        case 0x23597c: goto L23597c;
        case 0x235908: goto L235908;
        default: break;
        }
        call.open(0x210, saves);
        r[16] = r[4];
        r[19].ud[0] = sx(word(call, r[4].uw[0] + 0x28));
        if (sd(r[19].ud[0]) <= 0)
            goto L2359e4;
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = {};
        r[6].ud[0] = 0x190;
        if (call.callGuest(8, 0x103568, 0x235764)) // memset
            return;
    L235764:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x235770)) // CSaveData::GetDngStatus
            return;
    L235770:
        r[18].ud[0] = sx(r[2].uw[0] + 0x4360);
        half(call, r[16].uw[0] + 0xe) = static_cast<uint16_t>(0);
        r[17] = {};
        goto L2358ec;
    L235784:
        r[3].ud[0] = sx(r[17].uw[0] << 1);
        r[7].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[6].ud[0] = sx(r[7].uw[0] + 0xe);
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0xe)));
        r[7].ud[0] = 0xf5;
        if (r[8].ud[0] == r[7].ud[0])
            goto L2357b8;
        r[7].ud[0] = 0xf6;
        if (r[8].ud[0] == r[7].ud[0])
            goto L2357b8;
        r[7].ud[0] = 0xf7;
        if (r[8].ud[0] != r[7].ud[0])
            goto L2358e8;
    L2357b8:
        r[7].ud[0] = 0x290000;
        r[7].ud[0] = 0x295830;
        r[8].ud[0] = sx(call.sp() + 0x200);
        lq(call.ram, r[7].uw[0], &r[7]);
        sq(call.ram, r[8].uw[0], &r[7]);
        r[7].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[7].uw[0]);
        if (r[7].ud[0] != 0)
            goto L2357e0;
        call.ctx->pc = 0x2357dc; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L2357e0:
        r[9].ud[0] = call.ctx->lo;
        if (r[9].ud[0] == 0)
            goto L235800;
        r[7].ud[0] = sx(r[17].uw[0] << 2);
        r[8].ud[0] = sx(r[7].uw[0] + call.sp());
        r[7].ud[0] = sx(word(call, r[8].uw[0] + 0x5c));
        r[7].ud[0] = sx(r[7].uw[0] + 0x64);
        word(call, r[8].uw[0] + 0x5c) = r[7].uw[0];
    L235800:
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0])));
        r[7].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[7].uw[0]);
        if (r[7].ud[0] != 0)
            goto L235818;
        call.ctx->pc = 0x235814; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L235818:
        r[7].ud[0] = call.ctx->lo;
        if (r[9].ud[0] == r[7].ud[0])
            goto L235838;
        r[7].ud[0] = sx(r[17].uw[0] << 2);
        r[8].ud[0] = sx(r[7].uw[0] + call.sp());
        r[7].ud[0] = sx(word(call, r[8].uw[0] + 0x84));
        r[7].ud[0] = sx(r[7].uw[0] + 0x64);
        word(call, r[8].uw[0] + 0x84) = r[7].uw[0];
    L235838:
        r[7].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[7].uw[0]);
        r[9].ud[0] = call.ctx->hi;
        if (r[9].ud[0] == 0)
            goto L235868;
        r[7].ud[0] = sx(r[17].uw[0] << 2);
        r[8].ud[0] = sx(r[7].uw[0] + call.sp());
        r[7].ud[0] = sx(word(call, r[8].uw[0] + 0x6c));
        r[7].ud[0] = sx(r[7].uw[0] + 0x64);
        word(call, r[8].uw[0] + 0x6c) = r[7].uw[0];
    L235868:
        r[7].ud[0] = 4;
        if (r[9].ud[0] == r[7].ud[0])
            goto L235888;
        r[7].ud[0] = sx(r[17].uw[0] << 2);
        r[8].ud[0] = sx(r[7].uw[0] + call.sp());
        r[7].ud[0] = sx(word(call, r[8].uw[0] + 0x74));
        r[7].ud[0] = sx(r[7].uw[0] + 0x64);
        word(call, r[8].uw[0] + 0x74) = r[7].uw[0];
    L235888:
        r[7].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[20].ud[0] = sx(r[7].uw[0] + 0xdc);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0xdc)));
        r[3].ud[0] = sx(r[3].uw[0] - r[19].uw[0]);
        half(call, r[7].uw[0] + 0xdc) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0xdc)));
        if (sd(r[3].ud[0]) > 0)
            goto L2358e8;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        half(call, r[6].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
        r[3].ud[0] = sd(r[7].ud[0]) < 248 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L2358d4;
        r[3].ud[0] = sx(0xffffffff);
        half(call, r[6].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        goto L2358e8;
    L2358d4:
        r[4] = r[7];
        if (call.callGuest(8, 0x1d0e80, 0x2358e0)) // GetItemData
            return;
    L2358e0:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xa)));
        half(call, r[20].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
    L2358e8:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L2358ec:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0])));
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x235784))
                return;
            goto L235784;
        }
        r[17] = {};
        goto L2359a8;
    L235908:
        r[20].ud[0] = sx(r[17].uw[0] << 1);
        r[3].ud[0] = sx(r[20].uw[0] + r[18].uw[0]);
        r[21].ud[0] = sx(r[3].uw[0] + 0xe);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xe)));
        r[3].ud[0] = 0xe2;
        if (r[6].ud[0] != r[3].ud[0])
            goto L2359a4;
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[3].ud[0] = sx(r[2].uw[0] + 0x70);
        r[2].ud[0] = sx(word(call, r[3].uw[0]));
        r[1].ud[0] = sd(r[2].ud[0]) < 101 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L235948;
        r[2].ud[0] = 0x64;
        word(call, r[3].uw[0]) = r[2].uw[0];
    L235948:
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42c80000;
        f[2] = r[2].uw[0];
        f[1] = bozo::fsub(call.ctx, f[2], f[0]);
        f[0] = r[19].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        f[12] = bozo::fdiv(call.ctx, f[0], f[2]);
        if (call.callGuest(8, 0x1110b0, 0x23597c)) // fptosi
            return;
    L23597c:
        r[6].ud[0] = sx(r[20].uw[0] + r[18].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0] + 0xdc)));
        r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        half(call, r[6].uw[0] + 0xdc) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0] + 0xdc)));
        if (sd(r[3].ud[0]) > 0)
            goto L2359a4;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[21].uw[0])));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        half(call, r[21].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
    L2359a4:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L2359a8:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0])));
        r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x235908))
                return;
            goto L235908;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0xe)));
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x10)));
        r[3].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L2359dc;
        r[3].ud[0] = 1;
        half(call, r[16].uw[0] + 0xa) = static_cast<uint16_t>(r[3].uw[0]);
    L2359dc:
        word(call, r[16].uw[0] + 0x28) = 0;
        word(call, r[16].uw[0]) = 0;
    L2359e4:
        call.close(0x210, saves);
    }
    DC_RESUMES(0x235720, 0x235764, 0x235770, 0x2358e0, 0x235784, 0x23597c, 0x235908);

    // void CHitValue::Draw(): the damage numbers drawn (if the config shows them).
    DC_ROUTINE(0x1b6560, "Draw__9CHitValueFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1b65a4: goto L1b65a4;
        case 0x1b65d8: goto L1b65d8;
        case 0x1b6604: goto L1b6604;
        case 0x1b6624: goto L1b6624;
        case 0x1b6644: goto L1b6644;
        case 0x1b6694: goto L1b6694;
        case 0x1b66a8: goto L1b66a8;
        case 0x1b66cc: goto L1b66cc;
        case 0x1b66e4: goto L1b66e4;
        case 0x1b672c: goto L1b672c;
        case 0x1b6748: goto L1b6748;
        case 0x1b6784: goto L1b6784;
        case 0x1b679c: goto L1b679c;
        case 0x1b6804: goto L1b6804;
        case 0x1b6820: goto L1b6820;
        case 0x1b675c: goto L1b675c;
        default: break;
        }
        call.open(0xb0, saves);
        r[19] = r[4];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x5c));
        if (r[3].ud[0] == 0)
            goto L1b6830;
        r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x48));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1b65b4;
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x1b65a4)) // CSaveData::GetConfigData
            return;
    L1b65a4:
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x24));
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1b6830;
    L1b65b4:
        r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x48));
        if (r[3].ud[0] == 0)
            goto L1b65cc;
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] != r[2].ud[0])
            goto L1b65e8;
    L1b65cc:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x1b65d8)) // CSaveData::GetConfigData
            return;
    L1b65d8:
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1b6830;
    L1b65e8:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29bb18;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1b6604)) // CTextureManager::GetTexture
            return;
    L1b6604:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29bb28;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1b6624)) // CTextureManager::GetTexture
            return;
    L1b6624:
        r[17] = r[2];
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x10));
        if (r[2].ud[0] == 0)
            goto L1b6684;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1b6644)) // sceVu0CopyVector
            return;
    L1b6644:
        f[1] = word(call, call.sp() + 0x60);
        f[0] = word(call, r[19].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x60) = f[0];
        f[1] = word(call, r[19].uw[0] + 0x4);
        f[0] = word(call, call.sp() + 0x64);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x64) = f[0];
        f[1] = word(call, r[19].uw[0] + 0x8);
        f[0] = word(call, call.sp() + 0x68);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x68) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x6c) = r[2].uw[0];
        goto L1b6694;
    L1b6684:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[19];
        if (call.callGuest(8, 0x121830, 0x1b6694)) // sceVu0CopyVector
            return;
    L1b6694:
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6] = {};
        if (call.callGuest(8, 0x12e4e0, 0x1b66a8)) // MGRotTransPers2D
            return;
    L1b66a8:
        if (r[2].ud[0] == 0)
            goto L1b6830;
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0x28));
        r[3].ud[0] = sx(0xfffffffe);
        if (r[4].ud[0] != r[3].ud[0])
            goto L1b6750;
        f[12] = word(call, r[19].uw[0] + 0x14);
        if (call.callGuest(8, 0x11d8a0, 0x1b66cc)) // sinf
            return;
    L1b66cc:
        r[2].ud[0] = 0x42400000;
        f[1] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b66e4)) // fptosi
            return;
    L1b66e4:
        word(call, call.sp() + 0x80) = 0;
        r[3].ud[0] = 0x80;
        word(call, call.sp() + 0x84) = r[3].uw[0];
        r[7].ud[0] = 0x48;
        word(call, call.sp() + 0x88) = r[7].uw[0];
        r[6].ud[0] = 0x18;
        word(call, call.sp() + 0x8c) = r[6].uw[0];
        r[3].ud[0] = sx(word(call, call.sp() + 0x54));
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] - 0x30);
        r[2].ud[0] = sx(word(call, call.sp() + 0x50));
        word(call, call.sp() + 0x70) = r[2].uw[0];
        word(call, call.sp() + 0x74) = r[3].uw[0];
        word(call, call.sp() + 0x78) = r[7].uw[0];
        word(call, call.sp() + 0x7c) = r[6].uw[0];
        f[12] = word(call, r[19].uw[0] + 0x3c);
        if (call.callGuest(8, 0x111140, 0x1b672c)) // fptoui
            return;
    L1b672c:
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x70);
        r[7].ud[0] = sx(call.sp() + 0x80);
        r[8] = r[2];
        if (call.callGuest(8, 0x15c310, 0x1b6748)) // set2DSprite
            return;
    L1b6748:
        goto L1b6830;
    L1b6750:
        r[17] = {};
        goto L1b6824;
    L1b675c:
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[18].ud[0] = sx(r[5].uw[0] + 0x28);
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x28));
        r[3].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[3].ud[0])
            goto L1b6820;
        f[12] = word(call, r[5].uw[0] + 0x14);
        if (call.callGuest(8, 0x11d8a0, 0x1b6784)) // sinf
            return;
    L1b6784:
        r[2].ud[0] = 0x42400000;
        f[1] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b679c)) // fptosi
            return;
    L1b679c:
        r[8].ud[0] = sx(word(call, r[19].uw[0] + 0x58));
        r[9].ud[0] = sx(word(call, r[19].uw[0] + 0x54));
        r[7].ud[0] = sx(word(call, r[19].uw[0] + 0x50));
        r[3].ud[0] = sx(word(call, r[18].uw[0]));
        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[9].uw[0]);
        r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x4c));
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, call.sp() + 0xa0) = r[3].uw[0];
        word(call, call.sp() + 0xa4) = r[7].uw[0];
        word(call, call.sp() + 0xa8) = r[9].uw[0];
        word(call, call.sp() + 0xac) = r[8].uw[0];
        r[6].ud[0] = sx(word(call, r[19].uw[0] + 0x58));
        r[7].ud[0] = sx(word(call, r[19].uw[0] + 0x54));
        r[3].ud[0] = sx(word(call, call.sp() + 0x54));
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[8].ud[0] = sx(r[2].uw[0] - 0x30);
        r[3].ud[0] = sx(word(call, call.sp() + 0x50));
        r[2].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[17].uw[0], r[7].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        word(call, call.sp() + 0x90) = r[2].uw[0];
        word(call, call.sp() + 0x94) = r[8].uw[0];
        word(call, call.sp() + 0x98) = r[7].uw[0];
        word(call, call.sp() + 0x9c) = r[6].uw[0];
        f[12] = word(call, r[19].uw[0] + 0x3c);
        if (call.callGuest(8, 0x111140, 0x1b6804)) // fptoui
            return;
    L1b6804:
        r[4].ud[0] = 0;
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x90);
        r[7].ud[0] = sx(call.sp() + 0xa0);
        r[8] = r[2];
        if (call.callGuest(8, 0x15c310, 0x1b6820)) // set2DSprite
            return;
    L1b6820:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1b6824:
        r[3].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b675c))
                return;
            goto L1b675c;
        }
    L1b6830:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1b6560, 0x1b65a4, 0x1b65d8, 0x1b6604, 0x1b6624, 0x1b6644, 0x1b6694, 0x1b66a8, 0x1b66cc, 0x1b66e4,
               0x1b672c, 0x1b6748, 0x1b6784, 0x1b679c, 0x1b6804, 0x1b6820, 0x1b675c);

    // int InitMenuOption(int, int, ...): the option menu set up: its config (menuOptionConfig), cursor, background.
    DC_ROUTINE(0x21e4d0, "InitMenuOption__FiiP1", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21e510: goto L21e510;
        case 0x21e51c: goto L21e51c;
        case 0x21e530: goto L21e530;
        case 0x21e588: goto L21e588;
        case 0x21e59c: goto L21e59c;
        case 0x21e664: goto L21e664;
        case 0x21e674: goto L21e674;
        case 0x21e684: goto L21e684;
        case 0x21e724: goto L21e724;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        if (r[6].ud[0] == 0)
            goto L21e4fc;
        goto L21e504;
    L21e4fc:
        r[6].ud[0] = sx(world().readBuffer);
    L21e504:
        r[4] = r[6];
        if (call.callGuest(8, 0x22bc00, 0x21e510)) // MenuCalcBufAlignment
            return;
    L21e510:
        r[16] = r[2];
        if (call.callGuest(8, 0x13ecc0, 0x21e51c)) // StartReadBG
            return;
    L21e51c:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29ead0;
        r[5] = r[16];
        if (call.callGuest(8, 0x22bab0, 0x21e530)) // LoadFileBGMenuData
            return;
    L21e530:
        if (sd(r[2].ud[0]) > 0)
            goto L21e544;
        r[2] = {};
        goto L21e75c;
    L21e544:
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a40) = r[18].uw[0];
        r[1].ud[0] = 0x1db0000;
        half(call, 0x1da8ac6) = static_cast<uint16_t>(r[17].uw[0]);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(word(call, 0x1da8a40));
        if (r[2].ud[0] == 0)
            goto L21e56c;
        goto L21e59c;
    L21e56c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0xf000;
        r[6].ud[0] = 0x1e;
        r[7].ud[0] = 5;
        if (call.callGuest(8, 0x12b560, 0x21e588)) // CGamePad::SetAutoRepeat
            return;
    L21e588:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x21e59c)) // CGamePad::MenuModeOn
            return;
    L21e59c:
        r[1].ud[0] = 0x1db0000;
        half(call, 0x1da8ac4) = static_cast<uint16_t>(0);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a50) = r[2].uw[0];
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a54) = 0;
        r[4].ud[0] = 0xa;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a4c) = r[4].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(word(call, 0x1da8a4c));
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
        r[3].ud[0] = call.ctx->hi;
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + 0x13c);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a58) = f[0];
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(word(call, 0x1da8a4c));
        r[2].ud[0] = sx(r[2].uw[0] - 0xa);
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
        if (r[4].ud[0] != 0)
            goto L21e624;
        call.ctx->pc = 0x21e620; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L21e624:
        r[3].ud[0] = call.ctx->lo;
        r[2].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + 0x5a);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a5c) = f[0];
        r[2].ud[0] = 0x43080000;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a60) = r[2].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x21e664)) // CSaveData::GetConfigData
            return;
    L21e664:
        w.menuOptionConfig = r[2].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x21e674)) // CSaveData::GetDngStatus
            return;
    L21e674:
        r[16] = r[2];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b40, 0x21e684)) // CSaveData::GetMenuCursor
            return;
    L21e684:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a64) = r[2].uw[0];
        r[3].ud[0] = sx(w.menuOptionConfig);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x1c));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a68) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x10));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a6c) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x14));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a70) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a74) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xc));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a78) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x433c));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a7c) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x28));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a80) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x24));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a84) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x2c));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a88) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x20));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a8c) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x18));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8a90) = r[2].uw[0];
        r[4] = {};
        goto L21e74c;
    L21e724:
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = 0x1da8a64;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = 0x1da8a94;
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L21e74c:
        r[2].ud[0] = sd(r[4].ud[0]) < 12 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x21e724))
                return;
            goto L21e724;
        }
        r[2].ud[0] = 1;
    L21e75c:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x21e4d0, 0x21e510, 0x21e51c, 0x21e530, 0x21e588, 0x21e59c, 0x21e664, 0x21e674, 0x21e684, 0x21e724);

    // void ExitMenuOption(): the option menu left: its config kept, the sound's mode, the pad back.
    DC_ROUTINE(0x21e780, "ExitMenuOption__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21e7ac: goto L21e7ac;
        case 0x21e7bc: goto L21e7bc;
        case 0x21e7d8: goto L21e7d8;
        case 0x21e7ec: goto L21e7ec;
        case 0x21e7f8: goto L21e7f8;
        case 0x21e808: goto L21e808;
        case 0x21e82c: goto L21e82c;
        case 0x21e87c: goto L21e87c;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(word(call, 0x1da8a40));
        if (r[2].ud[0] != 0)
            goto L21e7ec;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b8f0, 0x21e7ac)) // CGamePad::AutoRepeatOff
            return;
    L21e7ac:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b930, 0x21e7bc)) // CGamePad::MenuModeOff
            return;
    L21e7bc:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x5000;
        r[6].ud[0] = 0x1e;
        r[7].ud[0] = 9;
        if (call.callGuest(8, 0x12b560, 0x21e7d8)) // CGamePad::SetAutoRepeat
            return;
    L21e7d8:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x21e7ec)) // CGamePad::MenuModeOn
            return;
    L21e7ec:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x21e7f8)) // CSaveData::GetDngStatus
            return;
    L21e7f8:
        r[16] = r[2];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b40, 0x21e808)) // CSaveData::GetMenuCursor
            return;
    L21e808:
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(word(call, 0x1da8a64));
        half(call, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        if (r[3].ud[0] == 0)
            goto L21e82c;
        r[4] = r[2];
        if (call.callGuest(8, 0x158ae0, 0x21e82c)) // CMenuCursor::InitPos
            return;
    L21e82c:
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(word(call, 0x1da8a68));
        r[2].ud[0] = sx(w.menuOptionConfig);
        word(call, r[2].uw[0] + 0x1c) = r[3].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(word(call, 0x1da8a6c));
        r[2].ud[0] = sx(w.menuOptionConfig);
        word(call, r[2].uw[0] + 0x10) = r[3].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(word(call, 0x1da8a70));
        r[2].ud[0] = sx(w.menuOptionConfig);
        word(call, r[2].uw[0] + 0x14) = r[3].uw[0];
        r[2].ud[0] = sx(w.menuOptionConfig);
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x14));
        r[5] = {};
        r[2].ud[0] = 1;
        if (r[3].ud[0] == 0) r[5].ud[0] = r[2].ud[0];
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x146990, 0x21e87c)) // CSound::SetStereoMode
            return;
    L21e87c:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(word(call, 0x1da8a74));
        r[3].ud[0] = sx(w.menuOptionConfig);
        word(call, r[3].uw[0] + 0x8) = r[4].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(word(call, 0x1da8a78));
        r[3].ud[0] = sx(w.menuOptionConfig);
        word(call, r[3].uw[0] + 0xc) = r[4].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(word(call, 0x1da8a7c));
        word(call, r[16].uw[0] + 0x433c) = r[3].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(word(call, 0x1da8a80));
        r[3].ud[0] = sx(w.menuOptionConfig);
        word(call, r[3].uw[0] + 0x28) = r[4].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(word(call, 0x1da8a84));
        r[3].ud[0] = sx(w.menuOptionConfig);
        word(call, r[3].uw[0] + 0x24) = r[4].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(word(call, 0x1da8a88));
        r[3].ud[0] = sx(w.menuOptionConfig);
        word(call, r[3].uw[0] + 0x2c) = r[4].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(word(call, 0x1da8a8c));
        r[3].ud[0] = sx(w.menuOptionConfig);
        word(call, r[3].uw[0] + 0x20) = r[4].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(word(call, 0x1da8a90));
        r[3].ud[0] = sx(w.menuOptionConfig);
        word(call, r[3].uw[0] + 0x18) = r[4].uw[0];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x21e780, 0x21e7ac, 0x21e7bc, 0x21e7d8, 0x21e7ec, 0x21e7f8, 0x21e808, 0x21e82c, 0x21e87c);

    // void ExitSaveSelect(): the save select left: the sound's mode, the pad back.
    DC_ROUTINE(0x21fd80, "ExitSaveSelect__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x21fdec: goto L21fdec;
        case 0x21fdfc: goto L21fdfc;
        case 0x21fe18: goto L21fe18;
        case 0x21fe2c: goto L21fe2c;
        case 0x21fe48: goto L21fe48;
        case 0x21fe6c: goto L21fe6c;
        case 0x21fe84: goto L21fe84;
        case 0x21fe9c: goto L21fe9c;
        case 0x21feac: goto L21feac;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da23e8) = 0;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3a80) = 0;
        r[5].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3a7c) = r[5].uw[0];
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da23a4) = r[3].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(word(call, 0x1da8ad0));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L21fe8c;
        if (r[4].ud[0] == r[5].ud[0])
            goto L21feac;
        if (r[4].ud[0] == 0)
            goto L21fddc;
        goto L21feac;
    L21fddc:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b8f0, 0x21fdec)) // CGamePad::AutoRepeatOff
            return;
    L21fdec:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b930, 0x21fdfc)) // CGamePad::MenuModeOff
            return;
    L21fdfc:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x5000;
        r[6].ud[0] = 0x1e;
        r[7].ud[0] = 9;
        if (call.callGuest(8, 0x12b560, 0x21fe18)) // CGamePad::SetAutoRepeat
            return;
    L21fe18:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x21fe2c)) // CGamePad::MenuModeOn
            return;
    L21fe2c:
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(word(call, 0x1da8ae8));
        if (r[3].ud[0] == 0)
            goto L21feac;
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x21fe48)) // CSaveData::GetConfigData
            return;
    L21fe48:
        if (r[2].ud[0] == 0)
            goto L21feac;
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x14));
        if (r[2].ud[0] == 0)
            goto L21fe74;
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5] = {};
        if (call.callGuest(8, 0x146990, 0x21fe6c)) // CSound::SetStereoMode
            return;
    L21fe6c:
        goto L21feac;
    L21fe74:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x146990, 0x21fe84)) // CSound::SetStereoMode
            return;
    L21fe84:
        goto L21feac;
    L21fe8c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b8f0, 0x21fe9c)) // CGamePad::AutoRepeatOff
            return;
    L21fe9c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b930, 0x21feac)) // CGamePad::MenuModeOff
            return;
    L21feac:
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3a98) = 0;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x21fd80, 0x21fdec, 0x21fdfc, 0x21fe18, 0x21fe2c, 0x21fe48, 0x21fe6c, 0x21fe84, 0x21fe9c, 0x21feac);

    // void InitFishingExchange(...): the fishing exchange set up: its points, textures, background.
    DC_ROUTINE(0x1f1410, "InitFishingExchange__FP1Pii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f1458: goto L1f1458;
        case 0x1f1488: goto L1f1488;
        case 0x1f14a0: goto L1f14a0;
        case 0x1f14d0: goto L1f14d0;
        case 0x1f1538: goto L1f1538;
        case 0x1f1584: goto L1f1584;
        case 0x1f15a4: goto L1f15a4;
        case 0x1f15b8: goto L1f15b8;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[5];
        r[16] = r[6];
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(word(call, 0x1d1b3d8));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(word(call, 0x1d1b3d0));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d903b4) = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(word(call, 0x1d903b4));
        if (call.callGuest(8, 0x22bc00, 0x1f1458)) // MenuCalcBufAlignment
            return;
    L1f1458:
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d903b4) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d90390) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0x4)));
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d90392) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a0) = static_cast<uint16_t>(r[16].uw[0]);
        if (call.callGuest(8, 0x13ecc0, 0x1f1488)) // StartReadBG
            return;
    L1f1488:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d400;
        r[1].ud[0] = 0x1d90000;
        r[5].ud[0] = sx(word(call, 0x1d903b4));
        if (call.callGuest(8, 0x22bab0, 0x1f14a0)) // LoadFileBGMenuData
            return;
    L1f14a0:
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, 0x1d903b4));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x10);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d903b4) = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(word(call, 0x1d903b4));
        if (call.callGuest(8, 0x22bc00, 0x1f14d0)) // MenuCalcBufAlignment
            return;
    L1f14d0:
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d903b4) = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d90394) = static_cast<uint16_t>(0);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a2) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a4) = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a8) = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a6) = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d903b0) = 0;
        r[4].ud[0] = sx(world().saveDataPtr);
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x1dc));
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d90398) = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, 0x1d90398));
        if (sd(r[2].ud[0]) >= 0)
            goto L1f1548;
        r[5] = {};
        if (call.callGuest(8, 0x157d80, 0x1f1538)) // CSaveData::SetFishingPoint
            return;
    L1f1538:
        r[2].ud[0] = sx(world().saveDataPtr);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x1dc));
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d90398) = r[2].uw[0];
    L1f1548:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, 0x1d90398));
        r[1].ud[0] = sd(r[2].ud[0]) < 10000 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1f1568;
        r[2].ud[0] = 0x270f;
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d90398) = r[2].uw[0];
    L1f1568:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29d160;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1f1584)) // CTextureManager::GetTexture
            return;
    L1f1584:
        gpWord(call, -0x6960) = r[2].uw[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0xf000;
        r[6].ud[0] = 0x1e;
        r[7].ud[0] = 5;
        if (call.callGuest(8, 0x12b560, 0x1f15a4)) // CGamePad::SetAutoRepeat
            return;
    L1f15a4:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x1f15b8)) // CGamePad::MenuModeOn
            return;
    L1f15b8:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1f1410, 0x1f1458, 0x1f1488, 0x1f14a0, 0x1f14d0, 0x1f1538, 0x1f1584, 0x1f15a4, 0x1f15b8);

    // int SaveMenuKeyCheckMc(): the save menu's card check.
    DC_ROUTINE(0x221260, "SaveMenuKeyCheckMc__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x221278: goto L221278;
        case 0x2212c0: goto L2212c0;
        case 0x221314: goto L221314;
        case 0x221454: goto L221454;
        case 0x221470: goto L221470;
        case 0x221488: goto L221488;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29eb80;
        if (call.callGuest(8, 0x104698, 0x221278)) // printf
            return;
    L221278:
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(word(call, 0x1da8280));
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = 0x1da8280;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x4d4);
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8af0) = 0;
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4d4));
        if (r[2].ud[0] != 0)
            goto L2212f4;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29eb90;
        if (call.callGuest(8, 0x104698, 0x2212c0)) // printf
            return;
    L2212c0:
        r[2].ud[0] = 0xe;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8af0) = r[2].uw[0];
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8ad4) = r[2].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(word(call, 0x1da8280));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8adc) = r[2].uw[0];
        r[2] = {};
        goto L221498;
    L2212f4:
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        r[3].ud[0] = 2;
        if (r[2].ud[0] == r[3].ud[0])
            goto L221348;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29eba0;
        if (call.callGuest(8, 0x104698, 0x221314)) // printf
            return;
    L221314:
        r[2].ud[0] = 0xe;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8af0) = r[2].uw[0];
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8ad4) = r[2].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(word(call, 0x1da8280));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8adc) = r[2].uw[0];
        r[2] = {};
        goto L221498;
    L221348:
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = sx(word(call, 0x1da8aec));
        r[2].ud[0] = 1;
        if (r[5].ud[0] == r[2].ud[0])
            goto L22136c;
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(word(call, 0x1da8ad0));
        if (r[2].ud[0] != r[3].ud[0])
            goto L2213a8;
    L22136c:
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        if (r[2].ud[0] == 0)
            goto L221384;
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        if (r[2].ud[0] != 0)
            goto L2213a8;
    L221384:
        r[2].ud[0] = 0xc;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8af0) = r[2].uw[0];
        r[2].ud[0] = 0xe;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8ad4) = r[2].uw[0];
        r[2].ud[0] = 1;
        goto L221498;
    L2213a8:
        r[2].ud[0] = 2;
        if (r[5].ud[0] != r[2].ud[0])
            goto L221400;
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
        if (r[2].ud[0] != 0)
            goto L221400;
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x18));
        r[1].ud[0] = sd(r[2].ud[0]) < 400 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L221400;
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
        if (r[2].ud[0] == 0)
            goto L221400;
        r[2].ud[0] = 0xa;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8af0) = r[2].uw[0];
        r[2].ud[0] = 0xe;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8ad4) = r[2].uw[0];
        r[2].ud[0] = 1;
        goto L221498;
    L221400:
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(word(call, 0x1da8ad0));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
            goto L221428;
        r[2].ud[0] = 0x17;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8ad4) = r[2].uw[0];
        goto L221494;
    L221428:
        r[2].ud[0] = 1;
        if (r[5].ud[0] != r[2].ud[0])
            goto L22145c;
        r[2].ud[0] = 6;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8ad4) = r[2].uw[0];
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        r[5].ud[0] = 0xd;
        if (call.callGuest(8, 0x213b90, 0x221454)) // CMemoryCardAccess::SetFuncNo
            return;
    L221454:
        goto L221494;
    L22145c:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x213b90, 0x221470)) // CMemoryCardAccess::SetFuncNo
            return;
    L221470:
        r[2].ud[0] = 7;
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8ad4) = r[2].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x221488)) // CSaveData::GetConfigData
            return;
    L221488:
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x44));
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8adc) = r[2].uw[0];
    L221494:
        r[2].ud[0] = 1;
    L221498:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x221260, 0x221278, 0x2212c0, 0x221314, 0x221454, 0x221470, 0x221488);

    // void CMemoryCardAccess::SetBuff(char *): the card's buffer filled from the save data (the config converted).
    DC_ROUTINE(0x213850, "SetBuff__17CMemoryCardAccessFPc", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x213890: goto L213890;
        case 0x2138a4: goto L2138a4;
        case 0x2138c4: goto L2138c4;
        case 0x2138e8: goto L2138e8;
        case 0x2138f8: goto L2138f8;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[5].ud[0] = sx(r[2].uw[0] << 6);
        word(call, r[4].uw[0] + 0xd0) = r[5].uw[0];
        r[4].ud[0] = sx(word(call, r[4].uw[0] + 0xd0));
        r[5].ud[0] = sx(world().saveDataPtr);
        r[2].ud[0] = 0x10000;
        r[6].ud[0] = r[2].ud[0] | 0x31c0;
        if (call.callGuest(8, 0x1033b0, 0x213890)) // memcpy
            return;
    L213890:
        r[4].ud[0] = sx(word(call, r[18].uw[0] + 0xd0));
        r[2].ud[0] = 0x1da0000;
        r[5].ud[0] = 0x1da0880;
        if (call.callGuest(8, 0x158940, 0x2138a4)) // CSaveData::ConvertConfig
            return;
    L2138a4:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xd0));
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x31c0;
        r[16].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(r[18].uw[0] + 0x1c);
        if (call.callGuest(8, 0x105568, 0x2138c4)) // strcpy
            return;
    L2138c4:
        r[2].ud[0] = sx(r[16].uw[0] + 0x20);
        word(call, r[18].uw[0] + 0xd4) = r[2].uw[0];
        r[16].ud[0] = sx(word(call, r[18].uw[0] + 0xd0));
        r[17].ud[0] = sx(word(call, r[18].uw[0] + 0xd4));
        r[4] = r[17];
        r[5] = {};
        r[6].ud[0] = 0x4c7;
        if (call.callGuest(8, 0x103568, 0x2138e8)) // memset
            return;
    L2138e8:
        r[6] = {};
        r[5] = {};
        goto L213940;
    L2138f8:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0])));
        r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[6].ud[0] = r[3].ud[0] << 56;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 56);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        r[4].ud[0] = r[5].ud[0] & 0x3f;
        if (sd(r[5].ud[0]) >= 0)
            goto L213924;
        if (r[4].ud[0] == 0)
            goto L213924;
        r[4].ud[0] = sx(r[4].uw[0] - 0x40);
    L213924:
        r[3].ud[0] = 0x3f;
        if (r[4].ud[0] != r[3].ud[0])
            goto L21393c;
        byte(call, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        r[6] = {};
    L21393c:
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L213940:
        r[3].ud[0] = 0x10000;
        r[3].ud[0] = r[3].ud[0] | 0x31c0;
        r[3].ud[0] = r[5].ud[0] < r[3].ud[0] ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2138f8))
                return;
            goto L2138f8;
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 6));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        r[3].ud[0] = sx(r[3].uw[0] << 6);
        word(call, r[18].uw[0] + 0xdc) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0xdc));
        word(call, r[18].uw[0] + 0xd8) = r[3].uw[0];
        call.close(0x40, saves);
    }
    DC_RESUMES(0x213850, 0x213890, 0x2138a4, 0x2138c4, 0x2138e8, 0x2138f8);

    // int CMemoryCardAccess::LoadSysConfig(): the system config read from the card into the save data.
    DC_ROUTINE(0x214330, "LoadSysConfig__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21438c: goto L21438c;
        case 0x2143c8: goto L2143c8;
        case 0x21442c: goto L21442c;
        case 0x214454: goto L214454;
        case 0x214490: goto L214490;
        case 0x2144f8: goto L2144f8;
        case 0x214534: goto L214534;
        case 0x214580: goto L214580;
        case 0x214594: goto L214594;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0xc4));
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto L214520;
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L21447c;
        r[5].ud[0] = 1;
        if (r[3].ud[0] == r[5].ud[0])
            goto L2143b4;
        if (r[3].ud[0] == 0)
            goto L21437c;
        goto L2145b0;
    L21437c:
        r[6].ud[0] = sx(r[16].uw[0] + 0x3c);
        r[7] = r[5];
        if (call.callGuest(8, 0x11e218, 0x21438c)) // sceMcOpen
            return;
    L21438c:
        if (r[2].ud[0] != 0)
            goto L2143a8;
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0xc4));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[16].uw[0] + 0xc4) = r[2].uw[0];
        goto L2145b0;
    L2143a8:
        r[2].ud[0] = sx(0xffffffff);
        goto L2145b4;
    L2143b4:
        r[4] = r[5];
        r[5].ud[0] = sx(call.sp() + 0x28);
        r[6].ud[0] = sx(call.sp() + 0x2c);
        if (call.callGuest(8, 0x11e700, 0x2143c8)) // sceMcSync
            return;
    L2143c8:
        if (r[2].ud[0] == 0)
            goto L2145b0;
        r[3].ud[0] = sx(word(call, call.sp() + 0x28));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
            goto L2143f4;
        if (r[3].ud[0] != r[2].ud[0])
            goto L214400;
        r[2].ud[0] = sx(word(call, call.sp() + 0x2c));
        if (sd(r[2].ud[0]) >= 0)
            goto L214400;
    L2143f4:
        r[2].ud[0] = sx(0xffffffff);
        goto L2145b4;
    L214400:
        r[2].ud[0] = sx(word(call, call.sp() + 0x2c));
        word(call, r[16].uw[0] + 0xc8) = r[2].uw[0];
        r[2].ud[0] = 0x40;
        word(call, r[16].uw[0] + 0xe8) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0xe8));
        r[6].ud[0] = sx(r[2].uw[0] + 0x40);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0880;
        r[5] = {};
        if (call.callGuest(8, 0x103568, 0x21442c)) // memset
            return;
    L21442c:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        byte(call, 0x1da0891) = static_cast<uint8_t>(r[2].uw[0]);
        word(call, r[16].uw[0] + 0xe4) = 0;
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xc8));
        r[2].ud[0] = 0x1da0000;
        r[5].ud[0] = 0x1da0880;
        r[6].ud[0] = sx(word(call, r[16].uw[0] + 0xe8));
        if (call.callGuest(8, 0x11e4e8, 0x214454)) // sceMcRead
            return;
    L214454:
        if (r[2].ud[0] != 0)
            goto L214470;
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0xc4));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[16].uw[0] + 0xc4) = r[2].uw[0];
        goto L2145b0;
    L214470:
        r[2].ud[0] = sx(0xffffffff);
        goto L2145b4;
    L21447c:
        r[4].ud[0] = 1;
        r[5].ud[0] = sx(call.sp() + 0x28);
        r[6].ud[0] = sx(call.sp() + 0x2c);
        if (call.callGuest(8, 0x11e700, 0x214490)) // sceMcSync
            return;
    L214490:
        if (r[2].ud[0] == 0)
            goto L2145b0;
        r[3].ud[0] = sx(word(call, call.sp() + 0x28));
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
            goto L2144bc;
        if (r[3].ud[0] != r[2].ud[0])
            goto L2144c8;
        r[2].ud[0] = sx(word(call, call.sp() + 0x2c));
        if (sd(r[2].ud[0]) >= 0)
            goto L2144c8;
    L2144bc:
        r[2].ud[0] = sx(0xffffffff);
        goto L2145b4;
    L2144c8:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0xe4));
        r[2].ud[0] = sx(word(call, call.sp() + 0x2c));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[16].uw[0] + 0xe4) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0xe4));
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0xe8));
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L2145b0;
        r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xc8));
        if (call.callGuest(8, 0x11e338, 0x2144f8)) // sceMcClose
            return;
    L2144f8:
        if (r[2].ud[0] != 0)
            goto L214514;
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0xc4));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[16].uw[0] + 0xc4) = r[2].uw[0];
        goto L2145b0;
    L214514:
        r[2].ud[0] = sx(0xffffffff);
        goto L2145b4;
    L214520:
        r[4].ud[0] = 1;
        r[5].ud[0] = sx(call.sp() + 0x28);
        r[6].ud[0] = sx(call.sp() + 0x2c);
        if (call.callGuest(8, 0x11e700, 0x214534)) // sceMcSync
            return;
    L214534:
        if (r[2].ud[0] == 0)
            goto L2145b0;
        r[3].ud[0] = sx(word(call, call.sp() + 0x28));
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
            goto L214560;
        if (r[3].ud[0] != r[2].ud[0])
            goto L21456c;
        r[2].ud[0] = sx(word(call, call.sp() + 0x2c));
        if (sd(r[2].ud[0]) >= 0)
            goto L21456c;
    L214560:
        r[2].ud[0] = sx(0xffffffff);
        goto L2145b4;
    L21456c:
        r[4].ud[0] = sx(world().saveDataPtr);
        r[2].ud[0] = 0x1da0000;
        r[5].ud[0] = 0x1da0880;
        if (call.callGuest(8, 0x158a00, 0x214580)) // CSaveData::InvertConfig
            return;
    L214580:
        if (r[2].ud[0] == 0)
            goto L2145a4;
        r[3] = {};
        goto L214598;
    L214594:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L214598:
        r[2].ud[0] = sd(r[3].ud[0]) < 12 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x214594))
                return;
            goto L214594;
        }
    L2145a4:
        r[2].ud[0] = 1;
        goto L2145b4;
    L2145b0:
        r[2] = {};
    L2145b4:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x214330, 0x21438c, 0x2143c8, 0x21442c, 0x214454, 0x214490, 0x2144f8, 0x214534, 0x214580, 0x214594);

    // int FishingExchangeKey(): the fishing exchange's keys: the list, the trade for an item or the Mardan sword.
    DC_ROUTINE(0x1f1880, "FishingExchangeKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1f18b4: goto L1f18b4;
        case 0x1f18bc: goto L1f18bc;
        case 0x1f18cc: goto L1f18cc;
        case 0x1f1948: goto L1f1948;
        case 0x1f19ec: goto L1f19ec;
        case 0x1f1a30: goto L1f1a30;
        case 0x1f1aa4: goto L1f1aa4;
        case 0x1f1b34: goto L1f1b34;
        case 0x1f1c10: goto L1f1c10;
        case 0x1f1c20: goto L1f1c20;
        case 0x1f1c4c: goto L1f1c4c;
        case 0x1f1c64: goto L1f1c64;
        case 0x1f1c94: goto L1f1c94;
        case 0x1f1ca8: goto L1f1ca8;
        case 0x1f1cbc: goto L1f1cbc;
        case 0x1f1cd0: goto L1f1cd0;
        case 0x1f1d10: goto L1f1d10;
        case 0x1f1d3c: goto L1f1d3c;
        case 0x1f1d90: goto L1f1d90;
        case 0x1f1db0: goto L1f1db0;
        case 0x1f1e10: goto L1f1e10;
        case 0x1f1e88: goto L1f1e88;
        case 0x1f1eb8: goto L1f1eb8;
        case 0x1f1f00: goto L1f1f00;
        case 0x1f1f1c: goto L1f1f1c;
        case 0x1f1f44: goto L1f1f44;
        case 0x1f1f5c: goto L1f1f5c;
        case 0x1f1fa8: goto L1f1fa8;
        case 0x1f1fc4: goto L1f1fc4;
        case 0x1f1fd8: goto L1f1fd8;
        case 0x1f1f6c: goto L1f1f6c;
        case 0x1f2030: goto L1f2030;
        case 0x1f204c: goto L1f204c;
        case 0x1f208c: goto L1f208c;
        case 0x1f20a0: goto L1f20a0;
        case 0x1f20bc: goto L1f20bc;
        case 0x1f20e8: goto L1f20e8;
        case 0x1f2100: goto L1f2100;
        case 0x1f2148: goto L1f2148;
        case 0x1f2154: goto L1f2154;
        case 0x1f2168: goto L1f2168;
        case 0x1f2198: goto L1f2198;
        case 0x1f21a0: goto L1f21a0;
        case 0x1f21f4: goto L1f21f4;
        case 0x1f2208: goto L1f2208;
        case 0x1f225c: goto L1f225c;
        case 0x1f2270: goto L1f2270;
        case 0x1f228c: goto L1f228c;
        case 0x1f22b8: goto L1f22b8;
        case 0x1f22d0: goto L1f22d0;
        case 0x1f2350: goto L1f2350;
        case 0x1f236c: goto L1f236c;
        case 0x1f238c: goto L1f238c;
        case 0x1f23b8: goto L1f23b8;
        default: break;
        }
        call.open(0x90, saves);
        r[16] = {};
        if (call.callGuest(8, 0x13ece0, 0x1f18b4)) // ReadBG
            return;
    L1f18b4:
        if (call.callGuest(8, 0x1f13a0, 0x1f18bc)) // AlreadyGetMardanWeapon
            return;
    L1f18bc:
        r[17] = r[2];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x1f18cc)) // CSaveData::GetDngStatus
            return;
    L1f18cc:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x5)));
        if (sd(r[2].ud[0]) > 0)
            goto L1f18dc;
        r[2].ud[0] = 1;
    L1f18dc:
        r[18].ud[0] = sx(r[2].uw[0] + 0x19);
        r[19].ud[0] = sx(r[2].uw[0] + 0x16);
        r[2].ud[0] = 1;
        if (r[17].ud[0] != r[2].ud[0])
            goto L1f18f8;
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
    L1f18f8:
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a6)));
        r[2].ud[0] = 5;
        if (r[4].ud[0] == r[2].ud[0])
            goto L1f2358;
        r[2].ud[0] = 4;
        if (r[4].ud[0] == r[2].ud[0])
            goto L1f2038;
        r[2].ud[0] = 3;
        if (r[4].ud[0] == r[2].ud[0])
            goto L1f19c8;
        r[3].ud[0] = 1;
        if (r[4].ud[0] == r[3].ud[0])
            goto L1f1994;
        if (r[4].ud[0] == 0)
            goto L1f1940;
        goto L1f23b8;
    L1f1940:
        if (call.callGuest(8, 0x1f15d0, 0x1f1948)) // FishMenuTextureLoad
            return;
    L1f1948:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, 0x1d903b0));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d903b0) = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d90394)));
        if (r[2].ud[0] == 0)
            goto L1f23b8;
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, 0x1d903b0));
        r[1].ud[0] = sd(r[2].ud[0]) < 33 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1f23b8;
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a6) = static_cast<uint16_t>(r[2].uw[0]);
        goto L1f23b8;
    L1f1994:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, 0x1d903b0));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d903b0) = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, 0x1d903b0));
        r[1].ud[0] = sd(r[2].ud[0]) < 33 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1f23b8;
        r[16] = r[3];
        goto L1f23b8;
    L1f19c8:
        r[1].ud[0] = 0x1d90000;
        r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        r[1].ud[0] = 0x1d90000;
        r[23].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a8)));
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x200a;
        if (call.callGuest(8, 0x12b870, 0x1f19ec)) // CGamePad::Down
            return;
    L1f19ec:
        if (r[2].ud[0] == 0)
            goto L1f1a1c;
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a8)));
        r[2].ud[0] = sx(r[2].uw[0] + 0x5);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a8) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        r[2].ud[0] = sx(r[2].uw[0] + 0x5);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a4) = static_cast<uint16_t>(r[2].uw[0]);
    L1f1a1c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x8005;
        if (call.callGuest(8, 0x12b870, 0x1f1a30)) // CGamePad::Down
            return;
    L1f1a30:
        if (r[2].ud[0] == 0)
            goto L1f1a90;
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a8)));
        r[2].ud[0] = sx(r[2].uw[0] - 0x5);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a8) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        r[2].ud[0] = sx(r[2].uw[0] - 0x5);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a4) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        if (sd(r[2].ud[0]) < 0)
            goto L1f1a80;
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a8)));
        if (sd(r[2].ud[0]) >= 0)
            goto L1f1a90;
    L1f1a80:
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a4) = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a8) = static_cast<uint16_t>(0);
    L1f1a90:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x1000;
        if (call.callGuest(8, 0x12b870, 0x1f1aa4)) // CGamePad::Down
            return;
    L1f1aa4:
        if (r[2].ud[0] == 0)
            goto L1f1b20;
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a4) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        if (sd(r[2].ud[0]) >= 0)
            goto L1f1ad8;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a4) = static_cast<uint16_t>(0);
    L1f1ad8:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a8)));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1f1b00;
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a8) = static_cast<uint16_t>(r[2].uw[0]);
    L1f1b00:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a8)));
        if (sd(r[2].ud[0]) >= 0)
            goto L1f1b20;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a8) = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a4) = static_cast<uint16_t>(0);
    L1f1b20:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x4000;
        if (call.callGuest(8, 0x12b870, 0x1f1b34)) // CGamePad::Down
            return;
    L1f1b34:
        if (r[2].ud[0] == 0)
            goto L1f1bb8;
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a4) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        r[1].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1f1b6c;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a4) = static_cast<uint16_t>(r[18].uw[0]);
    L1f1b6c:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a8)));
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        r[2].ud[0] = sx(r[2].uw[0] - 0x4);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1f1bb8;
        r[2].ud[0] = sx(r[3].uw[0] + 0x1);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a8) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a8)));
        r[1].ud[0] = sd(r[19].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1f1bb8;
        r[2].ud[0] = sx(r[19].uw[0] - 0x1);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a8) = static_cast<uint16_t>(r[2].uw[0]);
    L1f1bb8:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        r[1].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1f1bd4;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a4) = static_cast<uint16_t>(r[18].uw[0]);
    L1f1bd4:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a8)));
        r[1].ud[0] = sd(r[19].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1f1bf4;
        r[2].ud[0] = sx(r[19].uw[0] - 0x1);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a8) = static_cast<uint16_t>(r[2].uw[0]);
    L1f1bf4:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        if (r[20].ud[0] == r[2].ud[0])
            goto L1f1c10;
        r[4] = {};
        if (call.callGuest(8, 0x22cef0, 0x1f1c10)) // ComMenuSePlay
            return;
    L1f1c10:
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        if (call.callGuest(8, 0x1f1250, 0x1f1c20)) // GetExchangeItemList
            return;
    L1f1c20:
        r[19] = r[2];
        r[2].ud[0] = 1;
        if (r[17].ud[0] != r[2].ud[0])
            goto L1f1c50;
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        if (r[2].ud[0] != r[18].ud[0])
            goto L1f1c50;
        r[4].ud[0] = 0x20;
        if (call.callGuest(8, 0x1f1250, 0x1f1c4c)) // GetExchangeItemList
            return;
    L1f1c4c:
        r[19] = r[2];
    L1f1c50:
        if (r[19].ud[0] == 0)
            goto L1f1c94;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
        if (call.callGuest(8, 0x1d0dd0, 0x1f1c64)) // GetCommonItemInfo
            return;
    L1f1c64:
        if (r[2].ud[0] == 0)
            goto L1f1c94;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
        r[5].ud[0] = sx(r[2].uw[0] + 0x1f4);
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(word(call, 0x1da3a0c));
        if (r[2].ud[0] == r[5].ud[0])
            goto L1f1c94;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da2350;
        if (call.callGuest(8, 0x150550, 0x1f1c94)) // ClsMes::MakeMesWin
            return;
    L1f1c94:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x1f1ca8)) // CGamePad::Down
            return;
    L1f1ca8:
        if (r[2].ud[0] == 0)
            goto L1f1f08;
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x1f1cbc)) // CSaveData::GetDngStatus
            return;
    L1f1cbc:
        r[20] = r[2];
        r[21] = {};
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
        if (call.callGuest(8, 0x231e20, 0x1f1cd0)) // WhatIsKindofItem
            return;
    L1f1cd0:
        r[22] = r[2];
        r[4] = {};
        r[2].ud[0] = 2;
        if (r[22].ud[0] == r[2].ud[0])
            goto L1f1dfc;
        r[2].ud[0] = 1;
        if (r[22].ud[0] == r[2].ud[0])
            goto L1f1d84;
        if (r[22].ud[0] == 0)
            goto L1f1d00;
        goto L1f1e4c;
    L1f1d00:
        r[6].ud[0] = sx(r[20].uw[0] + 0x4360);
        r[3] = {};
        goto L1f1d24;
    L1f1d10:
        r[2].ud[0] = sx(r[3].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x8)));
        r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1f1d24:
        r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f1d10))
                return;
            goto L1f1d10;
        }
        r[5] = {};
        goto L1f1d5c;
    L1f1d3c:
        r[2].ud[0] = sx(r[5].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xe)));
        r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1f1d58;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1f1d58:
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1f1d5c:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0])));
        r[2].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f1d3c))
                return;
            goto L1f1d3c;
        }
        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1f1e4c;
        r[21].ud[0] = 1;
        goto L1f1e4c;
    L1f1d84:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
        if (call.callGuest(8, 0x231e90, 0x1f1d90)) // WhoIsWeaponEquip
            return;
    L1f1d90:
        r[4] = {};
        r[3].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] + 0x450c);
        r[3] = {};
        goto L1f1dd8;
    L1f1db0:
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[2].ud[0] = sd(r[2].ud[0]) < 257 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1f1dd4;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1f1dd4:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1f1dd8:
        r[2].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f1db0))
                return;
            goto L1f1db0;
        }
        r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1f1e4c;
        r[21].ud[0] = 1;
        goto L1f1e4c;
    L1f1dfc:
        r[5].ud[0] = sx(r[20].uw[0] + 0x504);
        r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
        r[3] = {};
        goto L1f1e30;
    L1f1e10:
        r[2].ud[0] = sx(r[4].uw[0] << 5);
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1f1e2c;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1f1e2c:
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1f1e30:
        r[2].ud[0] = sd(r[4].ud[0]) < 40 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f1e10))
                return;
            goto L1f1e10;
        }
        r[2].ud[0] = sd(r[3].ud[0]) < 40 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1f1e4c;
        r[21].ud[0] = 1;
    L1f1e4c:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x2)));
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, 0x1d90398));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1f1e90;
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a6) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 0xe;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d90396) = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1f1e88)) // ComMenuSePlay
            return;
    L1f1e88:
        goto L1f1f44;
    L1f1e90:
        if (r[21].ud[0] == 0)
            goto L1f1ec0;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d90396) = static_cast<uint16_t>(r[22].uw[0]);
        r[2].ud[0] = 5;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a6) = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1f1eb8)) // ComMenuSePlay
            return;
    L1f1eb8:
        goto L1f1f44;
    L1f1ec0:
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a2) = static_cast<uint16_t>(r[4].uw[0]);
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a2)));
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + 0x102);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d9039c) = r[2].uw[0];
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a6) = static_cast<uint16_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x22cef0, 0x1f1f00)) // ComMenuSePlay
            return;
    L1f1f00:
        goto L1f1f44;
    L1f1f08:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x1f1f1c)) // CGamePad::Down
            return;
    L1f1f1c:
        if (r[2].ud[0] == 0)
            goto L1f1f44;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a6) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d903b0) = 0;
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1f1f44)) // ComMenuSePlay
            return;
    L1f1f44:
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a8)));
        if (r[23].ud[0] == r[4].ud[0])
            goto L1f23b8;
        if (call.callGuest(8, 0x1f1250, 0x1f1f5c)) // GetExchangeItemList
            return;
    L1f1f5c:
        r[19] = r[2];
        r[20] = {};
        goto L1f2004;
    L1f1f6c:
        r[2].ud[0] = 1;
        if (r[17].ud[0] != r[2].ud[0])
            goto L1f1fac;
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a8)));
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        if (r[3].ud[0] != r[2].ud[0])
            goto L1f1fac;
        if (r[3].ud[0] != r[18].ud[0])
            goto L1f1fac;
        r[4].ud[0] = 0x20;
        if (call.callGuest(8, 0x1f1250, 0x1f1fa8)) // GetExchangeItemList
            return;
    L1f1fa8:
        r[19] = r[2];
    L1f1fac:
        if (r[19].ud[0] != 0)
            goto L1f1fcc;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d450;
        if (call.callGuest(8, 0x104698, 0x1f1fc4)) // printf
            return;
    L1f1fc4:
        goto L1f2000;
    L1f1fcc:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
        if (call.callGuest(8, 0x1d0dd0, 0x1f1fd8)) // GetCommonItemInfo
            return;
    L1f1fd8:
        if (r[2].ud[0] == 0)
            goto L1f2000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
        r[4].ud[0] = sx(r[2].uw[0] + 0x64);
        r[3].ud[0] = sx(r[20].uw[0] << 2);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = 0x1da69b0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[4].uw[0];
        r[19].ud[0] = sx(r[19].uw[0] + 0x4);
    L1f2000:
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
    L1f2004:
        r[2].ud[0] = sd(r[20].ud[0]) < 5 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1f1f6c))
                return;
            goto L1f1f6c;
        }
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da698c) = r[2].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        r[5].ud[0] = 0xc8;
        if (call.callGuest(8, 0x150550, 0x1f2030)) // ClsMes::MakeMesWin
            return;
    L1f2030:
        goto L1f23b8;
    L1f2038:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x5000;
        if (call.callGuest(8, 0x12b870, 0x1f204c)) // CGamePad::Down
            return;
    L1f204c:
        if (r[2].ud[0] == 0)
            goto L1f208c;
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a2)));
        if (r[2].ud[0] == 0)
            goto L1f2074;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a2) = static_cast<uint16_t>(0);
        goto L1f2080;
    L1f2074:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a2) = static_cast<uint16_t>(r[2].uw[0]);
    L1f2080:
        r[4] = {};
        if (call.callGuest(8, 0x22cef0, 0x1f208c)) // ComMenuSePlay
            return;
    L1f208c:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x1f20a0)) // CGamePad::Down
            return;
    L1f20a0:
        if (r[2].ud[0] == 0)
            goto L1f2248;
        r[5].ud[0] = 1;
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        if (call.callGuest(8, 0x1f1250, 0x1f20bc)) // GetExchangeItemList
            return;
    L1f20bc:
        r[19] = r[2];
        r[2] = r[5];
        if (r[17].ud[0] != r[2].ud[0])
            goto L1f20ec;
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        if (r[2].ud[0] != r[18].ud[0])
            goto L1f20ec;
        r[4].ud[0] = 0x20;
        if (call.callGuest(8, 0x1f1250, 0x1f20e8)) // GetExchangeItemList
            return;
    L1f20e8:
        r[19] = r[2];
    L1f20ec:
        if (r[19].ud[0] != 0)
            goto L1f2108;
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1f2100)) // ComMenuSePlay
            return;
    L1f2100:
        goto L1f23b8;
    L1f2108:
        r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x2)));
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, 0x1d90398));
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1f2124;
        r[5] = {};
    L1f2124:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a2)));
        if (r[2].ud[0] != 0)
            goto L1f21fc;
        if (r[5].ud[0] == 0)
            goto L1f21e8;
        r[4].ud[0] = 0x9a;
        if (call.callGuest(8, 0x22cef0, 0x1f2148)) // ComMenuSePlay
            return;
    L1f2148:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x1f2154)) // CSaveData::GetDngStatus
            return;
    L1f2154:
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
        r[4] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x1be060, 0x1f2168)) // CDngStatusData::GetItem
            return;
    L1f2168:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, 0x1d90398));
        r[2].ud[0] = sx(r[2].uw[0] - r[20].uw[0]);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d90398) = r[2].uw[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
        r[2].ud[0] = 0x116;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1f21c8;
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x1f1290, 0x1f2198)) // SetAlreadyGetMardanWeapon
            return;
    L1f2198:
        if (call.callGuest(8, 0x1f1370, 0x1f21a0)) // ClearFishMardanGarayanNum
            return;
    L1f21a0:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a8)));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a8) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a4) = static_cast<uint16_t>(r[2].uw[0]);
    L1f21c8:
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(word(call, 0x1d90398));
        if (sd(r[2].ud[0]) >= 0)
            goto L1f2208;
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d90398) = 0;
        goto L1f2208;
    L1f21e8:
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1f21f4)) // ComMenuSePlay
            return;
    L1f21f4:
        goto L1f2208;
    L1f21fc:
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1f2208)) // ComMenuSePlay
            return;
    L1f2208:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a8)));
        r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7e);
        r[1].ud[0] = 0x1d90000;
        word(call, 0x1d9039c) = r[2].uw[0];
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a6) = static_cast<uint16_t>(r[2].uw[0]);
        goto L1f227c;
    L1f2248:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x1f225c)) // CGamePad::Down
            return;
    L1f225c:
        if (r[2].ud[0] == 0)
            goto L1f227c;
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1f2270)) // ComMenuSePlay
            return;
    L1f2270:
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a6) = static_cast<uint16_t>(r[2].uw[0]);
    L1f227c:
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        if (call.callGuest(8, 0x1f1250, 0x1f228c)) // GetExchangeItemList
            return;
    L1f228c:
        r[19] = r[2];
        r[2].ud[0] = 1;
        if (r[17].ud[0] != r[2].ud[0])
            goto L1f22bc;
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d903a4)));
        if (r[2].ud[0] != r[18].ud[0])
            goto L1f22bc;
        r[4].ud[0] = 0x20;
        if (call.callGuest(8, 0x1f1250, 0x1f22b8)) // GetExchangeItemList
            return;
    L1f22b8:
        r[19] = r[2];
    L1f22bc:
        if (r[19].ud[0] == 0)
            goto L1f23b8;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
        if (call.callGuest(8, 0x1d0dd0, 0x1f22d0)) // GetCommonItemInfo
            return;
    L1f22d0:
        if (r[2].ud[0] == 0)
            goto L1f23b8;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1da224c));
        r[2].ud[0] = 0xca;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1f2318;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1da2270));
        r[2].ud[0] = sx(r[4].uw[0] + 0x64);
        if (r[3].ud[0] != r[2].ud[0])
            goto L1f2318;
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1da2298));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x2)));
        if (r[3].ud[0] == r[2].ud[0])
            goto L1f23b8;
    L1f2318:
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da224c) = r[2].uw[0];
        r[2].ud[0] = sx(r[4].uw[0] + 0x64);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da2270) = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x2)));
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da2298) = r[2].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        r[5].ud[0] = 0xca;
        if (call.callGuest(8, 0x150550, 0x1f2350)) // ClsMes::MakeMesWin
            return;
    L1f2350:
        goto L1f23b8;
    L1f2358:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x60;
        if (call.callGuest(8, 0x12b870, 0x1f236c)) // CGamePad::Down
            return;
    L1f236c:
        if (r[2].ud[0] == 0)
            goto L1f238c;
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1d90000;
        half(call, 0x1d903a6) = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = 2;
        if (call.callGuest(8, 0x22cef0, 0x1f238c)) // ComMenuSePlay
            return;
    L1f238c:
        r[1].ud[0] = 0x1da0000;
        r[3].ud[0] = sx(word(call, 0x1da224c));
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, 0x1d90396)));
        r[5].ud[0] = sx(r[2].uw[0] + 0xcb);
        if (r[3].ud[0] == r[5].ud[0])
            goto L1f23b8;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da0b90;
        if (call.callGuest(8, 0x150550, 0x1f23b8)) // ClsMes::MakeMesWin
            return;
    L1f23b8:
        r[2].ud[0] = sx(gpWord(call, -0x6908));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        gpWord(call, -0x6908) = r[2].uw[0];
        r[3].ud[0] = sx(gpWord(call, -0x6908));
        r[2].ud[0] = 0x66f0000;
        r[2].ud[0] = r[2].ud[0] | 0xf300;
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1f23e0;
        gpWord(call, -0x6908) = 0;
    L1f23e0:
        r[2] = r[16];
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1f1880, 0x1f18b4, 0x1f18bc, 0x1f18cc, 0x1f1948, 0x1f19ec, 0x1f1a30, 0x1f1aa4, 0x1f1b34, 0x1f1c10,
               0x1f1c20, 0x1f1c4c, 0x1f1c64, 0x1f1c94, 0x1f1ca8, 0x1f1cbc, 0x1f1cd0, 0x1f1d10, 0x1f1d3c, 0x1f1d90,
               0x1f1db0, 0x1f1e10, 0x1f1e88, 0x1f1eb8, 0x1f1f00, 0x1f1f1c, 0x1f1f44, 0x1f1f5c, 0x1f1fa8, 0x1f1fc4,
               0x1f1fd8, 0x1f1f6c, 0x1f2030, 0x1f204c, 0x1f208c, 0x1f20a0, 0x1f20bc, 0x1f20e8, 0x1f2100, 0x1f2148,
               0x1f2154, 0x1f2168, 0x1f2198, 0x1f21a0, 0x1f21f4, 0x1f2208, 0x1f225c, 0x1f2270, 0x1f228c, 0x1f22b8,
               0x1f22d0, 0x1f2350, 0x1f236c, 0x1f238c, 0x1f23b8);

    // int CMemoryCardAccess::LoadFromMc(int): a save read from the card into the save data (its version checked).
    DC_ROUTINE(0x216240, "LoadFromMc__17CMemoryCardAccessFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x2162a8: goto L2162a8;
        case 0x2162bc: goto L2162bc;
        case 0x2162d0: goto L2162d0;
        case 0x2162e8: goto L2162e8;
        case 0x216320: goto L216320;
        case 0x216384: goto L216384;
        case 0x21639c: goto L21639c;
        case 0x2163d8: goto L2163d8;
        case 0x216440: goto L216440;
        case 0x21647c: goto L21647c;
        case 0x2164d4: goto L2164d4;
        case 0x2164e4: goto L2164e4;
        case 0x2164f8: goto L2164f8;
        case 0x216518: goto L216518;
        case 0x216594: goto L216594;
        case 0x216538: goto L216538;
        case 0x2165dc: goto L2165dc;
        case 0x2165fc: goto L2165fc;
        case 0x216608: goto L216608;
        default: break;
        }
        call.open(0x120, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xc4));
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto L216468;
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto L2163c4;
        r[4].ud[0] = 1;
        if (r[3].ud[0] == r[4].ud[0])
            goto L216310;
        if (r[3].ud[0] == 0)
            goto L216298;
        goto L21662c;
    L216298:
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5].ud[0] = sx(r[19].uw[0] + 0x5c);
        if (call.callGuest(8, 0x105568, 0x2162a8)) // strcpy
            return;
    L2162a8:
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29e6a8;
        if (call.callGuest(8, 0x1052f0, 0x2162bc)) // strcat
            return;
    L2162bc:
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5] = r[4];
        r[6] = r[18];
        if (call.callGuest(8, 0x105058, 0x2162d0)) // sprintf
            return;
    L2162d0:
        r[4].ud[0] = sx(word(call, r[19].uw[0]));
        r[5].ud[0] = 1;
        r[6].ud[0] = sx(call.sp() + 0x50);
        r[7] = r[5];
        if (call.callGuest(8, 0x11e218, 0x2162e8)) // sceMcOpen
            return;
    L2162e8:
        if (r[2].ud[0] != 0)
            goto L216304;
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc4));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[19].uw[0] + 0xc4) = r[2].uw[0];
        goto L21662c;
    L216304:
        r[2].ud[0] = sx(0xffffffff);
        goto L216630;
    L216310:
        r[5].ud[0] = sx(call.sp() + 0x11c);
        r[6].ud[0] = sx(call.sp() + 0x118);
        if (call.callGuest(8, 0x11e700, 0x216320)) // sceMcSync
            return;
    L216320:
        if (r[2].ud[0] == 0)
            goto L21662c;
        r[3].ud[0] = sx(word(call, call.sp() + 0x11c));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
            goto L21634c;
        if (r[3].ud[0] != r[2].ud[0])
            goto L216358;
        r[2].ud[0] = sx(word(call, call.sp() + 0x118));
        if (sd(r[2].ud[0]) >= 0)
            goto L216358;
    L21634c:
        r[2].ud[0] = sx(0xffffffff);
        goto L216630;
    L216358:
        r[2].ud[0] = sx(word(call, call.sp() + 0x118));
        word(call, r[19].uw[0] + 0xc8) = r[2].uw[0];
        r[2].ud[0] = 0x10000;
        r[2].ud[0] = r[2].ud[0] | 0x36a7;
        word(call, r[19].uw[0] + 0xe8) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xe8));
        r[6].ud[0] = sx(r[2].uw[0] + 0x40);
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0xd8));
        r[5] = {};
        if (call.callGuest(8, 0x103568, 0x216384)) // memset
            return;
    L216384:
        word(call, r[19].uw[0] + 0xe4) = 0;
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0xc8));
        r[5].ud[0] = sx(word(call, r[19].uw[0] + 0xd8));
        r[6].ud[0] = sx(word(call, r[19].uw[0] + 0xe8));
        if (call.callGuest(8, 0x11e4e8, 0x21639c)) // sceMcRead
            return;
    L21639c:
        if (r[2].ud[0] != 0)
            goto L2163b8;
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc4));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[19].uw[0] + 0xc4) = r[2].uw[0];
        goto L21662c;
    L2163b8:
        r[2].ud[0] = sx(0xffffffff);
        goto L216630;
    L2163c4:
        r[4].ud[0] = 1;
        r[5].ud[0] = sx(call.sp() + 0x11c);
        r[6].ud[0] = sx(call.sp() + 0x118);
        if (call.callGuest(8, 0x11e700, 0x2163d8)) // sceMcSync
            return;
    L2163d8:
        if (r[2].ud[0] == 0)
            goto L21662c;
        r[3].ud[0] = sx(word(call, call.sp() + 0x11c));
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
            goto L216404;
        if (r[3].ud[0] != r[2].ud[0])
            goto L216410;
        r[2].ud[0] = sx(word(call, call.sp() + 0x118));
        if (sd(r[2].ud[0]) >= 0)
            goto L216410;
    L216404:
        r[2].ud[0] = sx(0xffffffff);
        goto L216630;
    L216410:
        r[3].ud[0] = sx(word(call, r[19].uw[0] + 0xe4));
        r[2].ud[0] = sx(word(call, call.sp() + 0x118));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, r[19].uw[0] + 0xe4) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, r[19].uw[0] + 0xe4));
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xe8));
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L21662c;
        r[4].ud[0] = sx(word(call, r[19].uw[0] + 0xc8));
        if (call.callGuest(8, 0x11e338, 0x216440)) // sceMcClose
            return;
    L216440:
        if (r[2].ud[0] != 0)
            goto L21645c;
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc4));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[19].uw[0] + 0xc4) = r[2].uw[0];
        goto L21662c;
    L21645c:
        r[2].ud[0] = sx(0xffffffff);
        goto L216630;
    L216468:
        r[4].ud[0] = 1;
        r[5].ud[0] = sx(call.sp() + 0x11c);
        r[6].ud[0] = sx(call.sp() + 0x118);
        if (call.callGuest(8, 0x11e700, 0x21647c)) // sceMcSync
            return;
    L21647c:
        if (r[2].ud[0] == 0)
            goto L21662c;
        r[3].ud[0] = sx(word(call, call.sp() + 0x11c));
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
            goto L2164a8;
        if (r[3].ud[0] != r[2].ud[0])
            goto L2164b4;
        r[2].ud[0] = sx(word(call, call.sp() + 0x118));
        if (sd(r[2].ud[0]) >= 0)
            goto L2164b4;
    L2164a8:
        r[2].ud[0] = sx(0xffffffff);
        goto L216630;
    L2164b4:
        r[16].ud[0] = 1;
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xd8));
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x31c0;
        r[17].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[4] = r[19];
        if (call.callGuest(8, 0x213de0, 0x2164d4)) // CMemoryCardAccess::GetVersion
            return;
    L2164d4:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5] = r[2];
        if (call.callGuest(8, 0x105568, 0x2164e4)) // strcpy
            return;
    L2164e4:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5] = r[17];
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x2164f8)) // memcpy
            return;
    L2164f8:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.sp() + 0xf0)));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.sp() + 0xd0)));
        if (r[3].ud[0] != r[2].ud[0])
            goto L2165c8;
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x105420, 0x216518)) // strcmp
            return;
    L216518:
        if (r[2].ud[0] != 0)
            goto L2165dc;
        r[4].ud[0] = sx(r[17].uw[0] + 0x20);
        r[17].ud[0] = sx(word(call, r[19].uw[0] + 0xd8));
        r[5] = {};
        r[6] = {};
        goto L2165ac;
    L216538:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[17].uw[0])));
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[5].ud[0] = r[2].ud[0] << 56;
        r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 56);
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        r[3].ud[0] = r[6].ud[0] & 0x3f;
        if (sd(r[6].ud[0]) >= 0)
            goto L216564;
        if (r[3].ud[0] == 0)
            goto L216564;
        r[3].ud[0] = sx(r[3].uw[0] - 0x40);
    L216564:
        r[2].ud[0] = 0x3f;
        if (r[3].ud[0] != r[2].ud[0])
            goto L2165a8;
        r[3].ud[0] = r[5].ud[0] << 56;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        if (r[3].ud[0] == r[2].ud[0])
            goto L2165a0;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29e830;
        if (call.callGuest(8, 0x104698, 0x216594)) // printf
            return;
    L216594:
        r[16] = {};
        goto L2165dc;
    L2165a0:
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        r[5] = {};
    L2165a8:
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L2165ac:
        r[2].ud[0] = 0x10000;
        r[2].ud[0] = r[2].ud[0] | 0x31c0;
        r[2].ud[0] = r[6].ud[0] < r[2].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x216538))
                return;
            goto L216538;
        }
        goto L2165dc;
    L2165c8:
        r[16] = {};
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29e848;
        if (call.callGuest(8, 0x104698, 0x2165dc)) // printf
            return;
    L2165dc:
        if (r[16].ud[0] == 0)
            goto L216614;
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = sx(word(call, r[19].uw[0] + 0xd8));
        r[2].ud[0] = 0x10000;
        r[6].ud[0] = r[2].ud[0] | 0x31c0;
        if (call.callGuest(8, 0x1033b0, 0x2165fc)) // memcpy
            return;
    L2165fc:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x216608)) // CSaveData::GetConfigData
            return;
    L216608:
        word(call, r[2].uw[0] + 0x44) = r[18].uw[0];
        goto L216620;
    L216614:
        r[2].ud[0] = sx(0xffffffff);
        goto L216630;
    L216620:
        r[2].ud[0] = 1;
        goto L216630;
    L21662c:
        r[2] = {};
    L216630:
        call.close(0x120, saves);
    }
    DC_RESUMES(0x216240, 0x2162a8, 0x2162bc, 0x2162d0, 0x2162e8, 0x216320, 0x216384, 0x21639c, 0x2163d8, 0x216440,
               0x21647c, 0x2164d4, 0x2164e4, 0x2164f8, 0x216518, 0x216594, 0x216538, 0x2165dc, 0x2165fc, 0x216608);

    // void InitSaveFileInfoTbl(): the save files' table cleared.
    DC_ROUTINE(0x2134c0, "InitSaveFileInfoTbl__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2134fc: goto L2134fc;
        case 0x2134dc: goto L2134dc;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = {};
        goto L213510;
    L2134dc:
        r[17].ud[0] = sx(r[16].uw[0] << 6);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = 0x1d9ef80;
        r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[5] = {};
        r[6].ud[0] = 0x40;
        if (call.callGuest(8, 0x103568, 0x2134fc)) // memset
            return;
    L2134fc:
        r[3].ud[0] = 0x1da0000;
        r[3].ud[0] = 0x1d9efa0;
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        byte(call, r[3].uw[0]) = static_cast<uint8_t>(0);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L213510:
        r[3].ud[0] = sd(r[16].ud[0]) < 99 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2134dc))
                return;
            goto L2134dc;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x2134c0, 0x2134fc, 0x2134dc);

    // int SaveEnableCheck(): whether a save can be made (a card, room on it).
    DC_ROUTINE(0x223ac0, "SaveEnableCheck__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x223ae8: goto L223ae8;
        case 0x223b2c: goto L223b2c;
        case 0x223b3c: goto L223b3c;
        case 0x223b7c: goto L223b7c;
        case 0x223bb4: goto L223bb4;
        case 0x223bc4: goto L223bc4;
        case 0x223b10: goto L223b10;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        if (call.callGuest(8, 0x213750, 0x223ae8)) // CMemoryCardAccess::InitForMC
            return;
    L223ae8:
        if (r[2].ud[0] == 0)
            goto L223afc;
        r[2] = {};
        goto L223c40;
    L223afc:
        r[16] = {};
        r[17] = {};
        r[18] = {};
        goto L223c04;
    L223b10:
        r[1].ud[0] = 0x1db0000;
        word(call, 0x1da8280) = r[18].uw[0];
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        r[5] = {};
        if (call.callGuest(8, 0x213b90, 0x223b2c)) // CMemoryCardAccess::SetFuncNo
            return;
    L223b2c:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        if (call.callGuest(8, 0x213bf0, 0x223b3c)) // CMemoryCardAccess::Step
            return;
    L223b3c:
        if (r[2].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x223b2c))
                return;
            goto L223b2c;
        }
        if (sd(r[2].ud[0]) < 0)
            goto L223c00;
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(word(call, 0x1da8280));
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = 0x1da8280;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[19].ud[0] = sx(r[2].uw[0] + 0x4d4);
        r[4] = r[19];
        if (call.callGuest(8, 0x216d50, 0x223b7c)) // McCheckMCPs2
            return;
    L223b7c:
        if (r[2].ud[0] == 0)
            goto L223c00;
        r[16].ud[0] = 1;
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
        if (r[2].ud[0] != 0)
            goto L223ba0;
        r[2] = r[16];
        goto L223c40;
    L223ba0:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        r[5].ud[0] = 2;
        if (call.callGuest(8, 0x213b90, 0x223bb4)) // CMemoryCardAccess::SetFuncNo
            return;
    L223bb4:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        if (call.callGuest(8, 0x213bf0, 0x223bc4)) // CMemoryCardAccess::Step
            return;
    L223bc4:
        if (r[2].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x223bb4))
                return;
            goto L223bb4;
        }
        if (sd(r[2].ud[0]) < 0)
            goto L223c00;
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x10));
        if (r[2].ud[0] == 0)
            goto L223bec;
        r[2].ud[0] = 1;
        goto L223c40;
    L223bec:
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x18));
        r[1].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L223c00;
        r[17] = r[2];
    L223c00:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L223c04:
        r[2].ud[0] = sd(r[18].ud[0]) < 2 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x223b10))
                return;
            goto L223b10;
        }
        if (r[16].ud[0] != 0)
            goto L223c24;
        r[2] = {};
        goto L223c40;
    L223c24:
        r[1].ud[0] = sd(r[17].ud[0]) < 400 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L223c3c;
        r[2].ud[0] = sx(0xffffffff);
        goto L223c40;
    L223c3c:
        r[2].ud[0] = 1;
    L223c40:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x223ac0, 0x223ae8, 0x223b2c, 0x223b3c, 0x223b7c, 0x223bb4, 0x223bc4, 0x223b10);
}
