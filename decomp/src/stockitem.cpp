// CStockItem, the save data's stock (save_data + 0x7FF8): items, weapons and attachments kept in town.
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

    // void CStockItem::Initialize(): the stock cleared.
    DC_ROUTINE(0x23f590, "Initialize__10CStockItemFv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23f5b0: goto L23f5b0;
        case 0x23f5c4: goto L23f5c4;
        case 0x23f5d8: goto L23f5d8;
        case 0x23f5ec: goto L23f5ec;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[5] = {};
        r[6].ud[0] = 0x78;
        if (call.callGuest(8, 0x103568, 0x23f5b0)) // memset
            return;
    L23f5b0:
        r[4].ud[0] = sx(r[16].uw[0] + 0x78);
        r[5] = {};
        r[6].ud[0] = 0x78;
        if (call.callGuest(8, 0x103568, 0x23f5c4)) // memset
            return;
    L23f5c4:
        r[4].ud[0] = sx(r[16].uw[0] + 0xf0);
        r[5] = {};
        r[6].ud[0] = 0x1d10;
        if (call.callGuest(8, 0x103568, 0x23f5d8)) // memset
            return;
    L23f5d8:
        r[4].ud[0] = sx(r[16].uw[0] + 0x1e00);
        r[5] = {};
        r[6].ud[0] = 0x3c0;
        if (call.callGuest(8, 0x103568, 0x23f5ec)) // memset
            return;
    L23f5ec:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x23f590, 0x23f5b0, 0x23f5c4, 0x23f5d8, 0x23f5ec);

    // int CStockItem::SearchSpace(int, int): a free place of a kind.
    DC_ROUTINE(0x23f600, "SearchSpace__10CStockItemFii", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2] = {};
        r[3].ud[0] = 2;
        if (r[6].ud[0] == r[3].ud[0])
            goto L23f690;
        r[3].ud[0] = 1;
        if (r[6].ud[0] == r[3].ud[0])
            goto L23f664;
        if (r[6].ud[0] == 0)
            goto L23f62c;
        goto L23f6b4;
    L23f62c:
        r[2].ud[0] = sx(r[5].uw[0] << 1);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        r[3].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L23f658;
        r[1].ud[0] = sd(r[2].ud[0]) < 256 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L23f658;
        goto L23f6b4;
    L23f658:
        r[2] = {};
        goto L23f6b4;
    L23f664:
        r[3].ud[0] = sx(r[5].uw[0] << 5);
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xf0)));
        r[3].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L23f6b4;
        r[2] = r[4];
        goto L23f6b4;
    L23f690:
        r[2].ud[0] = sx(r[5].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x1e00)));
        r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L23f6b4;
        r[2] = {};
        goto L23f6b4;
    L23f6b4:
        return;
    }

    // int CStockItem::GetNowModeSpace(int): the free places of a kind (SearchSpace).
    DC_ROUTINE(0x23ff90, "GetNowModeSpace__10CStockItemFi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x23fff0: goto L23fff0;
        case 0x23ffdc: goto L23ffdc;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[16].ud[0] = sx(0xffffffff);
        r[2].ud[0] = 0x290000;
        r[4].ud[0] = 0x296038;
        r[3].ud[0] = sx(call.sp() + 0x50);
        r[2].ud[0] = dword(call, r[4].uw[0]);
        f[0] = word(call, 0x296040);
        dword(call, r[3].uw[0]) = r[2].ud[0];
        word(call, r[3].uw[0] + 0x8) = f[0];
        r[17] = {};
        goto L240008;
    L23ffdc:
        r[4] = r[19];
        r[5] = r[17];
        r[6] = r[18];
        if (call.callGuest(8, 0x23f600, 0x23fff0)) // CStockItem::SearchSpace
            return;
    L23fff0:
        if (r[2].ud[0] != 0)
            goto L240004;
        r[16] = r[17];
        goto L240020;
    L240004:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L240008:
        r[2].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x50));
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x23ffdc))
                return;
            goto L23ffdc;
        }
    L240020:
        r[2] = r[16];
        call.close(0x60, saves);
    }
    DC_RESUMES(0x23ff90, 0x23fff0, 0x23ffdc);

    // void CStockItem::SetItemToPos(int, short *, short *): an item put at a place.
    DC_ROUTINE(0x23f6c0, "SetItemToPos__10CStockItemFiPsPs", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(r[5].uw[0] << 1);
        r[5].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
        half(call, r[5].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, r[6].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0] + 0x78)));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0])));
        half(call, r[5].uw[0] + 0x78) = static_cast<uint16_t>(r[3].uw[0]);
        half(call, r[7].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
        return;
    }

    // void CStockItem::GetItemInfo(int, short *, short *): the item at a place.
    DC_ROUTINE(0x23f6f0, "GetItemInfo__10CStockItemFiPsPs", leaf, none)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(r[5].uw[0] << 1);
        r[4].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0])));
        half(call, r[6].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x78)));
        half(call, r[7].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        return;
    }

    // void CStockItem::SetWepToPos(int, WEAPON_HAVE *): a weapon put at a place.
    DC_ROUTINE(0x23f710, "SetWepToPos__10CStockItemFiP11WEAPON_HAVE", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23f74c: goto L23f74c;
        case 0x23f760: goto L23f760;
        case 0x23f774: goto L23f774;
        default: break;
        }
        call.open(0x130, saves);
        r[17] = r[6];
        r[2].ud[0] = sx(r[5].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] + 0xf0);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[16];
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, 0x1033b0, 0x23f74c)) // memcpy
            return;
    L23f74c:
        r[4] = r[16];
        r[5] = r[17];
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, 0x1033b0, 0x23f760)) // memcpy
            return;
    L23f760:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, 0x1033b0, 0x23f774)) // memcpy
            return;
    L23f774:
        call.close(0x130, saves);
    }
    DC_RESUMES(0x23f710, 0x23f74c, 0x23f760, 0x23f774);

    // WEAPON_HAVE *CStockItem::GetWeaponInfo(int, WEAPON_HAVE *): the weapon at a place, copied.
    DC_ROUTINE(0x23f790, "GetWeaponInfo__10CStockItemFiP11WEAPON_HAVE", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x23f7bc: goto L23f7bc;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(r[5].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[4] = r[6];
        r[5].ud[0] = sx(r[2].uw[0] + 0xf0);
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, 0x1033b0, 0x23f7bc)) // memcpy
            return;
    L23f7bc:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x23f790, 0x23f7bc);

    // void CStockItem::SetAttachToPos(int, ATTACH_LIST *): an attachment put at a place.
    DC_ROUTINE(0x23f7d0, "SetAttachToPos__10CStockItemFiP11ATTACH_LIST", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23f804: goto L23f804;
        case 0x23f818: goto L23f818;
        case 0x23f82c: goto L23f82c;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[6];
        r[2].ud[0] = sx(r[5].uw[0] << 5);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[16].ud[0] = sx(r[2].uw[0] + 0x1e00);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5] = r[16];
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x23f804)) // memcpy
            return;
    L23f804:
        r[4] = r[16];
        r[5] = r[17];
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x23f818)) // memcpy
            return;
    L23f818:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x23f82c)) // memcpy
            return;
    L23f82c:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x23f7d0, 0x23f804, 0x23f818, 0x23f82c);

    // ATTACH_LIST *CStockItem::GetAttachInfo(int, ATTACH_LIST *): the attachment at a place, copied.
    DC_ROUTINE(0x23f850, "GetAttachInfo__10CStockItemFiP11ATTACH_LIST", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x23f874: goto L23f874;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(r[5].uw[0] << 5);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[4] = r[6];
        r[5].ud[0] = sx(r[2].uw[0] + 0x1e00);
        r[6].ud[0] = 0x20;
        if (call.callGuest(8, 0x1033b0, 0x23f874)) // memcpy
            return;
    L23f874:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x23f850, 0x23f874);

    // int CStockItem::SearchItem(int): an item's place in the stock (printed if none).
    DC_ROUTINE(0x23f890, "SearchItem__10CStockItemFi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x23f8e4: goto L23f8e4;
        case 0x23f948: goto L23f948;
        case 0x23f9a4: goto L23f9a4;
        case 0x23f9ec: goto L23f9ec;
        case 0x23fa04: goto L23fa04;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = sd(r[5].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L23f8b4;
        r[2] = {};
        goto L23fa08;
    L23f8b4:
        r[16] = {};
        if (sd(r[5].ud[0]) <= 0)
            goto L23f8cc;
        r[2].ud[0] = sd(r[5].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L23f8d8;
    L23f8cc:
        r[2].ud[0] = sd(r[5].ud[0]) < 257 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L23f924;
    L23f8d8:
        r[3] = {};
        goto L23f910;
    L23f8e4:
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xf0)));
        if (r[2].ud[0] != r[5].ud[0])
            goto L23f90c;
        r[16].ud[0] = 1;
        goto L23f9d4;
    L23f90c:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L23f910:
        r[2].ud[0] = sd(r[3].ud[0]) < 30 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x23f8e4))
                return;
            goto L23f8e4;
        }
        goto L23f9d4;
    L23f924:
        r[2].ud[0] = sd(r[5].ud[0]) < 81 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L23f980;
        r[1].ud[0] = sd(r[5].ud[0]) < 132 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L23f980;
        r[3] = {};
        goto L23f96c;
    L23f948:
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x1e00)));
        if (r[2].ud[0] != r[5].ud[0])
            goto L23f968;
        r[16].ud[0] = 1;
        goto L23f9d4;
    L23f968:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L23f96c:
        r[2].ud[0] = sd(r[3].ud[0]) < 30 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x23f948))
                return;
            goto L23f948;
        }
        goto L23f9d4;
    L23f980:
        r[2].ud[0] = sd(r[5].ud[0]) < 132 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L23f9d4;
        r[1].ud[0] = sd(r[5].ud[0]) < 256 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L23f9d4;
        r[3] = {};
        goto L23f9c8;
    L23f9a4:
        r[2].ud[0] = sx(r[3].uw[0] << 1);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        if (r[5].ud[0] != r[2].ud[0])
            goto L23f9c4;
        r[16].ud[0] = 1;
        goto L23f9d4;
    L23f9c4:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L23f9c8:
        r[2].ud[0] = sd(r[3].ud[0]) < 60 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x23f9a4))
                return;
            goto L23f9a4;
        }
    L23f9d4:
        if (r[16].ud[0] == 0)
            goto L23f9f4;
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29fc00;
        if (call.callGuest(8, 0x104698, 0x23f9ec)) // printf
            return;
    L23f9ec:
        goto L23fa04;
    L23f9f4:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29fc20;
        if (call.callGuest(8, 0x104698, 0x23fa04)) // printf
            return;
    L23fa04:
        r[2] = r[16];
    L23fa08:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x23f890, 0x23f8e4, 0x23f948, 0x23f9a4, 0x23f9ec, 0x23fa04);

    // int GetNowItemNum(short, ITEM_PACK *): how many of an item a pack holds.
    DC_ROUTINE(0x232130, "GetNowItemNum__FsP9ITEM_PACK", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x232140: goto L232140;
        case 0x232180: goto L232180;
        default: break;
        }
        r[2] = {};
        r[7] = {};
        goto L232164;
    L232140:
        r[3].ud[0] = sx(r[7].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xe)));
        r[3].ud[0] = r[4].ud[0] << 48;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 48);
        if (r[6].ud[0] != r[3].ud[0])
            goto L232160;
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L232160:
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L232164:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
        r[3].ud[0] = sd(r[7].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x232140))
                return;
            goto L232140;
        }
        r[8] = {};
        goto L2321a8;
    L232180:
        r[3].ud[0] = sx(r[8].uw[0] << 1);
        r[7].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x2)));
        r[3].ud[0] = r[4].ud[0] << 48;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 48);
        if (r[6].ud[0] != r[3].ud[0])
            goto L2321a4;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x8)));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
    L2321a4:
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L2321a8:
        r[3].ud[0] = sd(r[8].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x232180))
                return;
            goto L232180;
        }
        return;
    }
    DC_RESUMES(0x232130, 0x232140, 0x232180);

    // void WepDataListToHaveCopy(int, WEAPON_HAVE *): a weapon made from its data list entry (a weapon got).
    DC_ROUTINE(0x232490, "WepDataListToHaveCopy__FiP11WEAPON_HAVE", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2324d8: goto L2324d8;
        case 0x2324f0: goto L2324f0;
        case 0x232544: goto L232544;
        case 0x232590: goto L232590;
        case 0x2325c8: goto L2325c8;
        case 0x2325d8: goto L2325d8;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        if (r[17].ud[0] == 0)
            goto L232628;
        if (sd(r[18].ud[0]) <= 0)
            goto L232628;
        r[1].ud[0] = sd(r[18].ud[0]) < 81 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L2324cc;
        r[18].ud[0] = sx(r[18].uw[0] + 0x100);
    L2324cc:
        r[4] = r[18];
        if (call.callGuest(8, 0x1d0f50, 0x2324d8)) // GetWeaponData
            return;
    L2324d8:
        r[16] = r[2];
        r[4] = r[17];
        r[5] = {};
        r[6].ud[0] = 0xf8;
        if (call.callGuest(8, 0x103568, 0x2324f0)) // memset
            return;
    L2324f0:
        half(call, r[17].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x2)));
        half(call, r[17].uw[0] + 0x4) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x4)));
        half(call, r[17].uw[0] + 0x6) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x6)));
        half(call, r[17].uw[0] + 0x8) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x8)));
        half(call, r[17].uw[0] + 0xa) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
        half(call, r[17].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0xc)));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        word(call, r[17].uw[0] + 0x10) = f[0];
        r[4].ud[0] = 5;
        r[5] = {};
        r[6] = {};
        goto L232574;
    L232544:
        r[2].ud[0] = sx(r[6].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x12)));
        r[2].ud[0] = sx(r[6].uw[0] + r[17].uw[0]);
        byte(call, r[2].uw[0] + 0x17) = static_cast<uint8_t>(r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x17)));
        r[1].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L232570;
        r[5] = r[2];
        r[4] = r[6];
    L232570:
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L232574:
        r[2].ud[0] = sd(r[6].ud[0]) < 5 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x232544))
                return;
            goto L232544;
        }
        byte(call, r[17].uw[0] + 0x16) = static_cast<uint8_t>(r[4].uw[0]);
        r[4] = {};
        goto L2325a8;
    L232590:
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x1c)));
        r[2].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        byte(call, r[2].uw[0] + 0x1c) = static_cast<uint8_t>(r[3].uw[0]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L2325a8:
        r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x232590))
                return;
            goto L232590;
        }
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x38)));
        half(call, r[17].uw[0] + 0xee) = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0])));
        if (call.callGuest(8, 0x1f3dc0, 0x2325c8)) // IsDefaultWeapon
            return;
    L2325c8:
        if (sd(r[2].ud[0]) >= 0)
            goto L232628;
        if (call.callGuest(8, 0x1046f8, 0x2325d8)) // rand
            return;
    L2325d8:
        r[3].ud[0] = 0x3e8;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[4].ud[0] = call.ctx->hi;
        r[1].ud[0] = sd(r[4].ud[0]) < 1000 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L232628;
        r[1].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L232610;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0xee)));
        r[3].ud[0] = r[3].ud[0] | 0x200;
        half(call, r[17].uw[0] + 0xee) = static_cast<uint16_t>(r[3].uw[0]);
    L232610:
        r[1].ud[0] = sd(r[4].ud[0]) < 990 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L232628;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[17].uw[0] + 0xee)));
        r[3].ud[0] = r[3].ud[0] | 0x100;
        half(call, r[17].uw[0] + 0xee) = static_cast<uint16_t>(r[3].uw[0]);
    L232628:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x232490, 0x2324d8, 0x2324f0, 0x232544, 0x232590, 0x2325c8, 0x2325d8);

    // void PlusAttachmentVolume(ATTACH_LIST *, ATTACH_LIST *, float): an attachment's values added to another's,
    // scaled.
    DC_ROUTINE(0x225810, "PlusAttachmentVolume__FP11ATTACH_LISTP11ATTACH_LISTf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x225880: goto L225880;
        case 0x225844: goto L225844;
        case 0x2258d8: goto L2258d8;
        case 0x2258a0: goto L2258a0;
        case 0x225930: goto L225930;
        case 0x2258f8: goto L2258f8;
        default: break;
        }
        call.open(0x60, saves);
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        f[20] = f[12];
        r[16] = {};
        goto L225888;
    L225844:
        r[3].ud[0] = sx(r[16].uw[0] << 1);
        r[2].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x8)));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[20]);
        r[19].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x8)));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x225880)) // fptosi
            return;
    L225880:
        half(call, r[19].uw[0] + 0x8) = static_cast<uint16_t>(r[2].uw[0]);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L225888:
        r[3].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x225844))
                return;
            goto L225844;
        }
        r[16] = {};
        goto L2258e0;
    L2258a0:
        r[2].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x10)));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[20]);
        r[19].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[19].uw[0] + 0x10)));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x2258d8)) // fptosi
            return;
    L2258d8:
        byte(call, r[19].uw[0] + 0x10) = static_cast<uint8_t>(r[2].uw[0]);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L2258e0:
        r[3].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2258a0))
                return;
            goto L2258a0;
        }
        r[16] = {};
        goto L225938;
    L2258f8:
        r[2].ud[0] = sx(r[16].uw[0] + r[17].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x15)));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[20]);
        r[19].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[19].uw[0] + 0x15)));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x225930)) // fptosi
            return;
    L225930:
        byte(call, r[19].uw[0] + 0x15) = static_cast<uint8_t>(r[2].uw[0]);
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L225938:
        r[3].ud[0] = sd(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x2258f8))
                return;
            goto L2258f8;
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x225810, 0x225880, 0x225844, 0x2258d8, 0x2258a0, 0x225930, 0x2258f8);

    // TransWepNoNewToOld(int): it calls printf.
    DC_ROUTINE(0x2256e0, "TransWepNoNewToOld__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x225704: goto L225704;
        case 0x2257f0: goto L2257f0;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29ee10;
        r[5] = r[16];
        if (call.callGuest(8, 0x104698, 0x225704)) // printf
            return;
    L225704:
        r[2].ud[0] = sd(r[16].ud[0]) < 257 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L2257dc;
        if (r[2].ud[0] != 0)
            goto L225730;
        r[1].ud[0] = sd(r[16].ud[0]) < 278 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L225730;
        r[16].ud[0] = sx(r[16].uw[0] - 0x100);
        goto L2257dc;
    L225730:
        r[2].ud[0] = sd(r[16].ud[0]) < 299 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L225754;
        r[1].ud[0] = sd(r[16].ud[0]) < 311 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L225754;
        r[16].ud[0] = sx(r[16].uw[0] - 0x116);
        goto L2257dc;
    L225754:
        r[2].ud[0] = sd(r[16].ud[0]) < 314 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L225778;
        r[1].ud[0] = sd(r[16].ud[0]) < 327 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L225778;
        r[16].ud[0] = sx(r[16].uw[0] - 0x119);
        goto L2257dc;
    L225778:
        r[2].ud[0] = sd(r[16].ud[0]) < 331 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L22579c;
        r[1].ud[0] = sd(r[16].ud[0]) < 343 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L22579c;
        r[16].ud[0] = sx(r[16].uw[0] - 0x11d);
        goto L2257dc;
    L22579c:
        r[2].ud[0] = sd(r[16].ud[0]) < 347 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L2257c0;
        r[1].ud[0] = sd(r[16].ud[0]) < 359 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L2257c0;
        r[16].ud[0] = sx(r[16].uw[0] - 0x121);
        goto L2257dc;
    L2257c0:
        r[2].ud[0] = sd(r[16].ud[0]) < 363 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L2257dc;
        r[1].ud[0] = sd(r[16].ud[0]) < 374 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L2257dc;
        r[16].ud[0] = sx(r[16].uw[0] - 0x125);
    L2257dc:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29ee30;
        r[5] = r[16];
        if (call.callGuest(8, 0x104698, 0x2257f0)) // printf
            return;
    L2257f0:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x2256e0, 0x225704, 0x2257f0);
}
