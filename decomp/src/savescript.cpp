// The town and event scripts' commands over the save data (CSaveData through its pointer at 0x2A250C): the time and
// the day, the game flags and int flags, the party, the visited maps and quest dungeons, the Atla parts and chips,
// the dungeon status, the equipped weapon, the NPCs' talk messages and request events, the skills, lost items.
// Each reads its arguments from the script's stack (GetStackInt, GetStackFloat) and returns 1.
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

    // int _SGET_TIME(RS_STACKDATA *, int): the script command that pushes the play time (GetNowTime).
    DC_ROUTINE(0x195ad0, "_SGET_TIME__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195aec: goto L195aec;
        case 0x195afc: goto L195afc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x157bd0, 0x195aec)) // CSaveData::GetNowTime
            return;
    L195aec:
        r[4] = r[16];
        f[12] = f[0];
        if (call.callGuest(8, 0x18a400, 0x195afc)) // SetStack
            return;
    L195afc:
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195ad0, 0x195aec, 0x195afc);

    // int _SSET_TIME(RS_STACKDATA *, int): the script command that sets the play time (SetNowTime).
    DC_ROUTINE(0x195a90, "_SSET_TIME__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x195aa0: goto L195aa0;
        case 0x195ab0: goto L195ab0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a3a0, 0x195aa0)) // GetStackFloat
            return;
    L195aa0:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        f[12] = f[0];
        if (call.callGuest(8, 0x157bc0, 0x195ab0)) // CSaveData::SetNowTime
            return;
    L195ab0:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x195a90, 0x195aa0, 0x195ab0);

    // int _SADD_TIME(RS_STACKDATA *, int): the script command that adds to the play time (AddNowTime).
    DC_ROUTINE(0x195b20, "_SADD_TIME__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x195b30: goto L195b30;
        case 0x195b40: goto L195b40;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a3a0, 0x195b30)) // GetStackFloat
            return;
    L195b30:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        f[12] = f[0];
        if (call.callGuest(8, 0x157be0, 0x195b40)) // CSaveData::AddNowTime
            return;
    L195b40:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x195b20, 0x195b30, 0x195b40);

    // int _SGET_DAY(RS_STACKDATA *, int): the script command that pushes the day (GetDay).
    DC_ROUTINE(0x195a40, "_SGET_DAY__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195a5c: goto L195a5c;
        case 0x195a6c: goto L195a6c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x157d00, 0x195a5c)) // CSaveData::GetDay
            return;
    L195a5c:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x195a6c)) // SetStack
            return;
    L195a6c:
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195a40, 0x195a5c, 0x195a6c);

    // int _SGET_GAME_FLAG(RS_STACKDATA *, int): the script command that pushes a game flag (GetGameFlag).
    DC_ROUTINE(0x194f90, "_SGET_GAME_FLAG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x194fc0: goto L194fc0;
        case 0x194fd0: goto L194fd0;
        case 0x194fe0: goto L194fe0;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 2;
        if (r[5].ud[0] == r[2].ud[0])
            goto L194fb4;
        r[2] = {};
        goto L194fe4;
    L194fb4:
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x194fc0)) // GetStackInt
            return;
    L194fc0:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5] = r[2];
        if (call.callGuest(8, 0x158200, 0x194fd0)) // CSaveData::GetGameFlag
            return;
    L194fd0:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x194fe0)) // SetStack
            return;
    L194fe0:
        r[2].ud[0] = 1;
    L194fe4:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x194f90, 0x194fc0, 0x194fd0, 0x194fe0);

    // int _SSET_GAME_FLAG(RS_STACKDATA *, int): the script command that sets a game flag (SetGameFlag).
    DC_ROUTINE(0x194f10, "_SSET_GAME_FLAG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x194f44: goto L194f44;
        case 0x194f54: goto L194f54;
        case 0x194f68: goto L194f68;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = 2;
        if (r[5].ud[0] == r[2].ud[0])
            goto L194f38;
        r[2] = {};
        goto L194f6c;
    L194f38:
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x194f44)) // GetStackInt
            return;
    L194f44:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x194f54)) // GetStackInt
            return;
    L194f54:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, 0x158280, 0x194f68)) // CSaveData::SetGameFlag
            return;
    L194f68:
        r[2].ud[0] = 1;
    L194f6c:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x194f10, 0x194f44, 0x194f54, 0x194f68);

    // int _SGET_GAME_INT_FLAG(RS_STACKDATA *, int): the script command that pushes an int flag (GetGameIntFlag).
    DC_ROUTINE(0x195080, "_SGET_GAME_INT_FLAG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1950b0: goto L1950b0;
        case 0x1950c0: goto L1950c0;
        case 0x1950d0: goto L1950d0;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 2;
        if (r[5].ud[0] == r[2].ud[0])
            goto L1950a4;
        r[2] = {};
        goto L1950d4;
    L1950a4:
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1950b0)) // GetStackInt
            return;
    L1950b0:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5] = r[2];
        if (call.callGuest(8, 0x158320, 0x1950c0)) // CSaveData::GetGameIntFlag
            return;
    L1950c0:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x1950d0)) // SetStack
            return;
    L1950d0:
        r[2].ud[0] = 1;
    L1950d4:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195080, 0x1950b0, 0x1950c0, 0x1950d0);

    // int _SSET_GAME_INT_FLAG(RS_STACKDATA *, int): the script command that sets an int flag (SetGameIntFlag).
    DC_ROUTINE(0x195000, "_SSET_GAME_INT_FLAG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195034: goto L195034;
        case 0x195044: goto L195044;
        case 0x195058: goto L195058;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = 2;
        if (r[5].ud[0] == r[2].ud[0])
            goto L195028;
        r[2] = {};
        goto L19505c;
    L195028:
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x195034)) // GetStackInt
            return;
    L195034:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x195044)) // GetStackInt
            return;
    L195044:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, 0x158360, 0x195058)) // CSaveData::SetGameIntFlag
            return;
    L195058:
        r[2].ud[0] = 1;
    L19505c:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x195000, 0x195034, 0x195044, 0x195058);

    // int _SGET_PARTY_NUM(RS_STACKDATA *, int): the script command that pushes the party's size (the dungeon status's).
    DC_ROUTINE(0x195430, "_SGET_PARTY_NUM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19544c: goto L19544c;
        case 0x19545c: goto L19545c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x1581e0, 0x19544c)) // CSaveData::GetDngStatus
            return;
    L19544c:
        r[4] = r[16];
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x5)));
        if (call.callGuest(8, 0x18a3e0, 0x19545c)) // SetStack
            return;
    L19545c:
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195430, 0x19544c, 0x19545c);

    // int _SSET_PARTY_NUM(RS_STACKDATA *, int): the script command that sets the party's size in the dungeon status.
    DC_ROUTINE(0x195480, "_SSET_PARTY_NUM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1954a0: goto L1954a0;
        case 0x1954b0: goto L1954b0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x1581e0, 0x1954a0)) // CSaveData::GetDngStatus
            return;
    L1954a0:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x1954b0)) // GetStackInt
            return;
    L1954b0:
        byte(call, r[16].uw[0] + 0x5) = static_cast<uint8_t>(r[2].uw[0]);
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x195480, 0x1954a0, 0x1954b0);

    // int _SADD_VISIT_MAP(RS_STACKDATA *, int): the script command that marks a map visited (VisitMap) and pushes its
    // quest dungeon (QuestDungeon).
    DC_ROUTINE(0x195540, "_SADD_VISIT_MAP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195564: goto L195564;
        case 0x195588: goto L195588;
        case 0x1955a8: goto L1955a8;
        case 0x1955c8: goto L1955c8;
        case 0x1955e4: goto L1955e4;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x195564)) // GetStackInt
            return;
    L195564:
        r[16].ud[0] = sx(r[2].uw[0] - 0x1);
        r[2].ud[0] = 1;
        r[1].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L195588;
        r[4] = r[18];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x195588)) // GetStackInt
            return;
    L195588:
        r[1].ud[0] = sd(r[16].ud[0]) < 200 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1955b4;
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, 0x158800, 0x1955a8)) // CSaveData::VisitMap
            return;
    L1955a8:
        r[5] = r[2];
        goto L1955cc;
    L1955b4:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, 0x158870, 0x1955c8)) // CSaveData::QuestDungeon
            return;
    L1955c8:
        r[5] = r[2];
    L1955cc:
        r[1].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1955e4;
        r[4] = r[18];
        if (call.callGuest(8, 0x18a3e0, 0x1955e4)) // SetStack
            return;
    L1955e4:
        r[2].ud[0] = 1;
        call.close(0x40, saves);
    }
    DC_RESUMES(0x195540, 0x195564, 0x195588, 0x1955a8, 0x1955c8, 0x1955e4);

    // int _SET_QUEST_DUNGEON(RS_STACKDATA *, int): the script command that sets a quest dungeon (QuestDungeon).
    DC_ROUTINE(0x1bd540, "_SET_QUEST_DUNGEON__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bd55c: goto L1bd55c;
        case 0x1bd56c: goto L1bd56c;
        case 0x1bd580: goto L1bd580;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bd55c)) // GetStackInt
            return;
    L1bd55c:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x1bb930, 0x1bd56c)) // GetStackInt
            return;
    L1bd56c:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, 0x158870, 0x1bd580)) // CSaveData::QuestDungeon
            return;
    L1bd580:
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1bd540, 0x1bd55c, 0x1bd56c, 0x1bd580);

    // int _SGET_DUNGEON_STATUS(RS_STACKDATA *, int): the script command that pushes a dungeon's status (QuestDungeon)
    // and the dungeon status's.
    DC_ROUTINE(0x195370, "_SGET_DUNGEON_STATUS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195394: goto L195394;
        case 0x1953a8: goto L1953a8;
        case 0x1953e0: goto L1953e0;
        case 0x1953f4: goto L1953f4;
        case 0x195408: goto L195408;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x1581e0, 0x195394)) // CSaveData::GetDngStatus
            return;
    L195394:
        r[16] = r[2];
        r[4] = r[18];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1953a8)) // GetStackInt
            return;
    L1953a8:
        r[17] = r[2];
        if (sd(r[17].ud[0]) < 0)
            goto L1953c0;
        r[2].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1953cc;
    L1953c0:
        r[2] = {};
        goto L19540c;
    L1953cc:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5] = r[17];
        r[6] = {};
        if (call.callGuest(8, 0x158870, 0x1953e0)) // CSaveData::QuestDungeon
            return;
    L1953e0:
        r[4] = r[18];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x1953f4)) // SetStack
            return;
    L1953f4:
        r[2].ud[0] = sx(r[17].uw[0] + r[16].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x42bf)));
        r[4] = r[18];
        if (call.callGuest(8, 0x18a3e0, 0x195408)) // SetStack
            return;
    L195408:
        r[2].ud[0] = 1;
    L19540c:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x195370, 0x195394, 0x1953a8, 0x1953e0, 0x1953f4, 0x195408);

    // int _SATRA_PARTS_GET(RS_STACKDATA *, int): the script command that gives an Atla part (AtraPartsGet).
    DC_ROUTINE(0x1957d0, "_SATRA_PARTS_GET__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1957ec: goto L1957ec;
        case 0x1957fc: goto L1957fc;
        case 0x195810: goto L195810;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1957ec)) // GetStackInt
            return;
    L1957ec:
        r[16].ud[0] = sx(r[2].uw[0] - 0x1);
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x1957fc)) // GetStackInt
            return;
    L1957fc:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, 0x158660, 0x195810)) // CSaveData::AtraPartsGet
            return;
    L195810:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1957d0, 0x1957ec, 0x1957fc, 0x195810);

    // int _SATRA_CHIP_GET(RS_STACKDATA *, int): the script command that gives an Atla chip (AtraChipGet).
    DC_ROUTINE(0x195830, "_SATRA_CHIP_GET__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19584c: goto L19584c;
        case 0x19585c: goto L19585c;
        case 0x195870: goto L195870;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19584c)) // GetStackInt
            return;
    L19584c:
        r[16].ud[0] = sx(r[2].uw[0] - 0x1);
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x19585c)) // GetStackInt
            return;
    L19585c:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, 0x158760, 0x195870)) // CSaveData::AtraChipGet
            return;
    L195870:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x195830, 0x19584c, 0x19585c, 0x195870);

    // int _SGET_ATRA_PARTS_NUM(RS_STACKDATA *, int): the script command that pushes a village's Atla parts count (the
    // edit parts info's).
    DC_ROUTINE(0x195990, "_SGET_ATRA_PARTS_NUM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1959b8: goto L1959b8;
        case 0x1959dc: goto L1959dc;
        case 0x1959c8: goto L1959c8;
        case 0x195a14: goto L195a14;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = {};
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1959b8)) // GetStackInt
            return;
    L1959b8:
        r[17].ud[0] = sx(r[2].uw[0] - 0x1);
        r[18] = {};
        goto L1959f8;
    L1959c8:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5] = r[17];
        r[6] = r[18];
        if (call.callGuest(8, 0x157ff0, 0x1959dc)) // CSaveData::GetEditPartsInfo
            return;
    L1959dc:
        if (r[2].ud[0] == 0)
            goto L1959f4;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4)));
        if (r[2].ud[0] == 0)
            goto L1959f4;
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1959f4:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1959f8:
        r[2].ud[0] = sd(r[18].ud[0]) < 24 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1959c8))
                return;
            goto L1959c8;
        }
        r[4] = r[19];
        r[5] = r[16];
        if (call.callGuest(8, 0x18a3e0, 0x195a14)) // SetStack
            return;
    L195a14:
        r[2].ud[0] = 1;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x195990, 0x1959b8, 0x1959dc, 0x1959c8, 0x195a14);

    // int _SGET_EQUIP_WEAPON(RS_STACKDATA *, int): the script command that pushes a character's equipped weapon (in the
    // old numbering: TransWepNoNewToOld).
    DC_ROUTINE(0x195690, "_SGET_EQUIP_WEAPON__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1956b0: goto L1956b0;
        case 0x1956c4: goto L1956c4;
        case 0x195714: goto L195714;
        case 0x195724: goto L195724;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x1581e0, 0x1956b0)) // CSaveData::GetDngStatus
            return;
    L1956b0:
        r[17] = r[2];
        r[4] = r[16];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1956c4)) // GetStackInt
            return;
    L1956c4:
        if (sd(r[2].ud[0]) < 0)
            goto L1956d8;
        r[3].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1956e4;
    L1956d8:
        r[2] = {};
        goto L195728;
    L1956e4:
        r[3].ud[0] = 0xaa8;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x450c)));
        if (call.callGuest(8, 0x2256e0, 0x195714)) // TransWepNoNewToOld
            return;
    L195714:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x195724)) // SetStack
            return;
    L195724:
        r[2].ud[0] = 1;
    L195728:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x195690, 0x1956b0, 0x1956c4, 0x195714, 0x195724);

    // int _SGET_NPC_TALK_MES(RS_STACKDATA *, int): the script command that pushes an NPC's talk message
    // (GetGrdNPCData).
    DC_ROUTINE(0x18f890, "_SGET_NPC_TALK_MES__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18f8c0: goto L18f8c0;
        case 0x18f8d4: goto L18f8d4;
        case 0x18f8f8: goto L18f8f8;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L18f8b4;
        r[2] = {};
        goto L18f8fc;
    L18f8b4:
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18f8c0)) // GetStackInt
            return;
    L18f8c0:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5].ud[0] = sx(gpWord(call, -0x6fe0));
        r[6] = r[2];
        if (call.callGuest(8, 0x1580d0, 0x18f8d4)) // CSaveData::GetGrdNPCData
            return;
    L18f8d4:
        if (r[2].ud[0] != 0)
            goto L18f8e8;
        r[2] = {};
        goto L18f8fc;
    L18f8e8:
        r[4] = r[16];
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x8));
        if (call.callGuest(8, 0x18a3e0, 0x18f8f8)) // SetStack
            return;
    L18f8f8:
        r[2].ud[0] = 1;
    L18f8fc:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18f890, 0x18f8c0, 0x18f8d4, 0x18f8f8);

    // int _SSET_NPC_TALK_MES(RS_STACKDATA *, int): the script command that sets an NPC's talk message (GetGrdNPCData).
    DC_ROUTINE(0x18f910, "_SSET_NPC_TALK_MES__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18f92c: goto L18f92c;
        case 0x18f940: goto L18f940;
        case 0x18f964: goto L18f964;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18f92c)) // GetStackInt
            return;
    L18f92c:
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        r[5].ud[0] = sx(gpWord(call, -0x6fe0));
        r[6] = r[2];
        if (call.callGuest(8, 0x1580d0, 0x18f940)) // CSaveData::GetGrdNPCData
            return;
    L18f940:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
            goto L18f958;
        r[2] = {};
        goto L18f96c;
    L18f958:
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x18f964)) // GetStackInt
            return;
    L18f964:
        word(call, r[16].uw[0] + 0x8) = r[2].uw[0];
        r[2].ud[0] = 1;
    L18f96c:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18f910, 0x18f92c, 0x18f940, 0x18f964);

    // int _SSET_REQUEST_EVENT_FLAG(RS_STACKDATA *, int): the script command that sets a request event flag
    // (GetGrdData).
    DC_ROUTINE(0x1954d0, "_SSET_REQUEST_EVENT_FLAG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1954ec: goto L1954ec;
        case 0x1954fc: goto L1954fc;
        case 0x195520: goto L195520;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1954ec)) // GetStackInt
            return;
    L1954ec:
        r[5].ud[0] = sx(r[2].uw[0] - 0x1);
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x157fb0, 0x1954fc)) // CSaveData::GetGrdData
            return;
    L1954fc:
        r[16] = r[2];
        if (r[16].ud[0] != 0)
            goto L195514;
        r[2] = {};
        goto L195528;
    L195514:
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x195520)) // GetStackInt
            return;
    L195520:
        word(call, r[16].uw[0] + 0x64) = r[2].uw[0];
        r[2].ud[0] = 1;
    L195528:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1954d0, 0x1954ec, 0x1954fc, 0x195520);

    // int _SSKILL_GET(RS_STACKDATA *, int): the script command that gives a character a skill (the dungeon status's).
    DC_ROUTINE(0x195610, "_SSKILL_GET__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195630: goto L195630;
        case 0x195640: goto L195640;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x1581e0, 0x195630)) // CSaveData::GetDngStatus
            return;
    L195630:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x195640)) // GetStackInt
            return;
    L195640:
        if (sd(r[2].ud[0]) < 0)
            goto L195654;
        r[3].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L195660;
    L195654:
        r[2] = {};
        goto L195674;
    L195660:
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        word(call, r[2].uw[0] + 0x4324) = r[3].uw[0];
        r[2] = r[3];
    L195674:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x195610, 0x195630, 0x195640);

    // int _SITEM_LOST(RS_STACKDATA *, int): the script command that takes an item away (CDngStatusData::LostItem).
    DC_ROUTINE(0x195770, "_SITEM_LOST__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195790: goto L195790;
        case 0x1957a0: goto L1957a0;
        case 0x1957b0: goto L1957b0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x1581e0, 0x195790)) // CSaveData::GetDngStatus
            return;
    L195790:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x1957a0)) // GetStackInt
            return;
    L1957a0:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x1bdb60, 0x1957b0)) // CDngStatusData::LostItem
            return;
    L1957b0:
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x195770, 0x195790, 0x1957a0, 0x1957b0);

    // int _CHECK_MARDAN(RS_STACKDATA *, int): the script command that pushes whether the Mardan sword was given (the
    // save data's flag).
    DC_ROUTINE(0x1bd400, "_CHECK_MARDAN__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bd420: goto L1bd420;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(gpWord(call, kSaveData));
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] + 0x2f94));
        if (call.callGuest(8, 0x1bb9c0, 0x1bd420)) // SetStack
            return;
    L1bd420:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bd400, 0x1bd420);

    // int _SGET_REQUEST(RS_STACKDATA *, int): the script command that pushes a request's state (GetGrdData).
    DC_ROUTINE(0x195890, "_SGET_REQUEST__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1958a8: goto L1958a8;
        case 0x1958b8: goto L1958b8;
        case 0x1958d0: goto L1958d0;
        case 0x1958ec: goto L1958ec;
        case 0x195930: goto L195930;
        case 0x19596c: goto L19596c;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1958a8)) // GetStackInt
            return;
    L1958a8:
        r[5].ud[0] = sx(r[2].uw[0] - 0x1);
        r[4].ud[0] = sx(gpWord(call, kSaveData));
        if (call.callGuest(8, 0x157fb0, 0x1958b8)) // CSaveData::GetGrdData
            return;
    L1958b8:
        if (r[2].ud[0] != 0)
            goto L1958dc;
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x18a3e0, 0x1958d0)) // SetStack
            return;
    L1958d0:
        r[2] = {};
        goto L195970;
    L1958dc:
        r[5] = {};
        r[4] = {};
        goto L195908;
    L1958ec:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x4));
        if (r[3].ud[0] == 0)
            goto L195904;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L195904:
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L195908:
        r[3].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1958ec))
                return;
            goto L1958ec;
        }
        r[6].ud[0] = sx(word(call, r[2].uw[0]));
        if (r[5].ud[0] != r[6].ud[0])
            goto L195938;
        r[4] = r[16];
        r[5].ud[0] = 0x64;
        if (call.callGuest(8, 0x18a3e0, 0x195930)) // SetStack
            return;
    L195930:
        goto L19596c;
    L195938:
        r[4] = r[16];
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[6].uw[0]);
        if (r[6].ud[0] != 0)
            goto L195960;
        call.ctx->pc = 0x19595c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
    L195960:
        r[5].ud[0] = call.ctx->lo;
        if (call.callGuest(8, 0x18a3e0, 0x19596c)) // SetStack
            return;
    L19596c:
        r[2].ud[0] = 1;
    L195970:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195890, 0x1958a8, 0x1958b8, 0x1958d0, 0x1958ec, 0x195930, 0x19596c);
}
