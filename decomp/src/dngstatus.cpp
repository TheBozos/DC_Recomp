// CDngStatusData, the save data's dungeon status (save_data + 0x540C): the party, its items, weapons and Atlas,
// the floor, the kills; and two of CUserStatus's event flags. Its accessors and small setters.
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

    // void CDngStatusData::SetNowFloor(int): the floor set.
    DC_ROUTINE(0x1bd900, "SetNowFloor__14CDngStatusDataFi", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[4].uw[0])));
        DC_FIELD(CDngStatusData, lastFloor, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        DC_FIELD(CDngStatusData, floor, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[4].uw[0])));
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + 0x42bf);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, deepestFloors, call.ram, r[3].uw[0] + 0x42bf)));
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            DC_ELEMENT(CDngStatusData, deepestFloors, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[5].uw[0]);
        }
        return;
    }

    // void CDngStatusData::SetDead(): the party marked dead.
    DC_ROUTINE(0x1beef0, "SetDead__14CDngStatusDataFv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] >> 1);
        DC_FIELD(CDngStatusData, money, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        return;
    }

    // void CDngStatusData::ClearDeamonShaft(): the Demon Shaft's state cleared.
    DC_ROUTINE(0x1be050, "ClearDeamonShaft__14CDngStatusDataFv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(CDngStatusData, deepestFloors[6], call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        return;
    }

    // void CDngStatusData::SetResLimmitZone(): the restriction zone set.
    DC_ROUTINE(0x1bef10, "SetResLimmitZone__14CDngStatusDataFv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[4].uw[0])));
        r[5].ud[0] = sx((r[5].uw[0] << 2) + r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[4].uw[0])));
        r[3].ud[0] = sx(r[3].uw[0] + ((r[5].uw[0] + (r[5].uw[0] << 2)) + r[4].uw[0]));
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, limitZones, call.ram, r[3].uw[0] + 0x4210)));
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
            DC_MEMBER(CDngStatusData, limitZone, call.ram, r[1].uw[0] - 0x74f0) = r[5].uw[0];
        }
        return;
    }

    // void CDngStatusData::AddKills(): a kill counted.
    DC_ROUTINE(0x1bf700, "AddKills__14CDngStatusDataFv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[4].uw[0])));
        r[5].ud[0] = sx((r[5].uw[0] << 2) + r[5].uw[0]);
        r[5].ud[0] = sx(((r[5].uw[0] + (r[5].uw[0] << 2)) << 3) + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[4].uw[0])));
        r[4].ud[0] = sx((r[3].uw[0] << 1) + r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, floorKills, call.ram, r[4].uw[0] + 0x3c98)));
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        DC_ELEMENT(CDngStatusData, floorKills, call.ram, r[4].uw[0] + 0x3c98) = static_cast<uint16_t>(r[3].uw[0]);
        return;
    }

    // int CDngStatusData::ChkKills(int, int): a kill count.
    DC_ROUTINE(0x1bf740, "ChkKills__14CDngStatusDataFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx((r[5].uw[0] << 2) + r[5].uw[0]);
        r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 3) + r[4].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, ((r[6].uw[0] << 1) + r[3].uw[0]) + 0x3c98)));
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
        for (;;)
        {
        L1bdd00:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, ((r[5].uw[0] << 1) + r[4].uw[0]) + 0x12)));
            if (sd(r[3].ud[0]) > 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1bdd1c:
            r[3].ud[0] = sd(r[5].ud[0]) < sd(static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[4].uw[0])))) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bdd00))
                return;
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
        r[6].ud[0] = sx((r[2].uw[0] << 1) + r[4].uw[0]);
        r[7].ud[0] = sx(r[6].uw[0] + 0x436e);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[6].uw[0] + 0x436e)));
        if (r[3].ud[0] == r[5].ud[0])
        {
            r[3].ud[0] = sx(0xffffffff);
            DC_ELEMENT(CDngStatusData, items, call.ram, r[7].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[6].uw[0] + 0x443c) = static_cast<uint16_t>(0);
        }
        else
        {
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
        }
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
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotItems, call.ram, ((r[2].uw[0] << 1) + r[4].uw[0]) + 0x4362)));
        if (r[3].ud[0] == r[5].ud[0])
        {
        }
        else
        {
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
        }
        return;
    }
    DC_RESUMES(0x1be460, 0x1be46c);

    // int CDngStatusData::CheckDefaultWeapon(int): whether a weapon is a default one.
    DC_ROUTINE(0x1be4b0, "CheckDefaultWeapon__14CDngStatusDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = sx(0x26b530u + r[3].uw[0]);
        r[7].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[6].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[5].uw[0] + r[4].uw[0]) + 0x4340)));
        r[2].ud[0] = sx((((r[3].uw[0] << 5) - r[3].uw[0]) << 3) + r[6].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[2].uw[0] + 0x450c)));
        if (r[7].ud[0] == r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
        }
        return;
    }

    // int CDngStatusData::CheckWeaponUser(int): a weapon's user.
    DC_ROUTINE(0x1bded0, "CheckWeaponUser__14CDngStatusDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sd(r[5].ud[0]) < 257 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 299 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2] = {};
            }
        }
        r[3].ud[0] = sd(r[5].ud[0]) < 299 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 314 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 1;
            }
        }
        r[3].ud[0] = sd(r[5].ud[0]) < 314 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 331 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 2;
            }
        }
        r[3].ud[0] = sd(r[5].ud[0]) < 331 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 347 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 3;
            }
        }
        r[3].ud[0] = sd(r[5].ud[0]) < 347 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 363 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 4;
            }
        }
        r[3].ud[0] = sd(r[5].ud[0]) < 363 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 377 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 5;
            }
        }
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
        if (r[2].ud[0] == r[4].ud[0])
        {
            r[2] = r[4];
        }
        else
        {
            r[3].ud[0] = sd(r[17].ud[0]) < 257 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[5] = {};
                r[6] = {};
                goto L1be018;
                for (;;)
                {
                L1bdfe4:
                    r[3].ud[0] = 0xaa8;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
                    r[3].ud[0] = sx((((r[6].uw[0] << 5) - r[6].uw[0]) << 3) + r[4].uw[0]);
                    r[3].ud[0] = sd(static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[3].uw[0] + 0x450c)))) < 257 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    }
                    r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                L1be018:
                    r[3].ud[0] = sd(r[6].ud[0]) < 10 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1bdfe4))
                        return;
                }
                r[2] = r[5];
                goto L1be034;
            }
            r[2] = r[4];
        }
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
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[2] = {};
            r[8] = {};
            goto L1bf7d0;
            for (;;)
            {
            L1bf798:
                r[3].ud[0] = sx((r[8].uw[0] << 2) + ((r[6].uw[0] << 5) + ((((r[5].uw[0] << 2) + r[5].uw[0]) << 8) + r[4].uw[0])));
                r[7].ud[0] = sx(DC_ELEMENT(CDngStatusData, atlaSlots, call.ram, r[3].uw[0] + 0x278));
                r[3].ud[0] = sx(0xfffffffd);
                if (r[7].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                }
                r[8].ud[0] = sx(r[8].uw[0] + 0x1);
            L1bf7d0:
                r[3].ud[0] = sd(r[8].ud[0]) < 8 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1bf798))
                    return;
            }
        }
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
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[2] = {};
            r[8] = {};
            goto L1bf850;
            for (;;)
            {
            L1bf818:
                r[3].ud[0] = sx((r[8].uw[0] << 2) + ((r[6].uw[0] << 5) + ((((r[5].uw[0] << 2) + r[5].uw[0]) << 8) + r[4].uw[0])));
                r[7].ud[0] = sx(DC_ELEMENT(CDngStatusData, atlaSlots, call.ram, r[3].uw[0] + 0x278));
                r[3].ud[0] = sx(0xffffffff);
                if (r[7].ud[0] != r[3].ud[0])
                {
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                }
                r[8].ud[0] = sx(r[8].uw[0] + 0x1);
            L1bf850:
                r[3].ud[0] = sd(r[8].ud[0]) < 8 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1bf818))
                    return;
            }
        }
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
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[2] = {};
            goto L1bf8d8;
            for (;;)
            {
            L1bf894:
                r[3].ud[0] = sx((r[2].uw[0] << 2) + ((r[6].uw[0] << 5) + ((((r[5].uw[0] << 2) + r[5].uw[0]) << 8) + r[4].uw[0])));
                r[9].ud[0] = sx(r[3].uw[0] + 0x278);
                r[8].ud[0] = sx(DC_ELEMENT(CDngStatusData, atlaSlots, call.ram, r[3].uw[0] + 0x278));
                r[3].ud[0] = sx(0xffffffff);
                if (r[8].ud[0] == r[3].ud[0])
                {
                    DC_ELEMENT(CDngStatusData, atlaSlots, call.ram, r[9].uw[0]) = r[7].uw[0];
                    goto L1bf8e8;
                }
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            L1bf8d8:
                r[3].ud[0] = sd(r[2].ud[0]) < 8 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1bf894))
                    return;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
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
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[9] = {};
            goto L1bf938;
            for (;;)
            {
            L1bf908:
                r[10].ud[0] = sx(r[9].uw[0] << 2);
                r[3].ud[0] = sx(r[10].uw[0] + ((r[6].uw[0] << 5) + ((((r[5].uw[0] << 2) + r[5].uw[0]) << 8) + r[4].uw[0])));
                r[8].ud[0] = sx(DC_ELEMENT(CDngStatusData, atlaSlots, call.ram, r[3].uw[0] + 0x278));
                r[3].ud[0] = sx(r[7].uw[0] + r[10].uw[0]);
                word(call, r[3].uw[0]) = r[8].uw[0];
                r[9].ud[0] = sx(r[9].uw[0] + 0x1);
            L1bf938:
                r[3].ud[0] = sd(r[9].ud[0]) < 8 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1bf908))
                    return;
            }
        }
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
        if (sd(r[5].ud[0]) < 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 51 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29bd90;
                if (call.callGuest(8, 0x104698, 0x1bdaec)) // printf
                    return;
            L1bdaec:
                r[2] = {};
                goto L1bdb0c;
            }
        }
        r[1].ud[0] = sx((r[5].uw[0] + r[4].uw[0]) + 0x10000u);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, eventFlags, call.ram, r[1].uw[0] - 0x755c)));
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
        for (;;)
        {
        L1bdb2c:
            r[3].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CDngStatusData, eventFlags, call.ram, r[1].uw[0] - 0x755c) = static_cast<uint8_t>(0);
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1bdb40:
            r[3].ud[0] = sd(r[5].ud[0]) < 50 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bdb2c))
                return;
        }
        return;
    }
    DC_RESUMES(0x1bdb20, 0x1bdb2c);

    // void CDngStatusData::Initialize(): the dungeon status set up: the party, the first items, the restriction zones.
    DC_ROUTINE(0x1bf340, "Initialize__14CDngStatusDataFv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bf418: goto L1bf418;
        case 0x1bf3d0: goto L1bf3d0;
        case 0x1bf488: goto L1bf488;
        case 0x1bf4a4: goto L1bf4a4;
        case 0x1bf4d8: goto L1bf4d8;
        case 0x1bf4cc: goto L1bf4cc;
        case 0x1bf534: goto L1bf534;
        case 0x1bf528: goto L1bf528;
        case 0x1bf580: goto L1bf580;
        case 0x1bf5a4: goto L1bf5a4;
        case 0x1bf598: goto L1bf598;
        case 0x1bf58c: goto L1bf58c;
        case 0x1bf614: goto L1bf614;
        case 0x1bf608: goto L1bf608;
        case 0x1bf690: goto L1bf690;
        case 0x1bf6c0: goto L1bf6c0;
        default: break;
        }
        call.open(0x80, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(CDngStatusData, dungeon, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        DC_FIELD(CDngStatusData, byte01, call.ram, r[4].uw[0]) = static_cast<uint8_t>(0);
        DC_FIELD(CDngStatusData, floor, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        DC_FIELD(CDngStatusData, lastFloor, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0]) = static_cast<uint8_t>(0);
        DC_FIELD(CDngStatusData, partySize, call.ram, r[4].uw[0]) = static_cast<uint8_t>(1);
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26b550;
        r[4].ud[0] = sx(call.sp() + 0x20);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = charaFirstWeapon(call.ram).chara45;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26b570;
        r[4].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = charaStatusInit6(call.ram).chara45;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26b590;
        r[4].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = charaStatusInit4348(call.ram).chara45;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[3] = {};
        goto L1bf464;
        for (;;)
        {
        L1bf3d0:
            r[7].ud[0] = sx(r[3].uw[0] << 2);
            r[4].ud[0] = sx(r[7].uw[0] + call.sp());
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(DngStatusInitFrame, startHp, call.ram, r[4].uw[0] + 0x40)));
            r[5].ud[0] = sx((r[3].uw[0] << 1) + r[16].uw[0]);
            DC_ELEMENT(CDngStatusData, hpMax, call.ram, r[5].uw[0] + 0x6) = static_cast<uint16_t>(r[2].uw[0]);
            DC_ELEMENT(CDngStatusData, hp, call.ram, r[5].uw[0] + 0x12) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = sx(r[7].uw[0] + r[16].uw[0]);
            DC_ELEMENT(CDngStatusData, defense, call.ram, r[2].uw[0] + 0x4348) = DC_ELEMENT(DngStatusInitFrame, startDefense, call.ram, r[4].uw[0] + 0x60);
            DC_ELEMENT(CDngStatusData, statusErrors, call.ram, r[2].uw[0] + 0x42c8) = 0;
            DC_ELEMENT(CDngStatusData, statusTimers, call.ram, r[5].uw[0] + 0x42e0) = static_cast<uint16_t>(0);
            r[4].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, r[2].uw[0] + 0x4340) = static_cast<uint8_t>(r[4].uw[0]);
            r[4] = {};
            goto L1bf440;
            for (;;)
            {
            L1bf418:
                r[6].ud[0] = sx(0xffffffff);
                r[2].ud[0] = 0xaa8;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[5].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[2].ud[0] = sx((((r[4].uw[0] << 5) - r[4].uw[0]) << 3) + r[5].uw[0]);
                DC_MEMBER(WeaponHave, weaponId, call.ram, r[2].uw[0] + 0x450c) = static_cast<uint16_t>(r[6].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1bf440:
                r[2].ud[0] = sd(r[4].ud[0]) < 11 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1bf418))
                    return;
            }
            r[4].ud[0] = 0x41f00000;
            r[2].ud[0] = sx(r[7].uw[0] + r[16].uw[0]);
            DC_ELEMENT(CDngStatusData, waterMax, call.ram, r[2].uw[0] + 0x42ec) = r[4].uw[0];
            DC_ELEMENT(CDngStatusData, water, call.ram, r[2].uw[0] + 0x4304) = r[4].uw[0];
            DC_ELEMENT(CDngStatusData, specialSkills, call.ram, r[2].uw[0] + 0x4324) = 0;
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1bf464:
            r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bf3d0))
                return;
        }
        DC_FIELD(CDngStatusData, weaponSlots[0], call.ram, r[16].uw[0]) = static_cast<uint8_t>(0);
        r[4] = r[16];
        r[5].ud[0] = 0x102;
        r[6] = {};
        if (call.callGuest(8, 0x1be060, 0x1bf488)) // CDngStatusData::GetItem
            return;
    L1bf488:
        DC_FIELD(CDngStatusData, gotItemEE, call.ram, r[16].uw[0]) = 0;
        r[2].ud[0] = 1;
        DC_FIELD(CDngStatusData, minimapMode, call.ram, r[16].uw[0]) = r[2].uw[0];
        DC_FIELD(CDngStatusData, stockFull, call.ram, r[16].uw[0]) = 0;
        r[4] = {};
        goto L1bf4b4;
        for (;;)
        {
        L1bf4a4:
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx(r[4].uw[0] + r[16].uw[0]);
            DC_ELEMENT(CDngStatusData, deepestFloors, call.ram, r[2].uw[0] + 0x42bf) = static_cast<uint8_t>(r[3].uw[0]);
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1bf4b4:
            r[2].ud[0] = sd(r[4].ud[0]) < 7 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bf4a4))
                return;
        }
        r[3] = {};
        goto L1bf510;
        for (;;)
        {
        L1bf4cc:
            r[4] = {};
            goto L1bf500;
            for (;;)
            {
            L1bf4d8:
                r[5].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[5].ud[0] = sx(((r[5].uw[0] + (r[5].uw[0] << 2)) << 3) + r[16].uw[0]);
                r[2].ud[0] = sx((r[4].uw[0] << 1) + r[5].uw[0]);
                DC_ELEMENT(CDngStatusData, floorKills, call.ram, r[2].uw[0] + 0x3c98) = static_cast<uint16_t>(0);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1bf500:
                r[2].ud[0] = sd(r[4].ud[0]) < 100 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1bf4d8))
                    return;
            }
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1bf510:
            r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bf4cc))
                return;
        }
        r[3] = {};
        goto L1bf568;
        for (;;)
        {
        L1bf528:
            r[4] = {};
            goto L1bf558;
            for (;;)
            {
            L1bf534:
                r[6].ud[0] = sx(0xffffffff);
                r[5].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                r[2].ud[0] = sx(r[4].uw[0] + ((r[5].uw[0] + (r[5].uw[0] << 2)) + r[16].uw[0]));
                DC_ELEMENT(CDngStatusData, limitZones, call.ram, r[2].uw[0] + 0x4210) = static_cast<uint8_t>(r[6].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1bf558:
                r[2].ud[0] = sd(r[4].ud[0]) < 25 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1bf534))
                    return;
            }
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1bf568:
            r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bf528))
                return;
        }
        r[4] = r[16];
        if (call.callGuest(8, 0x1bef60, 0x1bf580)) // CDngStatusData::InitResLimmitZone
            return;
    L1bf580:
        r[3] = {};
        goto L1bf5f0;
        for (;;)
        {
        L1bf58c:
            r[4] = {};
            goto L1bf5e0;
            for (;;)
            {
            L1bf598:
                r[8] = {};
                goto L1bf5d0;
                for (;;)
                {
                L1bf5a4:
                    r[7].ud[0] = sx(0xffffffff);
                    r[6].ud[0] = sx((r[4].uw[0] << 5) + ((((r[3].uw[0] << 2) + r[3].uw[0]) << 8) + r[16].uw[0]));
                    r[5].ud[0] = sx((r[8].uw[0] << 2) + r[6].uw[0]);
                    DC_ELEMENT(CDngStatusData, atlaSlots, call.ram, r[5].uw[0] + 0x278) = r[7].uw[0];
                    r[8].ud[0] = sx(r[8].uw[0] + 0x1);
                L1bf5d0:
                    r[5].ud[0] = sd(r[8].ud[0]) < 8 ? 1 : 0;
                    if (r[5].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1bf5a4))
                        return;
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1bf5e0:
                r[5].ud[0] = sd(r[4].ud[0]) < 40 ? 1 : 0;
                if (r[5].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1bf598))
                    return;
            }
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1bf5f0:
            r[4].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[4].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bf58c))
                return;
        }
        r[3] = {};
        goto L1bf658;
        for (;;)
        {
        L1bf608:
            r[4] = {};
            goto L1bf648;
            for (;;)
            {
            L1bf614:
                r[7].ud[0] = sx(0xffffffff);
                r[6].ud[0] = sx((r[3].uw[0] << 4) - r[3].uw[0]);
                r[6].ud[0] = sx(((r[6].uw[0] + (r[6].uw[0] << 2)) << 4) + r[16].uw[0]);
                r[5].ud[0] = sx((((r[4].uw[0] << 1) + r[4].uw[0]) << 2) + r[6].uw[0]);
                DC_MEMBER(AtlaKind, id, call.ram, r[5].uw[0] + 0x2078) = r[7].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1bf648:
                r[5].ud[0] = sd(r[4].ud[0]) < 100 ? 1 : 0;
                if (r[5].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1bf614))
                    return;
            }
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1bf658:
            r[4].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[4].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bf608))
                return;
        }
        DC_FIELD(CDngStatusData, money, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        r[6].ud[0] = sx(r[16].uw[0] + 0x4360);
        DC_FIELD(CDngStatusData, packSize, call.ram, r[16].uw[0]) = static_cast<uint8_t>(0x32);
        r[3].ud[0] = sx(0xffffffff);
        DC_FIELD(CDngStatusData, slotItems[0], call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        DC_FIELD(CDngStatusData, slotItems[1], call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        DC_FIELD(CDngStatusData, slotItems[2], call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[3] = {};
        goto L1bf6a8;
        for (;;)
        {
        L1bf690:
            r[5].ud[0] = sx(0xffffffff);
            r[4].ud[0] = sx((r[3].uw[0] << 1) + r[6].uw[0]);
            DC_ELEMENT(CDngStatusData, items, call.ram, r[4].uw[0] + 0xe) = static_cast<uint16_t>(r[5].uw[0]);
            DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[4].uw[0] + 0xdc) = static_cast<uint16_t>(0);
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1bf6a8:
            r[4].ud[0] = sd(r[3].ud[0]) < 103 ? 1 : 0;
            if (r[4].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bf690))
                return;
        }
        r[5] = {};
        goto L1bf6dc;
        for (;;)
        {
        L1bf6c0:
            r[4].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx((r[5].uw[0] << 5) + r[16].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_MEMBER(AttachList, itemId, call.ram, r[1].uw[0] - 0x7b04) = static_cast<uint16_t>(r[4].uw[0]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1bf6dc:
            r[3].ud[0] = sd(r[5].ud[0]) < 43 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bf6c0))
                return;
        }
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1bf340, 0x1bf418, 0x1bf3d0, 0x1bf488, 0x1bf4a4, 0x1bf4d8, 0x1bf4cc, 0x1bf534, 0x1bf528, 0x1bf580,
               0x1bf5a4, 0x1bf598, 0x1bf58c, 0x1bf614, 0x1bf608, 0x1bf690, 0x1bf6c0);

    // void CDngStatusData::InitResLimmitZone(): the restriction zones drawn (rand).
    DC_ROUTINE(0x1bef60, "InitResLimmitZone__14CDngStatusDataFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bef8c: goto L1bef8c;
        case 0x1befc0: goto L1befc0;
        case 0x1befcc: goto L1befcc;
        case 0x1bf000: goto L1bf000;
        case 0x1bef84: goto L1bef84;
        case 0x1bf048: goto L1bf048;
        case 0x1bf07c: goto L1bf07c;
        case 0x1bf088: goto L1bf088;
        case 0x1bf0bc: goto L1bf0bc;
        case 0x1bf040: goto L1bf040;
        case 0x1bf104: goto L1bf104;
        case 0x1bf138: goto L1bf138;
        case 0x1bf144: goto L1bf144;
        case 0x1bf178: goto L1bf178;
        case 0x1bf0fc: goto L1bf0fc;
        case 0x1bf1c0: goto L1bf1c0;
        case 0x1bf1f4: goto L1bf1f4;
        case 0x1bf200: goto L1bf200;
        case 0x1bf234: goto L1bf234;
        case 0x1bf1b8: goto L1bf1b8;
        case 0x1bf27c: goto L1bf27c;
        case 0x1bf2b0: goto L1bf2b0;
        case 0x1bf2bc: goto L1bf2bc;
        case 0x1bf2f0: goto L1bf2f0;
        case 0x1bf274: goto L1bf274;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = {};
        goto L1bf028;
        for (;;)
        {
        L1bef84:
            if (call.callGuest(8, 0x1046f8, 0x1bef8c)) // rand
                return;
        L1bef8c:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x41700000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1befc0)) // fptosi
                return;
        L1befc0:
            r[16] = r[2];
            if (call.callGuest(8, 0x1046f8, 0x1befcc)) // rand
                return;
        L1befcc:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x42c80000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1bf000)) // fptosi
                return;
        L1bf000:
            r[3].ud[0] = sd(r[2].ud[0]) < 50 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[4].ud[0] = 0xa;
            }
            else
            {
                r[4].ud[0] = 0xb;
            }
            r[3].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
            DC_ELEMENT(CDngStatusData, limitZones, call.ram, r[3].uw[0] + 0x4229) = static_cast<uint8_t>(r[4].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1bf028:
            r[3].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bef84))
                return;
        }
        r[17] = {};
        goto L1bf0e4;
        for (;;)
        {
        L1bf040:
            if (call.callGuest(8, 0x1046f8, 0x1bf048)) // rand
                return;
        L1bf048:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x41800000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1bf07c)) // fptosi
                return;
        L1bf07c:
            r[16] = r[2];
            if (call.callGuest(8, 0x1046f8, 0x1bf088)) // rand
                return;
        L1bf088:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x42c80000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1bf0bc)) // fptosi
                return;
        L1bf0bc:
            r[3].ud[0] = sd(r[2].ud[0]) < 50 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[4].ud[0] = 0xa;
            }
            else
            {
                r[4].ud[0] = 0xb;
            }
            r[3].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
            DC_ELEMENT(CDngStatusData, limitZones, call.ram, r[3].uw[0] + 0x4242) = static_cast<uint8_t>(r[4].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1bf0e4:
            r[3].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bf040))
                return;
        }
        r[17] = {};
        goto L1bf1a0;
        for (;;)
        {
        L1bf0fc:
            if (call.callGuest(8, 0x1046f8, 0x1bf104)) // rand
                return;
        L1bf104:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x41800000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1bf138)) // fptosi
                return;
        L1bf138:
            r[16] = r[2];
            if (call.callGuest(8, 0x1046f8, 0x1bf144)) // rand
                return;
        L1bf144:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x42c80000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1bf178)) // fptosi
                return;
        L1bf178:
            r[3].ud[0] = sd(r[2].ud[0]) < 50 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[4].ud[0] = 0xa;
            }
            else
            {
                r[4].ud[0] = 0xb;
            }
            r[3].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
            DC_ELEMENT(CDngStatusData, limitZones, call.ram, r[3].uw[0] + 0x425b) = static_cast<uint8_t>(r[4].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1bf1a0:
            r[3].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bf0fc))
                return;
        }
        r[17] = {};
        goto L1bf25c;
        for (;;)
        {
        L1bf1b8:
            if (call.callGuest(8, 0x1046f8, 0x1bf1c0)) // rand
                return;
        L1bf1c0:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x41600000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1bf1f4)) // fptosi
                return;
        L1bf1f4:
            r[16] = r[2];
            if (call.callGuest(8, 0x1046f8, 0x1bf200)) // rand
                return;
        L1bf200:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x42c80000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1bf234)) // fptosi
                return;
        L1bf234:
            r[3].ud[0] = sd(r[2].ud[0]) < 50 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[4].ud[0] = 0xa;
            }
            else
            {
                r[4].ud[0] = 0xb;
            }
            r[3].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
            DC_ELEMENT(CDngStatusData, limitZones, call.ram, r[3].uw[0] + 0x4274) = static_cast<uint8_t>(r[4].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1bf25c:
            r[3].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bf1b8))
                return;
        }
        r[17] = {};
        goto L1bf318;
        for (;;)
        {
        L1bf274:
            if (call.callGuest(8, 0x1046f8, 0x1bf27c)) // rand
                return;
        L1bf27c:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x41b80000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1bf2b0)) // fptosi
                return;
        L1bf2b0:
            r[16] = r[2];
            if (call.callGuest(8, 0x1046f8, 0x1bf2bc)) // rand
                return;
        L1bf2bc:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x42c80000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1bf2f0)) // fptosi
                return;
        L1bf2f0:
            r[3].ud[0] = sd(r[2].ud[0]) < 50 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[4].ud[0] = 0xa;
            }
            else
            {
                r[4].ud[0] = 0xb;
            }
            r[3].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
            DC_ELEMENT(CDngStatusData, limitZones, call.ram, r[3].uw[0] + 0x428d) = static_cast<uint8_t>(r[4].uw[0]);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1bf318:
            r[3].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bf274))
                return;
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1bef60, 0x1bef8c, 0x1befc0, 0x1befcc, 0x1bf000, 0x1bef84, 0x1bf048, 0x1bf07c, 0x1bf088, 0x1bf0bc,
               0x1bf040, 0x1bf104, 0x1bf138, 0x1bf144, 0x1bf178, 0x1bf0fc, 0x1bf1c0, 0x1bf1f4, 0x1bf200, 0x1bf234,
               0x1bf1b8, 0x1bf27c, 0x1bf2b0, 0x1bf2bc, 0x1bf2f0, 0x1bf274);

    // int CDngStatusData::SearchItemIndexNo(int): an item's index in the bag, -1 if none.
    DC_ROUTINE(0x1bd940, "SearchItemIndexNo__14CDngStatusDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1bd964: goto L1bd964;
        case 0x1bd9b4: goto L1bd9b4;
        case 0x1bda08: goto L1bda08;
        case 0x1bda60: goto L1bda60;
        case 0x1bda54: goto L1bda54;
        default: break;
        }
        r[2].ud[0] = sd(r[5].ud[0]) < 132 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 257 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2] = {};
                goto L1bd984;
                for (;;)
                {
                L1bd964:
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotItems, call.ram, ((r[2].uw[0] << 1) + r[4].uw[0]) + 0x4362)));
                    if (r[3].ud[0] == r[5].ud[0])
                    {
                        goto L1bdab8;
                    }
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                L1bd984:
                    r[3].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1bd964))
                        return;
                }
            }
        }
        r[2].ud[0] = sd(r[5].ud[0]) < 132 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 257 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2] = {};
                goto L1bd9d4;
                for (;;)
                {
                L1bd9b4:
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, ((r[2].uw[0] << 1) + r[4].uw[0]) + 0x436e)));
                    if (r[3].ud[0] == r[5].ud[0])
                    {
                        goto L1bdab8;
                    }
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                L1bd9d4:
                    r[3].ud[0] = sd(r[2].ud[0]) < sd(static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, packSize, call.ram, r[4].uw[0])))) ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1bd9b4))
                        return;
                }
            }
        }
        r[2].ud[0] = sd(r[5].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 132 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2] = {};
                goto L1bda30;
                for (;;)
                {
                L1bda08:
                    r[1].ud[0] = sx(((r[2].uw[0] << 5) + r[4].uw[0]) + 0x10000u);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[1].uw[0] - 0x7b04)));
                    if (r[3].ud[0] == r[5].ud[0])
                    {
                        goto L1bdab8;
                    }
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                L1bda30:
                    r[3].ud[0] = sd(r[2].ud[0]) < 40 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1bda08))
                        return;
                }
            }
        }
        r[2].ud[0] = sd(r[5].ud[0]) < 257 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[7] = {};
            goto L1bdaa4;
            for (;;)
            {
            L1bda54:
                r[2] = {};
                goto L1bda94;
                for (;;)
                {
                L1bda60:
                    r[3].ud[0] = 0xaa8;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[3].uw[0]);
                    r[6].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = sx((((r[2].uw[0] << 5) - r[2].uw[0]) << 3) + r[6].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[3].uw[0] + 0x450c)));
                    if (r[3].ud[0] == r[5].ud[0])
                    {
                        goto L1bdab8;
                    }
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                L1bda94:
                    r[3].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1bda60))
                        return;
                }
                r[7].ud[0] = sx(r[7].uw[0] + 0x1);
            L1bdaa4:
                r[2].ud[0] = sd(r[7].ud[0]) < sd(static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[4].uw[0])))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1bda54))
                    return;
            }
        }
        r[2].ud[0] = sx(0xffffffff);
    L1bdab8:
        return;
    }
    DC_RESUMES(0x1bd940, 0x1bd964, 0x1bd9b4, 0x1bda08, 0x1bda60, 0x1bda54);

    // int CDngStatusData::CheckItemGet(int): whether an item fits in the bag.
    DC_ROUTINE(0x1bdd40, "CheckItemGet__14CDngStatusDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1bdd94: goto L1bdd94;
        case 0x1bddd8: goto L1bddd8;
        case 0x1bde58: goto L1bde58;
        default: break;
        }
        r[2] = {};
        r[3].ud[0] = sx(r[5].uw[0] - 0xe9);
        r[1].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = 0xee;
            if (r[5].ud[0] != r[3].ud[0])
                goto L1bdd6c;
        }
        r[2] = {};
        goto L1bdebc;
    L1bdd6c:
        r[3].ud[0] = sd(r[5].ud[0]) < 132 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 257 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[7] = {};
                r[6] = {};
                goto L1bddc0;
                for (;;)
                {
                L1bdd94:
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, ((r[6].uw[0] << 1) + r[4].uw[0]) + 0x436e)));
                    r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[3].ud[0]) < 257 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
                        }
                    }
                    r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                L1bddc0:
                    r[2].ud[0] = sd(r[6].ud[0]) < 100 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1bdd94))
                        return;
                }
                r[8] = {};
                goto L1bddfc;
                for (;;)
                {
                L1bddd8:
                    r[6].ud[0] = sx((r[8].uw[0] << 1) + r[4].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotItems, call.ram, r[6].uw[0] + 0x4362)));
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotCounts, call.ram, r[6].uw[0] + 0x4368)));
                        r[7].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
                    }
                    r[8].ud[0] = sx(r[8].uw[0] + 0x1);
                L1bddfc:
                    r[2].ud[0] = sd(r[8].ud[0]) < 3 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1bddd8))
                        return;
                }
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, packSize, call.ram, r[4].uw[0])));
                r[1].ud[0] = sd(r[7].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2] = {};
                    goto L1bde30;
                }
                r[2].ud[0] = 1;
                goto L1bdebc;
            }
        }
    L1bde30:
        r[3].ud[0] = sd(r[5].ud[0]) < 81 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[5].ud[0]) < 132 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[5] = {};
                r[6] = {};
                goto L1bde8c;
                for (;;)
                {
                L1bde58:
                    r[1].ud[0] = sx(((r[6].uw[0] << 5) + r[4].uw[0]) + 0x10000u);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[1].uw[0] - 0x7b04)));
                    r[2].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                        }
                    }
                    r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                L1bde8c:
                    r[2].ud[0] = sd(r[6].ud[0]) < 40 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1bde58))
                        return;
                }
                r[1].ud[0] = sd(r[5].ud[0]) < 40 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2] = {};
                    goto L1bdebc;
                }
                r[2].ud[0] = 2;
                goto L1bdebc;
            }
        }
    L1bdebc:
        return;
    }
    DC_RESUMES(0x1bdd40, 0x1bdd94, 0x1bddd8, 0x1bde58);

    // int CDngStatusData::GetItem(int, int): an item got: an item, weapon or attachment copied in (printed if none
    // fits).
    DC_ROUTINE(0x1be060, "GetItem__14CDngStatusDataFii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1be09c: goto L1be09c;
        case 0x1be10c: goto L1be10c;
        case 0x1be144: goto L1be144;
        case 0x1be19c: goto L1be19c;
        case 0x1be1b4: goto L1be1b4;
        case 0x1be0c0: goto L1be0c0;
        case 0x1be2a0: goto L1be2a0;
        case 0x1be2b0: goto L1be2b0;
        case 0x1be260: goto L1be260;
        case 0x1be344: goto L1be344;
        case 0x1be3b8: goto L1be3b8;
        case 0x1be3c8: goto L1be3c8;
        case 0x1be374: goto L1be374;
        default: break;
        }
        call.open(0x70, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[21] = r[6];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29bda0;
        if (call.callGuest(8, 0x104698, 0x1be09c)) // printf
            return;
    L1be09c:
        r[2].ud[0] = sd(r[16].ud[0]) < 132 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 257 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[18] = {};
                goto L1be230;
                for (;;)
                {
                L1be0c0:
                    r[20].ud[0] = sx(r[18].uw[0] << 1);
                    r[2].ud[0] = sx(r[20].uw[0] + r[17].uw[0]);
                    r[19].ud[0] = sx(r[2].uw[0] + 0x436e);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[2].uw[0] + 0x436e)));
                    r[1].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = 0xee;
                        if (r[16].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 1;
                            DC_FIELD(CDngStatusData, gotItemEE, call.ram, r[17].uw[0]) = r[2].uw[0];
                            r[2] = {};
                            goto L1be430;
                        }
                        r[5] = {};
                        r[3] = {};
                        goto L1be12c;
                        for (;;)
                        {
                        L1be10c:
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, ((r[3].uw[0] << 1) + r[17].uw[0]) + 0x436e)));
                            r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                            }
                            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                        L1be12c:
                            r[2].ud[0] = sd(r[3].ud[0]) < 103 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1be10c))
                                return;
                        }
                        r[6] = {};
                        goto L1be168;
                        for (;;)
                        {
                        L1be144:
                            r[4].ud[0] = sx((r[6].uw[0] << 1) + r[17].uw[0]);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotItems, call.ram, r[4].uw[0] + 0x4362)));
                            r[2].ud[0] = sx(0xffffffff);
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotCounts, call.ram, r[4].uw[0] + 0x4368)));
                                r[5].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                            }
                            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                        L1be168:
                            r[2].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1be144))
                                return;
                        }
                        r[3].ud[0] = sx(r[5].uw[0] + 0x1);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, packSize, call.ram, r[17].uw[0])));
                        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2].ud[0] = 1;
                            DC_FIELD(CDngStatusData, stockFull, call.ram, r[17].uw[0]) = r[2].uw[0];
                        }
                        r[4] = r[16];
                        if (call.callGuest(8, 0x2326c0, 0x1be19c)) // ItemDataToHaveCopy
                            return;
                    L1be19c:
                        r[3].ud[0] = sx(DC_FIELD(CDngStatusData, stockFull, call.ram, r[17].uw[0]));
                        if (r[3].ud[0] != 0)
                        {
                            r[5] = {};
                            goto L1be200;
                            for (;;)
                            {
                            L1be1b4:
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, packSize, call.ram, r[17].uw[0])));
                                r[3].ud[0] = sx(((r[3].uw[0] + r[5].uw[0]) << 1) + r[17].uw[0]);
                                r[6].ud[0] = sx(r[3].uw[0] + 0x436e);
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[3].uw[0] + 0x436e)));
                                r[3].ud[0] = sx(0xffffffff);
                                if (r[4].ud[0] == r[3].ud[0])
                                {
                                    DC_ELEMENT(CDngStatusData, items, call.ram, r[6].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, packSize, call.ram, r[17].uw[0])));
                                    r[3].ud[0] = sx(((r[3].uw[0] + r[5].uw[0]) << 1) + r[17].uw[0]);
                                    DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[3].uw[0] + 0x443c) = static_cast<uint16_t>(r[2].uw[0]);
                                    r[2] = r[18];
                                    goto L1be430;
                                }
                                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                            L1be200:
                                r[3].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
                                if (r[3].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x1be1b4))
                                    return;
                            }
                        }
                        else
                        {
                            DC_ELEMENT(CDngStatusData, items, call.ram, r[19].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
                            r[3].ud[0] = sx(r[20].uw[0] + r[17].uw[0]);
                            DC_ELEMENT(CDngStatusData, itemCounts, call.ram, r[3].uw[0] + 0x443c) = static_cast<uint16_t>(r[2].uw[0]);
                        }
                        r[2] = r[18];
                        goto L1be430;
                    }
                    r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                L1be230:
                    r[2].ud[0] = sd(r[18].ud[0]) < 103 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1be0c0))
                        return;
                }
            }
        }
        r[2].ud[0] = sd(r[16].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 132 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[18] = {};
                goto L1be318;
                for (;;)
                {
                L1be260:
                    r[3].ud[0] = sx((((r[18].uw[0] << 5) + r[17].uw[0]) + 0x504) + 0x7ff8);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[3].uw[0])));
                    r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        DC_MEMBER(AttachList, itemId, call.ram, r[3].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
                        r[6].ud[0] = static_cast<uint64_t>(sd(r[21].ud[0] << 48) >> 48);
                        r[4] = r[16];
                        r[5] = r[18];
                        r[7] = {};
                        if (call.callGuest(8, 0x225f50, 0x1be2a0)) // SetAttachMentValue
                            return;
                    L1be2a0:
                        r[4] = {};
                        r[5] = {};
                        goto L1be2e4;
                        for (;;)
                        {
                        L1be2b0:
                            r[1].ud[0] = sx(((r[5].uw[0] << 5) + r[17].uw[0]) + 0x10000u);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(AttachList, itemId, call.ram, r[1].uw[0] - 0x7b04)));
                            r[2].ud[0] = sd(r[3].ud[0]) < 81 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                            {
                                r[1].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                                }
                            }
                            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                        L1be2e4:
                            r[2].ud[0] = sd(r[5].ud[0]) < 43 ? 1 : 0;
                            if (r[2].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x1be2b0))
                                return;
                        }
                        r[1].ud[0] = sd(r[4].ud[0]) < 41 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(DC_FIELD(CDngStatusData, stockFull, call.ram, r[17].uw[0]) + 0x1);
                            DC_FIELD(CDngStatusData, stockFull, call.ram, r[17].uw[0]) = r[2].uw[0];
                        }
                        r[2] = r[18];
                        goto L1be430;
                    }
                    r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                L1be318:
                    r[2].ud[0] = sd(r[18].ud[0]) < 43 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1be260))
                        return;
                }
            }
        }
        r[2].ud[0] = sd(r[16].ud[0]) < 257 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29bdc0;
            r[5] = r[16];
            if (call.callGuest(8, 0x104698, 0x1be344)) // printf
                return;
        L1be344:
            r[3].ud[0] = sx(((((r[16].uw[0] << 3) + r[16].uw[0]) << 1) + r[16].uw[0]) << 2);
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = sx(0x275a7eu + r[3].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
            r[18] = {};
            goto L1be420;
            for (;;)
            {
            L1be374:
                r[2].ud[0] = 0xaa8;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                r[19].ud[0] = sx(r[3].uw[0] + 0x450c);
                r[5].ud[0] = sx(((r[18].uw[0] << 5) - r[18].uw[0]) << 3);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[19].uw[0] + r[5].uw[0])));
                r[1].ud[0] = sd(r[2].ud[0]) < 257 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                    r[4] = r[16];
                    r[5].ud[0] = sx(r[2].uw[0] + 0x450c);
                    if (call.callGuest(8, 0x232490, 0x1be3b8)) // WepDataListToHaveCopy
                        return;
                L1be3b8:
                    r[3] = {};
                    r[4] = {};
                    goto L1be3f0;
                    for (;;)
                    {
                    L1be3c8:
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[19].uw[0] + (((r[4].uw[0] << 5) - r[4].uw[0]) << 3))));
                        r[2].ud[0] = sd(r[2].ud[0]) < 257 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                        }
                        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                    L1be3f0:
                        r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1be3c8))
                            return;
                    }
                    r[2].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 1;
                        DC_FIELD(CDngStatusData, stockFull, call.ram, r[17].uw[0]) = r[2].uw[0];
                    }
                    r[2] = r[18];
                    goto L1be430;
                }
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1be420:
                r[2].ud[0] = sd(r[18].ud[0]) < 11 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1be374))
                    return;
            }
        }
        r[2].ud[0] = sx(0xffffffff);
    L1be430:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1be060, 0x1be09c, 0x1be10c, 0x1be144, 0x1be19c, 0x1be1b4, 0x1be0c0, 0x1be2a0, 0x1be2b0, 0x1be260,
               0x1be344, 0x1be3b8, 0x1be3c8, 0x1be374);

    // void CDngStatusData::LostGateKey(): the gate key taken away.
    DC_ROUTINE(0x1bdbc0, "LostGateKey__14CDngStatusDataFv", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1bdbcc: goto L1bdbcc;
        default: break;
        }
        r[3] = {};
        goto L1bdcd8;
        for (;;)
        {
        L1bdbcc:
            r[6].ud[0] = sx((r[3].uw[0] << 1) + r[4].uw[0]);
            r[5].ud[0] = sx(r[6].uw[0] + 0x436e);
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[6].uw[0] + 0x436e)));
            r[6].ud[0] = 0xc3;
            if (r[7].ud[0] == r[6].ud[0])
            {
                r[6].ud[0] = sx(0xffffffff);
                DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0])));
            r[6].ud[0] = 0xc4;
            if (r[7].ud[0] == r[6].ud[0])
            {
                r[6].ud[0] = sx(0xffffffff);
                DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0])));
            r[6].ud[0] = 0xc6;
            if (r[7].ud[0] == r[6].ud[0])
            {
                r[6].ud[0] = sx(0xffffffff);
                DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0])));
            r[6].ud[0] = 0xc9;
            if (r[7].ud[0] == r[6].ud[0])
            {
                r[6].ud[0] = sx(0xffffffff);
                DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0])));
            r[6].ud[0] = 0xca;
            if (r[7].ud[0] == r[6].ud[0])
            {
                r[6].ud[0] = sx(0xffffffff);
                DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0])));
            r[6].ud[0] = 0xcb;
            if (r[7].ud[0] == r[6].ud[0])
            {
                r[6].ud[0] = sx(0xffffffff);
                DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0])));
            r[6].ud[0] = 0xcc;
            if (r[7].ud[0] == r[6].ud[0])
            {
                r[6].ud[0] = sx(0xffffffff);
                DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0])));
            r[6].ud[0] = 0xcd;
            if (r[7].ud[0] == r[6].ud[0])
            {
                r[6].ud[0] = sx(0xffffffff);
                DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0])));
            r[6].ud[0] = 0xce;
            if (r[7].ud[0] == r[6].ud[0])
            {
                r[6].ud[0] = sx(0xffffffff);
                DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
            }
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0])));
            r[6].ud[0] = sd(r[7].ud[0]) < 216 ? 1 : 0;
            if (r[6].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[7].ud[0]) < 223 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[6].ud[0] = sx(0xffffffff);
                    DC_ELEMENT(CDngStatusData, items, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
                }
            }
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1bdcd8:
            r[5].ud[0] = sd(r[3].ud[0]) < 103 ? 1 : 0;
            if (r[5].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bdbcc))
                return;
        }
        return;
    }
    DC_RESUMES(0x1bdbc0, 0x1bdbcc);

    // void CDngStatusData::GetAtraData(int, int, int): a floor's Atla data.
    DC_ROUTINE(0x1bf950, "GetAtraData__14CDngStatusDataFiii", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1bf968: goto L1bf968;
        case 0x1bfa0c: goto L1bfa0c;
        default: break;
        }
        r[1].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[9] = {};
            goto L1bf9f4;
            for (;;)
            {
            L1bf968:
                r[3].ud[0] = sx((r[9].uw[0] << 2) + ((r[6].uw[0] << 5) + ((((r[5].uw[0] << 2) + r[5].uw[0]) << 8) + r[4].uw[0])));
                r[8].ud[0] = sx(r[3].uw[0] + 0x278);
                r[3].ud[0] = sx(DC_ELEMENT(CDngStatusData, atlaSlots, call.ram, r[3].uw[0] + 0x278));
                if (r[3].ud[0] == r[7].ud[0])
                {
                    DC_ELEMENT(CDngStatusData, atlaSlots, call.ram, r[8].uw[0]) = 0xfffffffd;
                    r[5].ud[0] = sx((r[5].uw[0] << 4) - r[5].uw[0]);
                    r[4].ud[0] = sx((((r[7].uw[0] << 1) + r[7].uw[0]) << 2) + (((r[5].uw[0] + (r[5].uw[0] << 2)) << 4) + r[4].uw[0]));
                    DC_MEMBER(AtlaKind, left, call.ram, r[4].uw[0] + 0x2080) = DC_MEMBER(AtlaKind, left, call.ram, r[4].uw[0] + 0x2080) - 0x1;
                    r[3].ud[0] = sx(DC_MEMBER(AtlaKind, left, call.ram, r[4].uw[0] + 0x2080));
                    if (r[3].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(0xffffffff);
                        DC_MEMBER(AtlaKind, id, call.ram, r[4].uw[0] + 0x2078) = r[3].uw[0];
                    }
                    goto L1bfaa8;
                }
                r[9].ud[0] = sx(r[9].uw[0] + 0x1);
            L1bf9f4:
                r[3].ud[0] = sd(r[9].ud[0]) < 8 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1bf968))
                    return;
            }
            r[9] = {};
            goto L1bfa9c;
        L1bfa0c:
            r[3].ud[0] = sx((r[9].uw[0] << 2) + ((r[6].uw[0] << 5) + ((((r[5].uw[0] << 2) + r[5].uw[0]) << 8) + r[4].uw[0])));
            r[10].ud[0] = sx(r[3].uw[0] + 0x278);
            r[8].ud[0] = sx(DC_ELEMENT(CDngStatusData, atlaSlots, call.ram, r[3].uw[0] + 0x278));
            r[3].ud[0] = sx(0xfffffffe);
            if (r[8].ud[0] != r[3].ud[0])
                goto L1bfa98;
            DC_ELEMENT(CDngStatusData, atlaSlots, call.ram, r[10].uw[0]) = 0xfffffffd;
            r[5].ud[0] = sx((r[5].uw[0] << 4) - r[5].uw[0]);
            r[4].ud[0] = sx((((r[7].uw[0] << 1) + r[7].uw[0]) << 2) + (((r[5].uw[0] + (r[5].uw[0] << 2)) << 4) + r[4].uw[0]));
            DC_MEMBER(AtlaKind, left, call.ram, r[4].uw[0] + 0x2080) = DC_MEMBER(AtlaKind, left, call.ram, r[4].uw[0] + 0x2080) - 0x1;
            r[3].ud[0] = sx(DC_MEMBER(AtlaKind, left, call.ram, r[4].uw[0] + 0x2080));
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sx(0xffffffff);
                DC_MEMBER(AtlaKind, id, call.ram, r[4].uw[0] + 0x2078) = r[3].uw[0];
                goto L1bfaa8;
            L1bfa98:
                r[9].ud[0] = sx(r[9].uw[0] + 0x1);
            L1bfa9c:
                r[3].ud[0] = sd(r[9].ud[0]) < 8 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1bfa0c))
                        return;
                    goto L1bfa0c;
                }
            }
        }
    L1bfaa8:
        return;
    }
    DC_RESUMES(0x1bf950, 0x1bf968, 0x1bfa0c);

    // void CUserStatus::Init(): a character's status set up, its event flags cleared.
    DC_ROUTINE(0x1bede0, "Init__11CUserStatusFv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bedfc: goto L1bedfc;
        case 0x1bee54: goto L1bee54;
        case 0x1bee60: goto L1bee60;
        case 0x1bee90: goto L1bee90;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3] = {};
        goto L1bee14;
        for (;;)
        {
        L1bedfc:
            r[2].ud[0] = sx((r[3].uw[0] << 2) + r[16].uw[0]);
            r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
            DC_ELEMENT(CDngStatusData, thirst, call.ram, r[1].uw[0] - 0x7510) = 0;
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1bee14:
            r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bedfc))
                return;
        }
        r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
        DC_MEMBER(CDngStatusData, word8B08, call.ram, r[1].uw[0] - 0x74f8) = 0;
        r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
        DC_MEMBER(CDngStatusData, pickUpShown, call.ram, r[1].uw[0] - 0x74f4) = 0;
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
        DC_MEMBER(CDngStatusData, limitZone, call.ram, r[1].uw[0] - 0x74f0) = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x1bdb20, 0x1bee54)) // CUserStatus::ClearEventFlag
            return;
    L1bee54:
        r[4] = {};
        goto L1bee78;
        for (;;)
        {
        L1bee60:
            r[3].ud[0] = sx((r[4].uw[0] << 1) + r[16].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[1].uw[0] - 0x7598) = static_cast<uint16_t>(0);
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1bee78:
            r[3].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bee60))
                return;
        }
        r[4] = {};
        goto L1beec8;
        for (;;)
        {
        L1bee90:
            r[3].ud[0] = sx((r[4].uw[0] << 2) + r[16].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CDngStatusData, userWords8A8C, call.ram, r[1].uw[0] - 0x7574) = 0;
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CDngStatusData, userWords8A74, call.ram, r[1].uw[0] - 0x758c) = 0;
            r[3].ud[0] = sx((r[4].uw[0] << 1) + r[16].uw[0]);
            r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
            DC_ELEMENT(CDngStatusData, waterSteps, call.ram, r[1].uw[0] - 0x751e) = static_cast<uint16_t>(0);
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1beec8:
            r[3].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1bee90))
                return;
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1bede0, 0x1bedfc, 0x1bee54, 0x1bee60, 0x1bee90);

    // void CUserStatus::Step(int): a character's frame: its life and thirst over time (AddNowLife).
    DC_ROUTINE(0x1bea50, "Step__11CUserStatusFi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bec38: goto L1bec38;
        case 0x1bec44: goto L1bec44;
        case 0x1bed24: goto L1bed24;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[3].ud[0] = sx(DC_MEMBER(CDngStatusData, pickUpShown, call.ram, r[1].uw[0] - 0x74f4));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[16].uw[0])));
            f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7d64), bozo::ps2f::fromInt(r[3].uw[0]));
            f[0] = gpWord(call, -0x7d4c);
            f[2] = bozo::fmul(call.ctx, f[0], bozo::fadd(call.ctx, 0x3f800000u, f[1]));
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(CDngStatusData, word8B08, call.ram, r[1].uw[0] - 0x74f8));
            if (r[3].ud[0] == 0)
            {
                if (r[5].ud[0] == 0)
                {
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[16].uw[0])));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[16].uw[0]);
                    r[6].ud[0] = sx(r[3].uw[0] + 0x4304);
                    f[1] = DC_ELEMENT(CDngStatusData, water, call.ram, r[3].uw[0] + 0x4304);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1beaf8;
                    }
                    DC_ELEMENT(CDngStatusData, water, call.ram, r[6].uw[0]) = 0;
                    goto L1beb9c;
                L1beaf8:
                    r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
                    r[4].ud[0] = sx(DC_MEMBER(CDngStatusData, limitZone, call.ram, r[1].uw[0] - 0x74f0));
                    r[3].ud[0] = 0xb;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[3].ud[0] = 0x40a00000;
                        f[0] = r[3].uw[0];
                        f[2] = bozo::fmul(call.ctx, f[0], f[2]);
                    }
                    r[3].ud[0] = sx(world().nowWeaponHave);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[3].uw[0])));
                    r[3].ud[0] = r[4].ud[0] & 0x8;
                    if (r[3].ud[0] != 0)
                    {
                        f[0] = gpWord(call, -0x7e00);
                        f[2] = bozo::fmul(call.ctx, f[2], f[0]);
                    }
                    r[3].ud[0] = r[4].ud[0] & 0x10;
                    if (r[3].ud[0] != 0)
                    {
                        r[3].ud[0] = 0x40000000;
                        f[0] = r[3].uw[0];
                        f[2] = bozo::fmul(call.ctx, f[2], f[0]);
                    }
                    if (r[5].ud[0] == 0)
                    {
                        f[0] = bozo::fsub(call.ctx, DC_ELEMENT(CDngStatusData, water, call.ram, r[6].uw[0]), f[2]);
                        DC_ELEMENT(CDngStatusData, water, call.ram, r[6].uw[0]) = f[0];
                    }
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[16].uw[0])));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[16].uw[0]);
                    r[4].ud[0] = sx(r[3].uw[0] + 0x4304);
                    f[1] = DC_ELEMENT(CDngStatusData, water, call.ram, r[3].uw[0] + 0x4304);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1beb9c;
                    }
                    DC_ELEMENT(CDngStatusData, water, call.ram, r[4].uw[0]) = 0;
                L1beb9c:
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[16].uw[0])));
                    r[3].ud[0] = sx((r[3].uw[0] << 2) + r[16].uw[0]);
                    f[1] = DC_ELEMENT(CDngStatusData, water, call.ram, r[3].uw[0] + 0x4304);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1bebe4;
                    }
                    r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                    f[1] = DC_ELEMENT(CDngStatusData, thirst, call.ram, r[1].uw[0] - 0x7510);
                    f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7d48));
                    r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                    DC_ELEMENT(CDngStatusData, thirst, call.ram, r[1].uw[0] - 0x7510) = f[0];
                L1bebe4:
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[16].uw[0])));
                    r[4].ud[0] = sx((((r[3].uw[0] << 2) + r[16].uw[0]) + 0xaf8) + 0x7ff8);
                    f[1] = DC_ELEMENT(CDngStatusData, thirst, call.ram, r[4].uw[0]);
                    r[3].ud[0] = 0x3f800000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1bec38;
                    }
                    DC_ELEMENT(CDngStatusData, thirst, call.ram, r[4].uw[0]) = 0;
                    r[2].ud[0] = 0x41200000;
                    f[12] = r[2].uw[0];
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[16].uw[0])));
                    r[4] = r[16];
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1be710, 0x1bec38)) // CUserStatus::AddNowLife
                        return;
                }
            }
        L1bec38:
            r[6] = {};
            goto L1bed0c;
            for (;;)
            {
            L1bec44:
                r[8].ud[0] = sx(r[6].uw[0] << 1);
                r[5].ud[0] = sx(r[8].uw[0] + r[16].uw[0]);
                r[7].ud[0] = sx((r[5].uw[0] + 0xaea) + 0x7ff8);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, waterSteps, call.ram, r[7].uw[0])));
                if (r[4].ud[0] != 0)
                {
                    r[3].ud[0] = sx((r[6].uw[0] << 2) + r[16].uw[0]);
                    r[9].ud[0] = sx(r[3].uw[0] + 0x4304);
                    f[1] = DC_ELEMENT(CDngStatusData, water, call.ram, r[3].uw[0] + 0x4304);
                    f[0] = bozo::fadd(call.ctx, f[1], bozo::ps2f::fromInt(r[4].uw[0]));
                    DC_ELEMENT(CDngStatusData, water, call.ram, r[3].uw[0] + 0x4304) = f[0];
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, waterSteps, call.ram, r[7].uw[0])));
                    if (sd(r[3].ud[0]) < 0)
                    {
                        r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextWater, call.ram, r[1].uw[0] - 0x752a)));
                        f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
                        f[0] = DC_ELEMENT(CDngStatusData, water, call.ram, r[9].uw[0]);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1becc4;
                        }
                        DC_ELEMENT(CDngStatusData, water, call.ram, r[9].uw[0]) = f[1];
                        DC_ELEMENT(CDngStatusData, waterSteps, call.ram, r[7].uw[0]) = static_cast<uint16_t>(0);
                    }
                L1becc4:
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, waterSteps, call.ram, r[7].uw[0])));
                    if (sd(r[3].ud[0]) > 0)
                    {
                        r[1].ud[0] = sx((r[8].uw[0] + r[16].uw[0]) + 0x10000u);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextWater, call.ram, r[1].uw[0] - 0x752a)));
                        f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
                        f[0] = DC_ELEMENT(CDngStatusData, water, call.ram, r[9].uw[0]);
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[1]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1bed08;
                        }
                        DC_ELEMENT(CDngStatusData, water, call.ram, r[9].uw[0]) = f[1];
                        DC_ELEMENT(CDngStatusData, waterSteps, call.ram, r[7].uw[0]) = static_cast<uint16_t>(0);
                    }
                }
            L1bed08:
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L1bed0c:
                r[3].ud[0] = sd(r[6].ud[0]) < 6 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1bec44))
                    return;
            }
            r[6] = {};
            goto L1bedb8;
            for (;;)
            {
            L1bed24:
                r[7].ud[0] = sx(r[6].uw[0] << 1);
                r[5].ud[0] = sx(r[7].uw[0] + r[16].uw[0]);
                r[8].ud[0] = sx((r[5].uw[0] + 0xa70) + 0x7ff8);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[8].uw[0])));
                if (r[4].ud[0] != 0)
                {
                    r[9].ud[0] = sx(r[5].uw[0] + 0x12);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[5].uw[0] + 0x12)));
                    DC_ELEMENT(CDngStatusData, hp, call.ram, r[5].uw[0] + 0x12) = static_cast<uint16_t>(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[8].uw[0])));
                    if (sd(r[3].ud[0]) < 0)
                    {
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[9].uw[0])));
                        r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[1].uw[0] - 0x75a4)));
                        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            DC_ELEMENT(CDngStatusData, hp, call.ram, r[9].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                            DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[8].uw[0]) = static_cast<uint16_t>(0);
                        }
                    }
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[8].uw[0])));
                    if (sd(r[3].ud[0]) > 0)
                    {
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[9].uw[0])));
                        r[1].ud[0] = sx((r[7].uw[0] + r[16].uw[0]) + 0x10000u);
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[1].uw[0] - 0x75a4)));
                        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                        if (r[3].ud[0] == 0)
                        {
                            DC_ELEMENT(CDngStatusData, hp, call.ram, r[9].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
                            DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[8].uw[0]) = static_cast<uint16_t>(0);
                        }
                    }
                }
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L1bedb8:
                r[3].ud[0] = sd(r[6].ud[0]) < 6 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1bed24))
                    return;
            }
        }
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1bea50, 0x1bec38, 0x1bec44, 0x1bed24);

    // void CUserStatus::AddNowLife(int, short, float): life added or taken.
    DC_ROUTINE(0x1be710, "AddNowLife__11CUserStatusFisf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1be830: goto L1be830;
        default: break;
        }
        call.open(0x40, saves);
        r[8].ud[0] = sx(r[5].uw[0] << 1);
        r[7].ud[0] = sx(r[8].uw[0] + r[4].uw[0]);
        r[16].ud[0] = sx((r[7].uw[0] + 0xa70) + 0x7ff8);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[16].uw[0])));
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = sx(r[7].uw[0] + 0x10000u);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[1].uw[0] - 0x75a4)));
            DC_ELEMENT(CDngStatusData, hp, call.ram, r[7].uw[0] + 0x12) = static_cast<uint16_t>(r[3].uw[0]);
            DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        }
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[12]);
            call.leaveCondition(c);
            if (!c)
                goto L1be7b4;
        }
        r[5].ud[0] = sx(r[8].uw[0] + r[4].uw[0]);
        r[7].ud[0] = sx(r[5].uw[0] + 0x12);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[5].uw[0] + 0x12)));
        DC_ELEMENT(CDngStatusData, hp, call.ram, r[5].uw[0] + 0x12) = static_cast<uint16_t>(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[5].uw[0] + 0x12)));
        if (sd(r[3].ud[0]) <= 0)
        {
            DC_ELEMENT(CDngStatusData, hp, call.ram, r[7].uw[0]) = static_cast<uint16_t>(0);
        }
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[7].uw[0])));
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hpMax, call.ram, (r[8].uw[0] + r[4].uw[0]) + 0x6)));
        r[3].ud[0] = sd(r[5].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            DC_ELEMENT(CDngStatusData, hp, call.ram, r[7].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
            goto L1be86c;
        L1be7b4:
            r[3].ud[0] = sx(r[8].uw[0] + r[4].uw[0]);
            r[18].ud[0] = sx(r[3].uw[0] + 0x12);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[3].uw[0] + 0x12)));
            r[17].ud[0] = sx((r[3].uw[0] + 0xa64) + 0x7ff8);
            DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0] + r[6].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[17].uw[0])));
            if (sd(r[2].ud[0]) <= 0)
            {
                DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[17].uw[0]) = static_cast<uint16_t>(0);
            }
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[17].uw[0])));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hpMax, call.ram, (r[8].uw[0] + r[4].uw[0]) + 0x6)));
            r[2].ud[0] = sd(r[6].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[17].uw[0])));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[18].uw[0])));
            f[1] = bozo::ps2f::fromInt(r[3].uw[0] - r[2].uw[0]);
            r[2].ud[0] = 0x42c80000;
            f[0] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
            f[12] = bozo::fmul(call.ctx, f[12], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1be830)) // fptosi
                return;
        L1be830:
            DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[16].uw[0])));
            if (r[3].ud[0] == 0)
            {
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[17].uw[0])));
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[18].uw[0])));
                r[3].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
                if (sd(r[3].ud[0]) < 0)
                {
                    r[3].ud[0] = sx(0xffffffff);
                    DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                    goto L1be86c;
                }
                r[3].ud[0] = 1;
                DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            }
        }
    L1be86c:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1be710, 0x1be830);

    // void CUserStatus::SetNextLife(int, short, float): the life to reach set.
    DC_ROUTINE(0x1be900, "SetNextLife__11CUserStatusFisf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1be9ec: goto L1be9ec;
        default: break;
        }
        call.open(0x40, saves);
        r[9].ud[0] = sx(r[5].uw[0] << 1);
        r[7].ud[0] = sx(r[9].uw[0] + r[4].uw[0]);
        r[16].ud[0] = sx((r[7].uw[0] + 0xa70) + 0x7ff8);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[16].uw[0])));
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = sx(r[7].uw[0] + 0x10000u);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[1].uw[0] - 0x75a4)));
            DC_ELEMENT(CDngStatusData, hp, call.ram, r[7].uw[0] + 0x12) = static_cast<uint16_t>(r[3].uw[0]);
            DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        }
        r[3].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0] << 48) >> 48);
        if (sd(r[3].ud[0]) <= 0)
        {
            r[6] = {};
        }
        r[8].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0] << 48) >> 48);
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hpMax, call.ram, (r[9].uw[0] + r[4].uw[0]) + 0x6)));
        r[3].ud[0] = sd(r[8].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[6].ud[0] = static_cast<uint64_t>(sd(r[7].ud[0] << 48) >> 48);
        }
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[12]);
            call.leaveCondition(c);
            if (!c)
                goto L1be9a4;
        }
        r[3].ud[0] = sx(r[9].uw[0] + r[4].uw[0]);
        DC_ELEMENT(CDngStatusData, hp, call.ram, r[3].uw[0] + 0x12) = static_cast<uint16_t>(r[6].uw[0]);
        goto L1bea28;
    L1be9a4:
        r[2].ud[0] = sx(r[9].uw[0] + r[4].uw[0]);
        r[17].ud[0] = sx((r[2].uw[0] + 0xa64) + 0x7ff8);
        DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] + 0x12);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[2].uw[0] + 0x12)));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[17].uw[0])));
        f[1] = bozo::ps2f::fromInt(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[12], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1be9ec)) // fptosi
            return;
    L1be9ec:
        DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[16].uw[0])));
        if (r[3].ud[0] == 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextLife, call.ram, r[17].uw[0])));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[18].uw[0])));
            r[3].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
            if (sd(r[3].ud[0]) < 0)
            {
                r[3].ud[0] = sx(0xffffffff);
                DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                goto L1bea28;
            }
            r[3].ud[0] = 1;
            DC_ELEMENT(CDngStatusData, lifeSteps, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
    L1bea28:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1be900, 0x1be9ec);

    // void CUserStatus::AddDrink(int, short, float): water drunk.
    DC_ROUTINE(0x1be510, "AddDrink__11CUserStatusFisf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1be604: goto L1be604;
        case 0x1be654: goto L1be654;
        case 0x1be68c: goto L1be68c;
        default: break;
        }
        call.open(0x70, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[20] = r[4];
        f[20] = f[12];
        r[16].ud[0] = sx(r[5].uw[0] << 1);
        r[7].ud[0] = sx(r[16].uw[0] + r[4].uw[0]);
        r[17].ud[0] = sx((r[7].uw[0] + 0xaea) + 0x7ff8);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, waterSteps, call.ram, r[17].uw[0])));
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = sx(r[7].uw[0] + 0x10000u);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextWater, call.ram, r[1].uw[0] - 0x752a)));
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            r[3].ud[0] = sx((r[5].uw[0] << 2) + r[20].uw[0]);
            DC_ELEMENT(CDngStatusData, water, call.ram, r[3].uw[0] + 0x4304) = f[0];
            DC_ELEMENT(CDngStatusData, waterSteps, call.ram, r[17].uw[0]) = static_cast<uint16_t>(0);
        }
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L1be5dc;
        }
        r[3].ud[0] = sx((r[5].uw[0] << 2) + r[20].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + 0x4304);
        DC_ELEMENT(CDngStatusData, water, call.ram, r[3].uw[0] + 0x4304) = bozo::fadd(call.ctx, DC_ELEMENT(CDngStatusData, water, call.ram, r[3].uw[0] + 0x4304), bozo::ps2f::fromInt(r[6].uw[0]));
        f[1] = DC_ELEMENT(CDngStatusData, waterMax, call.ram, r[3].uw[0] + 0x42ec);
        f[0] = DC_ELEMENT(CDngStatusData, water, call.ram, r[3].uw[0] + 0x4304);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L1be6e4;
        }
        DC_ELEMENT(CDngStatusData, water, call.ram, r[4].uw[0]) = f[1];
        goto L1be6e4;
    L1be5dc:
        r[18].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
        r[19].ud[0] = sx(r[2].uw[0] + 0x4304);
        f[1] = DC_ELEMENT(CDngStatusData, water, call.ram, r[2].uw[0] + 0x4304);
        f[0] = bozo::ps2f::fromInt(r[6].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1be604)) // fptosi
            return;
    L1be604:
        r[3].ud[0] = sx(r[16].uw[0] + r[20].uw[0]);
        r[16].ud[0] = sx((r[3].uw[0] + 0xade) + 0x7ff8);
        DC_ELEMENT(CDngStatusData, nextWater, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextWater, call.ram, r[16].uw[0])));
        if (sd(r[2].ud[0]) <= 0)
        {
            DC_ELEMENT(CDngStatusData, nextWater, call.ram, r[16].uw[0]) = static_cast<uint16_t>(0);
        }
        f[12] = DC_ELEMENT(CDngStatusData, waterMax, call.ram, (r[18].uw[0] + r[20].uw[0]) + 0x42ec);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextWater, call.ram, r[16].uw[0])));
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[12]);
            call.leaveCondition(c);
            if (c)
                goto L1be658;
        }
        if (call.callGuest(8, 0x1110b0, 0x1be654)) // fptosi
            return;
    L1be654:
        DC_ELEMENT(CDngStatusData, nextWater, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
    L1be658:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextWater, call.ram, r[16].uw[0])));
        f[1] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[2].uw[0]), DC_ELEMENT(CDngStatusData, water, call.ram, r[19].uw[0]));
        r[2].ud[0] = 0x42c80000;
        f[0] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[20], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1be68c)) // fptosi
            return;
    L1be68c:
        DC_ELEMENT(CDngStatusData, waterSteps, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, waterSteps, call.ram, r[17].uw[0])));
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, nextWater, call.ram, r[16].uw[0])));
            f[1] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[3].uw[0]), DC_ELEMENT(CDngStatusData, water, call.ram, r[19].uw[0]));
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1be6dc;
            }
            r[3].ud[0] = sx(0xffffffff);
            DC_ELEMENT(CDngStatusData, waterSteps, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            goto L1be6e4;
        L1be6dc:
            r[3].ud[0] = 1;
            DC_ELEMENT(CDngStatusData, waterSteps, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
    L1be6e4:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1be510, 0x1be604, 0x1be654, 0x1be68c);

    // void CDngMessageMan::LimmitZone(): the restriction zone's message by the dungeon's status (UserStatus, gp -
    // 0x6388: the CDngStatusData in the save data).
    DC_ROUTINE(0x1b5b90, "LimmitZone__14CDngMessageManFv", leaf, none)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = sx(world().dunStatus + 0x10000u);
        r[3].ud[0] = sx(DC_MEMBER(CDngStatusData, limitZone, call.ram, r[1].uw[0] - 0x74f0));
        if (sd(r[3].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                DC_FIELD(CDngMessageMan, messageId, call.ram, r[4].uw[0]) = 0xb;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, world().dunStatus)));
                r[3].ud[0] = sx(r[3].uw[0] + 0x32);
                DC_FIELD(CDngMessageMan, itemName1, call.ram, r[4].uw[0]) = r[3].uw[0];
            }
        }
        r[1].ud[0] = sx(world().dunStatus + 0x10000u);
        r[5].ud[0] = sx(DC_MEMBER(CDngStatusData, limitZone, call.ram, r[1].uw[0] - 0x74f0));
        r[3].ud[0] = 0xa;
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0xd;
            DC_FIELD(CDngMessageMan, messageId, call.ram, r[4].uw[0]) = r[3].uw[0];
        }
        r[1].ud[0] = sx(world().dunStatus + 0x10000u);
        r[5].ud[0] = sx(DC_MEMBER(CDngStatusData, limitZone, call.ram, r[1].uw[0] - 0x74f0));
        r[3].ud[0] = 0xb;
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0xe;
            DC_FIELD(CDngMessageMan, messageId, call.ram, r[4].uw[0]) = r[3].uw[0];
        }
        r[3].ud[0] = 0xf0;
        DC_FIELD(CDngMessageMan, framesLeft, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CDngMessageMan, altWindow, call.ram, r[4].uw[0]) = 0;
        return;
    }

    // void getAtraToSaveData(int, int, CSaveData *, int, int): a floor's Atlas given to the save data (AtraPartsGet,
    // AtraChipGet).
    DC_ROUTINE(0x1b7470, "getAtraToSaveData__FiiP9CSaveDataii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b74b4: goto L1b74b4;
        case 0x1b74d4: goto L1b74d4;
        case 0x1b74f0: goto L1b74f0;
        case 0x1b7508: goto L1b7508;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29bc70;
        r[5] = r[20];
        if (call.callGuest(8, 0x104698, 0x1b74b4)) // printf
            return;
    L1b74b4:
        r[1].ud[0] = sd(r[20].ud[0]) < 40 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4] = r[18];
            r[5] = r[17];
            r[6] = r[20];
            if (call.callGuest(8, 0x158660, 0x1b74d4)) // CSaveData::AtraPartsGet
                return;
        L1b74d4:
        }
        else
        {
            r[6].ud[0] = sx(r[20].uw[0] - 0x28);
            r[4] = r[18];
            r[5] = r[17];
            if (call.callGuest(8, 0x158760, 0x1b74f0)) // CSaveData::AtraChipGet
                return;
        }
    L1b74f0:
        r[4].ud[0] = sx(world().dunStatus);
        r[5] = r[17];
        r[6] = r[16];
        r[7] = r[19];
        if (call.callGuest(8, 0x1bf950, 0x1b7508)) // CDngStatusData::GetAtraData
            return;
    L1b7508:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1b7470, 0x1b74b4, 0x1b74d4, 0x1b74f0, 0x1b7508);

    // void BtAtraListMake(int): the floors' Atla list drawn (rand).
    DC_ROUTINE(0x1c09c0, "BtAtraListMake__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c0aac: goto L1c0aac;
        case 0x1c0a48: goto L1c0a48;
        case 0x1c0af0: goto L1c0af0;
        case 0x1c0b28: goto L1c0b28;
        case 0x1c0b40: goto L1c0b40;
        case 0x1c0b5c: goto L1c0b5c;
        case 0x1c0b7c: goto L1c0b7c;
        case 0x1c0ae8: goto L1c0ae8;
        case 0x1c0adc: goto L1c0adc;
        case 0x1c0bb8: goto L1c0bb8;
        case 0x1c0bf8: goto L1c0bf8;
        case 0x1c0c10: goto L1c0c10;
        case 0x1c0c2c: goto L1c0c2c;
        case 0x1c0c4c: goto L1c0c4c;
        case 0x1c0bb0: goto L1c0bb0;
        case 0x1c0ba4: goto L1c0ba4;
        case 0x1c0c74: goto L1c0c74;
        default: break;
        }
        call.open(0xb0, saves);
        r[21] = r[4];
        r[1].ud[0] = sd(r[21].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = sx(r[21].uw[0] << 2);
            r[3].ud[0] = 0x260000;
            r[3].ud[0] = sx(0x25df30u + r[4].uw[0]);
            r[16].ud[0] = sx(DC_ELEMENT(AtlaKindLists, lists, call.ram, r[3].uw[0]));
            r[3].ud[0] = 0x280000;
            r[3].ud[0] = sx(0x279e20u + r[4].uw[0]);
            r[23].ud[0] = sx(DC_ELEMENT(AtlaFloorRanges, splitFloors, call.ram, r[3].uw[0]));
            r[3].ud[0] = 0x280000;
            r[3].ud[0] = sx(0x279e40u + r[4].uw[0]);
            r[3].ud[0] = sx(DC_ELEMENT(AtlaFloorRanges, endFloors, call.ram, r[3].uw[0]));
            word(call, call.sp() + 0xa0) = r[3].uw[0];
            r[17] = {};
            r[22] = {};
            r[18] = {};
            goto L1c0ab0;
            for (;;)
            {
            L1c0a48:
                r[4].ud[0] = sx(r[5].uw[0] + r[16].uw[0]);
                r[6].ud[0] = sx(DC_MEMBER(AtlaKind, floorSpec, call.ram, r[4].uw[0] + 0x4));
                r[3].ud[0] = sx(0xffffffff);
                if (r[6].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = sx(DC_MEMBER(AtlaKind, left, call.ram, r[4].uw[0] + 0x8));
                    r[22].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
                }
                r[3].ud[0] = sx(0xfffffffe);
                if (r[6].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = sx(DC_MEMBER(AtlaKind, left, call.ram, (r[5].uw[0] + r[16].uw[0]) + 0x8));
                    r[18].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
                }
                r[3].ud[0] = sx(0xffffffff);
                if (r[6].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = sx(0xfffffffe);
                    if (r[6].ud[0] != r[3].ud[0])
                    {
                        r[6].ud[0] = sx(r[6].uw[0] - 0x1);
                        r[4].ud[0] = sx(world().dunStatus);
                        r[5] = r[21];
                        r[7] = r[17];
                        if (call.callGuest(8, 0x1bf870, 0x1c0aac)) // CDngStatusData::SetGetAtra
                            return;
                    }
                }
            L1c0aac:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1c0ab0:
                r[5].ud[0] = sx(((r[17].uw[0] << 1) + r[17].uw[0]) << 2);
                r[4].ud[0] = sx(DC_FIELD(AtlaKind, id, call.ram, r[16].uw[0] + r[5].uw[0]));
                r[3].ud[0] = sx(0xffffffff);
                if (r[4].ud[0] == r[3].ud[0])
                    break;
                if (call.checkpoint(32, 0x1c0a48))
                    return;
            }
            r[19] = {};
            goto L1c0b8c;
            for (;;)
            {
            L1c0adc:
                r[30] = {};
                goto L1c0b80;
                for (;;)
                {
                L1c0ae8:
                    if (call.callGuest(8, 0x1046f8, 0x1c0af0)) // rand
                        return;
                L1c0af0:
                    f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                    f[1] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(r[23].uw[0] - 0x1), f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1c0b28)) // fptosi
                        return;
                L1c0b28:
                    r[20] = r[2];
                    r[4].ud[0] = sx(world().dunStatus);
                    r[5] = r[21];
                    r[6] = r[20];
                    if (call.callGuest(8, 0x1bf7f0, 0x1c0b40)) // CDngStatusData::GetMaxAtraNum
                        return;
                L1c0b40:
                    r[1].ud[0] = sd(r[2].ud[0]) < 8 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[5].ud[0] = sx(r[20].uw[0] + 0x1);
                        r[4] = r[21];
                        if (call.callGuest(8, 0x1c0940, 0x1c0b5c)) // chkAtraFloor
                            return;
                    L1c0b5c:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(world().dunStatus);
                            r[5] = r[21];
                            r[6] = r[20];
                            r[7].ud[0] = sx(0xfffffffe);
                            if (call.callGuest(8, 0x1bf870, 0x1c0b7c)) // CDngStatusData::SetGetAtra
                                return;
                        L1c0b7c:
                            r[30].ud[0] = 1;
                        }
                    }
                L1c0b80:
                    if (r[30].ud[0] != 0)
                        break;
                    if (call.checkpoint(32, 0x1c0ae8))
                        return;
                }
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L1c0b8c:
                r[3].ud[0] = sd(r[19].ud[0]) < sd(r[22].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c0adc))
                    return;
            }
            r[19] = {};
            goto L1c0c5c;
            for (;;)
            {
            L1c0ba4:
                r[22] = {};
                goto L1c0c50;
                for (;;)
                {
                L1c0bb0:
                    if (call.callGuest(8, 0x1046f8, 0x1c0bb8)) // rand
                        return;
                L1c0bb8:
                    f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                    f[1] = bozo::fmul(call.ctx, bozo::ps2f::fromInt((word(call, call.sp() + 0xa0) - r[23].uw[0]) - 0x1), f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1c0bf8)) // fptosi
                        return;
                L1c0bf8:
                    r[20].ud[0] = sx(r[2].uw[0] + r[23].uw[0]);
                    r[4].ud[0] = sx(world().dunStatus);
                    r[5] = r[21];
                    r[6] = r[20];
                    if (call.callGuest(8, 0x1bf7f0, 0x1c0c10)) // CDngStatusData::GetMaxAtraNum
                        return;
                L1c0c10:
                    r[1].ud[0] = sd(r[2].ud[0]) < 8 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[5].ud[0] = sx(r[20].uw[0] + 0x1);
                        r[4] = r[21];
                        if (call.callGuest(8, 0x1c0940, 0x1c0c2c)) // chkAtraFloor
                            return;
                    L1c0c2c:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(world().dunStatus);
                            r[5] = r[21];
                            r[6] = r[20];
                            r[7].ud[0] = sx(0xfffffffe);
                            if (call.callGuest(8, 0x1bf870, 0x1c0c4c)) // CDngStatusData::SetGetAtra
                                return;
                        L1c0c4c:
                            r[22].ud[0] = 1;
                        }
                    }
                L1c0c50:
                    if (r[22].ud[0] != 0)
                        break;
                    if (call.checkpoint(32, 0x1c0bb0))
                        return;
                }
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L1c0c5c:
                r[3].ud[0] = sd(r[19].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c0ba4))
                    return;
            }
            r[8] = {};
            goto L1c0cd8;
            for (;;)
            {
            L1c0c74:
                r[9].ud[0] = sx(((r[8].uw[0] << 1) + r[8].uw[0]) << 2);
                r[7].ud[0] = sx(r[16].uw[0] + r[9].uw[0]);
                r[6].ud[0] = sx(DC_FIELD(AtlaKind, id, call.ram, r[7].uw[0]));
                r[5].ud[0] = sx(world().dunStatus);
                r[4].ud[0] = sx((r[21].uw[0] << 4) - r[21].uw[0]);
                r[10].ud[0] = sx((r[4].uw[0] + (r[4].uw[0] << 2)) << 4);
                DC_MEMBER(AtlaKind, id, call.ram, (r[9].uw[0] + (r[10].uw[0] + r[5].uw[0])) + 0x2078) = r[6].uw[0];
                DC_MEMBER(AtlaKind, floorSpec, call.ram, (r[9].uw[0] + (r[10].uw[0] + world().dunStatus)) + 0x207c) = DC_MEMBER(AtlaKind, floorSpec, call.ram, r[7].uw[0] + 0x4);
                r[4].ud[0] = sx(DC_MEMBER(AtlaKind, left, call.ram, r[7].uw[0] + 0x8));
                r[3].ud[0] = sx(r[9].uw[0] + (r[10].uw[0] + world().dunStatus));
                DC_MEMBER(AtlaKind, left, call.ram, r[3].uw[0] + 0x2080) = r[4].uw[0];
                r[8].ud[0] = sx(r[8].uw[0] + 0x1);
            L1c0cd8:
                r[3].ud[0] = sd(r[8].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c0c74))
                    return;
            }
        }
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1c09c0, 0x1c0aac, 0x1c0a48, 0x1c0af0, 0x1c0b28, 0x1c0b40, 0x1c0b5c, 0x1c0b7c, 0x1c0ae8, 0x1c0adc,
               0x1c0bb8, 0x1c0bf8, 0x1c0c10, 0x1c0c2c, 0x1c0c4c, 0x1c0bb0, 0x1c0ba4, 0x1c0c74);

    // int BtAtraFloorCyoice(int, int, int *): the floors an Atla goes to picked (rand).
    DC_ROUTINE(0x1c0d20, "BtAtraFloorCyoice__FiiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c0d78: goto L1c0d78;
        case 0x1c0da4: goto L1c0da4;
        case 0x1c0db0: goto L1c0db0;
        case 0x1c0e70: goto L1c0e70;
        case 0x1c0ea4: goto L1c0ea4;
        case 0x1c0e68: goto L1c0e68;
        case 0x1c0e30: goto L1c0e30;
        case 0x1c0f1c: goto L1c0f1c;
        case 0x1c0f4c: goto L1c0f4c;
        case 0x1c0f94: goto L1c0f94;
        default: break;
        }
        call.open(0x690, saves);
        r[18] = r[4];
        r[19] = r[5];
        r[16] = r[6];
        r[2].ud[0] = sd(r[18].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = sx(world().dunStatus);
            r[5] = r[18];
            r[6] = r[19];
            if (call.callGuest(8, 0x1bf7f0, 0x1c0d78)) // CDngStatusData::GetMaxAtraNum
                return;
        L1c0d78:
            r[3].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = 0x280000;
            r[2].ud[0] = sx(0x279e20u + r[3].uw[0]);
            r[17].ud[0] = sx(DC_ELEMENT(AtlaFloorRanges, splitFloors, call.ram, r[2].uw[0]));
            r[4].ud[0] = sx(world().dunStatus);
            r[5] = r[18];
            r[6] = r[19];
            r[7] = r[16];
            if (call.callGuest(8, 0x1bf8f0, 0x1c0da4)) // CDngStatusData::SetCopyAtraList
                return;
        L1c0da4:
            r[5] = {};
            goto L1c0dfc;
            for (;;)
            {
            L1c0db0:
                r[6].ud[0] = sx(((r[5].uw[0] << 1) + r[5].uw[0]) << 2);
                r[3].ud[0] = sx((r[18].uw[0] << 4) - r[18].uw[0]);
                r[4].ud[0] = sx(r[6].uw[0] + (((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + world().dunStatus));
                r[3].ud[0] = sx(r[6].uw[0] + call.sp());
                DC_MEMBER(BtAtraFloorCyoiceFrame, kinds[0].id, call.ram, r[3].uw[0] + 0x70) = DC_MEMBER(AtlaKind, id, call.ram, r[4].uw[0] + 0x2078);
                DC_MEMBER(BtAtraFloorCyoiceFrame, kinds[0].floorSpec, call.ram, r[3].uw[0] + 0x74) = DC_MEMBER(AtlaKind, floorSpec, call.ram, r[4].uw[0] + 0x207c);
                r[2].ud[0] = sx(DC_MEMBER(AtlaKind, left, call.ram, r[4].uw[0] + 0x2080));
                DC_MEMBER(BtAtraFloorCyoiceFrame, kinds[0].left, call.ram, r[3].uw[0] + 0x78) = r[2].uw[0];
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L1c0dfc:
                r[2].ud[0] = sd(r[5].ud[0]) < 100 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c0db0))
                    return;
            }
            r[18].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx(r[17].uw[0] - 0x1);
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[18].ud[0] = sx(0xfffffffe);
            }
            r[17] = {};
            r[19] = {};
            goto L1c0f04;
            for (;;)
            {
            L1c0e30:
                r[2].ud[0] = sx(r[19].uw[0] << 2);
                r[21].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(word(call, r[21].uw[0]));
                if (sd(r[3].ud[0]) >= 0)
                {
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                }
                else
                {
                    r[2].ud[0] = sx(0xfffffffe);
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[20] = {};
                        goto L1c0ef4;
                        for (;;)
                        {
                        L1c0e68:
                            if (call.callGuest(8, 0x1046f8, 0x1c0e70)) // rand
                                return;
                        L1c0e70:
                            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                            f[1] = bozo::fmul(call.ctx, 0x42c80000u, f[1]);
                            r[2].ud[0] = 0x4f000000;
                            f[0] = r[2].uw[0];
                            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                            if (call.callGuest(8, 0x1110b0, 0x1c0ea4)) // fptosi
                                return;
                        L1c0ea4:
                            r[5].ud[0] = sx((((r[2].uw[0] << 1) + r[2].uw[0]) << 2) + call.sp());
                            r[4].ud[0] = sx(DC_MEMBER(BtAtraFloorCyoiceFrame, kinds[0].id, call.ram, r[5].uw[0] + 0x70));
                            r[3].ud[0] = sx(0xffffffff);
                            if (r[4].ud[0] != r[3].ud[0])
                            {
                                r[4].ud[0] = sx(r[5].uw[0] + 0x78);
                                r[3].ud[0] = sx(DC_MEMBER(BtAtraFloorCyoiceFrame, kinds[0].left, call.ram, r[4].uw[0]));
                                if (sd(r[3].ud[0]) > 0)
                                {
                                    r[3].ud[0] = sx(DC_MEMBER(BtAtraFloorCyoiceFrame, kinds[0].floorSpec, call.ram, r[5].uw[0] + 0x74));
                                    if (r[18].ud[0] == r[3].ud[0])
                                    {
                                        word(call, r[21].uw[0]) = r[2].uw[0];
                                        r[2].ud[0] = sx(DC_MEMBER(BtAtraFloorCyoiceFrame, kinds[0].left, call.ram, r[4].uw[0]) - 0x1);
                                        DC_MEMBER(BtAtraFloorCyoiceFrame, kinds[0].left, call.ram, r[4].uw[0]) = r[2].uw[0];
                                        r[20].ud[0] = 1;
                                    }
                                }
                            }
                        L1c0ef4:
                            if (r[20].ud[0] != 0)
                                break;
                            if (call.checkpoint(32, 0x1c0e68))
                                return;
                        }
                        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                    }
                }
                r[19].ud[0] = sx(r[19].uw[0] + 0x1);
            L1c0f04:
                r[2].ud[0] = sd(r[19].ud[0]) < 8 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c0e30))
                    return;
            }
            r[4] = {};
            goto L1c0f30;
            for (;;)
            {
            L1c0f1c:
                r[3].ud[0] = sx(0xffffffff);
                r[2].ud[0] = sx((r[4].uw[0] << 2) + call.sp());
                DC_ELEMENT(BtAtraFloorCyoiceFrame, picks, call.ram, r[2].uw[0] + 0x670) = r[3].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1c0f30:
                r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c0f1c))
                    return;
            }
            r[3] = {};
            r[4] = {};
            goto L1c0f74;
            for (;;)
            {
            L1c0f4c:
                r[2].ud[0] = sx(r[16].uw[0] + (r[4].uw[0] << 2));
                r[5].ud[0] = sx(word(call, r[2].uw[0]));
                if (sd(r[5].ud[0]) >= 0)
                {
                    r[2].ud[0] = sx((r[3].uw[0] << 2) + call.sp());
                    DC_ELEMENT(BtAtraFloorCyoiceFrame, picks, call.ram, r[2].uw[0] + 0x670) = r[5].uw[0];
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1c0f74:
                r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c0f4c))
                    return;
            }
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x670);
            r[6].ud[0] = 0x20;
            if (call.callGuest(8, 0x1033b0, 0x1c0f94)) // memcpy
                return;
        L1c0f94:
            r[2] = r[17];
        }
        call.close(0x690, saves);
    }
    DC_RESUMES(0x1c0d20, 0x1c0d78, 0x1c0da4, 0x1c0db0, 0x1c0e70, 0x1c0ea4, 0x1c0e68, 0x1c0e30, 0x1c0f1c, 0x1c0f4c,
               0x1c0f94);

    // chkAtraFloor(int, int): a leaf (no calls).
    DC_ROUTINE(0x1c0940, "chkAtraFloor__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1c0978: goto L1c0978;
        default: break;
        }
        r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 0x280000;
            r[2].ud[0] = sx(0x279e00u + (r[4].uw[0] << 2));
            r[3].ud[0] = sx(word(call, r[2].uw[0]));
            r[4] = {};
            goto L1c0990;
            for (;;)
            {
            L1c0978:
                if (r[5].ud[0] == r[6].ud[0])
                {
                    r[2] = {};
                    goto L1c09ac;
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1c0990:
                r[6].ud[0] = sx(word(call, r[3].uw[0] + (r[4].uw[0] << 2)));
                r[2].ud[0] = sx(0xffffffff);
                if (r[6].ud[0] == r[2].ud[0])
                    break;
                if (call.checkpoint(32, 0x1c0978))
                    return;
            }
            r[2].ud[0] = 1;
        }
    L1c09ac:
        return;
    }
    DC_RESUMES(0x1c0940, 0x1c0978);

    // setCollisionData(CDungeonMap *, CCPoly *, float *, float, float): it calls sceVu0CopyVector, fptosi,
    // CFrame::SetRotation, CFrame::SetPosition, CFrame::PickUpNearPoly, CDungeonMap::CreateCollision,
    // CDranMapField::AddCollision.
    DC_ROUTINE(0x1c0fc0, "setCollisionData__FP11CDungeonMapP6CCPolyPfff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1c1054: goto L1c1054;
        case 0x1c10dc: goto L1c10dc;
        case 0x1c10ec: goto L1c10ec;
        case 0x1c117c: goto L1c117c;
        case 0x1c118c: goto L1c118c;
        case 0x1c11ac: goto L1c11ac;
        case 0x1c109c: goto L1c109c;
        case 0x1c1220: goto L1c1220;
        case 0x1c1240: goto L1c1240;
        case 0x1c11e4: goto L1c11e4;
        case 0x1c126c: goto L1c126c;
        case 0x1c1288: goto L1c1288;
        case 0x1c12b8: goto L1c12b8;
        case 0x1c12d4: goto L1c12d4;
        case 0x1c1458: goto L1c1458;
        case 0x1c1490: goto L1c1490;
        case 0x1c14b0: goto L1c14b0;
        case 0x1c12a0: goto L1c12a0;
        case 0x1c150c: goto L1c150c;
        case 0x1c152c: goto L1c152c;
        case 0x1c14d0: goto L1c14d0;
        case 0x1c1558: goto L1c1558;
        default: break;
        }
        call.open(0x110, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[23] = r[6];
        r[16] = {};
        DC_MEMBER(BoxCorners, maxX, call.ram, call.sp() + 0x90) = bozo::fadd(call.ctx, DC_FIELD(FVector, x, call.ram, r[6].uw[0]), f[12]);
        f[1] = bozo::fmul(call.ctx, f[12], f[13]);
        DC_MEMBER(BoxCorners, maxY, call.ram, call.sp() + 0x94) = bozo::fadd(call.ctx, DC_FIELD(FVector, y, call.ram, r[6].uw[0]), f[1]);
        DC_MEMBER(BoxCorners, maxZ, call.ram, call.sp() + 0x98) = bozo::fadd(call.ctx, DC_FIELD(FVector, z, call.ram, r[6].uw[0]), f[12]);
        DC_MEMBER(BoxCorners, minX, call.ram, call.sp() + 0xa0) = bozo::fsub(call.ctx, DC_FIELD(FVector, x, call.ram, r[6].uw[0]), f[12]);
        DC_MEMBER(BoxCorners, minY, call.ram, call.sp() + 0xa4) = bozo::fsub(call.ctx, DC_FIELD(FVector, y, call.ram, r[6].uw[0]), f[1]);
        f[0] = bozo::fsub(call.ctx, DC_FIELD(FVector, z, call.ram, r[6].uw[0]), f[12]);
        DC_MEMBER(BoxCorners, minZ, call.ram, call.sp() + 0xa8) = f[0];
        r[2].ud[0] = 0x280000;
        r[7].ud[0] = 0x279e60;
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[3].ud[0] = 4;
        for (;;)
        {
        L1c1054:
            lq(call.ram, r[7].uw[0], &r[2]);
            r[7].ud[0] = sx(r[7].uw[0] + 0x10);
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            sq(call.ram, r[6].uw[0], &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x10);
            if (sd(r[3].ud[0]) <= 0)
                break;
            if (call.checkpoint(32, 0x1c1054))
                return;
        }
        dword(call, r[6].uw[0]) = dword(call, r[7].uw[0]);
        r[1].ud[0] = sx(r[21].uw[0] + 0x10000u);
        r[3].ud[0] = sx(DC_MEMBER(DngMap, mapNumber, call.ram, r[1].uw[0] - 0x4214));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[18] = {};
            goto L1c11b4;
            for (;;)
            {
            L1c109c:
                r[2].ud[0] = sx(0xffffffff);
                if (r[18].ud[0] == r[2].ud[0])
                {
                    r[17] = {};
                }
                else
                {
                    r[2].ud[0] = sx(r[19].uw[0] + r[21].uw[0]);
                    r[17].ud[0] = sx(DC_MEMBER(CDungeonParts, mainFrame, call.ram, r[2].uw[0] + 0x49c));
                }
                if (r[17].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[21].uw[0] + r[19].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0x100);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x5a0);
                    if (call.callGuest(8, 0x121830, 0x1c10dc)) // sceVu0CopyVector
                        return;
                L1c10dc:
                    r[2].ud[0] = sx(r[19].uw[0] + r[21].uw[0]);
                    f[12] = DC_MEMBER(CDungeonParts, subTurns[0], call.ram, r[2].uw[0] + 0x600);
                    if (call.callGuest(8, 0x1110b0, 0x1c10ec)) // fptosi
                        return;
                L1c10ec:
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[18].ud[0] == r[3].ud[0])
                    {
                        r[3] = {};
                    }
                    else
                    {
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, mainTurns, call.ram, (r[19].uw[0] + r[21].uw[0]) + 0x4a0)));
                    }
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x3);
                    }
                    r[3].ud[0] = 3;
                    if (r[2].ud[0] == r[3].ud[0])
                    {
                        r[2].ud[0] = sx(0xffffffff);
                    }
                    r[3].ud[0] = 0xffffffffc2b40000ull;
                    f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7f50), bozo::fmul(call.ctx, r[3].uw[0], bozo::ps2f::fromInt(r[2].uw[0])));
                    r[2].ud[0] = 0x43340000;
                    f[0] = r[2].uw[0];
                    f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
                    f[12] = 0;
                    f[14] = f[12];
                    r[4] = r[17];
                    if (call.callGuest(8, 0x128dc0, 0x1c117c)) // CFrame::SetRotation
                        return;
                L1c117c:
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x100);
                    if (call.callGuest(8, 0x127ee0, 0x1c118c)) // CFrame::SetPosition
                        return;
                L1c118c:
                    r[2].ud[0] = sx(((r[16].uw[0] << 2) + r[16].uw[0]) << 4);
                    r[5].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                    r[4] = r[17];
                    r[6].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x12a390, 0x1c11ac)) // C::PickUpNearPoly
                        return;
                L1c11ac:
                    r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                }
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1c11b4:
                r[19].ud[0] = sx(((((r[18].uw[0] << 3) - r[18].uw[0]) << 2) + r[18].uw[0]) << 4);
                r[2].ud[0] = sx(DC_MEMBER(CDungeonParts, subFrames[0], call.ram, (r[19].uw[0] + r[21].uw[0]) + 0x640));
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c109c))
                    return;
            }
            r[18] = {};
            goto L1c1248;
            for (;;)
            {
            L1c11e4:
                r[3].ud[0] = sx((r[18].uw[0] << 6) + r[21].uw[0]);
                r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                r[2].ud[0] = sx(DC_MEMBER(DngTreasureBox, used, call.ram, r[1].uw[0] - 0x49a0));
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = sx(r[21].uw[0] + 0x10000u);
                    r[17].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxCollision, call.ram, r[1].uw[0] - 0x4394));
                    r[4] = r[17];
                    r[5].ud[0] = sx((r[3].uw[0] + 0x3678) + 0x7ff8);
                    if (call.callGuest(8, 0x127ee0, 0x1c1220)) // CFrame::SetPosition
                        return;
                L1c1220:
                    r[2].ud[0] = sx(((r[16].uw[0] << 2) + r[16].uw[0]) << 4);
                    r[5].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                    r[4] = r[17];
                    r[6].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x12a390, 0x1c1240)) // C::PickUpNearPoly
                        return;
                L1c1240:
                    r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                }
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1c1248:
                r[2].ud[0] = sd(r[18].ud[0]) < 24 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c11e4))
                    return;
            }
            r[4] = r[21];
            r[5] = r[20];
            r[6].ud[0] = sx(call.sp() + 0x90);
            r[7] = r[16];
            if (call.callGuest(8, 0x1c5270, 0x1c126c)) // CDungeonMap::CreateCollision
                return;
        L1c126c:
            r[16] = r[2];
            r[4].ud[0] = sx(world().nowDranMapField);
            r[5] = r[20];
            r[6] = r[16];
            r[7].ud[0] = sx(call.sp() + 0x90);
            if (call.callGuest(8, 0x1cd510, 0x1c1288)) // CDranMapField::AddCollision
                return;
        L1c1288:
            r[16] = r[2];
        }
        else
        {
            r[22] = {};
            goto L1c14b8;
            for (;;)
            {
            L1c12a0:
                r[2].ud[0] = 0x43200000;
                f[1] = r[2].uw[0];
                f[0] = DC_FIELD(FVector, x, call.ram, r[23].uw[0]);
                f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
                if (call.callGuest(8, 0x1110b0, 0x1c12b8)) // fptosi
                    return;
            L1c12b8:
                r[17] = r[2];
                r[2].ud[0] = 0x43200000;
                f[1] = r[2].uw[0];
                f[0] = DC_FIELD(FVector, z, call.ram, r[23].uw[0]);
                f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
                if (call.callGuest(8, 0x1110b0, 0x1c12d4)) // fptosi
                    return;
            L1c12d4:
                r[6].ud[0] = sx((r[22].uw[0] << 3) + call.sp());
                r[17].ud[0] = sx(r[17].uw[0] + DC_MEMBER(SetCollisionDataFrame, steps[0].dx, call.ram, r[6].uw[0] + 0xb0));
                r[3].ud[0] = sx(DC_MEMBER(SetCollisionDataFrame, steps[0].dz, call.ram, r[6].uw[0] + 0xb4));
                r[18].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (sd(r[17].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[17].ud[0]) < 20 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        if (sd(r[18].ud[0]) >= 0)
                        {
                            r[1].ud[0] = sd(r[18].ud[0]) < 20 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[6].ud[0] = sx((r[17].uw[0] + (((r[18].uw[0] << 2) + r[18].uw[0]) << 2)) << 4);
                                r[1].ud[0] = sx((r[6].uw[0] + r[21].uw[0]) + 0x10000u);
                                r[2].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[1].uw[0] - 0x63b0));
                                r[3].ud[0] = sx(0xffffffff);
                                if (r[2].ud[0] == r[3].ud[0])
                                {
                                    r[19] = {};
                                }
                                else
                                {
                                    r[3].ud[0] = sx((((((r[2].uw[0] << 3) - r[2].uw[0]) << 2) + r[2].uw[0]) << 4) + r[21].uw[0]);
                                    r[19].ud[0] = sx(DC_MEMBER(CDungeonParts, mainFrame, call.ram, r[3].uw[0] + 0x49c));
                                }
                                if (r[19].ud[0] != 0)
                                {
                                    r[1].ud[0] = sx((r[6].uw[0] + r[21].uw[0]) + 0x10000u);
                                    f[0] = DC_MEMBER(DngCell, word04, call.ram, r[1].uw[0] - 0x63ac);
                                    f[13] = bozo::ps2f::fromInt(f[0]);
                                    r[3].ud[0] = sx(0xffffffff);
                                    if (r[2].ud[0] == r[3].ud[0])
                                    {
                                        r[2] = {};
                                    }
                                    else
                                    {
                                        r[3].ud[0] = sx(((r[2].uw[0] << 3) - r[2].uw[0]) << 2);
                                        r[2].ud[0] = sx(((r[3].uw[0] + r[2].uw[0]) << 4) + r[21].uw[0]);
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, mainTurns, call.ram, r[2].uw[0] + 0x4a0)));
                                    }
                                    f[13] = bozo::fadd(call.ctx, f[13], bozo::ps2f::fromInt(r[2].uw[0]));
                                    r[2].ud[0] = 0x40400000;
                                    f[0] = r[2].uw[0];
                                    {
                                        const bool c = bozo::ps2f::le(f[13], f[0]);
                                        call.leaveCondition(c);
                                        if (c)
                                            goto L1c13f4;
                                    }
                                    f[13] = bozo::fsub(call.ctx, f[13], f[0]);
                                L1c13f4:
                                    r[2].ud[0] = 0x40400000;
                                    f[0] = r[2].uw[0];
                                    {
                                        const bool c = bozo::ps2f::eq(f[0], f[13]);
                                        call.leaveCondition(c);
                                        if (!c)
                                            goto L1c1418;
                                    }
                                    r[2].ud[0] = 0xffffffffbf800000ull;
                                    f[13] = r[2].uw[0];
                                L1c1418:
                                    r[2].ud[0] = 0xffffffffc2b40000ull;
                                    f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7f50), bozo::fmul(call.ctx, r[2].uw[0], f[13]));
                                    r[2].ud[0] = 0x43340000;
                                    f[0] = r[2].uw[0];
                                    f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
                                    f[12] = 0;
                                    f[14] = f[12];
                                    r[4] = r[19];
                                    if (call.callGuest(8, 0x128dc0, 0x1c1458)) // CFrame::SetRotation
                                        return;
                                L1c1458:
                                    r[2].ud[0] = 0x43200000;
                                    f[1] = r[2].uw[0];
                                    f[12] = bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[17].uw[0]));
                                    f[13] = 0;
                                    f[0] = bozo::ps2f::fromInt(r[18].uw[0]);
                                    f[14] = bozo::fmul(call.ctx, f[1], f[0]);
                                    r[4] = r[19];
                                    if (call.callGuest(8, 0x127e80, 0x1c1490)) // CFrame::SetPosition
                                        return;
                                L1c1490:
                                    r[2].ud[0] = sx(((r[16].uw[0] << 2) + r[16].uw[0]) << 4);
                                    r[5].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                                    r[4] = r[19];
                                    r[6].ud[0] = sx(call.sp() + 0x90);
                                    if (call.callGuest(8, 0x12a390, 0x1c14b0)) // C::PickUpNearPoly
                                        return;
                                L1c14b0:
                                    r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                                }
                            }
                        }
                    }
                }
                r[22].ud[0] = sx(r[22].uw[0] + 0x1);
            L1c14b8:
                r[2].ud[0] = sd(r[22].ud[0]) < 9 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c12a0))
                    return;
            }
            r[17] = {};
            goto L1c1534;
            for (;;)
            {
            L1c14d0:
                r[3].ud[0] = sx((r[17].uw[0] << 6) + r[21].uw[0]);
                r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                r[2].ud[0] = sx(DC_MEMBER(DngTreasureBox, used, call.ram, r[1].uw[0] - 0x49a0));
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = sx(r[21].uw[0] + 0x10000u);
                    r[19].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxCollision, call.ram, r[1].uw[0] - 0x4394));
                    r[4] = r[19];
                    r[5].ud[0] = sx((r[3].uw[0] + 0x3678) + 0x7ff8);
                    if (call.callGuest(8, 0x127ee0, 0x1c150c)) // CFrame::SetPosition
                        return;
                L1c150c:
                    r[2].ud[0] = sx(((r[16].uw[0] << 2) + r[16].uw[0]) << 4);
                    r[5].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                    r[4] = r[19];
                    r[6].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x12a390, 0x1c152c)) // C::PickUpNearPoly
                        return;
                L1c152c:
                    r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                }
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1c1534:
                r[2].ud[0] = sd(r[17].ud[0]) < 24 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c14d0))
                    return;
            }
            r[4] = r[21];
            r[5] = r[20];
            r[6].ud[0] = sx(call.sp() + 0x90);
            r[7] = r[16];
            if (call.callGuest(8, 0x1c5270, 0x1c1558)) // CDungeonMap::CreateCollision
                return;
        L1c1558:
            r[16] = r[2];
        }
        r[2] = r[16];
        call.close(0x110, saves);
    }
    DC_RESUMES(0x1c0fc0, 0x1c1054, 0x1c10dc, 0x1c10ec, 0x1c117c, 0x1c118c, 0x1c11ac, 0x1c109c, 0x1c1220, 0x1c1240,
               0x1c11e4, 0x1c126c, 0x1c1288, 0x1c12b8, 0x1c12d4, 0x1c1458, 0x1c1490, 0x1c14b0, 0x1c12a0, 0x1c150c,
               0x1c152c, 0x1c14d0, 0x1c1558);

    // ClearGateKeyStack(): a leaf (no calls).
    DC_ROUTINE(0x1b5640, "ClearGateKeyStack__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1b564c: goto L1b564c;
        default: break;
        }
        r[6] = {};
        goto L1b5668;
        for (;;)
        {
        L1b564c:
            r[5].ud[0] = sx(0xffffffff);
            r[4].ud[0] = sx(r[6].uw[0] << 2);
            r[3].ud[0] = 0x1d50000;
            r[3].ud[0] = sx(0x1d56600u + r[4].uw[0]);
            DC_ELEMENT(GateKeyStack, keys, call.ram, r[3].uw[0]) = r[5].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1b5668:
            r[3].ud[0] = sd(r[6].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b564c))
                return;
        }
        return;
    }
    DC_RESUMES(0x1b5640, 0x1b564c);

    // SetGateKeyStack(int): a leaf (no calls).
    DC_ROUTINE(0x1b5680, "SetGateKeyStack__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1b56a4: goto L1b56a4;
        case 0x1b56e8: goto L1b56e8;
        default: break;
        }
        r[2].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[5] = {};
            goto L1b56d0;
            for (;;)
            {
            L1b56a4:
                r[3].ud[0] = sx(r[5].uw[0] << 2);
                r[2].ud[0] = 0x1d50000;
                r[2].ud[0] = sx(0x1d56600u + r[3].uw[0]);
                r[2].ud[0] = sx(DC_ELEMENT(GateKeyStack, keys, call.ram, r[2].uw[0]));
                if (r[4].ud[0] == r[2].ud[0])
                {
                    r[2] = {};
                    goto L1b572c;
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L1b56d0:
                r[2].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1b56a4))
                    return;
            }
            r[5] = {};
            goto L1b571c;
            for (;;)
            {
            L1b56e8:
                r[2].ud[0] = 0x1d50000;
                r[6].ud[0] = sx(0x1d56600u + (r[5].uw[0] << 2));
                r[3].ud[0] = sx(DC_ELEMENT(GateKeyStack, keys, call.ram, r[6].uw[0]));
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] == r[2].ud[0])
                {
                    DC_ELEMENT(GateKeyStack, keys, call.ram, r[6].uw[0]) = r[4].uw[0];
                    r[2].ud[0] = 1;
                    goto L1b572c;
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L1b571c:
                r[2].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1b56e8))
                    return;
            }
            r[2] = {};
        }
    L1b572c:
        return;
    }
    DC_RESUMES(0x1b5680, 0x1b56a4, 0x1b56e8);

    // NameExchg(char *, int): it calls strcpy, strcat.
    DC_ROUTINE(0x1b5740, "NameExchg__FPci", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b5770: goto L1b5770;
        case 0x1b5784: goto L1b5784;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(call.gpRelative(-0x7834) + (r[5].uw[0] << 3));
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56680;
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        if (call.callGuest(8, 0x105568, 0x1b5770)) // strcpy
            return;
    L1b5770:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56680;
        r[5] = r[16];
        if (call.callGuest(8, 0x1052f0, 0x1b5784)) // strcat
            return;
    L1b5784:
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = 0x1d56680;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1b5740, 0x1b5770, 0x1b5784);

    // CCollisionData::Set(float *, int, int, float, float, int, int, int, int): it calls sceVu0CopyVector.
    DC_ROUTINE(0x1b57a0, "Set__14CCollisionDataFPfiiffiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1b5838: goto L1b5838;
        case 0x1b5804: goto L1b5804;
        default: break;
        }
        call.open(0xb0, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[23] = r[4];
        r[22] = r[6];
        r[21] = r[7];
        f[21] = f[12];
        f[20] = f[13];
        r[20] = r[8];
        r[19] = r[9];
        r[18] = r[10];
        r[30] = r[11];
        r[16] = {};
        goto L1b58d8;
    L1b5804:
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[23].uw[0]);
        r[6].ud[0] = sx(r[3].uw[0] + 0x3c00);
        r[3].ud[0] = sx(DC_ELEMENT(CCollisionData, used, call.ram, r[3].uw[0] + 0x3c00));
        if (r[3].ud[0] == 0)
        {
            DC_ELEMENT(CCollisionData, used, call.ram, r[6].uw[0]) = 1;
            r[2].ud[0] = sx(r[4].uw[0] + r[16].uw[0]);
            r[17].ud[0] = sx(r[2].uw[0] << 5);
            r[4].ud[0] = sx(r[23].uw[0] + r[17].uw[0]);
            if (call.callGuest(8, 0x121830, 0x1b5838)) // sceVu0CopyVector
                return;
        L1b5838:
            r[5].ud[0] = sx(r[17].uw[0] + r[23].uw[0]);
            DC_MEMBER(CollisionEntry, vec10[2], call.ram, r[5].uw[0] + 0x18) = 0;
            DC_MEMBER(CollisionEntry, vec10[1], call.ram, r[5].uw[0] + 0x14) = 0;
            DC_MEMBER(CollisionEntry, vec10[0], call.ram, r[5].uw[0] + 0x10) = 0;
            r[4].ud[0] = 0x3f800000;
            DC_MEMBER(CollisionEntry, vec10[3], call.ram, r[5].uw[0] + 0x1c) = r[4].uw[0];
            DC_MEMBER(CollisionEntry, vec20[2], call.ram, r[5].uw[0] + 0x28) = 0;
            DC_MEMBER(CollisionEntry, vec20[1], call.ram, r[5].uw[0] + 0x24) = 0;
            DC_MEMBER(CollisionEntry, vec20[0], call.ram, r[5].uw[0] + 0x20) = 0;
            DC_MEMBER(CollisionEntry, vec20[0], call.ram, r[5].uw[0] + 0x20) = r[4].uw[0];
            DC_MEMBER(CollisionEntry, word34, call.ram, r[5].uw[0] + 0x34) = r[22].uw[0];
            DC_MEMBER(CollisionEntry, vecScale, call.ram, r[5].uw[0] + 0x38) = f[20];
            DC_MEMBER(CollisionEntry, life, call.ram, r[5].uw[0] + 0x44) = r[21].uw[0];
            DC_MEMBER(CollisionEntry, radius, call.ram, r[5].uw[0] + 0x3c) = f[21];
            DC_MEMBER(CollisionEntry, targetMask, call.ram, r[5].uw[0] + 0x48) = r[20].uw[0];
            DC_MEMBER(CollisionEntry, word4C, call.ram, r[5].uw[0] + 0x4c) = r[19].uw[0];
            DC_MEMBER(CollisionEntry, attribute, call.ram, r[5].uw[0] + 0x50) = r[18].uw[0];
            DC_MEMBER(CollisionEntry, word54, call.ram, r[5].uw[0] + 0x54) = r[30].uw[0];
            r[3].ud[0] = sx(0xffffffff);
            DC_MEMBER(CollisionEntry, tagKind, call.ram, r[5].uw[0] + 0x58) = r[3].uw[0];
            DC_MEMBER(CollisionEntry, ownerUnit, call.ram, r[5].uw[0] + 0x5c) = r[3].uw[0];
            DC_MEMBER(CollisionEntry, tagId, call.ram, r[5].uw[0] + 0x60) = r[3].uw[0];
            DC_MEMBER(CollisionEntry, word64, call.ram, r[5].uw[0] + 0x64) = 0;
            DC_MEMBER(CollisionEntry, word6C, call.ram, r[5].uw[0] + 0x6c) = 1;
            DC_MEMBER(CollisionEntry, word68, call.ram, r[5].uw[0] + 0x68) = r[3].uw[0];
            DC_MEMBER(CollisionEntry, kickBackZ, call.ram, r[5].uw[0] + 0x88) = 0;
            DC_MEMBER(CollisionEntry, kickBackY, call.ram, r[5].uw[0] + 0x84) = 0;
            DC_MEMBER(CollisionEntry, kickBackX, call.ram, r[5].uw[0] + 0x80) = 0;
            DC_MEMBER(CollisionEntry, word8C, call.ram, r[5].uw[0] + 0x8c) = r[4].uw[0];
            DC_MEMBER(CollisionEntry, word90, call.ram, r[5].uw[0] + 0x90) = 0;
            DC_MEMBER(CollisionEntry, word94, call.ram, r[5].uw[0] + 0x94) = 0;
            DC_MEMBER(CollisionEntry, kickBackKind, call.ram, r[5].uw[0] + 0x98) = 0;
            DC_MEMBER(CollisionEntry, hitInterval, call.ram, r[5].uw[0] + 0x74) = 0;
            DC_MEMBER(CollisionEntry, hitTimer, call.ram, r[5].uw[0] + 0x70) = 0;
            DC_FIELD(CCollisionData, lastSet, call.ram, r[23].uw[0]) = r[16].uw[0];
            r[2] = r[16];
        }
        else
        {
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1b58d8:
            r[3].ud[0] = sd(r[16].ud[0]) < 96 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1b5804))
                    return;
                goto L1b5804;
            }
        }
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1b57a0, 0x1b5838, 0x1b5804);

    // CCollisionData::SetKickBack(float *, float, float, int): a leaf (no calls).
    DC_ROUTINE(0x1b5ae0, "SetKickBack__14CCollisionDataFPfffi", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[7].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[4].uw[0]));
        DC_MEMBER(CollisionEntry, kickBackX, call.ram, ((((r[7].uw[0] << 2) + r[7].uw[0]) << 5) + r[4].uw[0]) + 0x80) = DC_FIELD(FVector, x, call.ram, r[5].uw[0]);
        r[7].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[4].uw[0]));
        DC_MEMBER(CollisionEntry, kickBackY, call.ram, ((((r[7].uw[0] << 2) + r[7].uw[0]) << 5) + r[4].uw[0]) + 0x84) = DC_FIELD(FVector, y, call.ram, r[5].uw[0]);
        f[0] = DC_FIELD(FVector, z, call.ram, r[5].uw[0]);
        r[5].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[4].uw[0]));
        DC_MEMBER(CollisionEntry, kickBackZ, call.ram, ((((r[5].uw[0] << 2) + r[5].uw[0]) << 5) + r[4].uw[0]) + 0x88) = f[0];
        r[5].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[4].uw[0]));
        DC_MEMBER(CollisionEntry, word90, call.ram, ((((r[5].uw[0] << 2) + r[5].uw[0]) << 5) + r[4].uw[0]) + 0x90) = f[12];
        r[5].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[4].uw[0]));
        DC_MEMBER(CollisionEntry, word94, call.ram, ((((r[5].uw[0] << 2) + r[5].uw[0]) << 5) + r[4].uw[0]) + 0x94) = f[13];
        r[5].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx((((r[5].uw[0] << 2) + r[5].uw[0]) << 5) + r[4].uw[0]);
        DC_MEMBER(CollisionEntry, kickBackKind, call.ram, r[3].uw[0] + 0x98) = r[6].uw[0];
        return;
    }

    // CDngMessageMan::SetStatus_Dry(float, float, float): a leaf (no calls).
    DC_ROUTINE(0x1b5c30, "SetStatus_Dry__14CDngMessageManFfff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[0] = gpWord(call, -0x7f80);
        f[2] = bozo::fmul(call.ctx, f[0], f[12]);
        {
            const bool c = bozo::ps2f::lt(f[2], f[14]);
            call.leaveCondition(c);
            if (!c)
                goto L1b5c60;
        }
        r[5].ud[0] = sx(DC_FIELD(CDngMessageMan, messageId, call.ram, r[4].uw[0]));
        r[3].ud[0] = 0xaa;
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(0xffffffff);
            DC_FIELD(CDngMessageMan, messageId, call.ram, r[4].uw[0]) = r[3].uw[0];
        }
    L1b5c60:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[0], f[14]);
            call.leaveCondition(c);
            if (!c)
                goto L1b5c90;
        }
        r[5].ud[0] = sx(DC_FIELD(CDngMessageMan, messageId, call.ram, r[4].uw[0]));
        r[3].ud[0] = 0xab;
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(0xffffffff);
            DC_FIELD(CDngMessageMan, messageId, call.ram, r[4].uw[0]) = r[3].uw[0];
        }
    L1b5c90:
        r[3].ud[0] = 0x3f000000;
        f[1] = r[3].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[13]);
        {
            const bool c = bozo::ps2f::le(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1b5ce8;
        }
        f[0] = bozo::fsub(call.ctx, f[14], f[1]);
        {
            const bool c = bozo::ps2f::le(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1b5ce8;
        }
        r[5].ud[0] = sx(DC_FIELD(CDngMessageMan, messageId, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] == r[3].ud[0])
        {
            DC_FIELD(CDngMessageMan, messageId, call.ram, r[4].uw[0]) = 0xaa;
            r[3].ud[0] = 0xf0;
            DC_FIELD(CDngMessageMan, framesLeft, call.ram, r[4].uw[0]) = r[3].uw[0];
            DC_FIELD(CDngMessageMan, altWindow, call.ram, r[4].uw[0]) = 0;
        }
    L1b5ce8:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[14], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1b5d34;
        }
        r[5].ud[0] = sx(DC_FIELD(CDngMessageMan, messageId, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 0xab;
            if (r[5].ud[0] != r[3].ud[0])
                goto L1b5d34;
        }
        DC_FIELD(CDngMessageMan, messageId, call.ram, r[4].uw[0]) = 0xab;
        r[3].ud[0] = 0x90000;
        r[3].ud[0] = r[3].ud[0] | 0xfff6;
        DC_FIELD(CDngMessageMan, framesLeft, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CDngMessageMan, altWindow, call.ram, r[4].uw[0]) = 0;
    L1b5d34:
        return;
    }

    // setCameraPassData(CFrameVu1 *, CCamera *, char *, char *): it calls CFrame::SearchFrame, CFrame::GetLWMatrix,
    // CCamera::SetRef, CCamera::SetPos.
    DC_ROUTINE(0x1b6e80, "setCameraPassData__FP9CFrameVu1P7CCameraPcPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1b6eb0: goto L1b6eb0;
        case 0x1b6ec0: goto L1b6ec0;
        case 0x1b6ed4: goto L1b6ed4;
        case 0x1b6ee4: goto L1b6ee4;
        case 0x1b6ef4: goto L1b6ef4;
        case 0x1b6f04: goto L1b6f04;
        default: break;
        }
        call.open(0x90, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[5] = r[7];
        if (call.callGuest(8, 0x128700, 0x1b6eb0)) // CFrame::SearchFrame
            return;
    L1b6eb0:
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1281b0, 0x1b6ec0)) // C::GetLWMatrix
            return;
    L1b6ec0:
        r[16].ud[0] = sx(call.sp() + 0x80);
        r[4] = r[18];
        r[5] = r[16];
        if (call.callGuest(8, 0x124310, 0x1b6ed4)) // CCamera::SetRef
            return;
    L1b6ed4:
        r[4] = r[19];
        r[5] = r[17];
        if (call.callGuest(8, 0x128700, 0x1b6ee4)) // CFrame::SearchFrame
            return;
    L1b6ee4:
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1281b0, 0x1b6ef4)) // C::GetLWMatrix
            return;
    L1b6ef4:
        r[4] = r[18];
        r[5] = r[16];
        if (call.callGuest(8, 0x124290, 0x1b6f04)) // CCamera::SetPos
            return;
    L1b6f04:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1b6e80, 0x1b6eb0, 0x1b6ec0, 0x1b6ed4, 0x1b6ee4, 0x1b6ef4, 0x1b6f04);

    // getFramePos(CFrameVu1 *, char *, float *): it calls CFrame::SearchFrame, CFrame::GetWorldPosition.
    DC_ROUTINE(0x1b6f30, "getFramePos__FP9CFrameVu1PcPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b6f48: goto L1b6f48;
        case 0x1b6f6c: goto L1b6f6c;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[6];
        if (call.callGuest(8, 0x128700, 0x1b6f48)) // CFrame::SearchFrame
            return;
    L1b6f48:
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x28) = 0;
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24) = 0;
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x20) = 0;
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x2c) = 0;
        r[4] = r[2];
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x128d60, 0x1b6f6c)) // CFrame::GetWorldPosition
            return;
    L1b6f6c:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1b6f30, 0x1b6f48, 0x1b6f6c);

    // makeWeaponName(char *, int): it calls strcpy, strcat, sprintf.
    DC_ROUTINE(0x1b6f80, "makeWeaponName__FPci", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b708c: goto L1b708c;
        case 0x1b70a4: goto L1b70a4;
        case 0x1b70d0: goto L1b70d0;
        case 0x1b70ec: goto L1b70ec;
        case 0x1b70fc: goto L1b70fc;
        default: break;
        }
        call.open(0x90, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26b1f0;
        r[4].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = weaponNamePrefix(call.ram).chara45;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26b210;
        r[4].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = weaponNameFirst(call.ram).chara45;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[16] = {};
        r[2].ud[0] = sd(r[17].ud[0]) < 257 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < 299 ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto L1b6ff8;
            }
        L1b6ff8:
            r[2].ud[0] = sd(r[17].ud[0]) < 299 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < 314 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16].ud[0] = 1;
                }
            }
            r[2].ud[0] = sd(r[17].ud[0]) < 314 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < 331 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16].ud[0] = 2;
                }
            }
            r[2].ud[0] = sd(r[17].ud[0]) < 331 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < 347 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16].ud[0] = 3;
                }
            }
            r[2].ud[0] = sd(r[17].ud[0]) < 347 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < 363 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16].ud[0] = 4;
                }
            }
            r[2].ud[0] = sd(r[17].ud[0]) < 363 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[16].ud[0] = 5;
            }
        }
        r[4] = r[18];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29bbe0;
        if (call.callGuest(8, 0x105568, 0x1b708c)) // strcpy
            return;
    L1b708c:
        r[16].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[16].uw[0] + call.sp());
        r[4] = r[18];
        r[5].ud[0] = sx(DC_ELEMENT(MakeWeaponNameFrame, namePrefixes, call.ram, r[2].uw[0] + 0x40));
        if (call.callGuest(8, 0x1052f0, 0x1b70a4)) // strcat
            return;
    L1b70a4:
        r[2].ud[0] = sx(DC_ELEMENT(MakeWeaponNameFrame, firstWeapons, call.ram, (r[16].uw[0] + call.sp()) + 0x60));
        r[6].ud[0] = sx(r[17].uw[0] - r[2].uw[0]);
        r[1].ud[0] = sd(r[6].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29bbf8;
            if (call.callGuest(8, 0x105058, 0x1b70d0)) // sprintf
                return;
        L1b70d0:
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29bc00;
            if (call.callGuest(8, 0x105058, 0x1b70ec)) // sprintf
                return;
        }
    L1b70ec:
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x1052f0, 0x1b70fc)) // strcat
            return;
    L1b70fc:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1b6f80, 0x1b708c, 0x1b70a4, 0x1b70d0, 0x1b70ec, 0x1b70fc);

    // BtGetItemNamePath(char *, char *, int): it calls TransWepNo, makeWeaponName, strcpy, strcat, printf.
    DC_ROUTINE(0x1b7120, "BtGetItemNamePath__FPcPci", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b714c: goto L1b714c;
        case 0x1b716c: goto L1b716c;
        case 0x1b71a8: goto L1b71a8;
        case 0x1b71c8: goto L1b71c8;
        case 0x1b71d8: goto L1b71d8;
        case 0x1b71ec: goto L1b71ec;
        case 0x1b7200: goto L1b7200;
        case 0x1b7214: goto L1b7214;
        case 0x1b7228: goto L1b7228;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[4] = r[16];
        if (call.callGuest(8, 0x225600, 0x1b714c)) // TransWepNo
            return;
    L1b714c:
        r[16] = r[2];
        r[2].ud[0] = sd(r[16].ud[0]) < 257 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[4] = r[18];
            r[5] = r[16];
            if (call.callGuest(8, 0x1b6f80, 0x1b716c)) // makeWeaponName
                return;
        L1b716c:
        }
        else
        {
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x280000;
            r[2].ud[0] = sx(0x27e6ccu + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            if (r[2].ud[0] == 0)
            {
                r[16].ud[0] = 0x91;
            }
            r[4] = r[18];
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29bc10;
            if (call.callGuest(8, 0x105568, 0x1b71a8)) // strcpy
                return;
        L1b71a8:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x280000;
            r[2].ud[0] = sx(0x27e6ccu + r[3].uw[0]);
            r[4] = r[18];
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            if (call.callGuest(8, 0x1052f0, 0x1b71c8)) // strcat
                return;
        }
    L1b71c8:
        r[4] = r[17];
        r[5] = r[18];
        if (call.callGuest(8, 0x105568, 0x1b71d8)) // strcpy
            return;
    L1b71d8:
        r[4] = r[18];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29bb38;
        if (call.callGuest(8, 0x1052f0, 0x1b71ec)) // strcat
            return;
    L1b71ec:
        r[4] = r[17];
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29bc28;
        if (call.callGuest(8, 0x1052f0, 0x1b7200)) // strcat
            return;
    L1b7200:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29bc30;
        r[5] = r[18];
        if (call.callGuest(8, 0x104698, 0x1b7214)) // printf
            return;
    L1b7214:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29bc40;
        r[5] = r[17];
        if (call.callGuest(8, 0x104698, 0x1b7228)) // printf
            return;
    L1b7228:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1b7120, 0x1b714c, 0x1b716c, 0x1b71a8, 0x1b71c8, 0x1b71d8, 0x1b71ec, 0x1b7200, 0x1b7214, 0x1b7228);

    // BtGetWeaponNamePath2(char *, char *, int, int): it calls strcpy, sprintf, strcat.
    DC_ROUTINE(0x1b7250, "BtGetWeaponNamePath2__FPcPcii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1b72b0: goto L1b72b0;
        case 0x1b72c4: goto L1b72c4;
        case 0x1b72e8: goto L1b72e8;
        case 0x1b7308: goto L1b7308;
        case 0x1b731c: goto L1b731c;
        case 0x1b7334: goto L1b7334;
        case 0x1b7348: goto L1b7348;
        case 0x1b7360: goto L1b7360;
        case 0x1b7374: goto L1b7374;
        case 0x1b7388: goto L1b7388;
        default: break;
        }
        call.open(0x90, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[7];
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26b230;
        r[4].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = weaponPathPrefix(call.ram).chara45;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[19].ud[0] = sx(DC_ELEMENT(BtGetWeaponNamePath2Frame, pathPrefixes, call.ram, ((r[6].uw[0] << 2) + call.sp()) + 0x50));
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d566c0;
        r[5] = r[19];
        if (call.callGuest(8, 0x105568, 0x1b72b0)) // strcpy
            return;
    L1b72b0:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56700;
        r[5] = r[19];
        if (call.callGuest(8, 0x105568, 0x1b72c4)) // strcpy
            return;
    L1b72c4:
        r[1].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29bbf8;
            r[6] = r[16];
            if (call.callGuest(8, 0x105058, 0x1b72e8)) // sprintf
                return;
        L1b72e8:
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29bc00;
            r[6] = r[16];
            if (call.callGuest(8, 0x105058, 0x1b7308)) // sprintf
                return;
        }
    L1b7308:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d566c0;
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x1052f0, 0x1b731c)) // strcat
            return;
    L1b731c:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d566c0;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29bc50;
        if (call.callGuest(8, 0x1052f0, 0x1b7334)) // strcat
            return;
    L1b7334:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56700;
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x1052f0, 0x1b7348)) // strcat
            return;
    L1b7348:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56700;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29bc58;
        if (call.callGuest(8, 0x1052f0, 0x1b7360)) // strcat
            return;
    L1b7360:
        r[4] = r[18];
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d566c0;
        if (call.callGuest(8, 0x105568, 0x1b7374)) // strcpy
            return;
    L1b7374:
        r[4] = r[17];
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d56700;
        if (call.callGuest(8, 0x105568, 0x1b7388)) // strcpy
            return;
    L1b7388:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1b7250, 0x1b72b0, 0x1b72c4, 0x1b72e8, 0x1b7308, 0x1b731c, 0x1b7334, 0x1b7348, 0x1b7360, 0x1b7374,
               0x1b7388);

    // BtGetWeaponNamePath3(char *, char *, int): it calls GetWeaponData, printf, BtGetWeaponNamePath2.
    DC_ROUTINE(0x1b73b0, "BtGetWeaponNamePath3__FPcPci", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1b73f4: goto L1b73f4;
        case 0x1b742c: goto L1b742c;
        case 0x1b7444: goto L1b7444;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[1].ud[0] = sd(r[17].ud[0]) < 257 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x1d0f50, 0x1b73f4)) // GetWeaponData
                return;
        L1b73f4:
            if (r[2].ud[0] != 0)
            {
                r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponData, owner, call.ram, r[2].uw[0])));
                r[3].ud[0] = sx(r[16].uw[0] << 2);
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = sx(0x26b190u + r[3].uw[0]);
                r[17].ud[0] = sx(r[17].uw[0] - word(call, r[2].uw[0]));
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29bc60;
                r[5] = r[17];
                if (call.callGuest(8, 0x104698, 0x1b742c)) // printf
                    return;
            L1b742c:
                r[4] = r[19];
                r[5] = r[18];
                r[6] = r[16];
                r[7] = r[17];
                if (call.callGuest(8, 0x1b7250, 0x1b7444)) // BtGetWeaponNamePath2
                    return;
            }
        }
    L1b7444:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1b73b0, 0x1b73f4, 0x1b742c, 0x1b7444);

    // createAttachVolume(int, int): it calls rand, fptosi.
    DC_ROUTINE(0x1b7530, "createAttachVolume__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b7568: goto L1b7568;
        case 0x1b759c: goto L1b759c;
        case 0x1b75a8: goto L1b75a8;
        case 0x1b75dc: goto L1b75dc;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sd(r[4].ud[0]) < 91 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[4].ud[0]) < 95 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L1b7560;
        }
        r[2] = {};
        goto L1b7604;
    L1b7560:
        if (call.callGuest(8, 0x1046f8, 0x1b7568)) // rand
            return;
    L1b7568:
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[1] = bozo::fmul(call.ctx, 0x42480000u, f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b759c)) // fptosi
            return;
    L1b759c:
        r[16] = r[2];
        if (call.callGuest(8, 0x1046f8, 0x1b75a8)) // rand
            return;
    L1b75a8:
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[1] = bozo::fmul(call.ctx, 0x42480000u, f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1b75dc)) // fptosi
            return;
    L1b75dc:
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = 1;
        r[1].ud[0] = sd(r[16].ud[0]) < 31 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 2;
        }
        r[1].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 3;
        }
    L1b7604:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1b7530, 0x1b7568, 0x1b759c, 0x1b75a8, 0x1b75dc);

    // CCollisionData::CheckHitUser(float *, int, float): it calls sceVu0CopyVector, DistVector.
    DC_ROUTINE(0x1b5920, "CheckHitUser__14CCollisionDataFPfif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1b595c: goto L1b595c;
        case 0x1b59c0: goto L1b59c0;
        case 0x1b59d4: goto L1b59d4;
        case 0x1b5974: goto L1b5974;
        default: break;
        }
        call.open(0x80, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[19] = r[4];
        r[16] = r[5];
        r[18] = r[6];
        f[20] = f[12];
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x121830, 0x1b595c)) // sceVu0CopyVector
            return;
    L1b595c:
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64) = 0;
        f[21] = word(call, r[16].uw[0] + 0x4);
        f[20] = bozo::fadd(call.ctx, f[21], f[20]);
        r[16] = {};
        goto L1b5aa4;
        for (;;)
        {
        L1b5974:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(DC_ELEMENT(CCollisionData, used, call.ram, (r[3].uw[0] + r[19].uw[0]) + 0x3c00));
            if (r[2].ud[0] != 0)
            {
                r[17].ud[0] = sx((r[3].uw[0] + r[16].uw[0]) << 5);
                r[5].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
                r[2].ud[0] = r[18].ud[0] & sx(DC_MEMBER(CollisionEntry, targetMask, call.ram, r[5].uw[0] + 0x48));
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, hitTimer, call.ram, r[5].uw[0] + 0x70));
                    r[2].ud[0] = sx(DC_MEMBER(CollisionEntry, hitInterval, call.ram, r[5].uw[0] + 0x74));
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[4].ud[0] = sx(call.sp() + 0x70);
                        if (call.callGuest(8, 0x121830, 0x1b59c0)) // sceVu0CopyVector
                            return;
                    L1b59c0:
                        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x74) = 0;
                        r[4].ud[0] = sx(call.sp() + 0x60);
                        r[5].ud[0] = sx(call.sp() + 0x70);
                        if (call.callGuest(8, 0x123590, 0x1b59d4)) // DistVector
                            return;
                    L1b59d4:
                        r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
                        f[1] = DC_MEMBER(CollisionEntry, radius, call.ram, r[2].uw[0] + 0x3c);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1b5aa0;
                        }
                        r[3].ud[0] = 1;
                        f[2] = DC_MEMBER(CollisionEntry, posY, call.ram, r[2].uw[0] + 0x4);
                        f[0] = bozo::fadd(call.ctx, f[2], f[1]);
                        f[1] = bozo::fsub(call.ctx, f[2], f[1]);
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[20]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1b5a20;
                        }
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[20]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1b5a20;
                        }
                        r[3] = {};
                    L1b5a20:
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[21]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1b5a44;
                        }
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[21]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1b5a44;
                        }
                        r[3] = {};
                    L1b5a44:
                        {
                            const bool c = bozo::ps2f::le(f[0], f[20]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1b5a68;
                        }
                        {
                            const bool c = bozo::ps2f::le(f[1], f[21]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1b5a68;
                        }
                        r[3] = {};
                    L1b5a68:
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[20]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1b5a8c;
                        }
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[21]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1b5a8c;
                        }
                        r[3] = {};
                    L1b5a8c:
                        if (r[3].ud[0] == 0)
                        {
                            r[2] = r[16];
                            goto L1b5ab4;
                        }
                    }
                }
            }
        L1b5aa0:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1b5aa4:
            r[2].ud[0] = sd(r[16].ud[0]) < 96 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b5974))
                return;
        }
        r[2].ud[0] = sx(0xffffffff);
    L1b5ab4:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1b5920, 0x1b595c, 0x1b59c0, 0x1b59d4, 0x1b5974);

    // LoadCollisionFilePack(unsigned int *, char *, CDataAlloc2<1> *): it calls GetPackFile, printf, exit,
    // LoadCollisionFile.
    DC_ROUTINE(0x1b6e00, "LoadCollisionFilePack__FPUiPcP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b6e28: goto L1b6e28;
        case 0x1b6e48: goto L1b6e48;
        case 0x1b6e54: goto L1b6e54;
        case 0x1b6e64: goto L1b6e64;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[17] = r[6];
        r[6].ud[0] = sx(call.sp() + 0x4c);
        if (call.callGuest(8, 0x13f720, 0x1b6e28)) // GetPackFile
            return;
    L1b6e28:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29bb90;
            r[5] = r[18];
            if (call.callGuest(8, 0x104698, 0x1b6e48)) // printf
                return;
        L1b6e48:
            r[4].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x101770, 0x1b6e54)) // exit
                return;
        }
    L1b6e54:
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x126f70, 0x1b6e64)) // LoadCollisionFile
            return;
    L1b6e64:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1b6e00, 0x1b6e28, 0x1b6e48, 0x1b6e54, 0x1b6e64);
}
