// The save data's users (CSaveData through its pointer at 0x2A250C): the Mardan sword and the fishing records, the
// game flags the menus check, the dungeon status's items (check, get, add, lose), the NPCs' talk, the Atla tips and
// messages, the characters' names, the town editor's load and save, the menus' cursors on exit, the default weapon.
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
        // The game's CSaveData * (0x2A250C, .sdata: save_data at 0x1CD4140; written by nothing, so it stays).
        constexpr int16_t kSaveData = -0x72e4;
    }

    // int GetMardanGareyanFlag(): the Mardan sword's flag (a word of the save data).
    DC_ROUTINE(0x1f1270, "GetMardanGareyanFlag__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[2].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5] = r[17];
        r[6] = {};
        if (call.callGuest(8, 0x158800, 0x22bc74)) // CSaveData::VisitMap
            return;
    L22bc74:
        if (r[2].ud[0] != 0)
            goto L22bc98;
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x1581e0, 0x225558)) // CSaveData::GetDngStatus
            return;
    L225558:
        r[16] = r[2];
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5].ud[0] = sx(gpWord(call, -0x72d8));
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
        r[2].ud[0] = sx(gpWord(call, -0x72d8));
        r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L177cc8;
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d19bf0;
        r[5].ud[0] = sx(gpWord(call, -0x6fe0));
        r[6].ud[0] = sx(gpWord(call, kSaveData));
        r[7] = {};
        if (call.callGuest(8, 0x19a3f0, 0x177cb4)) // CEditPartsInfo::Load
            return;
    L177cb4:
        r[4].ud[0] = sx(gpWord(call, -0x6f18));
        r[5].ud[0] = sx(gpWord(call, -0x6fe0));
        r[6].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x1a4e10, 0x177cc8)) // CEditGround::Load
            return;
    L177cc8:
        if (call.callGuest(8, 0x17ddb0, 0x177cd0)) // EditPartsObjectOnOff
            return;
    L177cd0:
        r[4].ud[0] = sx(gpWord(call, -0x6f18));
        if (call.callGuest(8, 0x1a2c10, 0x177cdc)) // CEditGround::MakePartsBox
            return;
    L177cdc:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[3].ud[0] = sx(gpWord(call, -0x72d8));
        r[1].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L177c3c;
        if (sd(r[3].ud[0]) < 0)
            goto L177c3c;
        r[4].ud[0] = sx(gpWord(call, -0x6f18));
        r[5].ud[0] = sx(gpWord(call, -0x6fe0));
        r[6].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x1a4c90, 0x177c24)) // CEditGround::Save
            return;
    L177c24:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d19bf0;
        r[5].ud[0] = sx(gpWord(call, -0x6fe0));
        r[6].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x19a2c0, 0x177c3c)) // CEditPartsInfo::Save
            return;
    L177c3c:
        r[3].ud[0] = sx(gpWord(call, -0x6fa0));
        if (r[3].ud[0] == 0)
            goto L177c64;
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x40));
        if (r[3].ud[0] != 0)
            goto L177c64;
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
        r[4].ud[0] = sx(gpWord(call, kSaveData));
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
}
