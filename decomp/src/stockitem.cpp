// CStockItem, the save data's stock (save_data + 0x7FF8): items, weapons and attachments kept in town.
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
        if (r[6].ud[0] != r[3].ud[0])
        {
            if (r[6].ud[0] != 0)
            {
                goto L23f6b4;
            }
            r[2].ud[0] = sx(r[5].uw[0] << 1);
            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
            r[3].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[2].ud[0]) < 256 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    goto L23f6b4;
                }
            }
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = sx(r[5].uw[0] << 5);
            r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xf0)));
            r[3].ud[0] = sd(r[4].ud[0]) < 257 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[2] = r[4];
                goto L23f6b4;
            L23f690:
                r[2].ud[0] = sx(r[5].uw[0] << 5);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x1e00)));
                r[1].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2] = {};
                    goto L23f6b4;
                }
            }
        }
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
        f[0] = stockModeSpaces(call.ram).mode2Places;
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
        if (r[2].ud[0] == 0)
        {
            r[16] = r[17];
        }
        else
        {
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
        }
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
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[16] = {};
            if (sd(r[5].ud[0]) > 0)
            {
                r[2].ud[0] = sd(r[5].ud[0]) < 81 ? 1 : 0;
                if (r[2].ud[0] != 0)
                    goto L23f8d8;
            }
            r[2].ud[0] = sd(r[5].ud[0]) < 257 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
            L23f8d8:
                r[3] = {};
                goto L23f910;
            L23f8e4:
                r[2].ud[0] = sx(r[3].uw[0] << 5);
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xf0)));
                if (r[2].ud[0] == r[5].ud[0])
                {
                    r[16].ud[0] = 1;
                    goto L23f9d4;
                }
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L23f910:
                r[2].ud[0] = sd(r[3].ud[0]) < 30 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x23f8e4))
                        return;
                    goto L23f8e4;
                }
            }
            else
            {
                r[2].ud[0] = sd(r[5].ud[0]) < 81 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < 132 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3] = {};
                        goto L23f96c;
                    L23f948:
                        r[2].ud[0] = sx(r[3].uw[0] << 5);
                        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x1e00)));
                        if (r[2].ud[0] == r[5].ud[0])
                        {
                            r[16].ud[0] = 1;
                            goto L23f9d4;
                        }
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
                    }
                }
                r[2].ud[0] = sd(r[5].ud[0]) < 132 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < 256 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3] = {};
                        goto L23f9c8;
                    L23f9a4:
                        r[2].ud[0] = sx(r[3].uw[0] << 1);
                        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                        if (r[5].ud[0] == r[2].ud[0])
                        {
                            r[16].ud[0] = 1;
                            goto L23f9d4;
                        }
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L23f9c8:
                        r[2].ud[0] = sd(r[3].ud[0]) < 60 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x23f9a4))
                                return;
                            goto L23f9a4;
                        }
                    }
                }
            }
        L23f9d4:
            if (r[16].ud[0] != 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29fc00;
                if (call.callGuest(8, 0x104698, 0x23f9ec)) // printf
                    return;
            L23f9ec:
            }
            else
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29fc20;
                if (call.callGuest(8, 0x104698, 0x23fa04)) // printf
                    return;
            }
        L23fa04:
            r[2] = r[16];
        }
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
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        }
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
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x8)));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        }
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
        if (r[17].ud[0] != 0)
        {
            if (sd(r[18].ud[0]) > 0)
            {
                r[1].ud[0] = sd(r[18].ud[0]) < 81 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[18].ud[0] = sx(r[18].uw[0] + 0x100);
                }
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
                DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[18].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x2)));
                DC_FIELD(WeaponHave, half04, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x4)));
                DC_FIELD(WeaponHave, half06, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x6)));
                DC_FIELD(WeaponHave, half08, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0] + 0x8)));
                DC_FIELD(WeaponHave, half0A, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
                DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, maxWhp, call.ram, r[17].uw[0])));
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                DC_FIELD(WeaponHave, word10, call.ram, r[17].uw[0]) = f[0];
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
                if (r[1].ud[0] != 0)
                {
                    r[5] = r[2];
                    r[4] = r[6];
                }
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L232574:
                r[2].ud[0] = sd(r[6].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x232544))
                        return;
                    goto L232544;
                }
                DC_FIELD(WeaponHave, element, call.ram, r[17].uw[0]) = static_cast<uint8_t>(r[4].uw[0]);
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
                DC_FIELD(WeaponHave, statusFlags, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
                if (call.callGuest(8, 0x1f3dc0, 0x2325c8)) // IsDefaultWeapon
                    return;
            L2325c8:
                if (sd(r[2].ud[0]) < 0)
                {
                    if (call.callGuest(8, 0x1046f8, 0x2325d8)) // rand
                        return;
                L2325d8:
                    r[3].ud[0] = 0x3e8;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[4].ud[0] = call.ctx->hi;
                    r[1].ud[0] = sd(r[4].ud[0]) < 1000 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[1].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[17].uw[0])));
                            r[3].ud[0] = r[3].ud[0] | 0x200;
                            DC_FIELD(WeaponHave, statusFlags, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                        }
                        r[1].ud[0] = sd(r[4].ud[0]) < 990 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[17].uw[0])));
                            r[3].ud[0] = r[3].ud[0] | 0x100;
                            DC_FIELD(WeaponHave, statusFlags, call.ram, r[17].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                        }
                    }
                }
            }
        }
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
        if (r[2].ud[0] == 0)
        {
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 278 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16].ud[0] = sx(r[16].uw[0] - 0x100);
                    goto L2257dc;
                }
            }
            r[2].ud[0] = sd(r[16].ud[0]) < 299 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 311 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16].ud[0] = sx(r[16].uw[0] - 0x116);
                    goto L2257dc;
                }
            }
            r[2].ud[0] = sd(r[16].ud[0]) < 314 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 327 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16].ud[0] = sx(r[16].uw[0] - 0x119);
                    goto L2257dc;
                }
            }
            r[2].ud[0] = sd(r[16].ud[0]) < 331 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 343 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16].ud[0] = sx(r[16].uw[0] - 0x11d);
                    goto L2257dc;
                }
            }
            r[2].ud[0] = sd(r[16].ud[0]) < 347 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 359 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16].ud[0] = sx(r[16].uw[0] - 0x121);
                    goto L2257dc;
                }
            }
            r[2].ud[0] = sd(r[16].ud[0]) < 363 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 374 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16].ud[0] = sx(r[16].uw[0] - 0x125);
                }
            }
        }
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

    // DeleteItemAfterUseItem(short, ITEM_PACK *): a leaf (no calls).
    DC_ROUTINE(0x2321c0, "DeleteItemAfterUseItem__FsP9ITEM_PACK", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x2321d0: goto L2321d0;
        case 0x23222c: goto L23222c;
        default: break;
        }
        r[7] = {};
        r[8] = {};
        goto L232208;
    L2321d0:
        r[3].ud[0] = sx(r[8].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[9].ud[0] = sx(r[3].uw[0] + 0xe);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0xe)));
        r[3].ud[0] = r[4].ud[0] << 48;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 48);
        if (r[6].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(0xffffffff);
            half(call, r[9].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[7].ud[0] = 1;
        }
        else
        {
            r[8].ud[0] = sx(r[8].uw[0] + 0x1);
        L232208:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[5].uw[0])));
            r[3].ud[0] = sd(r[8].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x2321d0))
                    return;
                goto L2321d0;
            }
        }
        if (r[7].ud[0] == 0)
        {
            r[8] = {};
            goto L232278;
        L23222c:
            r[3].ud[0] = sx(r[8].uw[0] << 1);
            r[7].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[9].ud[0] = sx(r[7].uw[0] + 0x2);
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x2)));
            r[3].ud[0] = r[4].ud[0] << 48;
            r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 48);
            if (r[6].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x8)));
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                half(call, r[7].uw[0] + 0x8) = static_cast<uint16_t>(r[3].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x8)));
                if (sd(r[3].ud[0]) > 0)
                    goto L232284;
                r[3].ud[0] = sx(0xffffffff);
                half(call, r[9].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                goto L232284;
            }
            r[8].ud[0] = sx(r[8].uw[0] + 0x1);
        L232278:
            r[3].ud[0] = sd(r[8].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x23222c))
                    return;
                goto L23222c;
            }
        }
    L232284:
        return;
    }
    DC_RESUMES(0x2321c0, 0x2321d0, 0x23222c);

    // AttachDataListToHaveCopy(int, ATTACH_LIST *): it calls GetAttachData, memcpy.
    DC_ROUTINE(0x232650, "AttachDataListToHaveCopy__FiP11ATTACH_LIST", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x232690: goto L232690;
        case 0x2326a4: goto L2326a4;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[5];
        r[3].ud[0] = sd(r[4].ud[0]) < 81 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L232678;
        r[3].ud[0] = sd(r[4].ud[0]) < 132 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
        L232678:
        }
        else
        {
            if (r[16].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1d0ef0, 0x232690)) // GetAttachData
                    return;
            L232690:
                r[4] = r[16];
                r[5] = r[2];
                r[6].ud[0] = 0x20;
                if (call.callGuest(8, 0x1033b0, 0x2326a4)) // memcpy
                    return;
            }
        }
    L2326a4:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x232650, 0x232690, 0x2326a4);

    // ItemDataToHaveCopy(int): it calls GetItemData, rand, printf.
    DC_ROUTINE(0x2326c0, "ItemDataToHaveCopy__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x232700: goto L232700;
        case 0x23272c: goto L23272c;
        case 0x23277c: goto L23277c;
        case 0x2327a8: goto L2327a8;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[2].ud[0] = sd(r[16].ud[0]) < 132 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 257 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L2326f8;
        }
        r[2] = {};
        goto L2327ac;
    L2326f8:
        if (call.callGuest(8, 0x1d0e80, 0x232700)) // GetItemData
            return;
    L232700:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xa)));
            r[2].ud[0] = 0xeb;
            if (r[16].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x1046f8, 0x23272c)) // rand
                    return;
            L23272c:
                r[3].ud[0] = 0x168;
                bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                r[3].ud[0] = call.ctx->hi;
                r[1].ud[0] = sd(r[3].ud[0]) < 180 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] + 0xb4);
                }
                r[2].ud[0] = sx(r[3].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                r[17].ud[0] = sx(r[2].uw[0] << 2);
            }
            r[2].ud[0] = sd(r[16].ud[0]) < 132 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[16].ud[0]) < 136 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x1046f8, 0x23277c)) // rand
                        return;
                L23277c:
                    r[3].ud[0] = 5;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[2].ud[0] = call.ctx->hi;
                    r[17].ud[0] = sx(r[2].uw[0] + 0x3);
                }
            }
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29f258;
            r[5] = r[17];
            if (call.callGuest(8, 0x104698, 0x2327a8)) // printf
                return;
        L2327a8:
            r[2] = r[17];
        }
    L2327ac:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x2326c0, 0x232700, 0x23272c, 0x23277c, 0x2327a8);

    // DrawFullSizePicture(CTexture *, int, int, int): it calls DrawMenu2DSprite.
    DC_ROUTINE(0x2327d0, "DrawFullSizePicture__FP8CTextureiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x232814: goto L232814;
        default: break;
        }
        call.open(0x20, saves);
        if (r[4].ud[0] != 0)
        {
            r[1].ud[0] = 0x1da0000;
            r[3].ud[0] = sx(menuDispRc(call.ram).h);
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(menuDispRc(call.ram).w);
            word(call, call.sp() + 0x10) = r[5].uw[0];
            word(call, call.sp() + 0x14) = r[6].uw[0];
            word(call, call.sp() + 0x18) = r[2].uw[0];
            word(call, call.sp() + 0x1c) = r[3].uw[0];
            r[5].ud[0] = sx(call.sp() + 0x10);
            r[2].ud[0] = 0x1da0000;
            r[6].ud[0] = 0x1da6a90;
            if (call.callGuest(8, 0x22cf20, 0x232814)) // DrawMenu2DSprite
                return;
        }
    L232814:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x2327d0, 0x232814);

    // EastKingTextureEnter(): it calls ReadBGSync, SndBgmSyncBG, GetReadBGFile, sprintf, GetPackFile,
    // CTextureManager::DeleteTextureBlock, CTextureManager::CleanUpTextureList, CTextureManager::LoadTextureBlockEX and
    // others.
    DC_ROUTINE(0x232830, "EastKingTextureEnter__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x232858: goto L232858;
        case 0x232868: goto L232868;
        case 0x232880: goto L232880;
        case 0x2328c0: goto L2328c0;
        case 0x2328d4: goto L2328d4;
        case 0x232908: goto L232908;
        case 0x23291c: goto L23291c;
        case 0x232938: goto L232938;
        case 0x232948: goto L232948;
        case 0x232960: goto L232960;
        case 0x232994: goto L232994;
        case 0x232a24: goto L232a24;
        case 0x232a70: goto L232a70;
        case 0x232aa4: goto L232aa4;
        case 0x232b24: goto L232b24;
        case 0x232b70: goto L232b70;
        case 0x232b94: goto L232b94;
        case 0x232c00: goto L232c00;
        case 0x232c48: goto L232c48;
        default: break;
        }
        call.open(0xb0, saves);
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKing.ready));
        if (r[3].ud[0] == 0)
        {
            if (call.callGuest(8, 0x13ee30, 0x232858)) // ReadBGSync
                return;
        L232858:
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x159ab0, 0x232868)) // SndBgmSyncBG
                    return;
            L232868:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x290000;
                    r[5].ud[0] = 0x295660;
                    r[4].ud[0] = sx(call.sp() + 0x30);
                    r[3].ud[0] = 2;
                L232880:
                    lq(call.ram, r[5].uw[0], &r[2]);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                    sq(call.ram, r[4].uw[0], &r[2]);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                    if (sd(r[3].ud[0]) > 0)
                    {
                        if (call.checkpoint(32, 0x232880))
                            return;
                        goto L232880;
                    }
                    f[2] = word(call, r[5].uw[0]);
                    word(call, r[4].uw[0]) = f[2];
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(world().eastKing.argument);
                    word(call, call.sp() + 0x34) = r[2].uw[0];
                    word(call, call.sp() + 0x40) = r[2].uw[0];
                    r[4] = {};
                    if (call.callGuest(8, 0x13ec60, 0x2328c0)) // GetReadBGFile
                        return;
                L2328c0:
                    r[16] = r[2];
                    r[2].ud[0] = 0x290000;
                    r[5].ud[0] = 0x295690;
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[3].ud[0] = 4;
                L2328d4:
                    lq(call.ram, r[5].uw[0], &r[2]);
                    r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                    sq(call.ram, r[4].uw[0], &r[2]);
                    r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                    if (sd(r[3].ud[0]) > 0)
                    {
                        if (call.checkpoint(32, 0x2328d4))
                            return;
                        goto L2328d4;
                    }
                    r[1].ud[0] = 0x1db0000;
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(world().eastKing.which));
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x105058, 0x232908)) // sprintf
                        return;
                L232908:
                    r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    r[6] = {};
                    if (call.callGuest(8, 0x13f720, 0x23291c)) // GetPackFile
                        return;
                L23291c:
                    word(call, call.sp() + 0x3c) = r[2].uw[0];
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[1].ud[0] = 0x1db0000;
                    r[5].ud[0] = sx(world().eastKing.argument);
                    if (call.callGuest(8, 0x133700, 0x232938)) // CTextureManager::DeleteTextureBlock
                        return;
                L232938:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    if (call.callGuest(8, 0x133a60, 0x232948)) // CTextureManager::CleanUpTextureList
                        return;
                L232948:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6].ud[0] = sx(call.sp() + 0x30);
                    if (call.callGuest(8, 0x1340c0, 0x232960)) // CTextureManager::LoadTextureBlockEX
                        return;
                L232960:
                    r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x90));
                    r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                    r[3].ud[0] = sx(r[2].uw[0] << 4);
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(world().eastKing.buffer);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[17].ud[0] = sx(r[2].uw[0] + 0x10);
                    r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29f288;
                    r[6] = {};
                    if (call.callGuest(8, 0x13f720, 0x232994)) // GetPackFile
                        return;
                L232994:
                    r[16] = r[2];
                    r[2].ud[0] = 0x46;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).cols = r[2].uw[0];
                    r[2].ud[0] = 0xa;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).rows = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).lineCount = 0;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).textWidthPx = 0;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).textHeightPx = 0;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).fade = 0;
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).fadeIn = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    f[0] = eastKingMsgCls(call.ram).textSpeedNormal;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).textSpeed = f[0];
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).pageEnd = 0;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).shownChars = 0;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).entriesDone = 0;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).pageStart = 0;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).pageLast = 0;
                    r[2].ud[0] = 0x1db0000;
                    r[4].ud[0] = 0x1da9080;
                    if (call.callGuest(8, 0x14f590, 0x232a24)) // ClsMes::InitMesWinTbl
                        return;
                L232a24:
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(eastKingMsgCls(call.ram).clutNow);
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).clutDefault = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).waitFrames = 0;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).pageFrames = 0;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).pageAutoFrames = 0;
                    r[2].ud[0] = sx(0xffffffff);
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).mesId = r[2].uw[0];
                    r[2].ud[0] = 0x80;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).alpha = r[2].uw[0];
                    r[5] = {};
                    goto L232a8c;
                L232a70:
                    r[4].ud[0] = sx(0xffffffff);
                    r[3].ud[0] = sx(r[5].uw[0] << 2);
                    r[2].ud[0] = 0x1db0000;
                    r[2].ud[0] = 0x1daa760;
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    word(call, r[2].uw[0]) = r[4].uw[0];
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                L232a8c:
                    r[2].ud[0] = sd(r[5].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x232a70))
                            return;
                        goto L232a70;
                    }
                    r[4] = {};
                    goto L232abc;
                L232aa4:
                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                    r[2].ud[0] = 0x1db0000;
                    r[2].ud[0] = 0x1daa788;
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    word(call, r[2].uw[0]) = 0;
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L232abc:
                    r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x232aa4))
                            return;
                        goto L232aa4;
                    }
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).number = 0;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).numberSigned = 0;
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).numberZero = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).numberNarrow = 0;
                    r[2].ud[0] = sx(0xffffffff);
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).extraW = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).extraH = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).cursorLine = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).cursorY = 0;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).cursorOnly = 0;
                    r[4] = {};
                    goto L232b50;
                L232b24:
                    r[3].ud[0] = sx(0xffffffff);
                    r[5].ud[0] = sx(r[4].uw[0] << 3);
                    r[2].ud[0] = 0x1db0000;
                    r[2].ud[0] = 0x1daa7d0;
                    r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                    word(call, r[2].uw[0]) = r[3].uw[0];
                    r[2].ud[0] = 0x1db0000;
                    r[2].ud[0] = 0x1daa7d4;
                    r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                    word(call, r[2].uw[0]) = r[3].uw[0];
                    r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                L232b50:
                    r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x232b24))
                            return;
                        goto L232b24;
                    }
                    r[2].ud[0] = 0x1db0000;
                    r[4].ud[0] = 0x1da9080;
                    r[5].ud[0] = 4;
                    if (call.callGuest(8, 0x14dbb0, 0x232b70)) // ClsMes::SetMesFukidashi
                        return;
                L232b70:
                    r[4].ud[0] = sx(call.sp() + 0xa8);
                    f[0] = gpWord(call, -0x7638);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7634))));
                    r[2].ud[0] = byte(call, call.gpRelative(-0x7632));
                    word(call, r[4].uw[0]) = f[0];
                    half(call, r[4].uw[0] + 0x4) = static_cast<uint16_t>(r[3].uw[0]);
                    byte(call, r[4].uw[0] + 0x6) = static_cast<uint8_t>(r[2].uw[0]);
                    if (call.callGuest(8, 0x22ba00, 0x232b94)) // GetMenuLangFlag
                        return;
                L232b94:
                    r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0xa8)));
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).cellW = r[2].uw[0];
                    r[2].ud[0] = 0x16;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).cellH = r[2].uw[0];
                    r[2].ud[0] = 0x1e;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).maxCols = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).textSpeed = 0;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).textSpeedNormal = 0;
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).centerText = r[2].uw[0];
                    r[2].ud[0] = 0x1a;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).fontTexture = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).glyphBuf = r[17].uw[0];
                    r[2].ud[0] = 0x1db0000;
                    r[4].ud[0] = 0x1da9080;
                    r[5] = r[16];
                    if (call.callGuest(8, 0x14da00, 0x232c00)) // ClsMes::SetBuff
                        return;
                L232c00:
                    r[2].ud[0] = sx(0xffffffff);
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).mesId = r[2].uw[0];
                    r[2].ud[0] = 0x10;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).word2C = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).word30 = r[2].uw[0];
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x1db0000;
                    eastKingMsgCls(call.ram).endCursor = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    world().eastKing.ready = static_cast<uint16_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1db0000;
                    world().eastKingMsg.shown = static_cast<uint16_t>(r[2].uw[0]);
                    r[4] = {};
                    if (call.callGuest(8, 0x159b30, 0x232c48)) // SndBgmPlay
                        return;
                }
            }
        }
    L232c48:
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x232830, 0x232858, 0x232868, 0x232880, 0x2328c0, 0x2328d4, 0x232908, 0x23291c, 0x232938, 0x232948,
               0x232960, 0x232994, 0x232a24, 0x232a70, 0x232aa4, 0x232b24, 0x232b70, 0x232b94, 0x232c00, 0x232c48);

    // GetActCnt(): it calls rand.
    DC_ROUTINE(0x2400e0, "GetActCnt__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2400f8: goto L2400f8;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = 0x14;
        if (call.callGuest(8, 0x1046f8, 0x2400f8)) // rand
            return;
    L2400f8:
        r[3].ud[0] = 0x64;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x2400e0, 0x2400f8);

    // GetActCnt2(): it calls rand.
    DC_ROUTINE(0x240130, "GetActCnt2__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x240148: goto L240148;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = 0x14;
        if (call.callGuest(8, 0x1046f8, 0x240148)) // rand
            return;
    L240148:
        r[3].ud[0] = 0x1e;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x240130, 0x240148);

    // CFish::FindFood(): it calls CFish::GetPosition, DistVector, rand_check.
    DC_ROUTINE(0x240180, "FindFood__5CFishFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2401b4: goto L2401b4;
        case 0x2401ec: goto L2401ec;
        case 0x24022c: goto L24022c;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(DC_FIELD(CFish, foodKind, call.ram, r[4].uw[0]));
        if (sd(r[2].ud[0]) < 0)
        {
            r[2] = {};
        }
        else
        {
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x240fd0, 0x2401b4)) // C::GetPosition
                return;
        L2401b4:
            f[1] = DC_FIELD(CFish, foodRange, call.ram, r[16].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L2401dc;
            }
            r[2] = {};
            goto L240238;
        L2401dc:
            r[4].ud[0] = sx(r[16].uw[0] + 0x90);
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x123590, 0x2401ec)) // DistVector
                return;
        L2401ec:
            f[1] = DC_FIELD(CFish, foodRange, call.ram, r[16].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L24020c;
            }
            r[2] = {};
            goto L240238;
        L24020c:
            r[2].ud[0] = sx(DC_FIELD(CFish, foodKind, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            f[1] = gpWord(call, -0x7d70);
            f[0] = word(call, r[2].uw[0] + 0x18);
            f[12] = bozo::fmul(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x240050, 0x24022c)) // rand_check
                return;
        L24022c:
            r[3].ud[0] = 1;
            if (r[2].ud[0] == 0) r[3].ud[0] = 0;
            r[2] = r[3];
        }
    L240238:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x240180, 0x2401b4, 0x2401ec, 0x24022c);

    // CFish::EatFood(): it calls CFish::GetPosition, DistVector, rand_check.
    DC_ROUTINE(0x240250, "EatFood__5CFishFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x24026c: goto L24026c;
        case 0x2402a4: goto L2402a4;
        case 0x2402f0: goto L2402f0;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x240fd0, 0x24026c)) // C::GetPosition
            return;
    L24026c:
        f[1] = DC_FIELD(CFish, foodRange, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L240294;
        }
        r[2] = {};
        goto L2402fc;
    L240294:
        r[4].ud[0] = sx(r[16].uw[0] + 0x90);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x123590, 0x2402a4)) // DistVector
            return;
    L2402a4:
        r[2].ud[0] = 0x3f800000;
        f[1] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L2402cc;
        }
        r[2] = {};
        goto L2402fc;
    L2402cc:
        r[2].ud[0] = sx(DC_FIELD(CFish, foodKind, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = 0x3f000000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0] + 0x18);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x240050, 0x2402f0)) // rand_check
            return;
    L2402f0:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == 0) r[3].ud[0] = 0;
        r[2] = r[3];
    L2402fc:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x240250, 0x24026c, 0x2402a4, 0x2402f0);

    // CFish::BiteHook(): it calls CFish::GetPosition, DistVector, rand_check.
    DC_ROUTINE(0x240310, "BiteHook__5CFishFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x24032c: goto L24032c;
        case 0x240364: goto L240364;
        case 0x2403b0: goto L2403b0;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x240fd0, 0x24032c)) // C::GetPosition
            return;
    L24032c:
        f[1] = DC_FIELD(CFish, foodRange, call.ram, r[16].uw[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L240354;
        }
        r[2] = {};
        goto L2403bc;
    L240354:
        r[4].ud[0] = sx(r[16].uw[0] + 0x90);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x123590, 0x240364)) // DistVector
            return;
    L240364:
        r[2].ud[0] = 0x3f800000;
        f[1] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L24038c;
        }
        r[2] = {};
        goto L2403bc;
    L24038c:
        r[2].ud[0] = sx(DC_FIELD(CFish, foodKind, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = 0x3f000000;
        f[1] = r[2].uw[0];
        f[0] = word(call, r[3].uw[0] + 0x18);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x240050, 0x2403b0)) // rand_check
            return;
    L2403b0:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == 0) r[3].ud[0] = 0;
        r[2] = r[3];
    L2403bc:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x240310, 0x24032c, 0x240364, 0x2403b0);

    // CFish::LeaveFood(): it calls rand_check.
    DC_ROUTINE(0x2403d0, "LeaveFood__5CFishFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2403fc: goto L2403fc;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(DC_FIELD(CFish, foodKind, call.ram, r[4].uw[0]));
        if (sd(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            f[12] = gpWord(call, -0x7f80);
            if (call.callGuest(8, 0x240050, 0x2403fc)) // rand_check
                return;
        L2403fc:
            r[3].ud[0] = 1;
            if (r[2].ud[0] == 0) r[3].ud[0] = 0;
            r[2] = r[3];
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2403d0, 0x2403fc);

    // CFish::LeaveHook(): it calls rand_check.
    DC_ROUTINE(0x240420, "LeaveHook__5CFishFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x24044c: goto L24044c;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(DC_FIELD(CFish, foodKind, call.ram, r[4].uw[0]));
        if (sd(r[2].ud[0]) < 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            f[12] = gpWord(call, -0x7f80);
            if (call.callGuest(8, 0x240050, 0x24044c)) // rand_check
                return;
        L24044c:
            r[3].ud[0] = 1;
            if (r[2].ud[0] == 0) r[3].ud[0] = 0;
            r[2] = r[3];
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x240420, 0x24044c);

    // CFish::SetCPoly(CCPoly *, int): a leaf (no calls).
    DC_ROUTINE(0x240470, "SetCPoly__5CFishFP6CCPolyi", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CFish, cpoly, call.ram, r[4].uw[0]) = r[5].uw[0];
        DC_FIELD(CFish, cpolyCount, call.ram, r[4].uw[0]) = r[6].uw[0];
        return;
    }

    // rand_check(float): it calls rand, fptosi.
    DC_ROUTINE(0x240050, "rand_check__Ff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x24006c: goto L24006c;
        case 0x24008c: goto L24008c;
        case 0x2400ac: goto L2400ac;
        default: break;
        }
        call.open(0x30, saves);
        word(call, call.sp()) = f[20];
        f[20] = f[12];
        if (call.callGuest(8, 0x1046f8, 0x24006c)) // rand
            return;
    L24006c:
        r[16] = r[2];
        r[2].ud[0] = 0x447a0000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fmul(call.ctx, f[0], f[20]);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x24008c)) // fptosi
            return;
    L24008c:
        r[2].ud[0] = 0x3e8;
        bozo::div(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[16].ud[0] = call.ctx->hi;
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x2400ac)) // fptosi
            return;
    L2400ac:
        r[1].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        r[2].ud[0] = 1;
        if (r[1].ud[0] == 0) r[2].ud[0] = 0;
        goto L2400c0;
    L2400c0:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x240050, 0x24006c, 0x24008c, 0x2400ac);

    // CFish::Step(): it calls CFish::GetPosition, GetActCnt2, CFish::FindFood, CFish::EatFood, CFish::LeaveFood,
    // CFish::BiteHook, CFish::LeaveHook, rand and others.
    DC_ROUTINE(0x240480, "Step__5CFishFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x2404c0: goto L2404c0;
        case 0x2404e4: goto L2404e4;
        case 0x24053c: goto L24053c;
        case 0x240560: goto L240560;
        case 0x24057c: goto L24057c;
        case 0x2405ac: goto L2405ac;
        case 0x2405c8: goto L2405c8;
        case 0x240634: goto L240634;
        case 0x240658: goto L240658;
        case 0x240674: goto L240674;
        case 0x2406a4: goto L2406a4;
        case 0x2406bc: goto L2406bc;
        case 0x240724: goto L240724;
        case 0x240740: goto L240740;
        case 0x240790: goto L240790;
        case 0x2407c8: goto L2407c8;
        case 0x2407d4: goto L2407d4;
        case 0x240808: goto L240808;
        case 0x240828: goto L240828;
        case 0x240858: goto L240858;
        case 0x2408a8: goto L2408a8;
        case 0x2408bc: goto L2408bc;
        case 0x2408f0: goto L2408f0;
        case 0x240914: goto L240914;
        case 0x240928: goto L240928;
        case 0x2409a4: goto L2409a4;
        case 0x2409c0: goto L2409c0;
        case 0x240a10: goto L240a10;
        case 0x240a2c: goto L240a2c;
        case 0x240a48: goto L240a48;
        case 0x240a78: goto L240a78;
        case 0x240a98: goto L240a98;
        case 0x240ab8: goto L240ab8;
        case 0x240ad8: goto L240ad8;
        case 0x240af4: goto L240af4;
        case 0x240b04: goto L240b04;
        case 0x240b18: goto L240b18;
        case 0x240b78: goto L240b78;
        case 0x240ba0: goto L240ba0;
        case 0x240bb8: goto L240bb8;
        case 0x240bc8: goto L240bc8;
        case 0x240bf4: goto L240bf4;
        case 0x240c04: goto L240c04;
        case 0x240c34: goto L240c34;
        case 0x240c44: goto L240c44;
        default: break;
        }
        call.open(0x50c0, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CFish, kind, call.ram, r[4].uw[0]));
        if (sd(r[3].ud[0]) >= 0)
        {
            f[20] = gpWord(call, -0x7d6c);
            f[21] = gpWord(call, -0x7da0);
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x240fd0, 0x2404c0)) // C::GetPosition
                return;
        L2404c0:
            r[2].ud[0] = sx(DC_FIELD(CFish, stateTimer, call.ram, r[16].uw[0]));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CFish, state, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] != r[2].ud[0])
                    goto L240600;
            }
            if (call.callGuest(8, 0x240130, 0x2404e4)) // GetActCnt2
                return;
        L2404e4:
            DC_FIELD(CFish, stateTimer, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CFish, state, call.ram, r[16].uw[0]));
            r[3].ud[0] = 9;
            if (r[4].ud[0] == r[3].ud[0])
                goto L2405f8;
            r[2].ud[0] = 8;
            if (r[4].ud[0] == r[2].ud[0])
                goto L2405e0;
            r[2].ud[0] = 7;
            if (r[4].ud[0] == r[2].ud[0])
                goto L2405a0;
            r[2].ud[0] = 6;
            if (r[4].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                if (r[4].ud[0] != r[2].ud[0])
                {
                    goto L240600;
                }
                r[4] = r[16];
                if (call.callGuest(8, 0x240180, 0x24053c)) // C::FindFood
                    return;
            L24053c:
                if (r[2].ud[0] == 0)
                    goto L240600;
                r[2].ud[0] = 6;
                DC_FIELD(CFish, state, call.ram, r[16].uw[0]) = r[2].uw[0];
            }
            else
            {
                r[4] = r[16];
                if (call.callGuest(8, 0x240250, 0x240560)) // C::EatFood
                    return;
            L240560:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 7;
                    DC_FIELD(CFish, state, call.ram, r[16].uw[0]) = r[2].uw[0];
                }
                r[4] = r[16];
                if (call.callGuest(8, 0x2403d0, 0x24057c)) // C::LeaveFood
                    return;
            L24057c:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 9;
                    DC_FIELD(CFish, state, call.ram, r[16].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = sx(DC_FIELD(CFish, stateTimer, call.ram, r[16].uw[0]));
                    r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                    DC_FIELD(CFish, stateTimer, call.ram, r[16].uw[0]) = r[2].uw[0];
                    goto L240600;
                L2405a0:
                    r[4] = r[16];
                    if (call.callGuest(8, 0x240310, 0x2405ac)) // C::BiteHook
                        return;
                L2405ac:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 8;
                        DC_FIELD(CFish, state, call.ram, r[16].uw[0]) = r[2].uw[0];
                    }
                    r[4] = r[16];
                    if (call.callGuest(8, 0x240420, 0x2405c8)) // C::LeaveHook
                        return;
                L2405c8:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 9;
                        DC_FIELD(CFish, state, call.ram, r[16].uw[0]) = r[2].uw[0];
                        goto L240600;
                    L2405e0:
                        DC_FIELD(CFish, state, call.ram, r[16].uw[0]) = r[3].uw[0];
                        r[2].ud[0] = sx(DC_FIELD(CFish, stateTimer, call.ram, r[16].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] << 1);
                        DC_FIELD(CFish, stateTimer, call.ram, r[16].uw[0]) = r[2].uw[0];
                        goto L240600;
                    L2405f8:
                        r[2].ud[0] = sx(0xffffffff);
                        DC_FIELD(CFish, state, call.ram, r[16].uw[0]) = r[2].uw[0];
                    }
                }
            }
        L240600:
            r[2].ud[0] = sx(DC_FIELD(CFish, moveTimer, call.ram, r[16].uw[0]));
            if (sd(r[2].ud[0]) <= 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CFish, moveMode, call.ram, r[16].uw[0]));
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    DC_FIELD(CFish, moveMode, call.ram, r[16].uw[0]) = r[2].uw[0];
                }
                else
                {
                    if (call.callGuest(8, 0x1046f8, 0x240634)) // rand
                        return;
                L240634:
                    r[3].ud[0] = r[2].ud[0] & 0x1;
                    if (sd(r[2].ud[0]) < 0)
                    {
                        if (r[3].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(r[3].uw[0] - 0x2);
                        }
                    }
                    DC_FIELD(CFish, moveMode, call.ram, r[16].uw[0]) = r[3].uw[0];
                }
                if (call.callGuest(8, 0x2400e0, 0x240658)) // GetActCnt
                    return;
            L240658:
                DC_FIELD(CFish, moveTimer, call.ram, r[16].uw[0]) = r[2].uw[0];
                DC_FIELD(CFish, targetSpeed, call.ram, r[16].uw[0]) = 0;
                r[2].ud[0] = sx(DC_FIELD(CFish, moveMode, call.ram, r[16].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x1046f8, 0x240674)) // rand
                        return;
                L240674:
                    f[0] = r[2].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                    f[0] = gpWord(call, -0x7d68);
                    f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                    DC_FIELD(CFish, targetRotY, call.ram, r[16].uw[0]) = f[12];
                    if (call.callGuest(8, 0x123be0, 0x2406a4)) // AngleLimit
                        return;
                L2406a4:
                    DC_FIELD(CFish, targetRotY, call.ram, r[16].uw[0]) = f[0];
                    r[2].ud[0] = sx(DC_FIELD(CFish, moveTimer, call.ram, r[16].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1e);
                    DC_FIELD(CFish, moveTimer, call.ram, r[16].uw[0]) = r[2].uw[0];
                    if (call.callGuest(8, 0x1046f8, 0x2406bc)) // rand
                        return;
                L2406bc:
                    f[0] = r[2].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    r[2].ud[0] = 0x3f000000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                    f[0] = gpWord(call, -0x7d64);
                    f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                    DC_FIELD(CFish, targetSpeed, call.ram, r[16].uw[0]) = f[0];
                }
            }
            r[3].ud[0] = sx(DC_FIELD(CFish, state, call.ram, r[16].uw[0]));
            r[2].ud[0] = 6;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[1] = DC_FIELD(CFish, foodPosX, call.ram, r[16].uw[0]);
                f[0] = word(call, call.sp() + 0x40);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                f[1] = DC_FIELD(CFish, foodPosZ, call.ram, r[16].uw[0]);
                f[0] = word(call, call.sp() + 0x48);
                f[13] = bozo::fsub(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x11dd40, 0x240724)) // atan2f
                    return;
            L240724:
                DC_FIELD(CFish, targetRotY, call.ram, r[16].uw[0]) = f[0];
                f[0] = gpWord(call, -0x7f80);
                DC_FIELD(CFish, targetSpeed, call.ram, r[16].uw[0]) = f[0];
                r[4].ud[0] = sx(r[16].uw[0] + 0x90);
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x123590, 0x240740)) // DistVector
                    return;
            L240740:
                r[2].ud[0] = 0x3f800000;
                f[1] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L240760;
                }
                DC_FIELD(CFish, targetSpeed, call.ram, r[16].uw[0]) = 0;
            }
        L240760:
            r[3].ud[0] = sx(DC_FIELD(CFish, state, call.ram, r[16].uw[0]));
            r[2].ud[0] = 7;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[1] = DC_FIELD(CFish, foodPosX, call.ram, r[16].uw[0]);
                f[0] = word(call, call.sp() + 0x40);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                f[1] = DC_FIELD(CFish, foodPosZ, call.ram, r[16].uw[0]);
                f[0] = word(call, call.sp() + 0x48);
                f[13] = bozo::fsub(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x11dd40, 0x240790)) // atan2f
                    return;
            L240790:
                DC_FIELD(CFish, targetRotY, call.ram, r[16].uw[0]) = f[0];
                DC_FIELD(CFish, targetSpeed, call.ram, r[16].uw[0]) = 0;
            }
            r[3].ud[0] = sx(DC_FIELD(CFish, state, call.ram, r[16].uw[0]));
            r[2].ud[0] = 8;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[1] = DC_FIELD(CFish, foodPosX, call.ram, r[16].uw[0]);
                f[0] = word(call, call.sp() + 0x40);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                f[1] = DC_FIELD(CFish, foodPosZ, call.ram, r[16].uw[0]);
                f[0] = word(call, call.sp() + 0x48);
                f[13] = bozo::fsub(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x11dd40, 0x2407c8)) // atan2f
                    return;
            L2407c8:
                f[22] = f[0];
                if (call.callGuest(8, 0x1046f8, 0x2407d4)) // rand
                    return;
            L2407d4:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = gpWord(call, -0x7d64);
                f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                f[12] = bozo::fadd(call.ctx, f[22], f[0]);
                DC_FIELD(CFish, targetRotY, call.ram, r[16].uw[0]) = f[12];
                if (call.callGuest(8, 0x123be0, 0x240808)) // AngleLimit
                    return;
            L240808:
                DC_FIELD(CFish, targetRotY, call.ram, r[16].uw[0]) = f[0];
                DC_FIELD(CFish, targetSpeed, call.ram, r[16].uw[0]) = 0;
            }
            r[3].ud[0] = sx(DC_FIELD(CFish, state, call.ram, r[16].uw[0]));
            r[2].ud[0] = 0xb;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x1046f8, 0x240828)) // rand
                    return;
            L240828:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = gpWord(call, -0x7d68);
                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                DC_FIELD(CFish, targetRotY, call.ram, r[16].uw[0]) = f[12];
                if (call.callGuest(8, 0x123be0, 0x240858)) // AngleLimit
                    return;
            L240858:
                DC_FIELD(CFish, targetRotY, call.ram, r[16].uw[0]) = f[0];
                r[2].ud[0] = 0x3f000000;
                DC_FIELD(CFish, targetSpeed, call.ram, r[16].uw[0]) = r[2].uw[0];
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[20] = bozo::fmul(call.ctx, f[20], f[0]);
                f[21] = bozo::fmul(call.ctx, f[21], f[0]);
            }
            r[3].ud[0] = sx(DC_FIELD(CFish, state, call.ram, r[16].uw[0]));
            r[2].ud[0] = 9;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[1] = DC_FIELD(CFish, foodPosX, call.ram, r[16].uw[0]);
                f[0] = word(call, call.sp() + 0x40);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                f[1] = DC_FIELD(CFish, foodPosZ, call.ram, r[16].uw[0]);
                f[0] = word(call, call.sp() + 0x48);
                f[13] = bozo::fsub(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x11dd40, 0x2408a8)) // atan2f
                    return;
            L2408a8:
                DC_FIELD(CFish, targetRotY, call.ram, r[16].uw[0]) = f[0];
                f[1] = gpWord(call, -0x7f50);
                f[12] = bozo::fsub(call.ctx, f[0], f[1]);
                if (call.callGuest(8, 0x123be0, 0x2408bc)) // AngleLimit
                    return;
            L2408bc:
                DC_FIELD(CFish, targetRotY, call.ram, r[16].uw[0]) = f[0];
                r[2].ud[0] = 0x3f000000;
                DC_FIELD(CFish, targetSpeed, call.ram, r[16].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = sx(DC_FIELD(CFish, moveTimer, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
            DC_FIELD(CFish, moveTimer, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CFish, stateTimer, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
            DC_FIELD(CFish, stateTimer, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x241060, 0x2408f0)) // C::GetRotation
                return;
        L2408f0:
            word(call, call.sp() + 0x58) = 0;
            word(call, call.sp() + 0x50) = 0;
            r[17].ud[0] = sx(call.sp() + 0x54);
            f[12] = word(call, r[17].uw[0]);
            f[13] = DC_FIELD(CFish, targetRotY, call.ram, r[16].uw[0]);
            f[14] = f[20];
            r[4] = {};
            if (call.callGuest(8, 0x1239d0, 0x240914)) // AngleInterpolate
                return;
        L240914:
            word(call, r[17].uw[0]) = f[0];
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x241000, 0x240928)) // C::SetRotation
                return;
        L240928:
            f[1] = DC_FIELD(CFish, speed, call.ram, r[16].uw[0]);
            f[0] = DC_FIELD(CFish, targetSpeed, call.ram, r[16].uw[0]);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L240960;
            }
            f[0] = bozo::fadd(call.ctx, f[1], f[21]);
            DC_FIELD(CFish, speed, call.ram, r[16].uw[0]) = f[0];
            f[1] = DC_FIELD(CFish, targetSpeed, call.ram, r[16].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L240960;
            }
            DC_FIELD(CFish, speed, call.ram, r[16].uw[0]) = f[1];
        L240960:
            f[1] = DC_FIELD(CFish, speed, call.ram, r[16].uw[0]);
            f[0] = DC_FIELD(CFish, targetSpeed, call.ram, r[16].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L240998;
            }
            f[0] = bozo::fsub(call.ctx, f[1], f[21]);
            DC_FIELD(CFish, speed, call.ram, r[16].uw[0]) = f[0];
            f[1] = DC_FIELD(CFish, targetSpeed, call.ram, r[16].uw[0]);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L240998;
            }
            DC_FIELD(CFish, speed, call.ram, r[16].uw[0]) = f[1];
        L240998:
            f[12] = word(call, r[17].uw[0]);
            if (call.callGuest(8, 0x11d8a0, 0x2409a4)) // sinf
                return;
        L2409a4:
            f[1] = DC_FIELD(CFish, speed, call.ram, r[16].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x60) = f[0];
            word(call, call.sp() + 0x64) = 0;
            f[12] = word(call, r[17].uw[0]);
            if (call.callGuest(8, 0x11d6b0, 0x2409c0)) // cosf
                return;
        L2409c0:
            f[1] = DC_FIELD(CFish, speed, call.ram, r[16].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x68) = f[0];
            word(call, call.sp() + 0x6c) = 0;
            r[3].ud[0] = sx(DC_FIELD(CFish, moveMode, call.ram, r[16].uw[0]));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    if (r[3].ud[0] != 0)
                    {
                        goto L240a48;
                    }
                    r[4] = r[16];
                    r[5].ud[0] = 6;
                    r[6] = {};
                    if (call.callGuest(8, 0x240f40, 0x240a10)) // C::SetMotion
                        return;
                L240a10:
                    goto L240a48;
                }
                r[4] = r[16];
                r[5] = {};
                r[6] = {};
                if (call.callGuest(8, 0x240f40, 0x240a2c)) // C::SetMotion
                    return;
            L240a2c:
            }
            else
            {
                r[4] = r[16];
                r[5].ud[0] = 1;
                r[6] = {};
                if (call.callGuest(8, 0x240f40, 0x240a48)) // C::SetMotion
                    return;
            }
        L240a48:
            r[3].ud[0] = sx(DC_FIELD(CFish, state, call.ram, r[16].uw[0]));
            r[2].ud[0] = 8;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0xb;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L240a78;
            }
            r[4] = r[16];
            r[5].ud[0] = 1;
            r[6] = {};
            if (call.callGuest(8, 0x240f40, 0x240a78)) // C::SetMotion
                return;
        L240a78:
            f[12] = DC_FIELD(CFish, secondModelScale, call.ram, r[16].uw[0]);
            r[4].ud[0] = sx(r[16].uw[0] + 0x1250);
            f[13] = f[12];
            f[14] = f[12];
            r[25].ud[0] = sx(DC_FIELD(CFish, secondModelVtable, call.ram, r[16].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x84));
            if (call.callGuest(8, r[25].uw[0], 0x240a98))
                return;
        L240a98:
            f[12] = DC_FIELD(CFish, firstModelScale, call.ram, r[16].uw[0]);
            r[4].ud[0] = sx(r[16].uw[0] + 0xa0);
            f[13] = f[12];
            f[14] = f[12];
            r[25].ud[0] = sx(DC_FIELD(CFish, firstModelVtable, call.ram, r[16].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x84));
            if (call.callGuest(8, r[25].uw[0], 0x240ab8))
                return;
        L240ab8:
            r[2].ud[0] = sx(DC_FIELD(CFish, useSecondModel, call.ram, r[16].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[16].uw[0] + 0x1250);
                r[25].ud[0] = sx(DC_FIELD(CFish, secondModelVtable, call.ram, r[16].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                if (call.callGuest(8, r[25].uw[0], 0x240ad8))
                    return;
            L240ad8:
            }
            else
            {
                r[4].ud[0] = sx(r[16].uw[0] + 0xa0);
                r[25].ud[0] = sx(DC_FIELD(CFish, firstModelVtable, call.ram, r[16].uw[0]));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                if (call.callGuest(8, r[25].uw[0], 0x240af4))
                    return;
            }
        L240af4:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x240fd0, 0x240b04)) // C::GetPosition
                return;
        L240b04:
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x1217a0, 0x240b18)) // sceVu0AddVector
                return;
        L240b18:
            r[3].ud[0] = sx(DC_FIELD(CFish, cpoly, call.ram, r[16].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 0x41200000;
                f[1] = r[2].uw[0];
                f[2] = word(call, call.sp() + 0x40);
                f[0] = bozo::fadd(call.ctx, f[1], f[2]);
                word(call, call.sp() + 0x5090) = f[0];
                f[3] = word(call, call.sp() + 0x44);
                f[0] = bozo::fadd(call.ctx, f[1], f[3]);
                word(call, call.sp() + 0x5094) = f[0];
                f[4] = word(call, call.sp() + 0x48);
                word(call, call.sp() + 0x5098) = f[4];
                f[0] = bozo::fsub(call.ctx, f[2], f[1]);
                word(call, call.sp() + 0x50a0) = f[0];
                word(call, call.sp() + 0x50a4) = f[3];
                f[0] = bozo::fsub(call.ctx, f[4], f[1]);
                word(call, call.sp() + 0x50a8) = f[0];
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5].ud[0] = sx(call.sp() + 0x5090);
                r[6].ud[0] = sx(DC_FIELD(CFish, cpoly, call.ram, r[16].uw[0]));
                r[7].ud[0] = sx(DC_FIELD(CFish, cpolyCount, call.ram, r[16].uw[0]));
                if (call.callGuest(8, 0x149c30, 0x240b78)) // PickUpNearPoly
                    return;
            L240b78:
                r[17] = r[2];
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5] = r[17];
                r[6].ud[0] = sx(call.sp() + 0x40);
                r[7].ud[0] = sx(call.sp() + 0x70);
                r[8].ud[0] = sx(call.sp() + 0x80);
                r[9] = {};
                r[10] = {};
                if (call.callGuest(8, 0x149d50, 0x240ba0)) // CheckHit
                    return;
            L240ba0:
                if (sd(r[2].ud[0]) < 0)
                {
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x240f70, 0x240bb8)) // C::SetPosition
                        return;
                }
            L240bb8:
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x240fd0, 0x240bc8)) // C::GetPosition
                    return;
            L240bc8:
                r[2].ud[0] = 0x40000000;
                f[1] = r[2].uw[0];
                f[0] = DC_FIELD(CFish, secondModelScale, call.ram, r[16].uw[0]);
                f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5] = r[17];
                r[6].ud[0] = sx(call.sp() + 0x40);
                r[7].ud[0] = sx(call.sp() + 0x70);
                r[8] = {};
                if (call.callGuest(8, 0x14af70, 0x240bf4)) // CheckWidth
                    return;
            L240bf4:
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x240f70, 0x240c04)) // C::SetPosition
                    return;
            }
        L240c04:
            r[4].ud[0] = sx(DC_FIELD(CFish, moveMode, call.ram, r[16].uw[0]));
            r[3].ud[0] = 0xa;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = 0x296560;
                r[5].ud[0] = sx(call.sp() + 0x50b0);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[5].uw[0], &r[2]);
                r[4] = r[16];
                if (call.callGuest(8, 0x240f70, 0x240c34)) // C::SetPosition
                    return;
            L240c34:
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0x50b0);
                if (call.callGuest(8, 0x241000, 0x240c44)) // C::SetRotation
                    return;
            }
        }
    L240c44:
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x50c0, saves);
    }
    DC_RESUMES(0x240480, 0x2404c0, 0x2404e4, 0x24053c, 0x240560, 0x24057c, 0x2405ac, 0x2405c8, 0x240634, 0x240658,
               0x240674, 0x2406a4, 0x2406bc, 0x240724, 0x240740, 0x240790, 0x2407c8, 0x2407d4, 0x240808, 0x240828,
               0x240858, 0x2408a8, 0x2408bc, 0x2408f0, 0x240914, 0x240928, 0x2409a4, 0x2409c0, 0x240a10, 0x240a2c,
               0x240a48, 0x240a78, 0x240a98, 0x240ab8, 0x240ad8, 0x240af4, 0x240b04, 0x240b18, 0x240b78, 0x240ba0,
               0x240bb8, 0x240bc8, 0x240bf4, 0x240c04, 0x240c34, 0x240c44);
}
