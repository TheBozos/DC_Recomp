// CDngStatusData, the save data's dungeon status (save_data + 0x540C): the party, its items, weapons and Atlas,
// the floor, the kills; and two of CUserStatus's event flags. Its accessors and small setters.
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

    // void CDngStatusData::SetNowFloor(int): the floor set.
    DC_ROUTINE(0x1bd900, "SetNowFloor__14CDngStatusDataFi", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0] + 0x2)));
        byte(call, r[4].uw[0] + 0x3) = static_cast<uint8_t>(r[3].uw[0]);
        byte(call, r[4].uw[0] + 0x2) = static_cast<uint8_t>(r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + 0x42bf);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x42bf)));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1bd92c;
        byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[5].uw[0]);
    L1bd92c:
        return;
    }

    // void CDngStatusData::SetDead(): the party marked dead.
    DC_ROUTINE(0x1beef0, "SetDead__14CDngStatusDataFv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = half(call, r[4].uw[0] + 0x4346);
        r[3].ud[0] = sx(r[3].uw[0] >> 1);
        half(call, r[4].uw[0] + 0x4346) = static_cast<uint16_t>(r[3].uw[0]);
        return;
    }

    // void CDngStatusData::ClearDeamonShaft(): the Demon Shaft's state cleared.
    DC_ROUTINE(0x1be050, "ClearDeamonShaft__14CDngStatusDataFv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffff);
        byte(call, r[4].uw[0] + 0x42c5) = static_cast<uint8_t>(r[3].uw[0]);
        return;
    }

    // void CDngStatusData::SetResLimmitZone(): the restriction zone set.
    DC_ROUTINE(0x1bef10, "SetResLimmitZone__14CDngStatusDataFv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0] + 0x2)));
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x4210)));
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] == r[3].ud[0])
            goto L1bef4c;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x74f0) = r[5].uw[0];
    L1bef4c:
        return;
    }

    // void CDngStatusData::AddKills(): a kill counted.
    DC_ROUTINE(0x1bf700, "AddKills__14CDngStatusDataFv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0] + 0x2)));
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[4].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x3c98)));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        half(call, r[4].uw[0] + 0x3c98) = static_cast<uint16_t>(r[3].uw[0]);
        return;
    }

    // int CDngStatusData::ChkKills(int, int): a kill count.
    DC_ROUTINE(0x1bf740, "ChkKills__14CDngStatusDataFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[6].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x3c98)));
        return;
    }

    // int CDngStatusData::GetLiveUnit(): the characters alive.
    DC_ROUTINE(0x1bdcf0, "GetLiveUnit__14CDngStatusDataFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1bdd00: goto L1bdd00;
        default: break;
        }
        r[2] = {};
        r[5] = {};
        goto L1bdd1c;
    L1bdd00:
        r[3].ud[0] = sx(r[5].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x12)));
        if (sd(r[3].ud[0]) <= 0)
            goto L1bdd18;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1bdd18:
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1bdd1c:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0] + 0x5)));
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1bdd00))
                return;
            goto L1bdd00;
        }
        return;
    }
    DC_RESUMES(0x1bdcf0, 0x1bdd00);

    // int CDngStatusData::LostItem(int): an item taken away.
    DC_ROUTINE(0x1bdb60, "LostItem__14CDngStatusDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1bdb6c: goto L1bdb6c;
        default: break;
        }
        r[2] = {};
        goto L1bdb9c;
    L1bdb6c:
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[6].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[7].ud[0] = sx(r[6].uw[0] + 0x436e);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0] + 0x436e)));
        if (r[3].ud[0] != r[5].ud[0])
            goto L1bdb98;
        r[3].ud[0] = sx(0xffffffff);
        half(call, r[7].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, r[6].uw[0] + 0x443c) = static_cast<uint16_t>(0);
        goto L1bdbac;
    L1bdb98:
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1bdb9c:
        r[3].ud[0] = sd(r[2].ud[0]) < 103 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1bdb6c))
                return;
            goto L1bdb6c;
        }
        r[2].ud[0] = sx(0xffffffff);
    L1bdbac:
        return;
    }
    DC_RESUMES(0x1bdb60, 0x1bdb6c);

    // int CDngStatusData::CheckActItemSlot(int): an item's active slot, -1 if none.
    DC_ROUTINE(0x1be460, "CheckActItemSlot__14CDngStatusDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1be46c: goto L1be46c;
        default: break;
        }
        r[2] = {};
        goto L1be48c;
    L1be46c:
        r[3].ud[0] = sx(r[2].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x4362)));
        if (r[3].ud[0] != r[5].ud[0])
            goto L1be488;
        goto L1be49c;
    L1be488:
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1be48c:
        r[3].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1be46c))
                return;
            goto L1be46c;
        }
        r[2].ud[0] = sx(0xffffffff);
    L1be49c:
        return;
    }
    DC_RESUMES(0x1be460, 0x1be46c);

    // int CDngStatusData::CheckDefaultWeapon(int): whether a weapon is a default one.
    DC_ROUTINE(0x1be4b0, "CheckDefaultWeapon__14CDngStatusDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26b530;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[7].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[6].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x450c)));
        if (r[7].ud[0] != r[2].ud[0])
            goto L1be500;
        r[2] = {};
        goto L1be504;
    L1be500:
        r[2].ud[0] = 1;
    L1be504:
        return;
    }

    // int CDngStatusData::CheckWeaponUser(int): a weapon's user.
    DC_ROUTINE(0x1bded0, "CheckWeaponUser__14CDngStatusDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sd(r[5].ud[0]) < 257 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1bdef0;
        r[1].ud[0] = sd(r[5].ud[0]) < 299 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1bdef0;
        r[2] = {};
    L1bdef0:
        r[3].ud[0] = sd(r[5].ud[0]) < 299 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1bdf0c;
        r[1].ud[0] = sd(r[5].ud[0]) < 314 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1bdf0c;
        r[2].ud[0] = 1;
    L1bdf0c:
        r[3].ud[0] = sd(r[5].ud[0]) < 314 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1bdf28;
        r[1].ud[0] = sd(r[5].ud[0]) < 331 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1bdf28;
        r[2].ud[0] = 2;
    L1bdf28:
        r[3].ud[0] = sd(r[5].ud[0]) < 331 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1bdf44;
        r[1].ud[0] = sd(r[5].ud[0]) < 347 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1bdf44;
        r[2].ud[0] = 3;
    L1bdf44:
        r[3].ud[0] = sd(r[5].ud[0]) < 347 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1bdf60;
        r[1].ud[0] = sd(r[5].ud[0]) < 363 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1bdf60;
        r[2].ud[0] = 4;
    L1bdf60:
        r[3].ud[0] = sd(r[5].ud[0]) < 363 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1bdf7c;
        r[1].ud[0] = sd(r[5].ud[0]) < 377 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1bdf7c;
        r[2].ud[0] = 5;
    L1bdf7c:
        return;
    }

    // int CDngStatusData::CheckWeaponRot(int): a weapon's user's turn (CheckWeaponUser).
    DC_ROUTINE(0x1bdf90, "CheckWeaponRot__14CDngStatusDataFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bdfb0: goto L1bdfb0;
        case 0x1bdfe4: goto L1bdfe4;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[17] = r[5];
        if (call.callGuest(8, 0x1bded0, 0x1bdfb0)) // CDngStatusData::CheckWeaponUser
            return;
    L1bdfb0:
        r[4].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[4].ud[0])
            goto L1bdfc8;
        r[2] = r[4];
        goto L1be034;
    L1bdfc8:
        r[3].ud[0] = sd(r[17].ud[0]) < 257 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1be030;
        r[5] = {};
        r[6] = {};
        goto L1be018;
    L1bdfe4:
        r[3].ud[0] = 0xaa8;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[6].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] - r[6].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x450c)));
        r[3].ud[0] = sd(r[3].ud[0]) < 257 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1be014;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1be014:
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1be018:
        r[3].ud[0] = sd(r[6].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1bdfe4))
                return;
            goto L1bdfe4;
        }
        r[2] = r[5];
        goto L1be034;
    L1be030:
        r[2] = r[4];
    L1be034:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1bdf90, 0x1bdfb0, 0x1bdfe4);

    // int CDngStatusData::GetAtraNum(int, int): the Atlas got on a floor.
    DC_ROUTINE(0x1bf770, "GetAtraNum__14CDngStatusDataFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1bf798: goto L1bf798;
        default: break;
        }
        r[2].ud[0] = 6;
        if (r[5].ud[0] != r[2].ud[0])
            goto L1bf788;
        r[2] = {};
        goto L1bf7dc;
    L1bf788:
        r[2] = {};
        r[8] = {};
        goto L1bf7d0;
    L1bf798:
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 8);
        r[7].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[6].uw[0] << 5);
        r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(r[8].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[7].ud[0] = sx(word(call, r[3].uw[0] + 0x278));
        r[3].ud[0] = sx(0xfffffffd);
        if (r[7].ud[0] != r[3].ud[0])
            goto L1bf7cc;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1bf7cc:
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L1bf7d0:
        r[3].ud[0] = sd(r[8].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1bf798))
                return;
            goto L1bf798;
        }
    L1bf7dc:
        return;
    }
    DC_RESUMES(0x1bf770, 0x1bf798);

    // int CDngStatusData::GetMaxAtraNum(int, int): the Atlas on a floor.
    DC_ROUTINE(0x1bf7f0, "GetMaxAtraNum__14CDngStatusDataFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1bf818: goto L1bf818;
        default: break;
        }
        r[2].ud[0] = 6;
        if (r[5].ud[0] != r[2].ud[0])
            goto L1bf808;
        r[2] = {};
        goto L1bf85c;
    L1bf808:
        r[2] = {};
        r[8] = {};
        goto L1bf850;
    L1bf818:
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 8);
        r[7].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[6].uw[0] << 5);
        r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(r[8].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[7].ud[0] = sx(word(call, r[3].uw[0] + 0x278));
        r[3].ud[0] = sx(0xffffffff);
        if (r[7].ud[0] == r[3].ud[0])
            goto L1bf84c;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1bf84c:
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L1bf850:
        r[3].ud[0] = sd(r[8].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1bf818))
                return;
            goto L1bf818;
        }
    L1bf85c:
        return;
    }
    DC_RESUMES(0x1bf7f0, 0x1bf818);

    // int CDngStatusData::SetGetAtra(int, int, int): an Atla marked got.
    DC_ROUTINE(0x1bf870, "SetGetAtra__14CDngStatusDataFiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1bf894: goto L1bf894;
        default: break;
        }
        r[2].ud[0] = 6;
        if (r[5].ud[0] != r[2].ud[0])
            goto L1bf888;
        r[2] = {};
        goto L1bf8e8;
    L1bf888:
        r[2] = {};
        goto L1bf8d8;
    L1bf894:
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 8);
        r[8].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[6].uw[0] << 5);
        r[8].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
        r[9].ud[0] = sx(r[3].uw[0] + 0x278);
        r[8].ud[0] = sx(word(call, r[3].uw[0] + 0x278));
        r[3].ud[0] = sx(0xffffffff);
        if (r[8].ud[0] != r[3].ud[0])
            goto L1bf8d4;
        word(call, r[9].uw[0]) = r[7].uw[0];
        goto L1bf8e8;
    L1bf8d4:
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1bf8d8:
        r[3].ud[0] = sd(r[2].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1bf894))
                return;
            goto L1bf894;
        }
        r[2].ud[0] = sx(0xffffffff);
    L1bf8e8:
        return;
    }
    DC_RESUMES(0x1bf870, 0x1bf894);

    // void CDngStatusData::SetCopyAtraList(int, int, int *): a floor's Atla list copied.
    DC_ROUTINE(0x1bf8f0, "SetCopyAtraList__14CDngStatusDataFiiPi", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1bf908: goto L1bf908;
        default: break;
        }
        r[3].ud[0] = 6;
        if (r[5].ud[0] == r[3].ud[0])
            goto L1bf944;
        r[9] = {};
        goto L1bf938;
    L1bf908:
        r[10].ud[0] = sx(r[9].uw[0] << 2);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 8);
        r[8].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[6].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
        r[3].ud[0] = sx(r[10].uw[0] + r[3].uw[0]);
        r[8].ud[0] = sx(word(call, r[3].uw[0] + 0x278));
        r[3].ud[0] = sx(r[7].uw[0] + r[10].uw[0]);
        word(call, r[3].uw[0]) = r[8].uw[0];
        r[9].ud[0] = sx(r[9].uw[0] + 0x1);
    L1bf938:
        r[3].ud[0] = sd(r[9].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1bf908))
                return;
            goto L1bf908;
        }
    L1bf944:
        return;
    }
    DC_RESUMES(0x1bf8f0, 0x1bf908);

    // int CUserStatus::ChkEventFlag(int): a character's event flag (printed when out of range).
    DC_ROUTINE(0x1bdac0, "ChkEventFlag__11CUserStatusFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bdaec: goto L1bdaec;
        default: break;
        }
        call.open(0x10, saves);
        if (sd(r[5].ud[0]) >= 0)
            goto L1bdaf8;
        r[1].ud[0] = sd(r[5].ud[0]) < 51 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1bdaf8;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29bd90;
        if (call.callGuest(8, 0x104698, 0x1bdaec)) // printf
            return;
    L1bdaec:
        r[2] = {};
        goto L1bdb0c;
    L1bdaf8:
        r[2].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[1].uw[0] - 0x755c)));
    L1bdb0c:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bdac0, 0x1bdaec);

    // void CUserStatus::ClearEventFlag(): a character's event flags cleared.
    DC_ROUTINE(0x1bdb20, "ClearEventFlag__11CUserStatusFv", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1bdb2c: goto L1bdb2c;
        default: break;
        }
        r[5] = {};
        goto L1bdb40;
    L1bdb2c:
        r[3].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        byte(call, r[1].uw[0] - 0x755c) = static_cast<uint8_t>(0);
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1bdb40:
        r[3].ud[0] = sd(r[5].ud[0]) < 50 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1bdb2c))
                return;
            goto L1bdb2c;
        }
        return;
    }
    DC_RESUMES(0x1bdb20, 0x1bdb2c);
}
