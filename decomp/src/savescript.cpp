// The town and event scripts' commands over the save data (CSaveData through its pointer, world.h: saveDataPtr): the
// time and the day, the game flags and int flags, the party, the visited maps and quest dungeons, the Atla parts and
// chips, the dungeon status, the equipped weapon, the NPCs' talk messages and request events, the skills, lost items.
// Each reads its arguments from the script's stack (GetStackInt, GetStackFloat) and returns 1.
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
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
        r[4].ud[0] = sx(world().saveDataPtr);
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
        r[4].ud[0] = sx(world().saveDataPtr);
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
        r[4].ud[0] = sx(world().saveDataPtr);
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
        r[4].ud[0] = sx(world().saveDataPtr);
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
        if (r[5].ud[0] != r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x194fc0)) // GetStackInt
                return;
        L194fc0:
            r[4].ud[0] = sx(world().saveDataPtr);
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
        }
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
        if (r[5].ud[0] != r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x194f44)) // GetStackInt
                return;
        L194f44:
            r[16] = r[2];
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x194f54)) // GetStackInt
                return;
        L194f54:
            r[4].ud[0] = sx(world().saveDataPtr);
            r[5] = r[16];
            r[6] = r[2];
            if (call.callGuest(8, 0x158280, 0x194f68)) // CSaveData::SetGameFlag
                return;
        L194f68:
            r[2].ud[0] = 1;
        }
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
        if (r[5].ud[0] != r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x1950b0)) // GetStackInt
                return;
        L1950b0:
            r[4].ud[0] = sx(world().saveDataPtr);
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
        }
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
        if (r[5].ud[0] != r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x195034)) // GetStackInt
                return;
        L195034:
            r[16] = r[2];
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x195044)) // GetStackInt
                return;
        L195044:
            r[4].ud[0] = sx(world().saveDataPtr);
            r[5] = r[16];
            r[6] = r[2];
            if (call.callGuest(8, 0x158360, 0x195058)) // CSaveData::SetGameIntFlag
                return;
        L195058:
            r[2].ud[0] = 1;
        }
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
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x19544c)) // CSaveData::GetDngStatus
            return;
    L19544c:
        r[4] = r[16];
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[2].uw[0])));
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
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x1954a0)) // CSaveData::GetDngStatus
            return;
    L1954a0:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x1954b0)) // GetStackInt
            return;
    L1954b0:
        DC_FIELD(CDngStatusData, partySize, call.ram, r[16].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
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
        if (r[1].ud[0] == 0)
        {
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x195588)) // GetStackInt
                return;
        }
    L195588:
        r[1].ud[0] = sd(r[16].ud[0]) < 200 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().saveDataPtr);
            r[5] = r[16];
            r[6] = r[2];
            if (call.callGuest(8, 0x158800, 0x1955a8)) // CSaveData::VisitMap
                return;
        L1955a8:
            r[5] = r[2];
        }
        else
        {
            r[4].ud[0] = sx(world().saveDataPtr);
            r[5] = r[16];
            r[6] = r[2];
            if (call.callGuest(8, 0x158870, 0x1955c8)) // CSaveData::QuestDungeon
                return;
        L1955c8:
            r[5] = r[2];
        }
        r[1].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4] = r[18];
            if (call.callGuest(8, 0x18a3e0, 0x1955e4)) // SetStack
                return;
        }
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
        r[4].ud[0] = sx(world().saveDataPtr);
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
        r[4].ud[0] = sx(world().saveDataPtr);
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
        if (sd(r[17].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L1953cc;
        }
        r[2] = {};
        goto L19540c;
    L1953cc:
        r[4].ud[0] = sx(world().saveDataPtr);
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
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, deepestFloors, call.ram, r[2].uw[0] + 0x42bf)));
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
        r[4].ud[0] = sx(world().saveDataPtr);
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
        r[4].ud[0] = sx(world().saveDataPtr);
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
        for (;;)
        {
        L1959c8:
            r[4].ud[0] = sx(world().saveDataPtr);
            r[5] = r[17];
            r[6] = r[18];
            if (call.callGuest(8, 0x157ff0, 0x1959dc)) // CSaveData::GetEditPartsInfo
                return;
        L1959dc:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SavePartInfo, inUse, call.ram, r[2].uw[0])));
                if (r[2].ud[0] != 0)
                {
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                }
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1959f8:
            r[2].ud[0] = sd(r[18].ud[0]) < 24 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1959c8))
                return;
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
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x1956b0)) // CSaveData::GetDngStatus
            return;
    L1956b0:
        r[17] = r[2];
        r[4] = r[16];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1956c4)) // GetStackInt
            return;
    L1956c4:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[3].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto L1956e4;
        }
        r[2] = {};
        goto L195728;
    L1956e4:
        r[3].ud[0] = 0xaa8;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[2].uw[0] + r[17].uw[0]) + 0x4340)));
        r[2].ud[0] = sx((((r[3].uw[0] << 5) - r[3].uw[0]) << 3) + r[4].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[2].uw[0] + 0x450c)));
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
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18f8c0)) // GetStackInt
                return;
        L18f8c0:
            r[4].ud[0] = sx(world().saveDataPtr);
            r[5].ud[0] = sx(world().edNowMap);
            r[6] = r[2];
            if (call.callGuest(8, 0x1580d0, 0x18f8d4)) // CSaveData::GetGrdNPCData
                return;
        L18f8d4:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L18f8fc;
            }
            r[4] = r[16];
            r[5].ud[0] = sx(DC_FIELD(SaveGrdNpc, talkMes, call.ram, r[2].uw[0]));
            if (call.callGuest(8, 0x18a3e0, 0x18f8f8)) // SetStack
                return;
        L18f8f8:
            r[2].ud[0] = 1;
        }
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
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5].ud[0] = sx(world().edNowMap);
        r[6] = r[2];
        if (call.callGuest(8, 0x1580d0, 0x18f940)) // CSaveData::GetGrdNPCData
            return;
    L18f940:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x18f964)) // GetStackInt
                return;
        L18f964:
            DC_FIELD(SaveGrdNpc, talkMes, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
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
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157fb0, 0x1954fc)) // CSaveData::GetGrdData
            return;
    L1954fc:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x195520)) // GetStackInt
                return;
        L195520:
            DC_FIELD(SaveGround, requestEvent, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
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
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x195630)) // CSaveData::GetDngStatus
            return;
    L195630:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x195640)) // GetStackInt
            return;
    L195640:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[3].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto L195660;
        }
        r[2] = {};
        goto L195674;
    L195660:
        r[3].ud[0] = 1;
        DC_ELEMENT(CDngStatusData, specialSkills, call.ram, ((r[2].uw[0] << 2) + r[16].uw[0]) + 0x4324) = r[3].uw[0];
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
        r[4].ud[0] = sx(world().saveDataPtr);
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
        r[2].ud[0] = sx(world().saveDataPtr);
        r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
        r[5].ud[0] = sx(DC_MEMBER(CSaveData, mardanCatches, call.ram, r[1].uw[0] + 0x2f94));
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
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157fb0, 0x1958b8)) // CSaveData::GetGrdData
            return;
    L1958b8:
        if (r[2].ud[0] == 0)
        {
            r[4] = r[16];
            r[5] = {};
            if (call.callGuest(8, 0x18a3e0, 0x1958d0)) // SetStack
                return;
        L1958d0:
            r[2] = {};
        }
        else
        {
            r[5] = {};
            r[4] = {};
            goto L195908;
            for (;;)
            {
            L1958ec:
                r[3].ud[0] = sx(DC_ELEMENT(SaveGround, requests, call.ram, ((r[4].uw[0] << 2) + r[2].uw[0]) + 0x4));
                if (r[3].ud[0] != 0)
                {
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L195908:
                r[3].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1958ec))
                    return;
            }
            r[6].ud[0] = sx(DC_FIELD(SaveGround, goalCount, call.ram, r[2].uw[0]));
            if (r[5].ud[0] == r[6].ud[0])
            {
                r[4] = r[16];
                r[5].ud[0] = 0x64;
                if (call.callGuest(8, 0x18a3e0, 0x195930)) // SetStack
                    return;
            L195930:
            }
            else
            {
                r[4] = r[16];
                r[3].ud[0] = sx((r[5].uw[0] << 2) + r[5].uw[0]);
                r[2].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 2);
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[6].uw[0]);
                if (r[6].ud[0] == 0)
                {
                    call.ctx->pc = 0x19595c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[5].ud[0] = call.ctx->lo;
                if (call.callGuest(8, 0x18a3e0, 0x19596c)) // SetStack
                    return;
            }
        L19596c:
            r[2].ud[0] = 1;
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195890, 0x1958a8, 0x1958b8, 0x1958d0, 0x1958ec, 0x195930, 0x19596c);

    // _GET_NPC_PARTS_NO(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_ROUTINE(0x18e9f0, "_GET_NPC_PARTS_NO__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18ea20: goto L18ea20;
        case 0x18ea68: goto L18ea68;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18ea20)) // GetStackInt
                return;
        L18ea20:
            if (sd(r[2].ud[0]) >= 0)
            {
                r[3].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
                if (r[3].ud[0] != 0)
                    goto L18ea40;
            }
            r[2] = {};
            goto L18ea6c;
        L18ea40:
            r[4] = r[16];
            r[1].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(((r[3].uw[0] + r[2].uw[0]) << 4) + edEventInfo(call.ram).villagerInfo);
            r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x48));
            if (call.callGuest(8, 0x18a3e0, 0x18ea68)) // SetStack
                return;
        L18ea68:
            r[2].ud[0] = 1;
        }
    L18ea6c:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18e9f0, 0x18ea20, 0x18ea68);

    // _SET_NPC_MOTION(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, GetStackFloat.
    DC_ROUTINE(0x18ea80, "_SET_NPC_MOTION__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x18eaac: goto L18eaac;
        case 0x18ead4: goto L18ead4;
        case 0x18eafc: goto L18eafc;
        case 0x18eb24: goto L18eb24;
        case 0x18eb40: goto L18eb40;
        default: break;
        }
        call.open(0x60, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18eaac)) // GetStackInt
            return;
    L18eaac:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1d40000;
            r[16].ud[0] = sx(edEventInfo(call.ram).player);
        }
        else
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x18b1c0, 0x18ead4)) // GetNPC
                return;
        L18ead4:
            r[16] = r[2];
        }
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18eafc)) // GetStackInt
                return;
        L18eafc:
            r[17] = r[2];
            r[2].ud[0] = 0xffffffffbf800000ull;
            f[20] = r[2].uw[0];
            r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[19];
                r[19].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a3a0, 0x18eb24)) // GetStackFloat
                    return;
            L18eb24:
                f[20] = f[0];
            }
            r[2].ud[0] = 4;
            if (r[18].ud[0] == r[2].ud[0])
            {
                r[4] = r[19];
                if (call.callGuest(8, 0x18a350, 0x18eb40)) // GetStackInt
                    return;
            L18eb40:
                DC_MEMBER(CCharacter, motionNo, call.ram, r[16].uw[0] + 0xc68) = r[17].uw[0];
                DC_MEMBER(CCharacter, motionFlags, call.ram, r[16].uw[0] + 0xc64) = r[2].uw[0];
                r[2].ud[0] = 0xffffffffbf800000ull;
                DC_MEMBER(CCharacter, motionOverride, call.ram, r[16].uw[0] + 0xc60) = r[2].uw[0];
            }
            else
            {
                DC_MEMBER(CCharacter, motionNo, call.ram, r[16].uw[0] + 0xc68) = r[17].uw[0];
                DC_MEMBER(CCharacter, motionFlags, call.ram, r[16].uw[0] + 0xc64) = 0;
                r[2].ud[0] = 0xffffffffbf800000ull;
                DC_MEMBER(CCharacter, motionOverride, call.ram, r[16].uw[0] + 0xc60) = r[2].uw[0];
            }
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L18eb84;
            }
            DC_MEMBER(CCharacter, motionOverride, call.ram, r[16].uw[0] + 0xc60) = f[20];
        L18eb84:
            r[2].ud[0] = 1;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x60, saves);
    }
    DC_RESUMES(0x18ea80, 0x18eaac, 0x18ead4, 0x18eafc, 0x18eb24, 0x18eb40);

    // _SET_NPC_ANIME(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, CCharacter::ClearTexAnime,
    // CCharacter::TexAnimeOn, CCharacter::TexAnimeOff.
    DC_ROUTINE(0x18ebb0, "_SET_NPC_ANIME__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18ebdc: goto L18ebdc;
        case 0x18ec04: goto L18ec04;
        case 0x18ec2c: goto L18ec2c;
        case 0x18ec4c: goto L18ec4c;
        case 0x18ec70: goto L18ec70;
        case 0x18ec88: goto L18ec88;
        case 0x18eca0: goto L18eca0;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[5];
        r[20].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18ebdc)) // GetStackInt
            return;
    L18ebdc:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).player);
        }
        else
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x18b1c0, 0x18ec04)) // GetNPC
                return;
        }
    L18ec04:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[20];
            r[20].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18ec2c)) // GetStackInt
                return;
        L18ec2c:
            r[17] = r[2];
            r[18].ud[0] = 1;
            r[2].ud[0] = 3;
            if (r[19].ud[0] == r[2].ud[0])
            {
                r[4] = r[20];
                if (call.callGuest(8, 0x18a350, 0x18ec4c)) // GetStackInt
                    return;
            L18ec4c:
                r[18] = r[2];
            }
            r[2].ud[0] = sx(0xffffffff);
            if (r[17].ud[0] == r[2].ud[0])
            {
                if (r[18].ud[0] == 0)
                {
                    r[4] = r[16];
                    if (call.callGuest(8, 0x138020, 0x18ec70)) // CCharacter::ClearTexAnime
                        return;
                }
            }
        L18ec70:
            if (r[18].ud[0] != 0)
            {
                r[4] = r[16];
                r[5] = r[17];
                if (call.callGuest(8, 0x138080, 0x18ec88)) // CCharacter::TexAnimeOn
                    return;
            L18ec88:
            }
            else
            {
                r[4] = r[16];
                r[5] = r[17];
                if (call.callGuest(8, 0x1380b0, 0x18eca0)) // CCharacter::TexAnimeOff
                    return;
            }
        L18eca0:
            r[2].ud[0] = 1;
        }
        call.close(0x60, saves);
    }
    DC_RESUMES(0x18ebb0, 0x18ebdc, 0x18ec04, 0x18ec2c, 0x18ec4c, 0x18ec70, 0x18ec88, 0x18eca0);

    // _TURN_NPC(RS_STACKDATA *, int): it calls GetStackInt, _TURN_CHARA, GetNPC, GetPosition, GetStackFloat,
    // turn_chara.
    DC_ROUTINE(0x18ecd0, "_TURN_NPC__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18ecf0: goto L18ecf0;
        case 0x18ed0c: goto L18ed0c;
        case 0x18ed20: goto L18ed20;
        case 0x18ed48: goto L18ed48;
        case 0x18ed58: goto L18ed58;
        case 0x18ed6c: goto L18ed6c;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[5];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18ecf0)) // GetStackInt
            return;
    L18ecf0:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[5].ud[0] = sx(r[16].uw[0] - 0x1);
            r[4] = r[17];
            if (call.callGuest(8, 0x18e200, 0x18ed0c)) // _TURN_CHARA
                return;
        L18ed0c:
        }
        else
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x18b1c0, 0x18ed20)) // GetNPC
                return;
        L18ed20:
            r[16] = r[2];
            if (r[16].ud[0] == 0)
            {
                r[2] = {};
                goto L18ed70;
            }
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18b5f0, 0x18ed48)) // GetPosition
                return;
        L18ed48:
            r[17].ud[0] = sx(r[17].uw[0] + 0x18);
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3a0, 0x18ed58)) // GetStackFloat
                return;
        L18ed58:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            f[12] = f[0];
            if (call.callGuest(8, 0x18b0e0, 0x18ed6c)) // turn_chara
                return;
        L18ed6c:
            r[2].ud[0] = 1;
        }
    L18ed70:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18ecd0, 0x18ecf0, 0x18ed0c, 0x18ed20, 0x18ed48, 0x18ed58, 0x18ed6c);

    // _NPC_DRAW(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_ROUTINE(0x18ed90, "_NPC_DRAW__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18edb8: goto L18edb8;
        case 0x18edd8: goto L18edd8;
        case 0x18ede4: goto L18ede4;
        case 0x18edc8: goto L18edc8;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18edb8)) // GetStackInt
            return;
    L18edb8:
        r[16] = r[2];
        r[17] = {};
        goto L18ee28;
        for (;;)
        {
        L18edc8:
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18edd8)) // GetStackInt
                return;
        L18edd8:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b210, 0x18ede4)) // GetChara
                return;
        L18ede4:
            if (r[2].ud[0] != 0)
            {
                if (sd(r[4].ud[0]) < 0)
                {
                    r[1].ud[0] = 0x1d40000;
                    edEventInfo(call.ram).npcDraw = r[16].uw[0];
                }
                if (sd(r[4].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[2].ud[0] = 0x1d40000;
                        r[2].ud[0] = sx(0x1d3d284u + r[3].uw[0]);
                        DC_ELEMENT(EdEventInfo, npcDrawOf, call.ram, r[2].uw[0]) = r[16].uw[0];
                    }
                }
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L18ee28:
            r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[18].uw[0] - 0x1)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x18edc8))
                return;
        }
        r[2].ud[0] = 1;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x18ed90, 0x18edb8, 0x18edd8, 0x18ede4, 0x18edc8);

    // _NPC_DRAW_SHADOW(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_ROUTINE(0x18ee60, "_NPC_DRAW_SHADOW__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18ee88: goto L18ee88;
        case 0x18eea8: goto L18eea8;
        case 0x18eeb4: goto L18eeb4;
        case 0x18ee98: goto L18ee98;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18ee88)) // GetStackInt
            return;
    L18ee88:
        r[16] = r[2];
        r[17] = {};
        goto L18eef8;
        for (;;)
        {
        L18ee98:
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18eea8)) // GetStackInt
                return;
        L18eea8:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b210, 0x18eeb4)) // GetChara
                return;
        L18eeb4:
            if (r[2].ud[0] != 0)
            {
                if (sd(r[4].ud[0]) < 0)
                {
                    r[1].ud[0] = 0x1d40000;
                    edEventInfo(call.ram).npcDrawShadow = r[16].uw[0];
                }
                if (sd(r[4].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[2].ud[0] = 0x1d40000;
                        r[2].ud[0] = sx(0x1d3d2c4u + r[3].uw[0]);
                        DC_ELEMENT(EdEventInfo, npcDrawShadowOf, call.ram, r[2].uw[0]) = r[16].uw[0];
                    }
                }
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L18eef8:
            r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[18].uw[0] - 0x1)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x18ee98))
                return;
        }
        r[2].ud[0] = 1;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x18ee60, 0x18ee88, 0x18eea8, 0x18eeb4, 0x18ee98);

    // _SET_NPC_FOOT_SOUND(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CCharacter::FootSoundEnable.
    DC_ROUTINE(0x18ef30, "_SET_NPC_FOOT_SOUND__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18ef58: goto L18ef58;
        case 0x18ef78: goto L18ef78;
        case 0x18ef84: goto L18ef84;
        case 0x18efe0: goto L18efe0;
        case 0x18ef68: goto L18ef68;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18ef58)) // GetStackInt
            return;
    L18ef58:
        r[16] = r[2];
        r[17] = {};
        goto L18efe4;
        for (;;)
        {
        L18ef68:
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18ef78)) // GetStackInt
                return;
        L18ef78:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b210, 0x18ef84)) // GetChara
                return;
        L18ef84:
            if (r[2].ud[0] != 0)
            {
                if (sd(r[4].ud[0]) < 0)
                {
                    r[1].ud[0] = 0x1d40000;
                    edEventInfo(call.ram).npcFootSound = r[16].uw[0];
                }
                if (sd(r[4].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = 0x1d40000;
                        r[3].ud[0] = sx(0x1d3d304u + r[4].uw[0]);
                        DC_ELEMENT(EdEventInfo, npcFootSoundOf, call.ram, r[3].uw[0]) = r[16].uw[0];
                    }
                }
                r[3].ud[0] = 2;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4] = r[2];
                    r[5].ud[0] = 1;
                    if (call.callGuest(8, 0x138220, 0x18efe0)) // CCharacter::FootSoundEnable
                        return;
                }
            }
        L18efe0:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L18efe4:
            r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[18].uw[0] - 0x1)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x18ef68))
                return;
        }
        r[2].ud[0] = 1;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x18ef30, 0x18ef58, 0x18ef78, 0x18ef84, 0x18efe0, 0x18ef68);

    // _SET_NPC_FLOOR_ID(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CCharacter::SetFootSoundID.
    DC_ROUTINE(0x18f020, "_SET_NPC_FLOOR_ID__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18f03c: goto L18f03c;
        case 0x18f048: goto L18f048;
        case 0x18f06c: goto L18f06c;
        case 0x18f07c: goto L18f07c;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18f03c)) // GetStackInt
            return;
    L18f03c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18f048)) // GetChara
            return;
    L18f048:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x18f06c)) // GetStackInt
                return;
        L18f06c:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x138210, 0x18f07c)) // CCharacter::SetFootSoundID
                return;
        L18f07c:
            r[2].ud[0] = 1;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18f020, 0x18f03c, 0x18f048, 0x18f06c, 0x18f07c);

    // _NPC_STEP(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x18f0a0, "_NPC_STEP__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 1;
        return;
    }

    // _NPC_COL(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x18f0b0, "_NPC_COL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18f0d8: goto L18f0d8;
        case 0x18f0f8: goto L18f0f8;
        case 0x18f0e8: goto L18f0e8;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18f0d8)) // GetStackInt
            return;
    L18f0d8:
        r[16] = r[2];
        r[17] = {};
        goto L18f12c;
        for (;;)
        {
        L18f0e8:
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18f0f8)) // GetStackInt
                return;
        L18f0f8:
            if (sd(r[2].ud[0]) >= 0)
            {
                r[4].ud[0] = sx(r[2].uw[0] << 2);
                r[3].ud[0] = 0x1d40000;
                r[3].ud[0] = sx(0x1d3d244u + r[4].uw[0]);
                DC_ELEMENT(EdEventInfo, npcCollisionOf, call.ram, r[3].uw[0]) = r[16].uw[0];
            }
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1d40000;
                edEventInfo(call.ram).npcCollision = r[16].uw[0];
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L18f12c:
            r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[18].uw[0] - 0x1)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x18f0e8))
                return;
        }
        r[2].ud[0] = 1;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x18f0b0, 0x18f0d8, 0x18f0f8, 0x18f0e8);

    // _NPC_STOP(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x18f160, "_NPC_STOP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18f188: goto L18f188;
        case 0x18f1a8: goto L18f1a8;
        case 0x18f198: goto L18f198;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18f188)) // GetStackInt
            return;
    L18f188:
        r[16] = r[2];
        r[17] = {};
        goto L18f1dc;
        for (;;)
        {
        L18f198:
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18f1a8)) // GetStackInt
                return;
        L18f1a8:
            if (sd(r[2].ud[0]) >= 0)
            {
                r[4].ud[0] = sx(r[2].uw[0] << 2);
                r[3].ud[0] = 0x1d40000;
                r[3].ud[0] = sx(0x1d3d344u + r[4].uw[0]);
                DC_ELEMENT(EdEventInfo, npcStopOf, call.ram, r[3].uw[0]) = r[16].uw[0];
            }
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1d40000;
                edEventInfo(call.ram).npcStop = r[16].uw[0];
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L18f1dc:
            r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[18].uw[0] - 0x1)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x18f198))
                return;
        }
        r[2].ud[0] = 1;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x18f160, 0x18f188, 0x18f1a8, 0x18f198);

    // _NPC_DRAW_BEFORE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x18f210, "_NPC_DRAW_BEFORE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18f238: goto L18f238;
        case 0x18f258: goto L18f258;
        case 0x18f248: goto L18f248;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18f238)) // GetStackInt
            return;
    L18f238:
        r[16] = r[2];
        r[17] = {};
        goto L18f278;
        for (;;)
        {
        L18f248:
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18f258)) // GetStackInt
                return;
        L18f258:
            if (sd(r[2].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(0x1d3d384u + r[3].uw[0]);
                DC_ELEMENT(EdEventInfo, npcDrawBefore, call.ram, r[2].uw[0]) = r[16].uw[0];
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L18f278:
            r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[18].uw[0] - 0x1)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x18f248))
                return;
        }
        r[2].ud[0] = 1;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x18f210, 0x18f238, 0x18f258, 0x18f248);

    // _INIT_NPC_CLOTH(RS_STACKDATA *, int): it calls GetStackInt, GetNPC.
    DC_ROUTINE(0x18f2b0, "_INIT_NPC_CLOTH__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18f2c0: goto L18f2c0;
        case 0x18f2e8: goto L18f2e8;
        case 0x18f314: goto L18f314;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18f2c0)) // GetStackInt
            return;
    L18f2c0:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).player);
        }
        else
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x18b1c0, 0x18f2e8)) // GetNPC
                return;
        }
    L18f2e8:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[2];
            r[5].ud[0] = sx(0xffffffff);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, clothStep, call.ram, DC_MEMBER(CNPCharacter, vtable, call.ram, r[2].uw[0] + 0xa0) + 0x94));
            if (call.callGuest(8, r[25].uw[0], 0x18f314))
                return;
        L18f314:
            r[2].ud[0] = 1;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18f2b0, 0x18f2c0, 0x18f2e8, 0x18f314);

    // _NPC_CLOTH_FLOOR(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_ROUTINE(0x18f330, "_NPC_CLOTH_FLOOR__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18f34c: goto L18f34c;
        case 0x18f358: goto L18f358;
        case 0x18f37c: goto L18f37c;
        case 0x18f394: goto L18f394;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18f34c)) // GetStackInt
            return;
    L18f34c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18f358)) // GetChara
            return;
    L18f358:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x18f37c)) // GetStackInt
                return;
        L18f37c:
            r[4] = r[16];
            r[5] = r[2];
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, clothFloor, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0x98));
            if (call.callGuest(8, r[25].uw[0], 0x18f394))
                return;
        L18f394:
            r[2].ud[0] = 1;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18f330, 0x18f34c, 0x18f358, 0x18f37c, 0x18f394);

    // _NPC_CLOTH_STEP(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_ROUTINE(0x18f3b0, "_NPC_CLOTH_STEP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18f3d8: goto L18f3d8;
        case 0x18f3e4: goto L18f3e4;
        case 0x18f418: goto L18f418;
        case 0x18f440: goto L18f440;
        case 0x18f428: goto L18f428;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18f3d8)) // GetStackInt
            return;
    L18f3d8:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18f3e4)) // GetChara
            return;
    L18f3e4:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[17].ud[0] = 1;
            r[1].ud[0] = sd(r[18].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[19];
                if (call.callGuest(8, 0x18a350, 0x18f418)) // GetStackInt
                    return;
            L18f418:
                r[17] = r[2];
            }
            r[18] = {};
            goto L18f444;
            for (;;)
            {
            L18f428:
                r[4] = r[16];
                r[5] = {};
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, clothStep, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0x94));
                if (call.callGuest(8, r[25].uw[0], 0x18f440))
                    return;
            L18f440:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L18f444:
                r[2].ud[0] = sd(r[18].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18f428))
                    return;
            }
            r[2].ud[0] = 1;
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x18f3b0, 0x18f3d8, 0x18f3e4, 0x18f418, 0x18f440, 0x18f428);

    // _SET_NPC_AMBIENT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, sceVu0CopyVector.
    DC_ROUTINE(0x18f480, "_SET_NPC_AMBIENT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18f4a4: goto L18f4a4;
        case 0x18f4b0: goto L18f4b0;
        case 0x18f4f4: goto L18f4f4;
        case 0x18f520: goto L18f520;
        case 0x18f554: goto L18f554;
        case 0x18f574: goto L18f574;
        case 0x18f594: goto L18f594;
        case 0x18f5bc: goto L18f5bc;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18f4a4)) // GetStackInt
            return;
    L18f4a4:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18f4b0)) // GetChara
            return;
    L18f4b0:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x269bb0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[5].uw[0], &r[2]);
            r[2].ud[0] = 1;
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = sx(r[16].uw[0] + 0xce0);
                if (call.callGuest(8, 0x121830, 0x18f4f4)) // sceVu0CopyVector
                    return;
            L18f4f4:
                r[2].ud[0] = 1;
                goto L18f5d0;
            }
            r[2].ud[0] = sx(r[17].uw[0] - 0x2);
            r[1].ud[0] = r[2].ud[0] < 0x2 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4] = r[18];
                r[18].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x18f520)) // GetStackInt
                    return;
            L18f520:
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                DC_FIELD(CCharacter, ambientAddR, call.ram, r[16].uw[0]) = f[0];
                DC_FIELD(CCharacter, ambientAddG, call.ram, r[16].uw[0]) = f[0];
                DC_FIELD(CCharacter, ambientAddB, call.ram, r[16].uw[0]) = f[0];
            }
            r[2].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[18];
                r[18].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x18f554)) // GetStackInt
                    return;
            L18f554:
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                DC_FIELD(CCharacter, ambientAddR, call.ram, r[16].uw[0]) = f[0];
                r[4] = r[18];
                r[18].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x18f574)) // GetStackInt
                    return;
            L18f574:
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                DC_FIELD(CCharacter, ambientAddG, call.ram, r[16].uw[0]) = f[0];
                r[4] = r[18];
                r[18].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x18f594)) // GetStackInt
                    return;
            L18f594:
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                DC_FIELD(CCharacter, ambientAddB, call.ram, r[16].uw[0]) = f[0];
            }
            r[2].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[18];
                if (call.callGuest(8, 0x18a350, 0x18f5bc)) // GetStackInt
                    return;
            L18f5bc:
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                DC_FIELD(CCharacter, ambientAlpha, call.ram, r[16].uw[0]) = f[0];
            }
            r[2].ud[0] = 1;
        }
    L18f5d0:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x18f480, 0x18f4a4, 0x18f4b0, 0x18f4f4, 0x18f520, 0x18f554, 0x18f574, 0x18f594, 0x18f5bc);

    // _SET_NPC_BODY_SIZE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat.
    DC_ROUTINE(0x18f5f0, "_SET_NPC_BODY_SIZE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18f610: goto L18f610;
        case 0x18f61c: goto L18f61c;
        case 0x18f650: goto L18f650;
        case 0x18f670: goto L18f670;
        case 0x18f68c: goto L18f68c;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[5];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18f610)) // GetStackInt
            return;
    L18f610:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18f61c)) // GetChara
            return;
    L18f61c:
        r[3] = r[2];
        if (r[3].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[17];
                r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a3a0, 0x18f650)) // GetStackFloat
                    return;
            L18f650:
                DC_MEMBER(CCharacter, bodyRadius, call.ram, r[3].uw[0] + 0xb0) = f[0];
            }
            r[1].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[17];
                r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a3a0, 0x18f670)) // GetStackFloat
                    return;
            L18f670:
                DC_MEMBER(CCharacter, shopTalkScale, call.ram, r[3].uw[0] + 0xb4) = f[0];
            }
            r[1].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[17];
                if (call.callGuest(8, 0x18a3a0, 0x18f68c)) // GetStackFloat
                    return;
            L18f68c:
                DC_MEMBER(CCharacter, bodySizeC, call.ram, r[3].uw[0] + 0xb8) = f[0];
            }
            r[2].ud[0] = 1;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18f5f0, 0x18f610, 0x18f61c, 0x18f650, 0x18f670, 0x18f68c);

    // _GET_NPC_BODY_SIZE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack.
    DC_ROUTINE(0x18f6b0, "_GET_NPC_BODY_SIZE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18f6d0: goto L18f6d0;
        case 0x18f6dc: goto L18f6dc;
        case 0x18f710: goto L18f710;
        case 0x18f730: goto L18f730;
        case 0x18f74c: goto L18f74c;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[5];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18f6d0)) // GetStackInt
            return;
    L18f6d0:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18f6dc)) // GetChara
            return;
    L18f6dc:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[17];
                r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                f[12] = DC_FIELD(CCharacter, bodyRadius, call.ram, r[2].uw[0]);
                if (call.callGuest(8, 0x18a400, 0x18f710)) // SetStack
                    return;
            }
        L18f710:
            r[1].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[17];
                r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                f[12] = word(call, r[2].uw[0] + 0xb4);
                if (call.callGuest(8, 0x18a400, 0x18f730)) // SetStack
                    return;
            }
        L18f730:
            r[1].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[17];
                f[12] = word(call, r[2].uw[0] + 0xb8);
                if (call.callGuest(8, 0x18a400, 0x18f74c)) // SetStack
                    return;
            }
        L18f74c:
            r[2].ud[0] = 1;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18f6b0, 0x18f6d0, 0x18f6dc, 0x18f710, 0x18f730, 0x18f74c);

    // _NPC_PLIGHT_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CCharacter::ClearPointLight.
    DC_ROUTINE(0x18f770, "_NPC_PLIGHT_INIT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18f780: goto L18f780;
        case 0x18f78c: goto L18f78c;
        case 0x18f7ac: goto L18f7ac;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18f780)) // GetStackInt
            return;
    L18f780:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18f78c)) // GetChara
            return;
    L18f78c:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x137ea0, 0x18f7ac)) // CCharacter::ClearPointLight
                return;
        L18f7ac:
            r[2].ud[0] = 1;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18f770, 0x18f780, 0x18f78c, 0x18f7ac);

    // _SET_NPC_PLIGHT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetPosition, GetStackFloat,
    // CCharacter::SetPointLight.
    DC_ROUTINE(0x18f7c0, "_SET_NPC_PLIGHT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18f7dc: goto L18f7dc;
        case 0x18f7e8: goto L18f7e8;
        case 0x18f810: goto L18f810;
        case 0x18f830: goto L18f830;
        case 0x18f820: goto L18f820;
        case 0x18f878: goto L18f878;
        default: break;
        }
        call.open(0x60, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18f7dc)) // GetStackInt
            return;
    L18f7dc:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18f7e8)) // GetChara
            return;
    L18f7e8:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18b5f0, 0x18f810)) // GetPosition
                return;
        L18f810:
            r[17].ud[0] = sx(r[17].uw[0] + 0x18);
            r[3] = {};
            goto L18f840;
            for (;;)
            {
            L18f820:
                r[4] = r[17];
                r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a3a0, 0x18f830)) // GetStackFloat
                    return;
            L18f830:
                r[2].ud[0] = sx((r[3].uw[0] << 2) + call.sp());
                DC_ELEMENT(SetNpcPlightFrame, args, call.ram, r[2].uw[0] + 0x40) = f[0];
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L18f840:
                r[2].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18f820))
                    return;
            }
            r[2].ud[0] = 0x43000000;
            f[17] = r[2].uw[0];
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            f[12] = DC_MEMBER(SetNpcPlightFrame, args[0], call.ram, call.sp() + 0x40);
            f[13] = DC_MEMBER(SetNpcPlightFrame, args[1], call.ram, call.sp() + 0x44);
            f[14] = DC_MEMBER(SetNpcPlightFrame, args[2], call.ram, call.sp() + 0x48);
            f[15] = DC_MEMBER(SetNpcPlightFrame, args[3], call.ram, call.sp() + 0x4c);
            f[16] = DC_MEMBER(SetNpcPlightFrame, args[4], call.ram, call.sp() + 0x50);
            if (call.callGuest(8, 0x137ee0, 0x18f878)) // CCharacter::SetPointLight
                return;
        }
    L18f878:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x18f7c0, 0x18f7dc, 0x18f7e8, 0x18f810, 0x18f830, 0x18f820, 0x18f878);

    // GetMes(int): a leaf (no calls).
    DC_ROUTINE(0x18f990, "GetMes__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L18f9b0;
        }
        r[2] = {};
        goto L18f9c8;
    L18f9b0:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3d3d0u + r[3].uw[0]);
        r[2].ud[0] = sx(DC_ELEMENT(EdEventInfo, mesWin, call.ram, r[2].uw[0]));
    L18f9c8:
        return;
    }

    // _MES_MAKE(RS_STACKDATA *, int): it calls GetStackInt, GetMes, CCamera::GetCameraMatrix, CCamera::GetPos,
    // MGSetViewMatrix, printf, ClsMes::MakeMesWin.
    DC_ROUTINE(0x18f9d0, "_MES_MAKE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18f9fc: goto L18f9fc;
        case 0x18fa08: goto L18fa08;
        case 0x18fa3c: goto L18fa3c;
        case 0x18fa50: goto L18fa50;
        case 0x18fa60: goto L18fa60;
        case 0x18fa70: goto L18fa70;
        case 0x18fa90: goto L18fa90;
        case 0x18faac: goto L18faac;
        case 0x18fae8: goto L18fae8;
        case 0x18fb0c: goto L18fb0c;
        case 0x18fad8: goto L18fad8;
        case 0x18fb2c: goto L18fb2c;
        default: break;
        }
        call.open(0xb0, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18f9fc)) // GetStackInt
            return;
    L18f9fc:
        r[4] = r[2];
        if (call.callGuest(8, 0x18f990, 0x18fa08)) // GetMes
            return;
    L18fa08:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).camera);
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x60);
                if (call.callGuest(8, 0x1243e0, 0x18fa3c)) // CCamera::GetCameraMatrix
                    return;
            L18fa3c:
                r[1].ud[0] = 0x1d40000;
                r[4].ud[0] = sx(edEventInfo(call.ram).camera);
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x124670, 0x18fa50)) // CCamera::GetPos
                    return;
            L18fa50:
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x12dfa0, 0x18fa60)) // MGSetViewMatrix
                    return;
            }
        L18fa60:
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18fa70)) // GetStackInt
                return;
        L18fa70:
            r[17] = r[2];
            r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[19];
                r[19].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x18fa90)) // GetStackInt
                    return;
            L18fa90:
                DC_FIELD(ClsMes, number, call.ram, r[16].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = {};
                goto L18fac0;
                for (;;)
                {
                L18faac:
                    r[3].ud[0] = sx(0xffffffff);
                    r[2].ud[0] = sx((r[4].uw[0] << 2) + r[16].uw[0]);
                    DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0] + 0x16e0) = r[3].uw[0];
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L18fac0:
                    r[2].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x18faac))
                        return;
                }
                r[20].ud[0] = 4;
                goto L18fb10;
                for (;;)
                {
                L18fad8:
                    r[4] = r[19];
                    r[19].ud[0] = sx(r[4].uw[0] + 0x8);
                    if (call.callGuest(8, 0x18a350, 0x18fae8)) // GetStackInt
                        return;
                L18fae8:
                    word(call, ((r[20].uw[0] << 2) + r[16].uw[0]) + 0x16d0) = r[2].uw[0];
                    r[5].ud[0] = sx(r[20].uw[0] - 0x4);
                    r[3].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29b0f8;
                    r[6] = r[2];
                    if (call.callGuest(8, 0x104698, 0x18fb0c)) // printf
                        return;
                L18fb0c:
                    r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                L18fb10:
                    r[1].ud[0] = sd(r[18].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                        break;
                    if (call.checkpoint(32, 0x18fad8))
                        return;
                }
            }
            r[4] = r[16];
            r[5] = r[17];
            if (call.callGuest(8, 0x150550, 0x18fb2c)) // ClsMes::MakeMesWin
                return;
        L18fb2c:
            r[2].ud[0] = 1;
        }
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x18f9d0, 0x18f9fc, 0x18fa08, 0x18fa3c, 0x18fa50, 0x18fa60, 0x18fa70, 0x18fa90, 0x18faac, 0x18fae8,
               0x18fb0c, 0x18fad8, 0x18fb2c);

    // _MES_CLOSE(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_ROUTINE(0x18fb60, "_MES_CLOSE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18fb70: goto L18fb70;
        case 0x18fb7c: goto L18fb7c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18fb70)) // GetStackInt
            return;
    L18fb70:
        r[4] = r[2];
        if (call.callGuest(8, 0x18f990, 0x18fb7c)) // GetMes
            return;
    L18fb7c:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            f[0] = DC_FIELD(ClsMes, textSpeedNormal, call.ram, r[2].uw[0]);
            DC_FIELD(ClsMes, textSpeed, call.ram, r[2].uw[0]) = f[0];
            r[3].ud[0] = sx(0xffffffff);
            DC_FIELD(ClsMes, mesId, call.ram, r[2].uw[0]) = r[3].uw[0];
            DC_FIELD(ClsMes, fadeIn, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 1;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18fb60, 0x18fb70, 0x18fb7c);

    // _MES_NEXTPAGE(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::GoNextPage.
    DC_ROUTINE(0x18fbc0, "_MES_NEXTPAGE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18fbd0: goto L18fbd0;
        case 0x18fbdc: goto L18fbdc;
        case 0x18fbfc: goto L18fbfc;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18fbd0)) // GetStackInt
            return;
    L18fbd0:
        r[4] = r[2];
        if (call.callGuest(8, 0x18f990, 0x18fbdc)) // GetMes
            return;
    L18fbdc:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x14e170, 0x18fbfc)) // ClsMes::GoNextPage
                return;
        L18fbfc:
            r[2].ud[0] = 1;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18fbc0, 0x18fbd0, 0x18fbdc, 0x18fbfc);

    // _SET_MES_AUTOSET(RS_STACKDATA *, int): it calls GetStackInt, GetMes, CCamera::GetCameraMatrix, CCamera::GetPos,
    // MGSetViewMatrix, ClsMes::AutoSet, GetNPC, ClsMes::AutoSetSub.
    DC_ROUTINE(0x18fc10, "_SET_MES_AUTOSET__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18fc34: goto L18fc34;
        case 0x18fc40: goto L18fc40;
        case 0x18fc74: goto L18fc74;
        case 0x18fc88: goto L18fc88;
        case 0x18fc98: goto L18fc98;
        case 0x18fcc0: goto L18fcc0;
        case 0x18fcb0: goto L18fcb0;
        case 0x18fcec: goto L18fcec;
        case 0x18fd14: goto L18fd14;
        case 0x18fd24: goto L18fd24;
        case 0x18fd50: goto L18fd50;
        case 0x18fd7c: goto L18fd7c;
        case 0x18fd90: goto L18fd90;
        case 0x18fda0: goto L18fda0;
        default: break;
        }
        call.open(0xb0, saves);
        r[18] = r[5];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18fc34)) // GetStackInt
            return;
    L18fc34:
        r[4] = r[2];
        if (call.callGuest(8, 0x18f990, 0x18fc40)) // GetMes
            return;
    L18fc40:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).camera);
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x1243e0, 0x18fc74)) // CCamera::GetCameraMatrix
                    return;
            L18fc74:
                r[1].ud[0] = 0x1d40000;
                r[4].ud[0] = sx(edEventInfo(call.ram).camera);
                r[5].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x124670, 0x18fc88)) // CCamera::GetPos
                    return;
            L18fc88:
                r[4].ud[0] = sx(call.sp() + 0x40);
                r[5].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x12dfa0, 0x18fc98)) // MGSetViewMatrix
                    return;
            }
        L18fc98:
            r[2].ud[0] = 5;
            if (r[18].ud[0] == r[2].ud[0])
            {
                r[18] = {};
                goto L18fcd0;
                for (;;)
                {
                L18fcb0:
                    r[4] = r[17];
                    r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                    if (call.callGuest(8, 0x18a350, 0x18fcc0)) // GetStackInt
                        return;
                L18fcc0:
                    r[3].ud[0] = sx((r[18].uw[0] << 2) + call.sp());
                    word(call, r[3].uw[0] + 0x90) = r[2].uw[0];
                    r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                L18fcd0:
                    r[2].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x18fcb0))
                        return;
                }
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x14d030, 0x18fcec)) // ClsMes::AutoSet
                    return;
            L18fcec:
                r[2].ud[0] = 1;
                goto L18fdb0;
            }
            r[2].ud[0] = 3;
            if (r[18].ud[0] == r[2].ud[0])
            {
                r[4] = r[17];
                r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x18fd14)) // GetStackInt
                    return;
            L18fd14:
                r[18] = r[2];
                r[4] = r[17];
                if (call.callGuest(8, 0x18a350, 0x18fd24)) // GetStackInt
                    return;
            L18fd24:
                r[6] = r[2];
                r[2].ud[0] = sx(0xffffffff);
                if (r[18].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1d40000;
                    r[5].ud[0] = sx(edEventInfo(call.ram).player);
                }
                else
                {
                    r[4] = r[18];
                    if (call.callGuest(8, 0x18b1c0, 0x18fd50)) // GetNPC
                        return;
                L18fd50:
                    r[5] = r[2];
                }
                r[2].ud[0] = sx(0xffffffff);
                if (r[6].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1d40000;
                    r[2].ud[0] = sx(edEventInfo(call.ram).player);
                }
                else
                {
                    r[4] = r[6];
                    if (call.callGuest(8, 0x18b1c0, 0x18fd7c)) // GetNPC
                        return;
                }
            L18fd7c:
                r[4] = r[16];
                r[6] = r[2];
                r[7].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x14cfe0, 0x18fd90)) // ClsMes::AutoSetSub
                    return;
            L18fd90:
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x14d030, 0x18fda0)) // ClsMes::AutoSet
                    return;
            L18fda0:
                r[2].ud[0] = 1;
                goto L18fdb0;
            }
            r[2] = {};
        }
    L18fdb0:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x18fc10, 0x18fc34, 0x18fc40, 0x18fc74, 0x18fc88, 0x18fc98, 0x18fcc0, 0x18fcb0, 0x18fcec, 0x18fd14,
               0x18fd24, 0x18fd50, 0x18fd7c, 0x18fd90, 0x18fda0);

    // _SET_MES_SHIPPO(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_ROUTINE(0x18fdd0, "_SET_MES_SHIPPO__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18fdf4: goto L18fdf4;
        case 0x18fe00: goto L18fe00;
        case 0x18fe28: goto L18fe28;
        case 0x18fe48: goto L18fe48;
        case 0x18fe64: goto L18fe64;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18fdf4)) // GetStackInt
            return;
    L18fdf4:
        r[4] = r[2];
        if (call.callGuest(8, 0x18f990, 0x18fe00)) // GetMes
            return;
    L18fe00:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18fe28)) // GetStackInt
                return;
        L18fe28:
            DC_FIELD(ClsMes, tailOn, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[1].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[18];
                r[18].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x18fe48)) // GetStackInt
                    return;
            L18fe48:
                DC_FIELD(ClsMes, tailLength, call.ram, r[16].uw[0]) = r[2].uw[0];
            }
            r[1].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[18];
                if (call.callGuest(8, 0x18a350, 0x18fe64)) // GetStackInt
                    return;
            L18fe64:
                DC_FIELD(ClsMes, tailHalfWidth, call.ram, r[16].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = 1;
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18fdd0, 0x18fdf4, 0x18fe00, 0x18fe28, 0x18fe48, 0x18fe64);

    // _SET_MES_POS(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_ROUTINE(0x18fe90, "_SET_MES_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18feac: goto L18feac;
        case 0x18feb8: goto L18feb8;
        case 0x18fedc: goto L18fedc;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18feac)) // GetStackInt
            return;
    L18feac:
        r[4] = r[2];
        if (call.callGuest(8, 0x18f990, 0x18feb8)) // GetMes
            return;
    L18feb8:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x18fedc)) // GetStackInt
                return;
        L18fedc:
            DC_FIELD(ClsMes, anchorMode, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18fe90, 0x18feac, 0x18feb8, 0x18fedc);

    // _SET_MES_DRAWSPEED(RS_STACKDATA *, int): it calls GetStackInt, GetMes, GetStackFloat.
    DC_ROUTINE(0x18ff00, "_SET_MES_DRAWSPEED__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18ff18: goto L18ff18;
        case 0x18ff24: goto L18ff24;
        case 0x18ff48: goto L18ff48;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18ff18)) // GetStackInt
            return;
    L18ff18:
        r[4] = r[2];
        if (call.callGuest(8, 0x18f990, 0x18ff24)) // GetMes
            return;
    L18ff24:
        r[3] = r[2];
        if (r[3].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            if (call.callGuest(8, 0x18a3a0, 0x18ff48)) // GetStackFloat
                return;
        L18ff48:
            word(call, r[3].uw[0] + 0xa4) = f[0];
            r[2].ud[0] = 1;
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18ff00, 0x18ff18, 0x18ff24, 0x18ff48);

    // _SET_MES_CURSOR(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_ROUTINE(0x18ff70, "_SET_MES_CURSOR__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18ff8c: goto L18ff8c;
        case 0x18ff98: goto L18ff98;
        case 0x18ffbc: goto L18ffbc;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18ff8c)) // GetStackInt
            return;
    L18ff8c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18f990, 0x18ff98)) // GetMes
            return;
    L18ff98:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x18ffbc)) // GetStackInt
                return;
        L18ffbc:
            DC_FIELD(ClsMes, cursorLine, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18ff70, 0x18ff8c, 0x18ff98, 0x18ffbc);

    // _SET_MES_OKURI(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_ROUTINE(0x18ffe0, "_SET_MES_OKURI__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18fffc: goto L18fffc;
        case 0x190008: goto L190008;
        case 0x19002c: goto L19002c;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18fffc)) // GetStackInt
            return;
    L18fffc:
        r[4] = r[2];
        if (call.callGuest(8, 0x18f990, 0x190008)) // GetMes
            return;
    L190008:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x19002c)) // GetStackInt
                return;
        L19002c:
            DC_FIELD(ClsMes, endCursor, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18ffe0, 0x18fffc, 0x190008, 0x19002c);

    // _SET_MES_WIN_FLAG(RS_STACKDATA *, int): it calls GetStackInt, GetMes.
    DC_ROUTINE(0x190050, "_SET_MES_WIN_FLAG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19006c: goto L19006c;
        case 0x190078: goto L190078;
        case 0x19009c: goto L19009c;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19006c)) // GetStackInt
            return;
    L19006c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18f990, 0x190078)) // GetMes
            return;
    L190078:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x19009c)) // GetStackInt
                return;
        L19009c:
            DC_FIELD(ClsMes, fitToText, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x190050, 0x19006c, 0x190078, 0x19009c);

    // _ASQ_MOVE(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, CActionSeq::MoveSeq.
    DC_ROUTINE(0x194250, "_ASQ_MOVE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x194274: goto L194274;
        case 0x194280: goto L194280;
        case 0x1942b4: goto L1942b4;
        case 0x1942c8: goto L1942c8;
        case 0x1942dc: goto L1942dc;
        case 0x1942f4: goto L1942f4;
        case 0x194304: goto L194304;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x194274)) // GetStackInt
            return;
    L194274:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x194280)) // GetActSeq
            return;
    L194280:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 5;
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x18b5f0, 0x1942b4)) // GetPosition
                    return;
            L1942b4:
                r[18].ud[0] = sx(r[18].uw[0] + 0x18);
                r[4] = r[18];
                r[18].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x1942c8)) // GetStackInt
                    return;
            L1942c8:
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x40);
                r[6] = r[2];
                if (call.callGuest(8, 0x154e50, 0x1942dc)) // CActionSeq::MoveSeq
                    return;
            }
        L1942dc:
            r[2].ud[0] = 2;
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[4] = r[18];
                if (call.callGuest(8, 0x18a350, 0x1942f4)) // GetStackInt
                    return;
            L1942f4:
                r[4] = r[16];
                r[5] = r[2];
                if (call.callGuest(8, 0x154f90, 0x194304)) // CActionSeq::MoveSeq
                    return;
            }
        L194304:
            r[2].ud[0] = 1;
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x194250, 0x194274, 0x194280, 0x1942b4, 0x1942c8, 0x1942dc, 0x1942f4, 0x194304);

    // _ASQ_MOVE_STEP(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, GetStackFloat,
    // CActionSeq::MoveSeq.
    DC_ROUTINE(0x194330, "_ASQ_MOVE_STEP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19434c: goto L19434c;
        case 0x194358: goto L194358;
        case 0x194380: goto L194380;
        case 0x194390: goto L194390;
        case 0x1943a4: goto L1943a4;
        default: break;
        }
        call.open(0x40, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19434c)) // GetStackInt
            return;
    L19434c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x194358)) // GetActSeq
            return;
    L194358:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18b5f0, 0x194380)) // GetPosition
                return;
        L194380:
            r[17].ud[0] = sx(r[17].uw[0] + 0x18);
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3a0, 0x194390)) // GetStackFloat
                return;
        L194390:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            f[12] = f[0];
            if (call.callGuest(8, 0x154ee0, 0x1943a4)) // CActionSeq::MoveSeq
                return;
        L1943a4:
            r[2].ud[0] = 1;
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x194330, 0x19434c, 0x194358, 0x194380, 0x194390, 0x1943a4);

    // _ASQ_ROT_REF(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, GetStackFloat,
    // CActionSeq::RotRefSeq.
    DC_ROUTINE(0x1943c0, "_ASQ_ROT_REF__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1943dc: goto L1943dc;
        case 0x1943e8: goto L1943e8;
        case 0x194410: goto L194410;
        case 0x194420: goto L194420;
        case 0x194434: goto L194434;
        default: break;
        }
        call.open(0x40, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1943dc)) // GetStackInt
            return;
    L1943dc:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x1943e8)) // GetActSeq
            return;
    L1943e8:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18b5f0, 0x194410)) // GetPosition
                return;
        L194410:
            r[17].ud[0] = sx(r[17].uw[0] + 0x18);
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3a0, 0x194420)) // GetStackFloat
                return;
        L194420:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            f[12] = f[0];
            if (call.callGuest(8, 0x155040, 0x194434)) // CActionSeq::RotRefSeq
                return;
        L194434:
            r[2].ud[0] = 1;
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1943c0, 0x1943dc, 0x1943e8, 0x194410, 0x194420, 0x194434);

    // _ASQ_ROT_ANGLE(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetStackFloat, GetWorldRot,
    // CActionSeq::RotAngleSeq.
    DC_ROUTINE(0x194450, "_ASQ_ROT_ANGLE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x194470: goto L194470;
        case 0x19447c: goto L19447c;
        case 0x1944b0: goto L1944b0;
        case 0x1944c8: goto L1944c8;
        case 0x1944d4: goto L1944d4;
        case 0x1944e8: goto L1944e8;
        default: break;
        }
        call.open(0x50, saves);
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x194470)) // GetStackInt
            return;
    L194470:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x19447c)) // GetActSeq
            return;
    L19447c:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x4c) = 0;
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x48) = 0;
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40) = 0;
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x1944b0)) // GetStackFloat
                return;
        L1944b0:
            r[17].ud[0] = sx(call.sp() + 0x44);
            DC_MEMBER(FVector, y, call.ram, r[17].uw[0]) = f[0];
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[5] = r[4];
            if (call.callGuest(8, 0x18b4d0, 0x1944c8)) // GetWorldRot
                return;
        L1944c8:
            r[4] = r[18];
            if (call.callGuest(8, 0x18a3a0, 0x1944d4)) // GetStackFloat
                return;
        L1944d4:
            r[4] = r[16];
            f[12] = DC_MEMBER(FVector, y, call.ram, r[17].uw[0]);
            f[13] = f[0];
            if (call.callGuest(8, 0x1550b0, 0x1944e8)) // CActionSeq::RotAngleSeq
                return;
        L1944e8:
            r[2].ud[0] = 1;
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x194450, 0x194470, 0x19447c, 0x1944b0, 0x1944c8, 0x1944d4, 0x1944e8);

    // _ASQ_CLEAR_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::ClearRotSeq.
    DC_ROUTINE(0x194510, "_ASQ_CLEAR_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x194520: goto L194520;
        case 0x19452c: goto L19452c;
        case 0x19454c: goto L19454c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x194520)) // GetStackInt
            return;
    L194520:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x19452c)) // GetActSeq
            return;
    L19452c:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x155160, 0x19454c)) // CActionSeq::ClearRotSeq
                return;
        L19454c:
            r[2].ud[0] = 1;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x194510, 0x194520, 0x19452c, 0x19454c);

    // _ASQ_WAIT_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::WaitRotSeq.
    DC_ROUTINE(0x194560, "_ASQ_WAIT_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x194570: goto L194570;
        case 0x19457c: goto L19457c;
        case 0x19459c: goto L19459c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x194570)) // GetStackInt
            return;
    L194570:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x19457c)) // GetActSeq
            return;
    L19457c:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x1551a0, 0x19459c)) // CActionSeq::WaitRotSeq
                return;
        L19459c:
            r[2].ud[0] = 1;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x194560, 0x194570, 0x19457c, 0x19459c);

    // _ASQ_ROT_MOVE(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetStackFloat, CActionSeq::RotMoveSeq.
    DC_ROUTINE(0x1945b0, "_ASQ_ROT_MOVE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1945c8: goto L1945c8;
        case 0x1945d4: goto L1945d4;
        case 0x1945f8: goto L1945f8;
        case 0x194608: goto L194608;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1945c8)) // GetStackInt
            return;
    L1945c8:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x1945d4)) // GetActSeq
            return;
    L1945d4:
        r[3] = r[2];
        if (r[3].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            if (call.callGuest(8, 0x18a3a0, 0x1945f8)) // GetStackFloat
                return;
        L1945f8:
            r[4] = r[3];
            f[12] = f[0];
            if (call.callGuest(8, 0x155110, 0x194608)) // CActionSeq::RotMoveSeq
                return;
        L194608:
            r[2].ud[0] = 1;
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1945b0, 0x1945c8, 0x1945d4, 0x1945f8, 0x194608);

    // _ASQ_SET_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetRotation, GetStackFloat, GetWorldRot,
    // CActionSeq::SetRot.
    DC_ROUTINE(0x194620, "_ASQ_SET_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x194644: goto L194644;
        case 0x194650: goto L194650;
        case 0x194684: goto L194684;
        case 0x1946a8: goto L1946a8;
        case 0x1946bc: goto L1946bc;
        case 0x1946cc: goto L1946cc;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x194644)) // GetStackInt
            return;
    L194644:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x194650)) // GetActSeq
            return;
    L194650:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 4;
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[4] = r[18];
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x18b6d0, 0x194684)) // GetRotation
                    return;
            L194684:
                r[18].ud[0] = sx(r[18].uw[0] + 0x18);
            }
            r[2].ud[0] = 2;
            if (r[17].ud[0] == r[2].ud[0])
            {
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x48) = 0;
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40) = 0;
                r[4] = r[18];
                if (call.callGuest(8, 0x18a3a0, 0x1946a8)) // GetStackFloat
                    return;
            L1946a8:
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x44) = f[0];
                r[4].ud[0] = sx(call.sp() + 0x40);
                r[5] = r[4];
                if (call.callGuest(8, 0x18b4d0, 0x1946bc)) // GetWorldRot
                    return;
            }
        L1946bc:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x1551e0, 0x1946cc)) // CActionSeq::SetRot
                return;
        L1946cc:
            r[2].ud[0] = 1;
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x194620, 0x194644, 0x194650, 0x194684, 0x1946a8, 0x1946bc, 0x1946cc);

    // _ASQ_DELAY_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::SetDelayRot.
    DC_ROUTINE(0x1946f0, "_ASQ_DELAY_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19470c: goto L19470c;
        case 0x194718: goto L194718;
        case 0x19473c: goto L19473c;
        case 0x19474c: goto L19474c;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19470c)) // GetStackInt
            return;
    L19470c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x194718)) // GetActSeq
            return;
    L194718:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x19473c)) // GetStackInt
                return;
        L19473c:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x155240, 0x19474c)) // CActionSeq::SetDelayRot
                return;
        L19474c:
            r[2].ud[0] = 1;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1946f0, 0x19470c, 0x194718, 0x19473c, 0x19474c);

    // _ASQ_MOTION_TRG(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::MotionTrg.
    DC_ROUTINE(0x194770, "_ASQ_MOTION_TRG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x194794: goto L194794;
        case 0x1947a0: goto L1947a0;
        case 0x1947d4: goto L1947d4;
        case 0x1947e4: goto L1947e4;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x194794)) // GetStackInt
            return;
    L194794:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x1947a0)) // GetActSeq
            return;
    L1947a0:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2] = {};
            r[3].ud[0] = 2;
            if (r[17].ud[0] == r[3].ud[0])
            {
                r[4] = r[18];
                if (call.callGuest(8, 0x18a350, 0x1947d4)) // GetStackInt
                    return;
            }
        L1947d4:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x155280, 0x1947e4)) // CActionSeq::MotionTrg
                return;
        L1947e4:
            r[2].ud[0] = 1;
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x194770, 0x194794, 0x1947a0, 0x1947d4, 0x1947e4);

    // asq_motion_play(int, RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetStackFloat, fptosi,
    // CActionSeq::MotionSeq.
    DC_ROUTINE(0x194810, "asq_motion_play__FiP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x19484c: goto L19484c;
        case 0x194858: goto L194858;
        case 0x194880: goto L194880;
        case 0x1948a8: goto L1948a8;
        case 0x1948c8: goto L1948c8;
        case 0x1948d4: goto L1948d4;
        case 0x1948f4: goto L1948f4;
        default: break;
        }
        call.open(0x70, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19484c)) // GetStackInt
            return;
    L19484c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x194858)) // GetActSeq
            return;
    L194858:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x194880)) // GetStackInt
                return;
        L194880:
            r[17] = r[2];
            r[2].ud[0] = 0xffffffffbf800000ull;
            f[20] = r[2].uw[0];
            r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[19];
                r[19].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a3a0, 0x1948a8)) // GetStackFloat
                    return;
            L1948a8:
                f[20] = f[0];
            }
            r[2] = {};
            r[3].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[4] = r[19];
                if (call.callGuest(8, 0x18a3a0, 0x1948c8)) // GetStackFloat
                    return;
            L1948c8:
                f[12] = f[0];
                if (call.callGuest(8, 0x1110b0, 0x1948d4)) // fptosi
                    return;
            }
        L1948d4:
            r[2].ud[0] = r[2].ud[0] & 0x4;
            r[4] = r[16];
            r[5] = r[17];
            r[6] = r[20];
            f[12] = f[20];
            r[7] = r[2];
            if (call.callGuest(8, 0x155300, 0x1948f4)) // CActionSeq::MotionSeq
                return;
        L1948f4:
            r[2].ud[0] = 1;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x70, saves);
    }
    DC_RESUMES(0x194810, 0x19484c, 0x194858, 0x194880, 0x1948a8, 0x1948c8, 0x1948d4, 0x1948f4);

    // _ASQ_MOTION_PLAY(RS_STACKDATA *, int): it calls asq_motion_play.
    DC_ROUTINE(0x194920, "_ASQ_MOTION_PLAY__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x194940: goto L194940;
        default: break;
        }
        call.open(0x10, saves);
        r[2] = r[4];
        r[6] = r[5];
        r[4].ud[0] = 5;
        r[5] = r[2];
        if (call.callGuest(8, 0x194810, 0x194940)) // asq_motion_play
            return;
    L194940:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x194920, 0x194940);

    // _ASQ_MOTION_STOP(RS_STACKDATA *, int): it calls asq_motion_play.
    DC_ROUTINE(0x194950, "_ASQ_MOTION_STOP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x194970: goto L194970;
        default: break;
        }
        call.open(0x10, saves);
        r[2] = r[4];
        r[6] = r[5];
        r[4].ud[0] = 6;
        r[5] = r[2];
        if (call.callGuest(8, 0x194810, 0x194970)) // asq_motion_play
            return;
    L194970:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x194950, 0x194970);

    // _ASQ_MOTION_NEXT(RS_STACKDATA *, int): it calls asq_motion_play.
    DC_ROUTINE(0x194980, "_ASQ_MOTION_NEXT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1949a0: goto L1949a0;
        default: break;
        }
        call.open(0x10, saves);
        r[2] = r[4];
        r[6] = r[5];
        r[4].ud[0] = 7;
        r[5] = r[2];
        if (call.callGuest(8, 0x194810, 0x1949a0)) // asq_motion_play
            return;
    L1949a0:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x194980, 0x1949a0);

    // _ASQ_ANIME_TRG(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::AnimeTrg.
    DC_ROUTINE(0x1949b0, "_ASQ_ANIME_TRG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1949d4: goto L1949d4;
        case 0x1949e0: goto L1949e0;
        case 0x194a14: goto L194a14;
        case 0x194a24: goto L194a24;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1949d4)) // GetStackInt
            return;
    L1949d4:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x1949e0)) // GetActSeq
            return;
    L1949e0:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2] = {};
            r[3].ud[0] = 2;
            if (r[17].ud[0] == r[3].ud[0])
            {
                r[4] = r[18];
                if (call.callGuest(8, 0x18a350, 0x194a14)) // GetStackInt
                    return;
            }
        L194a14:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x1552c0, 0x194a24)) // CActionSeq::AnimeTrg
                return;
        L194a24:
            r[2].ud[0] = 1;
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1949b0, 0x1949d4, 0x1949e0, 0x194a14, 0x194a24);

    // _ASQ_ANIME(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::AnimeSeq.
    DC_ROUTINE(0x194a50, "_ASQ_ANIME__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x194a84: goto L194a84;
        case 0x194a90: goto L194a90;
        case 0x194ac4: goto L194ac4;
        case 0x194ae4: goto L194ae4;
        case 0x194b04: goto L194b04;
        case 0x194b20: goto L194b20;
        case 0x194b40: goto L194b40;
        default: break;
        }
        call.open(0x80, saves);
        r[21] = r[5];
        r[22].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x194a84)) // GetStackInt
            return;
    L194a84:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x194a90)) // GetActSeq
            return;
    L194a90:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[17].ud[0] = 1;
            r[18] = {};
            r[19] = {};
            r[4] = r[22];
            r[22].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x194ac4)) // GetStackInt
                return;
        L194ac4:
            r[20] = r[2];
            r[2].ud[0] = sd(r[21].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[22];
                r[22].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x194ae4)) // GetStackInt
                    return;
            L194ae4:
                r[17] = r[2];
            }
            r[2].ud[0] = sd(r[21].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[22];
                r[22].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x194b04)) // GetStackInt
                    return;
            L194b04:
                r[18] = r[2];
            }
            r[2].ud[0] = sd(r[21].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[22];
                if (call.callGuest(8, 0x18a350, 0x194b20)) // GetStackInt
                    return;
            L194b20:
                r[19] = r[2];
            }
            r[4] = r[16];
            r[5] = r[20];
            r[6] = r[17];
            r[7] = r[18];
            r[8] = r[19];
            if (call.callGuest(8, 0x155380, 0x194b40)) // CActionSeq::AnimeSeq
                return;
        L194b40:
            r[2].ud[0] = 1;
        }
        call.close(0x80, saves);
    }
    DC_RESUMES(0x194a50, 0x194a84, 0x194a90, 0x194ac4, 0x194ae4, 0x194b04, 0x194b20, 0x194b40);

    // _ASQ_CHECK(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::CheckEnd, SetStack.
    DC_ROUTINE(0x194b70, "_ASQ_CHECK__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x194b88: goto L194b88;
        case 0x194b94: goto L194b94;
        case 0x194bb4: goto L194bb4;
        case 0x194bcc: goto L194bcc;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x194b88)) // GetStackInt
            return;
    L194b88:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x194b94)) // GetActSeq
            return;
    L194b94:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x155400, 0x194bb4)) // CActionSeq::CheckEnd
                return;
        L194bb4:
            r[4] = r[16];
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[2].ud[0] = r[2].ud[0] ^ 0x1;
            r[5].ud[0] = r[2].ud[0] & 0xff;
            if (call.callGuest(8, 0x18a3e0, 0x194bcc)) // SetStack
                return;
        L194bcc:
            r[2].ud[0] = 1;
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x194b70, 0x194b88, 0x194b94, 0x194bb4, 0x194bcc);

    // _OBJ_ANIME_INIT(RS_STACKDATA *, int): it calls GetStackInt, ClearObjAnime.
    DC_ROUTINE(0x194bf0, "_OBJ_ANIME_INIT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x194c28: goto L194c28;
        case 0x194c34: goto L194c34;
        case 0x194c18: goto L194c18;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = {};
        goto L194c38;
        for (;;)
        {
        L194c18:
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x194c28)) // GetStackInt
                return;
        L194c28:
            r[4] = r[2];
            if (call.callGuest(8, 0x18a230, 0x194c34)) // ClearObjAnime
                return;
        L194c34:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L194c38:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x194c18))
                return;
        }
        r[2].ud[0] = 1;
        call.close(0x40, saves);
    }
    DC_RESUMES(0x194bf0, 0x194c28, 0x194c34, 0x194c18);

    // _OBJ_ANIME(RS_STACKDATA *, int): it calls GetStackInt, sceVu0CopyVector, GetStackFloat, init_obj_anime.
    DC_ROUTINE(0x194c70, "_OBJ_ANIME__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x194ca0: goto L194ca0;
        case 0x194cb4: goto L194cb4;
        case 0x194cc8: goto L194cc8;
        case 0x194cdc: goto L194cdc;
        case 0x194d00: goto L194d00;
        case 0x194d10: goto L194d10;
        case 0x194d20: goto L194d20;
        case 0x194d34: goto L194d34;
        case 0x194d4c: goto L194d4c;
        case 0x194db4: goto L194db4;
        case 0x194dc8: goto L194dc8;
        case 0x194de0: goto L194de0;
        case 0x194e48: goto L194e48;
        case 0x194e5c: goto L194e5c;
        case 0x194e70: goto L194e70;
        case 0x194ee0: goto L194ee0;
        default: break;
        }
        call.open(0xa0, saves);
        r[20] = r[5];
        r[21].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x194ca0)) // GetStackInt
            return;
    L194ca0:
        r[16] = r[2];
        r[4] = r[21];
        r[21].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x194cb4)) // GetStackInt
            return;
    L194cb4:
        r[17] = r[2];
        r[4] = r[21];
        r[21].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x194cc8)) // GetStackInt
            return;
    L194cc8:
        r[18] = r[2];
        r[4] = r[21];
        r[21].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x194cdc)) // GetStackInt
            return;
    L194cdc:
        r[19] = r[2];
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x269c30;
        r[5].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121830, 0x194d00)) // sceVu0CopyVector
            return;
    L194d00:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x121830, 0x194d10)) // sceVu0CopyVector
            return;
    L194d10:
        r[4] = r[21];
        r[21].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x194d20)) // GetStackFloat
            return;
    L194d20:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70) = f[0];
        r[4] = r[21];
        r[21].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x194d34)) // GetStackFloat
            return;
    L194d34:
        r[3].ud[0] = sx(call.sp() + 0x74);
        DC_MEMBER(FVector, y, call.ram, r[3].uw[0]) = f[0];
        r[4] = r[21];
        r[21].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x194d4c)) // GetStackFloat
            return;
    L194d4c:
        r[4].ud[0] = sx(call.sp() + 0x78);
        DC_MEMBER(FVector, z, call.ram, r[4].uw[0]) = f[0];
        if (r[18].ud[0] == 0)
        {
            r[2].ud[0] = 0x43340000;
            f[2] = r[2].uw[0];
            f[1] = gpWord(call, -0x7ed8);
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70) = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[2], DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70)), f[1]);
            DC_MEMBER(FVector, y, call.ram, r[3].uw[0]) = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[2], DC_MEMBER(FVector, y, call.ram, r[3].uw[0])), f[1]);
            f[0] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[2], DC_MEMBER(FVector, z, call.ram, r[4].uw[0])), f[1]);
            DC_MEMBER(FVector, z, call.ram, r[4].uw[0]) = f[0];
        }
        r[2].ud[0] = sd(r[20].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[4] = r[21];
            r[21].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x194db4)) // GetStackFloat
                return;
        L194db4:
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80) = f[0];
            r[4] = r[21];
            r[21].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x194dc8)) // GetStackFloat
                return;
        L194dc8:
            r[3].ud[0] = sx(call.sp() + 0x84);
            DC_MEMBER(FVector, y, call.ram, r[3].uw[0]) = f[0];
            r[4] = r[21];
            r[21].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x194de0)) // GetStackFloat
                return;
        L194de0:
            r[4].ud[0] = sx(call.sp() + 0x88);
            DC_MEMBER(FVector, z, call.ram, r[4].uw[0]) = f[0];
            if (r[18].ud[0] == 0)
            {
                r[2].ud[0] = 0x43340000;
                f[2] = r[2].uw[0];
                f[1] = gpWord(call, -0x7ed8);
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80) = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[2], DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80)), f[1]);
                DC_MEMBER(FVector, y, call.ram, r[3].uw[0]) = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[2], DC_MEMBER(FVector, y, call.ram, r[3].uw[0])), f[1]);
                f[0] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[2], DC_MEMBER(FVector, z, call.ram, r[4].uw[0])), f[1]);
                DC_MEMBER(FVector, z, call.ram, r[4].uw[0]) = f[0];
            }
        }
        r[2].ud[0] = sd(r[20].ud[0]) < 13 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[4] = r[21];
            r[21].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x194e48)) // GetStackFloat
                return;
        L194e48:
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90) = f[0];
            r[4] = r[21];
            r[21].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x194e5c)) // GetStackFloat
                return;
        L194e5c:
            r[3].ud[0] = sx(call.sp() + 0x94);
            DC_MEMBER(FVector, y, call.ram, r[3].uw[0]) = f[0];
            r[4] = r[21];
            if (call.callGuest(8, 0x18a3a0, 0x194e70)) // GetStackFloat
                return;
        L194e70:
            r[4].ud[0] = sx(call.sp() + 0x98);
            DC_MEMBER(FVector, z, call.ram, r[4].uw[0]) = f[0];
            if (r[18].ud[0] == 0)
            {
                r[2].ud[0] = 0x43340000;
                f[2] = r[2].uw[0];
                f[1] = gpWord(call, -0x7ed8);
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90) = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[2], DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90)), f[1]);
                DC_MEMBER(FVector, y, call.ram, r[3].uw[0]) = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[2], DC_MEMBER(FVector, y, call.ram, r[3].uw[0])), f[1]);
                f[0] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, f[2], DC_MEMBER(FVector, z, call.ram, r[4].uw[0])), f[1]);
                DC_MEMBER(FVector, z, call.ram, r[4].uw[0]) = f[0];
            }
        }
        r[4] = r[16];
        r[5] = r[17];
        r[6] = r[18];
        r[7] = r[19];
        r[8].ud[0] = sx(call.sp() + 0x70);
        r[9].ud[0] = sx(call.sp() + 0x80);
        r[10].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x18add0, 0x194ee0)) // init_obj_anime
            return;
    L194ee0:
        r[2].ud[0] = 1;
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x194c70, 0x194ca0, 0x194cb4, 0x194cc8, 0x194cdc, 0x194d00, 0x194d10, 0x194d20, 0x194d34, 0x194d4c,
               0x194db4, 0x194dc8, 0x194de0, 0x194e48, 0x194e5c, 0x194e70, 0x194ee0);

    // _SITEM_GET(RS_STACKDATA *, int): it calls GetStackInt, GetAddAttachItem, EdGetItem.
    DC_ROUTINE(0x1950f0, "_SITEM_GET__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19510c: goto L19510c;
        case 0x19511c: goto L19511c;
        case 0x19513c: goto L19513c;
        default: break;
        }
        call.open(0x30, saves);
        r[16].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x18a350, 0x19510c)) // GetStackInt
            return;
    L19510c:
        r[17] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x2255d0, 0x19511c)) // GetAddAttachItem
            return;
    L19511c:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = 3;
        }
        r[4] = r[17];
        r[5].ud[0] = 1;
        r[6] = r[16];
        if (call.callGuest(8, 0x1730a0, 0x19513c)) // EdGetItem
            return;
    L19513c:
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1950f0, 0x19510c, 0x19511c, 0x19513c);

    // _SSET_MAP_FLAG(RS_STACKDATA *, int): it calls GetStackInt, EdSetMapFlag.
    DC_ROUTINE(0x195160, "_SSET_MAP_FLAG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19517c: goto L19517c;
        case 0x19518c: goto L19518c;
        case 0x1951a4: goto L1951a4;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19517c)) // GetStackInt
            return;
    L19517c:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x19518c)) // GetStackInt
            return;
    L19518c:
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        r[5].ud[0] = r[2].ud[0] & 0xff;
        r[4] = r[16];
        if (call.callGuest(8, 0x178090, 0x1951a4)) // EdSetMapFlag
            return;
    L1951a4:
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x195160, 0x19517c, 0x19518c, 0x1951a4);

    // _SGET_MAP_FLAG(RS_STACKDATA *, int): it calls GetStackInt, EdGetMapFlag, SetStack.
    DC_ROUTINE(0x1951c0, "_SGET_MAP_FLAG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1951d8: goto L1951d8;
        case 0x1951e4: goto L1951e4;
        case 0x1951fc: goto L1951fc;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1951d8)) // GetStackInt
            return;
    L1951d8:
        r[4] = r[2];
        if (call.callGuest(8, 0x178050, 0x1951e4)) // EdGetMapFlag
            return;
    L1951e4:
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        r[5].ud[0] = r[2].ud[0] & 0xff;
        r[4] = r[16];
        if (call.callGuest(8, 0x18a3e0, 0x1951fc)) // SetStack
            return;
    L1951fc:
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1951c0, 0x1951d8, 0x1951e4, 0x1951fc);

    // _SET_WORK_FLAG(RS_STACKDATA *, int): it calls GetStackInt, SetWorkFlag.
    DC_ROUTINE(0x195220, "_SET_WORK_FLAG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19523c: goto L19523c;
        case 0x19524c: goto L19524c;
        case 0x19525c: goto L19525c;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19523c)) // GetStackInt
            return;
    L19523c:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x19524c)) // GetStackInt
            return;
    L19524c:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a2d0, 0x19525c)) // SetWorkFlag
            return;
    L19525c:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x195220, 0x19523c, 0x19524c, 0x19525c);

    // _GET_WORK_FLAG(RS_STACKDATA *, int): it calls GetStackInt, GetWorkFlag, SetStack.
    DC_ROUTINE(0x195280, "_GET_WORK_FLAG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195298: goto L195298;
        case 0x1952a4: goto L1952a4;
        case 0x1952b4: goto L1952b4;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x195298)) // GetStackInt
            return;
    L195298:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a310, 0x1952a4)) // GetWorkFlag
            return;
    L1952a4:
        r[5] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x18a3e0, 0x1952b4)) // SetStack
            return;
    L1952b4:
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195280, 0x195298, 0x1952a4, 0x1952b4);

    // _SITEM_CHECK(RS_STACKDATA *, int): it calls GetStackInt, EdCheckItem, SetStack.
    DC_ROUTINE(0x1952d0, "_SITEM_CHECK__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1952e8: goto L1952e8;
        case 0x1952f4: goto L1952f4;
        case 0x195304: goto L195304;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1952e8)) // GetStackInt
            return;
    L1952e8:
        r[4] = r[2];
        if (call.callGuest(8, 0x173270, 0x1952f4)) // EdCheckItem
            return;
    L1952f4:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x195304)) // SetStack
            return;
    L195304:
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1952d0, 0x1952e8, 0x1952f4, 0x195304);

    // _SITEM_CHECK_ALL(RS_STACKDATA *, int): it calls GetStackInt, PlayerAllItemCheck, SetStack.
    DC_ROUTINE(0x195320, "_SITEM_CHECK_ALL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195338: goto L195338;
        case 0x195344: goto L195344;
        case 0x195354: goto L195354;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x195338)) // GetStackInt
            return;
    L195338:
        r[4] = r[2];
        if (call.callGuest(8, 0x225530, 0x195344)) // PlayerAllItemCheck
            return;
    L195344:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x195354)) // SetStack
            return;
    L195354:
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195320, 0x195338, 0x195344, 0x195354);

    // _SADD_MAXITEM(RS_STACKDATA *, int): it calls GetStackInt, EdAddMaxItem.
    DC_ROUTINE(0x195740, "_SADD_MAXITEM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x195750: goto L195750;
        case 0x19575c: goto L19575c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x195750)) // GetStackInt
            return;
    L195750:
        r[4] = r[2];
        if (call.callGuest(8, 0x173180, 0x19575c)) // EdAddMaxItem
            return;
    L19575c:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x195740, 0x195750, 0x19575c);

    // _SEQUIP_DEFAULT_WEAPON(RS_STACKDATA *, int): it calls GetStackInt, EquipDefaultWeapon.
    DC_ROUTINE(0x195b60, "_SEQUIP_DEFAULT_WEAPON__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x195b70: goto L195b70;
        case 0x195b7c: goto L195b7c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x195b70)) // GetStackInt
            return;
    L195b70:
        r[4] = r[2];
        if (call.callGuest(8, 0x20bfb0, 0x195b7c)) // EquipDefaultWeapon
            return;
    L195b7c:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x195b60, 0x195b70, 0x195b7c);

    // _NO_RESET_CHARA_NO(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x1bd440, "_NO_RESET_CHARA_NO__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d50000;
        btEventInfo(call.ram).noResetCharaNo = r[2].uw[0];
        return;
    }

    // _CHECK_CHR_HELP(RS_STACKDATA *, int): it calls SetStack.
    DC_ROUTINE(0x1bd460, "_CHECK_CHR_HELP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bd478: goto L1bd478;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1d50000;
        r[5].ud[0] = sx(btEventInfo(call.ram).charaHelp);
        if (call.callGuest(8, 0x1bb9c0, 0x1bd478)) // SetStack
            return;
    L1bd478:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bd460, 0x1bd478);

    // _HOLD_ITEM_EVENT(RS_STACKDATA *, int): it calls GetStackInt, CDungeonEventMan::SearchItemEventHold.
    DC_ROUTINE(0x1bd490, "_HOLD_ITEM_EVENT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bd4a4: goto L1bd4a4;
        case 0x1bd4bc: goto L1bd4bc;
        case 0x1bd4d0: goto L1bd4d0;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x1bb930, 0x1bd4a4)) // GetStackInt
            return;
    L1bd4a4:
        r[16] = r[2];
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df36b0;
        r[5] = r[16];
        if (call.callGuest(8, 0x1cca60, 0x1bd4bc)) // CDungeonEventMan::SearchItemEventHold
            return;
    L1bd4bc:
        r[2].ud[0] = 0x1df0000;
        r[4].ud[0] = 0x1df5eb0;
        r[5] = r[16];
        if (call.callGuest(8, 0x1cca60, 0x1bd4d0)) // CDungeonEventMan::SearchItemEventHold
            return;
    L1bd4d0:
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1bd490, 0x1bd4a4, 0x1bd4bc, 0x1bd4d0);

    // _STOP_BATTLE_BGM(RS_STACKDATA *, int): it calls BtBattleMusic_Stop.
    DC_ROUTINE(0x1bd4f0, "_STOP_BATTLE_BGM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bd500: goto L1bd500;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1b7640, 0x1bd500)) // BtBattleMusic_Stop
            return;
    L1bd500:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bd4f0, 0x1bd500);

    // _NO_STATUS_RECOVER(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x1bd520, "_NO_STATUS_RECOVER__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d50000;
        btEventInfo(call.ram).noStatusRecover = r[2].uw[0];
        return;
    }
}
