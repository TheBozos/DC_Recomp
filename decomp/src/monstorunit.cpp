// The monsters' units (CMonstorUnit): the lock-on cursor drawn over the monster locked on (world.h: dunLockOnFrame).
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

    // void CMonstorUnit::DrawMonstorCursor(): the lock-on cursor over this monster when it is the one locked.
    DC_ROUTINE(0x1d9210, "DrawMonstorCursor__12CMonstorUnitFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d928c: goto L1d928c;
        case 0x1d92b8: goto L1d92b8;
        case 0x1d92c4: goto L1d92c4;
        case 0x1d9234: goto L1d9234;
        default: break;
        }
        call.open(0x50, saves);
        r[17] = r[4];
        r[16] = {};
        goto L1d92c8;
    L1d9234:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1b48));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 0x3510;
            r[18].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x1d928c))
                return;
        L1d928c:
            r[2].ud[0] = sx(r[18].uw[0] + r[17].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[1].uw[0] - 0x27c);
            f[0] = word(call, call.sp() + 0x44);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x44) = f[0];
            r[4].ud[0] = sx(w.dunLockOnFrame);
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x127ee0, 0x1d92b8)) // CFrame::SetPosition
                return;
        L1d92b8:
            r[4].ud[0] = sx(w.dunLockOnFrame);
            if (call.callGuest(8, 0x12ed80, 0x1d92c4)) // MGDraw
                return;
        }
    L1d92c4:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d92c8:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d9234))
                return;
            goto L1d9234;
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1d9210, 0x1d928c, 0x1d92b8, 0x1d92c4, 0x1d9234);

    // void CMonstorUnit::SetKey(): the monsters' keys (their AI's moves) set.
    DC_ROUTINE(0x1d7c80, "SetKey__12CMonstorUnitFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d7d24: goto L1d7d24;
        case 0x1d7d5c: goto L1d7d5c;
        case 0x1d7d1c: goto L1d7d1c;
        case 0x1d7dd0: goto L1d7dd0;
        case 0x1d7ddc: goto L1d7ddc;
        case 0x1d7df0: goto L1d7df0;
        case 0x1d7dfc: goto L1d7dfc;
        case 0x1d7e08: goto L1d7e08;
        case 0x1d7e14: goto L1d7e14;
        case 0x1d7e20: goto L1d7e20;
        case 0x1d7e74: goto L1d7e74;
        case 0x1d7e88: goto L1d7e88;
        case 0x1d7e98: goto L1d7e98;
        case 0x1d7eb0: goto L1d7eb0;
        default: break;
        }
        call.open(0x90, saves);
        r[21] = r[4];
        r[17] = {};
        r[3].ud[0] = 0x290000;
        r[6].ud[0] = 0x2917f0;
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[3].ud[0] = dword(call, r[6].uw[0]);
        f[0] = keyChoices(call.ram).choice2;
        dword(call, r[5].uw[0]) = r[3].ud[0];
        word(call, r[5].uw[0] + 0x8) = f[0];
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, uraDungeon, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
        {
            r[5].ud[0] = sx(world().dunNumber);
            r[3].ud[0] = 2;
            if (r[5].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = sx(world().dunStatus);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[3].uw[0])));
                r[3].ud[0] = 0x10;
                if (r[4].ud[0] == r[3].ud[0])
                    goto L1d7ef8;
            }
            r[18].ud[0] = 1;
            if (r[5].ud[0] == r[18].ud[0])
            {
                r[18].ud[0] = 3;
            }
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, liveCount, call.ram, r[21].uw[0]));
            r[1].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[19] = {};
            L1d7d1c:
                if (call.callGuest(8, 0x1046f8, 0x1d7d24)) // rand
                    return;
            L1d7d24:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[16].ud[0] = sx(DC_FIELD(CMonstorUnit, liveCount, call.ram, r[21].uw[0]));
                f[0] = r[16].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1d7d5c)) // fptosi
                    return;
            L1d7d5c:
                if (sd(r[2].ud[0]) < 0)
                    goto L1d7d70;
                r[3].ud[0] = sd(r[2].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                L1d7d70:
                    r[2] = {};
                }
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[20].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] == r[2].ud[0])
                {
                    if (call.checkpoint(32, 0x1d7d1c))
                        return;
                    goto L1d7d1c;
                }
                r[4].ud[0] = sx(world().dunNumber);
                r[1].ud[0] = r[4].ud[0] < 0x7 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[3].ud[0] = 0x29cf20;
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
                        case 0x1d7dd0: goto L1d7dd0;
                        case 0x1d7ddc: goto L1d7ddc;
                        case 0x1d7df0: goto L1d7df0;
                        case 0x1d7dfc: goto L1d7dfc;
                        case 0x1d7e08: goto L1d7e08;
                        case 0x1d7e14: goto L1d7e14;
                        case 0x1d7e20: goto L1d7e20;
                        default: break;
                        }
                        call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                        return;
                    }
                L1d7dd0:
                    r[16].ud[0] = 0xc3;
                    goto L1d7e30;
                L1d7ddc:
                    r[2].ud[0] = sx(r[17].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                    r[16].ud[0] = sx(word(call, r[2].uw[0] + 0x80));
                    goto L1d7e30;
                L1d7df0:
                    r[16].ud[0] = 0xc9;
                    goto L1d7e30;
                L1d7dfc:
                    r[16].ud[0] = 0xca;
                    goto L1d7e30;
                L1d7e08:
                    r[16].ud[0] = 0xcb;
                    goto L1d7e30;
                L1d7e14:
                    r[16].ud[0] = 0xcc;
                    goto L1d7e30;
                L1d7e20:
                    r[16].ud[0] = 0xce;
                }
                else
                {
                    r[16].ud[0] = sx(0xffffffff);
                }
            L1d7e30:
                r[4].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xe470;
                r[22].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[22].uw[0])));
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] != r[2].ud[0])
                    goto L1d7ecc;
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b56)));
                if (r[2].ud[0] == 0)
                    goto L1d7ecc;
                r[4].ud[0] = sx(world().dunStatus);
                r[5] = r[16];
                if (call.callGuest(8, 0x1bd940, 0x1d7e74)) // CDngStatusData::SearchItemIndexNo
                    return;
            L1d7e74:
                r[3].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29cf10;
                r[5] = r[2];
                if (call.callGuest(8, 0x104698, 0x1d7e88)) // printf
                    return;
            L1d7e88:
                r[4].ud[0] = sx(world().dunStatus);
                r[5] = r[16];
                if (call.callGuest(8, 0x1bd940, 0x1d7e98)) // CDngStatusData::SearchItemIndexNo
                    return;
            L1d7e98:
                if (sd(r[2].ud[0]) < 0)
                {
                    r[4].ud[0] = sx(w.dunRandomItem);
                    r[5] = r[16];
                    if (call.callGuest(8, 0x1d7320, 0x1d7eb0)) // CRandomItem::CheckItemNo
                        return;
                L1d7eb0:
                    if (r[2].ud[0] == 0)
                    {
                        half(call, r[22].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
                    }
                }
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                r[18].ud[0] = sx(r[18].uw[0] - 0x1);
                if (sd(r[18].ud[0]) > 0)
                {
                L1d7ecc:
                    r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                    r[2].ud[0] = sd(r[19].ud[0]) < 9999 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1d7d1c))
                            return;
                        goto L1d7d1c;
                    }
                    r[3].ud[0] = 1;
                    r[2].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    half(call, r[1].uw[0] - 0x1b56) = static_cast<uint16_t>(r[3].uw[0]);
                    if (call.checkpoint(32, 0x1d7d1c))
                        return;
                    goto L1d7d1c;
                }
            }
        }
    L1d7ef8:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1d7c80, 0x1d7d24, 0x1d7d5c, 0x1d7d1c, 0x1d7dd0, 0x1d7ddc, 0x1d7df0, 0x1d7dfc, 0x1d7e08, 0x1d7e14,
               0x1d7e20, 0x1d7e74, 0x1d7e88, 0x1d7e98, 0x1d7eb0);

    // void CMonstorUnit::SetupBaseModel(int, int, int, CDataAlloc2<1> *): a monster's base model set up.
    DC_ROUTINE(0x1dfe90, "SetupBaseModel__12CMonstorUnitFiiiP14CDataAlloc2<1>", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dfef8: goto L1dfef8;
        case 0x1dff18: goto L1dff18;
        case 0x1dff2c: goto L1dff2c;
        case 0x1dff34: goto L1dff34;
        case 0x1dff5c: goto L1dff5c;
        case 0x1dff90: goto L1dff90;
        case 0x1dffb0: goto L1dffb0;
        case 0x1dffc0: goto L1dffc0;
        case 0x1e0000: goto L1e0000;
        case 0x1e0014: goto L1e0014;
        case 0x1e001c: goto L1e001c;
        case 0x1e0054: goto L1e0054;
        case 0x1e0080: goto L1e0080;
        case 0x1e0090: goto L1e0090;
        case 0x1dffcc: goto L1dffcc;
        case 0x1e00b8: goto L1e00b8;
        case 0x1e00cc: goto L1e00cc;
        case 0x1e00d4: goto L1e00d4;
        case 0x1e011c: goto L1e011c;
        case 0x1e0130: goto L1e0130;
        case 0x1e0164: goto L1e0164;
        case 0x1e01b8: goto L1e01b8;
        case 0x1e01d4: goto L1e01d4;
        case 0x1e022c: goto L1e022c;
        case 0x1e0248: goto L1e0248;
        default: break;
        }
        call.open(0x150, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[22] = r[7];
        r[17] = r[8];
        r[2].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[6].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = 0x27fb00;
        r[20].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x127d40, 0x1dfef8)) // C::__ct
            return;
    L1dfef8:
        r[2].ud[0] = 1;
        byte(call, call.sp() + 0xec) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29cfc0;
        r[6] = r[20];
        if (call.callGuest(8, 0x105058, 0x1dff18)) // sprintf
            return;
    L1dff18:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1dff2c)) // LoadFile
            return;
    L1dff2c:
        if (call.callGuest(8, 0x153f70, 0x1dff34)) // wait_now_loading_vsync
            return;
    L1dff34:
        r[2].ud[0] = 0x3510;
        r[16].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
        r[23].ud[0] = sx(r[19].uw[0] + r[16].uw[0]);
        r[21].ud[0] = sx(r[23].uw[0] + 0xa0);
        r[4] = r[21];
        r[2].ud[0] = 0x1d90000;
        r[5].ud[0] = 0x1d88c80;
        r[6].ud[0] = 0x140;
        if (call.callGuest(8, 0x137ff0, 0x1dff5c)) // CCharacter::InitializeTexAnime
            return;
    L1dff5c:
        r[4] = r[21];
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = 0x29cfd8;
        r[7] = r[17];
        r[8].ud[0] = 0x2a;
        r[9] = r[17];
        r[10].ud[0] = 1;
        r[11] = {};
        r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[21].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc0));
        if (call.callGuest(8, r[25].uw[0], 0x1dff90))
            return;
    L1dff90:
        r[2] = r[23];
        r[21].ud[0] = sx(r[2].uw[0] + 0x15c);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x15c));
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x128b50, 0x1dffb0)) // C::SetAttr
            return;
    L1dffb0:
        r[4].ud[0] = sx(word(call, r[21].uw[0]));
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x125ef0, 0x1dffc0)) // SetFrameAttr
            return;
    L1dffc0:
        r[21] = {};
        goto L1e0094;
    L1dffcc:
        r[2].ud[0] = sx(r[21].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x10)));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[21].uw[0] + 0x1);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[6].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29cfc0;
            if (call.callGuest(8, 0x105058, 0x1e0000)) // sprintf
                return;
        L1e0000:
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5].ud[0] = sx(world().readBuffer);
            r[6] = {};
            if (call.callGuest(8, 0x13f360, 0x1e0014)) // LoadFile
                return;
        L1e0014:
            if (call.callGuest(8, 0x153f70, 0x1e001c)) // wait_now_loading_vsync
                return;
        L1e001c:
            r[3].ud[0] = sx(r[21].uw[0] + 0x1);
            r[2].ud[0] = 0x11b0;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[3].ud[0] = sx(r[23].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[3].uw[0] + 0xa0);
            r[5].ud[0] = sx(world().readBuffer);
            r[2].ud[0] = 0x2a0000;
            r[6].ud[0] = 0x29cfd8;
            r[7] = r[17];
            r[8] = r[17];
            r[25].ud[0] = sx(word(call, r[3].uw[0] + 0x140));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xb4));
            if (call.callGuest(8, r[25].uw[0], 0x1e0054))
                return;
        L1e0054:
            r[3].ud[0] = sx(r[16].uw[0] + r[19].uw[0]);
            r[2].ud[0] = 0x11b0;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[30].ud[0] = sx(r[2].uw[0] + 0x130c);
            r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x130c));
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[6].ud[0] = 1;
            r[7].ud[0] = 0x40;
            if (call.callGuest(8, 0x128b50, 0x1e0080)) // C::SetAttr
                return;
        L1e0080:
            r[4].ud[0] = sx(word(call, r[30].uw[0]));
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x125ef0, 0x1e0090)) // SetFrameAttr
                return;
        }
    L1e0090:
        r[21].ud[0] = sx(r[21].uw[0] + 0x1);
    L1e0094:
        r[2].ud[0] = sd(r[21].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dffcc))
                return;
            goto L1dffcc;
        }
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29cff0;
        r[6].ud[0] = sx(r[20].uw[0] + 0x40);
        if (call.callGuest(8, 0x105058, 0x1e00b8)) // sprintf
            return;
    L1e00b8:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(world().readBuffer);
        r[6].ud[0] = sx(call.sp() + 0x14c);
        if (call.callGuest(8, 0x13f360, 0x1e00cc)) // LoadFile
            return;
    L1e00cc:
        if (call.callGuest(8, 0x153f70, 0x1e00d4)) // wait_now_loading_vsync
            return;
    L1e00d4:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x8));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe3ac;
        r[16].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[16].uw[0]) = r[3].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x14c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[4] = r[17];
        if (call.callGuest(8, 0x1278a0, 0x1e011c)) // CDataAlloc2_1_::Alloc
            return;
    L1e011c:
        r[6].ud[0] = sx(word(call, call.sp() + 0x14c));
        r[4].ud[0] = sx(word(call, r[16].uw[0]));
        r[5].ud[0] = sx(world().readBuffer);
        if (call.callGuest(8, 0x1033b0, 0x1e0130)) // memcpy
            return;
    L1e0130:
        r[2].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[18].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[19].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xde30;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5] = r[20];
        r[6].ud[0] = 0x9c;
        if (call.callGuest(8, 0x1033b0, 0x1e0164)) // memcpy
            return;
    L1e0164:
        r[16].ud[0] = 2;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0] + 0x78)));
        if (r[2].ud[0] == r[16].ud[0])
        {
            r[16].ud[0] = 6;
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0] + 0x68)));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = 0x280000;
            r[2].ud[0] = 0x27fa70;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(w.dunMonsterData);
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            r[6].ud[0] = sx(world().readBuffer);
            r[7] = r[22];
            r[8] = r[17];
            r[9] = r[16];
            if (call.callGuest(8, 0x1ae4c0, 0x1e01b8)) // CSHOT_E::Entry
                return;
        L1e01b8:
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29d010;
                if (call.callGuest(8, 0x104698, 0x1e01d4)) // printf
                    return;
            L1e01d4:
                goto L1e01ec;
            }
            r[3].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x2168) = static_cast<uint16_t>(r[2].uw[0]);
        }
    L1e01ec:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0] + 0x6a)));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = 0x280000;
            r[2].ud[0] = 0x27fa70;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(w.dunMonsterData);
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            r[6].ud[0] = sx(world().readBuffer);
            r[7] = r[22];
            r[8] = r[17];
            r[9] = r[16];
            if (call.callGuest(8, 0x1ae4c0, 0x1e022c)) // CSHOT_E::Entry
                return;
        L1e022c:
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29d010;
                if (call.callGuest(8, 0x104698, 0x1e0248)) // printf
                    return;
            L1e0248:
                goto L1e0260;
            }
            r[3].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x2166) = static_cast<uint16_t>(r[2].uw[0]);
        }
    L1e0260:
        r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, baseModelCount, call.ram, r[19].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        DC_FIELD(CMonstorUnit, baseModelCount, call.ram, r[19].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 1;
        call.close(0x150, saves);
    }
    DC_RESUMES(0x1dfe90, 0x1dfef8, 0x1dff18, 0x1dff2c, 0x1dff34, 0x1dff5c, 0x1dff90, 0x1dffb0, 0x1dffc0, 0x1e0000,
               0x1e0014, 0x1e001c, 0x1e0054, 0x1e0080, 0x1e0090, 0x1dffcc, 0x1e00b8, 0x1e00cc, 0x1e00d4, 0x1e011c,
               0x1e0130, 0x1e0164, 0x1e01b8, 0x1e01d4, 0x1e022c, 0x1e0248);
    DC_WAITS(0x1dfe90);

    // void CMonstorUnit::Step(int): the monsters' frame: their moves, attacks, deaths and drops. The ABS gain's
    // instruction (0x1DF2A0) stays the port's cheats' hook.
    DC_ROUTINE(0x1dd540, "Step__12CMonstorUnitFi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dd578: goto L1dd578;
        case 0x1dd680: goto L1dd680;
        case 0x1dd78c: goto L1dd78c;
        case 0x1dd5a8: goto L1dd5a8;
        case 0x1dd984: goto L1dd984;
        case 0x1ddaac: goto L1ddaac;
        case 0x1ddc14: goto L1ddc14;
        case 0x1ddc6c: goto L1ddc6c;
        case 0x1ddcb4: goto L1ddcb4;
        case 0x1dddd0: goto L1dddd0;
        case 0x1ddde0: goto L1ddde0;
        case 0x1dde1c: goto L1dde1c;
        case 0x1dde70: goto L1dde70;
        case 0x1ddd68: goto L1ddd68;
        case 0x1ddefc: goto L1ddefc;
        case 0x1ddf08: goto L1ddf08;
        case 0x1ddf5c: goto L1ddf5c;
        case 0x1ddfa4: goto L1ddfa4;
        case 0x1ddff4: goto L1ddff4;
        case 0x1de088: goto L1de088;
        case 0x1de0e4: goto L1de0e4;
        case 0x1de124: goto L1de124;
        case 0x1de18c: goto L1de18c;
        case 0x1de1ec: goto L1de1ec;
        case 0x1de310: goto L1de310;
        case 0x1de34c: goto L1de34c;
        case 0x1de4ec: goto L1de4ec;
        case 0x1de594: goto L1de594;
        case 0x1de7a8: goto L1de7a8;
        case 0x1de808: goto L1de808;
        case 0x1de894: goto L1de894;
        case 0x1de8c4: goto L1de8c4;
        case 0x1de930: goto L1de930;
        case 0x1de980: goto L1de980;
        case 0x1de9d8: goto L1de9d8;
        case 0x1dea40: goto L1dea40;
        case 0x1dec48: goto L1dec48;
        case 0x1deca4: goto L1deca4;
        case 0x1ded10: goto L1ded10;
        case 0x1ded40: goto L1ded40;
        case 0x1ded78: goto L1ded78;
        case 0x1ded88: goto L1ded88;
        case 0x1dedcc: goto L1dedcc;
        case 0x1dee00: goto L1dee00;
        case 0x1dee14: goto L1dee14;
        case 0x1def50: goto L1def50;
        case 0x1def6c: goto L1def6c;
        case 0x1defa4: goto L1defa4;
        case 0x1df058: goto L1df058;
        case 0x1df074: goto L1df074;
        case 0x1df0ac: goto L1df0ac;
        case 0x1df0d8: goto L1df0d8;
        case 0x1df0e4: goto L1df0e4;
        case 0x1df158: goto L1df158;
        case 0x1df184: goto L1df184;
        case 0x1df1d4: goto L1df1d4;
        case 0x1df25c: goto L1df25c;
        case 0x1df2d0: goto L1df2d0;
        case 0x1df364: goto L1df364;
        case 0x1df3c0: goto L1df3c0;
        case 0x1df458: goto L1df458;
        case 0x1df4e4: goto L1df4e4;
        case 0x1df534: goto L1df534;
        case 0x1df5ec: goto L1df5ec;
        case 0x1df624: goto L1df624;
        case 0x1df698: goto L1df698;
        case 0x1df6ac: goto L1df6ac;
        case 0x1df718: goto L1df718;
        case 0x1df768: goto L1df768;
        case 0x1df7e8: goto L1df7e8;
        case 0x1df81c: goto L1df81c;
        case 0x1df864: goto L1df864;
        case 0x1df8a8: goto L1df8a8;
        case 0x1df904: goto L1df904;
        case 0x1df918: goto L1df918;
        case 0x1df924: goto L1df924;
        case 0x1df954: goto L1df954;
        case 0x1df9a4: goto L1df9a4;
        case 0x1dd838: goto L1dd838;
        default: break;
        }
        call.open(0x180, saves);
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[16] = r[5];
        if (call.callGuest(8, 0x1d99a0, 0x1dd578)) // CMonstorUnit::CheckViewLevel
            return;
    L1dd578:
        if (r[16].ud[0] != 0)
        {
            r[3].ud[0] = 1;
            DC_FIELD(CMonstorUnit, stepHeld, call.ram, r[21].uw[0]) = r[3].uw[0];
        }
        else
        {
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, stepHeld, call.ram, r[21].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[3] = {};
                goto L1dd810;
            L1dd5a8:
                r[4].ud[0] = sx(r[3].uw[0] << 2);
                r[5].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[5].uw[0] << 2);
                r[4].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] << 4);
                r[9].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
                r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
                r[8].ud[0] = 2;
                if (r[5].ud[0] == r[8].ud[0])
                {
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xe4be;
                    r[7].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0])));
                    r[5].ud[0] = sx(0xfffffffb);
                    r[5].ud[0] = r[6].ud[0] & r[5].ud[0];
                    half(call, r[7].uw[0]) = static_cast<uint16_t>(r[5].uw[0]);
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0])));
                    if (r[5].ud[0] == r[8].ud[0])
                    {
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xe4bc;
                        r[11].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
                        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[11].uw[0])));
                        r[5].ud[0] = 0x3510;
                        r[10].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[5].uw[0]);
                        r[6].ud[0] = sx(r[10].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] + 0x938) = r[7].uw[0];
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] + 0x934) = r[8].uw[0];
                        r[5].ud[0] = 0xffffffffbf800000ull;
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = r[1].ud[0] | 0x930;
                        r[6].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                        word(call, r[6].uw[0]) = r[5].uw[0];
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xe4c0;
                        r[9].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
                        f[1] = word(call, r[9].uw[0]);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dd674;
                        }
                        word(call, r[6].uw[0]) = f[1];
                    L1dd674:
                        r[8] = {};
                        goto L1dd6e8;
                    L1dd680:
                        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[11].uw[0])));
                        r[6].ud[0] = sx(r[10].uw[0] + r[21].uw[0]);
                        r[5].ud[0] = 0x11b0;
                        r[5].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[5].uw[0]);
                        r[6].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] + 0x1ae8) = r[7].uw[0];
                        r[5].ud[0] = 2;
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] + 0x1ae4) = r[5].uw[0];
                        r[5].ud[0] = 0xffffffffbf800000ull;
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = r[1].ud[0] | 0x1ae0;
                        r[6].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                        word(call, r[6].uw[0]) = r[5].uw[0];
                        f[1] = word(call, r[9].uw[0]);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dd6e4;
                        }
                        word(call, r[6].uw[0]) = f[1];
                    L1dd6e4:
                        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
                    L1dd6e8:
                        r[5].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
                        r[5].ud[0] = sd(r[8].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
                        if (r[5].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1dd680))
                                return;
                            goto L1dd680;
                        }
                        goto L1dd80c;
                    }
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xe4bc;
                    r[11].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
                    r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[11].uw[0])));
                    r[5].ud[0] = 0x3510;
                    r[10].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[5].uw[0]);
                    r[6].ud[0] = sx(r[10].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] + 0x938) = r[7].uw[0];
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] + 0x934) = 0;
                    r[5].ud[0] = 0xffffffffbf800000ull;
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = r[1].ud[0] | 0x930;
                    r[6].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    word(call, r[6].uw[0]) = r[5].uw[0];
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xe4c0;
                    r[9].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
                    f[1] = word(call, r[9].uw[0]);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1dd780;
                    }
                    word(call, r[6].uw[0]) = f[1];
                L1dd780:
                    r[8] = {};
                    goto L1dd7f0;
                L1dd78c:
                    r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[11].uw[0])));
                    r[6].ud[0] = sx(r[10].uw[0] + r[21].uw[0]);
                    r[5].ud[0] = 0x11b0;
                    r[5].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[5].uw[0]);
                    r[6].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] + 0x1ae8) = r[7].uw[0];
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] + 0x1ae4) = 0;
                    r[5].ud[0] = 0xffffffffbf800000ull;
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = r[1].ud[0] | 0x1ae0;
                    r[6].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    word(call, r[6].uw[0]) = r[5].uw[0];
                    f[1] = word(call, r[9].uw[0]);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1dd7ec;
                    }
                    word(call, r[6].uw[0]) = f[1];
                L1dd7ec:
                    r[8].ud[0] = sx(r[8].uw[0] + 0x1);
                L1dd7f0:
                    r[5].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
                    r[5].ud[0] = sd(r[8].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
                    if (r[5].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1dd78c))
                            return;
                        goto L1dd78c;
                    }
                }
            L1dd80c:
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L1dd810:
                r[4].ud[0] = sd(r[3].ud[0]) < 16 ? 1 : 0;
                if (r[4].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1dd5a8))
                        return;
                    goto L1dd5a8;
                }
                DC_FIELD(CMonstorUnit, stepHeld, call.ram, r[21].uw[0]) = 0;
            }
            r[3].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).wordA8 = r[3].uw[0];
            r[16] = {};
            goto L1df9a8;
        L1dd838:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
            r[3].ud[0] = 2;
            if (r[4].ud[0] == r[3].ud[0])
            {
                DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]) = r[16].uw[0];
                r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[4].ud[0] = sx(r[5].uw[0] << 2);
                r[5].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                r[4].ud[0] = sx(r[5].uw[0] << 2);
                r[4].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[4].uw[0] << 4);
                r[6].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b3c)));
                if (r[4].ud[0] != 0)
                {
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b42)));
                    r[4].ud[0] = sx(0xfffffffb);
                    r[4].ud[0] = r[5].ud[0] & r[4].ud[0];
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    half(call, r[1].uw[0] - 0x1b42) = static_cast<uint16_t>(r[4].uw[0]);
                    r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[4].ud[0] = sx(r[7].uw[0] << 2);
                    r[5].ud[0] = sx(r[4].uw[0] + r[7].uw[0]);
                    r[4].ud[0] = sx(r[5].uw[0] << 2);
                    r[4].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                    r[4].ud[0] = sx(r[4].uw[0] << 4);
                    r[5].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b42)));
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b44)));
                        r[5].ud[0] = 0x3510;
                        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[5].uw[0]);
                        r[4].ud[0] = sx(r[21].uw[0] + r[4].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        word(call, r[4].uw[0] + 0xc68) = r[6].uw[0];
                        word(call, r[4].uw[0] + 0xc64) = r[3].uw[0];
                        r[3].ud[0] = 0xffffffffbf800000ull;
                        word(call, r[4].uw[0] + 0xc60) = r[3].uw[0];
                        r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx(r[6].uw[0] << 2);
                        r[4].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        f[1] = word(call, r[1].uw[0] - 0x1b40);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dd978;
                        }
                        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[5].uw[0]);
                        r[3].ud[0] = sx(r[21].uw[0] + r[3].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        word(call, r[3].uw[0] + 0xc60) = f[1];
                    L1dd978:
                        r[3] = {};
                        goto L1dda30;
                    L1dd984:
                        r[4].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b44)));
                        r[7].ud[0] = 0x3510;
                        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[7].uw[0]);
                        r[6].ud[0] = sx(r[21].uw[0] + r[4].uw[0]);
                        r[5].ud[0] = sx(r[3].uw[0] + 0x1);
                        r[4].ud[0] = 0x11b0;
                        r[9].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[5].uw[0], r[4].uw[0]);
                        r[4].ud[0] = sx(r[6].uw[0] + r[9].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        word(call, r[5].uw[0] + 0xc68) = r[8].uw[0];
                        r[4].ud[0] = 2;
                        word(call, r[5].uw[0] + 0xc64) = r[4].uw[0];
                        r[4].ud[0] = 0xffffffffbf800000ull;
                        word(call, r[5].uw[0] + 0xc60) = r[4].uw[0];
                        r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[4].ud[0] = sx(r[6].uw[0] << 2);
                        r[5].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
                        r[4].ud[0] = sx(r[5].uw[0] << 2);
                        r[4].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                        r[4].ud[0] = sx(r[4].uw[0] << 4);
                        r[4].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        f[1] = word(call, r[1].uw[0] - 0x1b40);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dda2c;
                        }
                        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[7].uw[0]);
                        r[4].ud[0] = sx(r[21].uw[0] + r[4].uw[0]);
                        r[4].ud[0] = sx(r[4].uw[0] + r[9].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        word(call, r[4].uw[0] + 0xc60) = f[1];
                    L1dda2c:
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L1dda30:
                        r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[4].ud[0] = sx(r[6].uw[0] << 2);
                        r[5].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
                        r[4].ud[0] = sx(r[5].uw[0] << 2);
                        r[4].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                        r[5].ud[0] = sx(r[4].uw[0] << 4);
                        r[4].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
                        r[4].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                        if (r[4].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1dd984))
                                return;
                            goto L1dd984;
                        }
                    }
                    else
                    {
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b44)));
                        r[3].ud[0] = 0x3510;
                        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[3].uw[0]);
                        r[3].ud[0] = sx(r[21].uw[0] + r[3].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[5].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        word(call, r[5].uw[0] + 0xc68) = r[4].uw[0];
                        word(call, r[5].uw[0] + 0xc64) = 0;
                        r[3].ud[0] = 0xffffffffbf800000ull;
                        word(call, r[5].uw[0] + 0xc60) = r[3].uw[0];
                        r[3] = {};
                        goto L1ddb54;
                    L1ddaac:
                        r[4].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b44)));
                        r[7].ud[0] = 0x3510;
                        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[7].uw[0]);
                        r[6].ud[0] = sx(r[21].uw[0] + r[4].uw[0]);
                        r[5].ud[0] = sx(r[3].uw[0] + 0x1);
                        r[4].ud[0] = 0x11b0;
                        r[9].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[5].uw[0], r[4].uw[0]);
                        r[4].ud[0] = sx(r[6].uw[0] + r[9].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        word(call, r[5].uw[0] + 0xc68) = r[8].uw[0];
                        word(call, r[5].uw[0] + 0xc64) = 0;
                        r[4].ud[0] = 0xffffffffbf800000ull;
                        word(call, r[5].uw[0] + 0xc60) = r[4].uw[0];
                        r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[4].ud[0] = sx(r[6].uw[0] << 2);
                        r[5].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
                        r[4].ud[0] = sx(r[5].uw[0] << 2);
                        r[4].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                        r[4].ud[0] = sx(r[4].uw[0] << 4);
                        r[4].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        f[1] = word(call, r[1].uw[0] - 0x1b40);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1ddb50;
                        }
                        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[6].uw[0], r[7].uw[0]);
                        r[4].ud[0] = sx(r[21].uw[0] + r[4].uw[0]);
                        r[4].ud[0] = sx(r[4].uw[0] + r[9].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        word(call, r[4].uw[0] + 0xc60) = f[1];
                    L1ddb50:
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L1ddb54:
                        r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[4].ud[0] = sx(r[6].uw[0] << 2);
                        r[5].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
                        r[4].ud[0] = sx(r[5].uw[0] << 2);
                        r[4].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                        r[5].ud[0] = sx(r[4].uw[0] << 4);
                        r[4].ud[0] = sx(r[5].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
                        r[4].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                        if (r[4].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1ddaac))
                                return;
                            goto L1ddaac;
                        }
                    }
                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                    r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                    r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] << 4);
                    r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    half(call, r[1].uw[0] - 0x1b3c) = static_cast<uint16_t>(0);
                }
                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[4].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b5c)));
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, uraDungeon, call.ram, r[21].uw[0]));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0xb4;
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] - 0x1c20) = r[2].uw[0];
                    }
                    r[2].ud[0] = sx(world().workBuffer);
                    DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
                    r[4].ud[0] = sx(world().workBuffer);
                    r[5].ud[0] = 0x7d0;
                    if (call.callGuest(8, 0x1278a0, 0x1ddc14)) // CDataAlloc2_1_::Alloc
                        return;
                L1ddc14:
                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                    r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                    r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] << 4);
                    r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1be4) = r[2].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x90);
                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x1ddc6c))
                        return;
                L1ddc6c:
                    r[2].ud[0] = 0x40a00000;
                    f[13] = r[2].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[2].ud[0] = 0x41f00000;
                    f[12] = r[2].uw[0];
                    r[4].ud[0] = sx(world().nowDngMap);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1be4));
                    r[6].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x1c0fc0, 0x1ddcb4)) // setCollisionData
                        return;
                L1ddcb4:
                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                    r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                    r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] << 4);
                    r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1be0) = r[2].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[22].ud[0] = sx(word(call, r[1].uw[0] - 0x1be0));
                    r[2].ud[0] = 0x41f00000;
                    f[2] = r[2].uw[0];
                    f[3] = word(call, call.sp() + 0x90);
                    f[0] = bozo::fadd(call.ctx, f[2], f[3]);
                    word(call, call.sp() + 0xc0) = f[0];
                    r[19].ud[0] = sx(call.sp() + 0x94);
                    f[4] = word(call, r[19].uw[0]);
                    r[2].ud[0] = 0x42a00000;
                    f[1] = r[2].uw[0];
                    f[0] = bozo::fadd(call.ctx, f[1], f[4]);
                    word(call, call.sp() + 0xc4) = f[0];
                    r[20].ud[0] = sx(call.sp() + 0x98);
                    f[5] = word(call, r[20].uw[0]);
                    f[0] = bozo::fadd(call.ctx, f[2], f[5]);
                    word(call, call.sp() + 0xc8) = f[0];
                    f[0] = bozo::fsub(call.ctx, f[3], f[2]);
                    word(call, call.sp() + 0xd0) = f[0];
                    f[0] = bozo::fsub(call.ctx, f[4], f[1]);
                    word(call, call.sp() + 0xd4) = f[0];
                    f[0] = bozo::fsub(call.ctx, f[5], f[2]);
                    word(call, call.sp() + 0xd8) = f[0];
                    r[17] = {};
                    goto L1ddeac;
                L1ddd68:
                    r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    if (r[17].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sx(r[17].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[18].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 0x3510;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0xe0);
                            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                            if (call.callGuest(8, r[25].uw[0], 0x1dddd0))
                                return;
                        L1dddd0:
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, frame, call.ram, r[21].uw[0]));
                            r[5].ud[0] = sx(call.sp() + 0xe0);
                            if (call.callGuest(8, 0x127ee0, 0x1ddde0)) // CFrame::SetPosition
                                return;
                        L1ddde0:
                            r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                            f[1] = gpWord(call, -0x7f80);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[0] = word(call, r[1].uw[0] - 0x1be8);
                            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                            r[2].ud[0] = 0x40000000;
                            f[0] = r[2].uw[0];
                            f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, frame, call.ram, r[21].uw[0]));
                            f[13] = f[12];
                            f[14] = f[12];
                            if (call.callGuest(8, 0x127f50, 0x1dde1c)) // CFrame::SetScale
                                return;
                        L1dde1c:
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1be0));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[3].ud[0] = sx(r[2].uw[0] << 4);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1be4));
                            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, frame, call.ram, r[21].uw[0]));
                            r[6].ud[0] = sx(call.sp() + 0xc0);
                            if (call.callGuest(8, 0x12a390, 0x1dde70)) // C::PickUpNearPoly
                                return;
                        L1dde70:
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                            r[3].ud[0] = sx(r[3].uw[0] << 4);
                            r[4].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1be0));
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            word(call, r[1].uw[0] - 0x1be0) = r[2].uw[0];
                        }
                    }
                    r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                L1ddeac:
                    r[2].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1ddd68))
                            return;
                        goto L1ddd68;
                    }
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1be0));
                    r[2].ud[0] = sd(r[5].ud[0]) < 400 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = 0x29cf88;
                        if (call.callGuest(8, 0x104698, 0x1ddefc)) // printf
                            return;
                    }
                L1ddefc:
                    r[4] = r[21];
                    if (call.callGuest(8, 0x1d9f10, 0x1ddf08)) // CMonstorUnit::CheckDmg
                        return;
                L1ddf08:
                    r[3].ud[0] = 2;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 1;
                        if (r[2].ud[0] != r[3].ud[0])
                        {
                            if (r[2].ud[0] == 0)
                                goto L1ddfb8;
                            goto L1ddfb8;
                        }
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 3);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 3);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x50000;
                        r[1].ud[0] = r[1].ud[0] | 0x4dd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = 0x6e;
                        if (call.callGuest(8, 0x23de70, 0x1ddf5c)) // CRunScript::run
                            return;
                    L1ddf5c:
                        r[3].ud[0] = 1;
                        r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        word(call, r[2].uw[0] + 0x50) = r[3].uw[0];
                    }
                    else
                    {
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 3);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 3);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x50000;
                        r[1].ud[0] = r[1].ud[0] | 0x4dd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = 0x78;
                        if (call.callGuest(8, 0x23de70, 0x1ddfa4)) // CRunScript::run
                            return;
                    L1ddfa4:
                        r[3].ud[0] = 1;
                        r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        word(call, r[2].uw[0] + 0x50) = r[3].uw[0];
                    }
                L1ddfb8:
                    r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[4].ud[0] = sx(r[5].uw[0] << 2);
                    r[3].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c28));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[4] = r[21];
                        if (call.callGuest(8, 0x1d8570, 0x1ddff4)) // CMonstorUnit::PalletStep
                            return;
                    L1ddff4:
                        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xe468;
                        r[4].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        r[3].ud[0] = sx(word(call, r[4].uw[0]));
                        if (sd(r[3].ud[0]) <= 0)
                            goto L1df9a4;
                        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                        word(call, r[4].uw[0]) = r[3].uw[0];
                        goto L1df9a4;
                    }
                    r[2].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x50));
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b5c)));
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = sx(r[5].uw[0] << 3);
                            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 3);
                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x50000;
                            r[1].ud[0] = r[1].ud[0] | 0x4dd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = 0x32;
                            if (call.callGuest(8, 0x23de70, 0x1de088)) // CRunScript::run
                                return;
                        L1de088:
                            r[4].ud[0] = sx(0xffffffff);
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            half(call, r[1].uw[0] - 0x1b5c) = static_cast<uint16_t>(r[4].uw[0]);
                        }
                        else
                        {
                            r[2].ud[0] = sx(r[5].uw[0] << 3);
                            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 3);
                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x50000;
                            r[1].ud[0] = r[1].ud[0] | 0x4dd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = 0x64;
                            if (call.callGuest(8, 0x23de70, 0x1de0e4)) // CRunScript::run
                                return;
                        }
                    L1de0e4:
                        r[3].ud[0] = 1;
                        r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        word(call, r[2].uw[0] + 0x50) = r[3].uw[0];
                    }
                    else
                    {
                        r[2].ud[0] = sx(r[5].uw[0] << 3);
                        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 3);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x50000;
                        r[1].ud[0] = r[1].ud[0] | 0x4dd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        if (call.callGuest(8, 0x23de40, 0x1de124)) // CRunScript::resume
                            return;
                    L1de124:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 3);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 3);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x50000;
                        r[1].ud[0] = r[1].ud[0] | 0x4dd0;
                        r[2].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x34));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            word(call, r[2].uw[0] + 0x50) = 0;
                        }
                    }
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x90);
                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x1de18c))
                        return;
                L1de18c:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    f[1] = word(call, r[1].uw[0] - 0x1ab0);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1de2d4;
                    }
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xe430;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xe540;
                    r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    if (call.callGuest(8, 0x121830, 0x1de1ec)) // sceVu0CopyVector
                        return;
                L1de1ec:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    f[0] = word(call, r[1].uw[0] - 0x1ab0);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1bb0) = f[0];
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    f[1] = word(call, r[1].uw[0] - 0x1aac);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    f[0] = word(call, r[1].uw[0] - 0x1ab0);
                    f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1ab0) = f[0];
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xe550;
                    r[2].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    f[1] = word(call, r[2].uw[0]);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1de2d4;
                    }
                    word(call, r[2].uw[0]) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1bb0) = 0;
                L1de2d4:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1b88));
                    if (sd(r[2].ud[0]) <= 0)
                    {
                        r[4] = r[21];
                        if (call.callGuest(8, 0x1dcdd0, 0x1de310)) // CMonstorUnit::MoveCheck2
                            return;
                    }
                L1de310:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1b88));
                    if (sd(r[2].ud[0]) <= 0)
                    {
                        r[4] = r[21];
                        if (call.callGuest(8, 0x1dd140, 0x1de34c)) // CMonstorUnit::MoveChecMonster
                            return;
                    }
                L1de34c:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1be0) = r[22].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    f[1] = word(call, r[1].uw[0] - 0x1bb0);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::eq(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1de3d8;
                    }
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1ba8));
                    if (r[2].ud[0] != 0)
                    {
                        {
                            const bool c = bozo::ps2f::eq(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1de980;
                        }
                    L1de3d8:
                        r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                        r[2].ud[0] = 0x41200000;
                        f[2] = r[2].uw[0];
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        f[0] = word(call, r[1].uw[0] - 0x1bd0);
                        f[1] = bozo::fmul(call.ctx, f[2], f[0]);
                        f[0] = word(call, call.sp() + 0x90);
                        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                        word(call, call.sp() + 0xa0) = f[0];
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        f[0] = word(call, r[1].uw[0] - 0x1bcc);
                        f[1] = bozo::fmul(call.ctx, f[2], f[0]);
                        f[0] = word(call, r[19].uw[0]);
                        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                        r[17].ud[0] = sx(call.sp() + 0xa4);
                        word(call, r[17].uw[0]) = f[0];
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        f[0] = word(call, r[1].uw[0] - 0x1bc8);
                        f[1] = bozo::fmul(call.ctx, f[2], f[0]);
                        f[0] = word(call, r[20].uw[0]);
                        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                        r[18].ud[0] = sx(call.sp() + 0xa8);
                        word(call, r[18].uw[0]) = f[0];
                        f[0] = word(call, r[19].uw[0]);
                        r[2].ud[0] = 0x40a00000;
                        f[1] = r[2].uw[0];
                        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                        word(call, r[19].uw[0]) = f[0];
                        f[0] = word(call, r[17].uw[0]);
                        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                        word(call, r[17].uw[0]) = f[0];
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1be4));
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1be0));
                        r[6].ud[0] = sx(call.sp() + 0x90);
                        r[7].ud[0] = sx(call.sp() + 0xa0);
                        r[8].ud[0] = sx(call.sp() + 0xb0);
                        r[9] = {};
                        r[10] = {};
                        if (call.callGuest(8, 0x149d50, 0x1de4ec)) // CheckHit
                            return;
                    L1de4ec:
                        if (sd(r[2].ud[0]) >= 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1b88));
                            if (sd(r[2].ud[0]) <= 0)
                            {
                                f[1] = word(call, r[19].uw[0]);
                                r[2].ud[0] = 0x40a00000;
                                f[0] = r[2].uw[0];
                                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                                word(call, r[19].uw[0]) = f[0];
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                r[2].ud[0] = sx(r[2].uw[0] << 4);
                                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                                r[1].ud[0] = 0x20000;
                                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                word(call, r[1].uw[0] - 0x1bb0) = 0;
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[2].ud[0] = 0x3510;
                                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[5].ud[0] = sx(call.sp() + 0x90);
                                r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                                if (call.callGuest(8, r[25].uw[0], 0x1de594))
                                    return;
                            L1de594:
                                goto L1de894;
                            }
                        }
                        f[1] = word(call, r[19].uw[0]);
                        r[2].ud[0] = 0x40a00000;
                        f[0] = r[2].uw[0];
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        word(call, r[19].uw[0]) = f[0];
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(r[2].uw[0] << 4);
                        r[3].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1ba8));
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                            f[1] = word(call, r[1].uw[0] - 0x1b78);
                            f[0] = gpWord(call, -0x7f58);
                            {
                                const bool c = bozo::ps2f::le(f[1], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1de6c4;
                            }
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                            f[1] = word(call, r[1].uw[0] - 0x1bd0);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                            f[0] = word(call, r[1].uw[0] - 0x1bb0);
                            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[0] = word(call, call.sp() + 0x90);
                            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                            word(call, call.sp() + 0xa0) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[1] = word(call, r[1].uw[0] - 0x1bcc);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[0] = word(call, r[1].uw[0] - 0x1bb0);
                            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[0] = gpWord(call, -0x7ae4);
                            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                            f[0] = word(call, r[19].uw[0]);
                            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                            word(call, r[17].uw[0]) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[1] = word(call, r[1].uw[0] - 0x1bc8);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[0] = word(call, r[1].uw[0] - 0x1bb0);
                            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[0] = word(call, r[20].uw[0]);
                            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                            word(call, r[18].uw[0]) = f[0];
                        }
                        else
                        {
                        L1de6c4:
                            r[2].ud[0] = sx(r[4].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[1] = word(call, r[1].uw[0] - 0x1bd0);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[0] = word(call, r[1].uw[0] - 0x1bb0);
                            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[0] = word(call, call.sp() + 0x90);
                            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                            word(call, call.sp() + 0xa0) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[1] = word(call, r[1].uw[0] - 0x1bcc);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[0] = word(call, r[1].uw[0] - 0x1bb0);
                            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[0] = word(call, r[19].uw[0]);
                            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                            word(call, r[17].uw[0]) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[1] = word(call, r[1].uw[0] - 0x1bc8);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[0] = word(call, r[1].uw[0] - 0x1bb0);
                            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                            f[0] = word(call, r[20].uw[0]);
                            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                            word(call, r[18].uw[0]) = f[0];
                        }
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0xa0);
                        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                        if (call.callGuest(8, r[25].uw[0], 0x1de7a8))
                            return;
                    L1de7a8:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1ba8));
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                            f[1] = word(call, r[1].uw[0] - 0x1b78);
                            f[0] = gpWord(call, -0x7f58);
                            {
                                const bool c = bozo::ps2f::le(f[1], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1de894;
                            }
                            r[4].ud[0] = sx(call.sp() + 0xa0);
                            r[5].ud[0] = sx(call.sp() + 0x90);
                            if (call.callGuest(8, 0x123590, 0x1de808)) // DistVector
                                return;
                        L1de808:
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            word(call, r[1].uw[0] - 0x1bb0) = f[0];
                            f[1] = word(call, call.sp() + 0xa0);
                            f[0] = word(call, call.sp() + 0x90);
                            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                            word(call, call.sp() + 0xa0) = f[0];
                            f[1] = word(call, r[17].uw[0]);
                            f[0] = word(call, r[19].uw[0]);
                            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                            word(call, r[17].uw[0]) = f[0];
                            f[1] = word(call, r[18].uw[0]);
                            f[0] = word(call, r[20].uw[0]);
                            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                            word(call, r[18].uw[0]) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xe430;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0xa0);
                            if (call.callGuest(8, 0x121648, 0x1de894)) // sceVu0Normalize
                                return;
                        }
                    L1de894:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0xf0);
                        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1de8c4))
                            return;
                    L1de8c4:
                        f[1] = word(call, call.sp() + 0xf4);
                        r[2].ud[0] = 0x40a00000;
                        f[0] = r[2].uw[0];
                        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                        word(call, call.sp() + 0xf4) = f[0];
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1be4));
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1be0));
                        r[6].ud[0] = sx(call.sp() + 0xf0);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        f[12] = word(call, r[1].uw[0] - 0x1bec);
                        r[7].ud[0] = sx(call.sp() + 0x100);
                        r[8] = {};
                        if (call.callGuest(8, 0x14af70, 0x1de930)) // CheckWidth
                            return;
                    L1de930:
                        if (r[2].ud[0] != 0)
                        {
                            f[1] = word(call, call.sp() + 0x104);
                            r[2].ud[0] = 0x40a00000;
                            f[0] = r[2].uw[0];
                            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                            word(call, call.sp() + 0x104) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = 0x3510;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0x100);
                            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                            if (call.callGuest(8, r[25].uw[0], 0x1de980))
                                return;
                        }
                    }
                L1de980:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1b78) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x90);
                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x1de9d8))
                        return;
                L1de9d8:
                    f[1] = word(call, r[19].uw[0]);
                    r[2].ud[0] = 0x41200000;
                    f[0] = r[2].uw[0];
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, r[19].uw[0]) = f[0];
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[2].ud[0] = 0xffffffffc3020000ull;
                    f[12] = r[2].uw[0];
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1be4));
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1be0));
                    r[6].ud[0] = sx(call.sp() + 0x90);
                    r[7].ud[0] = sx(call.sp() + 0xb0);
                    r[8] = {};
                    if (call.callGuest(8, 0x14a080, 0x1dea40)) // CheckHitVertical
                        return;
                L1dea40:
                    if (sd(r[2].ud[0]) >= 0)
                    {
                        f[1] = word(call, r[19].uw[0]);
                        r[2].ud[0] = 0x41200000;
                        f[0] = r[2].uw[0];
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        word(call, r[19].uw[0]) = f[0];
                        r[2].ud[0] = sx(call.sp() + 0xb4);
                        f[1] = word(call, r[2].uw[0]);
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1deb8c;
                        }
                        word(call, r[19].uw[0]) = f[1];
                        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[4].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1ba8));
                        if (r[3].ud[0] != 0)
                        {
                            r[3].ud[0] = 0xffffffffbf800000ull;
                            f[1] = r[3].uw[0];
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            f[0] = word(call, r[1].uw[0] - 0x1bcc);
                            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            word(call, r[1].uw[0] - 0x1bcc) = f[0];
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                            r[3].ud[0] = sx(r[3].uw[0] << 4);
                            r[4].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            f[2] = word(call, r[1].uw[0] - 0x1bcc);
                            f[0] = 0;
                            {
                                const bool c = bozo::ps2f::le(f[2], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1deb8c;
                            }
                            r[3].ud[0] = 0x3f000000;
                            f[1] = r[3].uw[0];
                            r[3].ud[0] = 0x40000000;
                            f[0] = r[3].uw[0];
                            f[0] = bozo::fsub(call.ctx, f[0], f[2]);
                            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            f[0] = word(call, r[1].uw[0] - 0x1bb0);
                            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            word(call, r[1].uw[0] - 0x1bb0) = f[0];
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                            r[3].ud[0] = sx(r[3].uw[0] << 4);
                            r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xe450;
                            r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                            f[1] = word(call, r[3].uw[0]);
                            f[0] = gpWord(call, -0x7ae4);
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1deb8c;
                            }
                            word(call, r[3].uw[0]) = 0;
                        }
                    L1deb8c:
                        f[1] = word(call, r[19].uw[0]);
                        f[0] = word(call, r[2].uw[0]);
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] - 0x1b78) = f[0];
                        f[0] = word(call, r[2].uw[0]);
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] - 0x1b74) = f[0];
                        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1ba8));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = 0x3510;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0x90);
                            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                            if (call.callGuest(8, r[25].uw[0], 0x1dec48))
                                return;
                        L1dec48:
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[4].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b5a)));
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = 0x3510;
                                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                                r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[5].ud[0] = sx(call.sp() + 0xb0);
                                r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                                if (call.callGuest(8, r[25].uw[0], 0x1deca4))
                                    return;
                            }
                        }
                    }
                L1deca4:
                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[4].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    f[1] = word(call, r[1].uw[0] - 0x1bac);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::eq(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1dee44;
                    }
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x110);
                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x1ded10))
                        return;
                L1ded10:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x120);
                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
                    if (call.callGuest(8, r[25].uw[0], 0x1ded40))
                        return;
                L1ded40:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0x130);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xe440;
                    r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[6].ud[0] = sx(call.sp() + 0x110);
                    if (call.callGuest(8, 0x1217b8, 0x1ded78)) // sceVu0SubVector
                        return;
                L1ded78:
                    f[12] = word(call, call.sp() + 0x130);
                    f[13] = word(call, call.sp() + 0x138);
                    if (call.callGuest(8, 0x11dd40, 0x1ded88)) // atan2f
                        return;
                L1ded88:
                    f[20] = f[0];
                    r[17].ud[0] = sx(call.sp() + 0x124);
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    f[12] = word(call, r[17].uw[0]);
                    f[13] = f[20];
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    f[14] = word(call, r[1].uw[0] - 0x1bac);
                    r[4] = {};
                    if (call.callGuest(8, 0x1239d0, 0x1dedcc)) // AngleInterpolate
                        return;
                L1dedcc:
                    word(call, r[17].uw[0]) = f[0];
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x120);
                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x34));
                    if (call.callGuest(8, r[25].uw[0], 0x1dee00))
                        return;
                L1dee00:
                    f[12] = word(call, r[17].uw[0]);
                    f[13] = f[20];
                    f[14] = gpWord(call, -0x7a64);
                    if (call.callGuest(8, 0x123b30, 0x1dee14)) // AngleCmp
                        return;
                L1dee14:
                    if (r[2].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] - 0x1bac) = 0;
                    }
                L1dee44:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xe468;
                    r[3].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[3].uw[0]));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        word(call, r[3].uw[0]) = r[2].uw[0];
                    }
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xe478;
                    r[3].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[3].uw[0]));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        word(call, r[3].uw[0]) = r[2].uw[0];
                    }
                    r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[7].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x60000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x8c));
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = 0x50000;
                        r[1].ud[0] = r[1].ud[0] | 0xff50;
                        r[6].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        r[1].ud[0] = 0x50000;
                        r[1].ud[0] = r[1].ud[0] | 0xff60;
                        r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        r[2].ud[0] = sx(r[7].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b84)));
                        r[18].ud[0] = sx(w.dunMonsterData);
                        r[2].ud[0] = 0xa160;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                        r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                        r[7].ud[0] = sx(0xffffffff);
                        r[8] = r[7];
                        r[9] = {};
                        r[10] = {};
                        r[11] = r[7];
                        if (call.callGuest(8, 0x1add60, 0x1def50)) // CSHOT_E::Set
                            return;
                    L1def50:
                        r[1].ud[0] = 0x30000;
                        r[1].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] + 0x26e0) = r[17].uw[0];
                        r[4].ud[0] = sx(w.dunMonsterData);
                        r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        if (call.callGuest(8, 0x1ae5c0, 0x1def6c)) // CSHOT_E::SetUserID2
                            return;
                    L1def6c:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x60000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x88));
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[5].ud[0] != r[2].ud[0])
                        {
                            r[4].ud[0] = sx(w.dunMonsterData);
                            if (call.callGuest(8, 0x1ae610, 0x1defa4)) // CSHOT_E::SetDmg
                                return;
                        }
                    L1defa4:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x60000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] - 0x8c) = 0;
                    }
                    r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[7].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x60000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    r[3].ud[0] = sx(word(call, r[1].uw[0] + 0x274));
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = 0x60000;
                        r[1].ud[0] = r[1].ud[0] | 0x250;
                        r[6].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        r[1].ud[0] = 0x60000;
                        r[1].ud[0] = r[1].ud[0] | 0x260;
                        r[5].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        r[2].ud[0] = sx(r[7].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b82)));
                        r[18].ud[0] = sx(w.dunMonsterData);
                        r[2].ud[0] = 0xa160;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                        r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                        r[7].ud[0] = sx(0xffffffff);
                        r[8] = r[7];
                        r[9] = {};
                        r[10] = {};
                        r[11] = r[7];
                        if (call.callGuest(8, 0x1add60, 0x1df058)) // CSHOT_E::Set
                            return;
                    L1df058:
                        r[1].ud[0] = 0x30000;
                        r[1].ud[0] = sx(r[18].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] + 0x26e0) = r[17].uw[0];
                        r[4].ud[0] = sx(w.dunMonsterData);
                        r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        if (call.callGuest(8, 0x1ae5c0, 0x1df074)) // CSHOT_E::SetUserID2
                            return;
                    L1df074:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x60000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(word(call, r[1].uw[0] + 0x278));
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[5].ud[0] != r[2].ud[0])
                        {
                            r[4].ud[0] = sx(w.dunMonsterData);
                            if (call.callGuest(8, 0x1ae610, 0x1df0ac)) // CSHOT_E::SetDmg
                                return;
                        }
                    L1df0ac:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x60000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] + 0x274) = 0;
                    }
                    r[4] = r[21];
                    if (call.callGuest(8, 0x1d8570, 0x1df0d8)) // CMonstorUnit::PalletStep
                        return;
                L1df0d8:
                    r[4] = r[21];
                    if (call.callGuest(8, 0x1d8990, 0x1df0e4)) // CMonstorUnit::SoundCheck
                        return;
                L1df0e4:
                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                    r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                    r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] << 4);
                    r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = sx(world().dunStatus);
                        r[17].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                        r[2].ud[0] = sx(r[17].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
                        r[2].ud[0] = sx(r[3].uw[0] << 5);
                        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                        r[3].ud[0] = sx(r[2].uw[0] << 3);
                        r[2].ud[0] = 0xaa8;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[19].ud[0] = sx(r[2].uw[0] + 0x450c);
                        r[18] = {};
                        r[5] = r[17];
                        if (call.callGuest(8, 0x1be4b0, 0x1df158)) // CDngStatusData::CheckDefaultWeapon
                            return;
                    L1df158:
                        if (r[2].ud[0] == 0)
                        {
                            r[18].ud[0] = 1;
                        }
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                        r[3].ud[0] = 0x10c;
                        if (r[4].ud[0] == r[3].ud[0])
                        {
                            r[4].ud[0] = sx(world().saveDataPtr);
                            r[5].ud[0] = 0x30;
                            if (call.callGuest(8, 0x158200, 0x1df184)) // CSaveData::GetGameFlag
                                return;
                        L1df184:
                            if (r[2].ud[0] == 0)
                            {
                                r[18].ud[0] = 1;
                            }
                        }
                        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c2c));
                        if (r[3].ud[0] == r[17].ud[0])
                        {
                            if (r[18].ud[0] == 0)
                            {
                                r[4] = r[19];
                                if (call.callGuest(8, 0x232080, 0x1df1d4)) // GetWeaponMaxExp
                                    return;
                            L1df1d4:
                                r[18] = r[2];
                                r[8].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx(r[8].uw[0] << 2);
                                r[6].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
                                r[3].ud[0] = sx(r[6].uw[0] << 2);
                                r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                                r[3].ud[0] = sx(r[3].uw[0] << 4);
                                r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                                r[1].ud[0] = 0x20000;
                                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x1b80));
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, uraDungeon, call.ram, r[21].uw[0]));
                                if (r[3].ud[0] != 0)
                                {
                                    r[7].ud[0] = sx(r[7].uw[0] << 1);
                                }
                                r[3].ud[0] = sx(r[8].uw[0] << 3);
                                r[6].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
                                r[3].ud[0] = sx(r[6].uw[0] << 3);
                                r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                                r[3].ud[0] = sx(r[3].uw[0] << 4);
                                r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                                r[1].ud[0] = 0x50000;
                                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                r[3].ud[0] = sx(word(call, r[1].uw[0] + 0x5754));
                                r[3].ud[0] = r[3].ud[0] & 0x2000;
                                if (r[3].ud[0] != 0)
                                {
                                    f[0] = r[7].uw[0];
                                    f[1] = bozo::ps2f::fromInt(f[0]);
                                    f[0] = gpWord(call, -0x7cf8);
                                    f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                                    if (call.callGuest(8, 0x1110b0, 0x1df25c)) // fptosi
                                        return;
                                L1df25c:
                                    r[7] = r[2];
                                }
                                r[3].ud[0] = sx(world().dunStatus);
                                r[1].ud[0] = 0x10000;
                                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x74f0));
                                r[3].ud[0] = 0xa;
                                if (r[4].ud[0] == r[3].ud[0])
                                {
                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x14)));
                                    r[3].ud[0] = sx(r[3].uw[0] - r[7].uw[0]);
                                    half(call, r[19].uw[0] + 0x14) = static_cast<uint16_t>(r[3].uw[0]);
                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x14)));
                                    if (sd(r[3].ud[0]) > 0)
                                        goto L1df314;
                                    half(call, r[19].uw[0] + 0x14) = static_cast<uint16_t>(0);
                                    goto L1df314;
                                }
                                if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x1df2a0)) // the port's ABS gain site (cheats)
                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x14)));
                                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[4].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
                                    r[3].ud[0] = sd(r[4].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
                                    if (r[3].ud[0] == 0)
                                    {
                                        half(call, r[19].uw[0] + 0x14) = static_cast<uint16_t>(r[18].uw[0]);
                                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                                        if (call.callGuest(8, 0x1d1000, 0x1df2d0)) // GetCommonItemDataSystemMsg
                                            return;
                                    L1df2d0:
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).itemName1 = r[2].uw[0];
                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0] + 0x2)));
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).itemValue1 = r[3].uw[0];
                                        r[3].ud[0] = 0x96;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).messageId = r[3].uw[0];
                                        r[3].ud[0] = 0x1e0;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).framesLeft = r[3].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).altWindow = 0;
                                        half(call, r[19].uw[0] + 0x14) = static_cast<uint16_t>(r[18].uw[0]);
                                        goto L1df314;
                                    }
                                    half(call, r[19].uw[0] + 0x14) = static_cast<uint16_t>(r[4].uw[0]);
                                }
                            }
                        }
                    L1df314:
                        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx(r[4].uw[0] << 3);
                        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = sx(r[4].uw[0] << 3);
                        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x50000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        r[3].ud[0] = sx(word(call, r[1].uw[0] + 0x5754));
                        r[3].ud[0] = r[3].ud[0] & 0x10;
                        if (r[3].ud[0] != 0)
                        {
                            r[2].ud[0] = 0x437f0000;
                            f[12] = r[2].uw[0];
                            r[4].ud[0] = sx(world().dunStatus);
                            r[5] = r[17];
                            r[6].ud[0] = 0xa;
                            if (call.callGuest(8, 0x1be510, 0x1df364)) // CUserStatus::AddDrink
                                return;
                        }
                    L1df364:
                        r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx(r[5].uw[0] << 2);
                        r[4].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1bf4));
                        if (sd(r[3].ud[0]) > 0)
                        {
                            r[2].ud[0] = 0x3510;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0x140);
                            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                            if (call.callGuest(8, r[25].uw[0], 0x1df3c0))
                                return;
                        L1df3c0:
                            f[0] = word(call, call.sp() + 0x140);
                            r[2].ud[0] = 0x3fc00000;
                            f[2] = r[2].uw[0];
                            f[0] = bozo::fadd(call.ctx, f[0], f[2]);
                            word(call, call.sp() + 0x140) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[1] = word(call, r[1].uw[0] - 0x1b78);
                            f[0] = word(call, call.sp() + 0x144);
                            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                            word(call, call.sp() + 0x144) = f[0];
                            f[0] = word(call, call.sp() + 0x140);
                            f[0] = bozo::fadd(call.ctx, f[0], f[2]);
                            word(call, call.sp() + 0x140) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[4].ud[0] = sx(w.dunRandomItem);
                            r[5].ud[0] = sx(call.sp() + 0x140);
                            r[6].ud[0] = 1;
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x1bf4));
                            r[8].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x1d71f0, 0x1df458)) // CRandomItem::Set
                                return;
                        L1df458:
                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                            r[3].ud[0] = sx(r[3].uw[0] << 4);
                            r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                            word(call, r[1].uw[0] - 0x1bf8) = 0;
                        }
                        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = sx(r[4].uw[0] << 2);
                        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[5].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1bf0)));
                        r[3].ud[0] = 2;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b56)));
                            if (r[3].ud[0] != 0)
                            {
                                r[1].ud[0] = 0x20000;
                                r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b90)));
                                r[2].ud[0] = 0x2a0000;
                                r[4].ud[0] = 0x29cf90;
                                if (call.callGuest(8, 0x104698, 0x1df4e4)) // printf
                                    return;
                            L1df4e4:
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                r[2].ud[0] = sx(r[2].uw[0] << 4);
                                r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                                r[1].ud[0] = 0x20000;
                                r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b90)));
                                r[3].ud[0] = sx(0xffffffff);
                                if (r[2].ud[0] == r[3].ud[0])
                                {
                                    r[1].ud[0] = 0x20000;
                                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b50)));
                                    if (r[2].ud[0] != r[3].ud[0])
                                    {
                                        if (call.callGuest(8, 0x1046f8, 0x1df534)) // rand
                                            return;
                                    L1df534:
                                        f[0] = r[2].uw[0];
                                        f[1] = bozo::ps2f::fromInt(f[0]);
                                        r[2].ud[0] = 0x42c80000;
                                        f[0] = r[2].uw[0];
                                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                        r[2].ud[0] = 0x4f000000;
                                        f[0] = r[2].uw[0];
                                        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                                        r[2].ud[0] = 0x41200000;
                                        f[0] = r[2].uw[0];
                                        {
                                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                                            call.leaveCondition(c);
                                            if (!c)
                                                goto L1df5b0;
                                        }
                                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                                        r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                                        r[1].ud[0] = 0x20000;
                                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b50)));
                                        r[1].ud[0] = 0x20000;
                                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                        half(call, r[1].uw[0] - 0x1b90) = static_cast<uint16_t>(r[2].uw[0]);
                                    }
                                }
                            L1df5b0:
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                r[2].ud[0] = sx(r[2].uw[0] << 4);
                                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                                r[1].ud[0] = 0x20000;
                                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b90)));
                                r[2].ud[0] = sx(0xffffffff);
                                if (r[4].ud[0] != r[2].ud[0])
                                {
                                    if (call.callGuest(8, 0x1b5680, 0x1df5ec)) // SetGateKeyStack
                                        return;
                                L1df5ec:
                                    if (r[2].ud[0] == 0)
                                        goto L1df7ac;
                                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                    r[2].ud[0] = 0x3510;
                                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                    r[1].ud[0] = 0x10000;
                                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                    r[5].ud[0] = sx(call.sp() + 0x150);
                                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                                    if (call.callGuest(8, r[25].uw[0], 0x1df624))
                                        return;
                                L1df624:
                                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                                    r[1].ud[0] = 0x20000;
                                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                    f[1] = word(call, r[1].uw[0] - 0x1b78);
                                    f[0] = word(call, call.sp() + 0x154);
                                    f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                                    word(call, call.sp() + 0x154) = f[0];
                                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                                    r[1].ud[0] = 0x20000;
                                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                    r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b90)));
                                    r[4].ud[0] = sx(w.dunRandomItem);
                                    r[5].ud[0] = sx(call.sp() + 0x150);
                                    r[6].ud[0] = 1;
                                    r[7].ud[0] = sx(0xffffffff);
                                    if (call.callGuest(8, 0x1d71f0, 0x1df698)) // CRandomItem::Set
                                        return;
                                L1df698:
                                }
                                else
                                {
                                    r[4] = r[21];
                                    if (call.callGuest(8, 0x1d9d60, 0x1df6ac)) // CMonstorUnit::SelectAttachi
                                        return;
                                L1df6ac:
                                    r[17] = r[2];
                                    r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                    r[3].ud[0] = sx(r[5].uw[0] << 2);
                                    r[4].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                                    r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                                    r[6].ud[0] = sx(r[3].uw[0] << 4);
                                    r[3].ud[0] = sx(r[6].uw[0] + r[21].uw[0]);
                                    r[1].ud[0] = 0x20000;
                                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                    r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1c2c));
                                    r[3].ud[0] = sx(0xffffffff);
                                    if (r[4].ud[0] == r[3].ud[0])
                                    {
                                        if (r[17].ud[0] != r[3].ud[0])
                                        {
                                            r[2].ud[0] = 0x3510;
                                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
                                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                            r[1].ud[0] = 0x10000;
                                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                            r[5].ud[0] = sx(call.sp() + 0x160);
                                            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                                            if (call.callGuest(8, r[25].uw[0], 0x1df718))
                                                return;
                                        L1df718:
                                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                                            r[1].ud[0] = 0x20000;
                                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                            f[1] = word(call, r[1].uw[0] - 0x1b78);
                                            f[0] = word(call, call.sp() + 0x164);
                                            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                                            word(call, call.sp() + 0x164) = f[0];
                                            r[4].ud[0] = sx(w.dunRandomItem);
                                            r[5].ud[0] = sx(call.sp() + 0x160);
                                            r[6].ud[0] = 1;
                                            r[7].ud[0] = sx(0xffffffff);
                                            r[8] = r[17];
                                            if (call.callGuest(8, 0x1d71f0, 0x1df768)) // CRandomItem::Set
                                                return;
                                        L1df768:
                                            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                                            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                            r[3].ud[0] = sx(r[4].uw[0] << 2);
                                            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                                            r[3].ud[0] = sx(r[3].uw[0] << 4);
                                            r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                                            r[1].ud[0] = 0x20000;
                                            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                            half(call, r[1].uw[0] - 0x1b90) = static_cast<uint16_t>(r[17].uw[0]);
                                            goto L1df7ac;
                                        }
                                    }
                                    r[4].ud[0] = sx(0xffffffff);
                                    r[3].ud[0] = sx(r[6].uw[0] + r[21].uw[0]);
                                    r[1].ud[0] = 0x20000;
                                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                    half(call, r[1].uw[0] - 0x1b90) = static_cast<uint16_t>(r[4].uw[0]);
                                }
                            L1df7ac:
                                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[3].ud[0] = sx(r[4].uw[0] << 2);
                                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                r[3].ud[0] = sx(r[4].uw[0] << 2);
                                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                                r[3].ud[0] = sx(r[3].uw[0] << 4);
                                r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                                r[1].ud[0] = 0x20000;
                                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b90)));
                                r[3].ud[0] = sx(0xffffffff);
                                if (r[4].ud[0] == r[3].ud[0])
                                {
                                    if (call.callGuest(8, 0x1046f8, 0x1df7e8)) // rand
                                        return;
                                L1df7e8:
                                    f[0] = r[2].uw[0];
                                    f[1] = bozo::ps2f::fromInt(f[0]);
                                    r[2].ud[0] = 0x42c80000;
                                    f[0] = r[2].uw[0];
                                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                    r[2].ud[0] = 0x4f000000;
                                    f[0] = r[2].uw[0];
                                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                    if (call.callGuest(8, 0x1110b0, 0x1df81c)) // fptosi
                                        return;
                                L1df81c:
                                    r[18].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                    r[3].ud[0] = sx(r[18].uw[0] << 2);
                                    r[4].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                                    r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                                    r[3].ud[0] = sx(r[3].uw[0] << 4);
                                    r[4].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                                    r[1].ud[0] = 0x20000;
                                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                                    r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1bf8));
                                    r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                    if (r[1].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x20000;
                                        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                                        r[17].ud[0] = sx(word(call, r[1].uw[0] - 0x1bfc));
                                        if (call.callGuest(8, 0x1046f8, 0x1df864)) // rand
                                            return;
                                    L1df864:
                                        f[0] = r[2].uw[0];
                                        f[1] = bozo::ps2f::fromInt(f[0]);
                                        f[0] = r[17].uw[0];
                                        f[0] = bozo::ps2f::fromInt(f[0]);
                                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                        r[2].ud[0] = 0x40000000;
                                        f[0] = r[2].uw[0];
                                        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                                        r[2].ud[0] = 0x4f000000;
                                        f[0] = r[2].uw[0];
                                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                        if (call.callGuest(8, 0x1110b0, 0x1df8a8)) // fptosi
                                            return;
                                    L1df8a8:
                                        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                                        r[2].ud[0] = sx(r[18].uw[0] << 3);
                                        r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                                        r[2].ud[0] = sx(r[3].uw[0] << 3);
                                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                                        r[1].ud[0] = 0x50000;
                                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                        r[3].ud[0] = sx(word(call, r[1].uw[0] + 0x5754));
                                        r[2].ud[0] = r[3].ud[0] & 0x2;
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[17].ud[0] = sx(r[17].uw[0] << 1);
                                        }
                                        r[2].ud[0] = r[3].ud[0] & 0x4;
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[2].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
                                            if (r[2].ud[0] == 0)
                                            {
                                                r[4] = r[17];
                                                if (call.callGuest(8, 0x1103f0, 0x1df904)) // litodp
                                                    return;
                                            L1df904:
                                                r[3].ud[0] = 0x3fe00000;
                                                r[5].ud[0] = r[3].ud[0] << 32;
                                                r[4] = r[2];
                                                if (call.callGuest(8, 0x10fe78, 0x1df918)) // dpmul
                                                    return;
                                            L1df918:
                                                r[4] = r[2];
                                                if (call.callGuest(8, 0x1104a8, 0x1df924)) // dptoli
                                                    return;
                                            L1df924:
                                                r[17] = r[2];
                                            }
                                        }
                                        r[2].ud[0] = 0x3510;
                                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
                                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                                        r[1].ud[0] = 0x10000;
                                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                        r[5].ud[0] = sx(call.sp() + 0x170);
                                        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                                        if (call.callGuest(8, r[25].uw[0], 0x1df954))
                                            return;
                                    L1df954:
                                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                                        r[1].ud[0] = 0x20000;
                                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                        f[1] = word(call, r[1].uw[0] - 0x1b78);
                                        f[0] = word(call, call.sp() + 0x174);
                                        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                                        word(call, call.sp() + 0x174) = f[0];
                                        r[4].ud[0] = sx(w.dunRandomItem);
                                        r[5].ud[0] = sx(call.sp() + 0x170);
                                        r[6].ud[0] = 1;
                                        r[7] = r[17];
                                        r[8].ud[0] = sx(0xffffffff);
                                        if (call.callGuest(8, 0x1d71f0, 0x1df9a4)) // CRandomItem::Set
                                            return;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        L1df9a4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1df9a8:
            r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1dd838))
                    return;
                goto L1dd838;
            }
        }
        f[20] = word(call, call.sp());
        call.close(0x180, saves);
    }
    DC_RESUMES(0x1dd540, 0x1dd578, 0x1dd680, 0x1dd78c, 0x1dd5a8, 0x1dd984, 0x1ddaac, 0x1ddc14, 0x1ddc6c, 0x1ddcb4,
               0x1dddd0, 0x1ddde0, 0x1dde1c, 0x1dde70, 0x1ddd68, 0x1ddefc, 0x1ddf08, 0x1ddf5c, 0x1ddfa4, 0x1ddff4,
               0x1de088, 0x1de0e4, 0x1de124, 0x1de18c, 0x1de1ec, 0x1de310, 0x1de34c, 0x1de4ec, 0x1de594, 0x1de7a8,
               0x1de808, 0x1de894, 0x1de8c4, 0x1de930, 0x1de980, 0x1de9d8, 0x1dea40, 0x1dec48, 0x1deca4, 0x1ded10,
               0x1ded40, 0x1ded78, 0x1ded88, 0x1dedcc, 0x1dee00, 0x1dee14, 0x1def50, 0x1def6c, 0x1defa4, 0x1df058,
               0x1df074, 0x1df0ac, 0x1df0d8, 0x1df0e4, 0x1df158, 0x1df184, 0x1df1d4, 0x1df25c, 0x1df2d0, 0x1df364,
               0x1df3c0, 0x1df458, 0x1df4e4, 0x1df534, 0x1df5ec, 0x1df624, 0x1df698, 0x1df6ac, 0x1df718, 0x1df768,
               0x1df7e8, 0x1df81c, 0x1df864, 0x1df8a8, 0x1df904, 0x1df918, 0x1df924, 0x1df954, 0x1df9a4, 0x1dd838);

    // void CMonstorUnit::CheckDmg(): the monsters hit: the damage, its elements, the hit values shown. The HP's
    // subtraction (0x1DC3F4) stays the port's cheats' hook.
    DC_ROUTINE(0x1d9f10, "CheckDmg__12CMonstorUnitFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1da0a0: goto L1da0a0;
        case 0x1da14c: goto L1da14c;
        case 0x1da17c: goto L1da17c;
        case 0x1da1b8: goto L1da1b8;
        case 0x1da1cc: goto L1da1cc;
        case 0x1da1f4: goto L1da1f4;
        case 0x1da258: goto L1da258;
        case 0x1da2b4: goto L1da2b4;
        case 0x1da2c8: goto L1da2c8;
        case 0x1da2dc: goto L1da2dc;
        case 0x1da2f0: goto L1da2f0;
        case 0x1da318: goto L1da318;
        case 0x1d9f8c: goto L1d9f8c;
        case 0x1da830: goto L1da830;
        case 0x1da898: goto L1da898;
        case 0x1da8c8: goto L1da8c8;
        case 0x1da8fc: goto L1da8fc;
        case 0x1da918: goto L1da918;
        case 0x1daaa8: goto L1daaa8;
        case 0x1daa5c: goto L1daa5c;
        case 0x1dab38: goto L1dab38;
        case 0x1dac3c: goto L1dac3c;
        case 0x1dad24: goto L1dad24;
        case 0x1dad34: goto L1dad34;
        case 0x1dad74: goto L1dad74;
        case 0x1dada8: goto L1dada8;
        case 0x1dae9c: goto L1dae9c;
        case 0x1daf4c: goto L1daf4c;
        case 0x1daf98: goto L1daf98;
        case 0x1dafc0: goto L1dafc0;
        case 0x1dac60: goto L1dac60;
        case 0x1db0e4: goto L1db0e4;
        case 0x1db200: goto L1db200;
        case 0x1db234: goto L1db234;
        case 0x1db274: goto L1db274;
        case 0x1db2ac: goto L1db2ac;
        case 0x1db300: goto L1db300;
        case 0x1db390: goto L1db390;
        case 0x1db468: goto L1db468;
        case 0x1db478: goto L1db478;
        case 0x1db4b8: goto L1db4b8;
        case 0x1db4ec: goto L1db4ec;
        case 0x1db618: goto L1db618;
        case 0x1db668: goto L1db668;
        case 0x1db788: goto L1db788;
        case 0x1db7b4: goto L1db7b4;
        case 0x1db81c: goto L1db81c;
        case 0x1db934: goto L1db934;
        case 0x1dbdcc: goto L1dbdcc;
        case 0x1dbddc: goto L1dbddc;
        case 0x1dbe24: goto L1dbe24;
        case 0x1dbe88: goto L1dbe88;
        case 0x1dbe9c: goto L1dbe9c;
        case 0x1dc1b4: goto L1dc1b4;
        case 0x1dc268: goto L1dc268;
        case 0x1dc274: goto L1dc274;
        case 0x1dc294: goto L1dc294;
        case 0x1dc300: goto L1dc300;
        case 0x1dc3c4: goto L1dc3c4;
        case 0x1dc484: goto L1dc484;
        case 0x1dc610: goto L1dc610;
        case 0x1dc624: goto L1dc624;
        case 0x1dc670: goto L1dc670;
        case 0x1dc780: goto L1dc780;
        case 0x1da96c: goto L1da96c;
        default: break;
        }
        call.open(0x270, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[16] = {};
        r[23] = {};
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c28));
        if (sd(r[2].ud[0]) <= 0)
        {
            r[17] = {};
            goto L1da31c;
        L1d9f8c:
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = 0x350;
            r[8].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[8].uw[0] + r[21].uw[0]);
            r[19].ud[0] = sx(r[17].uw[0] << 2);
            r[3].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x59b0));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x3510;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                f[1] = word(call, r[1].uw[0] - 0x40);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                f[0] = word(call, r[1].uw[0] - 0x5a30);
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1da318;
                }
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                f[0] = word(call, r[1].uw[0] - 0x59f0);
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1da318;
                }
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[6].ud[0] = sx(word(call, r[1].uw[0] - 0x5b30));
                r[2].ud[0] = sx(r[7].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c20));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[6].ud[0] = sx(r[6].uw[0] << 1);
                }
                r[4].ud[0] = sx(r[21].uw[0] + r[8].uw[0]);
                r[2].ud[0] = sx(r[17].uw[0] << 4);
                r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
                f[13] = 0;
                r[4].ud[0] = sx(world().dunCollision);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = r[1].ud[0] | 0xa350;
                r[5].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[7].ud[0] = 2;
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                f[12] = word(call, r[1].uw[0] - 0x5b70);
                r[8].ud[0] = 1;
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[9].ud[0] = sx(word(call, r[1].uw[0] - 0x5af0));
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[10].ud[0] = sx(word(call, r[1].uw[0] - 0x5a70));
                r[11] = {};
                if (call.callGuest(8, 0x1b57a0, 0x1da0a0)) // CCollisionData::Set
                    return;
            L1da0a0:
                r[18] = r[2];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[6].ud[0] = sx(r[2].uw[0] + 0xc8);
                r[7].ud[0] = sx(world().dunCollision);
                r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[7].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 5);
                r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
                word(call, r[2].uw[0] + 0x58) = r[6].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[7].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 5);
                r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
                word(call, r[2].uw[0] + 0x60) = r[17].uw[0];
                r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = 0x350;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[6].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x5af0));
                r[2].ud[0] = 3;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x60000;
                    r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    f[20] = word(call, r[1].uw[0] - 0x5ab0);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::eq(f[0], f[20]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1da1fc;
                    }
                    r[4].ud[0] = sx(call.sp() + 0x110);
                    r[2].ud[0] = 0x1ea0000;
                    r[5].ud[0] = 0x1ea1d30;
                    if (call.callGuest(8, 0x121830, 0x1da14c)) // sceVu0CopyVector
                        return;
                L1da14c:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x120);
                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x1da17c))
                        return;
                L1da17c:
                    f[1] = word(call, call.sp() + 0x110);
                    f[0] = word(call, call.sp() + 0x120);
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0x110) = f[0];
                    word(call, call.sp() + 0x114) = 0;
                    f[1] = word(call, call.sp() + 0x118);
                    f[0] = word(call, call.sp() + 0x128);
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0x118) = f[0];
                    r[2].ud[0] = 0x3f800000;
                    word(call, call.sp() + 0x11c) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0x110);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x1da1b8)) // sceVu0Normalize
                        return;
                L1da1b8:
                    r[19].ud[0] = sx(world().dunCollision);
                    r[4].ud[0] = sx(call.sp() + 0x250);
                    r[5].ud[0] = sx(call.sp() + 0x110);
                    if (call.callGuest(8, 0x121648, 0x1da1cc)) // sceVu0Normalize
                        return;
                L1da1cc:
                    r[2].ud[0] = sx(r[18].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 5);
                    r[3].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = 0x3f800000;
                    f[12] = r[2].uw[0];
                    r[4].ud[0] = sx(r[3].uw[0] + 0x20);
                    r[5].ud[0] = sx(call.sp() + 0x250);
                    if (call.callGuest(8, 0x122118, 0x1da1f4)) // sceVu0ScaleVectorXYZ
                        return;
                L1da1f4:
                    goto L1da318;
                L1da1fc:
                    r[2].ud[0] = 0x43340000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[20], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1da228;
                    }
                    r[2].ud[0] = 0x43b40000;
                    f[0] = r[2].uw[0];
                    f[20] = bozo::fsub(call.ctx, f[20], f[0]);
                L1da228:
                    f[0] = gpWord(call, -0x7e88);
                    f[20] = bozo::fmul(call.ctx, f[0], f[20]);
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x78));
                    if (call.callGuest(8, r[25].uw[0], 0x1da258))
                        return;
                L1da258:
                    f[0] = word(call, r[2].uw[0] + 0x4);
                    f[20] = bozo::fadd(call.ctx, f[20], f[0]);
                    f[0] = gpWord(call, -0x7a88);
                    {
                        const bool c = bozo::ps2f::le(f[20], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1da278;
                    }
                    f[20] = bozo::fsub(call.ctx, f[20], f[0]);
                L1da278:
                    f[0] = gpWord(call, -0x7a84);
                    {
                        const bool c = bozo::ps2f::lt(f[20], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1da294;
                    }
                    f[0] = gpWord(call, -0x7a80);
                    f[20] = bozo::fadd(call.ctx, f[20], f[0]);
                L1da294:
                    r[2].ud[0] = 0x290000;
                    r[2].ud[0] = 0x291820;
                    r[3].ud[0] = sx(call.sp() + 0x130);
                    lq(call.ram, r[2].uw[0], &r[2]);
                    sq(call.ram, r[3].uw[0], &r[2]);
                    r[4].ud[0] = sx(call.sp() + 0x180);
                    if (call.callGuest(8, 0x1218a8, 0x1da2b4)) // sceVu0UnitMatrix
                        return;
                L1da2b4:
                    r[4].ud[0] = sx(call.sp() + 0x140);
                    r[5].ud[0] = sx(call.sp() + 0x180);
                    f[12] = f[20];
                    if (call.callGuest(8, 0x121a98, 0x1da2c8)) // sceVu0RotMatrixY
                        return;
                L1da2c8:
                    r[4].ud[0] = sx(call.sp() + 0x130);
                    r[5].ud[0] = sx(call.sp() + 0x140);
                    r[6] = r[4];
                    if (call.callGuest(8, 0x121588, 0x1da2dc)) // sceVu0ApplyMatrix
                        return;
                L1da2dc:
                    r[19].ud[0] = sx(world().dunCollision);
                    r[4].ud[0] = sx(call.sp() + 0x260);
                    r[5].ud[0] = sx(call.sp() + 0x130);
                    if (call.callGuest(8, 0x121648, 0x1da2f0)) // sceVu0Normalize
                        return;
                L1da2f0:
                    r[2].ud[0] = sx(r[18].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 5);
                    r[3].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = 0x3f800000;
                    f[12] = r[2].uw[0];
                    r[4].ud[0] = sx(r[3].uw[0] + 0x20);
                    r[5].ud[0] = sx(call.sp() + 0x260);
                    if (call.callGuest(8, 0x122118, 0x1da318)) // sceVu0ScaleVectorXYZ
                        return;
                }
            }
        L1da318:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1da31c:
            r[2].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d9f8c))
                    return;
                goto L1d9f8c;
            }
        }
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c0c));
        if (sd(r[2].ud[0]) <= 0)
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xe3d8;
            r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[3].uw[0]));
            if (sd(r[2].ud[0]) > 0)
            {
                word(call, r[3].uw[0]) = 0;
                r[4].ud[0] = 1;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                half(call, r[1].uw[0] - 0x1b3c) = static_cast<uint16_t>(r[4].uw[0]);
            }
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b6c) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c28));
            if (sd(r[2].ud[0]) > 0)
            {
                r[6].ud[0] = 0x43200000;
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ae0) = r[6].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1adc) = r[6].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ad8) = r[6].uw[0];
                r[2].ud[0] = 1;
                r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(r[6].uw[0] << 2);
                r[6].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                r[3].ud[0] = sx(r[6].uw[0] << 2);
                r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ad0) = r[2].uw[0];
                r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(r[6].uw[0] << 2);
                r[6].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                r[3].ud[0] = sx(r[6].uw[0] << 2);
                r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[6].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c28));
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1c28) = r[3].uw[0];
                r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(r[6].uw[0] << 2);
                r[6].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                r[3].ud[0] = sx(r[6].uw[0] << 2);
                r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[6].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c28));
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                    half(call, r[1].uw[0] - 0x1b3c) = static_cast<uint16_t>(r[2].uw[0]);
                }
            }
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c1c));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = 0x41c80000;
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ae0) = r[2].uw[0];
                r[6].ud[0] = 0x42160000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1adc) = r[6].uw[0];
                r[6].ud[0] = 0x427f0000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ad8) = r[6].uw[0];
                r[6].ud[0] = 1;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ad0) = r[6].uw[0];
            }
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c20));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = 0x42ff0000;
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ae0) = r[2].uw[0];
                r[6].ud[0] = 0x42a00000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1adc) = r[6].uw[0];
                r[6].ud[0] = 0x41700000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ad8) = r[6].uw[0];
                r[6].ud[0] = 1;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ad0) = r[6].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c20));
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1c20) = r[2].uw[0];
            }
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c24));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2].ud[0] = 0x423c0000;
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ae0) = r[2].uw[0];
                r[6].ud[0] = 0x3f000000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1adc) = r[6].uw[0];
                r[6].ud[0] = 0x427f0000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ad8) = r[6].uw[0];
                r[6].ud[0] = 1;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ad0) = r[6].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c24));
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1c24) = r[2].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xe3dc;
                r[3].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[3].uw[0]));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0xb4;
                    word(call, r[3].uw[0]) = r[2].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[17].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
                    f[0] = word(call, r[1].uw[0] - 0x1c10);
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[0] = gpWord(call, -0x7f80);
                    f[20] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
                    r[16].ud[0] = sx(word(call, r[1].uw[0] - 0x1c0c));
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x1da830)) // fptosi
                        return;
                L1da830:
                    r[2].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1c0c) = r[2].uw[0];
                    r[16].ud[0] = 1;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xe3f4;
                    r[3].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[3].uw[0]));
                    if (sd(r[2].ud[0]) <= 0)
                    {
                        word(call, r[3].uw[0]) = 0;
                        r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, liveCount, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        DC_FIELD(CMonstorUnit, liveCount, call.ram, r[21].uw[0]) = r[2].uw[0];
                        r[16].ud[0] = 2;
                        r[4].ud[0] = sx(world().dunStatus);
                        if (call.callGuest(8, 0x1bf700, 0x1da898)) // CDngStatusData::AddKills
                            return;
                    }
                L1da898:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x1c0);
                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x1da8c8))
                        return;
                L1da8c8:
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    f[1] = word(call, r[1].uw[0] - 0x27c);
                    f[0] = word(call, call.sp() + 0x1c4);
                    f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                    word(call, call.sp() + 0x1c4) = f[0];
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x1da8fc)) // fptosi
                        return;
                L1da8fc:
                    r[4].ud[0] = sx(w.dunHitValues);
                    r[5].ud[0] = sx(call.sp() + 0x1c0);
                    r[6] = r[2];
                    r[7] = {};
                    r[8] = {};
                    if (call.callGuest(8, 0x1b6300, 0x1da918)) // HitValueEntry
                        return;
                }
            }
        L1da918:
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1b98));
            if (sd(r[2].ud[0]) > 0)
            {
                r[2] = r[16];
                goto L1dc7d8;
            }
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b4c) = 0;
            word(call, call.sp() + 0xb0) = 0;
            goto L1dc7c4;
        L1da96c:
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[7].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[6].uw[0] + r[21].uw[0]);
            r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
            r[5].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] + 0x5450));
            if (r[2].ud[0] == 0)
                goto L1dc7b8;
            r[4].ud[0] = 1;
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            f[2] = word(call, r[1].uw[0] + 0x53d0);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::eq(f[0], f[2]);
                call.leaveCondition(c);
                if (c)
                    goto L1daa18;
            }
            r[2].ud[0] = 0x3510;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[1].uw[0] - 0x40);
            {
                const bool c = bozo::ps2f::lt(f[2], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1daa14;
            }
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] + 0x5410);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1daa18;
            }
        L1daa14:
            r[4] = {};
        L1daa18:
            if (r[4].ud[0] == 0)
                goto L1dc7b8;
            r[3].ud[0] = sx(r[6].uw[0] + r[21].uw[0]);
            r[2].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[20] = word(call, r[1].uw[0] + 0x5390);
            r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
            r[30].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[3].uw[0] + r[30].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = r[1].ud[0] | 0x5250;
            r[20].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[17].ud[0] = sx(world().dunCollision);
            r[18] = {};
            goto L1daad0;
        L1daa5c:
            r[3].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x3c00));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                r[19].ud[0] = sx(r[2].uw[0] << 5);
                r[5].ud[0] = sx(r[19].uw[0] + r[17].uw[0]);
                r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x48));
                r[2].ud[0] = r[2].ud[0] & 0x2;
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x70));
                    r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x74));
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[4] = r[20];
                        if (call.callGuest(8, 0x123590, 0x1daaa8)) // DistVector
                            return;
                    L1daaa8:
                        r[2].ud[0] = sx(r[19].uw[0] + r[17].uw[0]);
                        f[1] = word(call, r[2].uw[0] + 0x3c);
                        f[1] = bozo::fadd(call.ctx, f[20], f[1]);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1daacc;
                        }
                        goto L1daae0;
                    }
                }
            }
        L1daacc:
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1daad0:
            r[2].ud[0] = sd(r[18].ud[0]) < 96 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1daa5c))
                    return;
                goto L1daa5c;
            }
            r[18].ud[0] = sx(0xffffffff);
        L1daae0:
            r[5] = {};
            r[2].ud[0] = sx(0xffffffff);
            if (r[18].ud[0] != r[2].ud[0])
            {
                r[4].ud[0] = sx(world().dunCollision);
                r[2].ud[0] = sx(r[18].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                r[7].ud[0] = sx(r[2].uw[0] << 5);
                r[2].ud[0] = sx(r[7].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x5c));
                r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                if (r[3].ud[0] == r[6].ud[0])
                {
                    r[5].ud[0] = 1;
                }
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] != r[2].ud[0])
                {
                    if (r[3].ud[0] != r[6].ud[0])
                    {
                        r[17].ud[0] = sx(r[4].uw[0] + r[7].uw[0]);
                        if (call.callGuest(8, 0x1046f8, 0x1dab38)) // rand
                            return;
                    L1dab38:
                        f[0] = r[2].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        r[2].ud[0] = 0x42c80000;
                        f[0] = r[2].uw[0];
                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                        r[2].ud[0] = 0x4f000000;
                        f[0] = r[2].uw[0];
                        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x50));
                        r[2].ud[0] = r[2].ud[0] & 0x1000;
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b52)));
                            f[0] = r[2].uw[0];
                            f[0] = bozo::ps2f::fromInt(f[0]);
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1dac3c;
                            }
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xe3e0;
                            r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                            r[2].ud[0] = sx(word(call, r[3].uw[0]));
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = 0x708;
                                word(call, r[3].uw[0]) = r[2].uw[0];
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                r[2].ud[0] = sx(r[2].uw[0] << 4);
                                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                                r[1].ud[0] = 0x20000;
                                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                word(call, r[1].uw[0] - 0x1c24) = 0;
                                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = sx(r[3].uw[0] << 2);
                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                r[2].ud[0] = sx(r[2].uw[0] << 4);
                                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                                r[1].ud[0] = 0x20000;
                                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                word(call, r[1].uw[0] - 0x1c1c) = 0;
                                r[4].ud[0] = 0x6f;
                                r[5].ud[0] = sx(0xffffffff);
                                r[6] = {};
                                if (call.callGuest(8, 0x15a6b0, 0x1dac3c)) // SndSePlay
                                    return;
                            }
                        }
                    L1dac3c:
                        r[5].ud[0] = 1;
                    }
                }
            }
            r[2].ud[0] = sx(0xffffffff);
            if (r[18].ud[0] != r[2].ud[0])
            {
                if (r[5].ud[0] == 0)
                {
                    r[6] = {};
                    goto L1dafcc;
                L1dac60:
                    r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[4].uw[0] << 5);
                    r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[2].ud[0] = sx(r[6].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[1].ud[0] = 0x60000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] + 0x550)));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                        r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        f[1] = word(call, r[1].uw[0] - 0x40);
                        r[2].ud[0] = sx(r[6].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[1].ud[0] = 0x60000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        f[0] = word(call, r[1].uw[0] + 0x558);
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dafc8;
                        }
                        r[1].ud[0] = 0x60000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        f[0] = word(call, r[1].uw[0] + 0x564);
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[1]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dafc8;
                        }
                        r[3].ud[0] = sx(world().dunCollision);
                        r[2].ud[0] = sx(r[18].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                        r[17].ud[0] = sx(r[2].uw[0] << 5);
                        r[20].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x98));
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0x1d0);
                            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                            if (call.callGuest(8, r[25].uw[0], 0x1dad24))
                                return;
                        L1dad24:
                            r[4].ud[0] = sx(call.sp() + 0x1e0);
                            r[5].ud[0] = sx(r[20].uw[0] + 0x80);
                            if (call.callGuest(8, 0x121830, 0x1dad34)) // sceVu0CopyVector
                                return;
                        L1dad34:
                            word(call, call.sp() + 0x1d4) = 0;
                            word(call, call.sp() + 0x1e4) = 0;
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xe540;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0x1d0);
                            r[6].ud[0] = sx(call.sp() + 0x1e0);
                            if (call.callGuest(8, 0x1217b8, 0x1dad74)) // sceVu0SubVector
                                return;
                        L1dad74:
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xe540;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5] = r[4];
                            if (call.callGuest(8, 0x121648, 0x1dada8)) // sceVu0Normalize
                                return;
                        L1dada8:
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[3].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = 0x3fc00000;
                            f[2] = r[2].uw[0];
                            f[0] = word(call, r[20].uw[0] + 0x90);
                            f[1] = bozo::fmul(call.ctx, f[2], f[0]);
                            r[2].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[0] = word(call, r[1].uw[0] - 0x1aa8);
                            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            word(call, r[1].uw[0] - 0x1ab0) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            f[0] = word(call, r[20].uw[0] + 0x94);
                            f[1] = bozo::fmul(call.ctx, f[2], f[0]);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            f[0] = word(call, r[1].uw[0] - 0x1aa8);
                            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            word(call, r[1].uw[0] - 0x1aac) = f[0];
                        }
                        r[2].ud[0] = sx(world().dunCollision);
                        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x58));
                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x60));
                        if (r[2].ud[0] == 0)
                        {
                            if (r[3].ud[0] != 0)
                            {
                                r[2].ud[0] = 2;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 4;
                                    if (r[3].ud[0] != r[2].ud[0])
                                        goto L1dae9c;
                                }
                            }
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b9e)));
                            f[12] = gpWord(call, -0x7f80);
                            if (call.callGuest(8, 0x1db9b30, 0x1dae9c)) // SwordDmgCheck1
                                return;
                        }
                    L1dae9c:
                        word(call, call.sp() + 0x1f0) = 0;
                        r[2].ud[0] = 0x40200000;
                        word(call, call.sp() + 0x1f4) = r[2].uw[0];
                        word(call, call.sp() + 0x1f8) = 0;
                        r[2].ud[0] = 0x3f800000;
                        word(call, call.sp() + 0x1fc) = r[2].uw[0];
                        r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[3].ud[0] = sx(w.monDmgKind);
                        r[2].ud[0] = sx(r[3].uw[0] << 4);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                        r[3].ud[0] = sx(r[2].uw[0] << 5);
                        r[2].ud[0] = 0x1ec0000;
                        r[2].ud[0] = 0x1ebe140;
                        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[6].uw[0] << 3);
                        r[3].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 3);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[5].ud[0] = sx(r[2].uw[0] + r[30].uw[0]);
                        r[2].ud[0] = sx(r[6].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x50000;
                        r[1].ud[0] = r[1].ud[0] | 0x5250;
                        r[5].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                        r[6].ud[0] = sx(call.sp() + 0x1f0);
                        r[7].ud[0] = 2;
                        f[12] = gpWord(call, -0x7c24);
                        f[13] = gpWord(call, -0x7a7c);
                        f[14] = gpWord(call, -0x7ab4);
                        f[15] = gpWord(call, -0x7a78);
                        r[8].ud[0] = 0x20;
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        f[16] = word(call, r[1].uw[0] - 0x1b74);
                        if (call.callGuest(8, 0x1b2e90, 0x1daf4c)) // CHitMark::Set
                            return;
                    L1daf4c:
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 3);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 3);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] + r[30].uw[0]);
                        r[1].ud[0] = 0x50000;
                        r[1].ud[0] = r[1].ud[0] | 0x5250;
                        r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[2].ud[0] = sx(w.monDmgKind);
                        r[3].ud[0] = sx(r[2].uw[0] << 5);
                        r[2].ud[0] = 0x1ec0000;
                        r[2].ud[0] = 0x1ec4740;
                        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[4] = r[17];
                        if (call.callGuest(8, 0x121830, 0x1daf98)) // sceVu0CopyVector
                            return;
                    L1daf98:
                        r[2].ud[0] = 1;
                        word(call, r[17].uw[0] + 0x18) = r[2].uw[0];
                        word(call, r[17].uw[0] + 0x14) = 0;
                        r[2].ud[0] = 0x10;
                        word(call, r[17].uw[0] + 0x10) = r[2].uw[0];
                        r[4].ud[0] = 0xa2;
                        r[5].ud[0] = sx(0xffffffff);
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x1dafc0)) // SndSePlay
                            return;
                    L1dafc0:
                        r[5].ud[0] = 1;
                        r[6].ud[0] = 3;
                    }
                L1dafc8:
                    r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                L1dafcc:
                    r[2].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1dac60))
                            return;
                        goto L1dac60;
                    }
                }
            }
            r[2].ud[0] = sx(0xffffffff);
            if (r[18].ud[0] == r[2].ud[0])
                goto L1dc7b8;
            if (r[5].ud[0] != 0)
                goto L1dc7b8;
            r[4].ud[0] = sx(world().dunCollision);
            r[3].ud[0] = sx(r[18].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
            r[22].ud[0] = sx(r[3].uw[0] << 5);
            r[3].ud[0] = sx(r[4].uw[0] + r[22].uw[0]);
            word(call, call.sp() + 0xd0) = r[3].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx(r[4].uw[0] << 3);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 3);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[4].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
            r[3].ud[0] = sx(word(call, call.sp() + 0xb0));
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x5750) = r[3].uw[0];
            r[3].ud[0] = sx(world().dunCollision);
            r[3].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
            r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x60));
            r[19].ud[0] = sx(word(call, r[3].uw[0] + 0x58));
            if (r[19].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(r[19].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
            }
            r[3].ud[0] = sx(0xffffffff);
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            }
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b6c) = r[2].uw[0];
            r[2].ud[0] = sx(world().dunCollision);
            r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x6c));
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x5754) = r[4].uw[0];
            r[2].ud[0] = sx(world().dunCollision);
            r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x50));
            word(call, call.sp() + 0xe0) = r[2].uw[0];
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29cf68;
            r[5].ud[0] = sx(word(call, call.sp() + 0xe0));
            if (call.callGuest(8, 0x104698, 0x1db0e4)) // printf
                return;
        L1db0e4:
            r[3].ud[0] = 0x10;
            r[2].ud[0] = sx(word(call, call.sp() + 0xe0));
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 8;
                if (r[2].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 4;
                    if (r[2].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 2;
                        if (r[2].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 1;
                            if (r[2].ud[0] != r[3].ud[0])
                            {
                                goto L1db168;
                            }
                            r[17] = {};
                            goto L1db16c;
                        }
                        r[17].ud[0] = 1;
                        goto L1db16c;
                    }
                    r[17].ud[0] = 2;
                    goto L1db16c;
                }
                r[17].ud[0] = 3;
            }
            else
            {
                r[17].ud[0] = 4;
                goto L1db16c;
            L1db168:
                r[17].ud[0] = 5;
            }
        L1db16c:
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b68) = r[17].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b58)));
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(r[4].uw[0] << 3);
                r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[1].uw[0] + 0x5754));
                r[2].ud[0] = r[2].ud[0] & 0x80;
                if (r[2].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x1046f8, 0x1db200)) // rand
                        return;
                L1db200:
                    f[0] = r[2].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    r[2].ud[0] = 0x42c80000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1db234)) // fptosi
                        return;
                L1db234:
                    r[1].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b58)));
                        r[4].ud[0] = sx(world().dunStatus);
                        if (call.callGuest(8, 0x1bdd40, 0x1db274)) // CDngStatusData::CheckItemGet
                            return;
                    L1db274:
                        if (r[2].ud[0] == 0)
                        {
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = 0x3510;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0x200);
                            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                            if (call.callGuest(8, r[25].uw[0], 0x1db2ac))
                                return;
                        L1db2ac:
                            f[1] = word(call, call.sp() + 0x204);
                            r[2].ud[0] = 0x41400000;
                            f[0] = r[2].uw[0];
                            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                            word(call, call.sp() + 0x204) = f[0];
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b58)));
                            r[2].ud[0] = 0x1eb0000;
                            r[4].ud[0] = 0x1ea8300;
                            r[5].ud[0] = sx(call.sp() + 0x200);
                            if (call.callGuest(8, 0x1d7520, 0x1db300)) // CStealItem::Set
                                return;
                        L1db300:
                            r[4].ud[0] = sx(0xffffffff);
                            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 4);
                            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            half(call, r[1].uw[0] - 0x1b58) = static_cast<uint16_t>(r[4].uw[0]);
                        }
                    }
                }
            }
            r[2].ud[0] = sx(world().dunCollision);
            r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x58));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 4;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L1db390;
                }
            }
            r[2].ud[0] = 0x3f800000;
            f[12] = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b9e)));
            if (call.callGuest(8, 0x1db9b30, 0x1db390)) // SwordDmgCheck1
                return;
        L1db390:
            r[16].ud[0] = 1;
            r[4] = {};
            r[5].ud[0] = sx(world().dunNumber);
            if (r[5].ud[0] == 0)
            {
                r[2].ud[0] = sx(world().dunStatus);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[2].uw[0])));
                r[2].ud[0] = 0xe;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[4] = r[16];
                }
            }
            r[2].ud[0] = 5;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(world().dunStatus);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[2].uw[0])));
                r[2].ud[0] = 0x18;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = 1;
                }
            }
            if (r[4].ud[0] == 0)
            {
                r[2].ud[0] = 5;
                if (r[19].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(world().dunCollision);
                    r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                    r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x60));
                    r[2].ud[0] = 6;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[16] = {};
                    }
                }
                r[2].ud[0] = 1;
                if (r[19].ud[0] == r[2].ud[0])
                {
                    r[16] = {};
                }
            }
            r[2].ud[0] = sx(world().dunCollision);
            r[20].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x98));
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = 0x3510;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[5].ud[0] = sx(call.sp() + 0x210);
                r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x1db468))
                    return;
            L1db468:
                r[4].ud[0] = sx(call.sp() + 0x220);
                r[5].ud[0] = sx(r[20].uw[0] + 0x80);
                if (call.callGuest(8, 0x121830, 0x1db478)) // sceVu0CopyVector
                    return;
            L1db478:
                word(call, call.sp() + 0x214) = 0;
                word(call, call.sp() + 0x224) = 0;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xe540;
                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[5].ud[0] = sx(call.sp() + 0x210);
                r[6].ud[0] = sx(call.sp() + 0x220);
                if (call.callGuest(8, 0x1217b8, 0x1db4b8)) // sceVu0SubVector
                    return;
            L1db4b8:
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xe540;
                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[5] = r[4];
                if (call.callGuest(8, 0x121648, 0x1db4ec)) // sceVu0Normalize
                    return;
            L1db4ec:
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                f[1] = word(call, r[20].uw[0] + 0x90);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                f[0] = word(call, r[1].uw[0] - 0x1aa8);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ab0) = f[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                f[1] = word(call, r[20].uw[0] + 0x94);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                f[0] = word(call, r[1].uw[0] - 0x1aa8);
                f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1aac) = f[0];
            }
            word(call, call.sp() + 0x230) = 0;
            f[0] = gpWord(call, -0x7f0c);
            word(call, call.sp() + 0x234) = f[0];
            word(call, call.sp() + 0x238) = 0;
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x23c) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[5].ud[0] = sx(w.monDmgKind);
            r[4].ud[0] = sx(r[5].uw[0] << 4);
            r[5].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
            r[4].ud[0] = sx(r[5].uw[0] << 2);
            r[4].ud[0] = sx(r[4].uw[0] - r[5].uw[0]);
            r[5].ud[0] = sx(r[4].uw[0] << 5);
            r[4].ud[0] = 0x1ec0000;
            r[4].ud[0] = 0x1ebe140;
            r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
            r[5].ud[0] = sx(r[3].uw[0] << 3);
            r[6].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
            r[5].ud[0] = sx(r[6].uw[0] << 3);
            r[5].ud[0] = sx(r[6].uw[0] + r[5].uw[0]);
            r[5].ud[0] = sx(r[5].uw[0] << 4);
            r[5].ud[0] = sx(r[21].uw[0] + r[5].uw[0]);
            r[6].ud[0] = sx(r[5].uw[0] + r[30].uw[0]);
            r[5].ud[0] = 0x3f000000;
            f[12] = r[5].uw[0];
            f[15] = r[2].uw[0];
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = r[1].ud[0] | 0x5250;
            r[5].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
            r[6].ud[0] = sx(call.sp() + 0x230);
            r[7] = {};
            f[13] = gpWord(call, -0x7bec);
            f[14] = gpWord(call, -0x7ab4);
            r[8].ud[0] = 0x20;
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[16] = word(call, r[1].uw[0] - 0x1b74);
            if (call.callGuest(8, 0x1b2e90, 0x1db618)) // CHitMark::Set
                return;
        L1db618:
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + r[30].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = r[1].ud[0] | 0x5250;
            r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(w.monDmgKind);
            r[3].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = 0x1ec0000;
            r[2].ud[0] = 0x1ec4740;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            word(call, call.sp() + 0xc0) = r[2].uw[0];
            r[4].ud[0] = sx(word(call, call.sp() + 0xc0));
            if (call.callGuest(8, 0x121830, 0x1db668)) // sceVu0CopyVector
                return;
        L1db668:
            r[3].ud[0] = 1;
            r[2].ud[0] = sx(word(call, call.sp() + 0xc0));
            word(call, r[2].uw[0] + 0x18) = r[3].uw[0];
            word(call, r[2].uw[0] + 0x14) = 0;
            r[3].ud[0] = 0x10;
            word(call, r[2].uw[0] + 0x10) = r[3].uw[0];
            r[3].ud[0] = sx(w.monDmgKind);
            r[2].ud[0] = 0xf;
            if (r[3].ud[0] == r[2].ud[0])
            {
                w.monDmgKind = 0;
            }
            else
            {
                r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                w.monDmgKind = r[2].uw[0];
            }
            r[1].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = sx(world().dunStatus);
                r[2].ud[0] = sx(r[19].uw[0] + r[4].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
                r[2].ud[0] = sx(r[3].uw[0] << 5);
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = 0xaa8;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + 0x450c);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4522)));
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x17)));
                f[0] = r[2].uw[0];
                f[12] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.monDmgStaticSet));
                if (r[2].ud[0] == 0)
                {
                    w.monDmgStatic = 0;
                    r[2].ud[0] = 1;
                    w.monDmgStaticSet = static_cast<uint8_t>(r[2].uw[0]);
                }
                r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(r[2].uw[0] << 3);
                r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 3);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[21].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] + r[30].uw[0]);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = r[1].ud[0] | 0x5250;
                r[5].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[4].ud[0] = sx(w.monDmgStatic);
                r[3].ud[0] = sx(r[4].uw[0] << 5);
                r[3].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] << 6);
                r[3].ud[0] = 0x1e60000;
                r[3].ud[0] = 0x1e59480;
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[6] = r[5];
                r[7] = r[17];
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                f[13] = word(call, r[1].uw[0] - 0x1bec);
                if (call.callGuest(8, 0x1b7840, 0x1db788)) // CWeaponElement::Set
                    return;
            L1db788:
                r[3].ud[0] = sx(w.monDmgStatic);
                r[2].ud[0] = sd(r[3].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    w.monDmgStatic = 0;
                    goto L1db7ac;
                }
                r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                w.monDmgStatic = r[2].uw[0];
            }
        L1db7ac:
            if (call.callGuest(8, 0x1046f8, 0x1db7b4)) // rand
                return;
        L1db7b4:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x42c80000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[20] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] + 0x5754));
            r[2].ud[0] = r[2].ud[0] & 0x20;
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1046f8, 0x1db81c)) // rand
                    return;
            L1db81c:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x42c80000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x41200000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1db8e8;
                }
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b52)));
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1db8e8;
                }
                r[2].ud[0] = 0xb4;
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1c24) = r[2].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1c1c) = 0;
                goto L1db8f8;
            L1db8e8:
                r[2].ud[0] = sx(0xffffffff);
                if (r[19].ud[0] == r[2].ud[0])
                {
                    r[23].ud[0] = 1;
                }
            }
        L1db8f8:
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] + 0x5754));
            r[2].ud[0] = r[2].ud[0] & 0x40;
            if (r[2].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1046f8, 0x1db934)) // rand
                    return;
            L1db934:
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x42c80000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x40800000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dba94;
                }
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b52)));
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dba94;
                }
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xe3d8;
                r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[3].uw[0]));
                if (sd(r[2].ud[0]) <= 0)
                {
                    r[2].ud[0] = 0x12c;
                    word(call, r[3].uw[0]) = r[2].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1c24) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1c1c) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1c20) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1bb0) = 0;
                    goto L1dbaa4;
                }
                word(call, r[3].uw[0]) = 0;
                goto L1dbaa4;
            L1dba94:
                r[2].ud[0] = sx(0xffffffff);
                if (r[19].ud[0] == r[2].ud[0])
                {
                    r[23].ud[0] = 1;
                }
            }
        L1dbaa4:
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[6].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b52)));
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = 0x42c80000;
                f[20] = r[2].uw[0];
            }
            else
            {
                f[20] = 0;
            }
            r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x50));
            r[2].ud[0] = r[2].ud[0] & 0x200;
            if (r[2].ud[0] != 0)
            {
                f[0] = r[3].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbb84;
                }
                r[3].ud[0] = sx(r[6].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c28));
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c20));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0xb4;
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] - 0x1c24) = r[2].uw[0];
                        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        word(call, r[1].uw[0] - 0x1c1c) = 0;
                        goto L1dbb94;
                    L1dbb84:
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[19].ud[0] == r[2].ud[0])
                        {
                            r[23].ud[0] = 1;
                        }
                    }
                }
            }
        L1dbb94:
            r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x50));
            r[2].ud[0] = r[2].ud[0] & 0x100;
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b52)));
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbcc0;
                }
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xe3d8;
                r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[3].uw[0]));
                if (sd(r[2].ud[0]) <= 0)
                {
                    r[2].ud[0] = 0x12c;
                    word(call, r[3].uw[0]) = r[2].uw[0];
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1c24) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1c1c) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1c20) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] - 0x1bb0) = 0;
                    goto L1dbcd0;
                }
                word(call, r[3].uw[0]) = 0;
                goto L1dbcd0;
            L1dbcc0:
                r[2].ud[0] = sx(0xffffffff);
                if (r[19].ud[0] == r[2].ud[0])
                {
                    r[23].ud[0] = 1;
                }
            }
        L1dbcd0:
            r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x50));
            r[2].ud[0] = r[2].ud[0] & 0x800;
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b52)));
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbd7c;
                }
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c28));
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c24));
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c20));
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0xb4;
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                            word(call, r[1].uw[0] - 0x1c1c) = r[2].uw[0];
                            goto L1dbd8c;
                        L1dbd7c:
                            r[2].ud[0] = sx(0xffffffff);
                            if (r[19].ud[0] == r[2].ud[0])
                            {
                                r[23].ud[0] = 1;
                            }
                        }
                    }
                }
            }
        L1dbd8c:
            f[0] = word(call, r[20].uw[0] + 0x34);
            f[20] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 1;
            if (r[19].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[19].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 5;
                    if (r[19].ud[0] != r[2].ud[0])
                        goto L1dbe9c;
                }
            }
            r[4].ud[0] = sx(call.sp() + 0x240);
            r[2].ud[0] = 0x1ea0000;
            r[5].ud[0] = 0x1ea1d30;
            if (call.callGuest(8, 0x121830, 0x1dbdcc)) // sceVu0CopyVector
                return;
        L1dbdcc:
            r[4].ud[0] = sx(call.sp() + 0x240);
            r[5] = r[20];
            if (call.callGuest(8, 0x123590, 0x1dbddc)) // DistVector
                return;
        L1dbddc:
            f[21] = f[0];
            r[2].ud[0] = 0x41a00000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[21], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbe24;
            }
            r[2].ud[0] = 0x3fc00000;
            f[0] = r[2].uw[0];
            f[20] = bozo::fmul(call.ctx, f[20], f[0]);
            r[2].ud[0] = 0x3ff80000;
            r[5].ud[0] = r[2].ud[0] << 32;
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29cf78;
            if (call.callGuest(8, 0x104698, 0x1dbe24)) // printf
                return;
        L1dbe24:
            r[2].ud[0] = 0x42480000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[21], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbe9c;
            }
            f[21] = bozo::fsub(call.ctx, f[21], f[0]);
            r[2].ud[0] = 0x42c80000;
            f[1] = r[2].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[21]);
            f[21] = bozo::fdiv(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[21], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbe78;
            }
            f[21] = f[0];
        L1dbe78:
            f[20] = bozo::fmul(call.ctx, f[20], f[21]);
            f[12] = f[21];
            if (call.callGuest(8, 0x111240, 0x1dbe88)) // fptodp
                return;
        L1dbe88:
            r[3].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29cf78;
            r[5] = r[2];
            if (call.callGuest(8, 0x104698, 0x1dbe9c)) // printf
                return;
        L1dbe9c:
            r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            word(call, call.sp() + 0xf0) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1ba0)));
            f[0] = r[3].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 3;
            if (r[19].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = 0x40000000;
                f[0] = r[3].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
            }
            f[20] = bozo::fsub(call.ctx, f[20], f[1]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbf18;
            }
            r[3].ud[0] = 0x3f800000;
            f[20] = r[3].uw[0];
        L1dbf18:
            r[3].ud[0] = sx(word(call, call.sp() + 0xe0));
            if (r[3].ud[0] != 0)
            {
                f[2] = f[20];
                f[0] = 0;
                r[3].ud[0] = sx(0xffffffff);
                if (r[19].ud[0] != r[3].ud[0])
                {
                    r[7].ud[0] = sx(world().dunStatus);
                    r[3].ud[0] = sx(r[19].uw[0] + r[7].uw[0]);
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x4340)));
                    r[3].ud[0] = sx(r[6].uw[0] << 5);
                    r[3].ud[0] = sx(r[3].uw[0] - r[6].uw[0]);
                    r[6].ud[0] = sx(r[3].uw[0] << 3);
                    r[3].ud[0] = 0xaa8;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[3].uw[0]);
                    r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                    r[6].ud[0] = sx(r[3].uw[0] + 0x450c);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x4516)));
                    f[0] = r[3].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[0] = gpWord(call, -0x7a7c);
                    call.ctx->facc = bozo::fmul(call.ctx, f[0], f[1]);
                    r[3].ud[0] = sx(r[17].uw[0] + r[6].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x17)));
                    f[0] = r[3].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[0] = gpWord(call, -0x7a6c);
                    f[0] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[1]);
                    f[0] = bozo::fmul(call.ctx, f[20], f[0]);
                }
                f[20] = bozo::fadd(call.ctx, f[20], f[0]);
                r[6].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[3].ud[0] = sx(r[17].uw[0] << 1);
                r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1c06)));
                f[0] = r[3].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpWord(call, -0x7bec);
                f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                f[20] = bozo::fmul(call.ctx, f[20], f[0]);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbffc;
                }
                {
                    const bool c = bozo::ps2f::le(f[2], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbffc;
                }
                r[23].ud[0] = 1;
            }
        L1dbffc:
            r[6].ud[0] = sx(word(call, r[20].uw[0] + 0x64));
            if (r[6].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1c08)));
                r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
                f[0] = r[3].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpWord(call, -0x7c78);
                f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                f[0] = bozo::fmul(call.ctx, f[20], f[0]);
                f[20] = bozo::fadd(call.ctx, f[20], f[0]);
            }
            r[3].ud[0] = sx(0xffffffff);
            if (r[19].ud[0] != r[3].ud[0])
            {
                f[2] = f[20];
                r[3].ud[0] = sx(word(call, call.sp() + 0xf0));
                r[6].ud[0] = sx(r[3].uw[0] << 3);
                r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[6].uw[0] << 3);
                r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[7].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                r[3].ud[0] = sx(word(call, call.sp() + 0xb0));
                r[6].ud[0] = sx(r[3].uw[0] << 1);
                r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 3);
                r[6].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
                r[3].ud[0] = sx(r[19].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[6].ud[0] = sx(word(call, r[1].uw[0] + 0x55d0));
                r[3].ud[0] = 0x42c80000;
                f[0] = r[3].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[20], f[0]);
                f[0] = r[6].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[20] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dc0cc;
                }
                f[20] = f[0];
            L1dc0cc:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dc0f8;
                }
                {
                    const bool c = bozo::ps2f::le(f[2], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dc0f8;
                }
                r[23].ud[0] = 1;
            }
        L1dc0f8:
            r[3].ud[0] = sx(world().dunCollision);
            r[3].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
            r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x68));
            r[3].ud[0] = sx(0xffffffff);
            if (r[6].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1c08)));
                if (r[3].ud[0] != r[6].ud[0])
                {
                    f[20] = 0;
                    r[23].ud[0] = 1;
                }
            }
            r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c20));
            if (sd(r[3].ud[0]) > 0)
            {
                r[3].ud[0] = 0x40000000;
                f[0] = r[3].uw[0];
                f[20] = bozo::fdiv(call.ctx, f[20], f[0]);
            }
            r[3].ud[0] = sx(0xffffffff);
            if (r[19].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b54)));
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpWord(call, -0x7bec);
                f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                f[20] = bozo::fmul(call.ctx, f[20], f[0]);
            }
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dc1a8;
            }
            f[20] = f[0];
        L1dc1a8:
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x1dc1b4)) // fptosi
                return;
        L1dc1b4:
            r[20] = r[2];
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fsub(call.ctx, f[20], f[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dc1e4;
            }
            r[20].ud[0] = sx(r[20].uw[0] + 0x1);
        L1dc1e4:
            r[2].ud[0] = sx(word(call, call.sp() + 0xf0));
            r[3].ud[0] = sx(r[2].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] + 0x5754));
            r[2].ud[0] = r[2].ud[0] & 0x400;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x42c80000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dc294;
                }
                r[2].ud[0] = sx(world().dunStatus);
                word(call, call.sp() + 0x100) = r[2].uw[0];
                r[3].ud[0] = sx(r[19].uw[0] << 1);
                r[2].ud[0] = sx(word(call, call.sp() + 0x100));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x12)));
                if (sd(r[2].ud[0]) > 0)
                {
                    f[0] = gpWord(call, -0x7bec);
                    f[20] = bozo::fmul(call.ctx, f[0], f[20]);
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x1dc268)) // fptosi
                        return;
                L1dc268:
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x1dc274)) // fptosi
                        return;
                L1dc274:
                    r[6].ud[0] = r[2].ud[0] << 48;
                    r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 48);
                    r[2].ud[0] = 0x437f0000;
                    f[12] = r[2].uw[0];
                    r[4].ud[0] = sx(word(call, call.sp() + 0x100));
                    r[5] = r[19];
                    if (call.callGuest(8, 0x1be710, 0x1dc294)) // CUserStatus::AddNowLife
                        return;
                }
            }
        L1dc294:
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[4].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] + 0x5754));
            r[2].ud[0] = r[2].ud[0] & 0x1000;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1bf0)));
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    if (call.callGuest(8, 0x1046f8, 0x1dc300)) // rand
                        return;
                L1dc300:
                    f[0] = r[2].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    r[2].ud[0] = 0x42c80000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                    r[2].ud[0] = 0x3f800000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dc374;
                    }
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[20].ud[0] = sx(word(call, r[1].uw[0] - 0x1c0c));
                }
            }
        L1dc374:
            if (sd(r[20].ud[0]) > 0)
            {
                if (r[19].ud[0] != 0)
                {
                    r[2].ud[0] = 2;
                    if (r[19].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 4;
                        if (r[19].ud[0] != r[2].ud[0])
                            goto L1dc3c4;
                    }
                }
                if (sd(r[17].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(r[17].uw[0] + 0x65);
                        r[5].ud[0] = sx(0xffffffff);
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x1dc3c4)) // SndSePlay
                            return;
                    }
                }
            }
        L1dc3c4:
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).wordA8 = r[19].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c0c));
            if (!bozo_native_instruction(call.ram, call.ctx, call.rt, 0x1dc3f4)) // the port's monster HP site (cheats)
                r[2].ud[0] = sx(r[2].uw[0] - r[20].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1c0c) = r[2].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c0c));
            if (sd(r[2].ud[0]) <= 0)
            {
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1c2c) = r[19].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1c0c) = 0;
                r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, liveCount, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                DC_FIELD(CMonstorUnit, liveCount, call.ram, r[21].uw[0]) = r[2].uw[0];
                r[16].ud[0] = 2;
                r[4].ud[0] = sx(world().dunStatus);
                if (call.callGuest(8, 0x1bf700, 0x1dc484)) // CDngStatusData::AddKills
                    return;
            L1dc484:
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[4].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b3a)));
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    half(call, r[1].uw[0] - 0x1b38) = static_cast<uint16_t>(r[2].uw[0]);
                }
            }
            if (r[23].ud[0] == 0)
            {
                r[4].ud[0] = 0x437f0000;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1b00) = r[4].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1afc) = 0;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1af8) = 0;
                r[4].ud[0] = 1;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1acc) = r[4].uw[0];
                f[0] = gpWord(call, -0x7a68);
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ac8) = f[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ac4) = 0;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[30].uw[0]);
                r[4].ud[0] = sx(w.dunHitValues);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = r[1].ud[0] | 0x5250;
                r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[6] = r[20];
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1b6300, 0x1dc610)) // HitValueEntry
                    return;
            L1dc610:
                r[4].ud[0] = 0xa0;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dc624)) // SndSePlay
                    return;
            L1dc624:
            }
            else
            {
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[30].uw[0]);
                r[4].ud[0] = sx(w.dunHitValues);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = r[1].ud[0] | 0x5250;
                r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[6] = {};
                r[7].ud[0] = sx(0xffffffff);
                r[8] = {};
                if (call.callGuest(8, 0x1b6300, 0x1dc670)) // HitValueEntry
                    return;
            L1dc670:
                r[2].ud[0] = 0x437f0000;
                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1b00) = r[2].uw[0];
                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1afc) = r[2].uw[0];
                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1af8) = r[2].uw[0];
                r[4].ud[0] = 1;
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1acc) = r[4].uw[0];
                f[0] = gpWord(call, -0x7a68);
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ac8) = f[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[21].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1ac4) = 0;
                r[4].ud[0] = 0x9f;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dc780)) // SndSePlay
                    return;
            }
        L1dc780:
            r[4].ud[0] = sx(world().dunCollision);
            r[2].ud[0] = sx(r[22].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x48));
            r[2].ud[0] = 3;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = sx(r[18].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                word(call, r[2].uw[0] + 0x3c00) = 0;
            }
            r[2].ud[0] = 2;
            if (r[16].ud[0] == r[2].ud[0])
            {
                goto L1dc7d8;
            L1dc7b8:
                r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                word(call, call.sp() + 0xb0) = r[2].uw[0];
            L1dc7c4:
                r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
                r[2].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1da96c))
                        return;
                    goto L1da96c;
                }
            }
            r[2] = r[16];
        }
    L1dc7d8:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x270, saves);
    }
    DC_RESUMES(0x1d9f10, 0x1da0a0, 0x1da14c, 0x1da17c, 0x1da1b8, 0x1da1cc, 0x1da1f4, 0x1da258, 0x1da2b4, 0x1da2c8,
               0x1da2dc, 0x1da2f0, 0x1da318, 0x1d9f8c, 0x1da830, 0x1da898, 0x1da8c8, 0x1da8fc, 0x1da918, 0x1daaa8,
               0x1daa5c, 0x1dab38, 0x1dac3c, 0x1dad24, 0x1dad34, 0x1dad74, 0x1dada8, 0x1dae9c, 0x1daf4c, 0x1daf98,
               0x1dafc0, 0x1dac60, 0x1db0e4, 0x1db200, 0x1db234, 0x1db274, 0x1db2ac, 0x1db300, 0x1db390, 0x1db468,
               0x1db478, 0x1db4b8, 0x1db4ec, 0x1db618, 0x1db668, 0x1db788, 0x1db7b4, 0x1db81c, 0x1db934, 0x1dbdcc,
               0x1dbddc, 0x1dbe24, 0x1dbe88, 0x1dbe9c, 0x1dc1b4, 0x1dc268, 0x1dc274, 0x1dc294, 0x1dc300, 0x1dc3c4,
               0x1dc484, 0x1dc610, 0x1dc624, 0x1dc670, 0x1dc780, 0x1da96c);

    // int CRandomItem::CheckPosition(): whether a random item's place is free.
    DC_ROUTINE(0x1d6fa0, "CheckPosition__11CRandomItemFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d6fe8: goto L1d6fe8;
        case 0x1d7044: goto L1d7044;
        case 0x1d70e8: goto L1d70e8;
        case 0x1d714c: goto L1d714c;
        case 0x1d7190: goto L1d7190;
        case 0x1d6ff4: goto L1d6ff4;
        default: break;
        }
        call.open(0xd0, saves);
        r[21] = r[4];
        r[16] = {};
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1d6fe8)) // sceVu0CopyVector
            return;
    L1d6fe8:
        r[17] = {};
        goto L1d71ac;
    L1d6ff4:
        r[18].ud[0] = sx(r[17].uw[0] << 2);
        r[4].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + 0x290);
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x290));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[30].ud[0] = sx(r[4].uw[0] + 0x390);
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x390));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[22].ud[0] = sx(r[17].uw[0] << 4);
                r[2].ud[0] = sx(r[21].uw[0] + r[22].uw[0]);
                r[20].ud[0] = sx(r[2].uw[0] + 0x10);
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0xc0);
                if (call.callGuest(8, 0x123590, 0x1d7044)) // DistVector
                    return;
            L1d7044:
                r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + 0x210);
                word(call, r[2].uw[0] + 0x210) = f[0];
                r[19].ud[0] = sx(r[2].uw[0] + 0x514);
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x514));
                if (sd(r[2].ud[0]) > 0)
                {
                    f[1] = word(call, r[3].uw[0]);
                    r[2].ud[0] = 0x41080000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1d7084;
                    }
                    word(call, r[19].uw[0]) = 0;
                }
            L1d7084:
                r[2].ud[0] = sx(word(call, r[19].uw[0]));
                if (r[2].ud[0] == 0)
                {
                    f[1] = word(call, r[3].uw[0]);
                    r[2].ud[0] = 0x40a00000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1d71a8;
                    }
                    r[4].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                    r[23].ud[0] = sx(r[4].uw[0] + 0x310);
                    r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x310));
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[2].ud[0] == r[3].ud[0])
                    {
                        r[2].ud[0] = sx(r[4].uw[0] + 0x594);
                        word(call, call.sp() + 0xa0) = r[2].uw[0];
                        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0x594));
                        if (r[5].ud[0] != r[3].ud[0])
                        {
                            r[4].ud[0] = sx(world().dunStatus);
                            if (call.callGuest(8, 0x1bdd40, 0x1d70e8)) // CDngStatusData::CheckItemGet
                                return;
                        L1d70e8:
                            if (r[2].ud[0] == 0)
                            {
                                r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
                                r[3].ud[0] = sx(word(call, r[2].uw[0]));
                                r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                                word(call, r[2].uw[0] + 0x494) = r[3].uw[0];
                                r[3].ud[0] = sx(0xffffffff);
                                r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
                                word(call, r[2].uw[0]) = r[3].uw[0];
                                goto L1d71a8;
                            }
                            word(call, r[19].uw[0]) = r[2].uw[0];
                            goto L1d71a8;
                        }
                    }
                    r[2].ud[0] = 2;
                    word(call, r[30].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x594));
                    r[5].ud[0] = sx(0xffffffff);
                    if (r[2].ud[0] == r[5].ud[0])
                    {
                        r[4].ud[0] = 0xdf;
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x1d714c)) // SndSePlay
                            return;
                    }
                L1d714c:
                    r[2].ud[0] = sx(word(call, r[23].uw[0]));
                    r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                    r[3].ud[0] = sx(r[22].uw[0] + r[21].uw[0]);
                    r[18].ud[0] = sx(r[3].uw[0] + 0x14);
                    f[1] = word(call, r[3].uw[0] + 0x14);
                    r[2].ud[0] = 0x40a00000;
                    f[0] = r[2].uw[0];
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, r[3].uw[0] + 0x14) = f[0];
                    r[4].ud[0] = sx(w.dunHitValues);
                    r[5] = r[20];
                    r[6] = r[16];
                    r[7].ud[0] = 1;
                    r[8] = {};
                    if (call.callGuest(8, 0x1b6300, 0x1d7190)) // HitValueEntry
                        return;
                L1d7190:
                    f[1] = word(call, r[18].uw[0]);
                    r[2].ud[0] = 0x40a00000;
                    f[0] = r[2].uw[0];
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    word(call, r[18].uw[0]) = f[0];
                }
            }
        }
    L1d71a8:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1d71ac:
        r[2].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d6ff4))
                return;
            goto L1d6ff4;
        }
        r[2] = r[16];
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1d6fa0, 0x1d6fe8, 0x1d7044, 0x1d70e8, 0x1d714c, 0x1d7190, 0x1d6ff4);

    // void CMonstorUnit::CheckViewLevel(): the monsters' view levels by their distance.
    DC_ROUTINE(0x1d99a0, "CheckViewLevel__12CMonstorUnitFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d99d4: goto L1d99d4;
        case 0x1d99e4: goto L1d99e4;
        case 0x1d9a98: goto L1d9a98;
        case 0x1d9ab4: goto L1d9ab4;
        case 0x1d9a10: goto L1d9a10;
        case 0x1d9bf0: goto L1d9bf0;
        case 0x1d9bd8: goto L1d9bd8;
        case 0x1d9ca0: goto L1d9ca0;
        default: break;
        }
        call.open(0x100, saves);
        r[20] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1d99d4)) // sceVu0CopyVector
            return;
    L1d99d4:
        r[16] = {};
        r[5] = {};
        goto L1d99f8;
    L1d99e4:
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        word(call, r[3].uw[0] + 0xc0) = r[4].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1d99f8:
        r[3].ud[0] = sd(r[5].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d99e4))
                return;
            goto L1d99e4;
        }
        r[17] = {};
        goto L1d9b84;
    L1d9a10:
        r[5].ud[0] = sx(0xffffffff);
        r[4].ud[0] = sx(r[17].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + call.sp());
        word(call, r[3].uw[0] + 0x80) = r[5].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[18].ud[0] = sx(r[3].uw[0] << 4);
        r[4].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b48) = 0;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe3d0;
        r[19].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[19].uw[0]));
        if (r[3].ud[0] != r[5].ud[0])
        {
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b5c)));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 0x3510;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[5].ud[0] = sx(call.sp() + 0x70);
                r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x1d9a98))
                    return;
            L1d9a98:
                r[2].ud[0] = 0x3f800000;
                word(call, call.sp() + 0x7c) = r[2].uw[0];
                word(call, call.sp() + 0x6c) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[5].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x123590, 0x1d9ab4)) // DistVector
                    return;
            L1d9ab4:
                r[5].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1c18) = f[0];
                r[4].ud[0] = sx(word(call, r[19].uw[0]));
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                    f[1] = word(call, r[1].uw[0] - 0x1b8c);
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1d9af8;
                    }
                    r[3].ud[0] = 2;
                    word(call, r[19].uw[0]) = r[3].uw[0];
                }
            L1d9af8:
                r[4].ud[0] = sx(word(call, r[19].uw[0]));
                r[3].ud[0] = 2;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    f[2] = word(call, r[1].uw[0] - 0x1b8c);
                    r[3].ud[0] = 0x41200000;
                    f[1] = r[3].uw[0];
                    f[1] = bozo::fadd(call.ctx, f[1], f[2]);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1d9b40;
                    }
                    r[3].ud[0] = 1;
                    word(call, r[19].uw[0]) = r[3].uw[0];
                }
            L1d9b40:
                r[3].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c0c));
                if (sd(r[3].ud[0]) <= 0)
                {
                    r[3].ud[0] = 2;
                    word(call, r[19].uw[0]) = r[3].uw[0];
                }
                r[4].ud[0] = sx(word(call, r[19].uw[0]));
                r[3].ud[0] = 2;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[3].ud[0] = sx(r[16].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + call.sp());
                    word(call, r[3].uw[0] + 0xc0) = r[17].uw[0];
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                }
            }
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1d9b84:
        r[3].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d9a10))
                return;
            goto L1d9a10;
        }
        r[3] = {};
        r[1].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4].ud[0] = sx(world().dunStatus);
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[4].uw[0])));
            r[4].ud[0] = sx(w.dunNumber);
            r[5].ud[0] = sx(r[4].uw[0] << 2);
            r[4].ud[0] = 0x280000;
            r[4].ud[0] = 0x27eb50;
            r[4].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
            r[5].ud[0] = sx(word(call, r[4].uw[0]));
            r[4].ud[0] = sx(r[6].uw[0] + 0x1);
            if (r[4].ud[0] != r[5].ud[0])
            {
                r[7] = {};
                goto L1d9c88;
            L1d9bd8:
                r[8].ud[0] = sx(0xffffffff);
                r[4].ud[0] = 0x45480000;
                f[0] = r[4].uw[0];
                r[6] = {};
                goto L1d9c48;
            L1d9bf0:
                r[4].ud[0] = sx(r[6].uw[0] << 2);
                r[4].ud[0] = sx(r[4].uw[0] + call.sp());
                r[5].ud[0] = sx(word(call, r[4].uw[0] + 0xc0));
                r[4].ud[0] = sx(0xffffffff);
                if (r[5].ud[0] != r[4].ud[0])
                {
                    r[4].ud[0] = sx(r[5].uw[0] << 2);
                    r[5].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
                    r[4].ud[0] = sx(r[5].uw[0] << 2);
                    r[4].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
                    r[4].ud[0] = sx(r[4].uw[0] << 4);
                    r[4].ud[0] = sx(r[4].uw[0] + r[20].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    f[1] = word(call, r[1].uw[0] - 0x1c18);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1d9c44;
                    }
                    f[0] = f[1];
                    r[8] = r[6];
                }
            L1d9c44:
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L1d9c48:
                r[4].ud[0] = sd(r[6].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[4].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1d9bf0))
                        return;
                    goto L1d9bf0;
                }
                r[6].ud[0] = sx(0xffffffff);
                if (r[8].ud[0] != r[6].ud[0])
                {
                    r[4].ud[0] = sx(r[8].uw[0] << 2);
                    r[4].ud[0] = sx(r[4].uw[0] + call.sp());
                    r[8].ud[0] = sx(r[4].uw[0] + 0xc0);
                    r[5].ud[0] = sx(word(call, r[8].uw[0]));
                    r[4].ud[0] = sx(r[3].uw[0] << 2);
                    r[4].ud[0] = sx(r[4].uw[0] + call.sp());
                    word(call, r[4].uw[0] + 0x80) = r[5].uw[0];
                    word(call, r[8].uw[0]) = r[6].uw[0];
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                }
                r[7].ud[0] = sx(r[7].uw[0] + 0x1);
            L1d9c88:
                r[4].ud[0] = sd(r[7].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[4].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1d9bd8))
                        return;
                    goto L1d9bd8;
                }
                r[6].ud[0] = 4;
                goto L1d9d2c;
            L1d9ca0:
                r[3].ud[0] = sx(r[6].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + call.sp());
                r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x80));
                r[3].ud[0] = sx(0xffffffff);
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                    r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[3].ud[0] = sx(r[4].uw[0] << 2);
                    r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] << 4);
                    r[5].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xe3d0;
                    r[7].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                    r[3].ud[0] = sx(word(call, r[7].uw[0]));
                    r[4].ud[0] = 2;
                    if (r[3].ud[0] == r[4].ud[0])
                    {
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c0c));
                        if (sd(r[3].ud[0]) > 0)
                        {
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1bf0)));
                            if (r[3].ud[0] != r[4].ud[0])
                            {
                                r[3].ud[0] = 1;
                                word(call, r[7].uw[0]) = r[3].uw[0];
                                r[1].ud[0] = 0x20000;
                                r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                                word(call, r[1].uw[0] - 0x1b48) = r[3].uw[0];
                            }
                        }
                    }
                }
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            L1d9d2c:
                r[3].ud[0] = sd(r[6].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1d9ca0))
                        return;
                    goto L1d9ca0;
                }
            }
        }
        call.close(0x100, saves);
    }
    DC_RESUMES(0x1d99a0, 0x1d99d4, 0x1d99e4, 0x1d9a98, 0x1d9ab4, 0x1d9a10, 0x1d9bf0, 0x1d9bd8, 0x1d9ca0);

    // void CMainItemModel::Step(): the floor's item models stepped (16).
    DC_ROUTINE(0x1d4e20, "Step__14CMainItemModelFv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d4ed8: goto L1d4ed8;
        case 0x1d4ef0: goto L1d4ef0;
        case 0x1d4f04: goto L1d4f04;
        case 0x1d5018: goto L1d5018;
        case 0x1d5028: goto L1d5028;
        case 0x1d5068: goto L1d5068;
        case 0x1d5078: goto L1d5078;
        case 0x1d50b8: goto L1d50b8;
        case 0x1d50c8: goto L1d50c8;
        case 0x1d5108: goto L1d5108;
        case 0x1d5118: goto L1d5118;
        case 0x1d514c: goto L1d514c;
        case 0x1d515c: goto L1d515c;
        case 0x1d5178: goto L1d5178;
        case 0x1d518c: goto L1d518c;
        case 0x1d51b8: goto L1d51b8;
        case 0x1d51e4: goto L1d51e4;
        case 0x1d51f8: goto L1d51f8;
        case 0x1d520c: goto L1d520c;
        case 0x1d5220: goto L1d5220;
        case 0x1d5230: goto L1d5230;
        case 0x1d524c: goto L1d524c;
        case 0x1d5260: goto L1d5260;
        case 0x1d52a0: goto L1d52a0;
        case 0x1d52cc: goto L1d52cc;
        case 0x1d52dc: goto L1d52dc;
        case 0x1d52ec: goto L1d52ec;
        case 0x1d52fc: goto L1d52fc;
        case 0x1d530c: goto L1d530c;
        case 0x1d4e60: goto L1d4e60;
        default: break;
        }
        call.open(0x80, saves);
        r[19] = r[4];
        r[3].ud[0] = 0x280000;
        r[3].ud[0] = 0x27eb00;
        r[4].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0], &r[3]);
        r[16] = {};
        goto L1d5310;
    L1d4e60:
        r[18].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x48));
        if (r[4].ud[0] != 0)
        {
            r[3].ud[0] = sx(0xffffffff);
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 3;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 2;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 1;
                        if (r[4].ud[0] == r[3].ud[0])
                            goto L1d530c;
                        goto L1d530c;
                    }
                    r[2].ud[0] = sx(r[16].uw[0] << 3);
                    r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 5);
                    r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                    r[17].ud[0] = sx(r[2].uw[0] + 0xd0);
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[5].ud[0] = sx(r[17].uw[0] + 0x220);
                    if (call.callGuest(8, 0x121830, 0x1d4ed8)) // sceVu0CopyVector
                        return;
                L1d4ed8:
                    r[2].ud[0] = sx(r[16].uw[0] << 4);
                    r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x26d0);
                    if (call.callGuest(8, 0x1d4260, 0x1d4ef0)) // ItemThrowStep
                        return;
                L1d4ef0:
                    r[20] = r[2];
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x127ee0, 0x1d4f04)) // CFrame::SetPosition
                        return;
                L1d4f04:
                    r[3].ud[0] = 2;
                    if (r[20].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = 0x2d;
                        r[3].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
                        word(call, r[3].uw[0] + 0x27d0) = r[4].uw[0];
                    }
                    r[4].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
                    r[5].ud[0] = sx(r[4].uw[0] + 0x27d0);
                    r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x27d0));
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    word(call, r[4].uw[0] + 0x27d0) = r[3].uw[0];
                    r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x27d0));
                    r[3].ud[0] = sd(r[3].ud[0]) < 45 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        word(call, r[5].uw[0]) = 0;
                        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x88));
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                        r[17].ud[0] = sx(word(call, r[2].uw[0] + 0x18));
                        r[2].ud[0] = 0xa5;
                        if (r[17].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0xa4;
                            if (r[17].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 0xa3;
                                if (r[17].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 0xa2;
                                    if (r[17].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 0xa1;
                                        if (r[17].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 0x98;
                                            if (r[17].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 0x9f;
                                                if (r[17].ud[0] != r[2].ud[0])
                                                {
                                                    r[2].ud[0] = 0xa9;
                                                    if (r[17].ud[0] != r[2].ud[0])
                                                    {
                                                        r[2].ud[0] = 0xa6;
                                                        if (r[17].ud[0] != r[2].ud[0])
                                                        {
                                                            r[2].ud[0] = 0xa7;
                                                            if (r[17].ud[0] != r[2].ud[0])
                                                            {
                                                                r[2].ud[0] = 0xa0;
                                                                if (r[17].ud[0] != r[2].ud[0])
                                                                {
                                                                    goto L1d5120;
                                                                }
                                                                r[2].ud[0] = 0x41000000;
                                                                f[12] = r[2].uw[0];
                                                                r[2].ud[0] = 0x3f800000;
                                                                f[13] = r[2].uw[0];
                                                                r[4].ud[0] = sx(w.dunCollision);
                                                                r[5].ud[0] = sx(call.sp() + 0x60);
                                                                r[6].ud[0] = 8;
                                                                r[7].ud[0] = 5;
                                                                r[8].ud[0] = 2;
                                                                r[9] = r[8];
                                                                r[10] = {};
                                                                r[11] = {};
                                                                if (call.callGuest(8, 0x1b57a0, 0x1d5018)) // CCollisionData::Set
                                                                    return;
                                                            L1d5018:
                                                                r[4] = r[19];
                                                                r[5] = r[16];
                                                                if (call.callGuest(8, 0x1d4770, 0x1d5028)) // CMainItemModel::DeleteModel
                                                                    return;
                                                            L1d5028:
                                                                goto L1d530c;
                                                            }
                                                            r[2].ud[0] = 0x41000000;
                                                            f[12] = r[2].uw[0];
                                                            r[2].ud[0] = 0x3f800000;
                                                            f[13] = r[2].uw[0];
                                                            r[4].ud[0] = sx(w.dunCollision);
                                                            r[5].ud[0] = sx(call.sp() + 0x60);
                                                            r[6].ud[0] = 8;
                                                            r[7].ud[0] = 5;
                                                            r[8].ud[0] = 2;
                                                            r[9] = r[8];
                                                            r[10].ud[0] = 0x800;
                                                            r[11] = {};
                                                            if (call.callGuest(8, 0x1b57a0, 0x1d5068)) // CCollisionData::Set
                                                                return;
                                                        L1d5068:
                                                            r[4] = r[19];
                                                            r[5] = r[16];
                                                            if (call.callGuest(8, 0x1d4770, 0x1d5078)) // CMainItemModel::DeleteModel
                                                                return;
                                                        L1d5078:
                                                            goto L1d530c;
                                                        }
                                                        r[2].ud[0] = 0x41000000;
                                                        f[12] = r[2].uw[0];
                                                        r[2].ud[0] = 0x3f800000;
                                                        f[13] = r[2].uw[0];
                                                        r[4].ud[0] = sx(w.dunCollision);
                                                        r[5].ud[0] = sx(call.sp() + 0x60);
                                                        r[6].ud[0] = 2;
                                                        r[7].ud[0] = 5;
                                                        r[8] = r[6];
                                                        r[9] = r[6];
                                                        r[10].ud[0] = 0x100;
                                                        r[11] = {};
                                                        if (call.callGuest(8, 0x1b57a0, 0x1d50b8)) // CCollisionData::Set
                                                            return;
                                                    L1d50b8:
                                                        r[4] = r[19];
                                                        r[5] = r[16];
                                                        if (call.callGuest(8, 0x1d4770, 0x1d50c8)) // CMainItemModel::DeleteModel
                                                            return;
                                                    L1d50c8:
                                                        goto L1d530c;
                                                    }
                                                    r[2].ud[0] = 0x41000000;
                                                    f[12] = r[2].uw[0];
                                                    r[2].ud[0] = 0x3f800000;
                                                    f[13] = r[2].uw[0];
                                                    r[4].ud[0] = sx(w.dunCollision);
                                                    r[5].ud[0] = sx(call.sp() + 0x60);
                                                    r[6].ud[0] = 2;
                                                    r[7].ud[0] = 5;
                                                    r[8] = r[6];
                                                    r[9] = r[6];
                                                    r[10].ud[0] = 0x200;
                                                    r[11] = {};
                                                    if (call.callGuest(8, 0x1b57a0, 0x1d5108)) // CCollisionData::Set
                                                        return;
                                                L1d5108:
                                                    r[4] = r[19];
                                                    r[5] = r[16];
                                                    if (call.callGuest(8, 0x1d4770, 0x1d5118)) // CMainItemModel::DeleteModel
                                                        return;
                                                L1d5118:
                                                    goto L1d530c;
                                                }
                                            L1d5120:
                                                r[2].ud[0] = sx(w.dunNumber);
                                                r[3].ud[0] = sx(r[2].uw[0] + 0x1);
                                                r[2].ud[0] = sx(r[3].uw[0] << 4);
                                                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                                                r[6].ud[0] = sx(r[2].uw[0] << 1);
                                                r[2].ud[0] = 0x3f800000;
                                                f[12] = r[2].uw[0];
                                                r[4].ud[0] = sx(call.sp() + 0x60);
                                                r[5].ud[0] = 3;
                                                if (call.callGuest(8, 0x1d5940, 0x1d514c)) // SetBombEffect
                                                    return;
                                            L1d514c:
                                                r[4] = r[19];
                                                r[5] = r[16];
                                                if (call.callGuest(8, 0x1d4770, 0x1d515c)) // CMainItemModel::DeleteModel
                                                    return;
                                            L1d515c:
                                                goto L1d530c;
                                            }
                                            r[4].ud[0] = 0x69;
                                            r[5].ud[0] = sx(0xffffffff);
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1d5178)) // SndSePlay
                                                return;
                                        L1d5178:
                                            r[4].ud[0] = 0x6c;
                                            r[5].ud[0] = sx(0xffffffff);
                                            r[6] = {};
                                            if (call.callGuest(8, 0x15a6b0, 0x1d518c)) // SndSePlay
                                                return;
                                        L1d518c:
                                            r[2].ud[0] = 0x1e80000;
                                            r[4].ud[0] = 0x1e83900;
                                            r[5].ud[0] = sx(call.sp() + 0x60);
                                            r[6].ud[0] = sx(call.sp() + 0x70);
                                            r[7].ud[0] = sx(0xffffffff);
                                            r[8] = r[7];
                                            r[9] = {};
                                            r[10] = {};
                                            r[11] = r[7];
                                            if (call.callGuest(8, 0x1add60, 0x1d51b8)) // CSHOT_E::Set
                                                return;
                                        L1d51b8:
                                            r[2].ud[0] = sx(w.dunNumber);
                                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                            f[0] = r[2].uw[0];
                                            f[1] = bozo::ps2f::fromInt(f[0]);
                                            r[2].ud[0] = 0x41f00000;
                                            f[0] = r[2].uw[0];
                                            f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                                            if (call.callGuest(8, 0x1110b0, 0x1d51e4)) // fptosi
                                                return;
                                        L1d51e4:
                                            r[3].ud[0] = 0x1e80000;
                                            r[4].ud[0] = 0x1e83900;
                                            r[5] = r[2];
                                            if (call.callGuest(8, 0x1ae310, 0x1d51f8)) // CSHOT_E::SetDmg
                                                return;
                                        L1d51f8:
                                            r[2].ud[0] = 0x1e80000;
                                            r[4].ud[0] = 0x1e83900;
                                            r[5].ud[0] = 1;
                                            if (call.callGuest(8, 0x1ae2d0, 0x1d520c)) // CSHOT_E::SetEnemyAttr
                                                return;
                                        L1d520c:
                                            r[2].ud[0] = 0x1e80000;
                                            r[4].ud[0] = 0x1e83900;
                                            r[5].ud[0] = 2;
                                            if (call.callGuest(8, 0x1ae1c0, 0x1d5220)) // CSHOT_E::SetWait
                                                return;
                                        L1d5220:
                                            r[4] = r[19];
                                            r[5] = r[16];
                                            if (call.callGuest(8, 0x1d4770, 0x1d5230)) // CMainItemModel::DeleteModel
                                                return;
                                        L1d5230:
                                            goto L1d530c;
                                        }
                                    }
                                }
                            }
                        }
                        r[4].ud[0] = sx(r[17].uw[0] - 0x3c);
                        r[5].ud[0] = sx(0xffffffff);
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x1d524c)) // SndSePlay
                            return;
                    L1d524c:
                        r[4].ud[0] = 0x6c;
                        r[5].ud[0] = sx(0xffffffff);
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x1d5260)) // SndSePlay
                            return;
                    L1d5260:
                        r[3].ud[0] = sx(r[17].uw[0] - 0xa1);
                        r[2].ud[0] = 0xa160;
                        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                        r[2].ud[0] = 0x1e60000;
                        r[2].ud[0] = 0x1e5b380;
                        r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[4] = r[17];
                        r[5].ud[0] = sx(call.sp() + 0x60);
                        r[6].ud[0] = sx(call.sp() + 0x70);
                        r[7].ud[0] = sx(0xffffffff);
                        r[8] = r[7];
                        r[9] = {};
                        r[10] = {};
                        r[11] = r[7];
                        if (call.callGuest(8, 0x1add60, 0x1d52a0)) // CSHOT_E::Set
                            return;
                    L1d52a0:
                        r[2].ud[0] = sx(w.dunNumber);
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        f[0] = r[2].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        r[2].ud[0] = 0x41f00000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                        if (call.callGuest(8, 0x1110b0, 0x1d52cc)) // fptosi
                            return;
                    L1d52cc:
                        r[4] = r[17];
                        r[5] = r[2];
                        if (call.callGuest(8, 0x1ae310, 0x1d52dc)) // CSHOT_E::SetDmg
                            return;
                    L1d52dc:
                        r[4] = r[17];
                        r[5].ud[0] = 0xa;
                        if (call.callGuest(8, 0x1ae290, 0x1d52ec)) // CSHOT_E::SetLifeTime
                            return;
                    L1d52ec:
                        r[4] = r[17];
                        r[5].ud[0] = 5;
                        if (call.callGuest(8, 0x1ae1c0, 0x1d52fc)) // CSHOT_E::SetWait
                            return;
                    L1d52fc:
                        r[4] = r[19];
                        r[5] = r[16];
                        if (call.callGuest(8, 0x1d4770, 0x1d530c)) // CMainItemModel::DeleteModel
                            return;
                    }
                }
            }
        }
    L1d530c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d5310:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d4e60))
                return;
            goto L1d4e60;
        }
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1d4e20, 0x1d4ed8, 0x1d4ef0, 0x1d4f04, 0x1d5018, 0x1d5028, 0x1d5068, 0x1d5078, 0x1d50b8, 0x1d50c8,
               0x1d5108, 0x1d5118, 0x1d514c, 0x1d515c, 0x1d5178, 0x1d518c, 0x1d51b8, 0x1d51e4, 0x1d51f8, 0x1d520c,
               0x1d5220, 0x1d5230, 0x1d524c, 0x1d5260, 0x1d52a0, 0x1d52cc, 0x1d52dc, 0x1d52ec, 0x1d52fc, 0x1d530c,
               0x1d4e60);

    // int CMonstorUnit::SetupViewMonstor(int, float *, int): the monsters in view of a point set up (their distance and
    // angle, the active character's reach).
    DC_ROUTINE(0x1e02b0, "SetupViewMonstor__12CMonstorUnitFiPfi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e0300: goto L1e0300;
        case 0x1e03c0: goto L1e03c0;
        case 0x1e03f4: goto L1e03f4;
        case 0x1e045c: goto L1e045c;
        case 0x1e04a0: goto L1e04a0;
        case 0x1e04d4: goto L1e04d4;
        case 0x1e0508: goto L1e0508;
        case 0x1e053c: goto L1e053c;
        case 0x1e0570: goto L1e0570;
        case 0x1e05a4: goto L1e05a4;
        case 0x1e05d8: goto L1e05d8;
        case 0x1e060c: goto L1e060c;
        case 0x1e0670: goto L1e0670;
        case 0x1e06bc: goto L1e06bc;
        case 0x1e0750: goto L1e0750;
        case 0x1e0784: goto L1e0784;
        case 0x1e07d8: goto L1e07d8;
        case 0x1e080c: goto L1e080c;
        case 0x1e0884: goto L1e0884;
        case 0x1e08c0: goto L1e08c0;
        case 0x1e090c: goto L1e090c;
        case 0x1e09b4: goto L1e09b4;
        case 0x1e0a28: goto L1e0a28;
        case 0x1e0a70: goto L1e0a70;
        case 0x1e0aa8: goto L1e0aa8;
        case 0x1e0ae0: goto L1e0ae0;
        case 0x1e0b18: goto L1e0b18;
        case 0x1e0b50: goto L1e0b50;
        case 0x1e0b88: goto L1e0b88;
        case 0x1e0bc0: goto L1e0bc0;
        case 0x1e0bf8: goto L1e0bf8;
        case 0x1e0c60: goto L1e0c60;
        case 0x1e0cb0: goto L1e0cb0;
        case 0x1e0d48: goto L1e0d48;
        case 0x1e0d80: goto L1e0d80;
        case 0x1e0dd8: goto L1e0dd8;
        case 0x1e0e10: goto L1e0e10;
        case 0x1e0e94: goto L1e0e94;
        case 0x1e0940: goto L1e0940;
        case 0x1e0ff0: goto L1e0ff0;
        case 0x1e13fc: goto L1e13fc;
        case 0x1e13f0: goto L1e13f0;
        case 0x1e14f0: goto L1e14f0;
        case 0x1e1518: goto L1e1518;
        case 0x1e1558: goto L1e1558;
        case 0x1e15b4: goto L1e15b4;
        case 0x1e15e8: goto L1e15e8;
        default: break;
        }
        call.open(0xa0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[30] = r[7];
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[4] = {};
        goto L1e0340;
    L1e0300:
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[2].ud[0])
        {
            DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]) = r[4].uw[0];
        }
        else
        {
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1e0340:
            r[2].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e0300))
                    return;
                goto L1e0300;
            }
        }
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            word(call, r[2].uw[0] + 0x8) = 0;
            r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[5].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[4].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[21].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[2].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = r[1].ud[0] | 0x4dd0;
            r[4].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1c54));
            r[6].ud[0] = sx(word(call, r[2].uw[0]));
            if (call.callGuest(8, 0x1e66f0, 0x1e03c0)) // BtSetEventScript
                return;
        L1e03c0:
            r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = 0x3510;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[16].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[18].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[21].uw[0], r[3].uw[0]);
            r[23].ud[0] = sx(r[22].uw[0] + r[18].uw[0]);
            r[4] = r[16];
            r[5].ud[0] = sx(r[23].uw[0] + 0xa0);
            if (call.callGuest(8, 0x1431e0, 0x1e03f4)) // CObject::__as
                return;
        L1e03f4:
            r[3] = r[23];
            f[0] = word(call, r[3].uw[0] + 0x150);
            word(call, r[16].uw[0] + 0xb0) = f[0];
            f[0] = word(call, r[3].uw[0] + 0x154);
            word(call, r[16].uw[0] + 0xb4) = f[0];
            f[0] = word(call, r[3].uw[0] + 0x158);
            word(call, r[16].uw[0] + 0xb8) = f[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x15c));
            word(call, r[16].uw[0] + 0xbc) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x160));
            word(call, r[16].uw[0] + 0xc0) = r[2].uw[0];
            f[3] = word(call, r[3].uw[0] + 0x164);
            f[2] = word(call, r[3].uw[0] + 0x168);
            f[1] = word(call, r[3].uw[0] + 0x16c);
            f[0] = word(call, r[3].uw[0] + 0x170);
            word(call, r[16].uw[0] + 0xc4) = f[3];
            word(call, r[16].uw[0] + 0xc8) = f[2];
            word(call, r[16].uw[0] + 0xcc) = f[1];
            word(call, r[16].uw[0] + 0xd0) = f[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x174));
            word(call, r[16].uw[0] + 0xd4) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x178));
            word(call, r[16].uw[0] + 0xd8) = r[2].uw[0];
            r[6].ud[0] = sx(r[3].uw[0] + 0x17c);
            r[5].ud[0] = sx(r[16].uw[0] + 0xdc);
            r[4].ud[0] = 0x3e;
        L1e045c:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e045c))
                    return;
                goto L1e045c;
            }
            r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x36c));
            word(call, r[16].uw[0] + 0x2cc) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x370));
            word(call, r[16].uw[0] + 0x2d0) = r[2].uw[0];
            r[6].ud[0] = sx(r[3].uw[0] + 0x380);
            r[5].ud[0] = sx(r[16].uw[0] + 0x2e0);
            r[4].ud[0] = 4;
        L1e04a0:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e04a0))
                    return;
                goto L1e04a0;
            }
            r[2].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] + 0x400);
            r[5].ud[0] = sx(r[16].uw[0] + 0x360);
            r[4].ud[0] = 4;
        L1e04d4:
            lq(call.ram, r[6].uw[0], &r[3]);
            lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
            r[6].ud[0] = sx(r[6].uw[0] + 0x20);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            sq(call.ram, r[5].uw[0], &r[3]);
            sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
            r[5].ud[0] = sx(r[5].uw[0] + 0x20);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e04d4))
                    return;
                goto L1e04d4;
            }
            r[2].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] + 0x480);
            r[5].ud[0] = sx(r[16].uw[0] + 0x3e0);
            r[4].ud[0] = 4;
        L1e0508:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e0508))
                    return;
                goto L1e0508;
            }
            r[2].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] + 0x4a0);
            r[5].ud[0] = sx(r[16].uw[0] + 0x400);
            r[4].ud[0] = 4;
        L1e053c:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e053c))
                    return;
                goto L1e053c;
            }
            r[2].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] + 0x4c0);
            r[5].ud[0] = sx(r[16].uw[0] + 0x420);
            r[4].ud[0] = 0x80;
        L1e0570:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e0570))
                    return;
                goto L1e0570;
            }
            r[2].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] + 0x8c0);
            r[5].ud[0] = sx(r[16].uw[0] + 0x820);
            r[4].ud[0] = 0x80;
        L1e05a4:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e05a4))
                    return;
                goto L1e05a4;
            }
            r[2].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] + 0xcc0);
            r[5].ud[0] = sx(r[16].uw[0] + 0xc20);
            r[4].ud[0] = 4;
        L1e05d8:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e05d8))
                    return;
                goto L1e05d8;
            }
            r[2].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] + 0xce0);
            r[5].ud[0] = sx(r[16].uw[0] + 0xc40);
            r[4].ud[0] = 4;
        L1e060c:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e060c))
                    return;
                goto L1e060c;
            }
            r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            f[0] = word(call, r[3].uw[0] + 0xd00);
            word(call, r[16].uw[0] + 0xc60) = f[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xd04));
            word(call, r[16].uw[0] + 0xc64) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xd08));
            word(call, r[16].uw[0] + 0xc68) = r[2].uw[0];
            f[0] = word(call, r[3].uw[0] + 0xd0c);
            word(call, r[16].uw[0] + 0xc6c) = f[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xd10));
            word(call, r[16].uw[0] + 0xc70) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xd14));
            word(call, r[16].uw[0] + 0xc74) = r[2].uw[0];
            r[6].ud[0] = sx(r[3].uw[0] + 0xd18);
            r[5].ud[0] = sx(r[16].uw[0] + 0xc78);
            r[4].ud[0] = 4;
        L1e0670:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e0670))
                    return;
                goto L1e0670;
            }
            r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xd38));
            word(call, r[16].uw[0] + 0xc98) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xd3c));
            word(call, r[16].uw[0] + 0xc9c) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xd40));
            word(call, r[16].uw[0] + 0xca0) = r[2].uw[0];
            r[6].ud[0] = sx(r[3].uw[0] + 0xd50);
            r[5].ud[0] = sx(r[16].uw[0] + 0xcb0);
            r[4].ud[0] = 4;
        L1e06bc:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e06bc))
                    return;
                goto L1e06bc;
            }
            r[2].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            f[3] = word(call, r[2].uw[0] + 0xd70);
            f[2] = word(call, r[2].uw[0] + 0xd74);
            f[1] = word(call, r[2].uw[0] + 0xd78);
            f[0] = word(call, r[2].uw[0] + 0xd7c);
            word(call, r[16].uw[0] + 0xcd0) = f[3];
            word(call, r[16].uw[0] + 0xcd4) = f[2];
            word(call, r[16].uw[0] + 0xcd8) = f[1];
            word(call, r[16].uw[0] + 0xcdc) = f[0];
            f[3] = word(call, r[2].uw[0] + 0xd80);
            f[2] = word(call, r[2].uw[0] + 0xd84);
            f[1] = word(call, r[2].uw[0] + 0xd88);
            f[0] = word(call, r[2].uw[0] + 0xd8c);
            word(call, r[16].uw[0] + 0xce0) = f[3];
            word(call, r[16].uw[0] + 0xce4) = f[2];
            word(call, r[16].uw[0] + 0xce8) = f[1];
            word(call, r[16].uw[0] + 0xcec) = f[0];
            f[3] = word(call, r[2].uw[0] + 0xd90);
            f[2] = word(call, r[2].uw[0] + 0xd94);
            f[1] = word(call, r[2].uw[0] + 0xd98);
            f[0] = word(call, r[2].uw[0] + 0xd9c);
            word(call, r[16].uw[0] + 0xcf0) = f[3];
            word(call, r[16].uw[0] + 0xcf4) = f[2];
            word(call, r[16].uw[0] + 0xcf8) = f[1];
            word(call, r[16].uw[0] + 0xcfc) = f[0];
            r[6].ud[0] = sx(r[2].uw[0] + 0xda0);
            r[5].ud[0] = sx(r[16].uw[0] + 0xd00);
            r[4].ud[0] = 0xc;
        L1e0750:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e0750))
                    return;
                goto L1e0750;
            }
            r[2].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] + 0xe00);
            r[5].ud[0] = sx(r[16].uw[0] + 0xd60);
            r[4].ud[0] = 0xf;
        L1e0784:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e0784))
                    return;
                goto L1e0784;
            }
            r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xe78));
            word(call, r[16].uw[0] + 0xdd8) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xe7c));
            word(call, r[16].uw[0] + 0xddc) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xe80));
            word(call, r[16].uw[0] + 0xde0) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, r[3].uw[0] + 0xe84));
            word(call, r[16].uw[0] + 0xde4) = r[2].uw[0];
            r[6].ud[0] = sx(r[3].uw[0] + 0xe88);
            r[5].ud[0] = sx(r[16].uw[0] + 0xde8);
            r[4].ud[0] = 0x50;
        L1e07d8:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e07d8))
                    return;
                goto L1e07d8;
            }
            r[2].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] + 0x1108);
            r[5].ud[0] = sx(r[16].uw[0] + 0x1068);
            r[4].ud[0] = 0x28;
        L1e080c:
            r[3].ud[0] = sx(word(call, r[6].uw[0]));
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x4));
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            r[4].ud[0] = sx(r[4].uw[0] - 0x1);
            word(call, r[5].uw[0]) = r[3].uw[0];
            word(call, r[5].uw[0] + 0x4) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x8);
            if (sd(r[4].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x1e080c))
                    return;
                goto L1e080c;
            }
            r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[4].ud[0] = 0x3510;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
            r[3].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xffb0;
            r[2].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x8f0) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[2].uw[0], r[4].uw[0]);
            r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5] = r[20];
            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x1e0884))
                return;
        L1e0884:
            f[12] = 0;
            f[13] = f[12];
            f[14] = f[12];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = 0x3510;
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x30));
            if (call.callGuest(8, r[25].uw[0], 0x1e08c0))
                return;
        L1e08c0:
            r[4].ud[0] = sx(w.dunStatus);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[4].uw[0])));
            r[2].ud[0] = 3;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[4].uw[0])));
                r[2].ud[0] = 0x11;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[22].uw[0] + r[1].uw[0]);
                        r[4].ud[0] = sx(word(call, r[1].uw[0] + 0x329c));
                        r[5].ud[0] = 0xf;
                        if (call.callGuest(8, 0x1d9420, 0x1e090c)) // InitBee
                            return;
                    }
                }
            }
        L1e090c:
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b7c) = static_cast<uint16_t>(0);
            r[16] = {};
            goto L1e0ed0;
        L1e0940:
            r[2].ud[0] = sx(r[21].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] - r[21].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[1].uw[0] - 0x21c0)));
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
                r[2].ud[0] = 0x3510;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[4].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[16].uw[0] + 0x1);
                r[2].ud[0] = 0x11b0;
                r[19].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[4].uw[0] + r[19].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                r[17].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(r[23].uw[0] + r[19].uw[0]);
                r[4] = r[17];
                r[5].ud[0] = sx(r[2].uw[0] + 0xa0);
                if (call.callGuest(8, 0x1431e0, 0x1e09b4)) // CObject::__as
                    return;
            L1e09b4:
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[2].ud[0] = 0x11b0;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                f[0] = word(call, r[4].uw[0] + 0x1300);
                word(call, r[17].uw[0] + 0xb0) = f[0];
                f[0] = word(call, r[4].uw[0] + 0x1304);
                word(call, r[17].uw[0] + 0xb4) = f[0];
                f[0] = word(call, r[4].uw[0] + 0x1308);
                word(call, r[17].uw[0] + 0xb8) = f[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x130c));
                word(call, r[17].uw[0] + 0xbc) = r[3].uw[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1310));
                word(call, r[17].uw[0] + 0xc0) = r[3].uw[0];
                f[3] = word(call, r[4].uw[0] + 0x1314);
                f[2] = word(call, r[4].uw[0] + 0x1318);
                f[1] = word(call, r[4].uw[0] + 0x131c);
                f[0] = word(call, r[4].uw[0] + 0x1320);
                word(call, r[17].uw[0] + 0xc4) = f[3];
                word(call, r[17].uw[0] + 0xc8) = f[2];
                word(call, r[17].uw[0] + 0xcc) = f[1];
                word(call, r[17].uw[0] + 0xd0) = f[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1324));
                word(call, r[17].uw[0] + 0xd4) = r[3].uw[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1328));
                word(call, r[17].uw[0] + 0xd8) = r[3].uw[0];
                r[7].ud[0] = sx(r[4].uw[0] + 0x132c);
                r[6].ud[0] = sx(r[17].uw[0] + 0xdc);
                r[5].ud[0] = 0x3e;
            L1e0a28:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0a28))
                        return;
                    goto L1e0a28;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x151c));
                word(call, r[17].uw[0] + 0x2cc) = r[3].uw[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1520));
                word(call, r[17].uw[0] + 0x2d0) = r[3].uw[0];
                r[7].ud[0] = sx(r[4].uw[0] + 0x1530);
                r[6].ud[0] = sx(r[17].uw[0] + 0x2e0);
                r[5].ud[0] = 4;
            L1e0a70:
                lq(call.ram, r[7].uw[0], &r[4]);
                lq(call.ram, (r[7].uw[0] + 0x10), &r[3]);
                r[7].ud[0] = sx(r[7].uw[0] + 0x20);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                sq(call.ram, r[6].uw[0], &r[4]);
                sq(call.ram, (r[6].uw[0] + 0x10), &r[3]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x20);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0a70))
                        return;
                    goto L1e0a70;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[7].ud[0] = sx(r[3].uw[0] + 0x15b0);
                r[6].ud[0] = sx(r[17].uw[0] + 0x360);
                r[5].ud[0] = 4;
            L1e0aa8:
                lq(call.ram, r[7].uw[0], &r[4]);
                lq(call.ram, (r[7].uw[0] + 0x10), &r[3]);
                r[7].ud[0] = sx(r[7].uw[0] + 0x20);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                sq(call.ram, r[6].uw[0], &r[4]);
                sq(call.ram, (r[6].uw[0] + 0x10), &r[3]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x20);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0aa8))
                        return;
                    goto L1e0aa8;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[7].ud[0] = sx(r[3].uw[0] + 0x1630);
                r[6].ud[0] = sx(r[17].uw[0] + 0x3e0);
                r[5].ud[0] = 4;
            L1e0ae0:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0ae0))
                        return;
                    goto L1e0ae0;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[7].ud[0] = sx(r[3].uw[0] + 0x1650);
                r[6].ud[0] = sx(r[17].uw[0] + 0x400);
                r[5].ud[0] = 4;
            L1e0b18:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0b18))
                        return;
                    goto L1e0b18;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[7].ud[0] = sx(r[3].uw[0] + 0x1670);
                r[6].ud[0] = sx(r[17].uw[0] + 0x420);
                r[5].ud[0] = 0x80;
            L1e0b50:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0b50))
                        return;
                    goto L1e0b50;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[7].ud[0] = sx(r[3].uw[0] + 0x1a70);
                r[6].ud[0] = sx(r[17].uw[0] + 0x820);
                r[5].ud[0] = 0x80;
            L1e0b88:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0b88))
                        return;
                    goto L1e0b88;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[7].ud[0] = sx(r[3].uw[0] + 0x1e70);
                r[6].ud[0] = sx(r[17].uw[0] + 0xc20);
                r[5].ud[0] = 4;
            L1e0bc0:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0bc0))
                        return;
                    goto L1e0bc0;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[7].ud[0] = sx(r[3].uw[0] + 0x1e90);
                r[6].ud[0] = sx(r[17].uw[0] + 0xc40);
                r[5].ud[0] = 4;
            L1e0bf8:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0bf8))
                        return;
                    goto L1e0bf8;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                f[0] = word(call, r[4].uw[0] + 0x1eb0);
                word(call, r[17].uw[0] + 0xc60) = f[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1eb4));
                word(call, r[17].uw[0] + 0xc64) = r[3].uw[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1eb8));
                word(call, r[17].uw[0] + 0xc68) = r[3].uw[0];
                f[0] = word(call, r[4].uw[0] + 0x1ebc);
                word(call, r[17].uw[0] + 0xc6c) = f[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1ec0));
                word(call, r[17].uw[0] + 0xc70) = r[3].uw[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1ec4));
                word(call, r[17].uw[0] + 0xc74) = r[3].uw[0];
                r[7].ud[0] = sx(r[4].uw[0] + 0x1ec8);
                r[6].ud[0] = sx(r[17].uw[0] + 0xc78);
                r[5].ud[0] = 4;
            L1e0c60:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0c60))
                        return;
                    goto L1e0c60;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1ee8));
                word(call, r[17].uw[0] + 0xc98) = r[3].uw[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1eec));
                word(call, r[17].uw[0] + 0xc9c) = r[3].uw[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x1ef0));
                word(call, r[17].uw[0] + 0xca0) = r[3].uw[0];
                r[7].ud[0] = sx(r[4].uw[0] + 0x1f00);
                r[6].ud[0] = sx(r[17].uw[0] + 0xcb0);
                r[5].ud[0] = 4;
            L1e0cb0:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0cb0))
                        return;
                    goto L1e0cb0;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                f[3] = word(call, r[3].uw[0] + 0x1f20);
                f[2] = word(call, r[3].uw[0] + 0x1f24);
                f[1] = word(call, r[3].uw[0] + 0x1f28);
                f[0] = word(call, r[3].uw[0] + 0x1f2c);
                word(call, r[17].uw[0] + 0xcd0) = f[3];
                word(call, r[17].uw[0] + 0xcd4) = f[2];
                word(call, r[17].uw[0] + 0xcd8) = f[1];
                word(call, r[17].uw[0] + 0xcdc) = f[0];
                f[3] = word(call, r[3].uw[0] + 0x1f30);
                f[2] = word(call, r[3].uw[0] + 0x1f34);
                f[1] = word(call, r[3].uw[0] + 0x1f38);
                f[0] = word(call, r[3].uw[0] + 0x1f3c);
                word(call, r[17].uw[0] + 0xce0) = f[3];
                word(call, r[17].uw[0] + 0xce4) = f[2];
                word(call, r[17].uw[0] + 0xce8) = f[1];
                word(call, r[17].uw[0] + 0xcec) = f[0];
                f[3] = word(call, r[3].uw[0] + 0x1f40);
                f[2] = word(call, r[3].uw[0] + 0x1f44);
                f[1] = word(call, r[3].uw[0] + 0x1f48);
                f[0] = word(call, r[3].uw[0] + 0x1f4c);
                word(call, r[17].uw[0] + 0xcf0) = f[3];
                word(call, r[17].uw[0] + 0xcf4) = f[2];
                word(call, r[17].uw[0] + 0xcf8) = f[1];
                word(call, r[17].uw[0] + 0xcfc) = f[0];
                r[7].ud[0] = sx(r[3].uw[0] + 0x1f50);
                r[6].ud[0] = sx(r[17].uw[0] + 0xd00);
                r[5].ud[0] = 0xc;
            L1e0d48:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0d48))
                        return;
                    goto L1e0d48;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[7].ud[0] = sx(r[3].uw[0] + 0x1fb0);
                r[6].ud[0] = sx(r[17].uw[0] + 0xd60);
                r[5].ud[0] = 0xf;
            L1e0d80:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0d80))
                        return;
                    goto L1e0d80;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x2028));
                word(call, r[17].uw[0] + 0xdd8) = r[3].uw[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x202c));
                word(call, r[17].uw[0] + 0xddc) = r[3].uw[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x2030));
                word(call, r[17].uw[0] + 0xde0) = r[3].uw[0];
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x2034));
                word(call, r[17].uw[0] + 0xde4) = r[3].uw[0];
                r[7].ud[0] = sx(r[4].uw[0] + 0x2038);
                r[6].ud[0] = sx(r[17].uw[0] + 0xde8);
                r[5].ud[0] = 0x50;
            L1e0dd8:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0dd8))
                        return;
                    goto L1e0dd8;
                }
                r[3].ud[0] = sx(r[18].uw[0] + r[22].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[7].ud[0] = sx(r[3].uw[0] + 0x22b8);
                r[6].ud[0] = sx(r[17].uw[0] + 0x1068);
                r[5].ud[0] = 0x28;
            L1e0e10:
                r[4].ud[0] = sx(word(call, r[7].uw[0]));
                r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
                r[7].ud[0] = sx(r[7].uw[0] + 0x8);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[4].uw[0];
                word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x8);
                if (sd(r[5].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x1e0e10))
                        return;
                    goto L1e0e10;
                }
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
                r[6].ud[0] = 0x3510;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[6].uw[0]);
                r[5].ud[0] = sx(r[22].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[5].uw[0] + r[19].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xffb0;
                r[4].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] + 0x1aa0) = r[4].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
                r[3].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[3].uw[0], r[6].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[4].ud[0] = sx(word(call, r[1].uw[0] + 0xf3c));
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x274));
                if (call.callGuest(8, 0x128080, 0x1e0e94)) // C::SetParent
                    return;
            L1e0e94:
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[3].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                half(call, r[1].uw[0] - 0x1b7c) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1e0ed0:
            r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e0940))
                    return;
                goto L1e0940;
            }
            r[4].ud[0] = 1;
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1c30) = r[4].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1c14) = r[21].uw[0];
            r[2].ud[0] = sx(r[21].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] - r[21].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] << 2);
            r[6].ud[0] = sx(r[4].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xde80;
            r[7].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
            r[5].ud[0] = sx(word(call, r[7].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1c10) = r[5].uw[0];
            r[5].ud[0] = sx(word(call, r[7].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1c0c) = r[5].uw[0];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xde84;
            r[5].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1c08) = static_cast<uint16_t>(r[6].uw[0]);
            r[7] = {};
            goto L1e1038;
        L1e0ff0:
            r[8].ud[0] = sx(r[7].uw[0] << 1);
            r[2].ud[0] = sx(r[4].uw[0] + r[22].uw[0]);
            r[2].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x217a)));
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[2].ud[0] = sx(r[8].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1c06) = static_cast<uint16_t>(r[6].uw[0]);
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L1e1038:
            r[2].ud[0] = sd(r[7].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e0ff0))
                    return;
                goto L1e0ff0;
            }
            r[2].ud[0] = sx(r[4].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x216c)));
            r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[6].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1ba0) = static_cast<uint16_t>(r[7].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x216a)));
            r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[6].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b9e) = static_cast<uint16_t>(r[7].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x2160));
            r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[6].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1bfc) = r[7].uw[0];
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[7].ud[0] = sx(word(call, r[1].uw[0] - 0x215c));
            r[6].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[6].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1bf8) = r[7].uw[0];
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xdea8;
            r[6].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1bf0) = static_cast<uint16_t>(r[8].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x2154)));
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1bee) = static_cast<uint16_t>(r[8].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xde90;
            r[8].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[8].uw[0]);
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1bec) = f[0];
            f[0] = word(call, r[8].uw[0]);
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1be8) = f[0];
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x2168)));
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b84) = static_cast<uint16_t>(r[8].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x2166)));
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b82) = static_cast<uint16_t>(r[8].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x2164)));
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b80) = r[8].uw[0];
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x2150)));
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b58) = static_cast<uint16_t>(r[8].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x214e)));
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b56) = static_cast<uint16_t>(r[8].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x214c)));
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b54) = static_cast<uint16_t>(r[8].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x214a)));
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b52) = static_cast<uint16_t>(r[8].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x2148)));
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b50) = static_cast<uint16_t>(r[8].uw[0]);
            r[7].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[7].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] - 0x1b3a) = static_cast<uint16_t>(r[30].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x2138);
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1aa8) = f[0];
            r[2] = {};
            goto L1e1468;
        L1e13f0:
            r[3] = {};
            goto L1e1458;
        L1e13fc:
            r[8].ud[0] = sx(r[4].uw[0] + r[22].uw[0]);
            r[7].ud[0] = sx(r[3].uw[0] << 1);
            r[7].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[7].uw[0] + r[1].uw[0]);
            r[9].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x2146)));
            r[8].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[7].ud[0] = sx(r[8].uw[0] << 3);
            r[8].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
            r[7].ud[0] = sx(r[8].uw[0] << 3);
            r[7].ud[0] = sx(r[8].uw[0] + r[7].uw[0]);
            r[7].ud[0] = sx(r[7].uw[0] << 4);
            r[8].ud[0] = sx(r[7].uw[0] + r[22].uw[0]);
            r[7].ud[0] = sx(r[2].uw[0] << 1);
            r[7].ud[0] = sx(r[7].uw[0] + r[2].uw[0]);
            r[7].ud[0] = sx(r[7].uw[0] << 3);
            r[8].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
            r[7].ud[0] = sx(r[3].uw[0] << 2);
            r[7].ud[0] = sx(r[7].uw[0] + r[8].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = sx(r[7].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] + 0x55d0) = r[9].uw[0];
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1e1458:
            r[7].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[7].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e13fc))
                    return;
                goto L1e13fc;
            }
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L1e1468:
            r[3].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e13f0))
                    return;
                goto L1e13f0;
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
            r[2].ud[0] = 8;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                half(call, r[1].uw[0] - 0x1b5c) = static_cast<uint16_t>(0);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
                r[2].ud[0] = 4;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        goto L1e154c;
                    }
                    r[4].ud[0] = sx(world().nowDngMap);
                    f[12] = word(call, r[20].uw[0]);
                    f[13] = word(call, r[20].uw[0] + 0x4);
                    f[14] = word(call, r[20].uw[0] + 0x8);
                    r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
                    r[6].ud[0] = 1;
                    if (call.callGuest(8, 0x1c8bc0, 0x1e14f0)) // CDungeonMap::SetMimicEvent
                        return;
                L1e14f0:
                    goto L1e154c;
                }
                r[4].ud[0] = sx(world().nowDngMap);
                f[12] = word(call, r[20].uw[0]);
                f[13] = word(call, r[20].uw[0] + 0x4);
                f[14] = word(call, r[20].uw[0] + 0x8);
                r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
                r[6] = {};
                if (call.callGuest(8, 0x1c8bc0, 0x1e1518)) // CDungeonMap::SetMimicEvent
                    return;
            L1e1518:
            }
            else
            {
                r[4].ud[0] = sx(0xffffffff);
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                half(call, r[1].uw[0] - 0x1b5c) = static_cast<uint16_t>(r[4].uw[0]);
            }
        L1e154c:
            r[4] = {};
            goto L1e157c;
        L1e1558:
            r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 5);
            r[3].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[2].ud[0] = sx(r[4].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            half(call, r[1].uw[0] + 0x550) = static_cast<uint16_t>(0);
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1e157c:
            r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1e1558))
                    return;
                goto L1e1558;
            }
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x50000;
            r[1].ud[0] = r[1].ud[0] | 0x4dd0;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x23dff0, 0x1e15b4)) // CRunScript::check_program
                return;
        L1e15b4:
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = r[1].ud[0] | 0x4dd0;
                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x23de70, 0x1e15e8)) // CRunScript::run
                    return;
            }
        L1e15e8:
            r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            word(call, r[2].uw[0] + 0x50) = 0;
            r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, liveCount, call.ram, r[22].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            DC_FIELD(CMonstorUnit, liveCount, call.ram, r[22].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1e02b0, 0x1e0300, 0x1e03c0, 0x1e03f4, 0x1e045c, 0x1e04a0, 0x1e04d4, 0x1e0508, 0x1e053c, 0x1e0570,
               0x1e05a4, 0x1e05d8, 0x1e060c, 0x1e0670, 0x1e06bc, 0x1e0750, 0x1e0784, 0x1e07d8, 0x1e080c, 0x1e0884,
               0x1e08c0, 0x1e090c, 0x1e09b4, 0x1e0a28, 0x1e0a70, 0x1e0aa8, 0x1e0ae0, 0x1e0b18, 0x1e0b50, 0x1e0b88,
               0x1e0bc0, 0x1e0bf8, 0x1e0c60, 0x1e0cb0, 0x1e0d48, 0x1e0d80, 0x1e0dd8, 0x1e0e10, 0x1e0e94, 0x1e0940,
               0x1e0ff0, 0x1e13fc, 0x1e13f0, 0x1e14f0, 0x1e1518, 0x1e1558, 0x1e15b4, 0x1e15e8);

    // int CMonstorUnit::MoveCheck(float *, float *, int): a move checked against the monsters (the player's, by the
    // cheats' hook too).
    DC_ROUTINE(0x1dc820, "MoveCheck__12CMonstorUnitFPfPfi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dc86c: goto L1dc86c;
        case 0x1dc8bc: goto L1dc8bc;
        case 0x1dc8d4: goto L1dc8d4;
        case 0x1dc8e4: goto L1dc8e4;
        case 0x1dc9dc: goto L1dc9dc;
        case 0x1dc9f4: goto L1dc9f4;
        case 0x1dca1c: goto L1dca1c;
        case 0x1dcb3c: goto L1dcb3c;
        case 0x1dcb4c: goto L1dcb4c;
        case 0x1dcbbc: goto L1dcbbc;
        case 0x1dcbcc: goto L1dcbcc;
        case 0x1dcbe4: goto L1dcbe4;
        case 0x1dcd1c: goto L1dcd1c;
        case 0x1dcd2c: goto L1dcd2c;
        case 0x1dcb94: goto L1dcb94;
        case 0x1dc940: goto L1dc940;
        default: break;
        }
        call.open(0x150, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[6];
        r[19] = r[7];
        r[4].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x121830, 0x1dc86c)) // sceVu0CopyVector
            return;
    L1dc86c:
        f[1] = word(call, call.sp() + 0xb0);
        f[0] = word(call, r[20].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xe0) = f[0];
        f[1] = word(call, r[20].uw[0] + 0x4);
        f[0] = word(call, call.sp() + 0xb4);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        r[16].ud[0] = sx(call.sp() + 0xe4);
        word(call, r[16].uw[0]) = f[0];
        r[30].ud[0] = sx(call.sp() + 0xb8);
        f[1] = word(call, r[30].uw[0]);
        f[0] = word(call, r[20].uw[0] + 0x8);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xe8) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, r[20].uw[0] + 0xc) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[5] = r[20];
        if (call.callGuest(8, 0x121648, 0x1dc8bc)) // sceVu0Normalize
            return;
    L1dc8bc:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x104) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x121830, 0x1dc8d4)) // sceVu0CopyVector
            return;
    L1dc8d4:
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x121830, 0x1dc8e4)) // sceVu0CopyVector
            return;
    L1dc8e4:
        r[6].ud[0] = sx(w.dunStatus);
        r[3].ud[0] = 0x280000;
        r[3].ud[0] = 0x27eb70;
        r[5].ud[0] = sx(call.sp() + 0x130);
        lq(call.ram, r[3].uw[0], &r[4]);
        r[3].ud[0] = unitCharaHitHeights(call.ram).heights45;
        sq(call.ram, r[5].uw[0], &r[4]);
        dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[6].uw[0])));
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        f[1] = word(call, r[3].uw[0] + 0x130);
        r[4].ud[0] = sx(call.sp() + 0x114);
        f[0] = word(call, r[4].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[4].uw[0]) = f[0];
        r[3].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x124) = r[3].uw[0];
        f[20] = word(call, r[4].uw[0]);
        f[21] = word(call, r[16].uw[0]);
        r[16] = {};
        goto L1dcd80;
    L1dc940:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[6].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[17].ud[0] = sx(r[3].uw[0] << 4);
        r[5].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b5c)));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[6].uw[0] << 1);
                r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
                r[18].ud[0] = sx(r[3].uw[0] << 5);
                r[3].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = r[1].ud[0] | 0xd9a0;
                r[23].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[23].uw[0]));
                if (r[3].ud[0] == 0)
                {
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[18].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0xc0);
                    r[25].ud[0] = sx(word(call, r[18].uw[0] + 0xa0));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x1dc9dc))
                        return;
                L1dc9dc:
                    r[4] = r[18];
                    r[5].ud[0] = sx(call.sp() + 0xd0);
                    r[25].ud[0] = sx(word(call, r[18].uw[0] + 0xa0));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x1dc9f4))
                        return;
                L1dc9f4:
                    r[2].ud[0] = 0x3f800000;
                    word(call, call.sp() + 0xd4) = r[2].uw[0];
                    if (r[19].ud[0] != 0)
                    {
                        word(call, call.sp() + 0xc4) = r[2].uw[0];
                        f[21] = r[2].uw[0];
                    }
                    r[4].ud[0] = sx(call.sp() + 0xd0);
                    r[5].ud[0] = sx(call.sp() + 0x120);
                    if (call.callGuest(8, 0x123590, 0x1dca1c)) // DistVector
                        return;
                L1dca1c:
                    r[3].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    f[2] = word(call, r[1].uw[0] - 0x1bec);
                    r[3].ud[0] = 0x40c00000;
                    f[1] = r[3].uw[0];
                    f[1] = bozo::fadd(call.ctx, f[1], f[2]);
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dcd7c;
                    }
                    r[4].ud[0] = 1;
                    f[1] = word(call, call.sp() + 0xc4);
                    r[3].ud[0] = 0x40000000;
                    f[0] = r[3].uw[0];
                    f[0] = bozo::fmul(call.ctx, f[0], f[2]);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[20]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1dca8c;
                    }
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[20]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dca8c;
                    }
                    r[4] = {};
                L1dca8c:
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[21]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1dcab0;
                    }
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[21]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dcab0;
                    }
                    r[4] = {};
                L1dcab0:
                    {
                        const bool c = bozo::ps2f::le(f[0], f[20]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dcad4;
                    }
                    {
                        const bool c = bozo::ps2f::le(f[1], f[21]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1dcad4;
                    }
                    r[4] = {};
                L1dcad4:
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[20]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1dcaf8;
                    }
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[21]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dcaf8;
                    }
                    r[4] = {};
                L1dcaf8:
                    if (r[4].ud[0] != 0)
                        goto L1dcd7c;
                    f[1] = word(call, call.sp() + 0xc0);
                    f[0] = word(call, call.sp() + 0xb0);
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0xf0) = f[0];
                    f[1] = word(call, call.sp() + 0xc8);
                    f[0] = word(call, r[30].uw[0]);
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0xf8) = f[0];
                    word(call, call.sp() + 0xf4) = 0;
                    r[2].ud[0] = 0x3f800000;
                    word(call, call.sp() + 0xfc) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0xf0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x1dcb3c)) // sceVu0Normalize
                        return;
                L1dcb3c:
                    r[4].ud[0] = sx(call.sp() + 0x100);
                    r[5].ud[0] = sx(call.sp() + 0xf0);
                    if (call.callGuest(8, 0x121620, 0x1dcb4c)) // sceVu0InnerProduct
                        return;
                L1dcb4c:
                    f[1] = gpWord(call, -0x7ac4);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1dcd7c;
                    }
                    word(call, r[20].uw[0]) = 0;
                    f[1] = word(call, r[20].uw[0] + 0x4);
                    r[3].ud[0] = 0x40000000;
                    f[0] = r[3].uw[0];
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    word(call, r[20].uw[0] + 0x4) = f[0];
                    word(call, r[20].uw[0] + 0x8) = 0;
                    goto L1dcd8c;
                }
                r[17] = {};
                goto L1dcd6c;
            L1dcb94:
                r[3].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                r[2].ud[0] = sx(r[17].uw[0] << 4);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = r[1].ud[0] | 0xd850;
                r[22].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xc0);
                r[5] = r[22];
                if (call.callGuest(8, 0x121830, 0x1dcbbc)) // sceVu0CopyVector
                    return;
            L1dcbbc:
                r[4].ud[0] = sx(call.sp() + 0xd0);
                r[5] = r[22];
                if (call.callGuest(8, 0x121830, 0x1dcbcc)) // sceVu0CopyVector
                    return;
            L1dcbcc:
                r[2].ud[0] = 0x3f800000;
                word(call, call.sp() + 0xd4) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0xd0);
                r[5].ud[0] = sx(call.sp() + 0x120);
                if (call.callGuest(8, 0x123590, 0x1dcbe4)) // DistVector
                    return;
            L1dcbe4:
                r[4].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                r[3].ud[0] = sx(r[17].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = r[1].ud[0] | 0xd940;
                r[4].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                f[2] = word(call, r[4].uw[0]);
                r[3].ud[0] = 0x40c00000;
                f[1] = r[3].uw[0];
                f[1] = bozo::fadd(call.ctx, f[1], f[2]);
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dcd68;
                }
                if (r[19].ud[0] != 0)
                {
                    r[3].ud[0] = 0x3f800000;
                    word(call, call.sp() + 0xc4) = r[3].uw[0];
                    f[21] = r[3].uw[0];
                }
                r[3].ud[0] = 1;
                f[2] = word(call, call.sp() + 0xc4);
                f[1] = word(call, r[4].uw[0]);
                f[0] = bozo::fsub(call.ctx, f[2], f[1]);
                f[1] = bozo::fadd(call.ctx, f[2], f[1]);
                {
                    const bool c = bozo::ps2f::le(f[0], f[20]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dcc6c;
                }
                {
                    const bool c = bozo::ps2f::lt(f[1], f[20]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dcc6c;
                }
                r[3] = {};
            L1dcc6c:
                {
                    const bool c = bozo::ps2f::le(f[0], f[21]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dcc90;
                }
                {
                    const bool c = bozo::ps2f::lt(f[1], f[21]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dcc90;
                }
                r[3] = {};
            L1dcc90:
                {
                    const bool c = bozo::ps2f::lt(f[0], f[20]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dccb4;
                }
                {
                    const bool c = bozo::ps2f::le(f[1], f[21]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dccb4;
                }
                r[3] = {};
            L1dccb4:
                {
                    const bool c = bozo::ps2f::le(f[0], f[20]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dccd8;
                }
                {
                    const bool c = bozo::ps2f::lt(f[1], f[21]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dccd8;
                }
                r[3] = {};
            L1dccd8:
                if (r[3].ud[0] == 0)
                {
                    f[1] = word(call, call.sp() + 0xc0);
                    f[0] = word(call, call.sp() + 0xb0);
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0xf0) = f[0];
                    f[1] = word(call, call.sp() + 0xc8);
                    f[0] = word(call, r[30].uw[0]);
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0xf8) = f[0];
                    word(call, call.sp() + 0xf4) = 0;
                    r[2].ud[0] = 0x3f800000;
                    word(call, call.sp() + 0xfc) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0xf0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x1dcd1c)) // sceVu0Normalize
                        return;
                L1dcd1c:
                    r[4].ud[0] = sx(call.sp() + 0x100);
                    r[5].ud[0] = sx(call.sp() + 0xf0);
                    if (call.callGuest(8, 0x121620, 0x1dcd2c)) // sceVu0InnerProduct
                        return;
                L1dcd2c:
                    f[1] = gpWord(call, -0x7ac4);
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1dcd68;
                    }
                    word(call, r[20].uw[0]) = 0;
                    f[1] = word(call, r[20].uw[0] + 0x4);
                    r[3].ud[0] = 0x40000000;
                    f[0] = r[3].uw[0];
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    word(call, r[20].uw[0] + 0x4) = f[0];
                    word(call, r[20].uw[0] + 0x8) = 0;
                    goto L1dcd8c;
                }
            L1dcd68:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1dcd6c:
                r[3].ud[0] = sx(word(call, r[23].uw[0]));
                r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1dcb94))
                        return;
                    goto L1dcb94;
                }
            }
        }
    L1dcd7c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dcd80:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc940))
                return;
            goto L1dc940;
        }
    L1dcd8c:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x150, saves);
    }
    DC_RESUMES(0x1dc820, 0x1dc86c, 0x1dc8bc, 0x1dc8d4, 0x1dc8e4, 0x1dc9dc, 0x1dc9f4, 0x1dca1c, 0x1dcb3c, 0x1dcb4c,
               0x1dcbbc, 0x1dcbcc, 0x1dcbe4, 0x1dcd1c, 0x1dcd2c, 0x1dcb94, 0x1dc940);

    // void CMonstorUnit::DrawMonstor(): the monsters drawn.
    DC_ROUTINE(0x1d8cd0, "DrawMonstor__12CMonstorUnitFv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d8d14: goto L1d8d14;
        case 0x1d8d2c: goto L1d8d2c;
        case 0x1d8da8: goto L1d8da8;
        case 0x1d8db4: goto L1d8db4;
        case 0x1d8e1c: goto L1d8e1c;
        case 0x1d8ea8: goto L1d8ea8;
        case 0x1d8ebc: goto L1d8ebc;
        case 0x1d8f14: goto L1d8f14;
        case 0x1d8ec8: goto L1d8ec8;
        case 0x1d8f80: goto L1d8f80;
        case 0x1d8f8c: goto L1d8f8c;
        case 0x1d8ff8: goto L1d8ff8;
        case 0x1d8f98: goto L1d8f98;
        case 0x1d9068: goto L1d9068;
        case 0x1d9014: goto L1d9014;
        case 0x1d90c8: goto L1d90c8;
        case 0x1d9114: goto L1d9114;
        case 0x1d914c: goto L1d914c;
        case 0x1d9198: goto L1d9198;
        case 0x1d9158: goto L1d9158;
        case 0x1d8d38: goto L1d8d38;
        default: break;
        }
        call.open(0x90, saves);
        r[18] = r[4];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x291800;
        r[3].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[4].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x12dd30, 0x1d8d14)) // MGGetAmbient
            return;
    L1d8d14:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        r[6].ud[0] = 0x2a;
        if (call.callGuest(8, 0x133070, 0x1d8d2c)) // CTextureManager::ReloadTexture
            return;
    L1d8d2c:
        r[19] = {};
        goto L1d91d0;
    L1d8d38:
        r[3].ud[0] = sx(r[19].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[16].ud[0] = sx(r[3].uw[0] << 4);
        r[5].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b5c)));
            if (r[3].ud[0] != 0)
            {
                DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]) = r[19].uw[0];
                r[2].ud[0] = 0x3510;
                r[21].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
                r[17].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                r[20].ud[0] = sx(r[17].uw[0] + r[1].uw[0]);
                r[4] = r[20];
                r[5].ud[0] = 0x2a;
                if (call.callGuest(8, 0x138050, 0x1d8da8)) // CCharacter::TextureAnime
                    return;
            L1d8da8:
                r[4] = r[18];
                if (call.callGuest(8, 0x1d83b0, 0x1d8db4)) // CMonstorUnit::PalletSet
                    return;
            L1d8db4:
                r[2].ud[0] = sx(DC_FIELD(CMonstorUnit, stepHeld, call.ram, r[18].uw[0]));
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c28));
                    if (sd(r[2].ud[0]) <= 0)
                        goto L1d8e94;
                }
                r[3].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = r[1].ud[0] | 0x938;
                r[4].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[4].uw[0]));
                word(call, r[4].uw[0]) = r[2].uw[0];
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] + 0x934) = r[2].uw[0];
                r[2].ud[0] = 0xffffffffbf800000ull;
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] + 0x930) = r[2].uw[0];
                r[4] = {};
                goto L1d8e78;
            L1d8e1c:
                r[3].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                r[2].ud[0] = 0x11b0;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[1].uw[0] + 0xf3c));
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = r[1].ud[0] | 0x1ae8;
                    r[5].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[5].uw[0]));
                    word(call, r[5].uw[0]) = r[2].uw[0];
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] + 0x1ae4) = r[2].uw[0];
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    word(call, r[1].uw[0] + 0x1ae0) = r[2].uw[0];
                }
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1d8e78:
                r[2].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
                r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1d8e1c))
                        return;
                    goto L1d8e1c;
                }
            L1d8e94:
                r[4] = r[20];
                r[25].ud[0] = sx(word(call, r[20].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                if (call.callGuest(8, r[25].uw[0], 0x1d8ea8))
                    return;
            L1d8ea8:
                r[4] = r[20];
                r[25].ud[0] = sx(word(call, r[20].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xac));
                if (call.callGuest(8, r[25].uw[0], 0x1d8ebc))
                    return;
            L1d8ebc:
                r[20] = {};
                goto L1d8f18;
            L1d8ec8:
                r[4].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                r[3].ud[0] = 0x11b0;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[20].uw[0], r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[1].uw[0] + 0xf3c));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[20].uw[0] + 0x1);
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                    r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                    if (call.callGuest(8, r[25].uw[0], 0x1d8f14))
                        return;
                }
            L1d8f14:
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L1d8f18:
                r[2].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b7c)));
                r[2].ud[0] = sd(r[20].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1d8ec8))
                        return;
                    goto L1d8ec8;
                }
                r[4].ud[0] = sx(w.dunStatus);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, r[4].uw[0])));
                r[2].ud[0] = 3;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[4].uw[0])));
                    r[2].ud[0] = 0x11;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        if (r[19].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                            r[1].ud[0] = 0x20000;
                            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x274));
                            r[5].ud[0] = 0xf;
                            if (call.callGuest(8, 0x1d9590, 0x1d8f80)) // DrawBee
                                return;
                        }
                    }
                }
            L1d8f80:
                r[4].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x12dd00, 0x1d8f8c)) // MGSetAmbient
                    return;
            L1d8f8c:
                r[17] = {};
                goto L1d8ffc;
            L1d8f98:
                r[3].ud[0] = sx(r[19].uw[0] << 3);
                r[4].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 3);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[5].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                r[3].ud[0] = sx(r[17].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[1].uw[0] + 0x5450));
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[17].uw[0] << 4);
                    r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x50000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    r[4].ud[0] = sx(word(call, r[1].uw[0] + 0x5350));
                    r[1].ud[0] = 0x50000;
                    r[1].ud[0] = r[1].ud[0] | 0x5250;
                    r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[6].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x128d60, 0x1d8ff8)) // CFrame::GetWorldPosition
                        return;
                }
            L1d8ff8:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1d8ffc:
                r[3].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1d8f98))
                        return;
                    goto L1d8f98;
                }
                r[17] = {};
                goto L1d906c;
            L1d9014:
                r[3].ud[0] = 0x350;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[3].uw[0]);
                r[5].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                r[3].ud[0] = sx(r[17].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x59b0));
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[17].uw[0] << 4);
                    r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x60000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x5bb0));
                    r[1].ud[0] = 0x50000;
                    r[1].ud[0] = r[1].ud[0] | 0xa350;
                    r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[6].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x128d60, 0x1d9068)) // CFrame::GetWorldPosition
                        return;
                }
            L1d9068:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1d906c:
                r[3].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1d9014))
                        return;
                    goto L1d9014;
                }
                r[3].ud[0] = sx(r[19].uw[0] << 1);
                r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
                r[17].ud[0] = sx(r[3].uw[0] << 4);
                r[5].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
                r[1].ud[0] = 0x50000;
                r[1].ud[0] = r[1].ud[0] | 0xff74;
                r[20].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                r[4].ud[0] = sx(word(call, r[20].uw[0]));
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[1].ud[0] = 0x60000;
                    r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                    r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x90));
                    r[1].ud[0] = 0x50000;
                    r[1].ud[0] = r[1].ud[0] | 0xff60;
                    r[5].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                    r[6].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x128d60, 0x1d90c8)) // CFrame::GetWorldPosition
                        return;
                L1d90c8:
                    r[3].ud[0] = 2;
                    word(call, r[20].uw[0]) = r[3].uw[0];
                }
                r[5].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = r[1].ud[0] | 0x274;
                r[17].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                r[4].ud[0] = sx(word(call, r[17].uw[0]));
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[1].ud[0] = 0x60000;
                    r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                    r[4].ud[0] = sx(word(call, r[1].uw[0] + 0x270));
                    r[1].ud[0] = 0x60000;
                    r[1].ud[0] = r[1].ud[0] | 0x260;
                    r[5].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                    r[6].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x128d60, 0x1d9114)) // CFrame::GetWorldPosition
                        return;
                L1d9114:
                    r[3].ud[0] = 2;
                    word(call, r[17].uw[0]) = r[3].uw[0];
                }
                r[3].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1b34));
                if (r[4].ud[0] != 0)
                {
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xe4d0;
                    r[5].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    r[6].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x128d60, 0x1d914c)) // CFrame::GetWorldPosition
                        return;
                }
            L1d914c:
                r[16] = {};
                goto L1d919c;
            L1d9158:
                r[5].ud[0] = sx(r[4].uw[0] + r[18].uw[0]);
                r[3].ud[0] = sx(r[16].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x26f0));
                if (r[4].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[16].uw[0] << 4);
                    r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x50000;
                    r[1].ud[0] = r[1].ud[0] | 0xd850;
                    r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[6].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x128d60, 0x1d9198)) // CFrame::GetWorldPosition
                        return;
                L1d9198:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                L1d919c:
                    r[3].ud[0] = sx(r[19].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] << 1);
                    r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
                    r[4].ud[0] = sx(r[3].uw[0] << 5);
                    r[3].ud[0] = sx(r[4].uw[0] + r[18].uw[0]);
                    r[1].ud[0] = 0x60000;
                    r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                    r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x2660));
                    r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                    if (r[3].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1d9158))
                            return;
                        goto L1d9158;
                    }
                }
            }
        }
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
    L1d91d0:
        r[3].ud[0] = sd(r[19].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d8d38))
                return;
            goto L1d8d38;
        }
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1d8cd0, 0x1d8d14, 0x1d8d2c, 0x1d8da8, 0x1d8db4, 0x1d8e1c, 0x1d8ea8, 0x1d8ebc, 0x1d8f14, 0x1d8ec8,
               0x1d8f80, 0x1d8f8c, 0x1d8ff8, 0x1d8f98, 0x1d9068, 0x1d9014, 0x1d90c8, 0x1d9114, 0x1d914c, 0x1d9198,
               0x1d9158, 0x1d8d38);

    // void CMonstorUnit::DrawMapSymbol(float *): the dungeon's monsters drawn on the minimap.
    DC_ROUTINE(0x1d7aa0, "DrawMapSymbol__12CMonstorUnitFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1d7adc: goto L1d7adc;
        case 0x1d7bac: goto L1d7bac;
        case 0x1d7bc4: goto L1d7bc4;
        case 0x1d7bdc: goto L1d7bdc;
        case 0x1d7c04: goto L1d7c04;
        case 0x1d7c18: goto L1d7c18;
        case 0x1d7c44: goto L1d7c44;
        case 0x1d7aec: goto L1d7aec;
        default: break;
        }
        call.open(0x80, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29cf00;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1d7adc)) // CTextureManager::GetTexture
            return;
    L1d7adc:
        r[17] = r[2];
        r[16] = {};
        goto L1d7c48;
    L1d7aec:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[4].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b5c)));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(world().equipMasuisyou);
                if (r[3].ud[0] != 0)
                    goto L1d7b4c;
                r[1].ud[0] = 0x1d50000;
                r[3].ud[0] = sx(world().debugStatus.setting0C);
                if (r[3].ud[0] != 0)
                {
                L1d7b4c:
                    r[4].ud[0] = 1;
                }
                else
                {
                    r[3].ud[0] = 2;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = 1;
                        goto L1d7b74;
                    }
                    r[4] = {};
                }
            L1d7b74:
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = 0x3510;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                    r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                    r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                    if (call.callGuest(8, r[25].uw[0], 0x1d7bac))
                        return;
                L1d7bac:
                    f[1] = gpWord(call, -0x7f80);
                    f[0] = word(call, call.sp() + 0x50);
                    f[20] = bozo::fmul(call.ctx, f[1], f[0]);
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x1d7bc4)) // fptosi
                        return;
                L1d7bc4:
                    f[1] = gpWord(call, -0x7f80);
                    f[0] = word(call, call.sp() + 0x58);
                    f[21] = bozo::fmul(call.ctx, f[1], f[0]);
                    f[12] = f[21];
                    if (call.callGuest(8, 0x1110b0, 0x1d7bdc)) // fptosi
                        return;
                L1d7bdc:
                    r[2].ud[0] = 0x48;
                    word(call, call.sp() + 0x70) = r[2].uw[0];
                    r[2].ud[0] = 0x60;
                    word(call, call.sp() + 0x74) = r[2].uw[0];
                    r[2].ud[0] = 8;
                    word(call, call.sp() + 0x78) = r[2].uw[0];
                    word(call, call.sp() + 0x7c) = r[2].uw[0];
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x1d7c04)) // fptosi
                        return;
                L1d7c04:
                    r[2].ud[0] = sx(r[2].uw[0] + 0x180);
                    word(call, call.sp() + 0x60) = r[2].uw[0];
                    f[12] = f[21];
                    if (call.callGuest(8, 0x1110b0, 0x1d7c18)) // fptosi
                        return;
                L1d7c18:
                    r[2].ud[0] = sx(r[2].uw[0] + 0x44);
                    word(call, call.sp() + 0x64) = r[2].uw[0];
                    r[2].ud[0] = 8;
                    word(call, call.sp() + 0x68) = r[2].uw[0];
                    word(call, call.sp() + 0x6c) = r[2].uw[0];
                    r[4].ud[0] = 0;
                    r[5] = r[17];
                    r[6].ud[0] = sx(call.sp() + 0x60);
                    r[7].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x15c000, 0x1d7c44)) // set2DSprite
                        return;
                }
            }
        }
    L1d7c44:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d7c48:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d7aec))
                return;
            goto L1d7aec;
        }
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1d7aa0, 0x1d7adc, 0x1d7bac, 0x1d7bc4, 0x1d7bdc, 0x1d7c04, 0x1d7c18, 0x1d7c44, 0x1d7aec);

    // CMainItemModel::AllReleasItem(): it calls CMainItemModel::DeleteModel.
    DC_ROUTINE(0x1d4940, "AllReleasItem__14CMainItemModelFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d4990: goto L1d4990;
        case 0x1d4960: goto L1d4960;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L1d4994;
    L1d4960:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x48));
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
        {
        }
        else
        {
            r[4] = r[17];
            r[5] = r[16];
            if (call.callGuest(8, 0x1d4770, 0x1d4990)) // CMainItemModel::DeleteModel
                return;
        }
    L1d4990:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d4994:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d4960))
                return;
            goto L1d4960;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1d4940, 0x1d4990, 0x1d4960);

    // CMainItemModel::SetThrowModel(int, float *, float *): it calls CMainItemModel::GetFreeModelNo, sceVu0CopyVector,
    // CFrame::SetPosition, CFrame::SetRotation.
    DC_ROUTINE(0x1d49c0, "SetThrowModel__14CMainItemModelFiPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d49f8: goto L1d49f8;
        case 0x1d4a24: goto L1d4a24;
        case 0x1d4a50: goto L1d4a50;
        case 0x1d4a6c: goto L1d4a6c;
        default: break;
        }
        call.open(0x70, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        if (call.callGuest(8, 0x1d4590, 0x1d49f8)) // CMainItemModel::GetFreeModelNo
            return;
    L1d49f8:
        r[16] = r[2];
        r[4].ud[0] = 2;
        r[17].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
        word(call, r[3].uw[0] + 0x48) = r[4].uw[0];
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x26d0);
        r[5] = r[18];
        if (call.callGuest(8, 0x121830, 0x1d4a24)) // sceVu0CopyVector
            return;
    L1d4a24:
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] + 0xd0);
        r[4] = r[18];
        r[5] = r[19];
        if (call.callGuest(8, 0x127ee0, 0x1d4a50)) // CFrame::SetPosition
            return;
    L1d4a50:
        f[13] = 0;
        f[14] = f[13];
        r[4] = r[18];
        f[12] = gpWord(call, -0x7f38);
        if (call.callGuest(8, 0x128dc0, 0x1d4a6c)) // CFrame::SetRotation
            return;
    L1d4a6c:
        r[4].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
        word(call, r[4].uw[0] + 0x27d0) = 0;
        r[2].ud[0] = sx(r[20].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x88));
        word(call, r[4].uw[0] + 0x88) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x88));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x30));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        word(call, r[3].uw[0] + 0x30) = r[2].uw[0];
        r[2] = r[16];
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1d49c0, 0x1d49f8, 0x1d4a24, 0x1d4a50, 0x1d4a6c);

    // CMainItemModel::Draw(): it calls CFrame::SearchFrame, CTextureManager::ReloadTexture, sceVu0CopyVector,
    // CFrame::GetRotation, CFrame::SetPosition, CFrame::SetRotation, CFrame::SetReference, MGDraw and others.
    DC_ROUTINE(0x1d4ad0, "Draw__14CMainItemModelFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d4b08: goto L1d4b08;
        case 0x1d4b84: goto L1d4b84;
        case 0x1d4bb0: goto L1d4bb0;
        case 0x1d4bc0: goto L1d4bc0;
        case 0x1d4bdc: goto L1d4bdc;
        case 0x1d4c00: goto L1d4c00;
        case 0x1d4c1c: goto L1d4c1c;
        case 0x1d4c34: goto L1d4c34;
        case 0x1d4c5c: goto L1d4c5c;
        case 0x1d4c88: goto L1d4c88;
        case 0x1d4c98: goto L1d4c98;
        case 0x1d4ca8: goto L1d4ca8;
        case 0x1d4cc4: goto L1d4cc4;
        case 0x1d4ce8: goto L1d4ce8;
        case 0x1d4d00: goto L1d4d00;
        case 0x1d4d18: goto L1d4d18;
        case 0x1d4d40: goto L1d4d40;
        case 0x1d4d58: goto L1d4d58;
        case 0x1d4d84: goto L1d4d84;
        case 0x1d4d94: goto L1d4d94;
        case 0x1d4db0: goto L1d4db0;
        case 0x1d4dd4: goto L1d4dd4;
        case 0x1d4dec: goto L1d4dec;
        case 0x1d4b18: goto L1d4b18;
        default: break;
        }
        call.open(0x80, saves);
        r[19] = r[4];
        r[1].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29ce80;
        if (call.callGuest(8, 0x128700, 0x1d4b08)) // CFrame::SearchFrame
            return;
    L1d4b08:
        r[16] = r[2];
        r[17] = {};
        goto L1d4df0;
    L1d4b18:
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x48));
        if (r[4].ud[0] != 0)
        {
            r[3].ud[0] = sx(0xffffffff);
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 3;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 2;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 1;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            goto L1d4dec;
                        }
                        r[18].ud[0] = sx(r[5].uw[0] + 0x88);
                        r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x88));
                        r[6].ud[0] = sx(r[2].uw[0] + 0x38);
                        r[2].ud[0] = 0x1c70000;
                        r[4].ud[0] = 0x1c75870;
                        r[5].ud[0] = 0;
                        if (call.callGuest(8, 0x133070, 0x1d4b84)) // CTextureManager::ReloadTexture
                            return;
                    L1d4b84:
                        r[2].ud[0] = sx(r[17].uw[0] << 3);
                        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 5);
                        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                        r[20].ud[0] = sx(r[2].uw[0] + 0xd0);
                        r[4].ud[0] = sx(call.sp() + 0x60);
                        r[5].ud[0] = sx(r[20].uw[0] + 0x220);
                        if (call.callGuest(8, 0x121830, 0x1d4bb0)) // sceVu0CopyVector
                            return;
                    L1d4bb0:
                        r[4] = r[20];
                        r[5].ud[0] = sx(call.sp() + 0x70);
                        if (call.callGuest(8, 0x128e30, 0x1d4bc0)) // CFrame::GetRotation
                            return;
                    L1d4bc0:
                        r[2].ud[0] = sx(word(call, r[18].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(word(call, r[2].uw[0]));
                        r[5].ud[0] = sx(call.sp() + 0x60);
                        if (call.callGuest(8, 0x127ee0, 0x1d4bdc)) // CFrame::SetPosition
                            return;
                    L1d4bdc:
                        r[2].ud[0] = sx(word(call, r[18].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(word(call, r[2].uw[0]));
                        f[12] = word(call, call.sp() + 0x70);
                        f[13] = word(call, call.sp() + 0x74);
                        f[14] = word(call, call.sp() + 0x78);
                        if (call.callGuest(8, 0x128dc0, 0x1d4c00)) // CFrame::SetRotation
                            return;
                    L1d4c00:
                        r[2].ud[0] = sx(word(call, r[18].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(word(call, r[2].uw[0]));
                        r[5] = r[16];
                        if (call.callGuest(8, 0x128180, 0x1d4c1c)) // C::SetReference
                            return;
                    L1d4c1c:
                        r[2].ud[0] = sx(word(call, r[18].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(word(call, r[2].uw[0]));
                        if (call.callGuest(8, 0x12ed80, 0x1d4c34)) // MGDraw
                            return;
                    L1d4c34:
                        goto L1d4dec;
                    }
                    r[18].ud[0] = sx(r[5].uw[0] + 0x88);
                    r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x88));
                    r[6].ud[0] = sx(r[2].uw[0] + 0x38);
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = 0;
                    if (call.callGuest(8, 0x133070, 0x1d4c5c)) // CTextureManager::ReloadTexture
                        return;
                L1d4c5c:
                    r[2].ud[0] = sx(r[17].uw[0] << 3);
                    r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 5);
                    r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                    r[20].ud[0] = sx(r[2].uw[0] + 0xd0);
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[5].ud[0] = sx(r[20].uw[0] + 0x220);
                    if (call.callGuest(8, 0x121830, 0x1d4c88)) // sceVu0CopyVector
                        return;
                L1d4c88:
                    r[4] = r[20];
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x128e30, 0x1d4c98)) // CFrame::GetRotation
                        return;
                L1d4c98:
                    r[4] = r[20];
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x127ee0, 0x1d4ca8)) // CFrame::SetPosition
                        return;
                L1d4ca8:
                    r[2].ud[0] = sx(word(call, r[18].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(word(call, r[2].uw[0]));
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x127ee0, 0x1d4cc4)) // CFrame::SetPosition
                        return;
                L1d4cc4:
                    r[2].ud[0] = sx(word(call, r[18].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(word(call, r[2].uw[0]));
                    f[12] = word(call, call.sp() + 0x70);
                    f[13] = word(call, call.sp() + 0x74);
                    f[14] = word(call, call.sp() + 0x78);
                    if (call.callGuest(8, 0x128dc0, 0x1d4ce8)) // CFrame::SetRotation
                        return;
                L1d4ce8:
                    r[2].ud[0] = sx(word(call, r[18].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(word(call, r[2].uw[0]));
                    if (call.callGuest(8, 0x1281a0, 0x1d4d00)) // C::DeleteReference
                        return;
                L1d4d00:
                    r[2].ud[0] = sx(word(call, r[18].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(word(call, r[2].uw[0]));
                    if (call.callGuest(8, 0x12ed80, 0x1d4d18)) // MGDraw
                        return;
                L1d4d18:
                    goto L1d4dec;
                }
                r[18].ud[0] = sx(r[5].uw[0] + 0x88);
                r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x88));
                r[6].ud[0] = sx(r[2].uw[0] + 0x38);
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                if (call.callGuest(8, 0x133070, 0x1d4d40)) // CTextureManager::ReloadTexture
                    return;
            L1d4d40:
                r[2].ud[0] = sx(word(call, r[18].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(word(call, r[2].uw[0]));
                if (call.callGuest(8, 0x1281a0, 0x1d4d58)) // C::DeleteReference
                    return;
            L1d4d58:
                r[2].ud[0] = sx(r[17].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 5);
                r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[20].ud[0] = sx(r[2].uw[0] + 0xd0);
                r[4].ud[0] = sx(call.sp() + 0x60);
                r[5].ud[0] = sx(r[20].uw[0] + 0x220);
                if (call.callGuest(8, 0x121830, 0x1d4d84)) // sceVu0CopyVector
                    return;
            L1d4d84:
                r[4] = r[20];
                r[5].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x128e30, 0x1d4d94)) // CFrame::GetRotation
                    return;
            L1d4d94:
                r[2].ud[0] = sx(word(call, r[18].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(word(call, r[2].uw[0]));
                r[5].ud[0] = sx(call.sp() + 0x60);
                if (call.callGuest(8, 0x127ee0, 0x1d4db0)) // CFrame::SetPosition
                    return;
            L1d4db0:
                r[2].ud[0] = sx(word(call, r[18].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(word(call, r[2].uw[0]));
                f[12] = word(call, call.sp() + 0x70);
                f[13] = word(call, call.sp() + 0x74);
                f[14] = word(call, call.sp() + 0x78);
                if (call.callGuest(8, 0x128dc0, 0x1d4dd4)) // CFrame::SetRotation
                    return;
            L1d4dd4:
                r[2].ud[0] = sx(word(call, r[18].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(word(call, r[2].uw[0]));
                if (call.callGuest(8, 0x12ed80, 0x1d4dec)) // MGDraw
                    return;
            }
        }
    L1d4dec:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1d4df0:
        r[3].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d4b18))
                return;
            goto L1d4b18;
        }
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1d4ad0, 0x1d4b08, 0x1d4b84, 0x1d4bb0, 0x1d4bc0, 0x1d4bdc, 0x1d4c00, 0x1d4c1c, 0x1d4c34, 0x1d4c5c,
               0x1d4c88, 0x1d4c98, 0x1d4ca8, 0x1d4cc4, 0x1d4ce8, 0x1d4d00, 0x1d4d18, 0x1d4d40, 0x1d4d58, 0x1d4d84,
               0x1d4d94, 0x1d4db0, 0x1d4dd4, 0x1d4dec, 0x1d4b18);

    // CShockWave::Step(): it calls sinf.
    DC_ROUTINE(0x1d64e0, "Step__10CShockWaveFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d652c: goto L1d652c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CShockWave, active, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            f[2] = DC_FIELD(CShockWave, phase, call.ram, r[16].uw[0]);
            f[1] = gpWord(call, -0x7f38);
            {
                const bool c = bozo::ps2f::lt(f[2], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1d6554;
            }
            f[0] = DC_FIELD(CShockWave, duration, call.ram, r[16].uw[0]);
            f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
            f[12] = bozo::fadd(call.ctx, f[2], f[0]);
            DC_FIELD(CShockWave, phase, call.ram, r[16].uw[0]) = f[12];
            if (call.callGuest(8, 0x11d8a0, 0x1d652c)) // sinf
                return;
        L1d652c:
            r[3].ud[0] = 0x43200000;
            f[1] = r[3].uw[0];
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            DC_FIELD(CShockWave, alpha, call.ram, r[16].uw[0]) = f[1];
            f[2] = DC_FIELD(CShockWave, baseSize, call.ram, r[16].uw[0]);
            f[1] = DC_FIELD(CShockWave, sizeGrowth, call.ram, r[16].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
            f[0] = bozo::fadd(call.ctx, f[2], f[0]);
            DC_FIELD(CShockWave, size, call.ram, r[16].uw[0]) = f[0];
        L1d6554:
            f[1] = DC_FIELD(CShockWave, phase, call.ram, r[16].uw[0]);
            f[0] = gpWord(call, -0x7f38);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1d65a4;
            }
            f[1] = DC_FIELD(CShockWave, alpha, call.ram, r[16].uw[0]);
            r[3].ud[0] = 0x40a00000;
            f[0] = r[3].uw[0];
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            DC_FIELD(CShockWave, alpha, call.ram, r[16].uw[0]) = f[1];
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1d65a4;
            }
            DC_FIELD(CShockWave, alpha, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(CShockWave, active, call.ram, r[16].uw[0]) = 0;
        }
    L1d65a4:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1d64e0, 0x1d652c);

    // CWeaponEffect::InitSet(CFrame *, char *, char *): it calls CFrame::SearchFrame.
    DC_ROUTINE(0x1d65c0, "InitSet__13CWeaponEffectFP6CFramePcPc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d6600: goto L1d6600;
        case 0x1d6614: goto L1d6614;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[7];
        DC_FIELD(CWeaponEffect, frameB, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CWeaponEffect, frameA, call.ram, r[4].uw[0]) = 0;
        if (r[17].ud[0] != 0)
        {
            r[4] = r[17];
            r[5] = r[6];
            if (call.callGuest(8, 0x128700, 0x1d6600)) // CFrame::SearchFrame
                return;
        L1d6600:
            DC_FIELD(CWeaponEffect, frameA, call.ram, r[18].uw[0]) = r[2].uw[0];
            r[4] = r[17];
            r[5] = r[16];
            if (call.callGuest(8, 0x128700, 0x1d6614)) // CFrame::SearchFrame
                return;
        L1d6614:
            DC_FIELD(CWeaponEffect, frameB, call.ram, r[18].uw[0]) = r[2].uw[0];
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1d65c0, 0x1d6600, 0x1d6614);

    // CWeaponEffect::Set(int, float, float): it calls CFrame::GetWorldPosition.
    DC_ROUTINE(0x1d6640, "Set__13CWeaponEffectFiff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d66b8: goto L1d66b8;
        case 0x1d66e0: goto L1d66e0;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[3].ud[0] = 0x280000;
        r[3].ud[0] = 0x27eb30;
        r[6].ud[0] = sx(call.sp() + 0x20);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[6].uw[0], &r[3]);
        r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, frameA, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
            goto L1d667c;
        r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, frameB, call.ram, r[16].uw[0]));
        if (r[3].ud[0] == 0)
        {
        L1d667c:
        }
        else
        {
            DC_FIELD(CWeaponEffect, holdFrames, call.ram, r[16].uw[0]) = r[5].uw[0];
            DC_FIELD(CWeaponEffect, pairFade, call.ram, r[16].uw[0]) = f[12];
            r[2].ud[0] = 0x437f0000;
            DC_FIELD(CWeaponEffect, fade, call.ram, r[16].uw[0]) = r[2].uw[0];
            DC_FIELD(CWeaponEffect, holdCount, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(CWeaponEffect, fadeFall, call.ram, r[16].uw[0]) = f[13];
            r[2].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(DC_FIELD(CWeaponEffect, frameA, call.ram, r[16].uw[0]));
            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
            if (call.callGuest(8, 0x128d60, 0x1d66b8)) // CFrame::GetWorldPosition
                return;
        L1d66b8:
            r[2].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(DC_FIELD(CWeaponEffect, frameB, call.ram, r[16].uw[0]));
            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
            r[6].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x128d60, 0x1d66e0)) // CFrame::GetWorldPosition
                return;
        L1d66e0:
            r[4].ud[0] = 0x3f800000;
            r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] << 5);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            word(call, r[3].uw[0] + 0x2c) = r[4].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] << 5);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            word(call, r[3].uw[0] + 0x1c) = r[4].uw[0];
            r[4].ud[0] = 0x43000000;
            r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            word(call, r[3].uw[0] + 0x410) = r[4].uw[0];
            r[4].ud[0] = 1;
            r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            word(call, r[3].uw[0] + 0x490) = r[4].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]) = r[3].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[3].ud[0] = sd(r[3].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]) = 0;
            }
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1d6640, 0x1d66b8, 0x1d66e0);

    // CWeaponEffect::Step(): it calls CFrame::GetWorldPosition.
    DC_ROUTINE(0x1d6760, "Step__13CWeaponEffectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d6850: goto L1d6850;
        case 0x1d6878: goto L1d6878;
        case 0x1d68d0: goto L1d68d0;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[3].ud[0] = 0x280000;
        r[3].ud[0] = 0x27eb40;
        r[5].ud[0] = sx(call.sp() + 0x20);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[5].uw[0], &r[3]);
        r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, frameA, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
            goto L1d679c;
        r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, frameB, call.ram, r[16].uw[0]));
        if (r[3].ud[0] == 0)
        {
        L1d679c:
        }
        else
        {
            r[4].ud[0] = sx(DC_FIELD(CWeaponEffect, holdCount, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, holdFrames, call.ram, r[16].uw[0]));
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[4].uw[0] + 0x1);
                DC_FIELD(CWeaponEffect, holdCount, call.ram, r[16].uw[0]) = r[3].uw[0];
            }
            else
            {
                f[1] = DC_FIELD(CWeaponEffect, fadeFall, call.ram, r[16].uw[0]);
                f[0] = DC_FIELD(CWeaponEffect, fade, call.ram, r[16].uw[0]);
                f[1] = bozo::fsub(call.ctx, f[0], f[1]);
                DC_FIELD(CWeaponEffect, fade, call.ram, r[16].uw[0]) = f[1];
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1d67f4;
                }
                DC_FIELD(CWeaponEffect, fade, call.ram, r[16].uw[0]) = 0;
            }
        L1d67f4:
            f[1] = DC_FIELD(CWeaponEffect, fade, call.ram, r[16].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1d68c4;
            }
            r[2].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[2].ud[0] = sd(r[2].ud[0]) < 32 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]) = 0;
            }
            r[2].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 5);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(DC_FIELD(CWeaponEffect, frameA, call.ram, r[16].uw[0]));
            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
            r[6].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x128d60, 0x1d6850)) // CFrame::GetWorldPosition
                return;
        L1d6850:
            r[2].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(DC_FIELD(CWeaponEffect, frameB, call.ram, r[16].uw[0]));
            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
            r[6].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x128d60, 0x1d6878)) // CFrame::GetWorldPosition
                return;
        L1d6878:
            r[4].ud[0] = 0x3f800000;
            r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] << 5);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            word(call, r[3].uw[0] + 0x2c) = r[4].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] << 5);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            word(call, r[3].uw[0] + 0x1c) = r[4].uw[0];
            f[0] = DC_FIELD(CWeaponEffect, fade, call.ram, r[16].uw[0]);
            r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            word(call, r[3].uw[0] + 0x410) = f[0];
            r[4].ud[0] = 1;
            r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, head, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            word(call, r[3].uw[0] + 0x490) = r[4].uw[0];
        L1d68c4:
            r[5] = {};
            goto L1d6918;
        L1d68d0:
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[6].ud[0] = sx(r[4].uw[0] + 0x490);
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x490));
            if (r[3].ud[0] != 0)
            {
                f[1] = DC_FIELD(CWeaponEffect, pairFade, call.ram, r[16].uw[0]);
                f[0] = word(call, r[4].uw[0] + 0x410);
                f[1] = bozo::fsub(call.ctx, f[0], f[1]);
                word(call, r[4].uw[0] + 0x410) = f[1];
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1d6914;
                }
                word(call, r[6].uw[0]) = 0;
            }
        L1d6914:
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1d6918:
            r[3].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d68d0))
                    return;
                goto L1d68d0;
            }
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1d6760, 0x1d6850, 0x1d6878, 0x1d68d0);

    // CWeaponEffect::Draw(): it calls MGSetGsALPHA, MGSetGsZBUF, MGRotTransPers, fptoui, set3DColSprite.
    DC_ROUTINE(0x1d6940, "Draw__13CWeaponEffectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1d69f4: goto L1d69f4;
        case 0x1d6a20: goto L1d6a20;
        case 0x1d6a88: goto L1d6a88;
        case 0x1d6ab4: goto L1d6ab4;
        case 0x1d6ad8: goto L1d6ad8;
        case 0x1d6b04: goto L1d6b04;
        case 0x1d6b20: goto L1d6b20;
        case 0x1d6b30: goto L1d6b30;
        case 0x1d6b48: goto L1d6b48;
        case 0x1d6b58: goto L1d6b58;
        case 0x1d6b8c: goto L1d6b8c;
        case 0x1d6a2c: goto L1d6a2c;
        case 0x1d6ba8: goto L1d6ba8;
        case 0x1d6bb4: goto L1d6bb4;
        default: break;
        }
        call.open(0xc0, saves);
        r[20] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, frameA, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
            goto L1d6978;
        r[3].ud[0] = sx(DC_FIELD(CWeaponEffect, frameB, call.ram, r[20].uw[0]));
        if (r[3].ud[0] == 0)
        {
        L1d6978:
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
            DC_FIELD(GsAlphaReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
            r[3].ud[0] = byte(call, call.sp() + 0xb0);
            r[6].ud[0] = 0 & 0x3;
            r[2].ud[0] = sx(0xfffffffc);
            r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
            byte(call, call.sp() + 0xb0) = static_cast<uint8_t>(r[2].uw[0]);
            r[5].ud[0] = byte(call, call.sp() + 0xb0);
            r[3].ud[0] = 0 + 0x8;
            r[2].ud[0] = sx(0xfffffff3);
            r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0xb0) = static_cast<uint8_t>(r[2].uw[0]);
            r[5].ud[0] = byte(call, call.sp() + 0xb0);
            r[3].ud[0] = sx(r[6].uw[0] << 4);
            r[2].ud[0] = sx(0xffffffcf);
            r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0xb0) = static_cast<uint8_t>(r[2].uw[0]);
            r[5].ud[0] = byte(call, call.sp() + 0xb0);
            r[3].ud[0] = 0 + 0x40;
            r[2].ud[0] = sx(0xffffff3f);
            r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0xb0) = static_cast<uint8_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x12ef90, 0x1d69f4)) // MGSetGsALPHA
                return;
        L1d69f4:
            r[4].ud[0] = sx(call.sp() + 0xb8);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
            DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
            r[5].ud[0] = byte(call, call.sp() + 0xbc);
            r[3].ud[0] = 0 + 0x1;
            r[2].ud[0] = sx(0xfffffffe);
            r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0xbc) = static_cast<uint8_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x12eec0, 0x1d6a20)) // MGSetGsZBUF
                return;
        L1d6a20:
            r[17] = {};
            goto L1d6b90;
        L1d6a2c:
            if (r[17].ud[0] == 0)
            {
                r[16].ud[0] = 0x1f;
            }
            else
            {
                r[16].ud[0] = sx(r[17].uw[0] - 0x1);
            }
            r[19].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x490));
            if (r[2].ud[0] != 0)
            {
                r[18].ud[0] = sx(r[16].uw[0] << 2);
                r[2].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x490));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[16].uw[0] << 5);
                    r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0x70);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                    r[6] = {};
                    if (call.callGuest(8, 0x12e290, 0x1d6a88)) // MGRotTransPers
                        return;
                L1d6a88:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[16].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(call.sp() + 0x80);
                        r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                        r[6] = {};
                        if (call.callGuest(8, 0x12e290, 0x1d6ab4)) // MGRotTransPers
                            return;
                    L1d6ab4:
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[17].uw[0] << 5);
                            r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                            r[4].ud[0] = sx(call.sp() + 0x90);
                            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                            r[6] = {};
                            if (call.callGuest(8, 0x12e290, 0x1d6ad8)) // MGRotTransPers
                                return;
                        L1d6ad8:
                            if (r[2].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(r[17].uw[0] << 1);
                                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                r[2].ud[0] = sx(r[2].uw[0] << 4);
                                r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                                r[4].ud[0] = sx(call.sp() + 0xa0);
                                r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                                r[6] = {};
                                if (call.callGuest(8, 0x12e290, 0x1d6b04)) // MGRotTransPers
                                    return;
                            L1d6b04:
                                if (r[2].ud[0] != 0)
                                {
                                    r[2].ud[0] = sx(r[18].uw[0] + r[20].uw[0]);
                                    r[16].ud[0] = sx(r[2].uw[0] + 0x410);
                                    f[12] = word(call, r[2].uw[0] + 0x410);
                                    if (call.callGuest(8, 0x111140, 0x1d6b20)) // fptoui
                                        return;
                                L1d6b20:
                                    DC_FIELD(CWeaponEffect, color0Alpha, call.ram, r[20].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                                    f[12] = word(call, r[16].uw[0]);
                                    if (call.callGuest(8, 0x111140, 0x1d6b30)) // fptoui
                                        return;
                                L1d6b30:
                                    DC_FIELD(CWeaponEffect, color1Alpha, call.ram, r[20].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                                    r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
                                    r[16].ud[0] = sx(r[2].uw[0] + 0x410);
                                    f[12] = word(call, r[2].uw[0] + 0x410);
                                    if (call.callGuest(8, 0x111140, 0x1d6b48)) // fptoui
                                        return;
                                L1d6b48:
                                    DC_FIELD(CWeaponEffect, color2Alpha, call.ram, r[20].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                                    f[12] = word(call, r[16].uw[0]);
                                    if (call.callGuest(8, 0x111140, 0x1d6b58)) // fptoui
                                        return;
                                L1d6b58:
                                    DC_FIELD(CWeaponEffect, color3Alpha, call.ram, r[20].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                                    r[2].ud[0] = sx(r[20].uw[0] + 0x51c);
                                    dword(call, call.sp()) = r[2].ud[0];
                                    r[4].ud[0] = 0;
                                    r[5].ud[0] = sx(call.sp() + 0x70);
                                    r[6].ud[0] = sx(call.sp() + 0x90);
                                    r[7].ud[0] = sx(call.sp() + 0x80);
                                    r[8].ud[0] = sx(call.sp() + 0xa0);
                                    r[9].ud[0] = sx(r[20].uw[0] + 0x510);
                                    r[10].ud[0] = sx(r[20].uw[0] + 0x518);
                                    r[11].ud[0] = sx(r[20].uw[0] + 0x514);
                                    if (call.callGuest(8, 0x15d1b0, 0x1d6b8c)) // set3DColSprite
                                        return;
                                }
                            }
                        }
                    }
                }
            }
        L1d6b8c:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1d6b90:
            r[2].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d6a2c))
                    return;
                goto L1d6a2c;
            }
            r[4] = {};
            if (call.callGuest(8, 0x12ef90, 0x1d6ba8)) // MGSetGsALPHA
                return;
        L1d6ba8:
            r[4] = {};
            if (call.callGuest(8, 0x12eec0, 0x1d6bb4)) // MGSetGsZBUF
                return;
        }
    L1d6bb4:
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1d6940, 0x1d69f4, 0x1d6a20, 0x1d6a88, 0x1d6ab4, 0x1d6ad8, 0x1d6b04, 0x1d6b20, 0x1d6b30, 0x1d6b48,
               0x1d6b58, 0x1d6b8c, 0x1d6a2c, 0x1d6ba8, 0x1d6bb4);

    // CRandomItem::Draw(): it calls sceVu0CopyVector, sinf, BtSet3DCellModel.
    DC_ROUTINE(0x1d6be0, "Draw__11CRandomItemFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d6c54: goto L1d6c54;
        case 0x1d6c64: goto L1d6c64;
        case 0x1d6cd4: goto L1d6cd4;
        case 0x1d6ce4: goto L1d6ce4;
        case 0x1d6d04: goto L1d6d04;
        case 0x1d6cf4: goto L1d6cf4;
        case 0x1d6d70: goto L1d6d70;
        case 0x1d6c04: goto L1d6c04;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[4];
        r[16] = {};
        goto L1d6d74;
    L1d6c04:
        r[17].ud[0] = sx(r[16].uw[0] << 2);
        r[5].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
        r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x290));
        r[3].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] != r[3].ud[0])
        {
            f[1] = word(call, r[5].uw[0] + 0x210);
            r[3].ud[0] = 0x43480000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1d6d70;
            }
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
            if (call.callGuest(8, 0x121830, 0x1d6c54)) // sceVu0CopyVector
                return;
        L1d6c54:
            r[2].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
            f[12] = word(call, r[2].uw[0] + 0x410);
            if (call.callGuest(8, 0x11d8a0, 0x1d6c64)) // sinf
                return;
        L1d6c64:
            r[2].ud[0] = 0x41000000;
            f[1] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            f[0] = word(call, call.sp() + 0x44);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x44) = f[0];
            r[4].ud[0] = sx(r[17].uw[0] + r[18].uw[0]);
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x310));
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[6].ud[0] = 0x40;
                r[7] = {};
            }
            else
            {
                r[5].ud[0] = sx(word(call, r[4].uw[0] + 0x594));
                r[4].ud[0] = sx(r[5].uw[0] - 0xc3);
                r[1].ud[0] = r[4].ud[0] < 0xc ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[3].ud[0] = 0x29cec0;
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
                        case 0x1d6cd4: goto L1d6cd4;
                        case 0x1d6ce4: goto L1d6ce4;
                        case 0x1d6d04: goto L1d6d04;
                        case 0x1d6cf4: goto L1d6cf4;
                        default: break;
                        }
                        call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                        return;
                    }
                L1d6cd4:
                    r[6] = {};
                    r[7] = {};
                    goto L1d6d0c;
                L1d6ce4:
                    r[6].ud[0] = 0x40;
                    r[7] = r[6];
                    goto L1d6d0c;
                L1d6cf4:
                    r[6] = {};
                    r[7].ud[0] = 0x40;
                }
                else
                {
                L1d6d04:
                    r[6].ud[0] = 0x40;
                    r[7].ud[0] = 0xc0;
                }
            L1d6d0c:
                r[2].ud[0] = sd(r[5].ud[0]) < 81 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < 86 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[6] = {};
                        r[7].ud[0] = 0x80;
                    }
                }
                r[2].ud[0] = sd(r[5].ud[0]) < 111 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < 121 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[6].ud[0] = 0x40;
                        r[7].ud[0] = 0x80;
                    }
                }
            }
            r[2].ud[0] = 0x40600000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[5].ud[0] = sx(DC_FIELD(CRandomItem, freeMapTexture, call.ram, r[18].uw[0]));
            r[8].ud[0] = 0x40;
            r[9] = r[8];
            r[10].ud[0] = 0x80;
            if (call.callGuest(8, 0x1b27f0, 0x1d6d70)) // BtSet3DCellModel
                return;
        }
    L1d6d70:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d6d74:
        r[3].ud[0] = sd(r[16].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d6c04))
                return;
            goto L1d6c04;
        }
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1d6be0, 0x1d6c54, 0x1d6c64, 0x1d6cd4, 0x1d6ce4, 0x1d6d04, 0x1d6cf4, 0x1d6d70, 0x1d6c04);

    // CRandomItem::MapSymbolDraw(): it calls CTextureManager::GetTexture, fptosi, set2DSprite.
    DC_ROUTINE(0x1d6da0, "MapSymbolDraw__11CRandomItemFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d6ddc: goto L1d6ddc;
        case 0x1d6e3c: goto L1d6e3c;
        case 0x1d6e68: goto L1d6e68;
        case 0x1d6eb4: goto L1d6eb4;
        case 0x1d6dec: goto L1d6dec;
        default: break;
        }
        call.open(0x80, saves);
        r[20] = r[4];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29cef0;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1d6ddc)) // CTextureManager::GetTexture
            return;
    L1d6ddc:
        r[16] = r[2];
        r[17] = {};
        goto L1d6eb8;
    L1d6dec:
        r[3].ud[0] = sx(r[17].uw[0] << 2);
        r[7].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
        r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x290));
        r[6].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] != r[6].ud[0])
        {
            r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x310));
            if (r[3].ud[0] == r[6].ud[0])
            {
                r[19].ud[0] = sx(r[17].uw[0] << 4);
                r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
                f[1] = word(call, r[2].uw[0] + 0x10);
                r[2].ud[0] = 0x42a00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                f[0] = gpWord(call, -0x7f80);
                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                if (call.callGuest(8, 0x1110b0, 0x1d6e3c)) // fptosi
                    return;
            L1d6e3c:
                r[18] = r[2];
                r[2].ud[0] = sx(r[19].uw[0] + r[20].uw[0]);
                f[1] = word(call, r[2].uw[0] + 0x18);
                r[2].ud[0] = 0x42a00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                f[0] = gpWord(call, -0x7f80);
                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                if (call.callGuest(8, 0x1110b0, 0x1d6e68)) // fptosi
                    return;
            L1d6e68:
                r[3].ud[0] = 0x50;
                word(call, call.sp() + 0x70) = r[3].uw[0];
                r[3].ud[0] = 0x68;
                word(call, call.sp() + 0x74) = r[3].uw[0];
                r[4].ud[0] = 8;
                word(call, call.sp() + 0x78) = r[4].uw[0];
                word(call, call.sp() + 0x7c) = r[4].uw[0];
                r[3].ud[0] = sx(r[18].uw[0] + 0x184);
                word(call, call.sp() + 0x60) = r[3].uw[0];
                r[2].ud[0] = sx(r[2].uw[0] + 0x48);
                word(call, call.sp() + 0x64) = r[2].uw[0];
                word(call, call.sp() + 0x68) = r[4].uw[0];
                word(call, call.sp() + 0x6c) = r[4].uw[0];
                r[4].ud[0] = 0;
                r[5] = r[16];
                r[6].ud[0] = sx(call.sp() + 0x60);
                r[7].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x15c000, 0x1d6eb4)) // set2DSprite
                    return;
            }
        }
    L1d6eb4:
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1d6eb8:
        r[3].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d6dec))
                return;
            goto L1d6dec;
        }
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1d6da0, 0x1d6ddc, 0x1d6e3c, 0x1d6e68, 0x1d6eb4, 0x1d6dec);

    // CRandomItem::checkEvent(): a leaf (no calls).
    DC_ROUTINE(0x1d6ef0, "checkEvent__11CRandomItemFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1d6efc: goto L1d6efc;
        default: break;
        }
        r[5] = {};
        goto L1d6f28;
    L1d6efc:
        r[2].ud[0] = sx(r[5].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[6].ud[0] = sx(r[2].uw[0] + 0x494);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x494));
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            word(call, r[6].uw[0]) = r[3].uw[0];
        }
        else
        {
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1d6f28:
            r[2].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d6efc))
                    return;
                goto L1d6efc;
            }
            r[2].ud[0] = sx(0xffffffff);
        }
        return;
    }
    DC_RESUMES(0x1d6ef0, 0x1d6efc);

    // CRandomItem::checkErr(): a leaf (no calls).
    DC_ROUTINE(0x1d6f40, "checkErr__11CRandomItemFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1d6f4c: goto L1d6f4c;
        default: break;
        }
        r[3] = {};
        goto L1d6f88;
    L1d6f4c:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] + 0x514);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x514));
        if (sd(r[2].ud[0]) > 0)
        {
            r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 3;
                word(call, r[5].uw[0]) = r[2].uw[0];
                r[2].ud[0] = 1;
                goto L1d6f98;
            }
        }
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1d6f88:
        r[2].ud[0] = sd(r[3].ud[0]) < 32 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d6f4c))
                return;
            goto L1d6f4c;
        }
        r[2] = {};
    L1d6f98:
        return;
    }
    DC_RESUMES(0x1d6f40, 0x1d6f4c);

    // CRandomItem::Set(float *, int, int, int): it calls CRandomItem::CheckID, sceVu0CopyVector.
    DC_ROUTINE(0x1d71f0, "Set__11CRandomItemFPfiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d7230: goto L1d7230;
        case 0x1d7258: goto L1d7258;
        default: break;
        }
        call.open(0x80, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        if (call.callGuest(8, 0x1d72d0, 0x1d7230)) // CRandomItem::CheckID
            return;
    L1d7230:
        r[16] = r[2];
        r[3].ud[0] = sx(0xffffffff);
        if (r[16].ud[0] != r[3].ud[0])
        {
            r[22].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[21].uw[0] + r[22].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x10);
            r[5] = r[20];
            if (call.callGuest(8, 0x121830, 0x1d7258)) // sceVu0CopyVector
                return;
        L1d7258:
            r[4].ud[0] = sx(r[22].uw[0] + r[21].uw[0]);
            f[1] = word(call, r[4].uw[0] + 0x14);
            r[3].ud[0] = 0x3fe00000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[4].uw[0] + 0x14) = f[0];
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
            word(call, r[4].uw[0] + 0x290) = r[19].uw[0];
            word(call, r[4].uw[0] + 0x310) = r[18].uw[0];
            word(call, r[4].uw[0] + 0x594) = r[17].uw[0];
            r[3].ud[0] = sx(0xffffffff);
            word(call, r[4].uw[0] + 0x494) = r[3].uw[0];
            word(call, r[4].uw[0] + 0x390) = 0;
            word(call, r[4].uw[0] + 0x410) = 0;
            word(call, r[4].uw[0] + 0x514) = 0;
        }
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1d71f0, 0x1d7230, 0x1d7258);

    // CRandomItem::CheckID(): a leaf (no calls).
    DC_ROUTINE(0x1d72d0, "CheckID__11CRandomItemFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1d72dc: goto L1d72dc;
        default: break;
        }
        r[2] = {};
        goto L1d7300;
    L1d72dc:
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x290));
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] == r[3].ud[0])
        {
        }
        else
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        L1d7300:
            r[3].ud[0] = sd(r[2].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d72dc))
                    return;
                goto L1d72dc;
            }
            word(call, r[4].uw[0] + 0x490) = 0;
            r[2].ud[0] = sx(0xffffffff);
        }
        return;
    }
    DC_RESUMES(0x1d72d0, 0x1d72dc);

    // CRandomItem::CheckItemNo(int): a leaf (no calls).
    DC_ROUTINE(0x1d7320, "CheckItemNo__11CRandomItemFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1d732c: goto L1d732c;
        default: break;
        }
        r[7] = {};
        goto L1d7360;
    L1d732c:
        r[2].ud[0] = sx(r[7].uw[0] << 2);
        r[6].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x290));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x594));
            if (r[2].ud[0] == r[5].ud[0])
            {
                r[2] = r[5];
                goto L1d7370;
            }
        }
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L1d7360:
        r[2].ud[0] = sd(r[7].ud[0]) < 32 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d732c))
                return;
            goto L1d732c;
        }
        r[2] = {};
    L1d7370:
        return;
    }
    DC_RESUMES(0x1d7320, 0x1d732c);

    // CRandomItem::Step(): it calls SndSePlay.
    DC_ROUTINE(0x1d7380, "Step__11CRandomItemFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d7468: goto L1d7468;
        case 0x1d7480: goto L1d7480;
        case 0x1d73d0: goto L1d73d0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        f[1] = DC_FIELD(CRandomItem, phase, call.ram, r[4].uw[0]);
        f[0] = gpWord(call, -0x7a64);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        DC_FIELD(CRandomItem, phase, call.ram, r[4].uw[0]) = f[0];
        f[1] = gpWord(call, -0x7f50);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L1d73c4;
        }
        f[0] = DC_FIELD(CRandomItem, phase, call.ram, r[17].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        DC_FIELD(CRandomItem, phase, call.ram, r[17].uw[0]) = f[0];
    L1d73c4:
        r[16] = {};
        goto L1d74b4;
    L1d73d0:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[6].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[8].ud[0] = sx(r[6].uw[0] + 0x290);
        r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x290));
        r[5].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] != r[5].ud[0])
        {
            r[7].ud[0] = sx(r[6].uw[0] + 0x390);
            r[4].ud[0] = sx(word(call, r[6].uw[0] + 0x390));
            r[3].ud[0] = 2;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                    goto L1d74b0;
                if (r[4].ud[0] != 0)
                {
                    goto L1d74b0;
                }
                r[4].ud[0] = sx(r[6].uw[0] + 0x410);
                f[1] = word(call, r[6].uw[0] + 0x410);
                f[0] = gpWord(call, -0x7a58);
                f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[6].uw[0] + 0x410) = f[1];
                f[0] = gpWord(call, -0x7f50);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1d74b0;
                }
                word(call, r[7].uw[0]) = r[3].uw[0];
                word(call, r[4].uw[0]) = 0;
                r[2].ud[0] = sx(word(call, r[6].uw[0] + 0x594));
                if (r[2].ud[0] == r[5].ud[0])
                {
                    r[4].ud[0] = 0xdd;
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1d7468)) // SndSePlay
                        return;
                L1d7468:
                    goto L1d74b0;
                }
                r[4].ud[0] = 0xde;
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1d7480)) // SndSePlay
                    return;
            L1d7480:
                goto L1d74b0;
            }
            f[1] = word(call, r[6].uw[0] + 0x410);
            f[0] = gpWord(call, -0x7a58);
            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[6].uw[0] + 0x410) = f[1];
            f[0] = gpWord(call, -0x7a44);
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1d74b0;
            }
            word(call, r[8].uw[0]) = r[5].uw[0];
        }
    L1d74b0:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d74b4:
        r[3].ud[0] = sd(r[16].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d73d0))
                return;
            goto L1d73d0;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1d7380, 0x1d7468, 0x1d7480, 0x1d73d0);

    // CStealItem::Initialize(CFrameVu1 *): a leaf (no calls).
    DC_ROUTINE(0x1d74e0, "Initialize__10CStealItemFP9CFrameVu1", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1d74f0: goto L1d74f0;
        default: break;
        }
        DC_FIELD(CStealItem, model, call.ram, r[4].uw[0]) = r[5].uw[0];
        r[6] = {};
        goto L1d7508;
    L1d74f0:
        r[5].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0] + 0xd0) = r[5].uw[0];
        word(call, r[3].uw[0] + 0xf0) = r[5].uw[0];
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1d7508:
        r[3].ud[0] = sd(r[6].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d74f0))
                return;
            goto L1d74f0;
        }
        return;
    }
    DC_RESUMES(0x1d74e0, 0x1d74f0);

    // CStealItem::Set(float *, int): it calls sceVu0CopyVector.
    DC_ROUTINE(0x1d7520, "Set__10CStealItemFPfi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1d7554: goto L1d7554;
        case 0x1d75ac: goto L1d75ac;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16].ud[0] = sx(0xffffffff);
        r[5] = {};
        goto L1d757c;
    L1d7554:
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0xd0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[16] = r[5];
        }
        else
        {
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1d757c:
            r[3].ud[0] = sd(r[5].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d7554))
                    return;
                goto L1d7554;
            }
        }
        r[3].ud[0] = sx(0xffffffff);
        if (r[16].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(r[2].uw[0] + 0x10);
            r[5] = r[18];
            if (call.callGuest(8, 0x121830, 0x1d75ac)) // sceVu0CopyVector
                return;
        L1d75ac:
            f[0] = word(call, r[18].uw[0] + 0x4);
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            word(call, r[4].uw[0] + 0x90) = f[0];
            word(call, r[4].uw[0] + 0xd0) = 0;
            r[3].ud[0] = 0x3f000000;
            word(call, r[4].uw[0] + 0xb0) = r[3].uw[0];
            word(call, r[4].uw[0] + 0x114) = 0;
            word(call, r[4].uw[0] + 0x134) = r[17].uw[0];
            DC_FIELD(CStealItem, spinAngle, call.ram, r[19].uw[0]) = 0;
        }
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1d7520, 0x1d7554, 0x1d75ac);

    // CStealItem::Step(): it calls sceVu0CopyVector, sinf, sceVu0Normalize, sceVu0ScaleVectorXYZ, DistVector.
    DC_ROUTINE(0x1d7600, "Step__10CStealItemFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d7644: goto L1d7644;
        case 0x1d76f4: goto L1d76f4;
        case 0x1d7788: goto L1d7788;
        case 0x1d779c: goto L1d779c;
        case 0x1d7814: goto L1d7814;
        case 0x1d78b8: goto L1d78b8;
        case 0x1d78cc: goto L1d78cc;
        case 0x1d768c: goto L1d768c;
        default: break;
        }
        call.open(0xc0, saves);
        r[21] = r[4];
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1d7644)) // sceVu0CopyVector
            return;
    L1d7644:
        r[3].ud[0] = 0x41700000;
        r[30].ud[0] = sx(call.sp() + 0xa4);
        word(call, r[30].uw[0]) = r[3].uw[0];
        f[1] = DC_FIELD(CStealItem, spinAngle, call.ram, r[21].uw[0]);
        f[0] = gpWord(call, -0x7a40);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        DC_FIELD(CStealItem, spinAngle, call.ram, r[21].uw[0]) = f[0];
        f[1] = gpWord(call, -0x7a80);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L1d7680;
        }
        f[0] = DC_FIELD(CStealItem, spinAngle, call.ram, r[21].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        DC_FIELD(CStealItem, spinAngle, call.ram, r[21].uw[0]) = f[0];
    L1d7680:
        r[16] = {};
        goto L1d7900;
    L1d768c:
        r[18].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
        r[20].ud[0] = sx(r[4].uw[0] + 0xd0);
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0xd0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 2;
            if (r[5].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 1;
                if (r[5].ud[0] != r[3].ud[0])
                {
                    if (r[5].ud[0] != 0)
                    {
                        goto L1d78fc;
                    }
                    r[23].ud[0] = sx(r[4].uw[0] + 0xb0);
                    f[1] = word(call, r[4].uw[0] + 0xb0);
                    f[0] = gpWord(call, -0x7b40);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, r[4].uw[0] + 0xb0) = f[0];
                    r[17].ud[0] = sx(r[4].uw[0] + 0x114);
                    f[12] = word(call, r[4].uw[0] + 0x114);
                    if (call.callGuest(8, 0x11d8a0, 0x1d76f4)) // sinf
                        return;
                L1d76f4:
                    r[2].ud[0] = 0x41400000;
                    f[1] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                    r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                    f[0] = word(call, r[2].uw[0] + 0x90);
                    f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                    r[2].ud[0] = sx(r[16].uw[0] << 4);
                    r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                    r[22].ud[0] = sx(r[3].uw[0] + 0x14);
                    word(call, r[3].uw[0] + 0x14) = f[0];
                    f[1] = word(call, r[17].uw[0]);
                    f[0] = gpWord(call, -0x7ac0);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, r[17].uw[0]) = f[0];
                    r[18].ud[0] = sx(r[3].uw[0] + 0x10);
                    f[1] = word(call, r[3].uw[0] + 0x10);
                    f[0] = word(call, call.sp() + 0xa0);
                    f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                    word(call, call.sp() + 0xb0) = f[0];
                    f[1] = word(call, r[30].uw[0]);
                    f[0] = word(call, r[3].uw[0] + 0x14);
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    r[2].ud[0] = sx(call.sp() + 0xb4);
                    word(call, r[2].uw[0]) = f[0];
                    r[19].ud[0] = sx(r[3].uw[0] + 0x18);
                    f[1] = word(call, r[3].uw[0] + 0x18);
                    f[0] = word(call, call.sp() + 0xa8);
                    f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                    r[2].ud[0] = sx(call.sp() + 0xb8);
                    word(call, r[2].uw[0]) = f[0];
                    r[2].ud[0] = 0x3f800000;
                    word(call, call.sp() + 0xbc) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0xb0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x1d7788)) // sceVu0Normalize
                        return;
                L1d7788:
                    r[4].ud[0] = sx(call.sp() + 0xb0);
                    r[5] = r[4];
                    f[12] = word(call, r[23].uw[0]);
                    if (call.callGuest(8, 0x122118, 0x1d779c)) // sceVu0ScaleVectorXYZ
                        return;
                L1d779c:
                    f[1] = word(call, r[18].uw[0]);
                    f[0] = word(call, call.sp() + 0xb0);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, r[18].uw[0]) = f[0];
                    f[1] = word(call, r[22].uw[0]);
                    r[3].ud[0] = sx(call.sp() + 0xb4);
                    f[0] = word(call, r[3].uw[0]);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, r[22].uw[0]) = f[0];
                    f[1] = word(call, r[19].uw[0]);
                    r[3].ud[0] = sx(call.sp() + 0xb8);
                    f[0] = word(call, r[3].uw[0]);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, r[19].uw[0]) = f[0];
                    f[1] = word(call, r[17].uw[0]);
                    f[0] = gpWord(call, -0x7f38);
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1d78fc;
                    }
                    r[3].ud[0] = 1;
                    word(call, r[20].uw[0]) = r[3].uw[0];
                    goto L1d78fc;
                }
                r[17].ud[0] = sx(r[16].uw[0] << 4);
                r[2].ud[0] = sx(r[21].uw[0] + r[17].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5].ud[0] = sx(r[2].uw[0] + 0x10);
                if (call.callGuest(8, 0x123590, 0x1d7814)) // DistVector
                    return;
            L1d7814:
                r[3].ud[0] = 0x40a00000;
                f[1] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1d7840;
                }
                r[3].ud[0] = 2;
                word(call, r[20].uw[0]) = r[3].uw[0];
                goto L1d78fc;
            L1d7840:
                r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                r[18].ud[0] = sx(r[2].uw[0] + 0xb0);
                f[1] = word(call, r[2].uw[0] + 0xb0);
                f[0] = gpWord(call, -0x7ab4);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[2].uw[0] + 0xb0) = f[0];
                r[2].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
                r[17].ud[0] = sx(r[2].uw[0] + 0x10);
                f[1] = word(call, r[2].uw[0] + 0x10);
                f[0] = word(call, call.sp() + 0xa0);
                f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                word(call, call.sp() + 0xb0) = f[0];
                r[19].ud[0] = sx(r[2].uw[0] + 0x14);
                f[1] = word(call, r[2].uw[0] + 0x14);
                f[0] = word(call, r[30].uw[0]);
                f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                r[23].ud[0] = sx(call.sp() + 0xb4);
                word(call, r[23].uw[0]) = f[0];
                r[20].ud[0] = sx(r[2].uw[0] + 0x18);
                f[1] = word(call, r[2].uw[0] + 0x18);
                f[0] = word(call, call.sp() + 0xa8);
                f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                r[22].ud[0] = sx(call.sp() + 0xb8);
                word(call, r[22].uw[0]) = f[0];
                r[2].ud[0] = 0x3f800000;
                word(call, call.sp() + 0xbc) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5] = r[4];
                if (call.callGuest(8, 0x121648, 0x1d78b8)) // sceVu0Normalize
                    return;
            L1d78b8:
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5] = r[4];
                f[12] = word(call, r[18].uw[0]);
                if (call.callGuest(8, 0x122118, 0x1d78cc)) // sceVu0ScaleVectorXYZ
                    return;
            L1d78cc:
                f[1] = word(call, r[17].uw[0]);
                f[0] = word(call, call.sp() + 0xb0);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[17].uw[0]) = f[0];
                f[1] = word(call, r[19].uw[0]);
                f[0] = word(call, r[23].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[19].uw[0]) = f[0];
                f[1] = word(call, r[20].uw[0]);
                f[0] = word(call, r[22].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[20].uw[0]) = f[0];
            }
        }
    L1d78fc:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d7900:
        r[3].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d768c))
                return;
            goto L1d768c;
        }
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1d7600, 0x1d7644, 0x1d76f4, 0x1d7788, 0x1d779c, 0x1d7814, 0x1d78b8, 0x1d78cc, 0x1d768c);

    // CStealItem::Draw(): it calls CFrame::SetPosition, CFrame::SetRotation, MGDraw.
    DC_ROUTINE(0x1d7940, "Draw__10CStealItemFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d7990: goto L1d7990;
        case 0x1d79ac: goto L1d79ac;
        case 0x1d79b8: goto L1d79b8;
        case 0x1d7960: goto L1d7960;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = {};
        goto L1d79bc;
    L1d7960:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0] + 0xd0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(DC_FIELD(CStealItem, model, call.ram, r[17].uw[0]));
            r[5].ud[0] = sx(r[2].uw[0] + 0x10);
            if (call.callGuest(8, 0x127ee0, 0x1d7990)) // CFrame::SetPosition
                return;
        L1d7990:
            f[13] = 0;
            f[14] = f[13];
            r[4].ud[0] = sx(DC_FIELD(CStealItem, model, call.ram, r[17].uw[0]));
            f[12] = DC_FIELD(CStealItem, spinAngle, call.ram, r[17].uw[0]);
            if (call.callGuest(8, 0x128dc0, 0x1d79ac)) // CFrame::SetRotation
                return;
        L1d79ac:
            r[4].ud[0] = sx(DC_FIELD(CStealItem, model, call.ram, r[17].uw[0]));
            if (call.callGuest(8, 0x12ed80, 0x1d79b8)) // MGDraw
                return;
        }
    L1d79b8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d79bc:
        r[3].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d7960))
                return;
            goto L1d7960;
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1d7940, 0x1d7990, 0x1d79ac, 0x1d79b8, 0x1d7960);

    // CStealItem::checkEvent(): a leaf (no calls).
    DC_ROUTINE(0x1d79e0, "checkEvent__10CStealItemFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1d79ec: goto L1d79ec;
        default: break;
        }
        r[6] = {};
        goto L1d7a28;
    L1d79ec:
        r[2].ud[0] = sx(r[6].uw[0] << 2);
        r[5].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[8].ud[0] = sx(r[5].uw[0] + 0xd0);
        r[7].ud[0] = sx(word(call, r[5].uw[0] + 0xd0));
        r[3].ud[0] = sx(0xffffffff);
        if (r[7].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = 2;
            if (r[7].ud[0] == r[2].ud[0])
            {
                word(call, r[8].uw[0]) = r[3].uw[0];
                r[2].ud[0] = sx(word(call, r[5].uw[0] + 0x134));
                goto L1d7a38;
            }
        }
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1d7a28:
        r[2].ud[0] = sd(r[6].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d79ec))
                return;
            goto L1d79ec;
        }
        r[2].ud[0] = sx(0xffffffff);
    L1d7a38:
        return;
    }
    DC_RESUMES(0x1d79e0, 0x1d79ec);

    // CMonstorUnit::GetMonstorNum(): a leaf (no calls).
    DC_ROUTINE(0x1d7a40, "GetMonstorNum__12CMonstorUnitFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1d7a50: goto L1d7a50;
        default: break;
        }
        r[2] = {};
        r[6] = {};
        goto L1d7a88;
    L1d7a50:
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
        r[3].ud[0] = sx(0xffffffff);
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        }
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1d7a88:
        r[3].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d7a50))
                return;
            goto L1d7a50;
        }
        return;
    }
    DC_RESUMES(0x1d7a40, 0x1d7a50);

    // CMonstorUnit::CheckEventFlag2(): a leaf (no calls).
    DC_ROUTINE(0x1d7f30, "CheckEventFlag2__12CMonstorUnitFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1d7f3c: goto L1d7f3c;
        default: break;
        }
        r[6] = {};
        goto L1d7fa0;
    L1d7f3c:
        r[2].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[5].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xe4c8;
            r[3].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
            if (r[2].ud[0] != 0)
            {
                half(call, r[3].uw[0]) = static_cast<uint16_t>(0);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b3a)));
                goto L1d7fb0;
            }
        }
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1d7fa0:
        r[2].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d7f3c))
                return;
            goto L1d7f3c;
        }
        r[2].ud[0] = sx(0xffffffff);
    L1d7fb0:
        return;
    }
    DC_RESUMES(0x1d7f30, 0x1d7f3c);

    // CMonstorUnit::ArrangementPos(CDungeonMap *, int, int, int): it calls SearchiDoPutArea,
    // CDungeonMap::CheckTreasureBox, CDungeonMap::CheckAtra, CDungeonMap::CheckTrapCircle, DistVector, rand, fptosi,
    // CMonstorUnit::SetupViewMonstor and others.
    DC_ROUTINE(0x1d7fc0, "ArrangementPos__12CMonstorUnitFP11CDungeonMapiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d8008: goto L1d8008;
        case 0x1d807c: goto L1d807c;
        case 0x1d8094: goto L1d8094;
        case 0x1d80b4: goto L1d80b4;
        case 0x1d80d4: goto L1d80d4;
        case 0x1d8148: goto L1d8148;
        case 0x1d8158: goto L1d8158;
        case 0x1d80ec: goto L1d80ec;
        case 0x1d81fc: goto L1d81fc;
        case 0x1d820c: goto L1d820c;
        case 0x1d81a0: goto L1d81a0;
        case 0x1d8260: goto L1d8260;
        case 0x1d8290: goto L1d8290;
        case 0x1d82fc: goto L1d82fc;
        case 0x1d8040: goto L1d8040;
        case 0x1d8030: goto L1d8030;
        case 0x1d8324: goto L1d8324;
        default: break;
        }
        call.open(0xf0, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[30] = r[6];
        r[23] = r[7];
        r[3] = {};
        goto L1d8018;
    L1d8008:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0xc0) = 0;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1d8018:
        r[2].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d8008))
                return;
            goto L1d8008;
        }
        r[20] = {};
        goto L1d830c;
    L1d8030:
        r[18] = {};
        r[19] = {};
        goto L1d8300;
    L1d8040:
        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        r[2].ud[0] = 0xfde8;
        r[2].ud[0] = sd(r[19].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[18].ud[0] = 1;
        }
        r[4].ud[0] = sx(r[16].uw[0] + 0x1c58);
        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
        r[5] = {};
        r[6] = {};
        r[7].ud[0] = 0x14;
        r[8] = r[7];
        r[9].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1c03c0, 0x1d807c)) // SearchiDoPutArea
            return;
    L1d807c:
        r[2].ud[0] = 0x41a00000;
        f[12] = r[2].uw[0];
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1c7ee0, 0x1d8094)) // CDungeonMap::CheckTreasureBox
            return;
    L1d8094:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x41a00000;
            f[12] = r[2].uw[0];
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x1c7fa0, 0x1d80b4)) // CDungeonMap::CheckAtra
                return;
        L1d80b4:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x41a00000;
                f[12] = r[2].uw[0];
                r[4] = r[16];
                r[5].ud[0] = sx(call.sp() + 0xa0);
                if (call.callGuest(8, 0x1c79f0, 0x1d80d4)) // CDungeonMap::CheckTrapCircle
                    return;
            L1d80d4:
                if (r[2].ud[0] == 0)
                {
                    r[21] = {};
                    r[22] = {};
                    goto L1d817c;
                L1d80ec:
                    r[2].ud[0] = sx(r[22].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[2].uw[0]);
                        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[5].ud[0] = sx(call.sp() + 0xb0);
                        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1d8148))
                            return;
                    L1d8148:
                        r[4].ud[0] = sx(call.sp() + 0xb0);
                        r[5].ud[0] = sx(call.sp() + 0xa0);
                        if (call.callGuest(8, 0x123590, 0x1d8158)) // DistVector
                            return;
                    L1d8158:
                        r[2].ud[0] = 0x41c80000;
                        f[1] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::le(f[0], f[1]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1d8178;
                        }
                        r[21].ud[0] = 1;
                    }
                L1d8178:
                    r[22].ud[0] = sx(r[22].uw[0] + 0x1);
                L1d817c:
                    r[2].ud[0] = sd(r[22].ud[0]) < 16 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x1d80ec))
                            return;
                        goto L1d80ec;
                    }
                    if (r[21].ud[0] == 0)
                    {
                        r[21] = {};
                        r[22] = {};
                        goto L1d8230;
                    L1d81a0:
                        r[2].ud[0] = sx(r[22].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x3510;
                            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0xb0);
                            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                            if (call.callGuest(8, r[25].uw[0], 0x1d81fc))
                                return;
                        L1d81fc:
                            r[4].ud[0] = sx(call.sp() + 0xb0);
                            r[5].ud[0] = sx(call.sp() + 0xa0);
                            if (call.callGuest(8, 0x123590, 0x1d820c)) // DistVector
                                return;
                        L1d820c:
                            r[2].ud[0] = 0x43f00000;
                            f[1] = r[2].uw[0];
                            {
                                const bool c = bozo::ps2f::le(f[0], f[1]);
                                call.leaveCondition(c);
                                if (!c)
                                    goto L1d822c;
                            }
                            r[21].ud[0] = sx(r[21].uw[0] + 0x1);
                        }
                    L1d822c:
                        r[22].ud[0] = sx(r[22].uw[0] + 0x1);
                    L1d8230:
                        r[2].ud[0] = sd(r[22].ud[0]) < 16 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1d81a0))
                                return;
                            goto L1d81a0;
                        }
                        r[1].ud[0] = sd(r[21].ud[0]) < 3 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2] = r[23];
                            r[3].ud[0] = sx(0xffffffff);
                            if (r[23].ud[0] == r[3].ud[0])
                            {
                                if (call.callGuest(8, 0x1046f8, 0x1d8260)) // rand
                                    return;
                            L1d8260:
                                f[0] = r[2].uw[0];
                                f[1] = bozo::ps2f::fromInt(f[0]);
                                f[0] = DC_FIELD(CMonstorUnit, baseModelCount, call.ram, r[17].uw[0]);
                                f[0] = bozo::ps2f::fromInt(f[0]);
                                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                                r[2].ud[0] = 0x4f000000;
                                f[0] = r[2].uw[0];
                                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                                if (call.callGuest(8, 0x1110b0, 0x1d8290)) // fptosi
                                    return;
                            L1d8290:
                                r[5].ud[0] = sx(r[2].uw[0] << 2);
                                r[3].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                                r[3].ud[0] = sx(r[3].uw[0] << 3);
                                r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                                r[3].ud[0] = sx(r[3].uw[0] << 2);
                                r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                                r[1].ud[0] = 0x20000;
                                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x2158)));
                                if (r[4].ud[0] != 0)
                                {
                                    r[3].ud[0] = 3;
                                    if (r[4].ud[0] != r[3].ud[0])
                                    {
                                        r[3].ud[0] = sx(r[5].uw[0] + call.sp());
                                        r[4].ud[0] = sx(r[3].uw[0] + 0xc0);
                                        r[3].ud[0] = sx(word(call, r[4].uw[0]));
                                        if (r[3].ud[0] != 0)
                                            goto L1d8300;
                                        r[3].ud[0] = 1;
                                        word(call, r[4].uw[0]) = r[3].uw[0];
                                    }
                                }
                            }
                            r[4] = r[17];
                            r[5] = r[2];
                            r[6].ud[0] = sx(call.sp() + 0xa0);
                            r[7].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x1e02b0, 0x1d82fc)) // CMonstorUnit::SetupViewMonstor
                                return;
                        L1d82fc:
                            r[18].ud[0] = 1;
                        }
                    }
                }
            }
        }
    L1d8300:
        if (r[18].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x1d8040))
                return;
            goto L1d8040;
        }
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
    L1d830c:
        r[2].ud[0] = sd(r[20].ud[0]) < sd(r[30].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d8030))
                return;
            goto L1d8030;
        }
        r[4] = r[17];
        if (call.callGuest(8, 0x1d7c80, 0x1d8324)) // CMonstorUnit::SetKey
            return;
    L1d8324:
        goto out;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x1d7fc0, 0x1d8008, 0x1d807c, 0x1d8094, 0x1d80b4, 0x1d80d4, 0x1d8148, 0x1d8158, 0x1d80ec, 0x1d81fc,
               0x1d820c, 0x1d81a0, 0x1d8260, 0x1d8290, 0x1d82fc, 0x1d8040, 0x1d8030, 0x1d8324);

    // CMonstorUnit::AllBin2(): a leaf (no calls).
    DC_ROUTINE(0x1d8360, "AllBin2__12CMonstorUnitFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1d836c: goto L1d836c;
        default: break;
        }
        r[7] = {};
        goto L1d8398;
    L1d836c:
        r[6].ud[0] = 0x12c;
        r[3].ud[0] = sx(r[7].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1c20) = r[6].uw[0];
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L1d8398:
        r[3].ud[0] = sd(r[7].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d836c))
                return;
            goto L1d836c;
        }
        return;
    }
    DC_RESUMES(0x1d8360, 0x1d836c);

    // CMonstorUnit::PalletSet(): it calls MGGetAmbient, MGSetAmbient.
    DC_ROUTINE(0x1d83b0, "PalletSet__12CMonstorUnitFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d83cc: goto L1d83cc;
        case 0x1d855c: goto L1d855c;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x12dd30, 0x1d83cc)) // MGGetAmbient
            return;
    L1d83cc:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1acc));
        if (sd(r[2].ud[0]) > 0)
        {
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1af0);
            word(call, call.sp() + 0x20) = f[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1aec);
            word(call, call.sp() + 0x24) = f[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1ae8);
            word(call, call.sp() + 0x28) = f[0];
        }
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[0] = word(call, r[1].uw[0] - 0x1b10);
        word(call, call.sp() + 0x2c) = f[0];
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1ad0));
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1ae0);
            word(call, call.sp() + 0x20) = f[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1adc);
            word(call, call.sp() + 0x24) = f[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1ad8);
            word(call, call.sp() + 0x28) = f[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1ad0) = 0;
        }
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x12dd00, 0x1d855c)) // MGSetAmbient
            return;
    L1d855c:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1d83b0, 0x1d83cc, 0x1d855c);

    // CMonstorUnit::PalletStep(): it calls MGGetAmbient, sceVu0CopyVector.
    DC_ROUTINE(0x1d8570, "PalletStep__12CMonstorUnitFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d8710: goto L1d8710;
        case 0x1d8744: goto L1d8744;
        case 0x1d88fc: goto L1d88fc;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe4f8;
        r[4].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[1].uw[0] - 0x1b0c);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1b10);
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1b10) = f[0];
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xe4f0;
            r[2].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[2].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1d8624;
            }
            word(call, r[2].uw[0]) = 0;
        L1d8624:
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xe4f0;
            r[3].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[3].uw[0]);
            r[2].ud[0] = 0x43000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1d8680;
            }
            word(call, r[3].uw[0]) = r[2].uw[0];
        }
        else
        {
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
            word(call, r[4].uw[0]) = r[2].uw[0];
        }
    L1d8680:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b5e)));
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b60) = static_cast<uint16_t>(r[2].uw[0]);
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x1b10);
        r[2].ud[0] = 0x42000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1d8704;
        }
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b60) = static_cast<uint16_t>(0);
    L1d8704:
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x12dd30, 0x1d8710)) // MGGetAmbient
            return;
    L1d8710:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe510;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x121830, 0x1d8744)) // sceVu0CopyVector
            return;
    L1d8744:
        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1acc));
        if (sd(r[3].ud[0]) > 0)
        {
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[1].uw[0] - 0x1ac8);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1ac4);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1ac4) = f[0];
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1ac8);
            f[1] = 0;
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L1d8854;
            }
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xe53c;
            r[4].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[4].uw[0]);
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1d88f0;
            }
            word(call, r[4].uw[0]) = r[3].uw[0];
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[3].ud[0] = 0xffffffffbf800000ull;
            f[1] = r[3].uw[0];
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1ac8);
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1ac8) = f[0];
            goto L1d88f0;
        L1d8854:
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xe53c;
            r[3].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[3].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1d88f0;
            }
            word(call, r[3].uw[0]) = 0;
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[3].ud[0] = 0xffffffffbf800000ull;
            f[1] = r[3].uw[0];
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1ac8);
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1ac8) = f[0];
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1acc));
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1acc) = r[3].uw[0];
        L1d88f0:
            r[6] = {};
            goto L1d8968;
        L1d88fc:
            r[7].ud[0] = sx(r[6].uw[0] << 2);
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[5].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[4].ud[0] = sx(r[7].uw[0] + r[5].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[1].uw[0] - 0x1b00);
            r[3].ud[0] = sx(r[7].uw[0] + call.sp());
            f[0] = word(call, r[3].uw[0] + 0x20);
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1ac4);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1af0);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            word(call, r[1].uw[0] - 0x1af0) = f[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1d8968:
            r[3].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d88fc))
                    return;
                goto L1d88fc;
            }
        }
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1d8570, 0x1d8710, 0x1d8744, 0x1d88fc);

    // CMonstorUnit::SoundCheck(): it calls SndSeSeqPlayStop, SndGetVolPan, SndSetSeVolf, SndSetSePanf, SndSePlay.
    DC_ROUTINE(0x1d8990, "SoundCheck__12CMonstorUnitFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1d89e4: goto L1d89e4;
        case 0x1d8abc: goto L1d8abc;
        case 0x1d8ad8: goto L1d8ad8;
        case 0x1d8b08: goto L1d8b08;
        case 0x1d8b38: goto L1d8b38;
        case 0x1d8be4: goto L1d8be4;
        case 0x1d8c00: goto L1d8c00;
        case 0x1d8c34: goto L1d8c34;
        case 0x1d8c68: goto L1d8c68;
        case 0x1d8b44: goto L1d8b44;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1d89e4))
            return;
    L1d89e4:
        r[5].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[3].ud[0] = 0x3510;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        f[20] = word(call, r[1].uw[0] - 0x40);
        r[3].ud[0] = 0x42480000;
        f[21] = r[3].uw[0];
        r[3].ud[0] = 0x43fa0000;
        f[22] = r[3].uw[0];
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1bf0)));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0x43af0000;
            f[21] = r[3].uw[0];
            r[3].ud[0] = 0x447a0000;
            f[22] = r[3].uw[0];
        }
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        f[0] = word(call, r[1].uw[0] - 0x10b0);
        {
            const bool c = bozo::ps2f::le(f[0], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L1d8b38;
        }
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        f[0] = word(call, r[1].uw[0] - 0x10ac);
        {
            const bool c = bozo::ps2f::le(f[0], f[20]);
            call.leaveCondition(c);
            if (c)
                goto L1d8b38;
        }
        r[6].ud[0] = sx(r[5].uw[0] << 1);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x10a4));
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x10a8));
        if (call.callGuest(8, 0x15af20, 0x1d8abc)) // SndSeSeqPlayStop
            return;
    L1d8abc:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x64);
        r[6].ud[0] = sx(call.sp() + 0x50);
        f[12] = f[21];
        f[13] = f[22];
        if (call.callGuest(8, 0x15ac00, 0x1d8ad8)) // SndGetVolPan
            return;
    L1d8ad8:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] << 1);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x10a4));
        f[12] = word(call, call.sp() + 0x60);
        if (call.callGuest(8, 0x15aab0, 0x1d8b08)) // SndSetSeVolf
            return;
    L1d8b08:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] << 1);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x10a4));
        f[12] = word(call, call.sp() + 0x64);
        if (call.callGuest(8, 0x15ab10, 0x1d8b38)) // SndSetSePanf
            return;
    L1d8b38:
        r[16] = {};
        goto L1d8c94;
    L1d8b44:
        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[17].ud[0] = sx(r[16].uw[0] << 2);
        r[6].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x50000;
        r[1].ud[0] = r[1].ud[0] | 0xef10;
        r[4].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        if (sd(r[3].ud[0]) > 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            word(call, r[4].uw[0]) = r[3].uw[0];
        }
        else
        {
            r[1].ud[0] = 0x60000;
            r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
            r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1130));
            r[5].ud[0] = sx(0xffffffff);
            if (r[4].ud[0] != r[5].ud[0])
            {
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                f[0] = word(call, r[1].uw[0] - 0x11b0);
                {
                    const bool c = bozo::ps2f::le(f[0], f[20]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1d8c90;
                }
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
                f[0] = word(call, r[1].uw[0] - 0x1170);
                {
                    const bool c = bozo::ps2f::le(f[0], f[20]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1d8c90;
                }
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1d8be4)) // SndSePlay
                    return;
            L1d8be4:
                r[4].ud[0] = sx(call.sp() + 0x68);
                r[5].ud[0] = sx(call.sp() + 0x6c);
                r[6].ud[0] = sx(call.sp() + 0x50);
                f[12] = f[21];
                f[13] = f[22];
                if (call.callGuest(8, 0x15ac00, 0x1d8c00)) // SndGetVolPan
                    return;
            L1d8c00:
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1130));
                f[12] = word(call, call.sp() + 0x68);
                r[5] = {};
                if (call.callGuest(8, 0x15aab0, 0x1d8c34)) // SndSetSeVolf
                    return;
            L1d8c34:
                r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1130));
                f[12] = word(call, call.sp() + 0x6c);
                r[5] = {};
                if (call.callGuest(8, 0x15ab10, 0x1d8c68)) // SndSetSePanf
                    return;
            L1d8c68:
                r[5].ud[0] = 0xa;
                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
                r[3].ud[0] = sx(r[4].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
                r[1].ud[0] = 0x60000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x10f0) = r[5].uw[0];
            }
        }
    L1d8c90:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d8c94:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d8b44))
                return;
            goto L1d8b44;
        }
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1d8990, 0x1d89e4, 0x1d8abc, 0x1d8ad8, 0x1d8b08, 0x1d8b38, 0x1d8be4, 0x1d8c00, 0x1d8c34, 0x1d8c68,
               0x1d8b44);

    // set3DCellModel(float *, char *, float, int, int, int, int): it calls CTextureManager::GetTexture,
    // MGRotTransPers3DSprite, set3DSprite.
    DC_ROUTINE(0x1d92f0, "set3DCellModel__FPfPcfiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1d9340: goto L1d9340;
        case 0x1d9378: goto L1d9378;
        case 0x1d93ec: goto L1d93ec;
        default: break;
        }
        call.open(0xd0, saves);
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        f[20] = f[12];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1d9340)) // CTextureManager::GetTexture
            return;
    L1d9340:
        r[16] = r[2];
        r[2].ud[0] = 0x3f800000;
        word(call, r[21].uw[0] + 0xc) = r[2].uw[0];
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[13] = bozo::fdiv(call.ctx, f[20], f[0]);
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6] = r[21];
        f[12] = f[20];
        r[7] = {};
        if (call.callGuest(8, 0x12e740, 0x1d9378)) // MGRotTransPers3DSprite
            return;
    L1d9378:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
            word(call, call.sp() + 0x90) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x84));
            word(call, call.sp() + 0x94) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x88));
            word(call, call.sp() + 0x98) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x80));
            word(call, call.sp() + 0xa0) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xb4));
            word(call, call.sp() + 0xa4) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xb8));
            word(call, call.sp() + 0xa8) = r[2].uw[0];
            word(call, call.sp() + 0xc0) = r[20].uw[0];
            word(call, call.sp() + 0xc4) = r[19].uw[0];
            word(call, call.sp() + 0xc8) = r[18].uw[0];
            word(call, call.sp() + 0xcc) = r[17].uw[0];
            r[4].ud[0] = 0;
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0xc0);
            r[7].ud[0] = sx(call.sp() + 0x80);
            r[8].ud[0] = sx(call.sp() + 0x90);
            r[9].ud[0] = sx(call.sp() + 0xa0);
            r[10].ud[0] = sx(call.sp() + 0xb0);
            r[11].ud[0] = 0x80;
            if (call.callGuest(8, 0x15d470, 0x1d93ec)) // set3DSprite
                return;
        }
    L1d93ec:
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1d92f0, 0x1d9340, 0x1d9378, 0x1d93ec);

    // InitBee(CFrame *, int): it calls CFrame::GetFrameNum, printf, rand, fptosi.
    DC_ROUTINE(0x1d9420, "InitBee__FP6CFramei", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d944c: goto L1d944c;
        case 0x1d9464: goto L1d9464;
        case 0x1d9478: goto L1d9478;
        case 0x1d94c0: goto L1d94c0;
        case 0x1d94f4: goto L1d94f4;
        case 0x1d9470: goto L1d9470;
        case 0x1d9524: goto L1d9524;
        case 0x1d9560: goto L1d9560;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[19] = r[5];
        if (call.callGuest(8, 0x128020, 0x1d944c)) // C::GetFrameNum
            return;
    L1d944c:
        r[16] = r[2];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29cf40;
        r[5] = r[16];
        if (call.callGuest(8, 0x104698, 0x1d9464)) // printf
            return;
    L1d9464:
        r[17] = {};
        goto L1d9508;
    L1d9470:
        if (call.callGuest(8, 0x1046f8, 0x1d9478)) // rand
            return;
    L1d9478:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40c00000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[18].ud[0] = sx(r[17].uw[0] << 3);
        r[2].ud[0] = 0x1d80000;
        r[2].ud[0] = 0x1d87384;
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        word(call, r[2].uw[0]) = f[0];
        if (call.callGuest(8, 0x1046f8, 0x1d94c0)) // rand
            return;
    L1d94c0:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1d94f4)) // fptosi
            return;
    L1d94f4:
        r[3].ud[0] = 0x1d80000;
        r[3].ud[0] = 0x1d87380;
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[3].uw[0]) = r[2].uw[0];
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1d9508:
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[19].uw[0]);
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d9470))
                return;
            goto L1d9470;
        }
        r[17] = {};
        goto L1d9544;
    L1d9524:
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        half(call, r[2].uw[0] + 0xb0) = static_cast<uint16_t>(0);
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1d9544:
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d9524))
                return;
            goto L1d9524;
        }
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29cf50;
        if (call.callGuest(8, 0x104698, 0x1d9560)) // printf
            return;
    L1d9560:
        goto out;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1d9420, 0x1d944c, 0x1d9464, 0x1d9478, 0x1d94c0, 0x1d94f4, 0x1d9470, 0x1d9524, 0x1d9560);

    // DrawBee(CFrame *, int): it calls CFrame::GetFrameNum, MGSetGsZBUF, setAlphaFlag, CFrame::GetLWMatrix,
    // sceVu0InterVectorXYZ, fptosi, set3DCellModel, MGSetGsALPHA.
    DC_ROUTINE(0x1d9590, "DrawBee__FP6CFramei", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1d95c8: goto L1d95c8;
        case 0x1d95f8: goto L1d95f8;
        case 0x1d9674: goto L1d9674;
        case 0x1d96ac: goto L1d96ac;
        case 0x1d96bc: goto L1d96bc;
        case 0x1d9704: goto L1d9704;
        case 0x1d9728: goto L1d9728;
        case 0x1d9764: goto L1d9764;
        case 0x1d96c8: goto L1d96c8;
        case 0x1d9684: goto L1d9684;
        case 0x1d97c4: goto L1d97c4;
        case 0x1d97d0: goto L1d97d0;
        default: break;
        }
        call.open(0x130, saves);
        r[22] = r[4];
        r[21] = r[5];
        if (call.callGuest(8, 0x128020, 0x1d95c8)) // C::GetFrameNum
            return;
    L1d95c8:
        r[23] = r[2];
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = byte(call, call.sp() + 0x124);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x124) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12eec0, 0x1d95f8)) // MGSetGsZBUF
            return;
    L1d95f8:
        r[5].ud[0] = sx(call.sp() + 0x128);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
        DC_FIELD(GsAlphaReg, value, call.ram, r[5].uw[0]) = r[2].ud[0];
        r[4].ud[0] = byte(call, call.sp() + 0x128);
        r[3].ud[0] = 0 + 0x2;
        r[2].ud[0] = sx(0xfffffffc);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x128) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x128);
        r[6].ud[0] = 0 & 0x3;
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = sx(0xfffffff3);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x128) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x128);
        r[3].ud[0] = sx(r[6].uw[0] << 4);
        r[2].ud[0] = sx(0xffffffcf);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x128) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, call.sp() + 0x128);
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = sx(0xffffff3f);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x128) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = 0;
        if (call.callGuest(8, 0x15bc20, 0x1d9674)) // setAlphaFlag
            return;
    L1d9674:
        r[16] = {};
        r[17].ud[0] = 2;
        goto L1d97ac;
    L1d9684:
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[18].ud[0] = sx(r[22].uw[0] + r[2].uw[0]);
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1281b0, 0x1d96ac)) // C::GetLWMatrix
            return;
    L1d96ac:
        r[4].ud[0] = sx(DC_FIELD(CFrame, parent, call.ram, r[18].uw[0]));
        r[5].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x1281b0, 0x1d96bc)) // C::GetLWMatrix
            return;
    L1d96bc:
        r[18] = {};
        goto L1d979c;
    L1d96c8:
        r[2].ud[0] = 0x3f800000;
        f[1] = r[2].uw[0];
        f[0] = r[21].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = r[18].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(call.sp() + 0x100);
        r[6].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x1220e8, 0x1d9704)) // sceVu0InterVectorXYZ
            return;
    L1d9704:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x11c) = r[2].uw[0];
        r[19].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = 0x1d80000;
        r[2].ud[0] = 0x1d87384;
        r[20].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
        f[12] = word(call, r[20].uw[0]);
        if (call.callGuest(8, 0x1110b0, 0x1d9728)) // fptosi
            return;
    L1d9728:
        r[3].ud[0] = 0x1d80000;
        r[3].ud[0] = 0x1d87380;
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        r[7].ud[0] = sx(r[3].uw[0] << 6);
        r[6].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = 0x40e00000;
        f[12] = r[2].uw[0];
        r[8].ud[0] = sx(r[6].uw[0] + 0x40);
        r[9].ud[0] = sx(r[7].uw[0] + 0x40);
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29cf60;
        if (call.callGuest(8, 0x1d92f0, 0x1d9764)) // set3DCellModel
            return;
    L1d9764:
        f[1] = word(call, r[20].uw[0]);
        f[0] = gpWord(call, -0x7ae4);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[20].uw[0]) = f[1];
        r[2].ud[0] = 0x40a00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1d9794;
        }
        word(call, r[20].uw[0]) = 0;
    L1d9794:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1d979c:
        r[2].ud[0] = sd(r[18].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d96c8))
                return;
            goto L1d96c8;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1d97ac:
        r[2].ud[0] = sd(r[17].ud[0]) < sd(r[23].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d9684))
                return;
            goto L1d9684;
        }
        r[4] = {};
        if (call.callGuest(8, 0x12ef90, 0x1d97c4)) // MGSetGsALPHA
            return;
    L1d97c4:
        r[4] = {};
        if (call.callGuest(8, 0x12eec0, 0x1d97d0)) // MGSetGsZBUF
            return;
    L1d97d0:
        goto out;
    out:
        call.close(0x130, saves);
    }
    DC_RESUMES(0x1d9590, 0x1d95c8, 0x1d95f8, 0x1d9674, 0x1d96ac, 0x1d96bc, 0x1d9704, 0x1d9728, 0x1d9764, 0x1d96c8,
               0x1d9684, 0x1d97c4, 0x1d97d0);

    // CMonstorUnit::DrawShadowMonstor(): it calls CFrame::SetPosition, CFrame::SetRotation, MGDrawShadowFast.
    DC_ROUTINE(0x1d9800, "DrawShadowMonstor__12CMonstorUnitFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d98dc: goto L1d98dc;
        case 0x1d98f4: goto L1d98f4;
        case 0x1d990c: goto L1d990c;
        case 0x1d991c: goto L1d991c;
        case 0x1d9938: goto L1d9938;
        case 0x1d9968: goto L1d9968;
        case 0x1d9840: goto L1d9840;
        default: break;
        }
        call.open(0x90, saves);
        r[19] = r[4];
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = 0x291810;
        r[4].ud[0] = sx(call.sp() + 0x80);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[4].uw[0], &r[3]);
        r[16] = {};
        goto L1d996c;
    L1d9840:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[17].ud[0] = sx(r[3].uw[0] << 4);
        r[5].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b60)));
            if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b5c)));
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 0x3510;
                    r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
                    r[4].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = r[1].ud[0] | 0xfd90;
                    r[18].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    r[3].ud[0] = sx(word(call, r[18].uw[0]));
                    if (r[3].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[20].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        r[4] = r[20];
                        r[25].ud[0] = sx(word(call, r[20].uw[0] + 0xa0));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x90));
                        if (call.callGuest(8, r[25].uw[0], 0x1d98dc))
                            return;
                    L1d98dc:
                        r[4] = r[20];
                        r[5].ud[0] = sx(call.sp() + 0x60);
                        r[25].ud[0] = sx(word(call, r[20].uw[0] + 0xa0));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1d98f4))
                            return;
                    L1d98f4:
                        r[4] = r[20];
                        r[5].ud[0] = sx(call.sp() + 0x70);
                        r[25].ud[0] = sx(word(call, r[20].uw[0] + 0xa0));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x58));
                        if (call.callGuest(8, r[25].uw[0], 0x1d990c))
                            return;
                    L1d990c:
                        r[4].ud[0] = sx(word(call, r[18].uw[0]));
                        r[5].ud[0] = sx(call.sp() + 0x60);
                        if (call.callGuest(8, 0x127ee0, 0x1d991c)) // CFrame::SetPosition
                            return;
                    L1d991c:
                        f[12] = 0;
                        f[14] = f[12];
                        r[4].ud[0] = sx(word(call, r[18].uw[0]));
                        f[13] = word(call, call.sp() + 0x74);
                        if (call.callGuest(8, 0x128dc0, 0x1d9938)) // CFrame::SetRotation
                            return;
                    L1d9938:
                        r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        f[1] = word(call, r[1].uw[0] - 0x1b64);
                        f[0] = word(call, call.sp() + 0x64);
                        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                        word(call, call.sp() + 0x64) = f[0];
                        r[4].ud[0] = sx(word(call, r[18].uw[0]));
                        r[5].ud[0] = sx(call.sp() + 0x60);
                        r[6].ud[0] = sx(call.sp() + 0x80);
                        if (call.callGuest(8, 0x1303b0, 0x1d9968)) // MGDrawShadowFast
                            return;
                    }
                }
            }
        }
    L1d9968:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d996c:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d9840))
                return;
            goto L1d9840;
        }
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1d9800, 0x1d98dc, 0x1d98f4, 0x1d990c, 0x1d991c, 0x1d9938, 0x1d9968, 0x1d9840);

    // CMonstorUnit::SelectAttachi(): it calls rand, fptosi.
    DC_ROUTINE(0x1d9d60, "SelectAttachi__12CMonstorUnitFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d9d78: goto L1d9d78;
        case 0x1d9dac: goto L1d9dac;
        case 0x1d9dcc: goto L1d9dcc;
        case 0x1d9e00: goto L1d9e00;
        case 0x1d9e14: goto L1d9e14;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x1046f8, 0x1d9d78)) // rand
            return;
    L1d9d78:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1d9dac)) // fptosi
            return;
    L1d9dac:
        r[1].ud[0] = sd(r[2].ud[0]) < 71 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = sx(0xffffffff);
        }
        else
        {
            if (call.callGuest(8, 0x1046f8, 0x1d9dcc)) // rand
                return;
        L1d9dcc:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x42c80000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1d9e00)) // fptosi
                return;
        L1d9e00:
            r[5] = {};
            r[6] = {};
            r[7].ud[0] = 1;
            goto L1d9e6c;
        L1d9e14:
            r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xe3fa;
            r[8].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(r[6].uw[0] << 1);
            r[3].ud[0] = sx(r[8].uw[0] + r[3].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
            r[3].ud[0] = sx(r[7].uw[0] << 1);
            r[3].ud[0] = sx(r[8].uw[0] + r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
            r[3].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                r[6] = r[7];
                r[5].ud[0] = 1;
            }
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L1d9e6c:
            r[3].ud[0] = sd(r[7].ud[0]) < 5 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d9e14))
                    return;
                goto L1d9e14;
            }
            r[1].ud[0] = sd(r[2].ud[0]) < 30 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                if (r[5].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[6].uw[0] + 0x51);
                    r[3].ud[0] = sd(r[2].ud[0]) < 81 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                    {
                        r[3].ud[0] = sd(r[2].ud[0]) < 86 ? 1 : 0;
                        if (r[3].ud[0] != 0)
                            goto L1d9efc;
                    }
                    r[2].ud[0] = sx(0xffffffff);
                    goto L1d9efc;
                }
            }
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[16].uw[0]));
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1c08)));
            r[2].ud[0] = sx(r[2].uw[0] + 0x6f);
            r[3].ud[0] = sd(r[2].ud[0]) < 111 ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto L1d9ef8;
            r[3].ud[0] = sd(r[2].ud[0]) < 121 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
            L1d9ef8:
                r[2].ud[0] = sx(0xffffffff);
            }
        }
    L1d9efc:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1d9d60, 0x1d9d78, 0x1d9dac, 0x1d9dcc, 0x1d9e00, 0x1d9e14);

    // CMonstorUnit::MoveCheck2(): it calls sceVu0CopyVector, sceVu0Normalize, DistVector, sceVu0InnerProduct.
    DC_ROUTINE(0x1dcdd0, "MoveCheck2__12CMonstorUnitFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dcdfc: goto L1dcdfc;
        case 0x1dce2c: goto L1dce2c;
        case 0x1dcf38: goto L1dcf38;
        case 0x1dcf6c: goto L1dcf6c;
        case 0x1dcf7c: goto L1dcf7c;
        case 0x1dcf8c: goto L1dcf8c;
        case 0x1dcfa8: goto L1dcfa8;
        case 0x1dd050: goto L1dd050;
        case 0x1dd060: goto L1dd060;
        default: break;
        }
        call.open(0xc0, saves);
        r[18] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1dcdfc)) // sceVu0CopyVector
            return;
    L1dcdfc:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1dce2c))
            return;
    L1dce2c:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x1bd0);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[0] = word(call, r[1].uw[0] - 0x1bb0);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[2] = word(call, call.sp() + 0x60);
        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
        word(call, call.sp() + 0x50) = f[0];
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x1bcc);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[0] = word(call, r[1].uw[0] - 0x1bb0);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0x64);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        r[16].ud[0] = sx(call.sp() + 0x54);
        word(call, r[16].uw[0]) = f[0];
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x1bc8);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[0] = word(call, r[1].uw[0] - 0x1bb0);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        r[17].ud[0] = sx(call.sp() + 0x68);
        f[1] = word(call, r[17].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[2].ud[0] = sx(call.sp() + 0x58);
        word(call, r[2].uw[0]) = f[0];
        f[0] = word(call, call.sp() + 0x50);
        f[0] = bozo::fsub(call.ctx, f[0], f[2]);
        word(call, call.sp() + 0x80) = f[0];
        word(call, call.sp() + 0x84) = 0;
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0x88) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x8c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dcf38)) // sceVu0Normalize
            return;
    L1dcf38:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe430;
        r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        if (call.callGuest(8, 0x121648, 0x1dcf6c)) // sceVu0Normalize
            return;
    L1dcf6c:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x121830, 0x1dcf7c)) // sceVu0CopyVector
            return;
    L1dcf7c:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x121830, 0x1dcf8c)) // sceVu0CopyVector
            return;
    L1dcf8c:
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xa4) = r[2].uw[0];
        word(call, call.sp() + 0xb4) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x123590, 0x1dcfa8)) // DistVector
            return;
    L1dcfa8:
        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        f[2] = word(call, r[1].uw[0] - 0x1bec);
        r[3].ud[0] = 0x40c00000;
        f[1] = r[3].uw[0];
        f[1] = bozo::fadd(call.ctx, f[1], f[2]);
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd120;
        }
        f[2] = word(call, r[16].uw[0]);
        r[3].ud[0] = 0x41900000;
        f[1] = r[3].uw[0];
        f[0] = word(call, call.sp() + 0x44);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dd120;
        }
        f[1] = word(call, call.sp() + 0x40);
        f[0] = word(call, call.sp() + 0x60);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x90) = f[0];
        f[1] = word(call, call.sp() + 0x48);
        f[0] = word(call, r[17].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x98) = f[0];
        word(call, call.sp() + 0x94) = 0;
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x9c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dd050)) // sceVu0Normalize
            return;
    L1dd050:
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x121620, 0x1dd060)) // sceVu0InnerProduct
            return;
    L1dd060:
        f[1] = 0;
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (c)
                goto L1dd120;
        }
        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bd0) = 0;
        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bcc) = 0;
        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bc8) = 0;
        r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[18].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bb0) = 0;
        goto L1dd120;
    L1dd120:
        goto out;
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1dcdd0, 0x1dcdfc, 0x1dce2c, 0x1dcf38, 0x1dcf6c, 0x1dcf7c, 0x1dcf8c, 0x1dcfa8, 0x1dd050, 0x1dd060);

    // CMonstorUnit::MoveChecMonster(): it calls sceVu0Normalize, sceVu0CopyVector, DistVector, sceVu0InnerProduct.
    DC_ROUTINE(0x1dd140, "MoveChecMonster__12CMonstorUnitFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dd190: goto L1dd190;
        case 0x1dd29c: goto L1dd29c;
        case 0x1dd2d0: goto L1dd2d0;
        case 0x1dd2e0: goto L1dd2e0;
        case 0x1dd35c: goto L1dd35c;
        case 0x1dd36c: goto L1dd36c;
        case 0x1dd384: goto L1dd384;
        case 0x1dd438: goto L1dd438;
        case 0x1dd448: goto L1dd448;
        case 0x1dd2f4: goto L1dd2f4;
        default: break;
        }
        call.open(0xe0, saves);
        r[20] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]));
        r[2].ud[0] = 0x3510;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1dd190))
            return;
    L1dd190:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x1bd0);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[0] = word(call, r[1].uw[0] - 0x1bb0);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[2] = word(call, call.sp() + 0x80);
        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
        word(call, call.sp() + 0x70) = f[0];
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x1bcc);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[0] = word(call, r[1].uw[0] - 0x1bb0);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0x84);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        r[18].ud[0] = sx(call.sp() + 0x74);
        word(call, r[18].uw[0]) = f[0];
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[1] = word(call, r[1].uw[0] - 0x1bc8);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        f[0] = word(call, r[1].uw[0] - 0x1bb0);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        r[19].ud[0] = sx(call.sp() + 0x88);
        f[1] = word(call, r[19].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[2].ud[0] = sx(call.sp() + 0x78);
        word(call, r[2].uw[0]) = f[0];
        f[0] = word(call, call.sp() + 0x70);
        f[0] = bozo::fsub(call.ctx, f[0], f[2]);
        word(call, call.sp() + 0xa0) = f[0];
        word(call, call.sp() + 0xa4) = 0;
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, call.sp() + 0xa8) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xac) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dd29c)) // sceVu0Normalize
            return;
    L1dd29c:
        r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xe430;
        r[5].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        if (call.callGuest(8, 0x121648, 0x1dd2d0)) // sceVu0Normalize
            return;
    L1dd2d0:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(call.sp() + 0x70);
        if (call.callGuest(8, 0x121830, 0x1dd2e0)) // sceVu0CopyVector
            return;
    L1dd2e0:
        r[3].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xd4) = r[3].uw[0];
        r[16] = {};
        goto L1dd50c;
    L1dd2f4:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[17].ud[0] = sx(r[3].uw[0] << 4);
        r[3].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
            if (r[16].ud[0] != r[3].ud[0])
            {
                r[2].ud[0] = 0x3510;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x1dd35c))
                    return;
            L1dd35c:
                r[4].ud[0] = sx(call.sp() + 0xc0);
                r[5].ud[0] = sx(call.sp() + 0x60);
                if (call.callGuest(8, 0x121830, 0x1dd36c)) // sceVu0CopyVector
                    return;
            L1dd36c:
                r[2].ud[0] = 0x3f800000;
                word(call, call.sp() + 0xc4) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0xc0);
                r[5].ud[0] = sx(call.sp() + 0xd0);
                if (call.callGuest(8, 0x123590, 0x1dd384)) // DistVector
                    return;
            L1dd384:
                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                f[1] = word(call, r[1].uw[0] - 0x1be8);
                r[3].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                f[3] = word(call, r[1].uw[0] - 0x1be8);
                f[1] = bozo::fadd(call.ctx, f[3], f[1]);
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dd508;
                }
                f[2] = word(call, r[18].uw[0]);
                f[1] = word(call, call.sp() + 0x64);
                r[3].ud[0] = 0x40000000;
                f[0] = r[3].uw[0];
                f[0] = bozo::fmul(call.ctx, f[0], f[3]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                {
                    const bool c = bozo::ps2f::lt(f[2], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dd508;
                }
                f[1] = word(call, call.sp() + 0x60);
                f[0] = word(call, call.sp() + 0x80);
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0xb0) = f[0];
                f[1] = word(call, call.sp() + 0x68);
                f[0] = word(call, r[19].uw[0]);
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0xb8) = f[0];
                word(call, call.sp() + 0xb4) = 0;
                r[2].ud[0] = 0x3f800000;
                word(call, call.sp() + 0xbc) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5] = r[4];
                if (call.callGuest(8, 0x121648, 0x1dd438)) // sceVu0Normalize
                    return;
            L1dd438:
                r[4].ud[0] = sx(call.sp() + 0xa0);
                r[5].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x121620, 0x1dd448)) // sceVu0InnerProduct
                    return;
            L1dd448:
                f[1] = 0;
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dd508;
                }
                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1bd0) = 0;
                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1bcc) = 0;
                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1bc8) = 0;
                r[4].ud[0] = sx(DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[20].uw[0]));
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x1bb0) = 0;
                goto L1dd518;
            }
        }
    L1dd508:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dd50c:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dd2f4))
                return;
            goto L1dd2f4;
        }
    L1dd518:
        goto out;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x1dd140, 0x1dd190, 0x1dd29c, 0x1dd2d0, 0x1dd2e0, 0x1dd35c, 0x1dd36c, 0x1dd384, 0x1dd438, 0x1dd448,
               0x1dd2f4);

    // CMonstorUnit::CleanViewMonstor(int): a leaf (no calls).
    DC_ROUTINE(0x1df9f0, "CleanViewMonstor__12CMonstorUnitFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1dfcdc: goto L1dfcdc;
        case 0x1dfd30: goto L1dfd30;
        case 0x1dfd6c: goto L1dfd6c;
        case 0x1dfdcc: goto L1dfdcc;
        case 0x1df9fc: goto L1df9fc;
        default: break;
        }
        r[3] = {};
        goto L1dfe74;
    L1df9fc:
        r[11].ud[0] = sx(0xffffffff);
        r[10].ud[0] = sx(r[3].uw[0] << 2);
        r[7].ud[0] = sx(r[10].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(r[7].uw[0] << 2);
        r[6].ud[0] = sx(r[7].uw[0] + r[6].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 4);
        r[9].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1c30) = r[11].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1c28) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1c24) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1c20) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1c1c) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1be0) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bc8) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bcc) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bd0) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bb8) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bbc) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bc0) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bb0) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bac) = 0;
        r[8].ud[0] = 1;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1ba8) = r[8].uw[0];
        r[6].ud[0] = 0x41500000;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bec) = r[6].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1be8) = r[6].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b9c) = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b98) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b90) = static_cast<uint16_t>(r[11].uw[0]);
        r[6].ud[0] = 0x43960000;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b8c) = r[6].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b88) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b84) = static_cast<uint16_t>(r[11].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b82) = static_cast<uint16_t>(r[11].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b70) = r[11].uw[0];
        r[7].ud[0] = 0x3f800000;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b64) = r[7].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b34) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b20) = r[7].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b1c) = r[7].uw[0];
        r[6].ud[0] = 0x42f00000;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b18) = r[6].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b14) = static_cast<uint16_t>(r[8].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b5c) = static_cast<uint16_t>(r[11].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b58) = static_cast<uint16_t>(r[11].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1bf4) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b3a) = static_cast<uint16_t>(r[11].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b38) = static_cast<uint16_t>(0);
        r[6].ud[0] = 0x43000000;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b10) = r[6].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b0c) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b08) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1acc) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b5a) = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1ad0) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b3c) = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1b48) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b7c) = static_cast<uint16_t>(0);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b60) = static_cast<uint16_t>(r[8].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        half(call, r[1].uw[0] - 0x1b5e) = static_cast<uint16_t>(r[8].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1ac0) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1abc) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1ab8) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1ab4) = r[7].uw[0];
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1ab0) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1aac) = 0;
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[9].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1aa8) = r[7].uw[0];
        r[6].ud[0] = sx(r[10].uw[0] + r[4].uw[0]);
        word(call, r[6].uw[0] + 0x50) = 0;
        r[6].ud[0] = sx(word(call, r[6].uw[0]));
        if (r[6].ud[0] != 0)
        {
            word(call, r[6].uw[0] + 0x8) = 0;
        }
        r[8] = {};
        goto L1dfd18;
    L1dfcdc:
        r[6].ud[0] = sx(r[3].uw[0] << 3);
        r[7].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(r[7].uw[0] << 3);
        r[6].ud[0] = sx(r[7].uw[0] + r[6].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 4);
        r[6].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        r[7].ud[0] = sx(r[8].uw[0] << 2);
        r[6].ud[0] = sx(r[7].uw[0] + r[6].uw[0]);
        r[1].ud[0] = 0x50000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] + 0x5450) = 0;
        r[1].ud[0] = 0x50000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] + 0x53d0) = 0;
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L1dfd18:
        r[6].ud[0] = sd(r[8].ud[0]) < 16 ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dfcdc))
                return;
            goto L1dfcdc;
        }
        r[8] = {};
        goto L1dfd54;
    L1dfd30:
        r[6].ud[0] = 0x350;
        r[6].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[6].uw[0]);
        r[7].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        r[6].ud[0] = sx(r[8].uw[0] << 2);
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x59b0) = 0;
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L1dfd54:
        r[6].ud[0] = sd(r[8].ud[0]) < 16 ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dfd30))
                return;
            goto L1dfd30;
        }
        r[8] = {};
        goto L1dfdb4;
    L1dfd6c:
        r[6].ud[0] = sx(r[3].uw[0] << 2);
        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 1);
        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 5);
        r[7].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        r[6].ud[0] = sx(r[8].uw[0] << 2);
        r[6].ud[0] = sx(r[6].uw[0] + r[7].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x26f0) = 0;
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x2690) = 0;
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[7].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x2660) = 0;
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L1dfdb4:
        r[6].ud[0] = sd(r[8].ud[0]) < 12 ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dfd6c))
                return;
            goto L1dfd6c;
        }
        r[8] = {};
        goto L1dfe04;
    L1dfdcc:
        r[7].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(r[3].uw[0] << 4);
        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 4);
        r[6].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        r[9].ud[0] = sx(r[8].uw[0] << 2);
        r[6].ud[0] = sx(r[9].uw[0] + r[6].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x1130) = r[7].uw[0];
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x10f0) = 0;
        r[8].ud[0] = sx(r[8].uw[0] + 0x1);
    L1dfe04:
        r[6].ud[0] = sd(r[8].ud[0]) < 16 ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dfdcc))
                return;
            goto L1dfdcc;
        }
        r[7].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(r[3].uw[0] << 4);
        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 4);
        r[6].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x10a4) = r[7].uw[0];
        r[6].ud[0] = sx(r[3].uw[0] << 1);
        r[6].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
        r[6].ud[0] = sx(r[6].uw[0] << 4);
        r[6].ud[0] = sx(r[6].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x90) = 0;
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x8c) = 0;
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] + 0x270) = 0;
        r[1].ud[0] = 0x60000;
        r[1].ud[0] = sx(r[6].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] + 0x274) = 0;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1dfe74:
        r[6].ud[0] = sd(r[3].ud[0]) < 16 ? 1 : 0;
        if (r[6].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1df9fc))
                return;
            goto L1df9fc;
        }
        word(call, r[4].uw[0] + 0x44) = r[5].uw[0];
        word(call, r[4].uw[0] + 0x4c) = 0;
        return;
    }
    DC_RESUMES(0x1df9f0, 0x1dfcdc, 0x1dfd30, 0x1dfd6c, 0x1dfdcc, 0x1df9fc);
}
