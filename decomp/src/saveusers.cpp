// The save data's users (CSaveData through its pointer, world.h: saveDataPtr): the Mardan sword and the fishing
// records, the game flags the menus check, the dungeon status's items (check, get, add, lose), the NPCs' talk, the Atla
// tips and messages, the characters' names, the town editor's load and save, the menus' cursors on exit, the default
// weapon.
#include "dc/decomp/ps2float.h"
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
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x1f1270, 0x1f13c8)) // GetMardanGareyanFlag
                return;
        L1f13c8:
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = 1;
            }
            else
            {
                r[2].ud[0] = 2;
            }
        }
        else
        {
            r[3].ud[0] = 1;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2] = {};
                goto L1f1400;
            }
        }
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
        if (sd(r[6].ud[0]) < 0)
        {
            r[6] = {};
        }
        r[1].ud[0] = sd(r[6].ud[0]) < 10001 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[6].ud[0] = 0x2710;
        }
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
        commonMenuMes1(call.ram).anchorMode = r[2].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        r[1].ud[0] = 0x1d90000;
        r[5].ud[0] = sx(world().fishMenu.word08);
        if (call.callGuest(8, 0x157d80, 0x1f2d58)) // CSaveData::SetFishingPoint
            return;
    L1f2d58:
        r[1].ud[0] = 0x1d90000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.textureBlock));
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
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[16].ud[0] = 1;
            r[17] = {};
            goto L20eb38;
        L20eb18:
            r[5].ud[0] = sx(r[17].uw[0] + 0xe6);
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x158200, 0x20eb28)) // CSaveData::GetGameFlag
                return;
        L20eb28:
            if (r[2].ud[0] == 0)
            {
                r[16] = {};
            }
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
        }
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
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[16] = {};
            r[4] = r[2];
            r[5].ud[0] = 0xfd;
            if (call.callGuest(8, 0x1bd940, 0x2335a0)) // CDngStatusData::SearchItemIndexNo
                return;
        L2335a0:
            if (sd(r[2].ud[0]) >= 0)
            {
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            }
            r[2] = r[16];
        }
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
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(r[16].uw[0] - 0x28);
            if (sd(r[3].ud[0]) >= 0)
                goto L2185e8;
        }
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
        if (r[4].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(EditChipAttachment, chipNo, call.ram, r[4].uw[0]));
            r[1].ud[0] = sd(r[2].ud[0]) < 40 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[6].ud[0] = sx(DC_FIELD(EditChipAttachment, npcNo, call.ram, r[4].uw[0]));
                if (sd(r[6].ud[0]) >= 0)
                {
                    r[1].ud[0] = 0x1db0000;
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
                    r[4].ud[0] = sx(world().saveDataPtr);
                    if (call.callGuest(8, 0x1580d0, 0x218928)) // CSaveData::GetGrdNPCData
                        return;
                L218928:
                    r[2].ud[0] = sx(word(call, r[2].uw[0]));
                    r[2].ud[0] = r[2].ud[0] & 0x2;
                    if (r[2].ud[0] == 0)
                    {
                        r[16] = {};
                    }
                }
            }
        }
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
        if (sd(r[16].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[16].ud[0]) < 100 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L218cfc;
        }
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
        if (r[17].ud[0] != r[2].ud[0])
        {
        }
        else
        {
            r[5].ud[0] = 1;
            if (r[16].ud[0] == r[5].ud[0])
            {
                r[4].ud[0] = sx(world().saveDataPtr);
                if (call.callGuest(8, 0x158320, 0x218d50)) // CSaveData::GetGameIntFlag
                    return;
            L218d50:
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1c);
                    r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                }
            }
        }
        r[2].ud[0] = sd(r[16].ud[0]) < 40 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[18].ud[0] = sx(r[18].uw[0] + 0x28);
        }
        r[2].ud[0] = sd(r[16].ud[0]) < 80 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[18].ud[0] = sx(r[18].uw[0] + 0x28);
        }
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
        if (r[2].ud[0] != 0)
        {
        L22bc98:
            r[16].ud[0] = sx(r[17].uw[0] + 0x3);
        }
        else
        {
            r[17].ud[0] = sx(r[17].uw[0] - 0x1);
        L22bca8:
            if (sd(r[17].ud[0]) >= 0)
            {
                if (call.checkpoint(32, 0x22bc60))
                    return;
                goto L22bc60;
            }
        }
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = 5;
        r[6] = {};
        if (call.callGuest(8, 0x158870, 0x22bcc4)) // CSaveData::QuestDungeon
            return;
    L22bcc4:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = 8;
        }
        r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L22bce8;
        r[1].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L22bce8:
            r[16].ud[0] = 8;
        }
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
        if (sd(r[5].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L23ce0c;
        }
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
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x23ce24))
                    return;
                goto L23ce24;
            }
        }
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
        if (sd(r[5].ud[0]) < 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L14cc50;
            }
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
            if (r[3].ud[0] == 0)
            {
                r[2] = r[4];
                goto L14cc50;
            }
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
        }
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
        if (sd(r[2].ud[0]) >= 0)
        {
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x1bd940, 0x1732b8)) // CDngStatusData::SearchItemIndexNo
                return;
        L1732b8:
        }
        else
        {
            r[2].ud[0] = sx(0xffffffff);
        }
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
        if (sd(r[2].ud[0]) >= 0)
        {
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x1bdd40, 0x173328)) // CDngStatusData::CheckItemGet
                return;
        L173328:
        }
        else
        {
            r[2] = {};
        }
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
        if (sd(r[20].ud[0]) < 0)
        {
            r[20].ud[0] = 1;
        }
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
        if (sd(r[17].ud[0]) >= 0)
        {
            r[18] = {};
            goto L173144;
        L173108:
            if (sd(r[19].ud[0]) > 0)
            {
                r[4] = r[16];
                r[5] = r[17];
                r[6] = r[19];
                if (call.callGuest(8, 0x1be060, 0x173124)) // CDngStatusData::GetItem
                    return;
            L173124:
            }
            else
            {
                r[4] = r[16];
                r[5] = r[17];
                r[6] = {};
                if (call.callGuest(8, 0x1be060, 0x173140)) // CDngStatusData::GetItem
                    return;
            }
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
        }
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
        if (sd(r[2].ud[0]) < 0)
        {
            r[2] = {};
        }
        r[1].ud[0] = sd(r[2].ud[0]) < 101 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x64;
        }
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
        if (sd(r[2].ud[0]) >= 0)
        {
            r[18].ud[0] = 1;
        }
        r[4] = r[17];
        r[5] = r[19];
        if (call.callGuest(8, 0x23f890, 0x22559c)) // CStockItem::SearchItem
            return;
    L22559c:
        if (r[2].ud[0] != 0)
        {
            r[18].ud[0] = 1;
        }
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
        if (r[2].ud[0] != r[4].ud[0])
        {
            r[3].ud[0] = sx(r[2].uw[0] + 0x1);
            if (r[3].ud[0] != r[4].ud[0])
                goto L20c038;
        }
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
        if (r[16].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x1581e0, 0x225ac4)) // CSaveData::GetDngStatus
                return;
        L225ac4:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29ee50;
                if (call.callGuest(8, 0x104698, 0x225adc)) // printf
                    return;
            L225adc:
                goto L225b40;
            }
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
            if (r[4].ud[0] == 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29ee70;
                if (call.callGuest(8, 0x104698, 0x225b28)) // printf
                    return;
            L225b28:
                goto L225b40;
            }
            r[5] = r[16];
            r[6] = {};
            if (call.callGuest(8, 0x225b60, 0x225b40)) // WeaponAllValueSet
                return;
        }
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
        if (r[2].ud[0] != 0)
        {
            half(call, r[2].uw[0] + 0x4) = static_cast<uint16_t>(0);
            half(call, r[2].uw[0] + 0x6) = static_cast<uint16_t>(0);
            half(call, r[2].uw[0] + 0x8) = static_cast<uint16_t>(0);
        }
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
        if (r[2].ud[0] != 0)
        {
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
        }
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
        if (sd(r[6].ud[0]) <= 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = sx(world().saveDataPtr);
            r[5].ud[0] = sx(world().mapNo);
            if (call.callGuest(8, 0x158440, 0x1780c4)) // CSaveData::SetMapFlag
                return;
        }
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
        if (r[1].ud[0] != 0)
        {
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
        }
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
        world().editNowTime = f[0];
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
        if (r[1].ud[0] != 0)
        {
            if (sd(r[3].ud[0]) >= 0)
            {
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
            }
        }
    L177c3c:
        r[3].ud[0] = sx(world().editMapList);
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(EditMapInfo, timeStop, call.ram, r[3].uw[0]));
            if (r[3].ud[0] == 0)
            {
                r[4].ud[0] = sx(world().saveDataPtr);
                f[12] = world().editNowTime;
                if (call.callGuest(8, 0x157bc0, 0x177c64)) // CSaveData::SetNowTime
                    return;
            }
        }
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
        commonMenuMes3(call.ram).maxRows = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).shiftPunct = 0;
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).cellW = r[2].uw[0];
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).fitToText = 0;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).anchorMode = r[2].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b40, 0x202468)) // CSaveData::GetMenuCursor
            return;
    L202468:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(itemMenuMode(call.ram).boardCursor);
            half(call, r[2].uw[0] + 0x2) = static_cast<uint16_t>(r[3].uw[0]);
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(itemMenuMode(call.ram).mode));
            half(call, r[2].uw[0] + 0x16) = static_cast<uint16_t>(r[3].uw[0]);
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(itemMenuMode(call.ram).itemCategory);
            half(call, r[2].uw[0] + 0x2a) = static_cast<uint16_t>(r[3].uw[0]);
        }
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
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(menuAtoraSel(call.ram).page);
            half(call, r[2].uw[0] + 0x1c) = static_cast<uint16_t>(r[3].uw[0]);
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(menuAtoraSel(call.ram).page);
            r[3].ud[0] = 1;
            if (r[4].ud[0] != r[3].ud[0])
            {
                if (r[4].ud[0] != 0)
                {
                    goto L21a900;
                }
                r[1].ud[0] = 0x1db0000;
                r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
            }
            else
            {
                r[1].ud[0] = 0x1db0000;
                r[16].ud[0] = sx(menuAtoraSel(call.ram).row);
            }
        L21a900:
            half(call, r[2].uw[0] + 0x8) = static_cast<uint16_t>(r[16].uw[0]);
        }
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da2350;
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = sx(menuAtoraSel(call.ram).savedMesBuff);
        if (call.callGuest(8, 0x14da00, 0x21a91c)) // ClsMes::SetBuff
            return;
    L21a91c:
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).anchorMode = r[2].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da3b10;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x14da60, 0x21a93c)) // ClsMes::Preset
            return;
    L21a93c:
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).shiftPunct = 0;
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
        if (r[4].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d90000;
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(shopMenu(call.ram).shopId));
            r[3].ud[0] = 1;
            if (r[5].ud[0] == r[3].ud[0])
            {
                r[5].ud[0] = 0xc8;
                if (call.callGuest(8, 0x158200, 0x1eb9c4)) // CSaveData::GetGameFlag
                    return;
            L1eb9c4:
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(world().saveDataPtr);
                    if (call.callGuest(8, 0x1581e0, 0x1eb9d8)) // CSaveData::GetDngStatus
                        return;
                L1eb9d8:
                    r[4] = r[2];
                    if (r[4].ud[0] != 0)
                    {
                        r[5].ud[0] = 5;
                        if (call.callGuest(8, 0x1bd940, 0x1eb9f0)) // CDngStatusData::SearchItemIndexNo
                            return;
                    L1eb9f0:
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            r[4].ud[0] = sx(world().saveDataPtr);
                            r[5].ud[0] = 0xc8;
                            r[6].ud[0] = 1;
                            if (call.callGuest(8, 0x158280, 0x1eba0c)) // CSaveData::SetGameFlag
                                return;
                        }
                    }
                }
            }
        }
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
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8280;
            r[5] = {};
            if (call.callGuest(8, 0x213b90, 0x2218dc)) // CMemoryCardAccess::SetFuncNo
                return;
        L2218dc:
            r[1].ud[0] = 0x1db0000;
            r[16].ud[0] = sx(world().saveMenu.slot);
            r[1].ud[0] = 0x1db0000;
            mcAccess(call.ram).savedSlot = r[16].uw[0];
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x157b30, 0x2218f8)) // CSaveData::GetConfigData
                return;
        L2218f8:
            word(call, r[2].uw[0] + 0x44) = r[16].uw[0];
            r[2].ud[0] = 0xa;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x22cef0, 0x221914)) // ComMenuSePlay
                return;
        L221914:
            r[2].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x221934)) // CGamePad::Down
                return;
        L221934:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 7;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x221954)) // ComMenuSePlay
                    return;
            L221954:
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.timer = 0;
                r[2].ud[0] = 1;
                goto L22196c;
            }
            r[2].ud[0] = 1;
        }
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
        if (r[4].ud[0] != 0)
        {
            r[3].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x23c7e8))
                    return;
                goto L23c7e8;
            }
        }
        r[1].ud[0] = 0x1db0000;
        world().nameSelect.length = static_cast<uint16_t>(r[5].uw[0]);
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
        if (sd(r[19].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sd(r[19].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L14e6e0;
            }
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
            if (r[2].ud[0] == 0)
            {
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
            }
            else
            {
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
            }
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
        }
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
        if (sd(r[5].ud[0]) < 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L14cd58;
            }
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
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = r[17].ud[0] << 48;
                r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 48);
                goto L14cd58;
            }
            r[4].ud[0] = sx(r[2].uw[0] - 0x1);
            if (call.callGuest(8, 0x14ca60, 0x14ccf8)) // NameRegistCodeJtoE
                return;
        L14ccf8:
            r[3].ud[0] = sd(r[2].ud[0]) < -768 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[2].ud[0]) < -610 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4] = r[19];
                    r[5] = r[2];
                    if (call.callGuest(8, 0x14cb30, 0x14cd20)) // ClsMes::GetGaijiW
                        return;
                L14cd20:
                    r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    r[17].ud[0] = r[2].ud[0] << 48;
                    r[17].ud[0] = static_cast<uint64_t>(sd(r[17].ud[0]) >> 48);
                    goto L14cd44;
                }
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_FIELD(ClsMes, cellW, call.ram, r[19].uw[0]))));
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
        }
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
        if (r[2].ud[0] != 0)
        {
            f[1] = gpWord(call, -0x7f60);
        }
        else
        {
            f[1] = gpWord(call, -0x7f84);
        }
        r[4].ud[0] = 0x15;
        r[1].ud[0] = 0x1d20000;
        editMes1(call.ram).maxCols = r[4].uw[0];
        r[3].ud[0] = 4;
        r[1].ud[0] = 0x1d20000;
        editMes1(call.ram).maxRows = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        editMes1(call.ram).textSpeed = f[1];
        r[1].ud[0] = 0x1d20000;
        editMes1(call.ram).textSpeedNormal = f[1];
        r[2].ud[0] = 0x1a;
        r[1].ud[0] = 0x1d20000;
        editMes1(call.ram).fontTexture = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        editMes1(call.ram).frameStyle = 0;
        r[1].ud[0] = 0x1d20000;
        editMes1(call.ram).endCursor = 0;
        r[5].ud[0] = 1;
        r[1].ud[0] = 0x1d20000;
        editMes1(call.ram).centerText = r[5].uw[0];
        f[0] = gpWord(call, -0x7f80);
        r[1].ud[0] = 0x1d20000;
        editMes1(call.ram).fadeStep = f[0];
        r[1].ud[0] = 0x1d20000;
        editMes1(call.ram).endCursor = r[5].uw[0];
        r[1].ud[0] = 0x1d20000;
        editEventMes1(call.ram).maxCols = r[4].uw[0];
        r[1].ud[0] = 0x1d20000;
        editEventMes1(call.ram).maxRows = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        editEventMes1(call.ram).textSpeed = f[1];
        r[1].ud[0] = 0x1d20000;
        editEventMes1(call.ram).textSpeedNormal = f[1];
        r[1].ud[0] = 0x1d20000;
        editEventMes1(call.ram).fontTexture = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        editEventMes1(call.ram).frameStyle = 0;
        r[1].ud[0] = 0x1d20000;
        editEventMes1(call.ram).endCursor = 0;
        r[1].ud[0] = 0x1d20000;
        editEventMes1(call.ram).centerText = r[5].uw[0];
        r[1].ud[0] = 0x1d20000;
        editEventMes1(call.ram).fadeStep = f[0];
        r[1].ud[0] = 0x1d20000;
        editEventMes1(call.ram).endCursor = r[5].uw[0];
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d22c10;
        if (call.callGuest(8, 0x14da60, 0x1782c8)) // ClsMes::Preset
            return;
    L1782c8:
        r[1].ud[0] = 0x1d20000;
        editSystemMes(call.ram).balloon = 0;
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1d20000;
        editSystemMes(call.ram).fitToText = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        editSystemMes(call.ram).textSpeed = 0;
        r[1].ud[0] = 0x1d20000;
        editSystemMes(call.ram).textSpeedNormal = 0;
        r[1].ud[0] = 0x1d20000;
        editSystemMes(call.ram).endCursor = 0;
        r[2].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x1d20000;
        editSystemMes(call.ram).fadeStep = r[2].uw[0];
        r[2].ud[0] = 0x1a;
        r[1].ud[0] = 0x1d20000;
        editSystemMes(call.ram).maxCols = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        editSystemMes(call.ram).maxRows = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        editSystemMes(call.ram).centerText = 0;
        r[2].ud[0] = 3;
        r[1].ud[0] = 0x1d20000;
        editSystemMes(call.ram).frameStyle = r[2].uw[0];
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d21450;
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x14da60, 0x17833c)) // ClsMes::Preset
            return;
    L17833c:
        r[3].ud[0] = 0x1a;
        r[1].ud[0] = 0x1d20000;
        editNameMes(call.ram).fontTexture = r[3].uw[0];
        r[3].ud[0] = 4;
        r[1].ud[0] = 0x1d20000;
        editNameMes(call.ram).maxRows = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        editNameMes(call.ram).balloon = 0;
        r[1].ud[0] = 0x1d20000;
        editNameMes(call.ram).fitToText = 0;
        r[3].ud[0] = 3;
        r[1].ud[0] = 0x1d20000;
        editNameMes(call.ram).frameStyle = r[3].uw[0];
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
        if (r[19].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x1581e0, 0x210218)) // CSaveData::GetDngStatus
                return;
        L210218:
            r[16] = r[2];
            if (r[16].ud[0] == 0)
            {
                r[2] = {};
                goto L2102b4;
            }
            r[17] = {};
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[19].uw[0])));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
            }
            else
            {
                r[4] = r[18];
                if (call.callGuest(8, 0x1d0f50, 0x210258)) // GetWeaponData
                    return;
            L210258:
                if (r[2].ud[0] != 0)
                {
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
                    if (r[18].ud[0] == r[2].ud[0])
                    {
                        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                    }
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                L2102a4:
                    r[2].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x210280))
                            return;
                        goto L210280;
                    }
                }
            }
            r[2] = r[17];
        }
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
        if (r[17].ud[0] != r[4].ud[0])
        {
            r[4].ud[0] = 1;
            if (r[17].ud[0] != r[4].ud[0])
            {
                if (r[17].ud[0] != 0)
                {
                    goto L232470;
                }
                r[6].ud[0] = sx(r[2].uw[0] + 0x4360);
                r[4] = {};
                goto L232310;
            L2322f0:
                r[2].ud[0] = sx(r[4].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xe)));
                r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                }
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
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x8)));
                    r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                }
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
            }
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
            if (r[4].ud[0] == 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                r[4].ud[0] = 0xa;
                if (r[6].ud[0] == r[4].ud[0])
                {
                    if (r[16].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(r[5].uw[0] + 0x1);
                        word(call, r[16].uw[0]) = r[4].uw[0];
                    }
                }
            }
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
        }
        else
        {
            r[5].ud[0] = sx(r[2].uw[0] + 0x504);
            r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
            r[4] = {};
            goto L232448;
        L232428:
            r[2].ud[0] = sx(r[4].uw[0] << 5);
            r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
            r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L232448:
            r[2].ud[0] = sd(r[4].ud[0]) < 43 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x232428))
                    return;
                goto L232428;
            }
            if (r[16].ud[0] != 0)
            {
                r[1].ud[0] = sd(r[3].ud[0]) < 41 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = 1;
                    word(call, r[16].uw[0]) = r[2].uw[0];
                }
            }
        }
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
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sd(r[17].ud[0]) < 132 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L225f98;
        }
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
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sd(r[17].ud[0]) < 132 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L225fec;
        }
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
        if (sd(r[2].ud[0]) <= 0)
        {
            r[2].ud[0] = 1;
            r[18].ud[0] = r[2].ud[0] << 48;
            r[18].ud[0] = static_cast<uint64_t>(sd(r[18].ud[0]) >> 48);
        }
        r[2].ud[0] = r[18].ud[0] << 48;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 48);
        r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 3;
            r[18].ud[0] = r[2].ud[0] << 48;
            r[18].ud[0] = static_cast<uint64_t>(sd(r[18].ud[0]) >> 48);
        }
        r[2].ud[0] = sd(r[17].ud[0]) < 91 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[17].ud[0]) < 95 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[17].uw[0] << 1);
                r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] - 0xae)));
                r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                half(call, r[3].uw[0] - 0xae) = static_cast<uint16_t>(r[2].uw[0]);
            }
        }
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
        if (r[1].ud[0] != 0)
        {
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
        }
        else
        {
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x1581a0, 0x22aab0)) // CSaveData::GetElemData
                return;
        L22aab0:
            r[5] = {};
            goto L22aae0;
        L22aabc:
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
            r[3].ud[0] = sx(r[20].uw[0] - 0x28);
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[16].ud[0] = 1;
            }
            else
            {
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
            }
            if (r[16].ud[0] == 0)
            {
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
                if (sd(r[5].ud[0]) >= 0)
                {
                    r[3].ud[0] = sx(r[20].uw[0] - 0x28);
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[3].ud[0] = sx(r[4].uw[0] << 1);
                        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xa)));
                        if (r[3].ud[0] != 0)
                        {
                            r[16].ud[0] = 1;
                        }
                    }
                }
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
            }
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
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[4] = r[20];
            r[5].ud[0] = sx(word(call, r[16].uw[0]));
            if (call.callGuest(8, 0x158e00, 0x218df8)) // GetEditAtraPartsData
                return;
        L218df8:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L218f70;
            }
            if (r[19].ud[0] != 0)
            {
                goto L218e94;
            }
            r[6].ud[0] = sx(word(call, r[16].uw[0]));
            if (sd(r[6].ud[0]) < 0)
            {
                r[17].ud[0] = sx(0xfffffc18);
            }
            else
            {
                r[3].ud[0] = sx(r[20].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = 2;
                if (r[20].ud[0] != r[2].ud[0])
                {
                    goto L218f6c;
                }
                r[5].ud[0] = 1;
                if (r[6].ud[0] == r[5].ud[0])
                {
                    r[4].ud[0] = sx(world().saveDataPtr);
                    if (call.callGuest(8, 0x158320, 0x218e7c)) // CSaveData::GetGameIntFlag
                        return;
                L218e7c:
                    if (sd(r[2].ud[0]) > 0)
                    {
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
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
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
                        if (r[2].ud[0] == 0)
                        {
                            r[17].ud[0] = sx(r[17].uw[0] + 0x28);
                        }
                        r[3].ud[0] = sx(r[19].uw[0] << 5);
                        r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xc));
                        if (r[2].ud[0] == 0)
                        {
                            r[17].ud[0] = sx(r[17].uw[0] + 0x3c);
                        }
                        r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] << 5);
                            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2c));
                            if (r[2].ud[0] == 0)
                                goto L218f68;
                        }
                        if (call.callGuest(8, 0x2188e0, 0x218f60)) // AtraTipCanDisplay
                            return;
                    L218f60:
                        if (r[2].ud[0] == 0)
                        {
                        L218f68:
                            r[17].ud[0] = sx(0xfffffcec);
                        }
                    }
                }
            }
        L218f6c:
            r[2] = r[17];
        }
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
        f[0] = iconAutoGetSlotX(call.ram).slot2X;
        dword(call, r[3].uw[0]) = r[2].ud[0];
        word(call, r[3].uw[0] + 0x8) = f[0];
        r[18] = {};
        goto L238328;
    L238230:
        r[2].ud[0] = sx(r[18].uw[0] << 4);
        r[4].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[6].ud[0] = sx(r[4].uw[0] + 0x8);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x8)));
        if (sd(r[2].ud[0]) > 0)
        {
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
            if (sd(r[2].ud[0]) <= 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
                half(call, r[7].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                half(call, r[3].uw[0] + 0x8) = static_cast<uint16_t>(r[16].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0xc)));
                r[2].ud[0] = sx(r[5].uw[0] + r[17].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x74ec) = r[3].uw[0];
            }
            else
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x8)));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                half(call, r[3].uw[0] + 0x8) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[5].ud[0] = sx(0xffffffff);
            r[6].ud[0] = 0x10;
            if (call.callGuest(8, 0x103568, 0x238324)) // memset
                return;
        }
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
        r[19].ud[0] = sx(DC_FIELD(CMenuItemStep, pendingSteps, call.ram, r[4].uw[0]));
        if (sd(r[19].ud[0]) > 0)
        {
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
            DC_FIELD(CMenuItemStep, half0E, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
            r[17] = {};
            goto L2358ec;
        L235784:
            r[3].ud[0] = sx(r[17].uw[0] << 1);
            r[7].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
            r[6].ud[0] = sx(r[7].uw[0] + 0xe);
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0xe)));
            r[7].ud[0] = 0xf5;
            if (r[8].ud[0] != r[7].ud[0])
            {
                r[7].ud[0] = 0xf6;
                if (r[8].ud[0] != r[7].ud[0])
                {
                    r[7].ud[0] = 0xf7;
                    if (r[8].ud[0] != r[7].ud[0])
                        goto L2358e8;
                }
            }
            r[7].ud[0] = 0x290000;
            r[7].ud[0] = 0x295830;
            r[8].ud[0] = sx(call.sp() + 0x200);
            lq(call.ram, r[7].uw[0], &r[7]);
            sq(call.ram, r[8].uw[0], &r[7]);
            r[7].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[7].uw[0]);
            if (r[7].ud[0] == 0)
            {
                call.ctx->pc = 0x2357dc; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[9].ud[0] = call.ctx->lo;
            if (r[9].ud[0] != 0)
            {
                r[7].ud[0] = sx(r[17].uw[0] << 2);
                r[8].ud[0] = sx(r[7].uw[0] + call.sp());
                r[7].ud[0] = sx(word(call, r[8].uw[0] + 0x5c));
                r[7].ud[0] = sx(r[7].uw[0] + 0x64);
                word(call, r[8].uw[0] + 0x5c) = r[7].uw[0];
            }
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[18].uw[0])));
            r[7].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[7].uw[0]);
            if (r[7].ud[0] == 0)
            {
                call.ctx->pc = 0x235814; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[7].ud[0] = call.ctx->lo;
            if (r[9].ud[0] != r[7].ud[0])
            {
                r[7].ud[0] = sx(r[17].uw[0] << 2);
                r[8].ud[0] = sx(r[7].uw[0] + call.sp());
                r[7].ud[0] = sx(word(call, r[8].uw[0] + 0x84));
                r[7].ud[0] = sx(r[7].uw[0] + 0x64);
                word(call, r[8].uw[0] + 0x84) = r[7].uw[0];
            }
            r[7].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[7].uw[0]);
            r[9].ud[0] = call.ctx->hi;
            if (r[9].ud[0] != 0)
            {
                r[7].ud[0] = sx(r[17].uw[0] << 2);
                r[8].ud[0] = sx(r[7].uw[0] + call.sp());
                r[7].ud[0] = sx(word(call, r[8].uw[0] + 0x6c));
                r[7].ud[0] = sx(r[7].uw[0] + 0x64);
                word(call, r[8].uw[0] + 0x6c) = r[7].uw[0];
            }
            r[7].ud[0] = 4;
            if (r[9].ud[0] != r[7].ud[0])
            {
                r[7].ud[0] = sx(r[17].uw[0] << 2);
                r[8].ud[0] = sx(r[7].uw[0] + call.sp());
                r[7].ud[0] = sx(word(call, r[8].uw[0] + 0x74));
                r[7].ud[0] = sx(r[7].uw[0] + 0x64);
                word(call, r[8].uw[0] + 0x74) = r[7].uw[0];
            }
            r[7].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
            r[20].ud[0] = sx(r[7].uw[0] + 0xdc);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0xdc)));
            r[3].ud[0] = sx(r[3].uw[0] - r[19].uw[0]);
            half(call, r[7].uw[0] + 0xdc) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0xdc)));
            if (sd(r[3].ud[0]) <= 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                half(call, r[6].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
                r[3].ud[0] = sd(r[7].ud[0]) < 248 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = sx(0xffffffff);
                    half(call, r[6].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                    goto L2358e8;
                }
                r[4] = r[7];
                if (call.callGuest(8, 0x1d0e80, 0x2358e0)) // GetItemData
                    return;
            L2358e0:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xa)));
                half(call, r[20].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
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
            if (r[6].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = sx(r[17].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                r[3].ud[0] = sx(r[2].uw[0] + 0x70);
                r[2].ud[0] = sx(word(call, r[3].uw[0]));
                r[1].ud[0] = sd(r[2].ud[0]) < 101 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = 0x64;
                    word(call, r[3].uw[0]) = r[2].uw[0];
                }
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
                if (sd(r[3].ud[0]) <= 0)
                {
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[21].uw[0])));
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    half(call, r[21].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                }
            }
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
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMenuItemStep, half0E, call.ram, r[16].uw[0])));
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x10)));
            r[3].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                DC_FIELD(CMenuItemStep, half0A, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            DC_FIELD(CMenuItemStep, pendingSteps, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(CMenuItemStep, frames, call.ram, r[16].uw[0]) = 0;
        }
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
        r[3].ud[0] = sx(DC_FIELD(CHitValue, active, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(CHitValue, kind, call.ram, r[19].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = sx(world().saveDataPtr);
                if (call.callGuest(8, 0x157b30, 0x1b65a4)) // CSaveData::GetConfigData
                    return;
            L1b65a4:
                r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x24));
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                    goto L1b6830;
            }
            r[3].ud[0] = sx(DC_FIELD(CHitValue, kind, call.ram, r[19].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] != r[2].ud[0])
                    goto L1b65e8;
            }
            r[4].ud[0] = sx(world().saveDataPtr);
            if (call.callGuest(8, 0x157b30, 0x1b65d8)) // CSaveData::GetConfigData
                return;
        L1b65d8:
            r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
            r[3].ud[0] = 1;
            if (r[4].ud[0] != r[3].ud[0])
            {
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
                r[2].ud[0] = sx(DC_FIELD(CHitValue, frame, call.ram, r[19].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                    if (call.callGuest(8, 0x121830, 0x1b6644)) // sceVu0CopyVector
                        return;
                L1b6644:
                    f[1] = word(call, call.sp() + 0x60);
                    f[0] = DC_FIELD(CHitValue, posX, call.ram, r[19].uw[0]);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0x60) = f[0];
                    f[1] = DC_FIELD(CHitValue, posY, call.ram, r[19].uw[0]);
                    f[0] = word(call, call.sp() + 0x64);
                    f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                    word(call, call.sp() + 0x64) = f[0];
                    f[1] = DC_FIELD(CHitValue, posZ, call.ram, r[19].uw[0]);
                    f[0] = word(call, call.sp() + 0x68);
                    f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                    word(call, call.sp() + 0x68) = f[0];
                    r[2].ud[0] = 0x3f800000;
                    word(call, call.sp() + 0x6c) = r[2].uw[0];
                }
                else
                {
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[5] = r[19];
                    if (call.callGuest(8, 0x121830, 0x1b6694)) // sceVu0CopyVector
                        return;
                }
            L1b6694:
                r[4].ud[0] = sx(call.sp() + 0x50);
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[6] = {};
                if (call.callGuest(8, 0x12e4e0, 0x1b66a8)) // MGRotTransPers2D
                    return;
            L1b66a8:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(DC_FIELD(CHitValue, digit0, call.ram, r[19].uw[0]));
                    r[3].ud[0] = sx(0xfffffffe);
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        f[12] = DC_FIELD(CHitValue, digitRise0, call.ram, r[19].uw[0]);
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
                        f[12] = DC_FIELD(CHitValue, alpha, call.ram, r[19].uw[0]);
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
                    }
                    r[17] = {};
                    goto L1b6824;
                L1b675c:
                    r[3].ud[0] = sx(r[17].uw[0] << 2);
                    r[5].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
                    r[18].ud[0] = sx(r[5].uw[0] + 0x28);
                    r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x28));
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[4].ud[0] != r[3].ud[0])
                    {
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
                        r[8].ud[0] = sx(DC_FIELD(CHitValue, digitHeight, call.ram, r[19].uw[0]));
                        r[9].ud[0] = sx(DC_FIELD(CHitValue, digitWidth, call.ram, r[19].uw[0]));
                        r[7].ud[0] = sx(DC_FIELD(CHitValue, digitV, call.ram, r[19].uw[0]));
                        r[3].ud[0] = sx(word(call, r[18].uw[0]));
                        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[9].uw[0]);
                        r[3].ud[0] = sx(DC_FIELD(CHitValue, digitU, call.ram, r[19].uw[0]));
                        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                        word(call, call.sp() + 0xa0) = r[3].uw[0];
                        word(call, call.sp() + 0xa4) = r[7].uw[0];
                        word(call, call.sp() + 0xa8) = r[9].uw[0];
                        word(call, call.sp() + 0xac) = r[8].uw[0];
                        r[6].ud[0] = sx(DC_FIELD(CHitValue, digitHeight, call.ram, r[19].uw[0]));
                        r[7].ud[0] = sx(DC_FIELD(CHitValue, digitWidth, call.ram, r[19].uw[0]));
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
                        f[12] = DC_FIELD(CHitValue, alpha, call.ram, r[19].uw[0]);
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
                    }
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
                }
            }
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
        if (r[6].ud[0] != 0)
        {
        }
        else
        {
            r[6].ud[0] = sx(world().readBuffer);
        }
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
        if (sd(r[2].ud[0]) <= 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).helpOff = r[18].uw[0];
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).textureBlock = static_cast<uint16_t>(r[17].uw[0]);
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(optionMenu(call.ram).helpOff);
            if (r[2].ud[0] != 0)
            {
            }
            else
            {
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
            }
        L21e59c:
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).loaded = static_cast<uint16_t>(0);
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).mode = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).timer = 0;
            r[4].ud[0] = 0xa;
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).cursor = r[4].uw[0];
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(optionMenu(call.ram).cursor);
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
            optionMenu(call.ram).cursorX = f[0];
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(optionMenu(call.ram).cursor);
            r[2].ud[0] = sx(r[2].uw[0] - 0xa);
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
            if (r[4].ud[0] == 0)
            {
                call.ctx->pc = 0x21e620; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[3].ud[0] = call.ctx->lo;
            r[2].ud[0] = sx(r[3].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + 0x5a);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).cursorY = f[0];
            r[2].ud[0] = 0x43080000;
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).tableX = r[2].uw[0];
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
            optionMenu(call.ram).menuCursorFlag = r[2].uw[0];
            r[3].ud[0] = sx(w.menuOptionConfig);
            r[2].ud[0] = sx(DC_FIELD(CSaveData, vibration, call.ram, r[3].uw[0]));
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).vibration = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CSaveData, messageSpeed, call.ram, r[3].uw[0]));
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).messageSpeed = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CSaveData, soundMode, call.ram, r[3].uw[0]));
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).soundMode = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CSaveData, clockOption, call.ram, r[3].uw[0]));
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).clockOption = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CSaveData, daySpeed, call.ram, r[3].uw[0]));
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).daySpeed = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x433c));
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).minimapMode = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CSaveData, damageNumbersB, call.ram, r[3].uw[0]));
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).damageNumbersB = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CSaveData, damageNumbersA, call.ram, r[3].uw[0]));
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).damageNumbersA = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CSaveData, targetLife, call.ram, r[3].uw[0]));
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).targetLife = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CSaveData, monsterNames, call.ram, r[3].uw[0]));
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).monsterNames = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CSaveData, depthOfField, call.ram, r[3].uw[0]));
            r[1].ud[0] = 0x1db0000;
            optionMenu(call.ram).depthOfField = r[2].uw[0];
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
        }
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
        r[2].ud[0] = sx(optionMenu(call.ram).helpOff);
        if (r[2].ud[0] == 0)
        {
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
        }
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
        r[3].ud[0] = sx(optionMenu(call.ram).menuCursorFlag);
        half(call, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        if (r[3].ud[0] != 0)
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x158ae0, 0x21e82c)) // CMenuCursor::InitPos
                return;
        }
    L21e82c:
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(optionMenu(call.ram).vibration);
        r[2].ud[0] = sx(w.menuOptionConfig);
        DC_FIELD(CSaveData, vibration, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(optionMenu(call.ram).messageSpeed);
        r[2].ud[0] = sx(w.menuOptionConfig);
        DC_FIELD(CSaveData, messageSpeed, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(optionMenu(call.ram).soundMode);
        r[2].ud[0] = sx(w.menuOptionConfig);
        DC_FIELD(CSaveData, soundMode, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(w.menuOptionConfig);
        r[3].ud[0] = sx(DC_FIELD(CSaveData, soundMode, call.ram, r[2].uw[0]));
        r[5] = {};
        r[2].ud[0] = 1;
        if (r[3].ud[0] == 0) r[5].ud[0] = r[2].ud[0];
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        if (call.callGuest(8, 0x146990, 0x21e87c)) // CSound::SetStereoMode
            return;
    L21e87c:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(optionMenu(call.ram).clockOption);
        r[3].ud[0] = sx(w.menuOptionConfig);
        DC_FIELD(CSaveData, clockOption, call.ram, r[3].uw[0]) = r[4].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(optionMenu(call.ram).daySpeed);
        r[3].ud[0] = sx(w.menuOptionConfig);
        DC_FIELD(CSaveData, daySpeed, call.ram, r[3].uw[0]) = r[4].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(optionMenu(call.ram).minimapMode);
        word(call, r[16].uw[0] + 0x433c) = r[3].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(optionMenu(call.ram).damageNumbersB);
        r[3].ud[0] = sx(w.menuOptionConfig);
        DC_FIELD(CSaveData, damageNumbersB, call.ram, r[3].uw[0]) = r[4].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(optionMenu(call.ram).damageNumbersA);
        r[3].ud[0] = sx(w.menuOptionConfig);
        DC_FIELD(CSaveData, damageNumbersA, call.ram, r[3].uw[0]) = r[4].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(optionMenu(call.ram).targetLife);
        r[3].ud[0] = sx(w.menuOptionConfig);
        DC_FIELD(CSaveData, targetLife, call.ram, r[3].uw[0]) = r[4].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(optionMenu(call.ram).monsterNames);
        r[3].ud[0] = sx(w.menuOptionConfig);
        DC_FIELD(CSaveData, monsterNames, call.ram, r[3].uw[0]) = r[4].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(optionMenu(call.ram).depthOfField);
        r[3].ud[0] = sx(w.menuOptionConfig);
        DC_FIELD(CSaveData, depthOfField, call.ram, r[3].uw[0]) = r[4].uw[0];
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
        commonMenuMes2(call.ram).fitToText = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).numberZero = 0;
        r[5].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).numberSigned = r[5].uw[0];
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).anchorMode = r[3].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(world().saveMenu.mode);
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
            goto L21fe8c;
        if (r[4].ud[0] != r[5].ud[0])
        {
            if (r[4].ud[0] != 0)
            {
                goto L21feac;
            }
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
            r[3].ud[0] = sx(world().saveMenu.newFile);
            if (r[3].ud[0] != 0)
            {
                r[4].ud[0] = sx(world().saveDataPtr);
                if (call.callGuest(8, 0x157b30, 0x21fe48)) // CSaveData::GetConfigData
                    return;
            L21fe48:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x14));
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
                        r[5] = {};
                        if (call.callGuest(8, 0x146990, 0x21fe6c)) // CSound::SetStereoMode
                            return;
                    L21fe6c:
                        goto L21feac;
                    }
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
                }
            }
        }
    L21feac:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).cursorOnly = 0;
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
        r[2].ud[0] = sx(edMenuBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edMenuBuffer(call.ram).base);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.buffer = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(world().fishMenu.buffer);
        if (call.callGuest(8, 0x22bc00, 0x1f1458)) // MenuCalcBufAlignment
            return;
    L1f1458:
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.buffer = r[2].uw[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.textureBlock = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0x4)));
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.half02 = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.half10 = static_cast<uint16_t>(r[16].uw[0]);
        if (call.callGuest(8, 0x13ecc0, 0x1f1488)) // StartReadBG
            return;
    L1f1488:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d400;
        r[1].ud[0] = 0x1d90000;
        r[5].ud[0] = sx(world().fishMenu.buffer);
        if (call.callGuest(8, 0x22bab0, 0x1f14a0)) // LoadFileBGMenuData
            return;
    L1f14a0:
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(world().fishMenu.buffer);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + 0x10);
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.buffer = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = sx(world().fishMenu.buffer);
        if (call.callGuest(8, 0x22bc00, 0x1f14d0)) // MenuCalcBufAlignment
            return;
    L1f14d0:
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.buffer = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.loaded = static_cast<uint16_t>(0);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.half12 = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.half14 = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.half18 = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.half16 = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.word20 = 0;
        r[4].ud[0] = sx(world().saveDataPtr);
        r[2].ud[0] = sx(DC_FIELD(CSaveData, fishingPoints, call.ram, r[4].uw[0]));
        r[1].ud[0] = 0x1d90000;
        world().fishMenu.word08 = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(world().fishMenu.word08);
        if (sd(r[2].ud[0]) < 0)
        {
            r[5] = {};
            if (call.callGuest(8, 0x157d80, 0x1f1538)) // CSaveData::SetFishingPoint
                return;
        L1f1538:
            r[2].ud[0] = sx(world().saveDataPtr);
            r[2].ud[0] = sx(DC_FIELD(CSaveData, fishingPoints, call.ram, r[2].uw[0]));
            r[1].ud[0] = 0x1d90000;
            world().fishMenu.word08 = r[2].uw[0];
        }
        r[1].ud[0] = 0x1d90000;
        r[2].ud[0] = sx(world().fishMenu.word08);
        r[1].ud[0] = sd(r[2].ud[0]) < 10000 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x270f;
            r[1].ud[0] = 0x1d90000;
            world().fishMenu.word08 = r[2].uw[0];
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29d160;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1f1584)) // CTextureManager::GetTexture
            return;
    L1f1584:
        world().stayTexture = r[2].uw[0];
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
        r[3].ud[0] = sx(mcAccess(call.ram).slot);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = 0x1da8280;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x4d4);
        r[1].ud[0] = 0x1db0000;
        world().saveMenu.message = 0;
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4d4));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29eb90;
            if (call.callGuest(8, 0x104698, 0x2212c0)) // printf
                return;
        L2212c0:
            r[2].ud[0] = 0xe;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.message = r[2].uw[0];
            r[2].ud[0] = 3;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(mcAccess(call.ram).slot);
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.slot = r[2].uw[0];
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
            r[3].ud[0] = 2;
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29eba0;
                if (call.callGuest(8, 0x104698, 0x221314)) // printf
                    return;
            L221314:
                r[2].ud[0] = 0xe;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.message = r[2].uw[0];
                r[2].ud[0] = 3;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(mcAccess(call.ram).slot);
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.slot = r[2].uw[0];
                r[2] = {};
                goto L221498;
            }
            r[1].ud[0] = 0x1db0000;
            r[5].ud[0] = sx(world().saveMenu.word1C);
            r[2].ud[0] = 1;
            if (r[5].ud[0] != r[2].ud[0])
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(world().saveMenu.mode);
                if (r[2].ud[0] != r[3].ud[0])
                    goto L2213a8;
            }
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
                if (r[2].ud[0] != 0)
                    goto L2213a8;
            }
            r[2].ud[0] = 0xc;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.message = r[2].uw[0];
            r[2].ud[0] = 0xe;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 1;
            goto L221498;
        L2213a8:
            r[2].ud[0] = 2;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x10));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x18));
                    r[1].ud[0] = sd(r[2].ud[0]) < 400 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x8));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 0xa;
                            r[1].ud[0] = 0x1db0000;
                            world().saveMenu.message = r[2].uw[0];
                            r[2].ud[0] = 0xe;
                            r[1].ud[0] = 0x1db0000;
                            world().saveMenu.step = r[2].uw[0];
                            r[2].ud[0] = 1;
                            goto L221498;
                        }
                    }
                }
            }
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(world().saveMenu.mode);
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x17;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
            }
            else
            {
                r[2].ud[0] = 1;
                if (r[5].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 6;
                    r[1].ud[0] = 0x1db0000;
                    world().saveMenu.step = r[2].uw[0];
                    r[2].ud[0] = 0x1db0000;
                    r[4].ud[0] = 0x1da8280;
                    r[5].ud[0] = 0xd;
                    if (call.callGuest(8, 0x213b90, 0x221454)) // CMemoryCardAccess::SetFuncNo
                        return;
                L221454:
                    goto L221494;
                }
                r[2].ud[0] = 0x1db0000;
                r[4].ud[0] = 0x1da8280;
                r[5].ud[0] = 4;
                if (call.callGuest(8, 0x213b90, 0x221470)) // CMemoryCardAccess::SetFuncNo
                    return;
            L221470:
                r[2].ud[0] = 7;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[4].ud[0] = sx(world().saveDataPtr);
                if (call.callGuest(8, 0x157b30, 0x221488)) // CSaveData::GetConfigData
                    return;
            L221488:
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x44));
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.slot = r[2].uw[0];
            }
        L221494:
            r[2].ud[0] = 1;
        }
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
        DC_FIELD(CMemoryCardAccess, saveImage, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, saveImage, call.ram, r[4].uw[0]));
        r[5].ud[0] = sx(world().saveDataPtr);
        r[2].ud[0] = 0x10000;
        r[6].ud[0] = r[2].ud[0] | 0x31c0;
        if (call.callGuest(8, 0x1033b0, 0x213890)) // memcpy
            return;
    L213890:
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, saveImage, call.ram, r[18].uw[0]));
        r[2].ud[0] = 0x1da0000;
        r[5].ud[0] = 0x1da0880;
        if (call.callGuest(8, 0x158940, 0x2138a4)) // CSaveData::ConvertConfig
            return;
    L2138a4:
        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, saveImage, call.ram, r[18].uw[0]));
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x31c0;
        r[16].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[4] = r[16];
        r[5].ud[0] = sx(r[18].uw[0] + 0x1c);
        if (call.callGuest(8, 0x105568, 0x2138c4)) // strcpy
            return;
    L2138c4:
        r[2].ud[0] = sx(r[16].uw[0] + 0x20);
        DC_FIELD(CMemoryCardAccess, checksums, call.ram, r[18].uw[0]) = r[2].uw[0];
        r[16].ud[0] = sx(DC_FIELD(CMemoryCardAccess, saveImage, call.ram, r[18].uw[0]));
        r[17].ud[0] = sx(DC_FIELD(CMemoryCardAccess, checksums, call.ram, r[18].uw[0]));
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
        if (sd(r[5].ud[0]) < 0)
        {
            if (r[4].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[4].uw[0] - 0x40);
            }
        }
        r[3].ud[0] = 0x3f;
        if (r[4].ud[0] == r[3].ud[0])
        {
            byte(call, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            r[6] = {};
        }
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
        DC_FIELD(CMemoryCardAccess, infoBuffer, call.ram, r[18].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, infoBuffer, call.ram, r[18].uw[0]));
        DC_FIELD(CMemoryCardAccess, readBuffer, call.ram, r[18].uw[0]) = r[3].uw[0];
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
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]));
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto L214520;
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[5].ud[0] = 1;
            if (r[3].ud[0] != r[5].ud[0])
            {
                if (r[3].ud[0] != 0)
                {
                    goto L2145b0;
                }
                r[6].ud[0] = sx(r[16].uw[0] + 0x3c);
                r[7] = r[5];
                if (call.callGuest(8, 0x11e218, 0x21438c)) // sceMcOpen
                    return;
            L21438c:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) = r[2].uw[0];
                    goto L2145b0;
                }
                r[2].ud[0] = sx(0xffffffff);
                goto L2145b4;
            }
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
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(word(call, call.sp() + 0x2c));
                if (sd(r[2].ud[0]) < 0)
                {
                L2143f4:
                    r[2].ud[0] = sx(0xffffffff);
                    goto L2145b4;
                }
            }
            r[2].ud[0] = sx(word(call, call.sp() + 0x2c));
            DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 0x40;
            DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]));
            r[6].ud[0] = sx(r[2].uw[0] + 0x40);
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da0880;
            r[5] = {};
            if (call.callGuest(8, 0x103568, 0x21442c)) // memset
                return;
        L21442c:
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            sysConfig(call.ram).lastSave0 = static_cast<uint8_t>(r[2].uw[0]);
            DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]) = 0;
            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
            r[2].ud[0] = 0x1da0000;
            r[5].ud[0] = 0x1da0880;
            r[6].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]));
            if (call.callGuest(8, 0x11e4e8, 0x214454)) // sceMcRead
                return;
        L214454:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) = r[2].uw[0];
                goto L2145b0;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[4].ud[0] = 1;
            r[5].ud[0] = sx(call.sp() + 0x28);
            r[6].ud[0] = sx(call.sp() + 0x2c);
            if (call.callGuest(8, 0x11e700, 0x214490)) // sceMcSync
                return;
        L214490:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(word(call, call.sp() + 0x28));
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L2144bc;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(word(call, call.sp() + 0x2c));
                    if (sd(r[2].ud[0]) < 0)
                    {
                    L2144bc:
                        r[2].ud[0] = sx(0xffffffff);
                        goto L2145b4;
                    }
                }
                r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(word(call, call.sp() + 0x2c));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]) = r[2].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]));
                r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
                    if (call.callGuest(8, 0x11e338, 0x2144f8)) // sceMcClose
                        return;
                L2144f8:
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) = r[2].uw[0];
                        goto L2145b0;
                    }
                    r[2].ud[0] = sx(0xffffffff);
                    goto L2145b4;
                L214520:
                    r[4].ud[0] = 1;
                    r[5].ud[0] = sx(call.sp() + 0x28);
                    r[6].ud[0] = sx(call.sp() + 0x2c);
                    if (call.callGuest(8, 0x11e700, 0x214534)) // sceMcSync
                        return;
                L214534:
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(word(call, call.sp() + 0x28));
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] != r[2].ud[0])
                            goto L214560;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = sx(word(call, call.sp() + 0x2c));
                            if (sd(r[2].ud[0]) < 0)
                            {
                            L214560:
                                r[2].ud[0] = sx(0xffffffff);
                                goto L2145b4;
                            }
                        }
                        r[4].ud[0] = sx(world().saveDataPtr);
                        r[2].ud[0] = 0x1da0000;
                        r[5].ud[0] = 0x1da0880;
                        if (call.callGuest(8, 0x158a00, 0x214580)) // CSaveData::InvertConfig
                            return;
                    L214580:
                        if (r[2].ud[0] != 0)
                        {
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
                        }
                        r[2].ud[0] = 1;
                        goto L2145b4;
                    }
                }
            }
        L2145b0:
            r[2] = {};
        }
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
        if (sd(r[2].ud[0]) <= 0)
        {
            r[2].ud[0] = 1;
        }
        r[18].ud[0] = sx(r[2].uw[0] + 0x19);
        r[19].ud[0] = sx(r[2].uw[0] + 0x16);
        r[2].ud[0] = 1;
        if (r[17].ud[0] == r[2].ud[0])
        {
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        }
        r[1].ud[0] = 0x1d90000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half16));
        r[2].ud[0] = 5;
        if (r[4].ud[0] == r[2].ud[0])
            goto L1f2358;
        r[2].ud[0] = 4;
        if (r[4].ud[0] == r[2].ud[0])
            goto L1f2038;
        r[2].ud[0] = 3;
        if (r[4].ud[0] != r[2].ud[0])
        {
            r[3].ud[0] = 1;
            if (r[4].ud[0] != r[3].ud[0])
            {
                if (r[4].ud[0] != 0)
                {
                    goto L1f23b8;
                }
                if (call.callGuest(8, 0x1f15d0, 0x1f1948)) // FishMenuTextureLoad
                    return;
            L1f1948:
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishMenu.word20);
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.word20 = r[2].uw[0];
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.loaded));
                if (r[2].ud[0] == 0)
                    goto L1f23b8;
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishMenu.word20);
                r[1].ud[0] = sd(r[2].ud[0]) < 33 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    goto L1f23b8;
                r[2].ud[0] = 3;
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.half16 = static_cast<uint16_t>(r[2].uw[0]);
                goto L1f23b8;
            }
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = sx(world().fishMenu.word20);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[1].ud[0] = 0x1d90000;
            world().fishMenu.word20 = r[2].uw[0];
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = sx(world().fishMenu.word20);
            r[1].ud[0] = sd(r[2].ud[0]) < 33 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L1f23b8;
            r[16] = r[3];
        }
        else
        {
            r[1].ud[0] = 0x1d90000;
            r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
            r[1].ud[0] = 0x1d90000;
            r[23].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x200a;
            if (call.callGuest(8, 0x12b870, 0x1f19ec)) // CGamePad::Down
                return;
        L1f19ec:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
                r[2].ud[0] = sx(r[2].uw[0] + 0x5);
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.half18 = static_cast<uint16_t>(r[2].uw[0]);
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                r[2].ud[0] = sx(r[2].uw[0] + 0x5);
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.half14 = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x8005;
            if (call.callGuest(8, 0x12b870, 0x1f1a30)) // CGamePad::Down
                return;
        L1f1a30:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
                r[2].ud[0] = sx(r[2].uw[0] - 0x5);
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.half18 = static_cast<uint16_t>(r[2].uw[0]);
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                r[2].ud[0] = sx(r[2].uw[0] - 0x5);
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.half14 = static_cast<uint16_t>(r[2].uw[0]);
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
                    if (sd(r[2].ud[0]) >= 0)
                        goto L1f1a90;
                }
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.half14 = static_cast<uint16_t>(0);
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.half18 = static_cast<uint16_t>(0);
            }
        L1f1a90:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x1000;
            if (call.callGuest(8, 0x12b870, 0x1f1aa4)) // CGamePad::Down
                return;
        L1f1aa4:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.half14 = static_cast<uint16_t>(r[2].uw[0]);
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                if (sd(r[2].ud[0]) < 0)
                {
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.half14 = static_cast<uint16_t>(0);
                }
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.half18 = static_cast<uint16_t>(r[2].uw[0]);
                }
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
                if (sd(r[2].ud[0]) < 0)
                {
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.half18 = static_cast<uint16_t>(0);
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.half14 = static_cast<uint16_t>(0);
                }
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x4000;
            if (call.callGuest(8, 0x12b870, 0x1f1b34)) // CGamePad::Down
                return;
        L1f1b34:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.half14 = static_cast<uint16_t>(r[2].uw[0]);
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                r[1].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.half14 = static_cast<uint16_t>(r[18].uw[0]);
                }
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                r[2].ud[0] = sx(r[2].uw[0] - 0x4);
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.half18 = static_cast<uint16_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
                    r[1].ud[0] = sd(r[19].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[19].uw[0] - 0x1);
                        r[1].ud[0] = 0x1d90000;
                        world().fishMenu.half18 = static_cast<uint16_t>(r[2].uw[0]);
                    }
                }
            }
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
            r[1].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.half14 = static_cast<uint16_t>(r[18].uw[0]);
            }
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
            r[1].ud[0] = sd(r[19].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[19].uw[0] - 0x1);
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.half18 = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[1].ud[0] = 0x1d90000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
            if (r[20].ud[0] != r[2].ud[0])
            {
                r[4] = {};
                if (call.callGuest(8, 0x22cef0, 0x1f1c10)) // ComMenuSePlay
                    return;
            }
        L1f1c10:
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
            if (call.callGuest(8, 0x1f1250, 0x1f1c20)) // GetExchangeItemList
                return;
        L1f1c20:
            r[19] = r[2];
            r[2].ud[0] = 1;
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                if (r[2].ud[0] == r[18].ud[0])
                {
                    r[4].ud[0] = 0x20;
                    if (call.callGuest(8, 0x1f1250, 0x1f1c4c)) // GetExchangeItemList
                        return;
                L1f1c4c:
                    r[19] = r[2];
                }
            }
            if (r[19].ud[0] != 0)
            {
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                if (call.callGuest(8, 0x1d0dd0, 0x1f1c64)) // GetCommonItemInfo
                    return;
            L1f1c64:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
                    r[5].ud[0] = sx(r[2].uw[0] + 0x1f4);
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(commonMenuMes2(call.ram).mesId);
                    if (r[2].ud[0] != r[5].ud[0])
                    {
                        r[2].ud[0] = 0x1da0000;
                        r[4].ud[0] = 0x1da2350;
                        if (call.callGuest(8, 0x150550, 0x1f1c94)) // ClsMes::MakeMesWin
                            return;
                    }
                }
            }
        L1f1c94:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x1f1ca8)) // CGamePad::Down
                return;
        L1f1ca8:
            if (r[2].ud[0] != 0)
            {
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
                if (r[22].ud[0] != r[2].ud[0])
                {
                    if (r[22].ud[0] != 0)
                    {
                        goto L1f1e4c;
                    }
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
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    }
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
                }
                else
                {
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
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    }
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
                    if (r[2].ud[0] == 0)
                    {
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
                        if (r[2].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                        }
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
                        if (r[2].ud[0] == 0)
                        {
                            r[21].ud[0] = 1;
                        }
                    }
                }
            L1f1e4c:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x2)));
                r[1].ud[0] = 0x1d90000;
                r[2].ud[0] = sx(world().fishMenu.word08);
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 5;
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.half16 = static_cast<uint16_t>(r[2].uw[0]);
                    r[2].ud[0] = 0xe;
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.half06 = static_cast<uint16_t>(r[2].uw[0]);
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x1f1e88)) // ComMenuSePlay
                        return;
                L1f1e88:
                    goto L1f1f44;
                }
                if (r[21].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.half06 = static_cast<uint16_t>(r[22].uw[0]);
                    r[2].ud[0] = 5;
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.half16 = static_cast<uint16_t>(r[2].uw[0]);
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x1f1eb8)) // ComMenuSePlay
                        return;
                L1f1eb8:
                    goto L1f1f44;
                }
                r[4].ud[0] = 1;
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.half12 = static_cast<uint16_t>(r[4].uw[0]);
                r[1].ud[0] = 0x1d90000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half12));
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + 0x102);
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.word0C = r[2].uw[0];
                r[2].ud[0] = 4;
                r[1].ud[0] = 0x1d90000;
                world().fishMenu.half16 = static_cast<uint16_t>(r[2].uw[0]);
                if (call.callGuest(8, 0x22cef0, 0x1f1f00)) // ComMenuSePlay
                    return;
            L1f1f00:
            }
            else
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x20;
                if (call.callGuest(8, 0x12b870, 0x1f1f1c)) // CGamePad::Down
                    return;
            L1f1f1c:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.half16 = static_cast<uint16_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.word20 = 0;
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x1f1f44)) // ComMenuSePlay
                        return;
                }
            }
        L1f1f44:
            r[1].ud[0] = 0x1d90000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
            if (r[23].ud[0] != r[4].ud[0])
            {
                if (call.callGuest(8, 0x1f1250, 0x1f1f5c)) // GetExchangeItemList
                    return;
            L1f1f5c:
                r[19] = r[2];
                r[20] = {};
                goto L1f2004;
            L1f1f6c:
                r[2].ud[0] = 1;
                if (r[17].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1d90000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
                    r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        if (r[3].ud[0] == r[18].ud[0])
                        {
                            r[4].ud[0] = 0x20;
                            if (call.callGuest(8, 0x1f1250, 0x1f1fa8)) // GetExchangeItemList
                                return;
                        L1f1fa8:
                            r[19] = r[2];
                        }
                    }
                }
                if (r[19].ud[0] == 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29d450;
                    if (call.callGuest(8, 0x104698, 0x1f1fc4)) // printf
                        return;
                L1f1fc4:
                }
                else
                {
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                    if (call.callGuest(8, 0x1d0dd0, 0x1f1fd8)) // GetCommonItemInfo
                        return;
                L1f1fd8:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
                        r[4].ud[0] = sx(r[2].uw[0] + 0x64);
                        r[3].ud[0] = sx(r[20].uw[0] << 2);
                        r[2].ud[0] = 0x1da0000;
                        r[2].ud[0] = 0x1da69b0;
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        word(call, r[2].uw[0]) = r[4].uw[0];
                        r[19].ud[0] = sx(r[19].uw[0] + 0x4);
                    }
                }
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
                atoraNameMes(call.ram).mesId = r[2].uw[0];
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
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half12));
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1d90000;
                        world().fishMenu.half12 = static_cast<uint16_t>(0);
                    }
                    else
                    {
                        r[2].ud[0] = 1;
                        r[1].ud[0] = 0x1d90000;
                        world().fishMenu.half12 = static_cast<uint16_t>(r[2].uw[0]);
                    }
                    r[4] = {};
                    if (call.callGuest(8, 0x22cef0, 0x1f208c)) // ComMenuSePlay
                        return;
                }
            L1f208c:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x40;
                if (call.callGuest(8, 0x12b870, 0x1f20a0)) // CGamePad::Down
                    return;
            L1f20a0:
                if (r[2].ud[0] != 0)
                {
                    r[5].ud[0] = 1;
                    r[1].ud[0] = 0x1d90000;
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                    if (call.callGuest(8, 0x1f1250, 0x1f20bc)) // GetExchangeItemList
                        return;
                L1f20bc:
                    r[19] = r[2];
                    r[2] = r[5];
                    if (r[17].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1d90000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                        if (r[2].ud[0] == r[18].ud[0])
                        {
                            r[4].ud[0] = 0x20;
                            if (call.callGuest(8, 0x1f1250, 0x1f20e8)) // GetExchangeItemList
                                return;
                        L1f20e8:
                            r[19] = r[2];
                        }
                    }
                    if (r[19].ud[0] == 0)
                    {
                        r[4].ud[0] = 2;
                        if (call.callGuest(8, 0x22cef0, 0x1f2100)) // ComMenuSePlay
                            return;
                    L1f2100:
                        goto L1f23b8;
                    }
                    r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x2)));
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = sx(world().fishMenu.word08);
                    r[1].ud[0] = sd(r[2].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[5] = {};
                    }
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half12));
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
                    r[2].ud[0] = sx(world().fishMenu.word08);
                    r[2].ud[0] = sx(r[2].uw[0] - r[20].uw[0]);
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.word08 = r[2].uw[0];
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                    r[2].ud[0] = 0x116;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[4].ud[0] = 1;
                        if (call.callGuest(8, 0x1f1290, 0x1f2198)) // SetAlreadyGetMardanWeapon
                            return;
                    L1f2198:
                        if (call.callGuest(8, 0x1f1370, 0x1f21a0)) // ClearFishMardanGarayanNum
                            return;
                    L1f21a0:
                        r[1].ud[0] = 0x1d90000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[1].ud[0] = 0x1d90000;
                        world().fishMenu.half18 = static_cast<uint16_t>(r[2].uw[0]);
                        r[1].ud[0] = 0x1d90000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[1].ud[0] = 0x1d90000;
                        world().fishMenu.half14 = static_cast<uint16_t>(r[2].uw[0]);
                    }
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = sx(world().fishMenu.word08);
                    if (sd(r[2].ud[0]) < 0)
                    {
                        r[1].ud[0] = 0x1d90000;
                        world().fishMenu.word08 = 0;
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
                    }
                L1f2208:
                    r[1].ud[0] = 0x1d90000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half18));
                    r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x7e);
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.word0C = r[2].uw[0];
                    r[2].ud[0] = 3;
                    r[1].ud[0] = 0x1d90000;
                    world().fishMenu.half16 = static_cast<uint16_t>(r[2].uw[0]);
                }
                else
                {
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    r[5].ud[0] = 0x20;
                    if (call.callGuest(8, 0x12b870, 0x1f225c)) // CGamePad::Down
                        return;
                L1f225c:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = 2;
                        if (call.callGuest(8, 0x22cef0, 0x1f2270)) // ComMenuSePlay
                            return;
                    L1f2270:
                        r[2].ud[0] = 3;
                        r[1].ud[0] = 0x1d90000;
                        world().fishMenu.half16 = static_cast<uint16_t>(r[2].uw[0]);
                    }
                }
                r[1].ud[0] = 0x1d90000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                if (call.callGuest(8, 0x1f1250, 0x1f228c)) // GetExchangeItemList
                    return;
            L1f228c:
                r[19] = r[2];
                r[2].ud[0] = 1;
                if (r[17].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1d90000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half14));
                    if (r[2].ud[0] == r[18].ud[0])
                    {
                        r[4].ud[0] = 0x20;
                        if (call.callGuest(8, 0x1f1250, 0x1f22b8)) // GetExchangeItemList
                            return;
                    L1f22b8:
                        r[19] = r[2];
                    }
                }
                if (r[19].ud[0] != 0)
                {
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                    if (call.callGuest(8, 0x1d0dd0, 0x1f22d0)) // GetCommonItemInfo
                        return;
                L1f22d0:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
                        r[1].ud[0] = 0x1da0000;
                        r[3].ud[0] = sx(commonMenuMes1(call.ram).mesId);
                        r[2].ud[0] = 0xca;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[1].ud[0] = 0x1da0000;
                            r[3].ud[0] = sx(commonMenuMes1(call.ram).textVar0);
                            r[2].ud[0] = sx(r[4].uw[0] + 0x64);
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[1].ud[0] = 0x1da0000;
                                r[3].ud[0] = sx(commonMenuMes1(call.ram).number0);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x2)));
                                if (r[3].ud[0] == r[2].ud[0])
                                    goto L1f23b8;
                            }
                        }
                        r[2].ud[0] = sx(0xffffffff);
                        r[1].ud[0] = 0x1da0000;
                        commonMenuMes1(call.ram).mesId = r[2].uw[0];
                        r[2].ud[0] = sx(r[4].uw[0] + 0x64);
                        r[1].ud[0] = 0x1da0000;
                        commonMenuMes1(call.ram).textVar0 = r[2].uw[0];
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x2)));
                        r[1].ud[0] = 0x1da0000;
                        commonMenuMes1(call.ram).number0 = r[2].uw[0];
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
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 3;
                            r[1].ud[0] = 0x1d90000;
                            world().fishMenu.half16 = static_cast<uint16_t>(r[2].uw[0]);
                            r[4].ud[0] = 2;
                            if (call.callGuest(8, 0x22cef0, 0x1f238c)) // ComMenuSePlay
                                return;
                        }
                    L1f238c:
                        r[1].ud[0] = 0x1da0000;
                        r[3].ud[0] = sx(commonMenuMes1(call.ram).mesId);
                        r[1].ud[0] = 0x1d90000;
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half06));
                        r[5].ud[0] = sx(r[2].uw[0] + 0xcb);
                        if (r[3].ud[0] != r[5].ud[0])
                        {
                            r[2].ud[0] = 0x1da0000;
                            r[4].ud[0] = 0x1da0b90;
                            if (call.callGuest(8, 0x150550, 0x1f23b8)) // ClsMes::MakeMesWin
                                return;
                        }
                    }
                }
            }
        }
    L1f23b8:
        r[2].ud[0] = sx(world().cursorVibeCnt);
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        world().cursorVibeCnt = r[2].uw[0];
        r[3].ud[0] = sx(world().cursorVibeCnt);
        r[2].ud[0] = 0x66f0000;
        r[2].ud[0] = r[2].ud[0] | 0xf300;
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            world().cursorVibeCnt = 0;
        }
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
        r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[4].uw[0]));
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[4].ud[0] = 1;
                if (r[3].ud[0] != r[4].ud[0])
                {
                    if (r[3].ud[0] != 0)
                    {
                        goto L21662c;
                    }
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
                    r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[19].uw[0]));
                    r[5].ud[0] = 1;
                    r[6].ud[0] = sx(call.sp() + 0x50);
                    r[7] = r[5];
                    if (call.callGuest(8, 0x11e218, 0x2162e8)) // sceMcOpen
                        return;
                L2162e8:
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[19].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        DC_FIELD(CMemoryCardAccess, step, call.ram, r[19].uw[0]) = r[2].uw[0];
                        goto L21662c;
                    }
                    r[2].ud[0] = sx(0xffffffff);
                    goto L216630;
                }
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
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(word(call, call.sp() + 0x118));
                    if (sd(r[2].ud[0]) < 0)
                    {
                    L21634c:
                        r[2].ud[0] = sx(0xffffffff);
                        goto L216630;
                    }
                }
                r[2].ud[0] = sx(word(call, call.sp() + 0x118));
                DC_FIELD(CMemoryCardAccess, fd, call.ram, r[19].uw[0]) = r[2].uw[0];
                r[2].ud[0] = 0x10000;
                r[2].ud[0] = r[2].ud[0] | 0x36a7;
                DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[19].uw[0]) = r[2].uw[0];
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[19].uw[0]));
                r[6].ud[0] = sx(r[2].uw[0] + 0x40);
                r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, readBuffer, call.ram, r[19].uw[0]));
                r[5] = {};
                if (call.callGuest(8, 0x103568, 0x216384)) // memset
                    return;
            L216384:
                DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[19].uw[0]) = 0;
                r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[19].uw[0]));
                r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, readBuffer, call.ram, r[19].uw[0]));
                r[6].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[19].uw[0]));
                if (call.callGuest(8, 0x11e4e8, 0x21639c)) // sceMcRead
                    return;
            L21639c:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[19].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    DC_FIELD(CMemoryCardAccess, step, call.ram, r[19].uw[0]) = r[2].uw[0];
                    goto L21662c;
                }
                r[2].ud[0] = sx(0xffffffff);
                goto L216630;
            }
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
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(word(call, call.sp() + 0x118));
                if (sd(r[2].ud[0]) < 0)
                {
                L216404:
                    r[2].ud[0] = sx(0xffffffff);
                    goto L216630;
                }
            }
            r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[19].uw[0]));
            r[2].ud[0] = sx(word(call, call.sp() + 0x118));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[19].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[19].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[19].uw[0]));
            r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L21662c;
            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[19].uw[0]));
            if (call.callGuest(8, 0x11e338, 0x216440)) // sceMcClose
                return;
        L216440:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[19].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                DC_FIELD(CMemoryCardAccess, step, call.ram, r[19].uw[0]) = r[2].uw[0];
                goto L21662c;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[4].ud[0] = 1;
            r[5].ud[0] = sx(call.sp() + 0x11c);
            r[6].ud[0] = sx(call.sp() + 0x118);
            if (call.callGuest(8, 0x11e700, 0x21647c)) // sceMcSync
                return;
        L21647c:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(word(call, call.sp() + 0x11c));
                r[2].ud[0] = 3;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L2164a8;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(word(call, call.sp() + 0x118));
                    if (sd(r[2].ud[0]) < 0)
                    {
                    L2164a8:
                        r[2].ud[0] = sx(0xffffffff);
                        goto L216630;
                    }
                }
                r[16].ud[0] = 1;
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, readBuffer, call.ram, r[19].uw[0]));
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
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(r[17].uw[0] + 0x20);
                    r[17].ud[0] = sx(DC_FIELD(CMemoryCardAccess, readBuffer, call.ram, r[19].uw[0]));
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
                    if (sd(r[6].ud[0]) < 0)
                    {
                        if (r[3].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(r[3].uw[0] - 0x40);
                        }
                    }
                    r[2].ud[0] = 0x3f;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[3].ud[0] = r[5].ud[0] << 56;
                        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x2a0000;
                            r[4].ud[0] = 0x29e830;
                            if (call.callGuest(8, 0x104698, 0x216594)) // printf
                                return;
                        L216594:
                            r[16] = {};
                            goto L2165dc;
                        }
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                        r[5] = {};
                    }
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
                }
            L2165dc:
                if (r[16].ud[0] != 0)
                {
                    r[4].ud[0] = sx(world().saveDataPtr);
                    r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, readBuffer, call.ram, r[19].uw[0]));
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
                }
                else
                {
                    r[2].ud[0] = sx(0xffffffff);
                    goto L216630;
                }
                r[2].ud[0] = 1;
                goto L216630;
            }
        L21662c:
            r[2] = {};
        }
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
        if (r[2].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[16] = {};
            r[17] = {};
            r[18] = {};
            goto L223c04;
        L223b10:
            r[1].ud[0] = 0x1db0000;
            mcAccess(call.ram).slot = r[18].uw[0];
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
            if (sd(r[2].ud[0]) >= 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(mcAccess(call.ram).slot);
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
                if (r[2].ud[0] != 0)
                {
                    r[16].ud[0] = 1;
                    r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
                    if (r[2].ud[0] == 0)
                    {
                        r[2] = r[16];
                        goto L223c40;
                    }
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
                    if (sd(r[2].ud[0]) >= 0)
                    {
                        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x10));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 1;
                            goto L223c40;
                        }
                        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x18));
                        r[1].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[17] = r[2];
                        }
                    }
                }
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L223c04:
            r[2].ud[0] = sd(r[18].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x223b10))
                    return;
                goto L223b10;
            }
            if (r[16].ud[0] == 0)
            {
                r[2] = {};
                goto L223c40;
            }
            r[1].ud[0] = sd(r[17].ud[0]) < 400 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L223c40;
            }
            r[2].ud[0] = 1;
        }
    L223c40:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x223ac0, 0x223ae8, 0x223b2c, 0x223b3c, 0x223b7c, 0x223bb4, 0x223bc4, 0x223b10);

    // GetExchangeItemList(int): a leaf (no calls).
    DC_ROUTINE(0x1f1250, "GetExchangeItemList__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2929d0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        return;
    }

    // FishingExchangeDraw(): it calls setbilinear, FrameImageDraw, FishImageIconDraw, FishExchangeItemDraw.
    DC_ROUTINE(0x1f2c10, "FishingExchangeDraw__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f2c28: goto L1f2c28;
        case 0x1f2cd0: goto L1f2cd0;
        case 0x1f2cf8: goto L1f2cf8;
        case 0x1f2d0c: goto L1f2d0c;
        case 0x1f2d18: goto L1f2d18;
        default: break;
        }
        call.open(0x20, saves);
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x1f2c28)) // setbilinear
            return;
    L1f2c28:
        r[4].ud[0] = 0x40;
        r[16].ud[0] = 0x80;
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.half16));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (r[3].ud[0] != 0)
            {
                goto L1f2c88;
            }
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(world().fishMenu.word20);
            r[2].ud[0] = sx(r[3].uw[0] << 1);
            r[4].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
            r[16].ud[0] = sx(r[3].uw[0] << 2);
        }
        else
        {
            r[1].ud[0] = 0x1d90000;
            r[3].ud[0] = sx(world().fishMenu.word20);
            r[2].ud[0] = sx(r[3].uw[0] << 1);
            r[4].ud[0] = sx(r[2].uw[0] + 0x40);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[16].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
        }
    L1f2c88:
        r[1].ud[0] = sd(r[4].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4].ud[0] = 0x80;
        }
        r[1].ud[0] = sd(r[4].ud[0]) < 64 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = 0x40;
        }
        r[1].ud[0] = sd(r[16].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[16].ud[0] = 0x80;
        }
        if (sd(r[16].ud[0]) < 0)
        {
            r[16] = {};
        }
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x22d2b0, 0x1f2cd0)) // FrameImageDraw
            return;
    L1f2cd0:
        r[1].ud[0] = 0x1d90000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().fishMenu.loaded));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = 0x50;
            r[5].ud[0] = 0x32;
            r[6].ud[0] = 0xf0;
            r[7] = r[16];
            if (call.callGuest(8, 0x1f2420, 0x1f2cf8)) // FishImageIconDraw
                return;
        L1f2cf8:
            r[4].ud[0] = 0x9c;
            r[5].ud[0] = 0x6a;
            r[6] = r[16];
            if (call.callGuest(8, 0x1f2480, 0x1f2d0c)) // FishExchangeItemDraw
                return;
        L1f2d0c:
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x15bc10, 0x1f2d18)) // setbilinear
                return;
        }
    L1f2d18:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1f2c10, 0x1f2c28, 0x1f2cd0, 0x1f2cf8, 0x1f2d0c, 0x1f2d18);

    // FishingExchangeLoop(): it calls FishingExchangeKey, FishingExchangeDraw, ExitFishingExchange.
    DC_ROUTINE(0x1f2db0, "FishingExchangeLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f2dc4: goto L1f2dc4;
        case 0x1f2dd0: goto L1f2dd0;
        case 0x1f2de0: goto L1f2de0;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x1f1880, 0x1f2dc4)) // FishingExchangeKey
            return;
    L1f2dc4:
        r[16] = r[2];
        if (call.callGuest(8, 0x1f2c10, 0x1f2dd0)) // FishingExchangeDraw
            return;
    L1f2dd0:
        if (r[16].ud[0] != 0)
        {
            if (call.callGuest(8, 0x1f2d30, 0x1f2de0)) // ExitFishingExchange
                return;
        L1f2de0:
            r[2].ud[0] = 1;
        }
        else
        {
            r[2] = {};
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1f2db0, 0x1f2dc4, 0x1f2dd0, 0x1f2de0);

    // GetFishMsgNo(int): a leaf (no calls).
    DC_ROUTINE(0x1f2e10, "GetFishMsgNo__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 18 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L1f2e30;
        }
        r[2] = {};
        goto L1f2e44;
    L1f2e30:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x292aa0;
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1e);
    L1f2e44:
        return;
    }

    // InitFishRecordView(P *, int, int): it calls MenuCalcBufAlignment, StartReadBG, LoadFileBGMenuData,
    // CTextureManager::GetTexture, CGamePad::SetAutoRepeat, CGamePad::MenuModeOn.
    DC_ROUTINE(0x1f2e80, "InitFishRecordView__FP1Pii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1f2ecc: goto L1f2ecc;
        case 0x1f2ef8: goto L1f2ef8;
        case 0x1f2f0c: goto L1f2f0c;
        case 0x1f2f50: goto L1f2f50;
        case 0x1f2f70: goto L1f2f70;
        case 0x1f2f84: goto L1f2f84;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[4];
        if (r[4].ud[0] == 0)
        {
            r[1].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(edMenuBuffer(call.ram).used);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[1].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(edMenuBuffer(call.ram).base);
            r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        }
        r[4] = r[16];
        if (call.callGuest(8, 0x22bc00, 0x1f2ecc)) // MenuCalcBufAlignment
            return;
    L1f2ecc:
        r[16] = r[2];
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[1].ud[0] = 0x1d90000;
        world().fishRecord.textureBlock = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[1].ud[0] = 0x1d90000;
        world().fishRecord.word20 = r[2].uw[0];
        r[1].ud[0] = 0x1d90000;
        world().fishRecord.argument = r[17].uw[0];
        if (call.callGuest(8, 0x13ecc0, 0x1f2ef8)) // StartReadBG
            return;
    L1f2ef8:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29d468;
        r[5] = r[16];
        if (call.callGuest(8, 0x22bab0, 0x1f2f0c)) // LoadFileBGMenuData
            return;
    L1f2f0c:
        r[1].ud[0] = 0x1d90000;
        world().fishRecord.texturesEntered = 0;
        r[1].ud[0] = 0x1d90000;
        world().fishRecord.column = 0;
        r[1].ud[0] = 0x1d90000;
        world().fishRecord.row = 0;
        r[1].ud[0] = 0x1d90000;
        world().fishRecord.frames = 0;
        r[1].ud[0] = 0x1d90000;
        world().fishRecord.state = 0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29d160;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1f2f50)) // CTextureManager::GetTexture
            return;
    L1f2f50:
        world().stayTexture = r[2].uw[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0xf000;
        r[6].ud[0] = 0x1e;
        r[7].ud[0] = 5;
        if (call.callGuest(8, 0x12b560, 0x1f2f70)) // CGamePad::SetAutoRepeat
            return;
    L1f2f70:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x1f2f84)) // CGamePad::MenuModeOn
            return;
    L1f2f84:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1f2e80, 0x1f2ecc, 0x1f2ef8, 0x1f2f0c, 0x1f2f50, 0x1f2f70, 0x1f2f84);

    // DrawMenuNothing(int, int, int, int, char *, int, int): it calls CTextureManager::GetTexture, DrawMenu2DSprite.
    DC_ROUTINE(0x20c070, "DrawMenuNothing__FiiiiPcii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20c0cc: goto L20c0cc;
        case 0x20c130: goto L20c130;
        case 0x20c178: goto L20c178;
        case 0x20c1c8: goto L20c1c8;
        case 0x20c210: goto L20c210;
        case 0x20c260: goto L20c260;
        case 0x20c2a8: goto L20c2a8;
        case 0x20c2f4: goto L20c2f4;
        case 0x20c33c: goto L20c33c;
        case 0x20c39c: goto L20c39c;
        default: break;
        }
        call.open(0x1e0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[17] = r[6];
        r[30] = r[7];
        word(call, call.sp() + 0xbc) = r[9].uw[0];
        r[20] = r[10];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[8];
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x20c0cc)) // CTextureManager::GetTexture
            return;
    L20c0cc:
        r[16] = r[2];
        r[23].ud[0] = sx(r[17].uw[0] - 0x24);
        r[17].ud[0] = sx(r[30].uw[0] - 0x24);
        r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
        if (r[2].ud[0] != 0)
        {
        }
        else
        {
            r[18].ud[0] = 0xd4;
            r[19].ud[0] = 0x159;
        }
        word(call, call.sp() + 0xd0) = r[18].uw[0];
        word(call, call.sp() + 0xd4) = r[19].uw[0];
        r[2].ud[0] = 0x12;
        word(call, call.sp() + 0xd8) = r[2].uw[0];
        word(call, call.sp() + 0xdc) = r[2].uw[0];
        word(call, call.sp() + 0xc0) = r[22].uw[0];
        word(call, call.sp() + 0xc4) = r[21].uw[0];
        word(call, call.sp() + 0xc8) = r[2].uw[0];
        word(call, call.sp() + 0xcc) = r[2].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = sx(call.sp() + 0xd0);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x20c130)) // DrawMenu2DSprite
            return;
    L20c130:
        r[2].ud[0] = sx(r[18].uw[0] + 0x10);
        word(call, call.sp() + 0xf0) = r[2].uw[0];
        word(call, call.sp() + 0xf4) = r[19].uw[0];
        r[2].ud[0] = 4;
        word(call, call.sp() + 0xf8) = r[2].uw[0];
        r[3].ud[0] = 0x12;
        word(call, call.sp() + 0xfc) = r[3].uw[0];
        r[2].ud[0] = sx(r[22].uw[0] + 0x12);
        word(call, call.sp() + 0xe0) = r[2].uw[0];
        word(call, call.sp() + 0xe4) = r[21].uw[0];
        word(call, call.sp() + 0xe8) = r[23].uw[0];
        word(call, call.sp() + 0xec) = r[3].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x20c178)) // DrawMenu2DSprite
            return;
    L20c178:
        r[2].ud[0] = sx(r[18].uw[0] + 0x12);
        word(call, call.sp() + 0x110) = r[2].uw[0];
        word(call, call.sp() + 0x114) = r[19].uw[0];
        r[3].ud[0] = 0x12;
        word(call, call.sp() + 0x118) = r[3].uw[0];
        word(call, call.sp() + 0x11c) = r[3].uw[0];
        r[2].ud[0] = sx(r[22].uw[0] + 0x12);
        r[2].ud[0] = sx(r[2].uw[0] + r[23].uw[0]);
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
        word(call, call.sp() + 0x100) = r[2].uw[0];
        word(call, call.sp() + 0x104) = r[21].uw[0];
        word(call, call.sp() + 0x108) = r[3].uw[0];
        word(call, call.sp() + 0x10c) = r[3].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x100);
        r[6].ud[0] = sx(call.sp() + 0x110);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x20c1c8)) // DrawMenu2DSprite
            return;
    L20c1c8:
        word(call, call.sp() + 0x130) = r[18].uw[0];
        r[2].ud[0] = sx(r[19].uw[0] + 0xe);
        word(call, call.sp() + 0x134) = r[2].uw[0];
        r[3].ud[0] = 0x12;
        word(call, call.sp() + 0x138) = r[3].uw[0];
        r[2].ud[0] = 4;
        word(call, call.sp() + 0x13c) = r[2].uw[0];
        word(call, call.sp() + 0x120) = r[22].uw[0];
        r[2].ud[0] = sx(r[21].uw[0] + 0x12);
        word(call, call.sp() + 0x124) = r[2].uw[0];
        word(call, call.sp() + 0x128) = r[3].uw[0];
        word(call, call.sp() + 0x12c) = r[17].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[6].ud[0] = sx(call.sp() + 0x130);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x20c210)) // DrawMenu2DSprite
            return;
    L20c210:
        r[2].ud[0] = sx(r[18].uw[0] + 0x12);
        word(call, call.sp() + 0x150) = r[2].uw[0];
        r[2].ud[0] = sx(r[19].uw[0] + 0xe);
        word(call, call.sp() + 0x154) = r[2].uw[0];
        r[3].ud[0] = 0x12;
        word(call, call.sp() + 0x158) = r[3].uw[0];
        r[2].ud[0] = 4;
        word(call, call.sp() + 0x15c) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
        word(call, call.sp() + 0x140) = r[2].uw[0];
        r[2].ud[0] = sx(r[21].uw[0] + 0x12);
        word(call, call.sp() + 0x144) = r[2].uw[0];
        word(call, call.sp() + 0x148) = r[3].uw[0];
        word(call, call.sp() + 0x14c) = r[17].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x140);
        r[6].ud[0] = sx(call.sp() + 0x150);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x20c260)) // DrawMenu2DSprite
            return;
    L20c260:
        word(call, call.sp() + 0x170) = r[18].uw[0];
        r[2].ud[0] = sx(r[19].uw[0] + 0x12);
        word(call, call.sp() + 0x174) = r[2].uw[0];
        r[3].ud[0] = 0x12;
        word(call, call.sp() + 0x178) = r[3].uw[0];
        word(call, call.sp() + 0x17c) = r[3].uw[0];
        word(call, call.sp() + 0x160) = r[22].uw[0];
        r[2].ud[0] = sx(r[21].uw[0] + 0x12);
        r[30].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, call.sp() + 0x164) = r[30].uw[0];
        word(call, call.sp() + 0x168) = r[3].uw[0];
        word(call, call.sp() + 0x16c) = r[3].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x160);
        r[6].ud[0] = sx(call.sp() + 0x170);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x20c2a8)) // DrawMenu2DSprite
            return;
    L20c2a8:
        r[2].ud[0] = sx(r[18].uw[0] + 0x10);
        word(call, call.sp() + 0x190) = r[2].uw[0];
        r[2].ud[0] = sx(r[19].uw[0] + 0x12);
        word(call, call.sp() + 0x194) = r[2].uw[0];
        r[2].ud[0] = 4;
        word(call, call.sp() + 0x198) = r[2].uw[0];
        r[3].ud[0] = 0x12;
        word(call, call.sp() + 0x19c) = r[3].uw[0];
        r[2].ud[0] = sx(r[22].uw[0] + 0x12);
        word(call, call.sp() + 0x180) = r[2].uw[0];
        word(call, call.sp() + 0x184) = r[30].uw[0];
        word(call, call.sp() + 0x188) = r[23].uw[0];
        word(call, call.sp() + 0x18c) = r[3].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x180);
        r[6].ud[0] = sx(call.sp() + 0x190);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x20c2f4)) // DrawMenu2DSprite
            return;
    L20c2f4:
        r[2].ud[0] = sx(r[18].uw[0] + 0x12);
        word(call, call.sp() + 0x1b0) = r[2].uw[0];
        r[2].ud[0] = sx(r[19].uw[0] + 0x12);
        word(call, call.sp() + 0x1b4) = r[2].uw[0];
        r[3].ud[0] = 0x12;
        word(call, call.sp() + 0x1b8) = r[3].uw[0];
        word(call, call.sp() + 0x1bc) = r[3].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
        word(call, call.sp() + 0x1a0) = r[2].uw[0];
        word(call, call.sp() + 0x1a4) = r[30].uw[0];
        word(call, call.sp() + 0x1a8) = r[3].uw[0];
        word(call, call.sp() + 0x1ac) = r[3].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1a0);
        r[6].ud[0] = sx(call.sp() + 0x1b0);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x20c33c)) // DrawMenu2DSprite
            return;
    L20c33c:
        r[2].ud[0] = 0xfa;
        word(call, call.sp() + 0x1d0) = r[2].uw[0];
        r[2].ud[0] = 0x1d2;
        word(call, call.sp() + 0x1d4) = r[2].uw[0];
        r[5].ud[0] = 0x86;
        word(call, call.sp() + 0x1d8) = r[5].uw[0];
        r[4].ud[0] = 0x22;
        word(call, call.sp() + 0x1dc) = r[4].uw[0];
        r[3].ud[0] = sx(r[22].uw[0] - 0x33);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[23].uw[0]) >> 1));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, call.sp() + 0x1c0) = r[2].uw[0];
        r[3].ud[0] = sx(r[21].uw[0] - 0x1);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 1));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        word(call, call.sp() + 0x1c4) = r[2].uw[0];
        word(call, call.sp() + 0x1c8) = r[5].uw[0];
        word(call, call.sp() + 0x1cc) = r[4].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x1c0);
        r[6].ud[0] = sx(call.sp() + 0x1d0);
        r[7] = r[20];
        if (call.callGuest(8, 0x22cf20, 0x20c39c)) // DrawMenu2DSprite
            return;
    L20c39c:
        goto out;
    out:
        call.close(0x1e0, saves);
    }
    DC_RESUMES(0x20c070, 0x20c0cc, 0x20c130, 0x20c178, 0x20c1c8, 0x20c210, 0x20c260, 0x20c2a8, 0x20c2f4, 0x20c33c,
               0x20c39c);

    // GetEditMenuMax(): it calls GetGameFlagForManualMenu.
    DC_ROUTINE(0x2102e0, "GetEditMenuMax__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2102f8: goto L2102f8;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = 6;
        if (call.callGuest(8, 0x233560, 0x2102f8)) // GetGameFlagForManualMenu
            return;
    L2102f8:
        if (r[2].ud[0] == 0)
        {
            r[16].ud[0] = sx(r[16].uw[0] - 0x1);
        }
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x2102e0, 0x2102f8);

    // DrawMenuIcon(int): it calls GetMenuIconInfo, fptosi, DrawMainMenuIcon.
    DC_ROUTINE(0x210320, "DrawMenuIcon__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21034c: goto L21034c;
        case 0x21037c: goto L21037c;
        case 0x2103a8: goto L2103a8;
        case 0x2103c8: goto L2103c8;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[2].ud[0] = sx(call.gpRelative(-0x76f8));
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        if (call.callGuest(8, 0x22df40, 0x21034c)) // GetMenuIconInfo
            return;
    L21034c:
        r[16] = r[2];
        r[17].ud[0] = sx(r[17].uw[0] << 3);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = 0x1d9ef20;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x40c00000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x21037c)) // fptosi
            return;
    L21037c:
        r[18] = r[2];
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = 0x1d9ef24;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        f[1] = word(call, r[2].uw[0]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x2103a8)) // fptosi
            return;
    L2103a8:
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
        r[4] = r[18];
        r[5] = r[2];
        r[7].ud[0] = 1;
        r[8].ud[0] = 0x80;
        r[9] = r[8];
        if (call.callGuest(8, 0x22dfa0, 0x2103c8)) // DrawMainMenuIcon
            return;
    L2103c8:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x210320, 0x21034c, 0x21037c, 0x2103a8, 0x2103c8);

    // GetOpenAttribute(char *): it calls strcmp, printf.
    DC_ROUTINE(0x213540, "GetOpenAttribute__FPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x213580: goto L213580;
        case 0x213598: goto L213598;
        case 0x213560: goto L213560;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L2135a8;
    L213560:
        r[3].ud[0] = sx(r[16].uw[0] << 6);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = 0x1d9ef80;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] + 0x20);
        r[4] = r[17];
        if (call.callGuest(8, 0x105420, 0x213580)) // strcmp
            return;
    L213580:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e4b0;
            if (call.callGuest(8, 0x104698, 0x213598)) // printf
                return;
        L213598:
            r[2].ud[0] = 1;
        }
        else
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L2135a8:
            r[2].ud[0] = sd(r[16].ud[0]) < 99 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x213560))
                    return;
                goto L213560;
            }
            r[2] = {};
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x213540, 0x213580, 0x213598, 0x213560);

    // CMemoryCardAccess::InitForMC(): it calls sceMcInit, CMemoryCardAccess::Initialize, InitSaveFileInfoTbl, printf.
    DC_ROUTINE(0x213750, "InitForMC__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x213770: goto L213770;
        case 0x213780: goto L213780;
        case 0x213788: goto L213788;
        case 0x2137cc: goto L2137cc;
        case 0x2137ec: goto L2137ec;
        case 0x213808: goto L213808;
        case 0x213824: goto L213824;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        if (call.callGuest(8, 0x11df80, 0x213770)) // sceMcInit
            return;
    L213770:
        r[16] = r[2];
        r[4] = r[18];
        if (call.callGuest(8, 0x2135d0, 0x213780)) // CMemoryCardAccess::Initialize
            return;
    L213780:
        if (call.callGuest(8, 0x2134c0, 0x213788)) // InitSaveFileInfoTbl
            return;
    L213788:
        r[2].ud[0] = sx(0xffffff87);
        if (r[16].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = sx(0xffffff88);
            if (r[16].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffff9b);
                if (r[16].ud[0] != r[2].ud[0])
                {
                    if (r[16].ud[0] != 0)
                    {
                        goto L213824;
                    }
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29e550;
                    if (call.callGuest(8, 0x104698, 0x2137cc)) // printf
                        return;
                L2137cc:
                    r[17] = {};
                    goto L213824;
                }
                r[17].ud[0] = 1;
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29e580;
                if (call.callGuest(8, 0x104698, 0x2137ec)) // printf
                    return;
            L2137ec:
                goto L213824;
            }
            r[17].ud[0] = 1;
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e5a0;
            if (call.callGuest(8, 0x104698, 0x213808)) // printf
                return;
        L213808:
        }
        else
        {
            r[17].ud[0] = 1;
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e5c0;
            if (call.callGuest(8, 0x104698, 0x213824)) // printf
                return;
        }
    L213824:
        r[2] = r[17];
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x213750, 0x213770, 0x213780, 0x213788, 0x2137cc, 0x2137ec, 0x213808, 0x213824);

    // CMemoryCardAccess::SetIconData(MC_ICON_DATA *): it calls memcpy.
    DC_ROUTINE(0x213990, "SetIconData__17CMemoryCardAccessFP12MC_ICON_DATA", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2139b8: goto L2139b8;
        case 0x2139cc: goto L2139cc;
        case 0x2139e0: goto L2139e0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(r[17].uw[0] + 0x4b0);
        r[6].ud[0] = 0xc;
        if (call.callGuest(8, 0x1033b0, 0x2139b8)) // memcpy
            return;
    L2139b8:
        r[4].ud[0] = sx(r[17].uw[0] + 0x4bc);
        r[5].ud[0] = sx(r[16].uw[0] + 0xc);
        r[6].ud[0] = 0xc;
        if (call.callGuest(8, 0x1033b0, 0x2139cc)) // memcpy
            return;
    L2139cc:
        r[4].ud[0] = sx(r[17].uw[0] + 0x4c8);
        r[5].ud[0] = sx(r[16].uw[0] + 0x18);
        r[6].ud[0] = 0xc;
        if (call.callGuest(8, 0x1033b0, 0x2139e0)) // memcpy
            return;
    L2139e0:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x213990, 0x2139b8, 0x2139cc, 0x2139e0);

    // CMemoryCardAccess::SaveSysConfig(): it calls sceMcOpen, sceMcSync, printf, sceMcWrite, sceMcFlush, sceMcClose.
    DC_ROUTINE(0x2145d0, "SaveSysConfig__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x214638: goto L214638;
        case 0x214674: goto L214674;
        case 0x2146f8: goto L2146f8;
        case 0x2146d4: goto L2146d4;
        case 0x214720: goto L214720;
        case 0x21475c: goto L21475c;
        case 0x2147c4: goto L2147c4;
        case 0x214800: goto L214800;
        case 0x214844: goto L214844;
        case 0x214880: goto L214880;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]));
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
            goto L21486c;
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto L2147ec;
        r[7].ud[0] = 2;
        if (r[3].ud[0] != r[7].ud[0])
        {
            r[5].ud[0] = 1;
            if (r[3].ud[0] != r[5].ud[0])
            {
                if (r[3].ud[0] != 0)
                {
                    goto L2148c4;
                }
                r[6].ud[0] = sx(r[16].uw[0] + 0x3c);
                if (call.callGuest(8, 0x11e218, 0x214638)) // sceMcOpen
                    return;
            L214638:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) = r[2].uw[0];
                    goto L2148c4;
                }
                r[2].ud[0] = sx(0xffffffff);
                goto L2148c8;
            }
            r[4] = r[5];
            r[5].ud[0] = sx(call.sp() + 0x38);
            r[6].ud[0] = sx(call.sp() + 0x3c);
            if (call.callGuest(8, 0x11e700, 0x214674)) // sceMcSync
                return;
        L214674:
            if (r[2].ud[0] == 0)
                goto L2148c4;
            r[3].ud[0] = sx(word(call, call.sp() + 0x38));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
                goto L2146a0;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(word(call, call.sp() + 0x3c));
                if (sd(r[2].ud[0]) < 0)
                {
                L2146a0:
                    r[2].ud[0] = sx(0xffffffff);
                    goto L2148c8;
                }
            }
            r[2].ud[0] = sx(word(call, call.sp() + 0x3c));
            DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x3c));
            DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]) = r[2].uw[0];
            DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]) = 0;
            r[2].ud[0] = 0x40;
            DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[17] = {};
            goto L2146fc;
        L2146d4:
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = 0x1da0880;
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e650;
            r[5] = r[17];
            if (call.callGuest(8, 0x104698, 0x2146f8)) // printf
                return;
        L2146f8:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L2146fc:
            r[2].ud[0] = sd(r[17].ud[0]) < 18 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x2146d4))
                    return;
                goto L2146d4;
            }
            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
            r[2].ud[0] = 0x1da0000;
            r[5].ud[0] = 0x1da0880;
            r[6].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]));
            if (call.callGuest(8, 0x11e5c0, 0x214720)) // sceMcWrite
                return;
        L214720:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) = r[2].uw[0];
                goto L2148c4;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[4].ud[0] = 1;
            r[5].ud[0] = sx(call.sp() + 0x38);
            r[6].ud[0] = sx(call.sp() + 0x3c);
            if (call.callGuest(8, 0x11e700, 0x21475c)) // sceMcSync
                return;
        L21475c:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(word(call, call.sp() + 0x38));
                r[2].ud[0] = 6;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L214788;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(word(call, call.sp() + 0x3c));
                    if (sd(r[2].ud[0]) < 0)
                    {
                    L214788:
                        r[2].ud[0] = sx(0xffffffff);
                        goto L2148c8;
                    }
                }
                r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(word(call, call.sp() + 0x3c));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]) = r[2].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[16].uw[0]));
                r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
                    if (call.callGuest(8, 0x11ed38, 0x2147c4)) // sceMcFlush
                        return;
                L2147c4:
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) = r[2].uw[0];
                        goto L2148c4;
                    }
                    r[2].ud[0] = sx(0xffffffff);
                    goto L2148c8;
                L2147ec:
                    r[4].ud[0] = 1;
                    r[5].ud[0] = sx(call.sp() + 0x38);
                    r[6].ud[0] = sx(call.sp() + 0x3c);
                    if (call.callGuest(8, 0x11e700, 0x214800)) // sceMcSync
                        return;
                L214800:
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(word(call, call.sp() + 0x38));
                        r[2].ud[0] = 0xa;
                        if (r[3].ud[0] != r[2].ud[0])
                            goto L21482c;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = sx(word(call, call.sp() + 0x3c));
                            if (sd(r[2].ud[0]) < 0)
                            {
                            L21482c:
                                r[2].ud[0] = sx(0xffffffff);
                                goto L2148c8;
                            }
                        }
                        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[16].uw[0]));
                        if (call.callGuest(8, 0x11e338, 0x214844)) // sceMcClose
                            return;
                    L214844:
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]));
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            DC_FIELD(CMemoryCardAccess, step, call.ram, r[16].uw[0]) = r[2].uw[0];
                            goto L2148c4;
                        }
                        r[2].ud[0] = sx(0xffffffff);
                        goto L2148c8;
                    L21486c:
                        r[4].ud[0] = 1;
                        r[5].ud[0] = sx(call.sp() + 0x38);
                        r[6].ud[0] = sx(call.sp() + 0x3c);
                        if (call.callGuest(8, 0x11e700, 0x214880)) // sceMcSync
                            return;
                    L214880:
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(word(call, call.sp() + 0x38));
                            r[2].ud[0] = 3;
                            if (r[3].ud[0] != r[2].ud[0])
                                goto L2148ac;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = sx(word(call, call.sp() + 0x3c));
                                if (sd(r[2].ud[0]) < 0)
                                {
                                L2148ac:
                                    r[2].ud[0] = sx(0xffffffff);
                                    goto L2148c8;
                                }
                            }
                            r[2].ud[0] = 1;
                            goto L2148c8;
                        }
                    }
                }
            }
        L2148c4:
            r[2] = {};
        }
    L2148c8:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x2145d0, 0x214638, 0x214674, 0x2146f8, 0x2146d4, 0x214720, 0x21475c, 0x2147c4, 0x214800, 0x214844,
               0x214880);

    // CMemoryCardAccess::GetAllSaveFileInfo(): it calls sceMcSync, memset, CMemoryCardAccess::GetSaveFileInfoFromMc.
    DC_ROUTINE(0x215a30, "GetAllSaveFileInfo__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x215a6c: goto L215a6c;
        case 0x215a94: goto L215a94;
        case 0x215ab0: goto L215ab0;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[4].uw[0]));
        if (r[2].ud[0] != 0)
        {
            goto L215a94;
        }
        r[4].ud[0] = 1;
        r[5] = {};
        r[6].ud[0] = sx(call.sp() + 0x3c);
        if (call.callGuest(8, 0x11e700, 0x215a6c)) // sceMcSync
            return;
    L215a6c:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[17].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            DC_FIELD(CMemoryCardAccess, step, call.ram, r[17].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(r[17].uw[0] + 0x51c);
            r[5] = {};
            r[6].ud[0] = 0x2a0;
            if (call.callGuest(8, 0x103568, 0x215a94)) // memset
                return;
        L215a94:
            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[17].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
            r[16].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
            r[4] = r[17];
            r[5] = r[16];
            if (call.callGuest(8, 0x2154a0, 0x215ab0)) // CMemoryCardAccess::GetSaveFileInfoFromMc
                return;
        L215ab0:
            r[4].ud[0] = 1;
            if (r[2].ud[0] == r[4].ud[0])
            {
                r[3].ud[0] = sx(r[16].uw[0] + 0x1);
                r[3].ud[0] = sd(r[3].ud[0]) < 12 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[2] = r[4];
                    goto L215af0;
                }
            }
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L215af0;
            }
        }
        r[2] = {};
    L215af0:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x215a30, 0x215a6c, 0x215a94, 0x215ab0);

    // CMemoryCardAccess::CheckFileNo(int): it calls strcpy, strcat, sprintf, GetOpenAttribute.
    DC_ROUTINE(0x215b10, "CheckFileNo__17CMemoryCardAccessFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x215b48: goto L215b48;
        case 0x215b5c: goto L215b5c;
        case 0x215b70: goto L215b70;
        case 0x215b7c: goto L215b7c;
        default: break;
        }
        call.open(0x40, saves);
        r[2] = r[4];
        r[16] = r[5];
        if (sd(r[16].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[5].ud[0] = sx(r[2].uw[0] + 0x5c);
            if (call.callGuest(8, 0x105568, 0x215b48)) // strcpy
                return;
        L215b48:
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29e6a8;
            if (call.callGuest(8, 0x1052f0, 0x215b5c)) // strcat
                return;
        L215b5c:
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[5] = r[4];
            r[6] = r[16];
            if (call.callGuest(8, 0x105058, 0x215b70)) // sprintf
                return;
        L215b70:
            r[4].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x213540, 0x215b7c)) // GetOpenAttribute
                return;
        }
    L215b7c:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x215b10, 0x215b48, 0x215b5c, 0x215b70, 0x215b7c);

    // CMemoryCardAccess::SaveToMc(int): it calls strcpy, strcat, sprintf, GetOpenAttribute, sceMcOpen, printf,
    // sceMcSync, sceMcWrite and others.
    DC_ROUTINE(0x215b90, "SaveToMc__17CMemoryCardAccessFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x215bbc: goto L215bbc;
        case 0x215bd0: goto L215bd0;
        case 0x215be4: goto L215be4;
        case 0x215c10: goto L215c10;
        case 0x215c94: goto L215c94;
        case 0x215d44: goto L215d44;
        case 0x215de8: goto L215de8;
        case 0x215e68: goto L215e68;
        case 0x215f24: goto L215f24;
        case 0x215fa0: goto L215fa0;
        case 0x215fe8: goto L215fe8;
        case 0x2160a4: goto L2160a4;
        case 0x216148: goto L216148;
        case 0x2161c8: goto L2161c8;
        case 0x215c34: goto L215c34;
        case 0x215c54: goto L215c54;
        case 0x215c88: goto L215c88;
        case 0x215ca8: goto L215ca8;
        case 0x215cd4: goto L215cd4;
        case 0x215d1c: goto L215d1c;
        case 0x215d58: goto L215d58;
        case 0x215dc0: goto L215dc0;
        case 0x215dfc: goto L215dfc;
        case 0x215e40: goto L215e40;
        case 0x215e7c: goto L215e7c;
        case 0x215ec4: goto L215ec4;
        case 0x215ed8: goto L215ed8;
        case 0x215efc: goto L215efc;
        case 0x215f38: goto L215f38;
        case 0x215fb8: goto L215fb8;
        case 0x215ffc: goto L215ffc;
        case 0x216054: goto L216054;
        case 0x21607c: goto L21607c;
        case 0x2160b8: goto L2160b8;
        case 0x216120: goto L216120;
        case 0x21615c: goto L21615c;
        case 0x2161a0: goto L2161a0;
        case 0x2161dc: goto L2161dc;
        default: break;
        }
        call.open(0xb0, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(r[18].uw[0] + 0x5c);
        if (call.callGuest(8, 0x105568, 0x215bbc)) // strcpy
            return;
    L215bbc:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29e6a8;
        if (call.callGuest(8, 0x1052f0, 0x215bd0)) // strcat
            return;
    L215bd0:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = r[4];
        r[6] = r[17];
        if (call.callGuest(8, 0x105058, 0x215be4)) // sprintf
            return;
    L215be4:
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
        r[1].ud[0] = r[4].ud[0] < 0xb ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29e800;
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
                case 0x215c10: goto L215c10;
                case 0x215c94: goto L215c94;
                case 0x215d44: goto L215d44;
                case 0x215de8: goto L215de8;
                case 0x215e68: goto L215e68;
                case 0x215f24: goto L215f24;
                case 0x215fa0: goto L215fa0;
                case 0x215fe8: goto L215fe8;
                case 0x2160a4: goto L2160a4;
                case 0x216148: goto L216148;
                case 0x2161c8: goto L2161c8;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L215c10:
            r[1].ud[0] = 0x1da0000;
            sysConfig(call.ram).lastSave0 = static_cast<uint8_t>(r[17].uw[0]);
            r[1].ud[0] = 0x1da0000;
            sysConfig(call.ram).lastSave1 = static_cast<uint8_t>(r[17].uw[0]);
            r[1].ud[0] = 0x1da0000;
            sysConfig(call.ram).lastSave2 = static_cast<uint8_t>(r[17].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x213540, 0x215c34)) // GetOpenAttribute
                return;
        L215c34:
            r[7].ud[0] = 2;
            r[3].ud[0] = 0x202;
            if (r[2].ud[0] == 0) r[7].ud[0] = r[3].ud[0];
            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[18].uw[0]));
            r[5].ud[0] = 1;
            r[6].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x11e218, 0x215c54)) // sceMcOpen
                return;
        L215c54:
            word(call, call.sp() + 0xac) = r[2].uw[0];
            r[5].ud[0] = sx(word(call, call.sp() + 0xac));
            if (r[5].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                goto L216220;
            }
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29e7d8;
            if (call.callGuest(8, 0x104698, 0x215c88)) // printf
                return;
        L215c88:
            r[2].ud[0] = sx(0xffffffff);
            goto L216224;
        L215c94:
            r[4].ud[0] = 1;
            r[5].ud[0] = sx(call.sp() + 0xac);
            r[6].ud[0] = sx(call.sp() + 0xa8);
            if (call.callGuest(8, 0x11e700, 0x215ca8)) // sceMcSync
                return;
        L215ca8:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(word(call, call.sp() + 0xac));
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29e7e8;
                    r[5].ud[0] = sx(word(call, call.sp() + 0xa8));
                    if (call.callGuest(8, 0x104698, 0x215cd4)) // printf
                        return;
                L215cd4:
                    goto L216220;
                }
                r[2].ud[0] = sx(word(call, call.sp() + 0xa8));
                if (sd(r[2].ud[0]) < 0)
                {
                    r[2].ud[0] = sx(0xffffffff);
                    goto L216224;
                }
                DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]) = r[2].uw[0];
                DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]) = 0;
                r[2].ud[0] = 0x10000;
                r[2].ud[0] = r[2].ud[0] | 0x36a7;
                DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[18].uw[0]) = r[2].uw[0];
                r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]));
                r[5].ud[0] = sx(DC_FIELD(CMemoryCardAccess, saveImage, call.ram, r[18].uw[0]));
                r[6].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[18].uw[0]));
                if (call.callGuest(8, 0x11e5c0, 0x215d1c)) // sceMcWrite
                    return;
            L215d1c:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                    goto L216220;
                }
                r[2].ud[0] = sx(0xffffffff);
                goto L216224;
            L215d44:
                r[4].ud[0] = 1;
                r[5].ud[0] = sx(call.sp() + 0xac);
                r[6].ud[0] = sx(call.sp() + 0xa8);
                if (call.callGuest(8, 0x11e700, 0x215d58)) // sceMcSync
                    return;
            L215d58:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(word(call, call.sp() + 0xac));
                    r[2].ud[0] = 6;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L215d84;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = sx(word(call, call.sp() + 0xa8));
                        if (sd(r[2].ud[0]) < 0)
                        {
                        L215d84:
                            r[2].ud[0] = sx(0xffffffff);
                            goto L216224;
                        }
                    }
                    r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]));
                    r[2].ud[0] = sx(word(call, call.sp() + 0xa8));
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]) = r[2].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]));
                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[18].uw[0]));
                    r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]));
                        if (call.callGuest(8, 0x11ed38, 0x215dc0)) // sceMcFlush
                            return;
                    L215dc0:
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                            goto L216220;
                        }
                        r[2].ud[0] = sx(0xffffffff);
                        goto L216224;
                    L215de8:
                        r[4].ud[0] = 1;
                        r[5].ud[0] = sx(call.sp() + 0xac);
                        r[6].ud[0] = sx(call.sp() + 0xa8);
                        if (call.callGuest(8, 0x11e700, 0x215dfc)) // sceMcSync
                            return;
                    L215dfc:
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(word(call, call.sp() + 0xac));
                            r[2].ud[0] = 0xa;
                            if (r[3].ud[0] != r[2].ud[0])
                                goto L215e28;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = sx(word(call, call.sp() + 0xa8));
                                if (sd(r[2].ud[0]) < 0)
                                {
                                L215e28:
                                    r[2].ud[0] = sx(0xffffffff);
                                    goto L216224;
                                }
                            }
                            r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]));
                            if (call.callGuest(8, 0x11e338, 0x215e40)) // sceMcClose
                                return;
                        L215e40:
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
                                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                goto L216220;
                            }
                            r[2].ud[0] = sx(0xffffffff);
                            goto L216224;
                        L215e68:
                            r[4].ud[0] = 1;
                            r[5].ud[0] = sx(call.sp() + 0xac);
                            r[6].ud[0] = sx(call.sp() + 0xa8);
                            if (call.callGuest(8, 0x11e700, 0x215e7c)) // sceMcSync
                                return;
                        L215e7c:
                            if (r[2].ud[0] != 0)
                            {
                                r[3].ud[0] = sx(word(call, call.sp() + 0xac));
                                r[2].ud[0] = 3;
                                if (r[3].ud[0] != r[2].ud[0])
                                    goto L215ea8;
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                    r[2].ud[0] = sx(word(call, call.sp() + 0xa8));
                                    if (sd(r[2].ud[0]) < 0)
                                    {
                                    L215ea8:
                                        r[2].ud[0] = sx(0xffffffff);
                                        goto L216224;
                                    }
                                }
                                r[4].ud[0] = sx(call.sp() + 0x60);
                                r[5].ud[0] = sx(r[18].uw[0] + 0x5c);
                                if (call.callGuest(8, 0x105568, 0x215ec4)) // strcpy
                                    return;
                            L215ec4:
                                r[4].ud[0] = sx(call.sp() + 0x60);
                                r[2].ud[0] = 0x2a0000;
                                r[5].ud[0] = 0x29e648;
                                if (call.callGuest(8, 0x1052f0, 0x215ed8)) // strcat
                                    return;
                            L215ed8:
                                r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[18].uw[0]));
                                r[5].ud[0] = 1;
                                r[6].ud[0] = sx(call.sp() + 0x60);
                                r[7] = {};
                                r[8].ud[0] = 0xf;
                                r[2].ud[0] = 0x1da0000;
                                r[9].ud[0] = 0x1d9ef80;
                                if (call.callGuest(8, 0x11e978, 0x215efc)) // sceMcGetDir
                                    return;
                            L215efc:
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                    DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                    goto L216220;
                                }
                                r[2].ud[0] = sx(0xffffffff);
                                goto L216224;
                            L215f24:
                                r[4].ud[0] = 1;
                                r[5].ud[0] = sx(call.sp() + 0xac);
                                r[6].ud[0] = sx(call.sp() + 0xa8);
                                if (call.callGuest(8, 0x11e700, 0x215f38)) // sceMcSync
                                    return;
                            L215f38:
                                if (r[2].ud[0] != 0)
                                {
                                    r[3].ud[0] = sx(word(call, call.sp() + 0xac));
                                    r[2].ud[0] = 0xd;
                                    if (r[3].ud[0] != r[2].ud[0])
                                        goto L215f64;
                                    if (r[3].ud[0] == r[2].ud[0])
                                    {
                                        r[2].ud[0] = sx(word(call, call.sp() + 0xa8));
                                        if (sd(r[2].ud[0]) < 0)
                                        {
                                        L215f64:
                                            r[2].ud[0] = sx(0xffffffff);
                                            goto L216224;
                                        }
                                    }
                                    r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[18].uw[0]));
                                    r[2].ud[0] = sx(r[3].uw[0] << 3);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                                    r[3].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                                    r[2].ud[0] = 1;
                                    word(call, r[3].uw[0] + 0x4e4) = r[2].uw[0];
                                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                    DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                    goto L216220;
                                L215fa0:
                                    r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[18].uw[0]));
                                    r[5].ud[0] = 1;
                                    r[6].ud[0] = sx(r[18].uw[0] + 0x3c);
                                    r[7].ud[0] = 2;
                                    if (call.callGuest(8, 0x11e218, 0x215fb8)) // sceMcOpen
                                        return;
                                L215fb8:
                                    word(call, call.sp() + 0xac) = r[2].uw[0];
                                    r[2].ud[0] = sx(word(call, call.sp() + 0xac));
                                    if (r[2].ud[0] == 0)
                                    {
                                        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
                                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                        DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                        goto L216220;
                                    }
                                    r[2].ud[0] = sx(0xffffffff);
                                    goto L216224;
                                L215fe8:
                                    r[4].ud[0] = 1;
                                    r[5].ud[0] = sx(call.sp() + 0xac);
                                    r[6].ud[0] = sx(call.sp() + 0xa8);
                                    if (call.callGuest(8, 0x11e700, 0x215ffc)) // sceMcSync
                                        return;
                                L215ffc:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[3].ud[0] = sx(word(call, call.sp() + 0xac));
                                        r[2].ud[0] = 2;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = sx(0xffffffff);
                                            goto L216224;
                                        }
                                        r[2].ud[0] = sx(word(call, call.sp() + 0xa8));
                                        if (sd(r[2].ud[0]) < 0)
                                        {
                                            r[2].ud[0] = sx(0xffffffff);
                                            goto L216224;
                                        }
                                        DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]) = r[2].uw[0];
                                        DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]) = 0;
                                        r[2].ud[0] = 0x40;
                                        DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[18].uw[0]) = r[2].uw[0];
                                        r[3] = {};
                                        goto L216058;
                                    L216054:
                                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                                    L216058:
                                        r[2].ud[0] = sd(r[3].ud[0]) < 12 ? 1 : 0;
                                        if (r[2].ud[0] != 0)
                                        {
                                            if (call.checkpoint(32, 0x216054))
                                                return;
                                            goto L216054;
                                        }
                                        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]));
                                        r[2].ud[0] = 0x1da0000;
                                        r[5].ud[0] = 0x1da0880;
                                        r[6].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[18].uw[0]));
                                        if (call.callGuest(8, 0x11e5c0, 0x21607c)) // sceMcWrite
                                            return;
                                    L21607c:
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
                                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                            DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                            goto L216220;
                                        }
                                        r[2].ud[0] = sx(0xffffffff);
                                        goto L216224;
                                    L2160a4:
                                        r[4].ud[0] = 1;
                                        r[5].ud[0] = sx(call.sp() + 0xac);
                                        r[6].ud[0] = sx(call.sp() + 0xa8);
                                        if (call.callGuest(8, 0x11e700, 0x2160b8)) // sceMcSync
                                            return;
                                    L2160b8:
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[3].ud[0] = sx(word(call, call.sp() + 0xac));
                                            r[2].ud[0] = 6;
                                            if (r[3].ud[0] != r[2].ud[0])
                                                goto L2160e4;
                                            if (r[3].ud[0] == r[2].ud[0])
                                            {
                                                r[2].ud[0] = sx(word(call, call.sp() + 0xa8));
                                                if (sd(r[2].ud[0]) < 0)
                                                {
                                                L2160e4:
                                                    r[2].ud[0] = sx(0xffffffff);
                                                    goto L216224;
                                                }
                                            }
                                            r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]));
                                            r[2].ud[0] = sx(word(call, call.sp() + 0xa8));
                                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                            DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]) = r[2].uw[0];
                                            r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, doneBytes, call.ram, r[18].uw[0]));
                                            r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, totalBytes, call.ram, r[18].uw[0]));
                                            r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                            if (r[2].ud[0] == 0)
                                            {
                                                r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]));
                                                if (call.callGuest(8, 0x11ed38, 0x216120)) // sceMcFlush
                                                    return;
                                            L216120:
                                                if (r[2].ud[0] == 0)
                                                {
                                                    r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
                                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                    DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                                    goto L216220;
                                                }
                                                r[2].ud[0] = sx(0xffffffff);
                                                goto L216224;
                                            L216148:
                                                r[4].ud[0] = 1;
                                                r[5].ud[0] = sx(call.sp() + 0xac);
                                                r[6].ud[0] = sx(call.sp() + 0xa8);
                                                if (call.callGuest(8, 0x11e700, 0x21615c)) // sceMcSync
                                                    return;
                                            L21615c:
                                                if (r[2].ud[0] != 0)
                                                {
                                                    r[3].ud[0] = sx(word(call, call.sp() + 0xac));
                                                    r[2].ud[0] = 0xa;
                                                    if (r[3].ud[0] != r[2].ud[0])
                                                        goto L216188;
                                                    if (r[3].ud[0] == r[2].ud[0])
                                                    {
                                                        r[2].ud[0] = sx(word(call, call.sp() + 0xa8));
                                                        if (sd(r[2].ud[0]) < 0)
                                                        {
                                                        L216188:
                                                            r[2].ud[0] = sx(0xffffffff);
                                                            goto L216224;
                                                        }
                                                    }
                                                    r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, fd, call.ram, r[18].uw[0]));
                                                    if (call.callGuest(8, 0x11e338, 0x2161a0)) // sceMcClose
                                                        return;
                                                L2161a0:
                                                    if (r[2].ud[0] == 0)
                                                    {
                                                        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
                                                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                        DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                                                        goto L216220;
                                                    }
                                                    r[2].ud[0] = sx(0xffffffff);
                                                    goto L216224;
                                                L2161c8:
                                                    r[4].ud[0] = 1;
                                                    r[5].ud[0] = sx(call.sp() + 0xac);
                                                    r[6].ud[0] = sx(call.sp() + 0xa8);
                                                    if (call.callGuest(8, 0x11e700, 0x2161dc)) // sceMcSync
                                                        return;
                                                L2161dc:
                                                    if (r[2].ud[0] != 0)
                                                    {
                                                        r[3].ud[0] = sx(word(call, call.sp() + 0xac));
                                                        r[2].ud[0] = 3;
                                                        if (r[3].ud[0] != r[2].ud[0])
                                                            goto L216208;
                                                        if (r[3].ud[0] == r[2].ud[0])
                                                        {
                                                            r[2].ud[0] = sx(word(call, call.sp() + 0xa8));
                                                            if (sd(r[2].ud[0]) < 0)
                                                            {
                                                            L216208:
                                                                r[2].ud[0] = sx(0xffffffff);
                                                                goto L216224;
                                                            }
                                                        }
                                                        r[2].ud[0] = 1;
                                                        goto L216224;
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
    L216220:
        r[2] = r[16];
    L216224:
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x215b90, 0x215bbc, 0x215bd0, 0x215be4, 0x215c10, 0x215c94, 0x215d44, 0x215de8, 0x215e68, 0x215f24,
               0x215fa0, 0x215fe8, 0x2160a4, 0x216148, 0x2161c8, 0x215c34, 0x215c54, 0x215c88, 0x215ca8, 0x215cd4,
               0x215d1c, 0x215d58, 0x215dc0, 0x215dfc, 0x215e40, 0x215e7c, 0x215ec4, 0x215ed8, 0x215efc, 0x215f38,
               0x215fb8, 0x215ffc, 0x216054, 0x21607c, 0x2160b8, 0x216120, 0x21615c, 0x2161a0, 0x2161dc);

    // CMemoryCardAccess::FormatForMc(): it calls sceMcFormat, sceMcSync, printf, sceMcGetInfo.
    DC_ROUTINE(0x216650, "FormatForMc__17CMemoryCardAccessFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2166c4: goto L2166c4;
        case 0x216700: goto L216700;
        case 0x216734: goto L216734;
        case 0x216750: goto L216750;
        case 0x21677c: goto L21677c;
        case 0x2167b8: goto L2167b8;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[16] = {};
        r[4].ud[0] = sx(DC_FIELD(CMemoryCardAccess, port, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[4].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] + 0x4d4);
        r[3].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[5].ud[0] = 1;
                if (r[3].ud[0] != r[5].ud[0])
                {
                    if (r[3].ud[0] != 0)
                    {
                        goto L216800;
                    }
                    if (call.callGuest(8, 0x11ebd0, 0x2166c4)) // sceMcFormat
                        return;
                L2166c4:
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                        goto L216800;
                    }
                    r[2].ud[0] = sx(0xffffffff);
                    goto L216804;
                }
                r[4] = r[5];
                r[5].ud[0] = sx(call.sp() + 0x48);
                r[6].ud[0] = sx(call.sp() + 0x4c);
                if (call.callGuest(8, 0x11e700, 0x216700)) // sceMcSync
                    return;
            L216700:
                if (r[2].ud[0] == 0)
                    goto L216800;
                r[3].ud[0] = sx(word(call, call.sp() + 0x48));
                r[2].ud[0] = 0x10;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L216800;
                r[2].ud[0] = sx(word(call, call.sp() + 0x4c));
                if (sd(r[2].ud[0]) < 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29e858;
                    if (call.callGuest(8, 0x104698, 0x216734)) // printf
                        return;
                L216734:
                    r[2].ud[0] = sx(0xffffffff);
                    goto L216804;
                }
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29e870;
                if (call.callGuest(8, 0x104698, 0x216750)) // printf
                    return;
            L216750:
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                goto L216800;
            }
            r[5].ud[0] = 1;
            r[6].ud[0] = sx(r[17].uw[0] + 0x4);
            r[7].ud[0] = sx(r[17].uw[0] + 0x18);
            r[8].ud[0] = sx(r[17].uw[0] + 0x8);
            if (call.callGuest(8, 0x11e840, 0x21677c)) // sceMcGetInfo
                return;
        L21677c:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                DC_FIELD(CMemoryCardAccess, step, call.ram, r[18].uw[0]) = r[2].uw[0];
                goto L216800;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[4].ud[0] = 1;
            r[5].ud[0] = sx(call.sp() + 0x48);
            r[6].ud[0] = sx(call.sp() + 0x4c);
            if (call.callGuest(8, 0x11e700, 0x2167b8)) // sceMcSync
                return;
        L2167b8:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(word(call, call.sp() + 0x48));
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xffffffff);
                    goto L216804;
                }
                word(call, r[17].uw[0]) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0x4c));
                r[1].ud[0] = sd(r[2].ud[0]) < -9 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    word(call, r[17].uw[0]) = 0;
                }
                r[2].ud[0] = sx(word(call, call.sp() + 0x4c));
                word(call, r[17].uw[0] + 0x20) = r[2].uw[0];
                r[16].ud[0] = 1;
            }
        L216800:
            r[2] = r[16];
        }
    L216804:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x216650, 0x2166c4, 0x216700, 0x216734, 0x216750, 0x21677c, 0x2167b8);

    // AtraBoardMaxNum(int): it calls GetEditAtraPartsData.
    DC_ROUTINE(0x218780, "AtraBoardMaxNum__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2187b4: goto L2187b4;
        case 0x2187d4: goto L2187d4;
        default: break;
        }
        call.open(0x10, saves);
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L2187a8;
        }
        r[2] = {};
        goto L2187f8;
    L2187a8:
        r[5] = {};
        if (call.callGuest(8, 0x158e00, 0x2187b4)) // GetEditAtraPartsData
            return;
    L2187b4:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = {};
            goto L2187dc;
        L2187d4:
            r[2].ud[0] = sx(r[2].uw[0] + 0xbc);
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L2187dc:
            r[1].ud[0] = sd(r[4].ud[0]) < 40 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(word(call, r[2].uw[0]));
                if (sd(r[3].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x2187d4))
                        return;
                    goto L2187d4;
                }
            }
            r[2] = r[4];
        }
    L2187f8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x218780, 0x2187b4, 0x2187d4);

    // AtoraTipStatusSearch(EDITPARTS_INFO *, int): a leaf (no calls).
    DC_ROUTINE(0x218810, "AtoraTipStatusSearch__FP14EDITPARTS_INFOi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(r[5].uw[0] << 5);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x24));
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                goto L2188d0;
            }
            r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x28));
            if (sd(r[6].ud[0]) >= 0)
            {
                r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x2c));
                if (r[2].ud[0] == 0)
                    goto L218868;
            }
            r[2] = {};
            goto L2188d0;
        L218868:
            r[1].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 2;
                    goto L218890;
                }
            }
            r[2].ud[0] = 1;
        L218890:
            r[5].ud[0] = sx(r[6].uw[0] << 5);
            r[3].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x2c));
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] + 0xa);
            }
            r[3].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x28));
            if (sd(r[3].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] << 5);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x2c));
                if (r[3].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] + 0xa);
                }
            }
        }
    L2188d0:
        return;
    }

    // AtoraBoardEnableMovePos(int, int *): it calls SearchAtoraInfo.
    DC_ROUTINE(0x218b60, "AtoraBoardEnableMovePos__FiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x218b78: goto L218b78;
        case 0x218b8c: goto L218b8c;
        case 0x218bbc: goto L218bbc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[5];
        if (call.callGuest(8, 0x218470, 0x218b78)) // SearchAtoraInfo
            return;
    L218b78:
        if (r[2].ud[0] == 0)
        {
            r[4] = {};
            goto L218b9c;
        L218b8c:
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
            word(call, r[3].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L218b9c:
            r[3].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x218b8c))
                    return;
                goto L218b8c;
            }
        }
        else
        {
            r[6] = {};
            goto L218c4c;
        L218bbc:
            r[5].ud[0] = 1;
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[7].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
            word(call, r[7].uw[0]) = r[5].uw[0];
            r[3].ud[0] = sx(r[6].uw[0] << 5);
            r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x24));
            if (sd(r[3].ud[0]) < 0)
            {
                word(call, r[7].uw[0]) = 0;
            }
            else
            {
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x28));
                if (sd(r[3].ud[0]) < 0)
                {
                    word(call, r[7].uw[0]) = r[5].uw[0];
                    goto L218c48;
                }
                r[3].ud[0] = sx(r[3].uw[0] << 5);
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x28));
                if (sd(r[3].ud[0]) < 0)
                {
                    word(call, r[7].uw[0]) = r[5].uw[0];
                    goto L218c48;
                }
                r[3].ud[0] = sx(r[3].uw[0] << 5);
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x2c));
                if (r[3].ud[0] != 0)
                {
                    word(call, r[7].uw[0]) = r[5].uw[0];
                    goto L218c48;
                }
                word(call, r[7].uw[0]) = 0;
            }
        L218c48:
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L218c4c:
            r[3].ud[0] = sd(r[6].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x218bbc))
                    return;
                goto L218bbc;
            }
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x218b60, 0x218b78, 0x218b8c, 0x218bbc);

    // AtoraBoardGoToPos(int *, int, int): a leaf (no calls).
    DC_ROUTINE(0x218c70, "AtoraBoardGoToPos__FPiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x218c78: goto L218c78;
        default: break;
        }
        goto L218c9c;
    L218c78:
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[2] = r[5];
        }
        else
        {
            r[5].ud[0] = sx(r[5].uw[0] - 0x1);
        L218c9c:
            r[2].ud[0] = sd(r[6].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x218c78))
                    return;
                goto L218c78;
            }
            r[2] = r[5];
        }
        return;
    }
    DC_RESUMES(0x218c70, 0x218c78);

    // AtoraTipOnlyMsgNoGet(int, int): it calls GetEditAtraChipData.
    DC_ROUTINE(0x218fa0, "AtoraTipOnlyMsgNoGet__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x218fb8: goto L218fb8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[5];
        if (call.callGuest(8, 0x158e80, 0x218fb8)) // GetEditAtraChipData
            return;
    L218fb8:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
            r[2].ud[0] = sx(r[2].uw[0] + 0x28);
            r[3].ud[0] = sd(r[16].ud[0]) < 40 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] + 0x28);
            }
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x218fa0, 0x218fb8);

    // MenuSaveKey(): it calls SaveMenuTextureEnter, CMemoryCardAccess::GetFuncNo, CMemoryCardAccess::Step,
    // CMemoryCardAccess::SetFuncNo, CMemoryCardAccess::DmySync, EditLoad, ComMenuSePlay, GetSaveMenuMsgNo and others.
    DC_ROUTINE(0x21fed0, "MenuSaveKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21fef8: goto L21fef8;
        case 0x21ff10: goto L21ff10;
        case 0x21ff24: goto L21ff24;
        case 0x21ff38: goto L21ff38;
        case 0x21ffcc: goto L21ffcc;
        case 0x220008: goto L220008;
        case 0x220044: goto L220044;
        case 0x220084: goto L220084;
        case 0x2200fc: goto L2200fc;
        case 0x2201ac: goto L2201ac;
        case 0x2201bc: goto L2201bc;
        case 0x220200: goto L220200;
        case 0x220264: goto L220264;
        case 0x220278: goto L220278;
        case 0x22028c: goto L22028c;
        case 0x22029c: goto L22029c;
        case 0x2202d4: goto L2202d4;
        case 0x2202dc: goto L2202dc;
        case 0x220394: goto L220394;
        case 0x2203a8: goto L2203a8;
        default: break;
        }
        call.open(0x30, saves);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(world().saveMenu.on);
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x222640, 0x21fef8)) // SaveMenuTextureEnter
                return;
        L21fef8:
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.on = r[2].uw[0];
        }
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        if (call.callGuest(8, 0x213be0, 0x21ff10)) // CMemoryCardAccess::GetFuncNo
            return;
    L21ff10:
        r[17] = r[2];
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        if (call.callGuest(8, 0x213bf0, 0x21ff24)) // CMemoryCardAccess::Step
            return;
    L21ff24:
        r[16] = r[2];
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        if (call.callGuest(8, 0x213be0, 0x21ff38)) // CMemoryCardAccess::GetFuncNo
            return;
    L21ff38:
        if (r[17].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8288;
            r[3].ud[0] = 4;
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 2;
                if (r[2].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 6;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 5;
                        if (r[2].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 3;
                            if (r[2].ud[0] != r[3].ud[0])
                            {
                                r[3].ud[0] = 9;
                                if (r[2].ud[0] != r[3].ud[0])
                                {
                                    goto L22028c;
                                }
                                if (sd(r[16].ud[0]) >= 0)
                                    goto L22028c;
                                r[2].ud[0] = 0xe;
                                r[1].ud[0] = 0x1db0000;
                                world().saveMenu.step = r[2].uw[0];
                                r[2].ud[0] = 7;
                                r[1].ud[0] = 0x1db0000;
                                world().saveMenu.message = r[2].uw[0];
                                r[2].ud[0] = 0x1db0000;
                                r[4].ud[0] = 0x1da8280;
                                r[5].ud[0] = 1;
                                if (call.callGuest(8, 0x213b90, 0x21ffcc)) // CMemoryCardAccess::SetFuncNo
                                    return;
                            L21ffcc:
                                goto L22028c;
                            }
                        }
                        if (sd(r[16].ud[0]) >= 0)
                            goto L22028c;
                        r[2].ud[0] = 0xe;
                        r[1].ud[0] = 0x1db0000;
                        world().saveMenu.step = r[2].uw[0];
                        r[2].ud[0] = 8;
                        r[1].ud[0] = 0x1db0000;
                        world().saveMenu.message = r[2].uw[0];
                        r[2].ud[0] = 0x1db0000;
                        r[4].ud[0] = 0x1da8280;
                        r[5].ud[0] = 1;
                        if (call.callGuest(8, 0x213b90, 0x220008)) // CMemoryCardAccess::SetFuncNo
                            return;
                    L220008:
                        goto L22028c;
                    }
                    if (sd(r[16].ud[0]) >= 0)
                        goto L22028c;
                    r[2].ud[0] = 0xe;
                    r[1].ud[0] = 0x1db0000;
                    world().saveMenu.step = r[2].uw[0];
                    r[2].ud[0] = 9;
                    r[1].ud[0] = 0x1db0000;
                    world().saveMenu.message = r[2].uw[0];
                    r[2].ud[0] = 0x1db0000;
                    r[4].ud[0] = 0x1da8280;
                    r[5].ud[0] = 1;
                    if (call.callGuest(8, 0x213b90, 0x220044)) // CMemoryCardAccess::SetFuncNo
                        return;
                L220044:
                    goto L22028c;
                }
                word(call, r[4].uw[0]) = 0;
            }
            if (sd(r[16].ud[0]) < 0)
            {
                r[2].ud[0] = 0xe;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[2].ud[0] = 6;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.message = r[2].uw[0];
                r[2].ud[0] = 0x1db0000;
                r[4].ud[0] = 0x1da8280;
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x213b90, 0x220084)) // CMemoryCardAccess::SetFuncNo
                    return;
            L220084:
                goto L22028c;
            }
            r[3].ud[0] = sx(word(call, r[4].uw[0]));
            r[2].ud[0] = 4;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[3].ud[0] == r[2].ud[0])
                    goto L22028c;
                r[2].ud[0] = 2;
                if (r[3].ud[0] == r[2].ud[0])
                    goto L22028c;
                r[5].ud[0] = 1;
                if (r[3].ud[0] != r[5].ud[0])
                {
                    if (r[3].ud[0] == 0)
                        goto L22028c;
                    goto L22028c;
                }
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(world().saveMenu.step);
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.savedStep = r[2].uw[0];
                r[2].ud[0] = 0x13;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[2].ud[0] = 0x1db0000;
                r[4].ud[0] = 0x1da8280;
                if (call.callGuest(8, 0x213b90, 0x2200fc)) // CMemoryCardAccess::SetFuncNo
                    return;
            L2200fc:
                goto L22028c;
            }
            r[2].ud[0] = 0xe;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 2;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.message = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = 5;
            if (r[17].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 7;
                if (r[17].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 6;
                    if (r[17].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 4;
                        if (r[17].ud[0] == r[2].ud[0])
                            goto L22028c;
                        goto L22028c;
                    }
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(world().saveMenu.mode);
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] == r[2].ud[0])
                        goto L22028c;
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        if (r[3].ud[0] != 0)
                        {
                            goto L22028c;
                        }
                        r[1].ud[0] = 0x1db0000;
                        world().saveMenu.step = r[2].uw[0];
                        r[1].ud[0] = 0x1db0000;
                        world().saveMenu.newFile = r[2].uw[0];
                        r[2].ud[0] = 0x1db0000;
                        r[4].ud[0] = 0x1da8280;
                        if (call.callGuest(8, 0x216bf0, 0x2201ac)) // CMemoryCardAccess::DmySync
                            return;
                    L2201ac:
                        goto L22028c;
                    }
                    if (call.callGuest(8, 0x177c80, 0x2201bc)) // EditLoad
                        return;
                L2201bc:
                    goto L22028c;
                }
                r[2].ud[0] = 0x1db0000;
                r[16].ud[0] = 0x1da8288;
                r[3].ud[0] = sx(word(call, r[16].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        goto L22028c;
                    }
                    r[2].ud[0] = 0x1db0000;
                    r[4].ud[0] = 0x1da8280;
                    r[5].ud[0] = 4;
                    if (call.callGuest(8, 0x213b90, 0x220200)) // CMemoryCardAccess::SetFuncNo
                        return;
                L220200:
                    r[2].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
                    r[1].ud[0] = 0x1db0000;
                    mcAccess(call.ram).wordC4 = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(world().saveMenu.savedStep);
                    if (sd(r[2].ud[0]) >= 0)
                    {
                        r[1].ud[0] = 0x1db0000;
                        world().saveMenu.step = r[2].uw[0];
                    }
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(mcAccess(call.ram).wordC4);
                    r[1].ud[0] = sd(r[2].ud[0]) < 50 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[1].ud[0] = 0x1db0000;
                        mcAccess(call.ram).wordC4 = 0;
                    }
                    word(call, r[16].uw[0]) = 0;
                    word(call, r[16].uw[0] + 0x10) = 0;
                    goto L22028c;
                }
                r[2].ud[0] = 0x1db0000;
                r[4].ud[0] = 0x1da8280;
                r[5].ud[0] = 4;
                if (call.callGuest(8, 0x213b90, 0x220264)) // CMemoryCardAccess::SetFuncNo
                    return;
            L220264:
                goto L22028c;
            }
            r[4].ud[0] = 0xc;
            if (call.callGuest(8, 0x22cef0, 0x220278)) // ComMenuSePlay
                return;
        L220278:
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8280;
            r[5].ud[0] = 4;
            if (call.callGuest(8, 0x213b90, 0x22028c)) // CMemoryCardAccess::SetFuncNo
                return;
        }
    L22028c:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        if (call.callGuest(8, 0x213be0, 0x22029c)) // CMemoryCardAccess::GetFuncNo
            return;
    L22029c:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
        {
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().saveMenu.step);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x293f60;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            if (call.callGuest(8, r[2].uw[0], 0x2202d4))
                return;
        }
    L2202d4:
        if (call.callGuest(8, 0x222410, 0x2202dc)) // GetSaveMenuMsgNo
            return;
    L2202dc:
        r[16] = r[2];
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(commonMenuMes2(call.ram).mesId);
        if (r[2].ud[0] != r[16].ud[0])
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().saveMenu.slot);
            r[4].ud[0] = sx(r[2].uw[0] + 0x1);
            r[3].ud[0] = sx(r[16].uw[0] - 0xfa);
            r[2].ud[0] = 0x1e;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x1d;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x11;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 7;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 6;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 3;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    goto L22035c;
                                }
                            }
                        }
                    }
                }
            }
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(mcAccess(call.ram).slot);
            r[4].ud[0] = sx(r[2].uw[0] + 0x1);
        L22035c:
            r[1].ud[0] = 0x1da0000;
            commonMenuMes2(call.ram).number = r[4].uw[0];
            r[2].ud[0] = 0x12b;
            if (r[16].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(mcAccess(call.ram).messageNumber);
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).number = r[2].uw[0];
            }
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29eb60;
            r[5] = r[16];
            if (call.callGuest(8, 0x104698, 0x220394)) // printf
                return;
        L220394:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da2350;
            r[5] = r[16];
            if (call.callGuest(8, 0x150550, 0x2203a8)) // ClsMes::MakeMesWin
                return;
        }
    L2203a8:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(world().saveMenu.result));
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x21fed0, 0x21fef8, 0x21ff10, 0x21ff24, 0x21ff38, 0x21ffcc, 0x220008, 0x220044, 0x220084, 0x2200fc,
               0x2201ac, 0x2201bc, 0x220200, 0x220264, 0x220278, 0x22028c, 0x22029c, 0x2202d4, 0x2202dc, 0x220394,
               0x2203a8);

    // SaveMenuKeyFadeIn(): a leaf (no calls).
    DC_ROUTINE(0x220d90, "SaveMenuKeyFadeIn__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(world().saveMenu.timer);
        r[1].ud[0] = sd(r[2].ud[0]) < 15 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 7;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.timer = 0;
        }
        r[2].ud[0] = 1;
        return;
    }

    // SaveMenuKeyFadeOut(): it calls ExitSaveSelect.
    DC_ROUTINE(0x220dd0, "SaveMenuKeyFadeOut__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x220df4: goto L220df4;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(world().saveMenu.timer);
        r[1].ud[0] = sd(r[2].ud[0]) < 33 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            if (call.callGuest(8, 0x21fd80, 0x220df4)) // ExitSaveSelect
                return;
        L220df4:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().saveMenu.newFile);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.result = static_cast<uint8_t>(r[2].uw[0]);
                goto L220e24;
            }
            r[2].ud[0] = 2;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.result = static_cast<uint8_t>(r[2].uw[0]);
        }
    L220e24:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x220dd0, 0x220df4);

    // SaveMenuKeyModeSelect(): it calls CGamePad::Down, ComMenuSePlay, ExitSaveSelect.
    DC_ROUTINE(0x220e40, "SaveMenuKeyModeSelect__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x220e5c: goto L220e5c;
        case 0x220ea4: goto L220ea4;
        case 0x220efc: goto L220efc;
        case 0x220f1c: goto L220f1c;
        case 0x220f38: goto L220f38;
        case 0x220f4c: goto L220f4c;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x5000;
        if (call.callGuest(8, 0x12b870, 0x220e5c)) // CGamePad::Down
            return;
    L220e5c:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().saveMenu.slot);
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.slot = 0;
                goto L220e90;
            }
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.slot = r[2].uw[0];
        }
    L220e90:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x220ea4)) // CGamePad::Down
            return;
    L220ea4:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().saveMenu.slot);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.word1C = r[2].uw[0];
            }
            else
            {
                r[2].ud[0] = 2;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.word1C = r[2].uw[0];
            }
            r[2].ud[0] = 3;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.slot = 0;
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x22cef0, 0x220efc)) // ComMenuSePlay
                return;
        L220efc:
            r[2].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x220f1c)) // CGamePad::Down
                return;
        L220f1c:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                if (call.callGuest(8, 0x21fd80, 0x220f38)) // ExitSaveSelect
                    return;
            L220f38:
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.timer = 0;
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x220f4c)) // ComMenuSePlay
                    return;
            L220f4c:
                r[2].ud[0] = 1;
                goto L220f5c;
            }
            r[2].ud[0] = 1;
        }
    L220f5c:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x220e40, 0x220e5c, 0x220ea4, 0x220efc, 0x220f1c, 0x220f38, 0x220f4c);

    // SaveMenuKeyMcSelect(): it calls CGamePad::Down, ComMenuSePlay, ExitSaveSelect, CMemoryCardAccess::SetFuncNo,
    // CGamePad::Down2.
    DC_ROUTINE(0x220f70, "SaveMenuKeyMcSelect__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x220f98: goto L220f98;
        case 0x220fe8: goto L220fe8;
        case 0x220ffc: goto L220ffc;
        case 0x221044: goto L221044;
        case 0x221078: goto L221078;
        case 0x22108c: goto L22108c;
        case 0x2210ac: goto L2210ac;
        case 0x2210f4: goto L2210f4;
        case 0x221100: goto L221100;
        case 0x221120: goto L221120;
        case 0x22113c: goto L22113c;
        case 0x221164: goto L221164;
        case 0x221180: goto L221180;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1db0000;
        r[16].ud[0] = sx(world().saveMenu.slot);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x5000;
        if (call.callGuest(8, 0x12b870, 0x220f98)) // CGamePad::Down
            return;
    L220f98:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().saveMenu.slot);
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.slot = 0;
                goto L220fcc;
            }
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.slot = r[2].uw[0];
        }
    L220fcc:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(world().saveMenu.slot);
        if (r[16].ud[0] != r[2].ud[0])
        {
            r[4] = {};
            if (call.callGuest(8, 0x22cef0, 0x220fe8)) // ComMenuSePlay
                return;
        }
    L220fe8:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x20;
        if (call.callGuest(8, 0x12b870, 0x220ffc)) // CGamePad::Down
            return;
    L220ffc:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(world().saveMenu.mode);
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    if (r[3].ud[0] != 0)
                    {
                        goto L221078;
                    }
                    r[1].ud[0] = 0x1db0000;
                    world().saveMenu.step = r[2].uw[0];
                    if (call.callGuest(8, 0x21fd80, 0x221044)) // ExitSaveSelect
                        return;
                L221044:
                    goto L221078;
                }
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).fitToText = 0;
            }
            else
            {
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                if (call.callGuest(8, 0x21fd80, 0x221078)) // ExitSaveSelect
                    return;
            }
        L221078:
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.timer = 0;
            r[4].ud[0] = 2;
            if (call.callGuest(8, 0x22cef0, 0x22108c)) // ComMenuSePlay
                return;
        L22108c:
            r[2].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x2210ac)) // CGamePad::Down
                return;
        L2210ac:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(world().saveMenu.on);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 4;
                    r[1].ud[0] = 0x1db0000;
                    world().saveMenu.step = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(world().saveMenu.slot);
                    r[1].ud[0] = 0x1db0000;
                    mcAccess(call.ram).slot = r[2].uw[0];
                    r[2].ud[0] = 0x1db0000;
                    r[4].ud[0] = 0x1da8280;
                    r[5] = {};
                    if (call.callGuest(8, 0x213b90, 0x2210f4)) // CMemoryCardAccess::SetFuncNo
                        return;
                L2210f4:
                    r[4].ud[0] = 1;
                    if (call.callGuest(8, 0x22cef0, 0x221100)) // ComMenuSePlay
                        return;
                L221100:
                    r[2].ud[0] = 1;
                    goto L221184;
                }
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b8b0, 0x221120)) // CGamePad::Down2
                return;
        L221120:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x20;
                if (call.callGuest(8, 0x12b8b0, 0x22113c)) // CGamePad::Down2
                    return;
            L22113c:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x12;
                    r[1].ud[0] = 0x1db0000;
                    world().saveMenu.step = r[2].uw[0];
                    r[2].ud[0] = 0x1db0000;
                    r[4].ud[0] = 0x1da8280;
                    r[5].ud[0] = 0xa;
                    if (call.callGuest(8, 0x213b90, 0x221164)) // CMemoryCardAccess::SetFuncNo
                        return;
                L221164:
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(world().saveMenu.slot);
                    r[1].ud[0] = 0x1db0000;
                    mcAccess(call.ram).slot = r[2].uw[0];
                    r[4].ud[0] = 1;
                    if (call.callGuest(8, 0x22cef0, 0x221180)) // ComMenuSePlay
                        return;
                }
            }
        L221180:
            r[2].ud[0] = 1;
        }
    L221184:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x220f70, 0x220f98, 0x220fe8, 0x220ffc, 0x221044, 0x221078, 0x22108c, 0x2210ac, 0x2210f4, 0x221100,
               0x221120, 0x22113c, 0x221164, 0x221180);

    // SaveMenuKeyCheckMcType(): it calls CMemoryCardAccess::SetFuncNo.
    DC_ROUTINE(0x2211a0, "SaveMenuKeyCheckMcType__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x221200: goto L221200;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(mcAccess(call.ram).slot);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = 0x1da8280;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + 0x4d4);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4d4));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
            r[5].ud[0] = 2;
            if (r[2].ud[0] != r[5].ud[0])
            {
            }
            else
            {
                r[2].ud[0] = 0x1db0000;
                r[4].ud[0] = 0x1da8280;
                if (call.callGuest(8, 0x213b90, 0x221200)) // CMemoryCardAccess::SetFuncNo
                    return;
            L221200:
                r[2].ud[0] = 5;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                goto L22124c;
            }
            r[2].ud[0] = 0xe;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.message = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = 0xe;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.message = r[2].uw[0];
        }
    L22124c:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2211a0, 0x221200);

    // SaveMenuKeySaveCheck(): it calls McCheckMCPs2, CMemoryCardAccess::SetFuncNo, CMemoryCardAccess::CheckFileNo.
    DC_ROUTINE(0x221730, "SaveMenuKeySaveCheck__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22176c: goto L22176c;
        case 0x2217fc: goto L2217fc;
        case 0x221844: goto L221844;
        case 0x221874: goto L221874;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(mcAccess(call.ram).slot);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = 0x1da8280;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] + 0x4d4);
        r[4] = r[16];
        if (call.callGuest(8, 0x216d50, 0x22176c)) // McCheckMCPs2
            return;
    L22176c:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0xe;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.message = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x20));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[2].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
                if (r[2].ud[0] == 0)
                    goto L2217d0;
            }
            r[2].ud[0] = 0xe;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 6;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.message = r[2].uw[0];
            r[2].ud[0] = 1;
            goto L221884;
        L2217d0:
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x11;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[2].ud[0] = 0x1db0000;
                r[4].ud[0] = 0x1da8280;
                r[5] = {};
                if (call.callGuest(8, 0x213b90, 0x2217fc)) // CMemoryCardAccess::SetFuncNo
                    return;
            L2217fc:
                r[2].ud[0] = 1;
                goto L221884;
            }
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x10));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x10;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[2].ud[0] = 1;
                goto L221884;
            }
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8280;
            r[1].ud[0] = 0x1db0000;
            r[5].ud[0] = sx(world().saveMenu.slot);
            if (call.callGuest(8, 0x215b10, 0x221844)) // CMemoryCardAccess::CheckFileNo
                return;
        L221844:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 9;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
            }
            else
            {
                r[2].ud[0] = 0x1db0000;
                r[4].ud[0] = 0x1da8280;
                r[5] = {};
                if (call.callGuest(8, 0x213b90, 0x221874)) // CMemoryCardAccess::SetFuncNo
                    return;
            L221874:
                r[2].ud[0] = 0xa;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
            }
            r[2].ud[0] = 1;
        }
    L221884:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x221730, 0x22176c, 0x2217fc, 0x221844, 0x221874);

    // SaveMenuKeySave(): it calls McCheckMCPs2, CMemoryCardAccess::CheckFileNo, CMemoryCardAccess::SetFuncNo.
    DC_ROUTINE(0x221980, "SaveMenuKeySave__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2219bc: goto L2219bc;
        case 0x221a3c: goto L221a3c;
        case 0x221a7c: goto L221a7c;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(mcAccess(call.ram).slot);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = 0x1da8280;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] + 0x4d4);
        r[4] = r[16];
        if (call.callGuest(8, 0x216d50, 0x2219bc)) // McCheckMCPs2
            return;
    L2219bc:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0xe;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.message = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x20));
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = 0xe;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[2].ud[0] = 6;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.message = r[2].uw[0];
                r[2].ud[0] = 1;
                goto L221a9c;
            }
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x18));
            r[1].ud[0] = sd(r[2].ud[0]) < 80 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x1db0000;
                r[4].ud[0] = 0x1da8280;
                r[1].ud[0] = 0x1db0000;
                r[5].ud[0] = sx(world().saveMenu.slot);
                if (call.callGuest(8, 0x215b10, 0x221a3c)) // CMemoryCardAccess::CheckFileNo
                    return;
            L221a3c:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0xe;
                    r[1].ud[0] = 0x1db0000;
                    world().saveMenu.step = r[2].uw[0];
                    r[2].ud[0] = 0xb;
                    r[1].ud[0] = 0x1db0000;
                    world().saveMenu.message = r[2].uw[0];
                    r[2].ud[0] = 1;
                    goto L221a9c;
                }
            }
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8280;
            r[5].ud[0] = 5;
            if (call.callGuest(8, 0x213b90, 0x221a7c)) // CMemoryCardAccess::SetFuncNo
                return;
        L221a7c:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().saveMenu.slot);
            r[1].ud[0] = 0x1db0000;
            mcAccess(call.ram).savedSlot = r[2].uw[0];
            r[2].ud[0] = 0xb;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 1;
        }
    L221a9c:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x221980, 0x2219bc, 0x221a3c, 0x221a7c);

    // SaveMenuKeyEndSave(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo.
    DC_ROUTINE(0x221ab0, "SaveMenuKeyEndSave__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x221acc: goto L221acc;
        case 0x221ae8: goto L221ae8;
        case 0x221b04: goto L221b04;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x221acc)) // CGamePad::Down
            return;
    L221acc:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x221ae8)) // CGamePad::Down
                return;
        L221ae8:
            if (r[2].ud[0] == 0)
                goto L221b10;
        }
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x213b90, 0x221b04)) // CMemoryCardAccess::SetFuncNo
            return;
    L221b04:
        r[2].ud[0] = 7;
        r[1].ud[0] = 0x1db0000;
        world().saveMenu.step = r[2].uw[0];
    L221b10:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x221ab0, 0x221acc, 0x221ae8, 0x221b04);

    // SaveMenuKeyLoadDecide(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo, ComMenuSePlay.
    DC_ROUTINE(0x221b30, "SaveMenuKeyLoadDecide__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x221b4c: goto L221b4c;
        case 0x221b94: goto L221b94;
        case 0x221bbc: goto L221bbc;
        case 0x221bd0: goto L221bd0;
        case 0x221bf0: goto L221bf0;
        case 0x221c10: goto L221c10;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x221b4c)) // CGamePad::Down
            return;
    L221b4c:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(world().saveMenu.slot);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = 0x1db0000;
            r[2].ud[0] = 0x1da8280;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x51c));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x1db0000;
                r[4].ud[0] = 0x1da8280;
                r[5] = {};
                if (call.callGuest(8, 0x213b90, 0x221b94)) // CMemoryCardAccess::SetFuncNo
                    return;
            L221b94:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(world().saveMenu.slot);
                r[1].ud[0] = 0x1db0000;
                mcAccess(call.ram).savedSlot = r[2].uw[0];
                r[2].ud[0] = 0xd;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x22cef0, 0x221bbc)) // ComMenuSePlay
                    return;
            L221bbc:
            }
            else
            {
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x221bd0)) // ComMenuSePlay
                    return;
            }
        L221bd0:
            r[2].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x221bf0)) // CGamePad::Down
                return;
        L221bf0:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 7;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x221c10)) // ComMenuSePlay
                    return;
            L221c10:
                r[2].ud[0] = 1;
                goto L221c20;
            }
            r[2].ud[0] = 1;
        }
    L221c20:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x221b30, 0x221b4c, 0x221b94, 0x221bbc, 0x221bd0, 0x221bf0, 0x221c10);

    // SaveMenuKeyLoad(): it calls McCheckMCPs2, CMemoryCardAccess::SetFuncNo.
    DC_ROUTINE(0x221c30, "SaveMenuKeyLoad__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x221c6c: goto L221c6c;
        case 0x221cd8: goto L221cd8;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(mcAccess(call.ram).slot);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = 0x1da8280;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] + 0x4d4);
        r[4] = r[16];
        if (call.callGuest(8, 0x216d50, 0x221c6c)) // McCheckMCPs2
            return;
    L221c6c:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0xe;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.message = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x20));
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = 0xe;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[2].ud[0] = 6;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.message = r[2].uw[0];
                r[2].ud[0] = 1;
                goto L221cf8;
            }
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8280;
            r[5].ud[0] = 6;
            if (call.callGuest(8, 0x213b90, 0x221cd8)) // CMemoryCardAccess::SetFuncNo
                return;
        L221cd8:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().saveMenu.slot);
            r[1].ud[0] = 0x1db0000;
            mcAccess(call.ram).savedSlot = r[2].uw[0];
            r[2].ud[0] = 7;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 1;
        }
    L221cf8:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x221c30, 0x221c6c, 0x221cd8);

    // SaveMenuKeyArart(): it calls CGamePad::Down, ComMenuSePlay.
    DC_ROUTINE(0x221d10, "SaveMenuKeyArart__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x221d5c: goto L221d5c;
        case 0x221d8c: goto L221d8c;
        case 0x221da8: goto L221da8;
        case 0x221dd8: goto L221dd8;
        case 0x221df4: goto L221df4;
        case 0x221e24: goto L221e24;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(world().saveMenu.message);
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (r[3].ud[0] == 0)
                    goto L221e24;
                goto L221de0;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x60;
            if (call.callGuest(8, 0x12b870, 0x221d5c)) // CGamePad::Down
                return;
        L221d5c:
            if (r[2].ud[0] == 0)
                goto L221e24;
            r[2].ud[0] = 3;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(mcAccess(call.ram).slot);
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.slot = r[2].uw[0];
            r[4].ud[0] = 2;
            if (call.callGuest(8, 0x22cef0, 0x221d8c)) // ComMenuSePlay
                return;
        L221d8c:
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x60;
            if (call.callGuest(8, 0x12b870, 0x221da8)) // CGamePad::Down
                return;
        L221da8:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 3;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(mcAccess(call.ram).slot);
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.slot = r[2].uw[0];
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x221dd8)) // ComMenuSePlay
                    return;
            L221dd8:
                goto L221e24;
            L221de0:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x60;
                if (call.callGuest(8, 0x12b870, 0x221df4)) // CGamePad::Down
                    return;
            L221df4:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 3;
                    r[1].ud[0] = 0x1db0000;
                    world().saveMenu.step = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(mcAccess(call.ram).slot);
                    r[1].ud[0] = 0x1db0000;
                    world().saveMenu.slot = r[2].uw[0];
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x221e24)) // ComMenuSePlay
                        return;
                }
            }
        }
    L221e24:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x221d10, 0x221d5c, 0x221d8c, 0x221da8, 0x221dd8, 0x221df4, 0x221e24);

    // SaveMenuKeyNewDirSelect(): it calls CGamePad::Down, CMemoryCardAccess::SetFuncNo, ComMenuSePlay.
    DC_ROUTINE(0x221e40, "SaveMenuKeyNewDirSelect__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x221e5c: goto L221e5c;
        case 0x221e78: goto L221e78;
        case 0x221e90: goto L221e90;
        case 0x221eb0: goto L221eb0;
        case 0x221ee8: goto L221ee8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x12b870, 0x221e5c)) // CGamePad::Down
            return;
    L221e5c:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8280;
            r[5] = {};
            if (call.callGuest(8, 0x213b90, 0x221e78)) // CMemoryCardAccess::SetFuncNo
                return;
        L221e78:
            r[2].ud[0] = 0xf;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x22cef0, 0x221e90)) // ComMenuSePlay
                return;
        L221e90:
            r[2].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x221eb0)) // CGamePad::Down
                return;
        L221eb0:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 3;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(mcAccess(call.ram).slot);
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.slot = r[2].uw[0];
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.timer = 0;
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x221ee8)) // ComMenuSePlay
                    return;
            L221ee8:
                r[2].ud[0] = 1;
                goto L221ef8;
            }
            r[2].ud[0] = 1;
        }
    L221ef8:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x221e40, 0x221e5c, 0x221e78, 0x221e90, 0x221eb0, 0x221ee8);

    // SaveMenuKeyNewDir(): it calls McCheckMCPs2, CMemoryCardAccess::SetFuncNo.
    DC_ROUTINE(0x221f10, "SaveMenuKeyNewDir__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x221f4c: goto L221f4c;
        case 0x221ff8: goto L221ff8;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(mcAccess(call.ram).slot);
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = 0x1da8280;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] + 0x4d4);
        r[4] = r[16];
        if (call.callGuest(8, 0x216d50, 0x221f4c)) // McCheckMCPs2
            return;
    L221f4c:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0xe;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.message = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x20));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
                if (r[2].ud[0] != 0)
                    goto L221fb0;
            }
            r[2].ud[0] = 0xe;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[2].uw[0];
            r[2].ud[0] = 6;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.message = r[2].uw[0];
            r[2].ud[0] = 1;
            goto L222004;
        L221fb0:
            r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x18));
            r[1].ud[0] = sd(r[2].ud[0]) < 400 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0xe;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.step = r[2].uw[0];
                r[2].ud[0] = 0xa;
                r[1].ud[0] = 0x1db0000;
                world().saveMenu.message = r[2].uw[0];
                r[2].ud[0] = 1;
                goto L222004;
            }
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8280;
            r[5].ud[0] = 3;
            if (call.callGuest(8, 0x213b90, 0x221ff8)) // CMemoryCardAccess::SetFuncNo
                return;
        L221ff8:
            r[3].ud[0] = 0xa;
            r[1].ud[0] = 0x1db0000;
            world().saveMenu.step = r[3].uw[0];
        }
    L222004:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x221f10, 0x221f4c, 0x221ff8);

    // InitExistData(): it calls CMemoryCardAccess::InitForMC, printf, CMemoryCardAccess::SetFuncNo,
    // CMemoryCardAccess::Step, McCheckMCPs2.
    DC_ROUTINE(0x223940, "InitExistData__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x223960: goto L223960;
        case 0x223978: goto L223978;
        case 0x2239ac: goto L2239ac;
        case 0x2239bc: goto L2239bc;
        case 0x2239fc: goto L2239fc;
        case 0x223a24: goto L223a24;
        case 0x223a34: goto L223a34;
        case 0x223a50: goto L223a50;
        case 0x223a60: goto L223a60;
        case 0x223990: goto L223990;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1da8280;
        if (call.callGuest(8, 0x213750, 0x223960)) // CMemoryCardAccess::InitForMC
            return;
    L223960:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29ed00;
            if (call.callGuest(8, 0x104698, 0x223978)) // printf
                return;
        L223978:
            r[2] = {};
        }
        else
        {
            r[16] = {};
            goto L223a8c;
        L223990:
            r[1].ud[0] = 0x1db0000;
            mcAccess(call.ram).slot = r[16].uw[0];
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8280;
            r[5] = {};
            if (call.callGuest(8, 0x213b90, 0x2239ac)) // CMemoryCardAccess::SetFuncNo
                return;
        L2239ac:
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1da8280;
            if (call.callGuest(8, 0x213bf0, 0x2239bc)) // CMemoryCardAccess::Step
                return;
        L2239bc:
            if (r[2].ud[0] == 0)
            {
                if (call.checkpoint(32, 0x2239ac))
                    return;
                goto L2239ac;
            }
            if (sd(r[2].ud[0]) >= 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(mcAccess(call.ram).slot);
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = 0x1db0000;
                r[2].ud[0] = 0x1da8280;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[17].ud[0] = sx(r[2].uw[0] + 0x4d4);
                r[4] = r[17];
                if (call.callGuest(8, 0x216d50, 0x2239fc)) // McCheckMCPs2
                    return;
            L2239fc:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1db0000;
                        r[4].ud[0] = 0x1da8280;
                        r[5].ud[0] = 2;
                        if (call.callGuest(8, 0x213b90, 0x223a24)) // CMemoryCardAccess::SetFuncNo
                            return;
                    L223a24:
                        r[2].ud[0] = 0x1db0000;
                        r[4].ud[0] = 0x1da8280;
                        if (call.callGuest(8, 0x213bf0, 0x223a34)) // CMemoryCardAccess::Step
                            return;
                    L223a34:
                        if (r[2].ud[0] == 0)
                        {
                            if (call.checkpoint(32, 0x223a24))
                                return;
                            goto L223a24;
                        }
                        r[2].ud[0] = 0x1db0000;
                        r[4].ud[0] = 0x1da8280;
                        r[5].ud[0] = 0xd;
                        if (call.callGuest(8, 0x213b90, 0x223a50)) // CMemoryCardAccess::SetFuncNo
                            return;
                    L223a50:
                        r[2].ud[0] = 0x1db0000;
                        r[4].ud[0] = 0x1da8280;
                        if (call.callGuest(8, 0x213bf0, 0x223a60)) // CMemoryCardAccess::Step
                            return;
                    L223a60:
                        if (r[2].ud[0] == 0)
                        {
                            if (call.checkpoint(32, 0x223a50))
                                return;
                            goto L223a50;
                        }
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x10));
                            if (r[2].ud[0] != 0)
                            {
                                r[2].ud[0] = 1;
                                goto L223a9c;
                            }
                        }
                    }
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L223a8c:
            r[2].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x223990))
                    return;
                goto L223990;
            }
            r[2] = {};
        }
    L223a9c:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x223940, 0x223960, 0x223978, 0x2239ac, 0x2239bc, 0x2239fc, 0x223a24, 0x223a34, 0x223a50, 0x223a60,
               0x223990);

    // DrawEventItemBoard(int, int, int, int, int, CTexture *): it calls MenuTextureClip, DrawMenu2DSprite.
    DC_ROUTINE(0x225420, "DrawEventItemBoard__FiiiiiP8CTexture", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x22549c: goto L22549c;
        case 0x2254f8: goto L2254f8;
        case 0x2254a8: goto L2254a8;
        default: break;
        }
        call.open(0x80, saves);
        r[11] = r[6];
        r[10] = r[7];
        r[19] = r[8];
        r[18] = r[9];
        r[3].ud[0] = sx(r[11].uw[0] - 0x27);
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L225464;
        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[10].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L225464:
        }
        else
        {
            r[16] = r[4];
            word(call, call.sp() + 0x74) = r[5].uw[0];
            word(call, call.sp() + 0x78) = 0;
            r[2].ud[0] = 0x28;
            word(call, call.sp() + 0x7c) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x74);
            r[5].ud[0] = sx(call.sp() + 0x78);
            r[6].ud[0] = sx(call.sp() + 0x7c);
            r[7] = r[11];
            r[8] = r[10];
            if (call.callGuest(8, 0x22de80, 0x22549c)) // MenuTextureClip
                return;
        L22549c:
            r[17] = {};
            goto L225500;
        L2254a8:
            r[4].ud[0] = sx(word(call, call.sp() + 0x7c));
            r[3].ud[0] = sx(word(call, call.sp() + 0x78));
            r[2].ud[0] = 0x116;
            word(call, call.sp() + 0x60) = r[2].uw[0];
            word(call, call.sp() + 0x64) = r[3].uw[0];
            r[3].ud[0] = 0x28;
            word(call, call.sp() + 0x68) = r[3].uw[0];
            word(call, call.sp() + 0x6c) = r[4].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x74));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            word(call, call.sp() + 0x50) = r[16].uw[0];
            word(call, call.sp() + 0x54) = r[2].uw[0];
            word(call, call.sp() + 0x58) = r[3].uw[0];
            word(call, call.sp() + 0x5c) = r[4].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[6].ud[0] = sx(call.sp() + 0x60);
            r[7] = r[19];
            if (call.callGuest(8, 0x22cf20, 0x2254f8)) // DrawMenu2DSprite
                return;
        L2254f8:
            r[16].ud[0] = sx(r[16].uw[0] + 0x2a);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L225500:
            r[3].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x2254a8))
                    return;
                goto L2254a8;
            }
        }
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x225420, 0x22549c, 0x2254f8, 0x2254a8);

    // GetAddAttachItem(int): a leaf (no calls).
    DC_ROUTINE(0x2255d0, "GetAddAttachItem__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        r[3].ud[0] = sd(r[4].ud[0]) < 91 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 95 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 1;
            }
        }
        return;
    }

    // TransWepNo(int): a leaf (no calls).
    DC_ROUTINE(0x225600, "TransWepNo__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) > 0)
        {
            if (sd(r[4].ud[0]) > 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 21 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[4].uw[0] + 0x100);
                    goto L2256d4;
                }
            }
            r[2].ud[0] = sd(r[4].ud[0]) < 21 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 33 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[4].uw[0] + 0x116);
                    goto L2256d4;
                }
            }
            r[2].ud[0] = sd(r[4].ud[0]) < 33 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 46 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[4].uw[0] + 0x119);
                    goto L2256d4;
                }
            }
            r[2].ud[0] = sd(r[4].ud[0]) < 46 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 58 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[4].uw[0] + 0x11d);
                    goto L2256d4;
                }
            }
            r[2].ud[0] = sd(r[4].ud[0]) < 58 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 70 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[4].uw[0] + 0x121);
                    goto L2256d4;
                }
            }
            r[2].ud[0] = sd(r[4].ud[0]) < 70 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[4].uw[0] + 0x125);
                }
            }
        }
    L2256d4:
        r[2] = r[4];
        return;
    }

    // GetWeaponAttachStatusUp(WEAPON_HAVE *, int): it calls GetWeaponData.
    DC_ROUTINE(0x225970, "GetWeaponAttachStatusUp__FP11WEAPON_HAVEi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x225994: goto L225994;
        case 0x2259c8: goto L2259c8;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[4].uw[0])));
        if (call.callGuest(8, 0x1d0f50, 0x225994)) // GetWeaponData
            return;
    L225994:
        if (r[2].ud[0] == 0)
            goto L2259ac;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
        r[1].ud[0] = sd(r[2].ud[0]) < 257 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
        L2259ac:
            r[2] = {};
        }
        else
        {
            r[2] = {};
            r[5] = {};
            goto L225a70;
        L2259c8:
            r[7].ud[0] = sx(r[5].uw[0] << 5);
            r[3].ud[0] = sx(r[7].uw[0] + r[17].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x28)));
            r[3].ud[0] = sx(r[3].uw[0] - 0x51);
            if (sd(r[3].ud[0]) >= 0)
            {
                r[6].ud[0] = 1;
                r[3].ud[0] = sx(r[5].uw[0] + r[17].uw[0]);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0xe8)));
                r[3].ud[0] = 3;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[6].ud[0] = 2;
                }
                r[3].ud[0] = sx(r[17].uw[0] + r[7].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x28);
                r[1].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[16].uw[0] << 1);
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6)));
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[6].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    goto L225a6c;
                }
                r[3].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[16].ud[0]) < 13 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x8)));
                        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[6].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        goto L225a6c;
                    }
                }
                r[3].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x7)));
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[6].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            }
        L225a6c:
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L225a70:
            r[3].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x2259c8))
                    return;
                goto L2259c8;
            }
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x225970, 0x225994, 0x2259c8);

    // MenuCalcBufAlignment(...): a leaf (no calls).
    DC_ROUTINE(0x22bc00, "MenuCalcBufAlignment__FP1", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = r[4].ud[0] & 0x3f;
        if (sd(r[4].ud[0]) < 0)
        {
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 0x40);
            }
        }
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 6));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[4].ud[0] = sx(r[2].uw[0] << 6);
        }
        r[2] = r[4];
        return;
    }

    // GetNowMapTransAtraMap(int): it calls GetAtoraMaxVillage.
    DC_ROUTINE(0x22bd10, "GetNowMapTransAtraMap__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22bd30: goto L22bd30;
        case 0x22bdb8: goto L22bdb8;
        case 0x22bdd0: goto L22bdd0;
        default: break;
        }
        call.open(0x70, saves);
        r[16] = {};
        r[2].ud[0] = 0x290000;
        r[6].ud[0] = 0x294490;
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = 4;
    L22bd30:
        lq(call.ram, r[6].uw[0], &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x22bd30))
                return;
            goto L22bd30;
        }
        f[3] = word(call, r[6].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0] + 0x4)));
        word(call, r[5].uw[0]) = f[3];
        half(call, r[5].uw[0] + 0x4) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = sd(r[4].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[16] = r[4];
        }
        else
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 11 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[4].ud[0]) < 41 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[4].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                    r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xa)));
                    goto L22bdb0;
                }
            }
            r[2].ud[0] = sd(r[4].ud[0]) < 200 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[16].ud[0] = sx(r[4].uw[0] - 0xc8);
            }
        }
    L22bdb0:
        if (call.callGuest(8, 0x22bc40, 0x22bdb8)) // GetAtoraMaxVillage
            return;
    L22bdb8:
        r[2].ud[0] = sx(r[2].uw[0] - 0x3);
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (call.callGuest(8, 0x22bc40, 0x22bdd0)) // GetAtoraMaxVillage
                return;
        L22bdd0:
            r[16].ud[0] = sx(r[2].uw[0] - 0x3);
        }
        r[2] = r[16];
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x22bd10, 0x22bd30, 0x22bdb8, 0x22bdd0);

    // MenuWorldTrans(CCamera *): it calls MGSetProjection, CCamera::GetCameraMatrix, CCamera::GetPos, sceVu0UnitMatrix,
    // sceVu0MulMatrix, MGSetViewMatrix.
    DC_ROUTINE(0x22bdf0, "MenuWorldTrans__FP7CCamera", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22be10: goto L22be10;
        case 0x22be20: goto L22be20;
        case 0x22be38: goto L22be38;
        case 0x22be48: goto L22be48;
        case 0x22be54: goto L22be54;
        case 0x22be68: goto L22be68;
        case 0x22be78: goto L22be78;
        default: break;
        }
        call.open(0xf0, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x44480000;
        f[12] = r[2].uw[0];
        if (call.callGuest(8, 0x12d960, 0x22be10)) // MGSetProjection
            return;
    L22be10:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1243e0, 0x22be20)) // CCamera::GetCameraMatrix
            return;
    L22be20:
        r[4] = r[16];
        r[5].ud[0] = 1;
        r[25].ud[0] = sx(DC_FIELD(CCamera, vtable, call.ram, r[16].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
        if (call.callGuest(8, r[25].uw[0], 0x22be38))
            return;
    L22be38:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x124670, 0x22be48)) // CCamera::GetPos
            return;
    L22be48:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x1218a8, 0x22be54)) // sceVu0UnitMatrix
            return;
    L22be54:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1215b8, 0x22be68)) // sceVu0MulMatrix
            return;
    L22be68:
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x12dfa0, 0x22be78)) // MGSetViewMatrix
            return;
    L22be78:
        goto out;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x22bdf0, 0x22be10, 0x22be20, 0x22be38, 0x22be48, 0x22be54, 0x22be68, 0x22be78);

    // MenuPolygonDraw(int, void (*)() *): it calls CCamera::SetRef, CCamera::SetPos, MGGetPLight, MGGetAmbient,
    // sceVu0Normalize, MGSetPLight, MGSetAmbient.
    DC_ROUTINE(0x22be90, "MenuPolygonDraw__FiPFv_v", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22bee0: goto L22bee0;
        case 0x22bef4: goto L22bef4;
        case 0x22bf04: goto L22bf04;
        case 0x22bf30: goto L22bf30;
        case 0x22bf5c: goto L22bf5c;
        case 0x22bf68: goto L22bf68;
        case 0x22bfa8: goto L22bfa8;
        case 0x22bfd0: goto L22bfd0;
        case 0x22bfdc: goto L22bfdc;
        case 0x22bfe4: goto L22bfe4;
        case 0x22bff4: goto L22bff4;
        case 0x22c000: goto L22c000;
        default: break;
        }
        call.open(0x190, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2944e0;
        r[5].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2944f0;
        r[3].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da08d0;
        if (call.callGuest(8, 0x124310, 0x22bee0)) // CCamera::SetRef
            return;
    L22bee0:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da08d0;
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x124290, 0x22bef4)) // CCamera::SetPos
            return;
    L22bef4:
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x294500;
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[3].ud[0] = 4;
    L22bf04:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x22bf04))
                return;
            goto L22bf04;
        }
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = 0x294540;
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[3].ud[0] = 4;
    L22bf30:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x22bf30))
                return;
            goto L22bf30;
        }
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5].ud[0] = sx(call.sp() + 0x130);
        if (call.callGuest(8, 0x12dcb0, 0x22bf5c)) // MGGetPLight
            return;
    L22bf5c:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x12dd30, 0x22bf68)) // MGGetAmbient
            return;
    L22bf68:
        r[2].ud[0] = 0x42a00000;
        word(call, call.sp() + 0xe8) = r[2].uw[0];
        word(call, call.sp() + 0xe4) = r[2].uw[0];
        word(call, call.sp() + 0xe0) = r[2].uw[0];
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, call.sp() + 0xec) = f[0];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x294580;
        r[5].ud[0] = sx(call.sp() + 0x170);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[4].ud[0] = sx(call.sp() + 0x180);
        if (call.callGuest(8, 0x121648, 0x22bfa8)) // sceVu0Normalize
            return;
    L22bfa8:
        f[0] = word(call, call.sp() + 0x180);
        word(call, call.sp() + 0x50) = f[0];
        f[0] = word(call, call.sp() + 0x184);
        word(call, call.sp() + 0x60) = f[0];
        f[0] = word(call, call.sp() + 0x188);
        word(call, call.sp() + 0x70) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x12dc20, 0x22bfd0)) // MGSetPLight
            return;
    L22bfd0:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x12dd00, 0x22bfdc)) // MGSetAmbient
            return;
    L22bfdc:
        if (call.callGuest(8, r[16].uw[0], 0x22bfe4))
            return;
    L22bfe4:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5].ud[0] = sx(call.sp() + 0x130);
        if (call.callGuest(8, 0x12dc20, 0x22bff4)) // MGSetPLight
            return;
    L22bff4:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x12dd00, 0x22c000)) // MGSetAmbient
            return;
    L22c000:
        goto out;
    out:
        call.close(0x190, saves);
    }
    DC_RESUMES(0x22be90, 0x22bee0, 0x22bef4, 0x22bf04, 0x22bf30, 0x22bf5c, 0x22bf68, 0x22bfa8, 0x22bfd0, 0x22bfdc,
               0x22bfe4, 0x22bff4, 0x22c000);

    // ClsMes::AutoSetSub(CCharacter *, CCharacter *, int *): it calls GetScrPosFromChar.
    DC_ROUTINE(0x14cfe0, "AutoSetSub__6ClsMesFP10CCharacterP10CCharacterPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14d008: goto L14d008;
        case 0x14d018: goto L14d018;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[6];
        r[16] = r[7];
        r[4] = r[5];
        r[5] = r[16];
        if (call.callGuest(8, 0x14c980, 0x14d008)) // GetScrPosFromChar
            return;
    L14d008:
        r[4] = r[17];
        r[5].ud[0] = sx(r[16].uw[0] + 0x8);
        if (call.callGuest(8, 0x14c980, 0x14d018)) // GetScrPosFromChar
            return;
    L14d018:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x14cfe0, 0x14d008, 0x14d018);

    // ClsMes::AutoSet(int *): it calls CheckPosInOutForRect, GetDisPosToRect, fptosi.
    DC_ROUTINE(0x14d030, "AutoSet__6ClsMesFPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x14d0c0: goto L14d0c0;
        case 0x14d0b4: goto L14d0b4;
        case 0x14d23c: goto L14d23c;
        case 0x14d27c: goto L14d27c;
        case 0x14d20c: goto L14d20c;
        case 0x14d200: goto L14d200;
        case 0x14d318: goto L14d318;
        case 0x14d33c: goto L14d33c;
        case 0x14d2b8: goto L14d2b8;
        case 0x14d2ac: goto L14d2ac;
        case 0x14d390: goto L14d390;
        case 0x14d384: goto L14d384;
        case 0x14d4f4: goto L14d4f4;
        case 0x14d520: goto L14d520;
        default: break;
        }
        call.open(0x1c0, saves);
        r[16] = r[4];
        r[23].ud[0] = sx(word(call, r[5].uw[0]));
        r[17].ud[0] = sx(word(call, r[5].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
        word(call, call.sp() + 0xa0) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0xc));
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[2].ud[0] = 0xca;
        r[3].ud[0] = 0x8a;
        r[6].ud[0] = sx(DC_FIELD(ClsMes, frameWidth, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[6].ud[0]) < 203 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2] = r[6];
        }
        r[6].ud[0] = sx(DC_FIELD(ClsMes, frameHeight, call.ram, r[16].uw[0]));
        r[1].ud[0] = sd(r[6].ud[0]) < 139 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3] = r[6];
        }
        r[19] = {};
        goto L14d1d4;
    L14d0b4:
        r[18] = {};
        goto L14d1c4;
    L14d0c0:
        r[6].ud[0] = sx(r[19].uw[0] << 1);
        r[6].ud[0] = sx(r[6].uw[0] + r[19].uw[0]);
        r[7].ud[0] = sx(r[6].uw[0] << 4);
        r[8].ud[0] = sx(r[7].uw[0] + call.sp());
        r[6].ud[0] = sx(r[18].uw[0] << 4);
        r[10].ud[0] = sx(r[6].uw[0] + r[8].uw[0]);
        r[8].ud[0] = sx(r[10].uw[0] + 0xdc);
        word(call, r[8].uw[0]) = r[3].uw[0];
        if (r[18].ud[0] == 0)
        {
            word(call, r[10].uw[0] + 0xd0) = 0;
        }
        else
        {
            r[9].ud[0] = 0x260;
            r[9].ud[0] = sx(r[9].uw[0] - r[2].uw[0]);
            r[9].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[9].uw[0]);
            r[9].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[9].uw[0]) >> 1));
            r[10].ud[0] = sx(r[10].uw[0] + 0xd0);
            word(call, r[10].uw[0]) = r[9].uw[0];
            r[9].ud[0] = sx(word(call, r[10].uw[0]));
            r[9].ud[0] = sx(r[9].uw[0] + 0x10);
            word(call, r[10].uw[0]) = r[9].uw[0];
        }
        if (r[19].ud[0] == 0)
        {
            r[9].ud[0] = sx(r[7].uw[0] + call.sp());
            r[9].ud[0] = sx(r[6].uw[0] + r[9].uw[0]);
            word(call, r[9].uw[0] + 0xd4) = 0;
        }
        else
        {
            r[9].ud[0] = 0x1a0;
            r[9].ud[0] = sx(r[9].uw[0] - r[3].uw[0]);
            r[9].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[9].uw[0]);
            r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[9].uw[0]) >> 1));
            r[9].ud[0] = sx(r[7].uw[0] + call.sp());
            r[9].ud[0] = sx(r[6].uw[0] + r[9].uw[0]);
            r[11].ud[0] = sx(r[9].uw[0] + 0xd4);
            word(call, r[11].uw[0]) = r[10].uw[0];
            r[9].ud[0] = sx(word(call, r[11].uw[0]));
            r[9].ud[0] = sx(r[9].uw[0] + 0x10);
            word(call, r[11].uw[0]) = r[9].uw[0];
        }
        if (r[18].ud[0] != 0)
        {
            r[9].ud[0] = 2;
            if (r[18].ud[0] != r[9].ud[0])
                goto L14d18c;
        }
        r[9].ud[0] = sx(r[2].uw[0] + 0x10);
        r[7].ud[0] = sx(r[7].uw[0] + call.sp());
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        word(call, r[6].uw[0] + 0xd8) = r[9].uw[0];
        goto L14d198;
    L14d18c:
        r[7].ud[0] = sx(r[7].uw[0] + call.sp());
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        word(call, r[6].uw[0] + 0xd8) = r[2].uw[0];
    L14d198:
        if (r[19].ud[0] != 0)
        {
            r[6].ud[0] = 2;
            if (r[19].ud[0] != r[6].ud[0])
                goto L14d1bc;
        }
        r[6].ud[0] = sx(r[3].uw[0] + 0x10);
        word(call, r[8].uw[0]) = r[6].uw[0];
        goto L14d1c0;
    L14d1bc:
        word(call, r[8].uw[0]) = r[3].uw[0];
    L14d1c0:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L14d1c4:
        r[6].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14d0c0))
                return;
            goto L14d0c0;
        }
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
    L14d1d4:
        r[6].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x14d0b4))
                return;
            goto L14d0b4;
        }
        r[20] = {};
        r[21] = {};
        r[2].ud[0] = sx(DC_FIELD(ClsMes, anchorMode, call.ram, r[16].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[19] = {};
            goto L14d294;
        L14d200:
            r[18] = {};
            goto L14d284;
        L14d20c:
            r[2].ud[0] = sx(r[19].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = sx(r[18].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[30].ud[0] = sx(r[2].uw[0] + 0xd0);
            r[4] = r[30];
            r[5] = r[23];
            r[6] = r[17];
            if (call.callGuest(8, 0x14c880, 0x14d23c)) // CheckPosInOutForRect
                return;
        L14d23c:
            r[3].ud[0] = sx(r[19].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[6].ud[0] = sx(r[3].uw[0] + call.sp());
            r[3].ud[0] = sx(r[18].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[22].ud[0] = sx(r[3].uw[0] + 0x160);
            word(call, r[22].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[22].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[4] = r[30];
                r[5].ud[0] = sx(word(call, call.sp() + 0xa0));
                r[6].ud[0] = sx(word(call, call.sp() + 0xb0));
                if (call.callGuest(8, 0x14c880, 0x14d27c)) // CheckPosInOutForRect
                    return;
            L14d27c:
                word(call, r[22].uw[0]) = r[2].uw[0];
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L14d284:
            r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14d20c))
                    return;
                goto L14d20c;
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L14d294:
            r[2].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14d200))
                    return;
                goto L14d200;
            }
            r[19] = {};
            goto L14d368;
        L14d2ac:
            r[18] = {};
            goto L14d358;
        L14d2b8:
            r[2].ud[0] = sx(r[19].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[22].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[22].uw[0] + call.sp());
            r[30].ud[0] = sx(r[18].uw[0] << 2);
            r[3].ud[0] = sx(r[30].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x160));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0xffffffffbf800000ull;
                word(call, r[3].uw[0] + 0x190) = r[2].uw[0];
            }
            r[2].ud[0] = sx(r[19].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = sx(r[18].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + 0xd0);
            word(call, call.sp() + 0xc0) = r[2].uw[0];
            r[4].ud[0] = sx(word(call, call.sp() + 0xc0));
            r[5] = r[23];
            r[6] = r[17];
            if (call.callGuest(8, 0x14c900, 0x14d318)) // GetDisPosToRect
                return;
        L14d318:
            r[2].ud[0] = sx(r[22].uw[0] + call.sp());
            r[2].ud[0] = sx(r[30].uw[0] + r[2].uw[0]);
            r[22].ud[0] = sx(r[2].uw[0] + 0x190);
            word(call, r[22].uw[0]) = f[0];
            r[4].ud[0] = sx(word(call, call.sp() + 0xc0));
            r[5].ud[0] = sx(word(call, call.sp() + 0xa0));
            r[6].ud[0] = sx(word(call, call.sp() + 0xb0));
            if (call.callGuest(8, 0x14c900, 0x14d33c)) // GetDisPosToRect
                return;
        L14d33c:
            f[1] = word(call, r[22].uw[0]);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L14d354;
            }
            word(call, r[22].uw[0]) = f[0];
        L14d354:
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L14d358:
            r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14d2b8))
                    return;
                goto L14d2b8;
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L14d368:
            r[2].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14d2ac))
                    return;
                goto L14d2ac;
            }
            f[1] = 0;
            r[19] = {};
            goto L14d3f4;
        L14d384:
            r[18] = {};
            goto L14d3e4;
        L14d390:
            r[2].ud[0] = sx(r[19].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            f[2] = word(call, r[2].uw[0] + 0x190);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[2], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L14d3e0;
            }
            {
                const bool c = bozo::ps2f::lt(f[1], f[2]);
                call.leaveCondition(c);
                if (!c)
                    goto L14d3e0;
            }
            r[20] = r[18];
            r[21] = r[19];
            f[1] = f[2];
        L14d3e0:
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L14d3e4:
            r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14d390))
                    return;
                goto L14d390;
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L14d3f4:
            r[2].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x14d384))
                    return;
                goto L14d384;
            }
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] - 0x1);
            r[2].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[20].ud[0] = call.ctx->hi;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            if (r[2].ud[0] == 0)
            {
                call.ctx->pc = 0x14d42c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[21].ud[0] = call.ctx->lo;
        }
        r[2].ud[0] = sx(r[21].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[3].ud[0] = sx(r[20].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xd0));
        DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xd4));
        DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]) = r[2].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameWidth, call.ram, r[16].uw[0]));
        r[1].ud[0] = sd(r[3].ud[0]) < 202 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0xca;
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
            r[2].ud[0] = sx(DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameHeight, call.ram, r[16].uw[0]));
        r[1].ud[0] = sd(r[3].ud[0]) < 138 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x8a;
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
            r[2].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        if (r[20].ud[0] == 0)
        {
            r[2].ud[0] = sx(DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + 0x10);
            DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        if (r[21].ud[0] == 0)
        {
            r[2].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + 0x10);
            DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]) = r[2].uw[0];
        }
        f[0] = DC_FIELD(ClsMes, cellW, call.ram, r[16].uw[0]);
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40a00000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x14d4f4)) // fptosi
            return;
    L14d4f4:
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        DC_FIELD(ClsMes, x, call.ram, r[16].uw[0]) = r[2].uw[0];
        f[0] = DC_FIELD(ClsMes, cellH, call.ram, r[16].uw[0]);
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x3fc00000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x14d520)) // fptosi
            return;
    L14d520:
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        DC_FIELD(ClsMes, y, call.ram, r[16].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, tailOn, call.ram, r[16].uw[0]));
        if (r[3].ud[0] != 0)
        {
            DC_FIELD(ClsMes, tailTargetX, call.ram, r[16].uw[0]) = r[23].uw[0];
            DC_FIELD(ClsMes, tailTargetY, call.ram, r[16].uw[0]) = r[17].uw[0];
        }
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameWidth, call.ram, r[16].uw[0]));
        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        DC_FIELD(ClsMes, centerX, call.ram, r[16].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameHeight, call.ram, r[16].uw[0]));
        r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
        r[3].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        DC_FIELD(ClsMes, centerY, call.ram, r[16].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(ClsMes, tailOn, call.ram, r[16].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[6].ud[0] = sx(DC_FIELD(ClsMes, tailTargetX, call.ram, r[16].uw[0]));
            r[4].ud[0] = sx(DC_FIELD(ClsMes, frameWidth, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 2));
            r[5].ud[0] = sx(DC_FIELD(ClsMes, frameX, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                DC_FIELD(ClsMes, tailBaseX, call.ram, r[16].uw[0]) = r[3].uw[0];
            }
            else
            {
                r[3].ud[0] = sx(r[4].uw[0] << 1);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 2));
                r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
                r[1].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    DC_FIELD(ClsMes, tailBaseX, call.ram, r[16].uw[0]) = r[3].uw[0];
                    goto L14d5cc;
                }
                DC_FIELD(ClsMes, tailBaseX, call.ram, r[16].uw[0]) = r[6].uw[0];
            }
        L14d5cc:
            r[6].ud[0] = sx(DC_FIELD(ClsMes, tailTargetY, call.ram, r[16].uw[0]));
            r[4].ud[0] = sx(DC_FIELD(ClsMes, frameHeight, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[4].uw[0]) >> 2));
            r[5].ud[0] = sx(DC_FIELD(ClsMes, frameY, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                DC_FIELD(ClsMes, tailBaseY, call.ram, r[16].uw[0]) = r[3].uw[0];
                goto L14d624;
            }
            r[3].ud[0] = sx(r[4].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 2));
            r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            r[1].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                DC_FIELD(ClsMes, tailBaseY, call.ram, r[16].uw[0]) = r[3].uw[0];
                goto L14d624;
            }
            DC_FIELD(ClsMes, tailBaseY, call.ram, r[16].uw[0]) = r[6].uw[0];
        }
    L14d624:
        goto out;
    out:
        call.close(0x1c0, saves);
    }
    DC_RESUMES(0x14d030, 0x14d0c0, 0x14d0b4, 0x14d23c, 0x14d27c, 0x14d20c, 0x14d200, 0x14d318, 0x14d33c, 0x14d2b8,
               0x14d2ac, 0x14d390, 0x14d384, 0x14d4f4, 0x14d520);

    // EdGetItemFile(int, char *, char *): it calls BtGetItemNamePath.
    DC_ROUTINE(0x173350, "EdGetItemFile__FiPcPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x173370: goto L173370;
        default: break;
        }
        call.open(0x10, saves);
        r[2] = r[4];
        r[4] = r[5];
        r[5] = r[6];
        r[6] = r[2];
        if (call.callGuest(8, 0x1b7120, 0x173370)) // BtGetItemNamePath
            return;
    L173370:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x173350, 0x173370);

    // EditExit(): it calls EditSave, MGSetBGColor, StopAllSound, ReadBGSync, SndAmbientStop, SndBgmFadeOutStop,
    // SndBgmStop, SndBgmInit and others.
    DC_ROUTINE(0x177d40, "EditExit__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x177d50: goto L177d50;
        case 0x177d70: goto L177d70;
        case 0x177d78: goto L177d78;
        case 0x177d80: goto L177d80;
        case 0x177d90: goto L177d90;
        case 0x177da8: goto L177da8;
        case 0x177db0: goto L177db0;
        case 0x177db8: goto L177db8;
        case 0x177dc0: goto L177dc0;
        case 0x177dc8: goto L177dc8;
        case 0x177dd0: goto L177dd0;
        case 0x177ddc: goto L177ddc;
        case 0x177df0: goto L177df0;
        case 0x177dfc: goto L177dfc;
        case 0x177e08: goto L177e08;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x177bf0, 0x177d50)) // EditSave
            return;
    L177d50:
        f[13] = 0;
        f[14] = f[13];
        r[2].ud[0] = 0x43000000;
        f[15] = r[2].uw[0];
        f[12] = f[13];
        if (call.callGuest(8, 0x12e090, 0x177d70)) // MGSetBGColor
            return;
    L177d70:
        if (call.callGuest(8, 0x177750, 0x177d78)) // StopAllSound
            return;
    L177d78:
        if (call.callGuest(8, 0x13ee30, 0x177d80)) // ReadBGSync
            return;
    L177d80:
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x177d78))
                return;
            goto L177d78;
        }
        if (call.callGuest(8, 0x15b190, 0x177d90)) // SndAmbientStop
            return;
    L177d90:
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).mapJumpBgmStop);
        if (r[2].ud[0] != 0)
        {
            if (call.callGuest(8, 0x159c50, 0x177da8)) // SndBgmFadeOutStop
                return;
        L177da8:
            if (call.callGuest(8, 0x159ba0, 0x177db0)) // SndBgmStop
                return;
        L177db0:
            if (call.callGuest(8, 0x159930, 0x177db8)) // SndBgmInit
                return;
        }
    L177db8:
        if (call.callGuest(8, 0x171ad0, 0x177dc0)) // EdStopSoundSrc
            return;
    L177dc0:
        if (call.callGuest(8, 0x15a450, 0x177dc8)) // SndStopAllSe
            return;
    L177dc8:
        if (call.callGuest(8, 0x159350, 0x177dd0)) // SndStep
            return;
    L177dd0:
        r[4] = {};
        if (call.callGuest(8, 0x12e270, 0x177ddc)) // MGScisioringForce
            return;
    L177ddc:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5] = {};
        if (call.callGuest(8, 0x12b5e0, 0x177df0)) // CGamePad::KeyLock
            return;
    L177df0:
        r[4].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x189820, 0x177dfc)) // EdGetFadeColor
            return;
    L177dfc:
        r[4].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x12e210, 0x177e08)) // MGSetBGColor
            return;
    L177e08:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x177d40, 0x177d50, 0x177d70, 0x177d78, 0x177d80, 0x177d90, 0x177da8, 0x177db0, 0x177db8, 0x177dc0,
               0x177dc8, 0x177dd0, 0x177ddc, 0x177df0, 0x177dfc, 0x177e08);
    // It calls SndBgmFadeOutStop, which waits for vblanks (DC_WAITS): so does it.
    DC_WAITS(0x177d40);

    // HitValueEntry(CHitValue *, float *, int, int, CFrame *): it calls CHitValue::EntryValue.
    DC_ROUTINE(0x1b6300, "HitValueEntry__FP9CHitValuePfiiP6CFrame", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1b633c: goto L1b633c;
        case 0x1b6314: goto L1b6314;
        default: break;
        }
        call.open(0x10, saves);
        r[9] = {};
        goto L1b6348;
    L1b6314:
        r[3].ud[0] = sx(r[9].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[9].uw[0]);
        r[10].ud[0] = sx(r[3].uw[0] << 5);
        r[3].ud[0] = sx(r[10].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x5c));
        if (r[3].ud[0] == 0)
        {
            r[4].ud[0] = sx(r[4].uw[0] + r[10].uw[0]);
            if (call.callGuest(8, 0x1b6370, 0x1b633c)) // CHitValue::EntryValue
                return;
        L1b633c:
        }
        else
        {
            r[9].ud[0] = sx(r[9].uw[0] + 0x1);
        L1b6348:
            r[3].ud[0] = sd(r[9].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1b6314))
                    return;
                goto L1b6314;
            }
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1b6300, 0x1b633c, 0x1b6314);

    // CHitValue::EntryValue(float *, int, int, CFrame *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x1b6370, "EntryValue__9CHitValueFPfiiP6CFrame", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1b63a4: goto L1b63a4;
        case 0x1b63f4: goto L1b63f4;
        case 0x1b6430: goto L1b6430;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[6];
        r[17] = r[7];
        r[16].ud[0] = 0x2710;
        r[4] = {};
        goto L1b63c0;
    L1b63a4:
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        word(call, r[2].uw[0] + 0x28) = r[3].uw[0];
        f[0] = gpWord(call, -0x7ad8);
        word(call, r[2].uw[0] + 0x14) = f[0];
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1b63c0:
        r[2].ud[0] = sd(r[4].ud[0]) < 5 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b63a4))
                return;
            goto L1b63a4;
        }
        DC_FIELD(CHitValue, kind, call.ram, r[19].uw[0]) = r[17].uw[0];
        DC_FIELD(CHitValue, alpha, call.ram, r[19].uw[0]) = 0;
        r[2].ud[0] = 0x40400000;
        DC_FIELD(CHitValue, alphaStep, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 1;
        DC_FIELD(CHitValue, active, call.ram, r[19].uw[0]) = r[2].uw[0];
        DC_FIELD(CHitValue, frame, call.ram, r[19].uw[0]) = r[8].uw[0];
        r[4] = r[19];
        if (call.callGuest(8, 0x121830, 0x1b63f4)) // sceVu0CopyVector
            return;
    L1b63f4:
        r[3].ud[0] = 0x3f800000;
        DC_FIELD(CHitValue, posW, call.ram, r[19].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(0xffffffff);
        if (r[17].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(0xfffffffe);
            DC_FIELD(CHitValue, digit0, call.ram, r[19].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 1;
            DC_FIELD(CHitValue, fadeDigit, call.ram, r[19].uw[0]) = r[3].uw[0];
        }
        else
        {
            r[5] = {};
            r[6].ud[0] = 4;
            goto L1b64a0;
        L1b6430:
            bozo::div(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[16].uw[0]);
            if (r[16].ud[0] == 0)
            {
                call.ctx->pc = 0x1b643c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[4].ud[0] = call.ctx->lo;
            if (sd(r[4].ud[0]) > 0)
            {
                r[5].ud[0] = 1;
            }
            if (r[6].ud[0] != 0)
            {
                if (r[5].ud[0] == 0)
                    goto L1b6484;
            }
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            word(call, r[3].uw[0] + 0x28) = r[4].uw[0];
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[16].uw[0]);
            r[18].ud[0] = sx(r[18].uw[0] - r[3].uw[0]);
            r[1].ud[0] = sd(r[16].ud[0]) < 9 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                DC_FIELD(CHitValue, fadeDigit, call.ram, r[19].uw[0]) = r[6].uw[0];
            }
        L1b6484:
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
            if (r[3].ud[0] == 0)
            {
                call.ctx->pc = 0x1b6494; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[16].ud[0] = call.ctx->lo;
            r[6].ud[0] = sx(r[6].uw[0] - 0x1);
        L1b64a0:
            if (sd(r[6].ud[0]) >= 0)
            {
                if (call.checkpoint(32, 0x1b6430))
                    return;
                goto L1b6430;
            }
            r[3].ud[0] = 2;
            if (r[17].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[17].ud[0] != r[3].ud[0])
                {
                    if (r[17].ud[0] != 0)
                    {
                        goto L1b6534;
                    }
                    DC_FIELD(CHitValue, digitU, call.ram, r[19].uw[0]) = 0;
                    r[3].ud[0] = 0x9e;
                    DC_FIELD(CHitValue, digitV, call.ram, r[19].uw[0]) = r[3].uw[0];
                    r[3].ud[0] = 0xc;
                    DC_FIELD(CHitValue, digitWidth, call.ram, r[19].uw[0]) = r[3].uw[0];
                    r[3].ud[0] = 0x12;
                    DC_FIELD(CHitValue, digitHeight, call.ram, r[19].uw[0]) = r[3].uw[0];
                    goto L1b6534;
                }
                DC_FIELD(CHitValue, digitU, call.ram, r[19].uw[0]) = 0;
                r[3].ud[0] = 0x8c;
                DC_FIELD(CHitValue, digitV, call.ram, r[19].uw[0]) = r[3].uw[0];
                r[3].ud[0] = 0xc;
                DC_FIELD(CHitValue, digitWidth, call.ram, r[19].uw[0]) = r[3].uw[0];
                r[3].ud[0] = 0x12;
                DC_FIELD(CHitValue, digitHeight, call.ram, r[19].uw[0]) = r[3].uw[0];
                goto L1b6534;
            }
            DC_FIELD(CHitValue, digitU, call.ram, r[19].uw[0]) = 0;
            r[3].ud[0] = 0x7c;
            DC_FIELD(CHitValue, digitV, call.ram, r[19].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0xc;
            DC_FIELD(CHitValue, digitWidth, call.ram, r[19].uw[0]) = r[3].uw[0];
            r[3].ud[0] = 0x12;
            DC_FIELD(CHitValue, digitHeight, call.ram, r[19].uw[0]) = r[3].uw[0];
        }
    L1b6534:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1b6370, 0x1b63a4, 0x1b63f4, 0x1b6430);

    // EastKingEventDraw(): it calls AllFadeForMenu, MenuTextureReload, CTextureManager::GetTexture,
    // DrawFullSizePicture, EastKingMsgDraw.
    DC_ROUTINE(0x233340, "EastKingEventDraw__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x233354: goto L233354;
        case 0x233374: goto L233374;
        case 0x233394: goto L233394;
        case 0x2333dc: goto L2333dc;
        case 0x2333f4: goto L2333f4;
        case 0x2333fc: goto L2333fc;
        case 0x233510: goto L233510;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = 0x80;
        if (call.callGuest(8, 0x22d280, 0x233354)) // AllFadeForMenu
            return;
    L233354:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKing.ready));
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(world().eastKing.argument);
            if (call.callGuest(8, 0x22d0e0, 0x233374)) // MenuTextureReload
                return;
        L233374:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29f2a8;
            r[1].ud[0] = 0x1db0000;
            r[6].ud[0] = sx(world().eastKing.argument);
            if (call.callGuest(8, 0x1312d0, 0x233394)) // CTextureManager::GetTexture
                return;
        L233394:
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKing.which));
            r[3].ud[0] = 2;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1db0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKingMsg.message));
                r[3].ud[0] = 0x12f;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29f2b0;
                    r[1].ud[0] = 0x1db0000;
                    r[6].ud[0] = sx(world().eastKing.argument);
                    if (call.callGuest(8, 0x1312d0, 0x2333dc)) // CTextureManager::GetTexture
                        return;
                }
            }
        L2333dc:
            r[4] = r[2];
            r[5] = {};
            r[6] = {};
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x2327d0, 0x2333f4)) // DrawFullSizePicture
                return;
        L2333f4:
            if (call.callGuest(8, 0x232c60, 0x2333fc)) // EastKingMsgDraw
                return;
        }
    L2333fc:
        r[4] = {};
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKing.state));
        r[2].ud[0] = 4;
        if (r[3].ud[0] == r[2].ud[0])
            goto L2334ac;
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (r[3].ud[0] != 0)
                {
                    goto L2334ec;
                }
                r[3].ud[0] = 0x80;
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(world().eastKing.frames);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[4].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                goto L2334ec;
            }
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(world().eastKing.frames);
            r[4].ud[0] = sx(r[2].uw[0] << 1);
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKing.which));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKingMsg.message));
                r[2].ud[0] = 0x12e;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(world().eastKing.frames);
                    r[2].ud[0] = sx(r[3].uw[0] << 1);
                    r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    goto L2334ec;
                L2334ac:
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKing.which));
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1db0000;
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKingMsg.message));
                        r[2].ud[0] = 0x12f;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[4].ud[0] = 0x80;
                            r[1].ud[0] = 0x1db0000;
                            r[3].ud[0] = sx(world().eastKing.frames);
                            r[2].ud[0] = sx(r[3].uw[0] << 1);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[4].ud[0] = sx(r[4].uw[0] - r[2].uw[0]);
                        }
                    }
                }
            }
        }
    L2334ec:
        if (sd(r[4].ud[0]) < 0)
        {
            r[4] = {};
        }
        r[1].ud[0] = sd(r[4].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4].ud[0] = 0x80;
        }
        if (call.callGuest(8, 0x22d280, 0x233510)) // AllFadeForMenu
            return;
    L233510:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x233340, 0x233354, 0x233374, 0x233394, 0x2333dc, 0x2333f4, 0x2333fc, 0x233510);

    // GetNowManualPartTgaNum(): a leaf (no calls).
    DC_ROUTINE(0x233520, "GetNowManualPartTgaNum__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(manualMenu(call.ram).part);
        r[2].ud[0] = sx(r[3].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x2956d0;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(manualMenu(call.ram).page);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        return;
    }

    // ManualImgLoad(): it calls ReadBGSync, BreakReadBG, GetPathReadDifferntLang, strcat, sprintf,
    // MenuCalcBufAlignment, StartReadBG, LoadFileBG and others.
    DC_ROUTINE(0x2335d0, "ManualImgLoad__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2335e8: goto L2335e8;
        case 0x233608: goto L233608;
        case 0x233614: goto L233614;
        case 0x233628: goto L233628;
        case 0x233660: goto L233660;
        case 0x233674: goto L233674;
        case 0x233680: goto L233680;
        case 0x233694: goto L233694;
        case 0x2336b4: goto L2336b4;
        case 0x2336fc: goto L2336fc;
        case 0x233710: goto L233710;
        case 0x233724: goto L233724;
        case 0x233738: goto L233738;
        case 0x233740: goto L233740;
        default: break;
        }
        call.open(0x80, saves);
        if (call.callGuest(8, 0x13ee30, 0x2335e8)) // ReadBGSync
            return;
    L2335e8:
        if (r[2].ud[0] != 0)
            goto L233600;
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).imagesEntered));
        if (r[2].ud[0] != 0)
        {
        L233600:
            if (call.callGuest(8, 0x13eec0, 0x233608)) // BreakReadBG
                return;
        }
    L233608:
        r[4].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x22ba50, 0x233614)) // GetPathReadDifferntLang
            return;
    L233614:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29f2b8;
        if (call.callGuest(8, 0x1052f0, 0x233628)) // strcat
            return;
    L233628:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(manualMenu(call.ram).part);
        r[3].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(manualMenu(call.ram).page);
        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[4];
        r[6] = r[16];
        if (call.callGuest(8, 0x105058, 0x233660)) // sprintf
            return;
    L233660:
        r[1].ud[0] = 0x1db0000;
        r[17].ud[0] = sx(manualMenu(call.ram).readBuffer);
        r[4] = r[17];
        if (call.callGuest(8, 0x22bc00, 0x233674)) // MenuCalcBufAlignment
            return;
    L233674:
        r[17] = r[2];
        if (call.callGuest(8, 0x13ecc0, 0x233680)) // StartReadBG
            return;
    L233680:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x7c);
        if (call.callGuest(8, 0x13eab0, 0x233694)) // LoadFileBG
            return;
    L233694:
        r[2].ud[0] = sx(word(call, call.sp() + 0x7c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[4] = r[17];
        if (call.callGuest(8, 0x22bc00, 0x2336b4)) // MenuCalcBufAlignment
            return;
    L2336b4:
        r[17] = r[2];
        r[2].ud[0] = sx(r[16].uw[0] - 0xb);
        r[1].ud[0] = r[2].ud[0] < 0x2 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = sx(r[16].uw[0] - 0x15);
            r[1].ud[0] = r[2].ud[0] < 0x2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x1f;
                if (r[16].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x2a;
                    if (r[16].ud[0] != r[2].ud[0])
                        goto L233738;
                }
            }
        }
        r[4].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x22ba50, 0x2336fc)) // GetPathReadDifferntLang
            return;
    L2336fc:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29f2d0;
        if (call.callGuest(8, 0x1052f0, 0x233710)) // strcat
            return;
    L233710:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[4];
        r[6] = r[16];
        if (call.callGuest(8, 0x105058, 0x233724)) // sprintf
            return;
    L233724:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x7c);
        if (call.callGuest(8, 0x13eab0, 0x233738)) // LoadFileBG
            return;
    L233738:
        if (call.callGuest(8, 0x13ece0, 0x233740)) // ReadBG
            return;
    L233740:
        r[1].ud[0] = 0x1db0000;
        manualMenu(call.ram).imageX = 0;
        r[1].ud[0] = 0x1db0000;
        manualMenu(call.ram).word20 = 0;
        r[1].ud[0] = 0x1db0000;
        manualMenu(call.ram).imagesEntered = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).imagesEntered));
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x2335d0, 0x2335e8, 0x233608, 0x233614, 0x233628, 0x233660, 0x233674, 0x233680, 0x233694, 0x2336b4,
               0x2336fc, 0x233710, 0x233724, 0x233738, 0x233740);

    // ManualImgEnter(): it calls ReadBGSync, GetReadBGFile, sprintf, GetPackFile, CTextureManager::DeleteTextureBlock,
    // CTextureManager::CleanUpTextureList, CTextureManager::LoadTextureBlockEX, GetNowManualPartTgaNum and others.
    DC_ROUTINE(0x233780, "ManualImgEnter__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2337a8: goto L2337a8;
        case 0x2337c0: goto L2337c0;
        case 0x233800: goto L233800;
        case 0x233844: goto L233844;
        case 0x233858: goto L233858;
        case 0x233874: goto L233874;
        case 0x233884: goto L233884;
        case 0x23389c: goto L23389c;
        case 0x2338a8: goto L2338a8;
        case 0x2338c4: goto L2338c4;
        case 0x233938: goto L233938;
        case 0x23394c: goto L23394c;
        case 0x233968: goto L233968;
        case 0x233978: goto L233978;
        case 0x233990: goto L233990;
        case 0x233998: goto L233998;
        case 0x2339dc: goto L2339dc;
        case 0x2339f0: goto L2339f0;
        case 0x233a10: goto L233a10;
        case 0x233a28: goto L233a28;
        case 0x2339a8: goto L2339a8;
        default: break;
        }
        call.open(0x100, saves);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).imagesEntered));
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x13ee30, 0x2337a8)) // ReadBGSync
                return;
        L2337a8:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x290000;
                r[5].ud[0] = 0x2956f0;
                r[4].ud[0] = sx(call.sp() + 0x30);
                r[3].ud[0] = 2;
            L2337c0:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x2337c0))
                        return;
                    goto L2337c0;
                }
                f[2] = word(call, r[5].uw[0]);
                word(call, r[4].uw[0]) = f[2];
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).textureBlock1));
                word(call, call.sp() + 0x34) = r[2].uw[0];
                word(call, call.sp() + 0x40) = r[2].uw[0];
                r[4] = {};
                if (call.callGuest(8, 0x13ec60, 0x233800)) // GetReadBGFile
                    return;
            L233800:
                r[16] = r[2];
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = 0x295720;
                r[4].ud[0] = sx(call.sp() + 0x60);
                lq(call.ram, r[2].uw[0], &r[3]);
                lq(call.ram, (r[2].uw[0] + 0x10), &r[2]);
                sq(call.ram, r[4].uw[0], &r[3]);
                sq(call.ram, (r[4].uw[0] + 0x10), &r[2]);
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(manualMenu(call.ram).part);
                r[6].ud[0] = sx(r[2].uw[0] + 0x1);
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(manualMenu(call.ram).page);
                r[7].ud[0] = sx(r[2].uw[0] + 0x1);
                r[5] = r[4];
                if (call.callGuest(8, 0x105058, 0x233844)) // sprintf
                    return;
            L233844:
                r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[6] = {};
                if (call.callGuest(8, 0x13f720, 0x233858)) // GetPackFile
                    return;
            L233858:
                word(call, call.sp() + 0x3c) = r[2].uw[0];
                r[1].ud[0] = 0x1db0000;
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).textureBlock1));
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                if (call.callGuest(8, 0x133700, 0x233874)) // CTextureManager::DeleteTextureBlock
                    return;
            L233874:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                if (call.callGuest(8, 0x133a60, 0x233884)) // CTextureManager::CleanUpTextureList
                    return;
            L233884:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = sx(0xffffffff);
                r[6].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x1340c0, 0x23389c)) // CTextureManager::LoadTextureBlockEX
                    return;
            L23389c:
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x13ec60, 0x2338a8)) // GetReadBGFile
                    return;
            L2338a8:
                r[16] = r[2];
                if (r[16].ud[0] != 0)
                {
                    r[2].ud[0] = 0x290000;
                    r[5].ud[0] = 0x295740;
                    r[4].ud[0] = sx(call.sp() + 0x80);
                    r[3].ud[0] = 2;
                L2338c4:
                    lq(call.ram, r[5].uw[0], &r[2]);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                    sq(call.ram, r[4].uw[0], &r[2]);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                    if (sd(r[3].ud[0]) > 0)
                    {
                        if (call.checkpoint(32, 0x2338c4))
                            return;
                        goto L2338c4;
                    }
                    f[2] = word(call, r[5].uw[0]);
                    word(call, r[4].uw[0]) = f[2];
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).textureBlock2));
                    word(call, call.sp() + 0x84) = r[2].uw[0];
                    word(call, call.sp() + 0x90) = r[2].uw[0];
                    r[2].ud[0] = 0x290000;
                    r[2].ud[0] = 0x295770;
                    r[4].ud[0] = sx(call.sp() + 0xb0);
                    lq(call.ram, r[2].uw[0], &r[3]);
                    lq(call.ram, (r[2].uw[0] + 0x10), &r[2]);
                    sq(call.ram, r[4].uw[0], &r[3]);
                    sq(call.ram, (r[4].uw[0] + 0x10), &r[2]);
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(manualMenu(call.ram).part);
                    r[6].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(manualMenu(call.ram).page);
                    r[7].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x105058, 0x233938)) // sprintf
                        return;
                L233938:
                    r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    r[6] = {};
                    if (call.callGuest(8, 0x13f720, 0x23394c)) // GetPackFile
                        return;
                L23394c:
                    word(call, call.sp() + 0x8c) = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).textureBlock2));
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    if (call.callGuest(8, 0x133700, 0x233968)) // CTextureManager::DeleteTextureBlock
                        return;
                L233968:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    if (call.callGuest(8, 0x133a60, 0x233978)) // CTextureManager::CleanUpTextureList
                        return;
                L233978:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6].ud[0] = sx(call.sp() + 0x80);
                    if (call.callGuest(8, 0x1340c0, 0x233990)) // CTextureManager::LoadTextureBlockEX
                        return;
                }
            L233990:
                if (call.callGuest(8, 0x233520, 0x233998)) // GetNowManualPartTgaNum
                    return;
            L233998:
                r[16] = r[2];
                r[17] = {};
                goto L233a40;
            L2339a8:
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = 0x295790;
                r[3].ud[0] = sx(call.sp() + 0xd0);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[3].uw[0], &r[2]);
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(manualMenu(call.ram).part);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                r[4].ud[0] = sx(call.sp() + 0xe0);
                r[5].ud[0] = sx(word(call, r[2].uw[0] + 0xd0));
                if (call.callGuest(8, 0x105568, 0x2339dc)) // strcpy
                    return;
            L2339dc:
                r[4].ud[0] = sx(call.sp() + 0xe0);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29f318;
                if (call.callGuest(8, 0x1052f0, 0x2339f0)) // strcat
                    return;
            L2339f0:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(manualMenu(call.ram).page);
                r[6].ud[0] = sx(r[2].uw[0] + 0x1);
                r[7].ud[0] = sx(r[17].uw[0] + 0x1);
                r[4].ud[0] = sx(call.sp() + 0xe0);
                r[5] = r[4];
                if (call.callGuest(8, 0x105058, 0x233a10)) // sprintf
                    return;
            L233a10:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = sx(call.sp() + 0xe0);
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x233a28)) // CTextureManager::GetTexture
                    return;
            L233a28:
                r[4].ud[0] = sx(r[17].uw[0] << 2);
                r[3].ud[0] = 0x1db0000;
                r[3].ud[0] = 0x1daa8b0;
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                word(call, r[3].uw[0]) = r[2].uw[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L233a40:
                r[2].ud[0] = sd(r[17].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x2339a8))
                        return;
                    goto L2339a8;
                }
                r[1].ud[0] = 0x1db0000;
                manualMenu(call.ram).image = static_cast<uint16_t>(0);
                r[1].ud[0] = 0x1db0000;
                manualMenu(call.ram).pictureIndex = static_cast<uint16_t>(0);
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                manualMenu(call.ram).imagesEntered = static_cast<uint16_t>(r[2].uw[0]);
            }
        }
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(manualMenu(call.ram).imagesEntered));
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x233780, 0x2337a8, 0x2337c0, 0x233800, 0x233844, 0x233858, 0x233874, 0x233884, 0x23389c, 0x2338a8,
               0x2338c4, 0x233938, 0x23394c, 0x233968, 0x233978, 0x233990, 0x233998, 0x2339dc, 0x2339f0, 0x233a10,
               0x233a28, 0x2339a8);

    // BuildMenuCompVolume(char, char): a leaf (no calls).
    DC_ROUTINE(0x234fe0, "BuildMenuCompVolume__Fcc", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = r[4].ud[0] << 56;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = r[5].ud[0] << 56;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 56);
            r[2].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 1;
            }
            else
            {
                r[2] = {};
            }
        }
        else
        {
            r[2].ud[0] = sx(0 - r[4].uw[0]);
            r[4].ud[0] = r[2].ud[0] << 56;
            r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
            r[2].ud[0] = r[5].ud[0] << 56;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 56);
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            r[2].ud[0] = 1;
            if (r[1].ud[0] != 0) r[2].ud[0] = 0;
            goto L235048;
        }
    L235048:
        return;
    }

    // BuildMenuCompVolume(short, short): a leaf (no calls).
    DC_ROUTINE(0x235050, "BuildMenuCompVolume__Fss", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = r[4].ud[0] << 48;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 48);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = r[5].ud[0] << 48;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 48);
            r[2].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 1;
            }
            else
            {
                r[2] = {};
            }
        }
        else
        {
            r[2].ud[0] = sx(0 - r[4].uw[0]);
            r[4].ud[0] = r[2].ud[0] << 48;
            r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 48);
            r[2].ud[0] = r[5].ud[0] << 48;
            r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 48);
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            r[2].ud[0] = 1;
            if (r[1].ud[0] != 0) r[2].ud[0] = 0;
            goto L2350b8;
        }
    L2350b8:
        return;
    }

    // CompareBuildUpModelData2(WEAPON_HAVE *, WEAPON_HAVE *): it calls WeaponAllValueSet, BuildMenuCompVolume.
    DC_ROUTINE(0x2350c0, "CompareBuildUpModelData2__FP11WEAPON_HAVEP11WEAPON_HAVE", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2350e4: goto L2350e4;
        case 0x235140: goto L235140;
        case 0x235128: goto L235128;
        case 0x235188: goto L235188;
        case 0x235170: goto L235170;
        case 0x2351d0: goto L2351d0;
        case 0x2351b8: goto L2351b8;
        default: break;
        }
        call.open(0x120, saves);
        r[16] = r[4];
        r[4] = r[5];
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x225b60, 0x2350e4)) // WeaponAllValueSet
            return;
    L2350e4:
        r[2].ud[0] = sx(call.sp() + 0x118);
        f[0] = gpWord(call, -0x7628);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x24)));
        half(call, call.sp() + 0x118) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0x2a)));
        half(call, call.sp() + 0x11a) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(call.sp() + 0x11c);
        f[0] = gpWord(call, -0x7624);
        word(call, r[2].uw[0]) = f[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half04, call.ram, r[16].uw[0])));
        half(call, call.sp() + 0x11c) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half0A, call.ram, r[16].uw[0])));
        half(call, call.sp() + 0x11e) = static_cast<uint16_t>(r[2].uw[0]);
        r[6] = {};
        goto L235158;
    L235128:
        r[2].ud[0] = sx(r[6].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x11c)));
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x118)));
        if (call.callGuest(8, 0x235050, 0x235140)) // BuildMenuCompVolume
            return;
    L235140:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L235158:
            r[2].ud[0] = sd(r[6].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x235128))
                    return;
                goto L235128;
            }
            r[6] = {};
            goto L2351a0;
        L235170:
            r[2].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x17)));
            r[2].ud[0] = sx(r[6].uw[0] + call.sp());
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x37)));
            if (call.callGuest(8, 0x234fe0, 0x235188)) // BuildMenuCompVolume
                return;
        L235188:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L2351f8;
            }
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L2351a0:
            r[2].ud[0] = sd(r[6].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x235170))
                    return;
                goto L235170;
            }
            r[6] = {};
            goto L2351e8;
        L2351b8:
            r[2].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x1c)));
            r[2].ud[0] = sx(r[6].uw[0] + call.sp());
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x3c)));
            if (call.callGuest(8, 0x234fe0, 0x2351d0)) // BuildMenuCompVolume
                return;
        L2351d0:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L2351f8;
            }
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L2351e8:
            r[2].ud[0] = sd(r[6].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x2351b8))
                    return;
                goto L2351b8;
            }
            r[2].ud[0] = 1;
        }
    L2351f8:
        goto out;
    out:
        call.close(0x120, saves);
    }
    DC_RESUMES(0x2350c0, 0x2350e4, 0x235140, 0x235128, 0x235188, 0x235170, 0x2351d0, 0x2351b8);

    // IsLastWeapon(int): it calls TransWepNo.
    DC_ROUTINE(0x235210, "IsLastWeapon__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x235270: goto L235270;
        case 0x23525c: goto L23525c;
        default: break;
        }
        call.open(0x60, saves);
        r[17] = r[4];
        r[16] = {};
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x295810;
        r[6].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[2].uw[0], &r[5]);
        r[4].ud[0] = lastWeaponTable(call.ram).weapons8To11;
        f[3] = lastWeaponTable(call.ram).weapons12To13;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(lastWeaponTable(call.ram).weapon14));
        sq(call.ram, r[6].uw[0], &r[5]);
        dword(call, r[6].uw[0] + 0x10) = r[4].ud[0];
        word(call, r[6].uw[0] + 0x18) = f[3];
        half(call, r[6].uw[0] + 0x1c) = static_cast<uint16_t>(r[2].uw[0]);
        r[18] = {};
    L23525c:
        r[2].ud[0] = sx(r[18].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x40)));
        if (call.callGuest(8, 0x225600, 0x235270)) // TransWepNo
            return;
    L235270:
        if (r[17].ud[0] == r[2].ud[0])
        {
            r[16].ud[0] = 1;
        }
        else
        {
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sd(r[18].ud[0]) < 15 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x23525c))
                        return;
                    goto L23525c;
                }
            }
        }
        r[2] = r[16];
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x235210, 0x235270, 0x23525c);

    // IsNotBuildUpWeapon(int): it calls GetWeaponData.
    DC_ROUTINE(0x2352c0, "IsNotBuildUpWeapon__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2352e8: goto L2352e8;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            if (call.callGuest(8, 0x1d0f50, 0x2352e8)) // GetWeaponData
                return;
        L2352e8:
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x3c));
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x40));
                if (r[2].ud[0] == 0)
                    goto L23530c;
            }
            r[2] = {};
            goto L235310;
        L23530c:
            r[2].ud[0] = 1;
        }
    L235310:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2352c0, 0x2352e8);

    // SetWeaponBuildValue(WEAPON_HAVE *, int): it calls GetWeaponData.
    DC_ROUTINE(0x235320, "SetWeaponBuildValue__FP11WEAPON_HAVEi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23533c: goto L23533c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4] = r[5];
        if (call.callGuest(8, 0x1d0f50, 0x23533c)) // GetWeaponData
            return;
    L23533c:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half06, call.ram, r[16].uw[0])));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4)));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            DC_FIELD(WeaponHave, half06, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half08, call.ram, r[16].uw[0])));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            DC_FIELD(WeaponHave, half08, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[16].uw[0])));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            DC_FIELD(WeaponHave, maxWhp, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x235320, 0x23533c);

    // EnableBuildUpModelSpecial(WEP_BUILDUP_INFO *, WEAPON_HAVE *): it calls GetFishMardanGarayanNum.
    DC_ROUTINE(0x2353a0, "EnableBuildUpModelSpecial__FP16WEP_BUILDUP_INFOP11WEAPON_HAVE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23541c: goto L23541c;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = {};
        if (r[17].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(0xffffffff);
            DC_FIELD(WeaponBuildUpList, weaponNo, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            DC_FIELD(WeaponBuildUpList, buildable, call.ram, r[18].uw[0]) = static_cast<uint16_t>(0);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
            r[2].ud[0] = 0x117;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x116;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L23544c;
                }
            }
            DC_FIELD(WeaponBuildUpList, buildable, call.ram, r[18].uw[0]) = static_cast<uint16_t>(0);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            DC_FIELD(WeaponBuildUpList, weaponNo, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x1f1340, 0x23541c)) // GetFishMardanGarayanNum
                return;
        L23541c:
            r[4].ud[0] = sx(call.sp() + 0x48);
            r[3].ud[0] = dword(call, call.gpRelative(-0x7620));
            dword(call, r[4].uw[0]) = r[3].ud[0];
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + call.sp());
            r[3].ud[0] = sx(word(call, r[3].uw[0] - 0x410));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[16].ud[0] = 1;
                DC_FIELD(WeaponBuildUpList, buildable, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
            }
        L23544c:
            r[2].ud[0] = sx(0xffffffff);
            DC_FIELD(WeaponBuildUpList, nextWeaponNo, call.ram, r[18].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            DC_FIELD(WeaponBuildUpList, nextBuildable, call.ram, r[18].uw[0]) = static_cast<uint16_t>(0);
            r[2] = r[16];
        }
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x2353a0, 0x23541c);

    // EnableBuildUpModel(WEP_BUILDUP_INFO *, WEAPON_HAVE *): it calls EnableBuildUpModelSpecial, GetWeaponData, memcpy,
    // GetDefaultWeaponNo, WepDataListToHaveCopy, CompareBuildUpModelData2.
    DC_ROUTINE(0x235480, "EnableBuildUpModel__FP16WEP_BUILDUP_INFOP11WEAPON_HAVE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x2354f0: goto L2354f0;
        case 0x235504: goto L235504;
        case 0x23551c: goto L23551c;
        case 0x23552c: goto L23552c;
        case 0x2355c0: goto L2355c0;
        case 0x2355d0: goto L2355d0;
        case 0x235554: goto L235554;
        default: break;
        }
        call.open(0x290, saves);
        r[22] = r[4];
        r[21] = r[5];
        if (r[21].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[21].uw[0])));
            r[2].ud[0] = 0x116;
            if (r[4].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x117;
                if (r[4].ud[0] != r[2].ud[0])
                    goto L2354fc;
            }
            r[4] = r[22];
            r[5] = r[21];
            if (call.callGuest(8, 0x2353a0, 0x2354f0)) // EnableBuildUpModelSpecial
                return;
        L2354f0:
            r[2].ud[0] = 1;
            goto L23561c;
        L2354fc:
            if (call.callGuest(8, 0x1d0f50, 0x235504)) // GetWeaponData
                return;
        L235504:
            r[16] = r[2];
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5] = r[21];
            r[6].ud[0] = 0xf8;
            if (call.callGuest(8, 0x1033b0, 0x23551c)) // memcpy
                return;
        L23551c:
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0] + 0xa)));
            r[4] = r[17];
            if (call.callGuest(8, 0x1f3da0, 0x23552c)) // GetDefaultWeaponNo
                return;
        L23552c:
            r[23] = r[2];
            r[3].ud[0] = sx(r[17].uw[0] << 1);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x292ba8;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
            r[18] = {};
            r[19].ud[0] = 2;
            goto L2355fc;
        L235554:
            r[1].ud[0] = sd(r[19].ud[0]) < 21 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                r[3].ud[0] = sx(r[2].uw[0] << (r[19].uw[0] & 31));
                r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x3c));
                r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
                if (r[2].ud[0] == 0)
                    goto L2355f8;
            }
            r[1].ud[0] = sd(r[19].ud[0]) < 21 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = sx(r[19].uw[0] - 0x14);
                r[2].ud[0] = 1;
                r[3].ud[0] = sx(r[2].uw[0] << (r[3].uw[0] & 31));
                r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x40));
                r[2].ud[0] = r[2].ud[0] & r[3].ud[0];
                if (r[2].ud[0] == 0)
                    goto L2355f8;
            }
            r[2].ud[0] = sx(r[23].uw[0] + r[19].uw[0]);
            r[20].ud[0] = sx(r[18].uw[0] << 2);
            r[3].ud[0] = sx(r[22].uw[0] + r[20].uw[0]);
            half(call, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
            r[5].ud[0] = sx(call.sp() + 0x190);
            if (call.callGuest(8, 0x232490, 0x2355c0)) // WepDataListToHaveCopy
                return;
        L2355c0:
            r[4].ud[0] = sx(call.sp() + 0x190);
            r[5] = r[21];
            if (call.callGuest(8, 0x2350c0, 0x2355d0)) // CompareBuildUpModelData2
                return;
        L2355d0:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = 1;
                r[2].ud[0] = sx(r[20].uw[0] + r[22].uw[0]);
                half(call, r[2].uw[0] + 0x2) = static_cast<uint16_t>(r[3].uw[0]);
            }
            else
            {
                r[2].ud[0] = sx(r[20].uw[0] + r[22].uw[0]);
                half(call, r[2].uw[0] + 0x2) = static_cast<uint16_t>(0);
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L2355f8:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L2355fc:
            r[1].ud[0] = sd(r[17].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                if (call.checkpoint(32, 0x235554))
                    return;
                goto L235554;
            }
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            half(call, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[2].ud[0] = 1;
        }
    L23561c:
        goto out;
    out:
        call.close(0x290, saves);
    }
    DC_RESUMES(0x235480, 0x2354f0, 0x235504, 0x23551c, 0x23552c, 0x2355c0, 0x2355d0, 0x235554);

    // CMenuItemStep::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x235650, "Initialize__13CMenuItemStepFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x235678: goto L235678;
        case 0x2356a0: goto L2356a0;
        default: break;
        }
        DC_FIELD(CMenuItemStep, frames, call.ram, r[4].uw[0]) = 0;
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(CMenuItemStep, half08, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        DC_FIELD(CMenuItemStep, word04, call.ram, r[4].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 1;
        DC_FIELD(CMenuItemStep, stepOn, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        DC_FIELD(CMenuItemStep, pendingSteps, call.ram, r[4].uw[0]) = 0;
        r[5] = {};
        goto L235688;
    L235678:
        r[3].ud[0] = sx(r[5].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        half(call, r[3].uw[0] + 0x10) = static_cast<uint16_t>(0);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L235688:
        r[3].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x235678))
                return;
            goto L235678;
        }
        r[6] = {};
        goto L2356b8;
    L2356a0:
        r[5].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[6].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        half(call, r[3].uw[0] + 0x18) = static_cast<uint16_t>(r[5].uw[0]);
        half(call, r[3].uw[0] + 0x20) = static_cast<uint16_t>(r[5].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L2356b8:
        r[3].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2356a0))
                return;
            goto L2356a0;
        }
        return;
    }
    DC_RESUMES(0x235650, 0x235678, 0x2356a0);

    // CMenuItemStep::LoopStep(int): a leaf (no calls).
    DC_ROUTINE(0x2356d0, "LoopStep__13CMenuItemStepFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CMenuItemStep, stepOn, call.ram, r[4].uw[0])));
        if (r[3].ud[0] != 0)
        {
            if (sd(r[5].ud[0]) < 0)
            {
                r[5].ud[0] = 0x3c;
            }
            r[3].ud[0] = sx(word(call, r[4].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            word(call, r[4].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(word(call, r[4].uw[0]));
            r[3].ud[0] = sd(r[3].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x28));
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                word(call, r[4].uw[0] + 0x28) = r[3].uw[0];
                word(call, r[4].uw[0]) = 0;
            }
        }
        return;
    }

    // AttachMentValuePlus(ATTACH_LIST *, ATTACH_LIST *, float): it calls GetWeaponData, fptosi.
    DC_ROUTINE(0x235a10, "AttachMentValuePlus__FP11ATTACH_LISTP11ATTACH_LISTf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x235a48: goto L235a48;
        case 0x235aa4: goto L235aa4;
        case 0x235a80: goto L235a80;
        case 0x235b34: goto L235b34;
        case 0x235b08: goto L235b08;
        case 0x235ba0: goto L235ba0;
        case 0x235b74: goto L235b74;
        default: break;
        }
        call.open(0x80, saves);
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[5];
        f[20] = f[12];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, weaponId, call.ram, r[4].uw[0])));
        if (call.callGuest(8, 0x1d0f50, 0x235a48)) // GetWeaponData
            return;
    L235a48:
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x295840;
        r[6].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[6].uw[0], &r[3]);
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x44)));
            word(call, call.sp() + 0x70) = r[3].uw[0];
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x46)));
            word(call, call.sp() + 0x7c) = r[3].uw[0];
        }
        r[16] = {};
        goto L235af0;
    L235a80:
        r[17].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x8)));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x235aa4)) // fptosi
            return;
    L235aa4:
        r[6].ud[0] = r[2].ud[0] << 48;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 48);
        r[3].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        r[8].ud[0] = sx(r[3].uw[0] + 0x8);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x8)));
        r[6].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        r[7].ud[0] = sx(r[3].uw[0] + 0x70);
        r[3].ud[0] = sx(word(call, r[7].uw[0]));
        r[3].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0])));
            half(call, r[8].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
        else
        {
            half(call, r[8].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L235af0:
        r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x235a80))
                return;
            goto L235a80;
        }
        r[16] = {};
        goto L235b5c;
    L235b08:
        r[2].ud[0] = sx(r[16].uw[0] + r[19].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] + 0x10);
        r[20].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x10)));
        r[2].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x10)));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x235b34)) // fptosi
            return;
    L235b34:
        r[6].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sd(r[6].ud[0]) < 99 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = 0x63;
            byte(call, r[17].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        }
        else
        {
            byte(call, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L235b5c:
        r[3].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x235b08))
                return;
            goto L235b08;
        }
        r[16] = {};
        goto L235bc8;
    L235b74:
        r[2].ud[0] = sx(r[16].uw[0] + r[19].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] + 0x15);
        r[20].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x15)));
        r[2].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x15)));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x235ba0)) // fptosi
            return;
    L235ba0:
        r[6].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sd(r[6].ud[0]) < 99 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = 0x63;
            byte(call, r[17].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        }
        else
        {
            byte(call, r[17].uw[0]) = static_cast<uint8_t>(r[6].uw[0]);
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L235bc8:
        r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x235b74))
                return;
            goto L235b74;
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x235a10, 0x235a48, 0x235aa4, 0x235a80, 0x235b34, 0x235b08, 0x235ba0, 0x235b74);

    // WeaponLevelUpValueCalc(WEAPON_HAVE *, WEAPON_HAVE *, int, int): it calls memset, GetWeaponData,
    // AttachMentValuePlus, memcpy, rand.
    DC_ROUTINE(0x235c00, "WeaponLevelUpValueCalc__FP11WEAPON_HAVEP11WEAPON_HAVEii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x235c54: goto L235c54;
        case 0x235c68: goto L235c68;
        case 0x235c84: goto L235c84;
        case 0x235d00: goto L235d00;
        case 0x235ca0: goto L235ca0;
        case 0x235d54: goto L235d54;
        case 0x235d68: goto L235d68;
        case 0x235e24: goto L235e24;
        case 0x235e78: goto L235e78;
        case 0x235ec8: goto L235ec8;
        case 0x235f50: goto L235f50;
        case 0x235f14: goto L235f14;
        case 0x235c94: goto L235c94;
        default: break;
        }
        call.open(0xc0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[30] = r[6];
        if (r[22].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5] = {};
            r[6].ud[0] = 0x20;
            if (call.callGuest(8, 0x103568, 0x235c54)) // memset
                return;
        L235c54:
            r[4] = r[21];
            r[5] = {};
            r[6].ud[0] = 0xf8;
            if (call.callGuest(8, 0x103568, 0x235c68)) // memset
                return;
        L235c68:
            r[17] = {};
            r[18].ud[0] = 1;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[22].uw[0])));
            r[18].ud[0] = r[18].ud[0] | r[2].ud[0];
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[22].uw[0])));
            if (call.callGuest(8, 0x1d0f50, 0x235c84)) // GetWeaponData
                return;
        L235c84:
            r[19] = r[2];
            r[16] = {};
            goto L235fa4;
        L235c94:
            r[16] = {};
            goto L235d34;
        L235ca0:
            r[2].ud[0] = sx(r[16].uw[0] + r[19].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0xb)));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[16].uw[0] << 5);
                r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                r[20].ud[0] = sx(r[2].uw[0] + 0x28);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x28)));
                r[2].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x3f800000;
                    f[12] = r[2].uw[0];
                    r[2].ud[0] = sx(r[16].uw[0] + r[22].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0xe8)));
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 0x40000000;
                        f[12] = r[2].uw[0];
                    }
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    r[5] = r[20];
                    if (call.callGuest(8, 0x235a10, 0x235d00)) // AttachMentValuePlus
                        return;
                L235d00:
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
                    r[2].ud[0] = 0x5a;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0] + 0x4)));
                        if (r[3].ud[0] != 0)
                        {
                            r[2].ud[0] = 1;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[18].ud[0] = r[18].ud[0] | r[3].ud[0];
                            }
                        }
                    }
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L235d34:
            r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x235ca0))
                    return;
                goto L235ca0;
            }
            r[4].ud[0] = sx(r[21].uw[0] + 0x28);
            r[5] = {};
            r[6].ud[0] = 0xc0;
            if (call.callGuest(8, 0x103568, 0x235d54)) // memset
                return;
        L235d54:
            r[4] = r[21];
            r[5] = r[22];
            r[6].ud[0] = 0xf8;
            if (call.callGuest(8, 0x1033b0, 0x235d68)) // memcpy
                return;
        L235d68:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0xa8)));
            r[3].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half04, call.ram, r[21].uw[0])));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            DC_FIELD(WeaponHave, half04, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half04, call.ram, r[21].uw[0])));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x44)));
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                DC_FIELD(WeaponHave, half04, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0xaa)));
            r[3].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half06, call.ram, r[21].uw[0])));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            DC_FIELD(WeaponHave, half06, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half06, call.ram, r[21].uw[0])));
            r[2].ud[0] = sd(r[2].ud[0]) < 99 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x63;
                DC_FIELD(WeaponHave, half06, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0xac)));
            r[3].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half08, call.ram, r[21].uw[0])));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            DC_FIELD(WeaponHave, half08, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half08, call.ram, r[21].uw[0])));
            r[2].ud[0] = sd(r[2].ud[0]) < 99 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x63;
                DC_FIELD(WeaponHave, half08, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.sp() + 0xae)));
            r[3].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half0A, call.ram, r[21].uw[0])));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            DC_FIELD(WeaponHave, half0A, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half0A, call.ram, r[21].uw[0])));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x46)));
            r[2].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                DC_FIELD(WeaponHave, half0A, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[16] = {};
            goto L235e60;
        L235e24:
            r[2].ud[0] = sx(r[16].uw[0] + r[21].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x17);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x17)));
            r[2].ud[0] = sx(r[16].uw[0] + call.sp());
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0xb0)));
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sd(r[3].ud[0]) < 99 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x63;
                byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            }
            else
            {
                byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L235e60:
            r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x235e24))
                    return;
                goto L235e24;
            }
            r[16] = {};
            goto L235eb4;
        L235e78:
            r[2].ud[0] = sx(r[16].uw[0] + r[21].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x1c)));
            r[2].ud[0] = sx(r[16].uw[0] + call.sp());
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0xb5)));
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sd(r[3].ud[0]) < 99 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x63;
                byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            }
            else
            {
                byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L235eb4:
            r[2].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x235e78))
                    return;
                goto L235e78;
            }
            if (call.callGuest(8, 0x1046f8, 0x235ec8)) // rand
                return;
        L235ec8:
            r[3].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[4].ud[0] = call.ctx->hi;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[22].uw[0])));
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            DC_FIELD(WeaponHave, maxWhp, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[21].uw[0])));
            r[1].ud[0] = sd(r[3].ud[0]) < 100 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = 0x63;
                DC_FIELD(WeaponHave, maxWhp, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[23] = {};
            r[20] = {};
            goto L235f94;
        L235f14:
            r[3].ud[0] = sx(r[20].uw[0] + r[19].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0xb)));
            if (sd(r[4].ud[0]) > 0)
            {
                r[3].ud[0] = 2;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    if (r[23].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                        byte(call, r[3].uw[0] + 0xe8) = static_cast<uint8_t>(0);
                        goto L235f90;
                    }
                    if (call.callGuest(8, 0x1046f8, 0x235f50)) // rand
                        return;
                L235f50:
                    r[3].ud[0] = 0x32;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[4].ud[0] = call.ctx->hi;
                    r[3].ud[0] = 5;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = 3;
                        r[3].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                        byte(call, r[3].uw[0] + 0xe8) = static_cast<uint8_t>(r[4].uw[0]);
                        r[23].ud[0] = 1;
                        goto L235f90;
                    }
                    r[3].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                    byte(call, r[3].uw[0] + 0xe8) = static_cast<uint8_t>(0);
                }
            }
        L235f90:
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L235f94:
            r[3].ud[0] = sd(r[20].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x235f14))
                    return;
                goto L235f14;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L235fa4:
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[30].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x235c94))
                    return;
                goto L235c94;
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[21].uw[0])));
            r[3].ud[0] = r[3].ud[0] | r[18].ud[0];
            DC_FIELD(WeaponHave, statusFlags, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = sx(DC_FIELD(WeaponHave, starTotal, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
            DC_FIELD(WeaponHave, starTotal, call.ram, r[21].uw[0]) = r[3].uw[0];
        }
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x235c00, 0x235c54, 0x235c68, 0x235c84, 0x235d00, 0x235ca0, 0x235d54, 0x235d68, 0x235e24, 0x235e78,
               0x235ec8, 0x235f50, 0x235f14, 0x235c94);

    // CMenuIconAutoGet::IsMoveIcon(): a leaf (no calls).
    DC_ROUTINE(0x2380b0, "IsMoveIcon__16CMenuIconAutoGetFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x2380c0: goto L2380c0;
        default: break;
        }
        r[2] = {};
        r[5] = {};
        goto L2380dc;
    L2380c0:
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x8)));
        if (sd(r[3].ud[0]) > 0)
        {
            r[2].ud[0] = 1;
        }
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L2380dc:
        r[3].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2380c0))
                return;
            goto L2380c0;
        }
        return;
    }
    DC_RESUMES(0x2380b0, 0x2380c0);

    // CMenuIconAutoGet::IsSameItem(int): a leaf (no calls).
    DC_ROUTINE(0x2380f0, "IsSameItem__16CMenuIconAutoGetFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x238100: goto L238100;
        default: break;
        }
        r[2] = {};
        r[6] = {};
        goto L23811c;
    L238100:
        r[3].ud[0] = sx(r[6].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x8)));
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        }
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L23811c:
        r[3].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x238100))
                return;
            goto L238100;
        }
        return;
    }
    DC_RESUMES(0x2380f0, 0x238100);

    // CMenuIconAutoGet::GetMoveIconGole(int, int): a leaf (no calls).
    DC_ROUTINE(0x238130, "GetMoveIconGole__16CMenuIconAutoGetFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x238140: goto L238140;
        default: break;
        }
        r[2] = {};
        r[8] = {};
        goto L238168;
    L238140:
        r[3].ud[0] = sx(r[8].uw[0] << 4);
        r[7].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0xa)));
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x8)));
            if (r[6].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            }
        }
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L238168:
        r[3].ud[0] = sd(r[8].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x238140))
                return;
            goto L238140;
        }
        return;
    }
    DC_RESUMES(0x238130, 0x238140);

    // CMenuIconAutoGet::GetSpace(): a leaf (no calls).
    DC_ROUTINE(0x238180, "GetSpace__16CMenuIconAutoGetFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x23818c: goto L23818c;
        default: break;
        }
        r[2] = {};
        goto L2381b0;
    L23818c:
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x8)));
        r[1].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
        }
        else
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L2381b0:
            r[3].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x23818c))
                    return;
                goto L23818c;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
        return;
    }
    DC_RESUMES(0x238180, 0x23818c);

    // GetFontLRTumeW(int, int, int): a leaf (no calls).
    DC_ROUTINE(0x23c880, "GetFontLRTumeW__Fiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        r[3].ud[0] = sd(r[6].ud[0]) < 162 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[6].ud[0]) < 256 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[5].ud[0] = sx(r[6].uw[0] << 1);
                r[3].ud[0] = 0x290000;
                r[3].ud[0] = 0x295dac;
                r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            }
        }
        r[3].ud[0] = sx(r[4].uw[0] - 0x1);
        if (sd(r[3].ud[0]) >= 0)
        {
            r[3].ud[0] = sd(r[6].ud[0]) < 162 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[6].ud[0]) < 256 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4].ud[0] = sx(r[6].uw[0] << 1);
                    r[3].ud[0] = 0x290000;
                    r[3].ud[0] = 0x295dad;
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                }
            }
        }
        return;
    }

    // CharaSelectNameDraw2(int, int, short *, CTexture **, int): it calls GetFontLRTumeW, GetNameTextureInfo,
    // DrawMenu2DSprite.
    DC_ROUTINE(0x23c900, "CharaSelectNameDraw2__FiiPsPP8CTexturei", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23c954: goto L23c954;
        case 0x23c9cc: goto L23c9cc;
        case 0x23c9b0: goto L23c9b0;
        case 0x23ca3c: goto L23ca3c;
        case 0x23caa0: goto L23caa0;
        case 0x23cad0: goto L23cad0;
        case 0x23cb00: goto L23cb00;
        case 0x23ca1c: goto L23ca1c;
        default: break;
        }
        call.open(0xf0, saves);
        r[9] = r[4];
        r[22] = r[5];
        r[21] = r[6];
        word(call, call.sp() + 0xac) = r[7].uw[0];
        r[20] = r[8];
        if (r[21].ud[0] != 0)
        {
            r[18].ud[0] = 9;
            goto L23c958;
        L23c954:
            r[18].ud[0] = sx(r[18].uw[0] - 0x1);
        L23c958:
            r[3].ud[0] = sx(r[18].uw[0] << 1);
            r[3].ud[0] = sx(r[21].uw[0] + r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
            if (r[3].ud[0] == 0)
            {
                if (sd(r[18].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x23c954))
                        return;
                    goto L23c954;
                }
            }
            r[16] = {};
            r[4].ud[0] = sx(r[18].uw[0] + 0x1);
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[7].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sd(r[7].ud[0]) < 176 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[16].ud[0] = 1;
            }
            r[8] = {};
            r[10] = r[18];
            goto L23c9d4;
        L23c9b0:
            r[2].ud[0] = sx(r[10].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] - 0x2)));
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
            r[4] = r[10];
            if (call.callGuest(8, 0x23c880, 0x23c9cc)) // GetFontLRTumeW
                return;
        L23c9cc:
            r[8].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
            r[10].ud[0] = sx(r[10].uw[0] - 0x1);
        L23c9d4:
            if (sd(r[10].ud[0]) >= 0)
            {
                if (call.checkpoint(32, 0x23c9b0))
                    return;
                goto L23c9b0;
            }
            if (r[16].ud[0] != 0)
            {
                r[7].ud[0] = sx(r[7].uw[0] - r[8].uw[0]);
            }
            r[4].ud[0] = sx(r[9].uw[0] + 0x44);
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[7].uw[0]) >> 1));
            r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[18].uw[0] + 0x1);
            bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[3].uw[0]);
            if (r[3].ud[0] == 0)
            {
                call.ctx->pc = 0x23ca04; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[3].ud[0] = call.ctx->lo;
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
            r[17].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
            goto L23cb14;
        L23ca1c:
            r[19].ud[0] = sx(r[18].uw[0] << 1);
            r[23].ud[0] = sx(r[21].uw[0] + r[19].uw[0]);
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[23].uw[0])));
            r[4].ud[0] = sx(word(call, call.sp() + 0xac));
            r[6].ud[0] = sx(call.sp() + 0xe8);
            r[7].ud[0] = sx(call.sp() + 0xec);
            if (call.callGuest(8, 0x2386a0, 0x23ca3c)) // GetNameTextureInfo
                return;
        L23ca3c:
            r[30] = r[2];
            r[3].ud[0] = sx(word(call, call.sp() + 0xec));
            r[2].ud[0] = sx(word(call, call.sp() + 0xe8));
            word(call, call.sp() + 0xb0) = r[2].uw[0];
            word(call, call.sp() + 0xb4) = r[3].uw[0];
            r[3].ud[0] = 0x16;
            word(call, call.sp() + 0xb8) = r[3].uw[0];
            r[2].ud[0] = 0x17;
            word(call, call.sp() + 0xbc) = r[2].uw[0];
            r[2].ud[0] = sx(r[17].uw[0] + 0x2);
            word(call, call.sp() + 0xc0) = r[2].uw[0];
            r[2].ud[0] = sx(r[22].uw[0] + 0x2);
            word(call, call.sp() + 0xc4) = r[2].uw[0];
            word(call, call.sp() + 0xc8) = r[3].uw[0];
            r[2].ud[0] = 0x15;
            word(call, call.sp() + 0xcc) = r[2].uw[0];
            r[4] = r[30];
            r[5].ud[0] = sx(call.sp() + 0xc0);
            r[6].ud[0] = sx(call.sp() + 0xb0);
            r[7].ud[0] = 0xa;
            r[8] = r[7];
            r[9] = r[7];
            r[10] = r[20];
            if (call.callGuest(8, 0x22cf90, 0x23caa0)) // DrawMenu2DSprite
                return;
        L23caa0:
            word(call, call.sp() + 0xd0) = r[17].uw[0];
            word(call, call.sp() + 0xd4) = r[22].uw[0];
            r[2].ud[0] = 0x16;
            word(call, call.sp() + 0xd8) = r[2].uw[0];
            r[2].ud[0] = 0x15;
            word(call, call.sp() + 0xdc) = r[2].uw[0];
            r[4] = r[30];
            r[5].ud[0] = sx(call.sp() + 0xd0);
            r[6].ud[0] = sx(call.sp() + 0xb0);
            r[7] = r[20];
            if (call.callGuest(8, 0x22cf20, 0x23cad0)) // DrawMenu2DSprite
                return;
        L23cad0:
            r[4] = {};
            if (sd(r[18].ud[0]) >= 0)
            {
                r[3].ud[0] = 1;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[2] = r[23];
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] - 0x2)));
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[23].uw[0])));
                    r[4] = r[18];
                    if (call.callGuest(8, 0x23c880, 0x23cb00)) // GetFontLRTumeW
                        return;
                L23cb00:
                    r[4] = r[2];
                }
            }
            r[3].ud[0] = 0x14;
            r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] - r[3].uw[0]);
            r[18].ud[0] = sx(r[18].uw[0] - 0x1);
        L23cb14:
            if (sd(r[18].ud[0]) >= 0)
            {
                if (call.checkpoint(32, 0x23ca1c))
                    return;
                goto L23ca1c;
            }
        }
        goto out;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x23c900, 0x23c954, 0x23c9cc, 0x23c9b0, 0x23ca3c, 0x23caa0, 0x23cad0, 0x23cb00, 0x23ca1c);

    // DrawSaveBoardCharaName2(int, int, short *, CTexture **, spRGBA, spRGBA): it calls GetFontLRTumeW,
    // GetNameTextureInfo, DrawMenu2DSprite.
    DC_ROUTINE(0x23cb50, "DrawSaveBoardCharaName2__FiiPsPP8CTexture6spRGBA6spRGBA", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23cbc8: goto L23cbc8;
        case 0x23cc40: goto L23cc40;
        case 0x23cc24: goto L23cc24;
        case 0x23ccb4: goto L23ccb4;
        case 0x23cd18: goto L23cd18;
        case 0x23cd54: goto L23cd54;
        case 0x23cd84: goto L23cd84;
        case 0x23cc94: goto L23cc94;
        default: break;
        }
        call.open(0xf0, saves);
        r[10] = r[4];
        r[23] = r[5];
        r[16] = r[6];
        r[30] = r[7];
        word(call, call.sp() + 0xa8) = r[8].uw[0];
        word(call, call.sp() + 0xac) = r[9].uw[0];
        r[3].ud[0] = sx(call.sp() + 0xe0);
        f[0] = gpWord(call, -0x75e8);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = byte(call, call.sp() + 0xab);
        byte(call, call.sp() + 0xe3) = static_cast<uint8_t>(r[3].uw[0]);
        r[3].ud[0] = sx(call.sp() + 0xe4);
        f[0] = gpWord(call, -0x75e4);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = byte(call, call.sp() + 0xaf);
        byte(call, call.sp() + 0xe7) = static_cast<uint8_t>(r[3].uw[0]);
        r[20].ud[0] = 9;
        goto L23cbcc;
    L23cbc8:
        r[20].ud[0] = sx(r[20].uw[0] - 0x1);
    L23cbcc:
        r[3].ud[0] = sx(r[20].uw[0] << 1);
        r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
        if (r[3].ud[0] == 0)
        {
            if (sd(r[20].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x23cbc8))
                    return;
                goto L23cbc8;
            }
        }
        r[17] = {};
        r[4].ud[0] = sx(r[20].uw[0] + 0x1);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[7].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sd(r[7].ud[0]) < 176 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[17].ud[0] = 1;
        }
        r[8] = {};
        r[9] = r[20];
        goto L23cc48;
    L23cc24:
        r[2].ud[0] = sx(r[9].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] - 0x2)));
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[4] = r[9];
        if (call.callGuest(8, 0x23c880, 0x23cc40)) // GetFontLRTumeW
            return;
    L23cc40:
        r[8].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
        r[9].ud[0] = sx(r[9].uw[0] - 0x1);
    L23cc48:
        if (sd(r[9].ud[0]) >= 0)
        {
            if (call.checkpoint(32, 0x23cc24))
                return;
            goto L23cc24;
        }
        r[3].ud[0] = 1;
        if (r[17].ud[0] == r[3].ud[0])
        {
            r[7].ud[0] = sx(r[7].uw[0] - r[8].uw[0]);
        }
        r[4].ud[0] = sx(r[10].uw[0] + 0x36);
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[7].uw[0]) >> 1));
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[20].uw[0] + 0x1);
        bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[3].uw[0]);
        if (r[3].ud[0] == 0)
        {
            call.ctx->pc = 0x23cc7c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[3].ud[0] = call.ctx->lo;
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
        r[18].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
        goto L23cd98;
    L23cc94:
        r[22].ud[0] = sx(r[20].uw[0] << 1);
        r[21].ud[0] = sx(r[16].uw[0] + r[22].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[21].uw[0])));
        r[4] = r[30];
        r[6].ud[0] = sx(call.sp() + 0xe8);
        r[7].ud[0] = sx(call.sp() + 0xec);
        if (call.callGuest(8, 0x2386a0, 0x23ccb4)) // GetNameTextureInfo
            return;
    L23ccb4:
        r[19] = r[2];
        r[3].ud[0] = sx(word(call, call.sp() + 0xec));
        r[2].ud[0] = sx(word(call, call.sp() + 0xe8));
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        word(call, call.sp() + 0xb4) = r[3].uw[0];
        r[3].ud[0] = 0x16;
        word(call, call.sp() + 0xb8) = r[3].uw[0];
        r[2].ud[0] = 0x17;
        word(call, call.sp() + 0xbc) = r[2].uw[0];
        r[2].ud[0] = sx(r[18].uw[0] + 0x2);
        word(call, call.sp() + 0xc0) = r[2].uw[0];
        r[2].ud[0] = sx(r[23].uw[0] + 0x2);
        word(call, call.sp() + 0xc4) = r[2].uw[0];
        word(call, call.sp() + 0xc8) = r[3].uw[0];
        r[2].ud[0] = 0x15;
        word(call, call.sp() + 0xcc) = r[2].uw[0];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0xc0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7].ud[0] = sx(call.sp() + 0xe0);
        r[8] = r[7];
        r[9].ud[0] = sx(call.sp() + 0xe4);
        r[10] = r[9];
        if (call.callGuest(8, 0x22d030, 0x23cd18)) // DrawMenu2DSprite
            return;
    L23cd18:
        word(call, call.sp() + 0xd0) = r[18].uw[0];
        word(call, call.sp() + 0xd4) = r[23].uw[0];
        r[2].ud[0] = 0x16;
        word(call, call.sp() + 0xd8) = r[2].uw[0];
        r[2].ud[0] = 0x15;
        word(call, call.sp() + 0xdc) = r[2].uw[0];
        r[4] = r[19];
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7].ud[0] = sx(call.sp() + 0xa8);
        r[8] = r[7];
        r[9].ud[0] = sx(call.sp() + 0xac);
        r[10] = r[9];
        if (call.callGuest(8, 0x22d030, 0x23cd54)) // DrawMenu2DSprite
            return;
    L23cd54:
        r[4] = {};
        if (sd(r[20].ud[0]) >= 0)
        {
            r[3].ud[0] = 1;
            if (r[17].ud[0] == r[3].ud[0])
            {
                r[2] = r[21];
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] - 0x2)));
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[21].uw[0])));
                r[4] = r[20];
                if (call.callGuest(8, 0x23c880, 0x23cd84)) // GetFontLRTumeW
                    return;
            L23cd84:
                r[4] = r[2];
            }
        }
        r[3].ud[0] = 0x14;
        r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        r[18].ud[0] = sx(r[18].uw[0] - r[3].uw[0]);
        r[20].ud[0] = sx(r[20].uw[0] - 0x1);
    L23cd98:
        if (sd(r[20].ud[0]) >= 0)
        {
            if (call.checkpoint(32, 0x23cc94))
                return;
            goto L23cc94;
        }
        goto out;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x23cb50, 0x23cbc8, 0x23cc40, 0x23cc24, 0x23ccb4, 0x23cd18, 0x23cd54, 0x23cd84, 0x23cc94);
}
