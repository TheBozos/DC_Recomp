// CSaveData, the game's save data (save_data at 0x1CD4140, 0x131C0 bytes; reached through its pointer, world.h:
// saveDataPtr): its accessors and small setters. Its layout (records.h: CSaveData) as these read it: the config (18 ints
// from +0x0), the characters' names (64 bytes each from +0x48), the time (+0x1D0 now, +0x1D4 the play time, +0x1D8 the
// day), the fishing points and ranks (+0x1DC, 16 bytes each from +0x1E0), the menu cursor (+0x650), the towns' Georamas
// (0xBB8 bytes each from +0x67C: their parts' infos at + 0x68, parts placed at + 0x2A8, villagers at + 0xAC8), the
// element data (256 bytes each from +0x4CCC), more villagers (+0x52CC), the dungeon status (CDngStatusData, +0x540C),
// the stock (CStockItem, +0xE0A8), the game flags (bits from +0x10268), the int flags (+0x10668), the map flags
// (+0x106E8) and map-init flags (+0x11AE8), the map visits (+0x12EE8) and the dungeons' quest counts (+0x12F88).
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

    // CSaveData::CSaveData(): the menu cursor placed (InitPos), then Initialize.
    DC_ROUTINE(0x158d30, "__ct__9CSaveDataFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x158d50: goto L158d50;
        case 0x158d5c: goto L158d5c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        DC_FIELD(CSaveData, menuCursor.reset, call.ram, r[4].uw[0]) = static_cast<uint16_t>(0);
        r[4].ud[0] = sx(r[16].uw[0] + 0x650);
        if (call.callGuest(8, 0x158ae0, 0x158d50)) // CMenuCursor::InitPos
            return;
    L158d50:
        r[4] = r[16];
        if (call.callGuest(8, 0x158b60, 0x158d5c)) // CSaveData::Initialize
            return;
    L158d5c:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x158d30, 0x158d50, 0x158d5c);

    // SV_CONFIG_SYS *CSaveData::GetConfigData(): the config (at the data's start).
    DC_ROUTINE(0x157b30, "GetConfigData__9CSaveDataFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = r[4];
        return;
    }

    // void CSaveData::ConvertConfig(SV_CONFIG_SYS *): the config to the system's copy.
    DC_ROUTINE(0x158940, "ConvertConfig__9CSaveDataFP13SV_CONFIG_SYS", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x158984: goto L158984;
        case 0x15899c: goto L15899c;
        case 0x158990: goto L158990;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[5];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CSaveData, menuCursor.reset, call.ram, r[4].uw[0])));
        DC_FIELD(CSaveData, configCursorPos, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[2].ud[0] = sx(DC_MEMBER(CSaveData, dngStatus.minimapMode, call.ram, r[1].uw[0] - 0x68b8));
        DC_FIELD(CSaveData, config15, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[16] = r[4];
        r[4] = r[17];
        r[5] = {};
        r[6].ud[0] = 0x40;
        if (call.callGuest(8, 0x103568, 0x158984)) // memset
            return;
    L158984:
        r[5] = {};
        goto L1589d4;
        for (;;)
        {
        L158990:
            r[6] = {};
            goto L1589c4;
            for (;;)
            {
            L15899c:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[16].uw[0] + (r[6].uw[0] << 2))));
                r[3].ud[0] = sx((r[17].uw[0] + (((r[5].uw[0] << 3) + r[5].uw[0]) << 1)) + r[6].uw[0]);
                byte(call, r[3].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L1589c4:
                r[3].ud[0] = sd(r[6].ud[0]) < 18 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x15899c))
                    return;
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1589d4:
            r[3].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x158990))
                return;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x158940, 0x158984, 0x15899c, 0x158990);

    // void CSaveData::InvertConfig(SV_CONFIG_SYS *): the config from the system's copy, the menu cursor placed.
    DC_ROUTINE(0x158a00, "InvertConfig__9CSaveDataFP13SV_CONFIG_SYS", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x158a1c: goto L158a1c;
        case 0x158a70: goto L158a70;
        case 0x158ab4: goto L158ab4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[6] = {};
        goto L158a58;
    L158a1c:
        r[4].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0] + 0x12)));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0] + 0x24)));
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[2] = {};
                goto L158ac8;
            }
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L158a58:
            r[2].ud[0] = sd(r[6].ud[0]) < 18 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x158a1c))
                    return;
                goto L158a1c;
            }
            r[4] = {};
            goto L158a88;
            for (;;)
            {
            L158a70:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0] + r[4].uw[0])));
                r[2].ud[0] = sx(r[16].uw[0] + (r[4].uw[0] << 2));
                word(call, r[2].uw[0]) = r[3].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L158a88:
                r[2].ud[0] = sd(r[4].ud[0]) < 18 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x158a70))
                    return;
            }
            r[2].ud[0] = sx(DC_FIELD(CSaveData, configCursorPos, call.ram, r[16].uw[0]));
            DC_FIELD(CSaveData, menuCursor.reset, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CSaveData, menuCursor.reset, call.ram, r[16].uw[0])));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[16].uw[0] + 0x650);
                if (call.callGuest(8, 0x158ae0, 0x158ab4)) // CMenuCursor::InitPos
                    return;
            }
        L158ab4:
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CSaveData, dngStatus.minimapMode, call.ram, r[1].uw[0] - 0x68b8) = DC_FIELD(CSaveData, config15, call.ram, r[16].uw[0]);
            r[2].ud[0] = 1;
        }
    L158ac8:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x158a00, 0x158a1c, 0x158a70, 0x158ab4);

    // CMenuCursor *CSaveData::GetMenuCursor(): the menu cursor (+0x650).
    DC_ROUTINE(0x157b40, "GetMenuCursor__9CSaveDataFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(r[4].uw[0] + 0x650);
        return;
    }

    // char *CSaveData::GetCharaName(int): a character's name (64 bytes each from +0x48).
    DC_ROUTINE(0x157b50, "GetCharaName__9CSaveDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L157b70;
        }
        r[2] = {};
        goto L157b7c;
    L157b70:
        r[2].ud[0] = sx((r[4].uw[0] + (r[5].uw[0] << 6)) + 0x48);
    L157b7c:
        return;
    }

    // float CSaveData::GetNowTime(): the time of day (+0x1D0).
    DC_ROUTINE(0x157bd0, "GetNowTime__9CSaveDataFv", leaf, f0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[0] = DC_FIELD(CSaveData, nowTime, call.ram, r[4].uw[0]);
        return;
    }

    // void CSaveData::SetNowTime(float): the time of day set.
    DC_ROUTINE(0x157bc0, "SetNowTime__9CSaveDataFf", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CSaveData, nowTime, call.ram, r[4].uw[0]) = f[12];
        return;
    }

    // void CSaveData::AddNowTime(float): the time of day moved on; past its day, the day turns (AddDay).
    DC_ROUTINE(0x157be0, "AddNowTime__9CSaveDataFf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x157c24: goto L157c24;
        case 0x157c38: goto L157c38;
        case 0x157c50: goto L157c50;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        f[1] = DC_FIELD(CSaveData, nowTime, call.ram, r[4].uw[0]);
        DC_FIELD(CSaveData, nowTime, call.ram, r[4].uw[0]) = bozo::fadd(call.ctx, f[1], f[12]);
        r[3].ud[0] = 0x41080000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L157c50;
        }
        f[12] = DC_FIELD(CSaveData, nowTime, call.ram, r[16].uw[0]);
        if (call.callGuest(8, 0x111240, 0x157c24)) // fptodp
            return;
    L157c24:
        r[3].ud[0] = 0x40210000;
        r[5].ud[0] = r[3].ud[0] << 32;
        r[4] = r[2];
        if (call.callGuest(8, 0x100180, 0x157c38)) // _dpfge
            return;
    L157c38:
        if (r[2].ud[0] != 0)
        {
            r[4] = r[16];
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x157d10, 0x157c50)) // CSaveData::AddDay
                return;
        }
    L157c50:
        f[1] = DC_FIELD(CSaveData, nowTime, call.ram, r[16].uw[0]);
        r[3].ud[0] = 0x41400000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L157c78;
        }
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        DC_FIELD(CSaveData, nowTime, call.ram, r[16].uw[0]) = f[0];
    L157c78:
        f[1] = DC_FIELD(CSaveData, nowTime, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L157ca8;
        }
        r[3].ud[0] = 0x41400000;
        f[0] = bozo::fadd(call.ctx, f[1], r[3].uw[0]);
        DC_FIELD(CSaveData, nowTime, call.ram, r[16].uw[0]) = f[0];
    L157ca8:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x157be0, 0x157c24, 0x157c38, 0x157c50);

    // int CSaveData::GetPlayTime(): the play time in frames (+0x1D4).
    DC_ROUTINE(0x157bb0, "GetPlayTime__9CSaveDataFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CSaveData, playTime, call.ram, r[4].uw[0]));
        return;
    }

    // int CSaveData::GetDay(): the day (+0x1D8).
    DC_ROUTINE(0x157d00, "GetDay__9CSaveDataFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CSaveData, day, call.ram, r[4].uw[0]));
        return;
    }

    // void CSaveData::SetDay(int): the day set.
    DC_ROUTINE(0x157cc0, "SetDay__9CSaveDataFi", leaf, none)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CSaveData, day, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CSaveData, day, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[3].ud[0]) < 9999 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = 0x270e;
            DC_FIELD(CSaveData, day, call.ram, r[4].uw[0]) = r[3].uw[0];
        }
        r[3].ud[0] = sx(DC_FIELD(CSaveData, day, call.ram, r[4].uw[0]));
        if (sd(r[3].ud[0]) < 0)
        {
            DC_FIELD(CSaveData, day, call.ram, r[4].uw[0]) = 0;
        }
        return;
    }

    // int CSaveData::AddDay(int): days added (SetDay).
    DC_ROUTINE(0x157d10, "AddDay__9CSaveDataFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x157d30: goto L157d30;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(DC_FIELD(CSaveData, day, call.ram, r[4].uw[0]) + r[5].uw[0]);
        DC_FIELD(CSaveData, day, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[5].ud[0] = sx(DC_FIELD(CSaveData, day, call.ram, r[4].uw[0]));
        if (call.callGuest(8, 0x157cc0, 0x157d30)) // CSaveData::SetDay
            return;
    L157d30:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x157d10, 0x157d30);

    // void CSaveData::SetFishingPoint(int): the fishing points (+0x1DC) set.
    DC_ROUTINE(0x157d80, "SetFishingPoint__9CSaveDataFi", leaf, none)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CSaveData, fishingPoints, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CSaveData, fishingPoints, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[3].ud[0]) < 10000 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = 0x270f;
            DC_FIELD(CSaveData, fishingPoints, call.ram, r[4].uw[0]) = r[3].uw[0];
        }
        r[3].ud[0] = sx(DC_FIELD(CSaveData, fishingPoints, call.ram, r[4].uw[0]));
        if (sd(r[3].ud[0]) < 0)
        {
            DC_FIELD(CSaveData, fishingPoints, call.ram, r[4].uw[0]) = 0;
        }
        return;
    }

    // void CSaveData::AddFishingPoint(int): fishing points added.
    DC_ROUTINE(0x157d40, "AddFishingPoint__9CSaveDataFi", leaf, none)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CSaveData, fishingPoints, call.ram, r[4].uw[0]) = DC_FIELD(CSaveData, fishingPoints, call.ram, r[4].uw[0]) + r[5].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CSaveData, fishingPoints, call.ram, r[4].uw[0]));
        r[1].ud[0] = sd(r[3].ud[0]) < 10000 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = 0x270f;
            DC_FIELD(CSaveData, fishingPoints, call.ram, r[4].uw[0]) = r[3].uw[0];
        }
        r[3].ud[0] = sx(DC_FIELD(CSaveData, fishingPoints, call.ram, r[4].uw[0]));
        if (sd(r[3].ud[0]) < 0)
        {
            DC_FIELD(CSaveData, fishingPoints, call.ram, r[4].uw[0]) = 0;
        }
        return;
    }

    // int CSaveData::GetFishingRank(int): a fish's rank (16 bytes each from +0x1E0).
    DC_ROUTINE(0x157f40, "GetFishingRank__9CSaveDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 64 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L157f60;
        }
        r[2] = {};
        goto L157fa0;
    L157f60:
        r[2].ud[0] = sx(r[5].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        f[1] = DC_MEMBER(SaveFishRank, size, call.ram, r[3].uw[0] + 0x1e4);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L157f90;
        }
        r[2].ud[0] = sx(DC_MEMBER(SaveFishRank, fish, call.ram, r[3].uw[0] + 0x1e0));
        if (sd(r[2].ud[0]) < 0)
        {
        L157f90:
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(r[3].uw[0] + 0x1e0);
        }
    L157fa0:
        return;
    }

    // int CSaveData::GetGameFlag(int): a game flag (a bit from +0x10268).
    DC_ROUTINE(0x158200, "GetGameFlag__9CSaveDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 5));
            r[2].ud[0] = sd(r[6].ud[0]) < 256 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L15826c;
            }
            r[3].ud[0] = r[5].ud[0] & 0x1f;
            if (sd(r[5].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x20);
                }
            }
            r[3].ud[0] = sx(1u << (r[3].uw[0] & 31));
            r[1].ud[0] = sx(((r[6].uw[0] << 2) + r[4].uw[0]) + 0x10000u);
            r[2].ud[0] = 0 < (sx(DC_ELEMENT(CSaveData, gameFlags, call.ram, r[1].uw[0] + 0x268)) & r[3].ud[0]) ? 1 : 0;
        }
    L15826c:
        return;
    }

    // int CSaveData::SetGameFlag(int, int): a game flag set or cleared.
    DC_ROUTINE(0x158280, "SetGameFlag__9CSaveDataFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[7].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[5].uw[0]) >> 5));
            r[2].ud[0] = sd(r[7].ud[0]) < 256 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L15830c;
            }
            r[3].ud[0] = r[5].ud[0] & 0x1f;
            if (sd(r[5].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x20);
                }
            }
            r[5].ud[0] = sx(1u << (r[3].uw[0] & 31));
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x268;
            r[4].ud[0] = sx(((r[7].uw[0] << 2) + r[4].uw[0]) + r[1].uw[0]);
            r[3].ud[0] = ~(r[5].ud[0] | 0);
            r[2].ud[0] = sx(DC_ELEMENT(CSaveData, gameFlags, call.ram, r[4].uw[0])) & r[3].ud[0];
            DC_ELEMENT(CSaveData, gameFlags, call.ram, r[4].uw[0]) = r[2].uw[0];
            if (r[6].ud[0] != 0)
            {
                r[2].ud[0] = sx(DC_ELEMENT(CSaveData, gameFlags, call.ram, r[4].uw[0])) | r[5].ud[0];
                DC_ELEMENT(CSaveData, gameFlags, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2] = r[6];
        }
    L15830c:
        return;
    }

    // int CSaveData::GetGameIntFlag(int): an int flag (+0x10668).
    DC_ROUTINE(0x158320, "GetGameIntFlag__9CSaveDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = sx(((r[5].uw[0] << 2) + r[4].uw[0]) + 0x10000u);
            r[2].ud[0] = sx(DC_ELEMENT(CSaveData, gameIntFlags, call.ram, r[1].uw[0] + 0x668));
        }
        return;
    }

    // int CSaveData::SetGameIntFlag(int, int): an int flag set.
    DC_ROUTINE(0x158360, "SetGameIntFlag__9CSaveDataFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = sx(((r[5].uw[0] << 2) + r[4].uw[0]) + 0x10000u);
            DC_ELEMENT(CSaveData, gameIntFlags, call.ram, r[1].uw[0] + 0x668) = r[6].uw[0];
            r[2] = r[6];
        }
        return;
    }

    // void *CSaveData::GetGrdData(int): the ground data (+0x67C).
    DC_ROUTINE(0x157fb0, "GetGrdData__9CSaveDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L157fd0;
        }
        r[2] = {};
        goto L157fe0;
    L157fd0:
        r[2].ud[0] = 0xbb8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + 0x67c);
    L157fe0:
        return;
    }

    // CEditPartsInfo *CSaveData::GetEditPartsInfo(int, int): a village's edit parts info (from +0x6E4).
    DC_ROUTINE(0x157ff0, "GetEditPartsInfo__9CSaveDataFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L158010;
        }
        r[2] = {};
        goto L158050;
    L158010:
        if (sd(r[6].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[6].ud[0]) < 24 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L158030;
        }
        r[2] = {};
        goto L158050;
    L158030:
        r[2].ud[0] = 0xbb8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx((r[3].uw[0] + (((r[6].uw[0] << 1) + r[6].uw[0]) << 3)) + 0x6e4);
    L158050:
        return;
    }

    // int CSaveData::GetMapFlag(int, int): a map flag (bits from +0x106E8, 16 words a map).
    DC_ROUTINE(0x1583a0, "GetMapFlag__9CSaveDataFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 80 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L1583c0;
        }
        r[2] = {};
        goto L158434;
    L1583c0:
        if (sd(r[6].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[7].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 5));
            r[2].ud[0] = sd(r[7].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L158434;
            }
            r[3].ud[0] = r[6].ud[0] & 0x1f;
            if (sd(r[6].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x20);
                }
            }
            r[6].ud[0] = sx(1u << (r[3].uw[0] & 31));
            r[3].ud[0] = sx((r[5].uw[0] << 6) + r[4].uw[0]);
            r[1].ud[0] = sx(((r[7].uw[0] << 2) + r[3].uw[0]) + 0x10000u);
            r[2].ud[0] = 0 < (sx(DC_ELEMENT(CSaveData, mapFlags, call.ram, r[1].uw[0] + 0x6e8)) & r[6].ud[0]) ? 1 : 0;
        }
    L158434:
        return;
    }

    // int CSaveData::SetMapFlag(int, int, int): a map flag set or cleared.
    DC_ROUTINE(0x158440, "SetMapFlag__9CSaveDataFiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 80 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L158460;
        }
        r[2] = {};
        goto L1584f4;
    L158460:
        if (sd(r[6].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[8].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 5));
            r[2].ud[0] = sd(r[8].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L1584f4;
            }
            r[3].ud[0] = r[6].ud[0] & 0x1f;
            if (sd(r[6].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x20);
                }
            }
            r[6].ud[0] = sx(1u << (r[3].uw[0] & 31));
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x6e8;
            r[4].ud[0] = sx(((r[8].uw[0] << 2) + ((r[5].uw[0] << 6) + r[4].uw[0])) + r[1].uw[0]);
            r[3].ud[0] = ~(r[6].ud[0] | 0);
            r[2].ud[0] = sx(DC_ELEMENT(CSaveData, mapFlags, call.ram, r[4].uw[0])) & r[3].ud[0];
            DC_ELEMENT(CSaveData, mapFlags, call.ram, r[4].uw[0]) = r[2].uw[0];
            if (r[7].ud[0] != 0)
            {
                r[2].ud[0] = sx(DC_ELEMENT(CSaveData, mapFlags, call.ram, r[4].uw[0])) | r[6].ud[0];
                DC_ELEMENT(CSaveData, mapFlags, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2] = r[7];
        }
    L1584f4:
        return;
    }

    // int CSaveData::GetMapInitFlag(int, int): a map-init flag (bits from +0x11AE8, 16 words a map).
    DC_ROUTINE(0x158500, "GetMapInitFlag__9CSaveDataFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 80 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L158520;
        }
        r[2] = {};
        goto L158594;
    L158520:
        if (sd(r[6].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[7].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 5));
            r[2].ud[0] = sd(r[7].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L158594;
            }
            r[3].ud[0] = r[6].ud[0] & 0x1f;
            if (sd(r[6].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x20);
                }
            }
            r[6].ud[0] = sx(1u << (r[3].uw[0] & 31));
            r[3].ud[0] = sx((r[5].uw[0] << 6) + r[4].uw[0]);
            r[1].ud[0] = sx(((r[7].uw[0] << 2) + r[3].uw[0]) + 0x10000u);
            r[2].ud[0] = 0 < (sx(DC_ELEMENT(CSaveData, mapInitFlags, call.ram, r[1].uw[0] + 0x1ae8)) & r[6].ud[0]) ? 1 : 0;
        }
    L158594:
        return;
    }

    // int CSaveData::SetMapInitFlag(int, int, int): a map-init flag set or cleared.
    DC_ROUTINE(0x1585a0, "SetMapInitFlag__9CSaveDataFiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 80 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L1585c0;
        }
        r[2] = {};
        goto L158654;
    L1585c0:
        if (sd(r[6].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[8].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0]) >> 5));
            r[2].ud[0] = sd(r[8].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L158654;
            }
            r[3].ud[0] = r[6].ud[0] & 0x1f;
            if (sd(r[6].ud[0]) < 0)
            {
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] - 0x20);
                }
            }
            r[6].ud[0] = sx(1u << (r[3].uw[0] & 31));
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x1ae8;
            r[4].ud[0] = sx(((r[8].uw[0] << 2) + ((r[5].uw[0] << 6) + r[4].uw[0])) + r[1].uw[0]);
            r[3].ud[0] = ~(r[6].ud[0] | 0);
            r[2].ud[0] = sx(DC_ELEMENT(CSaveData, mapInitFlags, call.ram, r[4].uw[0])) & r[3].ud[0];
            DC_ELEMENT(CSaveData, mapInitFlags, call.ram, r[4].uw[0]) = r[2].uw[0];
            if (r[7].ud[0] != 0)
            {
                r[2].ud[0] = sx(DC_ELEMENT(CSaveData, mapInitFlags, call.ram, r[4].uw[0])) | r[6].ud[0];
                DC_ELEMENT(CSaveData, mapInitFlags, call.ram, r[4].uw[0]) = r[2].uw[0];
            }
            r[2] = r[7];
        }
    L158654:
        return;
    }

    // void CSaveData::GetParts(int, int *): a part's counts (16 bytes each from +0x924).
    DC_ROUTINE(0x158060, "GetParts__9CSaveDataFiPi", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x15809c: goto L15809c;
        default: break;
        }
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L158080;
        }
        r[2] = {};
        goto L1580c4;
    L158080:
        r[2].ud[0] = 0xbb8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx((r[4].uw[0] + r[2].uw[0]) + 0x924);
        r[4] = {};
        goto L1580b4;
    L15809c:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(TownPartsRecord, partsNo, call.ram, r[2].uw[0] + (r[4].uw[0] << 4))));
        if (sd(r[3].ud[0]) >= 0)
        {
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1580b4:
            r[3].ud[0] = sd(r[4].ud[0]) < 130 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x15809c))
                    return;
                goto L15809c;
            }
        }
        word(call, r[6].uw[0]) = r[4].uw[0];
    L1580c4:
        return;
    }
    DC_RESUMES(0x158060, 0x15809c);

    // void *CSaveData::GetGrdNPCData(int, int): an NPC's data (from +0x1144).
    DC_ROUTINE(0x1580d0, "GetGrdNPCData__9CSaveDataFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1580e0: goto L1580e0;
        default: break;
        }
        r[2].ud[0] = sd(r[5].ud[0]) < 11 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[6] = {};
        L1580e0:
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[2].ud[0] = 0x260000;
            r[2].ud[0] = sx(0x25df50u + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            if (sd(r[2].ud[0]) < 0)
            {
                r[2] = {};
                goto L158198;
            }
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx((r[4].uw[0] + (((r[6].uw[0] << 1) + r[6].uw[0]) << 2)) + 0x52cc);
                goto L158198;
            }
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            if (call.checkpoint(32, 0x1580e0))
                return;
            goto L1580e0;
        }
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L158158;
        }
        r[2] = {};
        goto L158198;
    L158158:
        if (sd(r[6].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[6].ud[0]) < 20 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L158178;
        }
        r[2] = {};
        goto L158198;
    L158178:
        r[2].ud[0] = 0xbb8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx((r[3].uw[0] + (((r[6].uw[0] << 1) + r[6].uw[0]) << 2)) + 0x1144);
    L158198:
        return;
    }
    DC_RESUMES(0x1580d0, 0x1580e0);

    // int CSaveData::VisitMap(int, int): whether a map was visited, or marks it.
    DC_ROUTINE(0x158800, "VisitMap__9CSaveDataFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 80 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L158820;
        }
        r[2] = {};
        goto L158860;
    L158820:
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x2ee8;
        r[3].ud[0] = sx(((r[5].uw[0] << 1) + r[4].uw[0]) + r[1].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CSaveData, mapVisits, call.ram, r[3].uw[0])));
        DC_ELEMENT(CSaveData, mapVisits, call.ram, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0] + r[6].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CSaveData, mapVisits, call.ram, r[3].uw[0])));
        r[1].ud[0] = sd(r[2].ud[0]) < 10000 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x270f;
            DC_ELEMENT(CSaveData, mapVisits, call.ram, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CSaveData, mapVisits, call.ram, r[3].uw[0])));
    L158860:
        return;
    }

    // int CSaveData::QuestDungeon(int, int): a dungeon's quest count (int16s from +0x12F88; the Demon Shaft's an int at +0x12F98), added to, capped at 9999.
    DC_ROUTINE(0x158870, "QuestDungeon__9CSaveDataFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 6;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
            r[2].ud[0] = sx(DC_MEMBER(CSaveData, demonShaftQuest, call.ram, r[1].uw[0] + 0x2f98) + r[6].uw[0]);
            r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
            DC_MEMBER(CSaveData, demonShaftQuest, call.ram, r[1].uw[0] + 0x2f98) = r[2].uw[0];
            r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
            r[2].ud[0] = sx(DC_MEMBER(CSaveData, demonShaftQuest, call.ram, r[1].uw[0] + 0x2f98));
            r[1].ud[0] = sd(r[2].ud[0]) < 10000 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x270f;
                r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                DC_MEMBER(CSaveData, demonShaftQuest, call.ram, r[1].uw[0] + 0x2f98) = r[2].uw[0];
            }
            r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
            r[2].ud[0] = sx(DC_MEMBER(CSaveData, demonShaftQuest, call.ram, r[1].uw[0] + 0x2f98));
        }
        else
        {
            if (sd(r[5].ud[0]) >= 0)
            {
                r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
                if (r[2].ud[0] != 0)
                    goto L1588f4;
            }
            r[2] = {};
            goto L158934;
        L1588f4:
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x2f88;
            r[3].ud[0] = sx(((r[5].uw[0] << 1) + r[4].uw[0]) + r[1].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CSaveData, dungeonQuests, call.ram, r[3].uw[0])));
            DC_ELEMENT(CSaveData, dungeonQuests, call.ram, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0] + r[6].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CSaveData, dungeonQuests, call.ram, r[3].uw[0])));
            r[1].ud[0] = sd(r[2].ud[0]) < 10000 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x270f;
                DC_ELEMENT(CSaveData, dungeonQuests, call.ram, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CSaveData, dungeonQuests, call.ram, r[3].uw[0])));
        }
    L158934:
        return;
    }

    // void *CSaveData::GetElemData(int): an element's data (256 bytes each from +0x4CCC).
    DC_ROUTINE(0x1581a0, "GetElemData__9CSaveDataFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L1581c0;
        }
        r[2] = {};
        goto L1581cc;
    L1581c0:
        r[2].ud[0] = sx((r[4].uw[0] + (r[5].uw[0] << 8)) + 0x4ccc);
    L1581cc:
        return;
    }

    // int CSaveData::AtraChipGet(int, int): an Atla chip got (its element data).
    DC_ROUTINE(0x158760, "AtraChipGet__9CSaveDataFii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x158778: goto L158778;
        case 0x1587ac: goto L1587ac;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[6];
        if (call.callGuest(8, 0x1581a0, 0x158778)) // CSaveData::GetElemData
            return;
    L158778:
        if (sd(r[16].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L1587e0;
            }
            r[4] = {};
            goto L1587d0;
            for (;;)
            {
            L1587ac:
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(SaveElemData, chips, call.ram, r[2].uw[0])));
                if (sd(r[3].ud[0]) < 0)
                {
                    DC_ELEMENT(SaveElemData, chips, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
                    r[2].ud[0] = 1;
                    goto L1587e0;
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                r[2].ud[0] = sx(r[2].uw[0] + 0x2);
            L1587d0:
                r[3].ud[0] = sd(r[4].ud[0]) < 128 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1587ac))
                    return;
            }
            r[2] = {};
        }
    L1587e0:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x158760, 0x158778, 0x1587ac);

    // CDngStatusData *CSaveData::GetDngStatus(): the dungeon status (+0x540C).
    DC_ROUTINE(0x1581e0, "GetDngStatus__9CSaveDataFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(r[4].uw[0] + 0x540c);
        return;
    }

    // CStockItem *CSaveData::GetStockItem(): the stock (+0xE0A8: + 0x60B0 + 0x7FF8).
    DC_ROUTINE(0x1581f0, "GetStockItem__9CSaveDataFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx((r[4].uw[0] + 0x60b0) + 0x7ff8);
        return;
    }

    // void CSaveData::Initialize(): the save data cleared (memset), the dungeon status and the stock set up.
    DC_ROUTINE(0x158b60, "Initialize__9CSaveDataFv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x158b8c: goto L158b8c;
        case 0x158bb0: goto L158bb0;
        case 0x158ba4: goto L158ba4;
        case 0x158c0c: goto L158c0c;
        case 0x158c38: goto L158c38;
        case 0x158c18: goto L158c18;
        case 0x158c70: goto L158c70;
        case 0x158bf8: goto L158bf8;
        case 0x158cb0: goto L158cb0;
        case 0x158cc0: goto L158cc0;
        case 0x158cd4: goto L158cd4;
        case 0x158cf0: goto L158cf0;
        case 0x158d0c: goto L158d0c;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[5] = {};
        r[2].ud[0] = 0x10000;
        r[6].ud[0] = r[2].ud[0] | 0x31c0;
        if (call.callGuest(8, 0x103568, 0x158b8c)) // memset
            return;
    L158b8c:
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(CSaveData, word1CC, call.ram, r[18].uw[0]) = r[2].uw[0];
        DC_FIELD(CSaveData, nowTime, call.ram, r[18].uw[0]) = 0;
        r[5] = {};
        goto L158bdc;
        for (;;)
        {
        L158ba4:
            r[6] = {};
            goto L158bcc;
            for (;;)
            {
            L158bb0:
                r[4].ud[0] = sx(0xffffffff);
                r[3].ud[0] = sx((r[5].uw[0] << 8) + r[18].uw[0]);
                r[2].ud[0] = sx((r[6].uw[0] << 1) + r[3].uw[0]);
                DC_ELEMENT(SaveElemData, chips, call.ram, r[2].uw[0] + 0x4ccc) = static_cast<uint16_t>(r[4].uw[0]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L158bcc:
                r[2].ud[0] = sd(r[6].ud[0]) < 128 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x158bb0))
                    return;
            }
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L158bdc:
            r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x158ba4))
                return;
        }
        r[17].ud[0] = sx(r[18].uw[0] + 0x67c);
        r[16] = {};
        goto L158c98;
        for (;;)
        {
        L158bf8:
            r[4] = r[17];
            r[5] = {};
            r[6].ud[0] = 0xbb8;
            if (call.callGuest(8, 0x103568, 0x158c0c)) // memset
                return;
        L158c0c:
            r[5] = {};
            goto L158c58;
            for (;;)
            {
            L158c18:
                r[2].ud[0] = sx(r[17].uw[0] + (((r[5].uw[0] << 1) + r[5].uw[0]) << 3));
                r[3].ud[0] = sx(r[2].uw[0] + 0x68);
                r[6] = {};
                goto L158c48;
                for (;;)
                {
                L158c38:
                    r[2].ud[0] = sx((r[6].uw[0] << 1) + r[3].uw[0]);
                    DC_MEMBER(SavePartInfo, piecesGot[0], call.ram, r[2].uw[0] + 0xa) = static_cast<uint16_t>(0);
                    r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                L158c48:
                    r[2].ud[0] = sd(r[6].ud[0]) < 6 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x158c38))
                        return;
                }
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L158c58:
                r[2].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x158c18))
                    return;
            }
            r[5] = {};
            goto L158c84;
            for (;;)
            {
            L158c70:
                r[3].ud[0] = sx(0xffffffff);
                r[2].ud[0] = sx((r[5].uw[0] << 4) + r[17].uw[0]);
                DC_MEMBER(SaveGround, placed[0].partsNo, call.ram, r[2].uw[0] + 0x2a8) = static_cast<uint16_t>(r[3].uw[0]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x1);
            L158c84:
                r[2].ud[0] = sd(r[5].ud[0]) < 130 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x158c70))
                    return;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[17].ud[0] = sx(r[17].uw[0] + 0xbb8);
        L158c98:
            r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x158bf8))
                return;
        }
        r[4].ud[0] = sx(r[18].uw[0] + 0x540c);
        if (call.callGuest(8, 0x1bf340, 0x158cb0)) // CDngStatusData::Initialize
            return;
    L158cb0:
        r[4].ud[0] = sx((r[18].uw[0] + 0x60b0) + 0x7ff8);
        if (call.callGuest(8, 0x23f590, 0x158cc0)) // CStockItem::Initialize
            return;
    L158cc0:
        r[4] = r[18];
        r[5] = {};
        r[6].ud[0] = 0x48;
        if (call.callGuest(8, 0x103568, 0x158cd4)) // memset
            return;
    L158cd4:
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x268;
        r[4].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
        r[5] = {};
        r[6].ud[0] = 0x400;
        if (call.callGuest(8, 0x103568, 0x158cf0)) // memset
            return;
    L158cf0:
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x6e8;
        r[4].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
        r[5] = {};
        r[6].ud[0] = 4;
        if (call.callGuest(8, 0x103568, 0x158d0c)) // memset
            return;
    L158d0c:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x158b60, 0x158b8c, 0x158bb0, 0x158ba4, 0x158c0c, 0x158c38, 0x158c18, 0x158c70, 0x158bf8, 0x158cb0,
               0x158cc0, 0x158cd4, 0x158cf0, 0x158d0c);

    // void CSaveData::SetFishingRank(int, float): a fish's rank set by its size.
    DC_ROUTINE(0x157dc0, "SetFishingRank__9CSaveDataFif", leaf, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x157ddc: goto L157ddc;
        case 0x157e88: goto L157e88;
        case 0x157e7c: goto L157e7c;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = 0xffffffffbf800000ull;
        f[1] = r[3].uw[0];
        r[6].ud[0] = sx(0xffffffff);
        r[7] = {};
        goto L157e40;
        for (;;)
        {
        L157ddc:
            r[3].ud[0] = sx((r[7].uw[0] << 4) + r[4].uw[0]);
            r[8].ud[0] = sx(r[3].uw[0] + 0x1e4);
            f[2] = DC_MEMBER(SaveFishRank, size, call.ram, r[3].uw[0] + 0x1e4);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[2], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L157e14;
            }
            DC_MEMBER(SaveFishRank, size, call.ram, r[8].uw[0]) = f[12];
            DC_MEMBER(SaveFishRank, fish, call.ram, r[3].uw[0] + 0x1e0) = r[5].uw[0];
            goto L157e4c;
        L157e14:
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L157e34;
            }
            {
                const bool c = bozo::ps2f::le(f[1], f[2]);
                call.leaveCondition(c);
                if (c)
                    goto L157e3c;
            }
        L157e34:
            r[6] = r[7];
            f[1] = f[2];
        L157e3c:
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L157e40:
            r[3].ud[0] = sd(r[7].ud[0]) < 64 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x157ddc))
                return;
        }
    L157e4c:
        r[3].ud[0] = 0x40;
        if (r[7].ud[0] == r[3].ud[0])
        {
            if (sd(r[6].ud[0]) >= 0)
            {
                r[3].ud[0] = sx((r[6].uw[0] << 4) + r[4].uw[0]);
                DC_MEMBER(SaveFishRank, size, call.ram, r[3].uw[0] + 0x1e4) = f[12];
                DC_MEMBER(SaveFishRank, fish, call.ram, r[3].uw[0] + 0x1e0) = r[5].uw[0];
            }
        }
        r[7] = {};
        goto L157f28;
        for (;;)
        {
        L157e7c:
            r[8].ud[0] = sx(r[7].uw[0] + 0x1);
            goto L157f18;
            for (;;)
            {
            L157e88:
                r[6].ud[0] = sx((r[7].uw[0] << 4) + r[4].uw[0]);
                f[1] = DC_MEMBER(SaveFishRank, size, call.ram, r[6].uw[0] + 0x1e4);
                r[3].ud[0] = sx(r[8].uw[0] << 4);
                r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                f[0] = DC_MEMBER(SaveFishRank, size, call.ram, r[5].uw[0] + 0x1e4);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L157f14;
                }
                r[3].ud[0] = sx(call.sp() + 0x0);
                f[2] = DC_MEMBER(SaveFishRank, size, call.ram, r[6].uw[0] + 0x1e4);
                f[1] = DC_MEMBER(SaveFishRank, word08, call.ram, r[6].uw[0] + 0x1e8);
                f[0] = DC_MEMBER(SaveFishRank, word0C, call.ram, r[6].uw[0] + 0x1ec);
                DC_MEMBER(SetFishingRankFrame, swap.fish, call.ram, r[3].uw[0]) = DC_MEMBER(SaveFishRank, fish, call.ram, r[6].uw[0] + 0x1e0);
                DC_MEMBER(SetFishingRankFrame, swap.size, call.ram, r[3].uw[0] + 0x4) = f[2];
                DC_MEMBER(SetFishingRankFrame, swap.word08, call.ram, r[3].uw[0] + 0x8) = f[1];
                DC_MEMBER(SetFishingRankFrame, swap.word0C, call.ram, r[3].uw[0] + 0xc) = f[0];
                f[2] = DC_MEMBER(SaveFishRank, size, call.ram, r[5].uw[0] + 0x1e4);
                f[1] = DC_MEMBER(SaveFishRank, word08, call.ram, r[5].uw[0] + 0x1e8);
                f[0] = DC_MEMBER(SaveFishRank, word0C, call.ram, r[5].uw[0] + 0x1ec);
                DC_MEMBER(SaveFishRank, fish, call.ram, r[6].uw[0] + 0x1e0) = DC_MEMBER(SaveFishRank, fish, call.ram, r[5].uw[0] + 0x1e0);
                DC_MEMBER(SaveFishRank, size, call.ram, r[6].uw[0] + 0x1e4) = f[2];
                DC_MEMBER(SaveFishRank, word08, call.ram, r[6].uw[0] + 0x1e8) = f[1];
                DC_MEMBER(SaveFishRank, word0C, call.ram, r[6].uw[0] + 0x1ec) = f[0];
                f[3] = DC_MEMBER(SetFishingRankFrame, swap.fish, call.ram, r[3].uw[0]);
                f[2] = DC_MEMBER(SetFishingRankFrame, swap.size, call.ram, r[3].uw[0] + 0x4);
                f[1] = DC_MEMBER(SetFishingRankFrame, swap.word08, call.ram, r[3].uw[0] + 0x8);
                f[0] = DC_MEMBER(SetFishingRankFrame, swap.word0C, call.ram, r[3].uw[0] + 0xc);
                DC_MEMBER(SaveFishRank, fish, call.ram, r[5].uw[0] + 0x1e0) = f[3];
                DC_MEMBER(SaveFishRank, size, call.ram, r[5].uw[0] + 0x1e4) = f[2];
                DC_MEMBER(SaveFishRank, word08, call.ram, r[5].uw[0] + 0x1e8) = f[1];
                DC_MEMBER(SaveFishRank, word0C, call.ram, r[5].uw[0] + 0x1ec) = f[0];
            L157f14:
                r[8].ud[0] = sx(r[8].uw[0] + 0x1);
            L157f18:
                r[3].ud[0] = sd(r[8].ud[0]) < 64 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x157e88))
                    return;
            }
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L157f28:
            r[3].ud[0] = sd(r[7].ud[0]) < 63 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x157e7c))
                return;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x157dc0, 0x157ddc, 0x157e88, 0x157e7c);

    // int CSaveData::AtraPartsGet(int, int): an Atla part got (its village's edit parts info).
    DC_ROUTINE(0x158660, "AtraPartsGet__9CSaveDataFii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x158684: goto L158684;
        case 0x1586ac: goto L1586ac;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[5];
        r[17] = r[6];
        if (call.callGuest(8, 0x157ff0, 0x158684)) // CSaveData::GetEditPartsInfo
            return;
    L158684:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[18];
            r[5] = r[17];
            if (call.callGuest(8, 0x158e00, 0x1586ac)) // GetEditAtraPartsData
                return;
        L1586ac:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L158744;
            }
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
            if (sd(r[3].ud[0]) > 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SavePartInfo, inUse, call.ram, r[16].uw[0])));
                if (r[3].ud[0] == 0)
                {
                    r[2].ud[0] = 5;
                    DC_FIELD(SavePartInfo, totalCount, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                }
                else
                {
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SavePartInfo, totalCount, call.ram, r[16].uw[0])));
                    DC_FIELD(SavePartInfo, totalCount, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[3].uw[0] + 0x5);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SavePartInfo, totalCount, call.ram, r[16].uw[0])));
                    r[3].ud[0] = sx(word(call, r[2].uw[0]));
                    r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                        DC_FIELD(SavePartInfo, totalCount, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    }
                }
                r[2].ud[0] = 1;
                DC_FIELD(SavePartInfo, inUse, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            else
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(SavePartInfo, inUse, call.ram, r[16].uw[0])));
                if (r[2].ud[0] != 0)
                {
                    r[2] = {};
                    goto L158744;
                }
                r[2].ud[0] = 1;
                DC_FIELD(SavePartInfo, inUse, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = 1;
        }
    L158744:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x158660, 0x158684, 0x1586ac);

    // void CMenuCursor::InitPos(): the menus' cursors put back at their first places.
    DC_ROUTINE(0x158ae0, "InitPos__11CMenuCursorFv", leaf, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x158aec: goto L158aec;
        case 0x158b14: goto L158b14;
        default: break;
        }
        r[5] = {};
        goto L158afc;
        for (;;)
        {
        L158aec:
            r[3].ud[0] = sx((r[5].uw[0] << 1) + r[4].uw[0]);
            DC_ELEMENT(CMenuCursor, cursor, call.ram, r[3].uw[0] + 0x2) = static_cast<uint16_t>(0);
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L158afc:
            r[3].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x158aec))
                return;
        }
        r[6] = {};
        goto L158b28;
        for (;;)
        {
        L158b14:
            r[5].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx((r[6].uw[0] << 1) + r[4].uw[0]);
            DC_ELEMENT(CMenuCursor, screen, call.ram, r[3].uw[0] + 0x16) = static_cast<uint16_t>(r[5].uw[0]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L158b28:
            r[3].ud[0] = sd(r[6].ud[0]) < 10 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x158b14))
                return;
        }
        DC_FIELD(CMenuCursor, screen[0], call.ram, r[4].uw[0]) = static_cast<uint16_t>(4);
        r[3].ud[0] = 6;
        DC_FIELD(CMenuCursor, screen[2], call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        DC_FIELD(CMenuCursor, screen[3], call.ram, r[4].uw[0]) = static_cast<uint16_t>(0);
        DC_FIELD(CMenuCursor, itemCategory, call.ram, r[4].uw[0]) = static_cast<uint16_t>(0);
        return;
    }
    DC_RESUMES(0x158ae0, 0x158aec, 0x158b14);

    // CObject::SetPosition(float *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x157b00, "SetPosition__7CObjectFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x157b14: goto L157b14;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x157b14)) // sceVu0CopyVector
            return;
    L157b14:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x157b00, 0x157b14);

    // GetEditAtraData(int, int): a leaf (no calls).
    DC_ROUTINE(0x158d80, "GetEditAtraData__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L158da0;
        }
        r[2] = {};
        goto L158df0;
    L158da0:
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 100 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L158dc0;
        }
        r[2] = {};
        goto L158df0;
    L158dc0:
        r[3].ud[0] = sx((r[4].uw[0] << 4) - r[4].uw[0]);
        r[2].ud[0] = 0x260000;
        r[3].ud[0] = sx(0x25af00u + ((r[3].uw[0] + (r[3].uw[0] << 2)) << 4));
        r[2].ud[0] = sx((((r[5].uw[0] << 1) + r[5].uw[0]) << 2) + r[3].uw[0]);
    L158df0:
        return;
    }

    // GetEditAtraPartsData(int, int): a leaf (no calls).
    DC_ROUTINE(0x158e00, "GetEditAtraPartsData__Fii", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L158e20;
        }
        r[2] = {};
        goto L158e6c;
    L158e20:
        if (sd(r[5].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[5].ud[0]) < 24 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L158e40;
        }
        r[2] = {};
        goto L158e6c;
    L158e40:
        r[2].ud[0] = 0x125c;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = 0x250000;
        r[3].ud[0] = sx(0x2540d0u + r[3].uw[0]);
        r[2].ud[0] = sx((((((r[5].uw[0] << 1) + r[5].uw[0]) << 4) - r[5].uw[0]) << 2) + r[3].uw[0]);
    L158e6c:
        return;
    }

    // GetEditAtraChipData(int, int): it calls GetEditAtraData.
    DC_ROUTINE(0x158e80, "GetEditAtraChipData__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x158e94: goto L158e94;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(r[5].uw[0] + 0x28);
        if (call.callGuest(8, 0x158d80, 0x158e94)) // GetEditAtraData
            return;
    L158e94:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x158e80, 0x158e94);

    // LensFlare(CTexture *, float *, unsigned char, unsigned char, unsigned char): it calls MGRotTransPers2D, fptosi,
    // setbilinear, set2DSprite, MGFillBox.
    DC_ROUTINE(0x158eb0, "LensFlare__FP8CTexturePfUcUcUc", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x158f08: goto L158f08;
        case 0x158f7c: goto L158f7c;
        case 0x158fa0: goto L158fa0;
        case 0x158fcc: goto L158fcc;
        case 0x159018: goto L159018;
        case 0x159054: goto L159054;
        case 0x158f58: goto L158f58;
        case 0x15911c: goto L15911c;
        case 0x159140: goto L159140;
        case 0x15915c: goto L15915c;
        default: break;
        }
        call.open(0x140, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        DC_MEMBER(LensFlareFrame, red, call.ram, call.sp() + 0xbf) = static_cast<uint8_t>(r[6].uw[0]);
        DC_MEMBER(LensFlareFrame, green, call.ram, call.sp() + 0xbe) = static_cast<uint8_t>(r[7].uw[0]);
        DC_MEMBER(LensFlareFrame, blue, call.ram, call.sp() + 0xbd) = static_cast<uint8_t>(r[8].uw[0]);
        if (r[22].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[6] = {};
            if (call.callGuest(8, 0x12e4e0, 0x158f08)) // MGRotTransPers2D
                return;
        L158f08:
            r[30] = r[2];
            r[16].ud[0] = sx(DC_MEMBER(LensFlareFrame, screen.x, call.ram, call.sp() + 0xc0));
            r[17].ud[0] = sx(DC_MEMBER(LensFlareFrame, screen.y, call.ram, call.sp() + 0xc4));
            r[3].ud[0] = 0x260000;
            r[3].ud[0] = 0x25df70;
            r[7].ud[0] = sx(call.sp() + 0xd0);
            lq(call.ram, r[3].uw[0], &r[6]);
            lq(call.ram, (r[3].uw[0] + 0x10), &r[3]);
            sq(call.ram, r[7].uw[0], &r[6]);
            sq(call.ram, (r[7].uw[0] + 0x10), &r[3]);
            r[3].ud[0] = 0x260000;
            r[3].ud[0] = 0x25df90;
            r[7].ud[0] = sx(call.sp() + 0xf0);
            lq(call.ram, r[3].uw[0], &r[6]);
            lq(call.ram, (r[3].uw[0] + 0x10), &r[3]);
            sq(call.ram, r[7].uw[0], &r[6]);
            sq(call.ram, (r[7].uw[0] + 0x10), &r[3]);
            r[21] = {};
            goto L159058;
            for (;;)
            {
            L158f58:
                r[3].ud[0] = sx((r[21].uw[0] << 2) + call.sp());
                f[20] = DC_MEMBER(LensFlareFrame, ghostPlaces[0], call.ram, r[3].uw[0] + 0xd0);
                r[2].ud[0] = 0x42800000;
                f[1] = r[2].uw[0];
                f[0] = DC_MEMBER(LensFlareFrame, ghostSizes[0], call.ram, r[3].uw[0] + 0xf0);
                f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x158f7c)) // fptosi
                    return;
            L158f7c:
                r[18] = r[2];
                r[2].ud[0] = sx(0x140u - r[16].uw[0]);
                f[0] = r[2].uw[0];
                f[12] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(f[0]), f[20]);
                if (call.callGuest(8, 0x1110b0, 0x158fa0)) // fptosi
                    return;
            L158fa0:
                r[23].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[18].uw[0]) >> 1));
                r[19].ud[0] = sx((r[2].uw[0] + r[16].uw[0]) - r[23].uw[0]);
                r[2].ud[0] = sx(0xe0u - r[17].uw[0]);
                f[0] = r[2].uw[0];
                f[12] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(f[0]), f[20]);
                if (call.callGuest(8, 0x1110b0, 0x158fcc)) // fptosi
                    return;
            L158fcc:
                r[20].ud[0] = sx((r[2].uw[0] + r[17].uw[0]) - r[23].uw[0]);
                if (r[30].ud[0] != 0)
                {
                    r[1].ud[0] = sd(r[16].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[16].ud[0]) < 640 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[1].ud[0] = sd(r[17].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] == 0)
                            {
                                r[1].ud[0] = sd(r[17].ud[0]) < 448 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[4].ud[0] = 1;
                                    if (call.callGuest(8, 0x15bc10, 0x159018)) // setbilinear
                                        return;
                                L159018:
                                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = 0;
                                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = 0;
                                    r[2].ud[0] = 0x40;
                                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[2].uw[0];
                                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[2].uw[0];
                                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[19].uw[0];
                                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = r[20].uw[0];
                                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[18].uw[0];
                                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[18].uw[0];
                                    r[4].ud[0] = 0;
                                    r[5] = r[22];
                                    r[6].ud[0] = sx(call.sp() + 0x110);
                                    r[7].ud[0] = sx(call.sp() + 0x120);
                                    if (call.callGuest(8, 0x15c000, 0x159054)) // set2DSprite
                                        return;
                                }
                            }
                        }
                    }
                }
            L159054:
                r[21].ud[0] = sx(r[21].uw[0] + 0x1);
            L159058:
                r[3].ud[0] = sd(r[21].ud[0]) < 8 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x158f58))
                    return;
            }
            if (r[30].ud[0] != 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[16].ud[0]) < 640 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[1].ud[0] = sd(r[17].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[1].ud[0] = sd(r[17].ud[0]) < 448 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[6] = {};
                                r[7] = {};
                                r[2].ud[0] = sd(r[16].ud[0]) < 320 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                {
                                    r[3].ud[0] = 0x140;
                                    r[2].ud[0] = sx(r[16].uw[0] - 0x140);
                                    r[6].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                                }
                                r[1].ud[0] = sd(r[16].ud[0]) < 320 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[6] = r[16];
                                }
                                r[2].ud[0] = sd(r[17].ud[0]) < 224 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                {
                                    r[3].ud[0] = 0xe0;
                                    r[2].ud[0] = sx(r[17].uw[0] - 0xe0);
                                    r[7].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                                }
                                r[1].ud[0] = sd(r[17].ud[0]) < 224 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[7] = r[17];
                                }
                                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[6].uw[0] + r[7].uw[0]) >> 1));
                                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                                f[0] = gpWord(call, -0x7c84);
                                f[20] = bozo::fdiv(call.ctx, f[1], f[0]);
                                f[12] = f[20];
                                if (call.callGuest(8, 0x1110b0, 0x15911c)) // fptosi
                                    return;
                            L15911c:
                                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = 0;
                                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = 0;
                                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = 0x2800;
                                r[2].ud[0] = 0xe00;
                                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[2].uw[0];
                                f[12] = f[20];
                                if (call.callGuest(8, 0x1110b0, 0x159140)) // fptosi
                                    return;
                            L159140:
                                r[8].ud[0] = r[2].ud[0] & 0xff;
                                r[4].ud[0] = sx(call.sp() + 0x130);
                                r[5].ud[0] = DC_MEMBER(LensFlareFrame, red, call.ram, call.sp() + 0xbf);
                                r[6].ud[0] = DC_MEMBER(LensFlareFrame, green, call.ram, call.sp() + 0xbe);
                                r[7].ud[0] = DC_MEMBER(LensFlareFrame, blue, call.ram, call.sp() + 0xbd);
                                if (call.callGuest(8, 0x12fa70, 0x15915c)) // MGFillBox
                                    return;
                            }
                        }
                    }
                }
            }
        }
    L15915c:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x140, saves);
    }
    DC_RESUMES(0x158eb0, 0x158f08, 0x158f7c, 0x158fa0, 0x158fcc, 0x159018, 0x159054, 0x158f58, 0x15911c, 0x159140,
               0x15915c);

    // CObjectFrame::SetRotAcceleration(CVector3<f>): a leaf (no calls).
    DC_ROUTINE(0x157ac0, "SetRotAcceleration__12CObjectFrameF11CVector3<f>", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        call.open(0x20, saves);
        r[6].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[5].uw[0], &r[3]);
        sq(call.ram, r[6].uw[0], &r[3]);
        r[5].ud[0] = sx(call.sp() + 0x0);
        lq(call.ram, r[6].uw[0], &r[3]);
        sq(call.ram, r[5].uw[0], &r[3]);
        lq(call.ram, r[6].uw[0], &r[3]);
        sq(call.ram, (r[4].uw[0] + 0x80), &r[3]);
        r[3].ud[0] = 1;
        DC_FIELD(CObjectFrame, changed, call.ram, r[4].uw[0]) = r[3].uw[0];
        call.close(0x20, saves);
    }
}
