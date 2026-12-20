// The dungeon's quick character change (StartQuickChange, CharaChangeLoop, CharaChangeKey, CharaChangeDraw): its
// window, cursor and state left guest RAM for the native world (world.h: cc...).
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

    // void StartQuickChange(int *place, int, int): the quick character change opened: its textures and menu data
    // loaded, its place, the dungeon status, its window's rate (60.0f).
    DC_ROUTINE(0x228680, "StartQuickChange__FP1iPii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x2286e0: goto L2286e0;
        case 0x2286f0: goto L2286f0;
        case 0x228708: goto L228708;
        case 0x228718: goto L228718;
        case 0x228724: goto L228724;
        case 0x228738: goto L228738;
        case 0x228744: goto L228744;
        case 0x228784: goto L228784;
        case 0x2287a8: goto L2287a8;
        case 0x228968: goto L228968;
        case 0x228a90: goto L228a90;
        case 0x228a9c: goto L228a9c;
        case 0x228aac: goto L228aac;
        case 0x228abc: goto L228abc;
        case 0x228ac8: goto L228ac8;
        case 0x228ae8: goto L228ae8;
        case 0x228af4: goto L228af4;
        case 0x228b04: goto L228b04;
        case 0x228b14: goto L228b14;
        case 0x228b20: goto L228b20;
        case 0x228a2c: goto L228a2c;
        case 0x228b64: goto L228b64;
        case 0x228b78: goto L228b78;
        default: break;
        }
        call.open(0x80, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        r[16] = r[7];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = 0x294230;
        r[4].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = quickChangeTexInit(call.ram).dword10;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        word(call, call.sp() + 0x64) = r[18].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133700, 0x2286e0)) // CTextureManager::DeleteTextureBlock
            return;
    L2286e0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133a60, 0x2286f0)) // CTextureManager::CleanUpTextureList
            return;
    L2286f0:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1340c0, 0x228708)) // CTextureManager::LoadTextureBlockEX
            return;
    L228708:
        w.ccBuffer = r[19].uw[0];
        r[4] = r[19];
        if (call.callGuest(8, 0x22bc00, 0x228718)) // MenuCalcBufAlignment
            return;
    L228718:
        w.ccBuffer = r[2].uw[0];
        if (call.callGuest(8, 0x13ecc0, 0x228724)) // StartReadBG
            return;
    L228724:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29ef88;
        r[5].ud[0] = sx(w.ccBuffer);
        if (call.callGuest(8, 0x22bab0, 0x228738)) // LoadFileBGMenuData
            return;
    L228738:
        w.ccStep = static_cast<int16_t>(0);
        if (call.callGuest(8, 0x13ece0, 0x228744)) // ReadBG
            return;
    L228744:
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        w.ccPlaceX = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0x4));
        w.ccPlaceY = r[3].uw[0];
        r[3].ud[0] = sx(world().dunStatus);
        w.ccStatus = r[3].uw[0];
        r[3].ud[0] = sx(w.ccStatus);
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
            r[1].ud[0] = 0x1db0000;
            changeMenu(call.ram).cursor = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1dabc10;
            if (call.callGuest(8, 0x235720, 0x228784)) // CMenuItemStep::CheckItemVolume
                return;
        L228784:
            r[1].ud[0] = 0x1db0000;
            changeMenu(call.ram).stepFrames = 0;
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29ef98;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x2287a8)) // CTextureManager::GetTexture
                return;
        L2287a8:
            world().stayTexture = r[2].uw[0];
            r[2].ud[0] = 0xc8;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).x = r[2].uw[0];
            r[2].ud[0] = 0xbe;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).y = r[2].uw[0];
            r[2].ud[0] = 0x42700000;
            w.ccRate = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            changeMenu(call.ram).itemFlag = static_cast<uint16_t>(r[16].uw[0]);
            r[1].ud[0] = 0x1db0000;
            changeMenu(call.ram).cursorRow = static_cast<uint8_t>(0);
            r[1].ud[0] = 0x1db0000;
            changeMenu(call.ram).variant = static_cast<uint8_t>(0);
            r[2].ud[0] = sx(w.ccStatus);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x74f0));
            r[1].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                if (sd(r[3].ud[0]) >= 0)
                {
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x1db0000;
                    changeMenu(call.ram).variant = static_cast<uint8_t>(r[2].uw[0]);
                    goto L22884c;
                }
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4)));
            r[2].ud[0] = 5;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).floorAttrA));
                r[2].ud[0] = 0xa;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 2;
                    r[1].ud[0] = 0x1db0000;
                    changeMenu(call.ram).variant = static_cast<uint8_t>(r[2].uw[0]);
                }
            }
        L22884c:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(changeMenu(call.ram).itemFlag));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 2;
                r[1].ud[0] = 0x1db0000;
                changeMenu(call.ram).step = static_cast<uint8_t>(r[2].uw[0]);
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(commonMenuMes3(call.ram).x);
                r[2].ud[0] = sx(r[2].uw[0] - 0x1c);
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                r[1].ud[0] = 0x1db0000;
                changeMenu(call.ram).markX = f[0];
                r[1].ud[0] = 0x1da0000;
                r[2].ud[0] = sx(commonMenuMes3(call.ram).y);
                r[6].ud[0] = sx(r[2].uw[0] - 0x4);
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursorRow));
                r[2].ud[0] = sx(r[3].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                r[1].ud[0] = 0x1db0000;
                changeMenu(call.ram).markY = f[0];
            }
            else
            {
                r[1].ud[0] = 0x1db0000;
                changeMenu(call.ram).step = static_cast<uint8_t>(0);
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).variant));
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1db0000;
                    changeMenu(call.ram).cursorRow = static_cast<uint8_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(commonMenuMes3(call.ram).x);
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1c);
                    f[0] = r[2].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    r[1].ud[0] = 0x1db0000;
                    changeMenu(call.ram).markX = f[0];
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(commonMenuMes3(call.ram).y);
                    r[6].ud[0] = sx(r[2].uw[0] - 0x4);
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursorRow));
                    r[2].ud[0] = sx(r[3].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 3);
                    r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
                    f[0] = r[2].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    r[1].ud[0] = 0x1db0000;
                    changeMenu(call.ram).markY = f[0];
                    goto L2289cc;
                }
                r[2].ud[0] = 2;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29efb0;
                    if (call.callGuest(8, 0x104698, 0x228968)) // printf
                        return;
                L228968:
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x1db0000;
                    changeMenu(call.ram).cursorRow = static_cast<uint8_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(commonMenuMes3(call.ram).x);
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1c);
                    f[0] = r[2].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    r[1].ud[0] = 0x1db0000;
                    changeMenu(call.ram).markX = f[0];
                    r[1].ud[0] = 0x1da0000;
                    r[2].ud[0] = sx(commonMenuMes3(call.ram).y);
                    r[6].ud[0] = sx(r[2].uw[0] - 0x4);
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursorRow));
                    r[2].ud[0] = sx(r[3].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 3);
                    r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
                    f[0] = r[2].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    r[1].ud[0] = 0x1db0000;
                    changeMenu(call.ram).markY = f[0];
                }
            }
        L2289cc:
            r[2].ud[0] = sx(w.ccStatus);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, partySize, call.ram, r[2].uw[0])));
            r[1].ud[0] = 0x1db0000;
            changeMenu(call.ram).charCount = static_cast<uint8_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1db0000;
            changeMenu(call.ram).half48 = static_cast<uint16_t>(0);
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = gpWord(call, -0x7aa0);
            f[20] = bozo::fdiv(call.ctx, f[0], f[1]);
            r[1].ud[0] = 0x1db0000;
            f[1] = changeMenu(call.ram).turnDir;
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L228a20;
            }
        L228a20:
            r[16] = {};
            goto L228b34;
        L228a2c:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursor));
            r[6].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
            r[3].ud[0] = sx(r[16].uw[0] << 1);
            r[2].ud[0] = 0x1db0000;
            r[2].ud[0] = 0x1da8d68;
            r[7].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            half(call, r[7].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0])));
            if (sd(r[3].ud[0]) < 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                half(call, r[7].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0])));
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fmul(call.ctx, f[20], f[0]);
            f[0] = gpWord(call, -0x7f50);
            f[21] = bozo::fadd(call.ctx, f[0], f[1]);
            f[12] = f[21];
            if (call.callGuest(8, 0x111240, 0x228a90)) // fptodp
                return;
        L228a90:
            r[4] = r[2];
            if (call.callGuest(8, 0x11cfd0, 0x228a9c)) // cos
                return;
        L228a9c:
            r[17] = r[2];
            f[12] = w.ccRate;
            if (call.callGuest(8, 0x111240, 0x228aac)) // fptodp
                return;
        L228aac:
            r[4] = r[2];
            r[5] = r[17];
            if (call.callGuest(8, 0x10fe78, 0x228abc)) // dpmul
                return;
        L228abc:
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x228ac8)) // dptofp
                return;
        L228ac8:
            r[17].ud[0] = sx(r[16].uw[0] << 3);
            r[2].ud[0] = 0x1db0000;
            r[2].ud[0] = 0x1da8d38;
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            word(call, r[2].uw[0]) = f[0];
            f[12] = f[21];
            if (call.callGuest(8, 0x111240, 0x228ae8)) // fptodp
                return;
        L228ae8:
            r[4] = r[2];
            if (call.callGuest(8, 0x11d310, 0x228af4)) // sin
                return;
        L228af4:
            r[19] = r[2];
            f[12] = w.ccRate;
            if (call.callGuest(8, 0x111240, 0x228b04)) // fptodp
                return;
        L228b04:
            r[4] = r[2];
            r[5] = r[19];
            if (call.callGuest(8, 0x10fe78, 0x228b14)) // dpmul
                return;
        L228b14:
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x228b20)) // dptofp
                return;
        L228b20:
            r[2].ud[0] = 0x1db0000;
            r[2].ud[0] = 0x1da8d3c;
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            word(call, r[2].uw[0]) = f[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L228b34:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x228a2c))
                    return;
                goto L228a2c;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0xf000;
            r[6].ud[0] = 0x1e;
            r[7].ud[0] = 5;
            if (call.callGuest(8, 0x12b560, 0x228b64)) // CGamePad::SetAutoRepeat
                return;
        L228b64:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x78;
            if (call.callGuest(8, 0x12b920, 0x228b78)) // CGamePad::MenuModeOn
                return;
        L228b78:
            w.ccCursor = static_cast<int16_t>(r[18].uw[0]);
        }
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x80, saves);
    }
    DC_RESUMES(0x228680, 0x2286e0, 0x2286f0, 0x228708, 0x228718, 0x228724, 0x228738, 0x228744, 0x228784, 0x2287a8,
               0x228968, 0x228a90, 0x228a9c, 0x228aac, 0x228abc, 0x228ac8, 0x228ae8, 0x228af4, 0x228b04, 0x228b14,
               0x228b20, 0x228a2c, 0x228b64, 0x228b78);

    // int CharaChangeLoop(): the quick change's frame: its keys and draw; the character chosen or 0.
    DC_ROUTINE(0x228bb0, "CharaChangeLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x228bc4: goto L228bc4;
        case 0x228be8: goto L228be8;
        case 0x228c24: goto L228c24;
        case 0x228c54: goto L228c54;
        case 0x228c6c: goto L228c6c;
        case 0x228c7c: goto L228c7c;
        case 0x228c94: goto L228c94;
        case 0x228cb0: goto L228cb0;
        case 0x228cdc: goto L228cdc;
        case 0x228d00: goto L228d00;
        case 0x228d10: goto L228d10;
        case 0x228d30: goto L228d30;
        case 0x228d68: goto L228d68;
        case 0x228d7c: goto L228d7c;
        case 0x228d90: goto L228d90;
        case 0x228da8: goto L228da8;
        case 0x228db4: goto L228db4;
        case 0x228dc8: goto L228dc8;
        case 0x228ddc: goto L228ddc;
        case 0x228de4: goto L228de4;
        case 0x228df8: goto L228df8;
        case 0x228e08: goto L228e08;
        case 0x228e18: goto L228e18;
        case 0x228e2c: goto L228e2c;
        case 0x228e3c: goto L228e3c;
        case 0x228e74: goto L228e74;
        default: break;
        }
        call.open(0x70, saves);
        if (call.callGuest(8, 0x13ee30, 0x228bc4)) // ReadBGSync
            return;
    L228bc4:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.ccStep));
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x290000;
                r[5].ud[0] = 0x294250;
                r[4].ud[0] = sx(call.sp() + 0x20);
                r[3].ud[0] = 2;
            L228be8:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x228be8))
                        return;
                    goto L228be8;
                }
                f[2] = word(call, r[5].uw[0]);
                word(call, r[4].uw[0]) = f[2];
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.ccCursor));
                word(call, call.sp() + 0x24) = r[2].uw[0];
                word(call, call.sp() + 0x30) = r[2].uw[0];
                r[4] = {};
                if (call.callGuest(8, 0x13ec60, 0x228c24)) // GetReadBGFile
                    return;
            L228c24:
                r[16] = r[2];
                if (r[16].ud[0] == 0)
                {
                    r[2].ud[0] = 1;
                    goto L228e78;
                }
                r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29efc8;
                r[6] = {};
                if (call.callGuest(8, 0x13f720, 0x228c54)) // GetPackFile
                    return;
            L228c54:
                word(call, call.sp() + 0x2c) = r[2].uw[0];
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.ccCursor));
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                if (call.callGuest(8, 0x133700, 0x228c6c)) // CTextureManager::DeleteTextureBlock
                    return;
            L228c6c:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                if (call.callGuest(8, 0x133a60, 0x228c7c)) // CTextureManager::CleanUpTextureList
                    return;
            L228c7c:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = sx(0xffffffff);
                r[6].ud[0] = sx(call.sp() + 0x20);
                if (call.callGuest(8, 0x1340c0, 0x228c94)) // CTextureManager::LoadTextureBlockEX
                    return;
            L228c94:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29efd8;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x228cb0)) // CTextureManager::GetTexture
                    return;
            L228cb0:
                w.ccTexture = r[2].uw[0];
                r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x90));
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                r[3].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] + 0x40);
                w.ccBuffer = r[2].uw[0];
                r[4].ud[0] = sx(w.ccBuffer);
                if (call.callGuest(8, 0x22bc00, 0x228cdc)) // MenuCalcBufAlignment
                    return;
            L228cdc:
                w.ccBuffer = r[2].uw[0];
                r[2].ud[0] = 1;
                w.ccStep = static_cast<int16_t>(r[2].uw[0]);
                r[4].ud[0] = sx(word(call, r[16].uw[0] + 0x8c));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29efe8;
                r[6] = {};
                if (call.callGuest(8, 0x13f720, 0x228d00)) // GetPackFile
                    return;
            L228d00:
                r[4] = {};
                r[5] = r[2];
                if (call.callGuest(8, 0x22c140, 0x228d10)) // InitMenuMesSet
                    return;
            L228d10:
                r[2].ud[0] = sx(0xffffffff);
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).anchorMode = r[2].uw[0];
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da3b10;
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x14da60, 0x228d30)) // ClsMes::Preset
                    return;
            L228d30:
                r[5].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).variant));
                if (r[3].ud[0] == r[5].ud[0])
                {
                    r[5].ud[0] = 4;
                }
                r[2].ud[0] = 2;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[5].ud[0] = 5;
                }
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da3b10;
                if (call.callGuest(8, 0x150550, 0x228d68)) // ClsMes::MakeMesWin
                    return;
            L228d68:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da0b90;
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x14da60, 0x228d7c)) // ClsMes::Preset
                    return;
            L228d7c:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da0b90;
                r[5].ud[0] = 3;
                if (call.callGuest(8, 0x150550, 0x228d90)) // ClsMes::MakeMesWin
                    return;
            }
        }
    L228d90:
        r[16] = {};
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.ccStep));
        if (r[2].ud[0] != 0)
        {
            if (call.callGuest(8, 0x228e90, 0x228da8)) // CharaChangeKey
                return;
        L228da8:
            r[16] = r[2];
        }
        if (call.callGuest(8, 0x229740, 0x228db4)) // CharaChangeDraw
            return;
    L228db4:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1dabc10;
        r[5].ud[0] = 0x3c;
        if (call.callGuest(8, 0x2356d0, 0x228dc8)) // CMenuItemStep::LoopStep
            return;
    L228dc8:
        if (r[16].ud[0] != 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.ccCursor));
            if (call.callGuest(8, 0x22d0e0, 0x228ddc)) // MenuTextureReload
                return;
        L228ddc:
            if (call.callGuest(8, 0x22a6b0, 0x228de4)) // DngActiveWeaponTextureCopy
                return;
        L228de4:
            w.ccStep = static_cast<int16_t>(0);
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1dabc10;
            if (call.callGuest(8, 0x235720, 0x228df8)) // CMenuItemStep::CheckItemVolume
                return;
        L228df8:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b930, 0x228e08)) // CGamePad::MenuModeOff
                return;
        L228e08:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b8f0, 0x228e18)) // CGamePad::AutoRepeatOff
                return;
        L228e18:
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.ccCursor));
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x133700, 0x228e2c)) // CTextureManager::DeleteTextureBlock
                return;
        L228e2c:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x133a60, 0x228e3c)) // CTextureManager::CleanUpTextureList
                return;
        L228e3c:
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x294280;
            r[6].ud[0] = sx(call.sp() + 0x50);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = charaChangeTexInit(call.ram).dword10;
            sq(call.ram, r[6].uw[0], &r[3]);
            dword(call, r[6].uw[0] + 0x10) = r[2].ud[0];
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.ccCursor));
            word(call, call.sp() + 0x54) = r[2].uw[0];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1340c0, 0x228e74)) // CTextureManager::LoadTextureBlockEX
                return;
        }
    L228e74:
        r[2] = r[16];
    L228e78:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x228bb0, 0x228bc4, 0x228be8, 0x228c24, 0x228c54, 0x228c6c, 0x228c7c, 0x228c94, 0x228cb0, 0x228cdc,
               0x228d00, 0x228d10, 0x228d30, 0x228d68, 0x228d7c, 0x228d90, 0x228da8, 0x228db4, 0x228dc8, 0x228ddc,
               0x228de4, 0x228df8, 0x228e08, 0x228e18, 0x228e2c, 0x228e3c, 0x228e74);

    // int CharaChangeKey(): the quick change's keys: the cursor (ccCursor) moved, the character chosen.
    DC_ROUTINE(0x228e90, "CharaChangeKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x228eac: goto L228eac;
        case 0x229354: goto L229354;
        case 0x229068: goto L229068;
        case 0x22919c: goto L22919c;
        case 0x228fa4: goto L228fa4;
        case 0x228edc: goto L228edc;
        case 0x228f44: goto L228f44;
        case 0x2296f0: goto L2296f0;
        case 0x228ef8: goto L228ef8;
        case 0x228f1c: goto L228f1c;
        case 0x228f24: goto L228f24;
        case 0x228f30: goto L228f30;
        case 0x228f60: goto L228f60;
        case 0x228f88: goto L228f88;
        case 0x228f90: goto L228f90;
        case 0x228f98: goto L228f98;
        case 0x228fec: goto L228fec;
        case 0x229000: goto L229000;
        case 0x229044: goto L229044;
        case 0x229060: goto L229060;
        case 0x2290d0: goto L2290d0;
        case 0x229128: goto L229128;
        case 0x2291e0: goto L2291e0;
        case 0x2291f4: goto L2291f4;
        case 0x229234: goto L229234;
        case 0x229248: goto L229248;
        case 0x229264: goto L229264;
        case 0x229284: goto L229284;
        case 0x2292ac: goto L2292ac;
        case 0x2292d8: goto L2292d8;
        case 0x22930c: goto L22930c;
        case 0x22931c: goto L22931c;
        case 0x229338: goto L229338;
        case 0x22934c: goto L22934c;
        case 0x229368: goto L229368;
        case 0x22939c: goto L22939c;
        case 0x2293d4: goto L2293d4;
        case 0x2293e8: goto L2293e8;
        case 0x229420: goto L229420;
        case 0x229438: goto L229438;
        case 0x229480: goto L229480;
        case 0x2294a0: goto L2294a0;
        case 0x2294d4: goto L2294d4;
        case 0x229504: goto L229504;
        case 0x229520: goto L229520;
        case 0x2295d8: goto L2295d8;
        case 0x2295f4: goto L2295f4;
        case 0x229654: goto L229654;
        case 0x2296c8: goto L2296c8;
        case 0x2296dc: goto L2296dc;
        case 0x2296e8: goto L2296e8;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = {};
        if (call.callGuest(8, 0x13ece0, 0x228eac)) // ReadBG
            return;
    L228eac:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).step));
        r[1].ud[0] = r[4].ud[0] < 0x8 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = 0x29f000;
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
                case 0x229354: goto L229354;
                case 0x229068: goto L229068;
                case 0x22919c: goto L22919c;
                case 0x228fa4: goto L228fa4;
                case 0x228edc: goto L228edc;
                case 0x228f44: goto L228f44;
                case 0x2296f0: goto L2296f0;
                default: break;
                }
                call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                return;
            }
        L228edc:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(changeMenu(call.ram).stepFrames);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[1].ud[0] = 0x1db0000;
            changeMenu(call.ram).stepFrames = r[2].uw[0];
            if (call.callGuest(8, 0x13ee30, 0x228ef8)) // ReadBGSync
                return;
        L228ef8:
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(changeMenu(call.ram).stepFrames);
                r[1].ud[0] = sd(r[2].ud[0]) < 17 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x20e960, 0x228f1c)) // BtMenuLoadChara
                        return;
                L228f1c:
                    if (call.callGuest(8, 0x13ecc0, 0x228f24)) // StartReadBG
                        return;
                L228f24:
                    r[4] = {};
                    if (call.callGuest(8, 0x20e8b0, 0x228f30)) // CharaChangeInitToGL2
                        return;
                L228f30:
                    r[2].ud[0] = 6;
                    r[1].ud[0] = 0x1db0000;
                    changeMenu(call.ram).step = static_cast<uint8_t>(r[2].uw[0]);
                    goto L22971c;
                L228f44:
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(changeMenu(call.ram).stepFrames);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[1].ud[0] = 0x1db0000;
                    changeMenu(call.ram).stepFrames = r[2].uw[0];
                    if (call.callGuest(8, 0x13ee30, 0x228f60)) // ReadBGSync
                        return;
                L228f60:
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = 0x1db0000;
                        r[2].ud[0] = sx(changeMenu(call.ram).stepFrames);
                        r[1].ud[0] = sd(r[2].ud[0]) < 17 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[4] = {};
                            if (call.callGuest(8, 0x20ea00, 0x228f88)) // BtMenuLoad2
                                return;
                        L228f88:
                            if (call.callGuest(8, 0x1dbfce0, 0x228f90)) // LockOffTargte
                                return;
                        L228f90:
                            if (call.callGuest(8, 0x13ea50, 0x228f98)) // InitReadBG
                                return;
                        L228f98:
                            r[2].ud[0] = 1;
                            goto L229720;
                        L228fa4:
                            r[5].ud[0] = 1;
                            r[1].ud[0] = 0x1db0000;
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).variant));
                            if (r[3].ud[0] == r[5].ud[0])
                            {
                                r[5].ud[0] = 4;
                            }
                            r[2].ud[0] = 2;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[5].ud[0] = 5;
                            }
                            r[1].ud[0] = 0x1da0000;
                            r[2].ud[0] = sx(commonMenuMes3(call.ram).mesId);
                            if (r[2].ud[0] != r[5].ud[0])
                            {
                                r[2].ud[0] = 0x1da0000;
                                r[4].ud[0] = 0x1da3b10;
                                if (call.callGuest(8, 0x150550, 0x228fec)) // ClsMes::MakeMesWin
                                    return;
                            }
                        L228fec:
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 0x60;
                            if (call.callGuest(8, 0x12b870, 0x229000)) // CGamePad::Down
                                return;
                        L229000:
                            if (r[2].ud[0] != 0)
                            {
                                r[1].ud[0] = 0x1db0000;
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(changeMenu(call.ram).itemFlag));
                                if (r[2].ud[0] != 0)
                                {
                                    r[3].ud[0] = 2;
                                    r[1].ud[0] = 0x1db0000;
                                    changeMenu(call.ram).step = static_cast<uint8_t>(r[3].uw[0]);
                                    r[1].ud[0] = 0x1db0000;
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).variant));
                                    r[5].ud[0] = 1;
                                    if (r[2].ud[0] != 0) r[5].ud[0] = r[3].ud[0];
                                    r[2].ud[0] = 0x1da0000;
                                    r[4].ud[0] = 0x1da3b10;
                                    if (call.callGuest(8, 0x150550, 0x229044)) // ClsMes::MakeMesWin
                                        return;
                                L229044:
                                }
                                else
                                {
                                    r[1].ud[0] = 0x1db0000;
                                    changeMenu(call.ram).step = static_cast<uint8_t>(0);
                                }
                                r[4].ud[0] = 2;
                                if (call.callGuest(8, 0x22cef0, 0x229060)) // ComMenuSePlay
                                    return;
                            L229060:
                                goto L22971c;
                            L229068:
                                r[1].ud[0] = 0x1db0000;
                                f[1] = changeMenu(call.ram).stepTimer;
                                r[2].ud[0] = 0x3f800000;
                                f[0] = r[2].uw[0];
                                f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                                r[1].ud[0] = 0x1db0000;
                                changeMenu(call.ram).stepTimer = f[1];
                                r[2].ud[0] = 0x41a80000;
                                f[0] = r[2].uw[0];
                                {
                                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                                    call.leaveCondition(c);
                                    if (c)
                                        goto L22971c;
                                }
                                r[1].ud[0] = 0x1db0000;
                                f[1] = changeMenu(call.ram).turnDir;
                                f[0] = 0;
                                {
                                    const bool c = bozo::ps2f::le(f[1], f[0]);
                                    call.leaveCondition(c);
                                    if (c)
                                        goto L22911c;
                                }
                                r[4] = {};
                                goto L229108;
                            L2290d0:
                                r[3].ud[0] = sx(r[4].uw[0] << 1);
                                r[2].ud[0] = 0x1db0000;
                                r[2].ud[0] = 0x1da8d68;
                                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
                                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                half(call, r[5].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
                                r[1].ud[0] = 0x1db0000;
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                    half(call, r[5].uw[0]) = static_cast<uint16_t>(0);
                                }
                                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                            L229108:
                                r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
                                if (r[2].ud[0] != 0)
                                {
                                    if (call.checkpoint(32, 0x2290d0))
                                        return;
                                    goto L2290d0;
                                }
                                goto L22917c;
                            L22911c:
                                r[4] = {};
                                goto L229168;
                            L229128:
                                r[3].ud[0] = sx(r[4].uw[0] << 1);
                                r[2].ud[0] = 0x1db0000;
                                r[2].ud[0] = 0x1da8d68;
                                r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
                                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                half(call, r[5].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0])));
                                r[2].ud[0] = sx(0xffffffff);
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                    r[1].ud[0] = 0x1db0000;
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
                                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                    half(call, r[5].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                }
                                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
                            L229168:
                                r[1].ud[0] = 0x1db0000;
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
                                r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                if (r[2].ud[0] != 0)
                                {
                                    if (call.checkpoint(32, 0x229128))
                                        return;
                                    goto L229128;
                                }
                            L22917c:
                                r[1].ud[0] = 0x1db0000;
                                changeMenu(call.ram).step = static_cast<uint8_t>(0);
                                r[1].ud[0] = 0x1db0000;
                                changeMenu(call.ram).stepTimer = 0;
                                r[1].ud[0] = 0x1db0000;
                                changeMenu(call.ram).turnDir = 0;
                                goto L22971c;
                            L22919c:
                                r[5].ud[0] = 1;
                                r[1].ud[0] = 0x1db0000;
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).variant));
                                if (r[3].ud[0] == r[5].ud[0])
                                    goto L2291bc;
                                r[2].ud[0] = 2;
                                if (r[3].ud[0] == r[2].ud[0])
                                {
                                L2291bc:
                                    r[5].ud[0] = 2;
                                }
                                r[1].ud[0] = 0x1da0000;
                                r[2].ud[0] = sx(commonMenuMes3(call.ram).mesId);
                                if (r[2].ud[0] != r[5].ud[0])
                                {
                                    r[2].ud[0] = 0x1da0000;
                                    r[4].ud[0] = 0x1da3b10;
                                    if (call.callGuest(8, 0x150550, 0x2291e0)) // ClsMes::MakeMesWin
                                        return;
                                }
                            L2291e0:
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x5000;
                                if (call.callGuest(8, 0x12b870, 0x2291f4)) // CGamePad::Down
                                    return;
                            L2291f4:
                                if (r[2].ud[0] != 0)
                                {
                                    r[1].ud[0] = 0x1db0000;
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursorRow));
                                    if (sd(r[2].ud[0]) > 0)
                                    {
                                        r[1].ud[0] = 0x1db0000;
                                        changeMenu(call.ram).cursorRow = static_cast<uint8_t>(0);
                                    }
                                    else
                                    {
                                        r[2].ud[0] = 1;
                                        r[1].ud[0] = 0x1db0000;
                                        changeMenu(call.ram).cursorRow = static_cast<uint8_t>(r[2].uw[0]);
                                    }
                                    r[4] = {};
                                    if (call.callGuest(8, 0x22cef0, 0x229234)) // ComMenuSePlay
                                        return;
                                }
                            L229234:
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x40;
                                if (call.callGuest(8, 0x12b870, 0x229248)) // CGamePad::Down
                                    return;
                            L229248:
                                if (r[2].ud[0] != 0)
                                {
                                    r[2].ud[0] = sx(w.ccStatus);
                                    r[5].ud[0] = sx(r[2].uw[0] + 0x4360);
                                    r[4].ud[0] = 0xae;
                                    if (call.callGuest(8, 0x232130, 0x229264)) // GetNowItemNum
                                        return;
                                L229264:
                                    r[1].ud[0] = 0x1db0000;
                                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursorRow));
                                    if (r[3].ud[0] != 0)
                                    {
                                        r[16].ud[0] = 2;
                                        r[4].ud[0] = 1;
                                        if (call.callGuest(8, 0x22cef0, 0x229284)) // ComMenuSePlay
                                            return;
                                    L229284:
                                        goto L22971c;
                                    }
                                    r[1].ud[0] = 0x1db0000;
                                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).variant));
                                    r[3].ud[0] = 1;
                                    if (r[5].ud[0] == r[3].ud[0])
                                    {
                                        r[4].ud[0] = 2;
                                        if (call.callGuest(8, 0x22cef0, 0x2292ac)) // ComMenuSePlay
                                            return;
                                    L2292ac:
                                        r[2].ud[0] = 3;
                                        r[1].ud[0] = 0x1db0000;
                                        changeMenu(call.ram).step = static_cast<uint8_t>(r[2].uw[0]);
                                        r[2] = {};
                                        goto L229720;
                                    }
                                    r[4].ud[0] = 2;
                                    if (r[5].ud[0] == r[4].ud[0])
                                    {
                                        if (call.callGuest(8, 0x22cef0, 0x2292d8)) // ComMenuSePlay
                                            return;
                                    L2292d8:
                                        r[2].ud[0] = 3;
                                        r[1].ud[0] = 0x1db0000;
                                        changeMenu(call.ram).step = static_cast<uint8_t>(r[2].uw[0]);
                                        r[2] = {};
                                        goto L229720;
                                    }
                                    if (sd(r[2].ud[0]) > 0)
                                    {
                                        r[1].ud[0] = 0x1db0000;
                                        changeMenu(call.ram).step = static_cast<uint8_t>(0);
                                        r[4] = r[3];
                                        if (call.callGuest(8, 0x22cef0, 0x22930c)) // ComMenuSePlay
                                            return;
                                    L22930c:
                                        goto L22971c;
                                    }
                                    if (call.callGuest(8, 0x22cef0, 0x22931c)) // ComMenuSePlay
                                        return;
                                L22931c:
                                    goto L22971c;
                                }
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                r[5].ud[0] = 0x20;
                                if (call.callGuest(8, 0x12b870, 0x229338)) // CGamePad::Down
                                    return;
                            L229338:
                                if (r[2].ud[0] != 0)
                                {
                                    r[4].ud[0] = 2;
                                    if (call.callGuest(8, 0x22cef0, 0x22934c)) // ComMenuSePlay
                                        return;
                                L22934c:
                                    goto L22971c;
                                L229354:
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x40;
                                    if (call.callGuest(8, 0x12b870, 0x229368)) // CGamePad::Down
                                        return;
                                L229368:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[1].ud[0] = 0x1db0000;
                                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursor));
                                        r[1].ud[0] = 0x1db0000;
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
                                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
                                        if (r[1].ud[0] != 0)
                                        {
                                            r[4].ud[0] = 2;
                                            if (call.callGuest(8, 0x22cef0, 0x22939c)) // ComMenuSePlay
                                                return;
                                        L22939c:
                                            r[2].ud[0] = 3;
                                            r[1].ud[0] = 0x1db0000;
                                            changeMenu(call.ram).step = static_cast<uint8_t>(r[2].uw[0]);
                                            r[2] = {};
                                            goto L229720;
                                        }
                                        r[1].ud[0] = 0x1db0000;
                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).variant));
                                        r[4].ud[0] = 1;
                                        if (r[3].ud[0] == r[4].ud[0])
                                        {
                                            r[4].ud[0] = 2;
                                            if (call.callGuest(8, 0x22cef0, 0x2293d4)) // ComMenuSePlay
                                                return;
                                        L2293d4:
                                            r[2].ud[0] = 0x1da0000;
                                            r[4].ud[0] = 0x1da3b10;
                                            r[5].ud[0] = 4;
                                            if (call.callGuest(8, 0x150550, 0x2293e8)) // ClsMes::MakeMesWin
                                                return;
                                        L2293e8:
                                            r[2].ud[0] = 3;
                                            r[1].ud[0] = 0x1db0000;
                                            changeMenu(call.ram).step = static_cast<uint8_t>(r[2].uw[0]);
                                            r[2] = {};
                                            goto L229720;
                                        }
                                        r[2].ud[0] = 2;
                                        if (r[3].ud[0] == r[2].ud[0])
                                        {
                                            r[2].ud[0] = 0x1da0000;
                                            r[4].ud[0] = 0x1da3b10;
                                            r[5].ud[0] = 5;
                                            if (call.callGuest(8, 0x150550, 0x229420)) // ClsMes::MakeMesWin
                                                return;
                                        L229420:
                                            r[2].ud[0] = 3;
                                            r[1].ud[0] = 0x1db0000;
                                            changeMenu(call.ram).step = static_cast<uint8_t>(r[2].uw[0]);
                                            r[4].ud[0] = 2;
                                            if (call.callGuest(8, 0x22cef0, 0x229438)) // ComMenuSePlay
                                                return;
                                        L229438:
                                            r[2] = {};
                                            goto L229720;
                                        }
                                        r[6].ud[0] = sx(w.ccStatus);
                                        r[2].ud[0] = sx(r[5].uw[0] << 1);
                                        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x12)));
                                        r[2].ud[0] = sx(r[5].uw[0] << 2);
                                        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x42c8));
                                        if (sd(r[3].ud[0]) > 0)
                                        {
                                            r[2].ud[0] = r[2].ud[0] & 0x2;
                                            if (r[2].ud[0] == 0)
                                                goto L22948c;
                                        }
                                        r[4].ud[0] = 2;
                                        if (call.callGuest(8, 0x22cef0, 0x229480)) // ComMenuSePlay
                                            return;
                                    L229480:
                                        r[2] = {};
                                        goto L229720;
                                    L22948c:
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0] + 0x4)));
                                        if (r[5].ud[0] != r[2].ud[0])
                                        {
                                            if (call.callGuest(8, 0x22cef0, 0x2294a0)) // ComMenuSePlay
                                                return;
                                        L2294a0:
                                            r[1].ud[0] = 0x1db0000;
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursor));
                                            r[3].ud[0] = sx(w.ccStatus);
                                            DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                                            r[1].ud[0] = 0x1db0000;
                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(changeMenu(call.ram).itemFlag));
                                            r[2].ud[0] = 1;
                                            if (r[3].ud[0] == r[2].ud[0])
                                            {
                                                r[4].ud[0] = sx(w.ccStatus);
                                                r[5].ud[0] = 0xae;
                                                if (call.callGuest(8, 0x1bdb60, 0x2294d4)) // CDngStatusData::LostItem
                                                    return;
                                            }
                                        L2294d4:
                                            r[1].ud[0] = 0x1db0000;
                                            changeMenu(call.ram).stepFrames = 0;
                                            r[2].ud[0] = 5;
                                            r[1].ud[0] = 0x1db0000;
                                            changeMenu(call.ram).step = static_cast<uint8_t>(r[2].uw[0]);
                                            r[1].ud[0] = 0x1db0000;
                                            changeMenu(call.ram).itemFlag = static_cast<uint16_t>(0);
                                            r[2] = {};
                                            goto L229720;
                                        }
                                        if (call.callGuest(8, 0x22cef0, 0x229504)) // ComMenuSePlay
                                            return;
                                    L229504:
                                    }
                                    else
                                    {
                                        r[2].ud[0] = 0x1cc0000;
                                        r[4].ud[0] = 0x1cbc540;
                                        r[5].ud[0] = 0x20;
                                        if (call.callGuest(8, 0x12b870, 0x229520)) // CGamePad::Down
                                            return;
                                    L229520:
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[3].ud[0] = sx(w.ccStatus);
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                                            r[2].ud[0] = sx(r[2].uw[0] << 1);
                                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x12)));
                                            if (sd(r[2].ud[0]) >= 0)
                                            {
                                                r[1].ud[0] = 0x1db0000;
                                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(changeMenu(call.ram).itemFlag));
                                                if (r[2].ud[0] == 0)
                                                    goto L2295c8;
                                            }
                                            r[2].ud[0] = 2;
                                            r[1].ud[0] = 0x1db0000;
                                            changeMenu(call.ram).step = static_cast<uint8_t>(r[2].uw[0]);
                                            r[1].ud[0] = 0x1db0000;
                                            changeMenu(call.ram).cursorRow = static_cast<uint8_t>(0);
                                            r[1].ud[0] = 0x1da0000;
                                            r[2].ud[0] = sx(commonMenuMes3(call.ram).x);
                                            r[2].ud[0] = sx(r[2].uw[0] - 0x1e);
                                            f[0] = r[2].uw[0];
                                            f[0] = bozo::ps2f::fromInt(f[0]);
                                            r[1].ud[0] = 0x1db0000;
                                            changeMenu(call.ram).markX = f[0];
                                            r[1].ud[0] = 0x1da0000;
                                            r[2].ud[0] = sx(commonMenuMes3(call.ram).y);
                                            r[4].ud[0] = sx(r[2].uw[0] + 0x10);
                                            r[1].ud[0] = 0x1db0000;
                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursorRow));
                                            r[2].ud[0] = sx(r[3].uw[0] << 1);
                                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                            r[2].ud[0] = sx(r[2].uw[0] << 3);
                                            r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                                            f[0] = r[2].uw[0];
                                            f[0] = bozo::ps2f::fromInt(f[0]);
                                            r[1].ud[0] = 0x1db0000;
                                            changeMenu(call.ram).markY = f[0];
                                            goto L2295cc;
                                        L2295c8:
                                            r[16].ud[0] = 1;
                                        L2295cc:
                                            r[4].ud[0] = 2;
                                            if (call.callGuest(8, 0x22cef0, 0x2295d8)) // ComMenuSePlay
                                                return;
                                        }
                                    }
                                L2295d8:
                                    r[1].ud[0] = 0x1db0000;
                                    r[17].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursor));
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0x3000;
                                    if (call.callGuest(8, 0x12b870, 0x2295f4)) // CGamePad::Down
                                        return;
                                L2295f4:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = 0x3f800000;
                                        r[1].ud[0] = 0x1db0000;
                                        changeMenu(call.ram).turnDir = r[2].uw[0];
                                        r[1].ud[0] = 0x1db0000;
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursor));
                                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                        r[1].ud[0] = 0x1db0000;
                                        changeMenu(call.ram).cursor = static_cast<uint8_t>(r[2].uw[0]);
                                        r[1].ud[0] = 0x1db0000;
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursor));
                                        if (sd(r[2].ud[0]) < 0)
                                        {
                                            r[1].ud[0] = 0x1db0000;
                                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
                                            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                            r[1].ud[0] = 0x1db0000;
                                            changeMenu(call.ram).cursor = static_cast<uint8_t>(r[2].uw[0]);
                                        }
                                    }
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    r[5].ud[0] = 0xc000;
                                    if (call.callGuest(8, 0x12b870, 0x229654)) // CGamePad::Down
                                        return;
                                L229654:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[2].ud[0] = 0xffffffffbf800000ull;
                                        r[1].ud[0] = 0x1db0000;
                                        changeMenu(call.ram).turnDir = r[2].uw[0];
                                        r[1].ud[0] = 0x1db0000;
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursor));
                                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                        r[1].ud[0] = 0x1db0000;
                                        changeMenu(call.ram).cursor = static_cast<uint8_t>(r[2].uw[0]);
                                        r[1].ud[0] = 0x1db0000;
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
                                        r[3].ud[0] = sx(r[2].uw[0] - 0x1);
                                        r[1].ud[0] = 0x1db0000;
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursor));
                                        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                        if (r[1].ud[0] != 0)
                                        {
                                            r[1].ud[0] = 0x1db0000;
                                            changeMenu(call.ram).cursor = static_cast<uint8_t>(0);
                                        }
                                    }
                                    r[1].ud[0] = 0x1db0000;
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursor));
                                    if (r[17].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 1;
                                        r[1].ud[0] = 0x1db0000;
                                        changeMenu(call.ram).step = static_cast<uint8_t>(r[2].uw[0]);
                                        if (call.callGuest(8, 0x13eec0, 0x2296c8)) // BreakReadBG
                                            return;
                                    L2296c8:
                                        r[4].ud[0] = sx(w.ccBuffer);
                                        r[1].ud[0] = 0x1db0000;
                                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursor));
                                        if (call.callGuest(8, 0x20e5b0, 0x2296dc)) // CharaChangeInitToGL
                                            return;
                                    L2296dc:
                                        r[4] = {};
                                        if (call.callGuest(8, 0x22cef0, 0x2296e8)) // ComMenuSePlay
                                            return;
                                    L2296e8:
                                        goto L22971c;
                                    L2296f0:
                                        r[1].ud[0] = 0x1db0000;
                                        r[2].ud[0] = sx(changeMenu(call.ram).stepFrames);
                                        r[2].ud[0] = sx(r[2].uw[0] + 0x7);
                                        r[1].ud[0] = 0x1db0000;
                                        changeMenu(call.ram).stepFrames = r[2].uw[0];
                                        r[1].ud[0] = 0x1db0000;
                                        r[2].ud[0] = sx(changeMenu(call.ram).stepFrames);
                                        r[1].ud[0] = sd(r[2].ud[0]) < 251 ? 1 : 0;
                                        if (r[1].ud[0] == 0)
                                        {
                                            r[16].ud[0] = 2;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    L22971c:
        r[2] = r[16];
    L229720:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x228e90, 0x228eac, 0x229354, 0x229068, 0x22919c, 0x228fa4, 0x228edc, 0x228f44, 0x2296f0, 0x228ef8,
               0x228f1c, 0x228f24, 0x228f30, 0x228f60, 0x228f88, 0x228f90, 0x228f98, 0x228fec, 0x229000, 0x229044,
               0x229060, 0x2290d0, 0x229128, 0x2291e0, 0x2291f4, 0x229234, 0x229248, 0x229264, 0x229284, 0x2292ac,
               0x2292d8, 0x22930c, 0x22931c, 0x229338, 0x22934c, 0x229368, 0x22939c, 0x2293d4, 0x2293e8, 0x229420,
               0x229438, 0x229480, 0x2294a0, 0x2294d4, 0x229504, 0x229520, 0x2295d8, 0x2295f4, 0x229654, 0x2296c8,
               0x2296dc, 0x2296e8);

    // void CharaChangeDraw(): the quick change's window, the characters' faces and status, the cursor.
    DC_ROUTINE(0x229740, "CharaChangeDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x229774: goto L229774;
        case 0x229784: goto L229784;
        case 0x22979c: goto L22979c;
        case 0x2297b8: goto L2297b8;
        case 0x2297dc: goto L2297dc;
        case 0x2297f8: goto L2297f8;
        case 0x22992c: goto L22992c;
        case 0x229938: goto L229938;
        case 0x229948: goto L229948;
        case 0x229958: goto L229958;
        case 0x229964: goto L229964;
        case 0x229984: goto L229984;
        case 0x229990: goto L229990;
        case 0x2299a0: goto L2299a0;
        case 0x2299b0: goto L2299b0;
        case 0x2299bc: goto L2299bc;
        case 0x2298e4: goto L2298e4;
        case 0x229a70: goto L229a70;
        case 0x229a7c: goto L229a7c;
        case 0x229a8c: goto L229a8c;
        case 0x229a9c: goto L229a9c;
        case 0x229aa8: goto L229aa8;
        case 0x229ac8: goto L229ac8;
        case 0x229ad4: goto L229ad4;
        case 0x229ae4: goto L229ae4;
        case 0x229af4: goto L229af4;
        case 0x229b00: goto L229b00;
        case 0x229a2c: goto L229a2c;
        case 0x229be8: goto L229be8;
        case 0x229bf8: goto L229bf8;
        case 0x229c2c: goto L229c2c;
        case 0x229b38: goto L229b38;
        case 0x229ccc: goto L229ccc;
        case 0x229d04: goto L229d04;
        case 0x229d2c: goto L229d2c;
        case 0x229d3c: goto L229d3c;
        case 0x229d4c: goto L229d4c;
        case 0x229de8: goto L229de8;
        case 0x229dfc: goto L229dfc;
        case 0x229e3c: goto L229e3c;
        case 0x229ec4: goto L229ec4;
        case 0x229f14: goto L229f14;
        case 0x229f68: goto L229f68;
        case 0x229fb8: goto L229fb8;
        case 0x229ff0: goto L229ff0;
        case 0x22a00c: goto L22a00c;
        case 0x22a054: goto L22a054;
        case 0x22a0a0: goto L22a0a0;
        case 0x22a0b0: goto L22a0b0;
        case 0x22a0f0: goto L22a0f0;
        case 0x22a100: goto L22a100;
        case 0x22a128: goto L22a128;
        case 0x22a13c: goto L22a13c;
        case 0x22a178: goto L22a178;
        case 0x22a1c8: goto L22a1c8;
        case 0x22a1d4: goto L22a1d4;
        default: break;
        }
        call.open(0x160, saves);
        word(call, call.sp() + 0x18) = f[22];
        word(call, call.sp() + 0x14) = f[21];
        word(call, call.sp() + 0x10) = f[20];
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x229774)) // setbilinear
            return;
    L229774:
        r[4].ud[0] = 0x64;
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x22d2b0, 0x229784)) // FrameImageDraw
            return;
    L229784:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.ccStep));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.ccCursor));
            if (call.callGuest(8, 0x22d0e0, 0x22979c)) // MenuTextureReload
                return;
        L22979c:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29ef98;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x2297b8)) // CTextureManager::GetTexture
                return;
        L2297b8:
            f[0] = w.ccPlaceX;
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x40000000;
            f[0] = r[2].uw[0];
            f[20] = w.ccRate;
            f[0] = bozo::fmul(call.ctx, f[0], f[20]);
            f[12] = bozo::fsub(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x2297dc)) // fptosi
                return;
        L2297dc:
            f[0] = w.ccPlaceY;
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = gpWord(call, -0x7cfc);
            f[0] = bozo::fmul(call.ctx, f[0], f[20]);
            f[12] = bozo::fsub(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x2297f8)) // fptosi
                return;
        L2297f8:
            r[16].ud[0] = 0x80;
            r[1].ud[0] = 0x1db0000;
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).step));
            r[2].ud[0] = 5;
            if (r[6].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 6;
                if (r[6].ud[0] != r[2].ud[0])
                {
                    goto L229844;
                }
            }
            r[3].ud[0] = 0x80;
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(changeMenu(call.ram).stepFrames);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[16].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            if (sd(r[16].ud[0]) < 0)
            {
                r[16] = {};
            }
        L229844:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = gpWord(call, -0x79d8);
            f[20] = bozo::fdiv(call.ctx, f[0], f[1]);
            r[2].ud[0] = 1;
            if (r[6].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 5;
                if (r[6].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 6;
                    if (r[6].ud[0] != r[2].ud[0])
                    {
                        goto L229b28;
                    }
                }
                f[1] = w.ccRate;
                r[1].ud[0] = 0x1db0000;
                f[0] = changeMenu(call.ram).stepFrames;
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                w.ccRate = f[0];
                r[2].ud[0] = 0x41a00000;
                f[0] = r[2].uw[0];
                f[21] = bozo::fdiv(call.ctx, f[20], f[0]);
                r[1].ud[0] = 0x1db0000;
                f[1] = changeMenu(call.ram).turnDir;
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L2298d8;
                }
                f[21] = f[21] ^ 0x80000000;
            L2298d8:
                r[17] = {};
                goto L2299d0;
            L2298e4:
                r[3].ud[0] = sx(r[17].uw[0] << 1);
                r[2].ud[0] = 0x1db0000;
                r[2].ud[0] = 0x1da8d68;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                call.ctx->facc = bozo::fmul(call.ctx, f[20], f[0]);
                r[1].ud[0] = 0x1db0000;
                f[0] = changeMenu(call.ram).stepFrames;
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[21], f[0]);
                f[0] = gpWord(call, -0x7f50);
                f[22] = bozo::fadd(call.ctx, f[0], f[1]);
                f[12] = f[22];
                if (call.callGuest(8, 0x111240, 0x22992c)) // fptodp
                    return;
            L22992c:
                r[4] = r[2];
                if (call.callGuest(8, 0x11cfd0, 0x229938)) // cos
                    return;
            L229938:
                r[18] = r[2];
                f[12] = w.ccRate;
                if (call.callGuest(8, 0x111240, 0x229948)) // fptodp
                    return;
            L229948:
                r[4] = r[2];
                r[5] = r[18];
                if (call.callGuest(8, 0x10fe78, 0x229958)) // dpmul
                    return;
            L229958:
                r[4] = r[2];
                if (call.callGuest(8, 0x110648, 0x229964)) // dptofp
                    return;
            L229964:
                r[18].ud[0] = sx(r[17].uw[0] << 3);
                r[2].ud[0] = 0x1db0000;
                r[2].ud[0] = 0x1da8d38;
                r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                word(call, r[2].uw[0]) = f[0];
                f[12] = f[22];
                if (call.callGuest(8, 0x111240, 0x229984)) // fptodp
                    return;
            L229984:
                r[4] = r[2];
                if (call.callGuest(8, 0x11d310, 0x229990)) // sin
                    return;
            L229990:
                r[19] = r[2];
                f[12] = w.ccRate;
                if (call.callGuest(8, 0x111240, 0x2299a0)) // fptodp
                    return;
            L2299a0:
                r[4] = r[2];
                r[5] = r[19];
                if (call.callGuest(8, 0x10fe78, 0x2299b0)) // dpmul
                    return;
            L2299b0:
                r[4] = r[2];
                if (call.callGuest(8, 0x110648, 0x2299bc)) // dptofp
                    return;
            L2299bc:
                r[2].ud[0] = 0x1db0000;
                r[2].ud[0] = 0x1da8d3c;
                r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                word(call, r[2].uw[0]) = f[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L2299d0:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
                r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x2298e4))
                        return;
                    goto L2298e4;
                }
            }
            else
            {
                r[2].ud[0] = 0x41a00000;
                f[0] = r[2].uw[0];
                f[21] = bozo::fdiv(call.ctx, f[20], f[0]);
                r[1].ud[0] = 0x1db0000;
                f[1] = changeMenu(call.ram).turnDir;
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L229a20;
                }
                f[21] = f[21] ^ 0x80000000;
            L229a20:
                r[17] = {};
                goto L229b14;
            L229a2c:
                r[3].ud[0] = sx(r[17].uw[0] << 1);
                r[2].ud[0] = 0x1db0000;
                r[2].ud[0] = 0x1da8d68;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                call.ctx->facc = bozo::fmul(call.ctx, f[20], f[0]);
                r[1].ud[0] = 0x1db0000;
                f[0] = changeMenu(call.ram).stepTimer;
                f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[21], f[0]);
                f[0] = gpWord(call, -0x7f50);
                f[22] = bozo::fadd(call.ctx, f[0], f[1]);
                f[12] = f[22];
                if (call.callGuest(8, 0x111240, 0x229a70)) // fptodp
                    return;
            L229a70:
                r[4] = r[2];
                if (call.callGuest(8, 0x11cfd0, 0x229a7c)) // cos
                    return;
            L229a7c:
                r[18] = r[2];
                f[12] = w.ccRate;
                if (call.callGuest(8, 0x111240, 0x229a8c)) // fptodp
                    return;
            L229a8c:
                r[4] = r[2];
                r[5] = r[18];
                if (call.callGuest(8, 0x10fe78, 0x229a9c)) // dpmul
                    return;
            L229a9c:
                r[4] = r[2];
                if (call.callGuest(8, 0x110648, 0x229aa8)) // dptofp
                    return;
            L229aa8:
                r[18].ud[0] = sx(r[17].uw[0] << 3);
                r[2].ud[0] = 0x1db0000;
                r[2].ud[0] = 0x1da8d38;
                r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                word(call, r[2].uw[0]) = f[0];
                f[12] = f[22];
                if (call.callGuest(8, 0x111240, 0x229ac8)) // fptodp
                    return;
            L229ac8:
                r[4] = r[2];
                if (call.callGuest(8, 0x11d310, 0x229ad4)) // sin
                    return;
            L229ad4:
                r[19] = r[2];
                f[12] = w.ccRate;
                if (call.callGuest(8, 0x111240, 0x229ae4)) // fptodp
                    return;
            L229ae4:
                r[4] = r[2];
                r[5] = r[19];
                if (call.callGuest(8, 0x10fe78, 0x229af4)) // dpmul
                    return;
            L229af4:
                r[4] = r[2];
                if (call.callGuest(8, 0x110648, 0x229b00)) // dptofp
                    return;
            L229b00:
                r[2].ud[0] = 0x1db0000;
                r[2].ud[0] = 0x1da8d3c;
                r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                word(call, r[2].uw[0]) = f[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L229b14:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
                r[2].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x229a2c))
                        return;
                    goto L229a2c;
                }
            }
        L229b28:
            r[17].ud[0] = sx(w.ccTexture);
            r[18] = {};
            goto L229c30;
        L229b38:
            r[3].ud[0] = sx(r[18].uw[0] << 3);
            r[2].ud[0] = 0x1db0000;
            r[2].ud[0] = 0x1da8d38;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            f[1] = word(call, r[2].uw[0]);
            f[0] = w.ccPlaceX;
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = bozo::fadd(call.ctx, f[0], f[1]);
            f[0] = w.ccPlaceY;
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x1db0000;
            r[2].ud[0] = 0x1da8d3c;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            f[0] = word(call, r[2].uw[0]);
            f[20] = bozo::fadd(call.ctx, f[1], f[0]);
            r[19].ud[0] = 0x80;
            r[2].ud[0] = sx(r[18].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[6] = {};
            r[1].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = sx(r[18].uw[0] - 0x3);
                r[2].ud[0] = sx(r[3].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 4);
                r[6].ud[0] = 0x30;
            }
            r[7].ud[0] = sx(w.ccStatus);
            if (r[7].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[18].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x12)));
                if (sd(r[2].ud[0]) <= 0)
                {
                    r[19].ud[0] = 0x40;
                }
            }
            word(call, call.sp() + 0xb0) = r[3].uw[0];
            word(call, call.sp() + 0xb4) = r[6].uw[0];
            r[2].ud[0] = 0x30;
            word(call, call.sp() + 0xb8) = r[2].uw[0];
            word(call, call.sp() + 0xbc) = r[2].uw[0];
            if (call.callGuest(8, 0x1110b0, 0x229be8)) // fptosi
                return;
        L229be8:
            word(call, call.sp() + 0xa0) = r[2].uw[0];
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x229bf8)) // fptosi
                return;
        L229bf8:
            word(call, call.sp() + 0xa4) = r[2].uw[0];
            r[2].ud[0] = 0x30;
            word(call, call.sp() + 0xa8) = r[2].uw[0];
            word(call, call.sp() + 0xac) = r[2].uw[0];
            r[7].ud[0] = r[19].ud[0] & 0xff;
            r[8] = r[7];
            r[9] = r[7];
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0xa0);
            r[6].ud[0] = sx(call.sp() + 0xb0);
            r[10] = r[16];
            if (call.callGuest(8, 0x22cf90, 0x229c2c)) // DrawMenu2DSprite
                return;
        L229c2c:
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L229c30:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).charCount));
            r[2].ud[0] = sd(r[18].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x229b38))
                    return;
                goto L229b38;
            }
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).step));
            r[2].ud[0] = 6;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 4;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            f[0] = w.ccPlaceX;
                            f[1] = bozo::ps2f::fromInt(f[0]);
                            f[0] = w.ccRate;
                            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                            r[2].ud[0] = 0x41300000;
                            f[0] = r[2].uw[0];
                            f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                            r[2].ud[0] = sx(w.ccPlaceY);
                            r[2].ud[0] = sx(r[2].uw[0] - 0xc);
                            f[0] = r[2].uw[0];
                            f[13] = bozo::ps2f::fromInt(f[0]);
                            r[4].ud[0] = 0x34;
                            r[5] = r[4];
                            r[6] = {};
                            r[7].ud[0] = sx(world().stayTexture);
                            r[8].ud[0] = 0x80;
                            if (call.callGuest(8, 0x217b00, 0x229ccc)) // DrawMenuWaku
                                return;
                        }
                    }
                }
            }
        L229ccc:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).step));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 4;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L229e08;
                }
            }
            r[4].ud[0] = 0x40;
            if (call.callGuest(8, 0x22d280, 0x229d04)) // AllFadeForMenu
                return;
        L229d04:
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).fitToText = r[2].uw[0];
            r[2].ud[0] = 5;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).anchorMode = r[2].uw[0];
            r[1].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(commonMenuMes3(call.ram).fontTexture);
            if (call.callGuest(8, 0x22d0e0, 0x229d2c)) // MenuTextureReload
                return;
        L229d2c:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            if (call.callGuest(8, 0x14dd90, 0x229d3c)) // ClsMes::Step
                return;
        L229d3c:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da3b10;
            if (call.callGuest(8, 0x153310, 0x229d4c)) // ClsMes::DrawMesWin
                return;
        L229d4c:
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes3(call.ram).x);
            r[17].ud[0] = sx(r[2].uw[0] - 0x1e);
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes3(call.ram).y);
            r[6].ud[0] = sx(r[2].uw[0] + 0x10);
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).cursorRow));
            r[2].ud[0] = sx(r[3].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[18].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
            f[0] = r[17].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1db0000;
            f[1] = changeMenu(call.ram).markX;
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x40800000;
            f[2] = r[2].uw[0];
            f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            r[1].ud[0] = 0x1db0000;
            changeMenu(call.ram).markX = f[0];
            f[0] = r[18].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1db0000;
            f[1] = changeMenu(call.ram).markY;
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            r[1].ud[0] = 0x1db0000;
            changeMenu(call.ram).markY = f[0];
            r[1].ud[0] = 0x1db0000;
            f[12] = changeMenu(call.ram).markX;
            if (call.callGuest(8, 0x1110b0, 0x229de8)) // fptosi
                return;
        L229de8:
            r[17] = r[2];
            r[1].ud[0] = 0x1db0000;
            f[12] = changeMenu(call.ram).markY;
            if (call.callGuest(8, 0x1110b0, 0x229dfc)) // fptosi
                return;
        L229dfc:
            r[18] = r[2];
            goto L229e80;
        L229e08:
            r[2].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).anchorMode = r[2].uw[0];
            f[0] = w.ccPlaceX;
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = w.ccRate;
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x42000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fsub(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x229e3c)) // fptosi
                return;
        L229e3c:
            r[17] = r[2];
            r[2].ud[0] = sx(w.ccPlaceY);
            r[18].ud[0] = sx(r[2].uw[0] + 0x6);
            r[2].ud[0] = sd(r[17].ud[0]) < -40 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[17].ud[0]) < 641 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sd(r[18].ud[0]) < -40 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = sd(r[18].ud[0]) < 451 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                            goto L229e80;
                    }
                }
            }
            r[17].ud[0] = 0x28a;
            r[18].ud[0] = 0x1c2;
        L229e80:
            r[2].ud[0] = sx(world().cursorVibeCnt);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            world().cursorVibeCnt = r[2].uw[0];
            r[2].ud[0] = sx(world().cursorVibeCnt);
            r[1].ud[0] = 0x100000;
            r[1].ud[0] = r[1].ud[0] | 0x7ac1;
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[1].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                world().cursorVibeCnt = 0;
            }
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(changeMenu(call.ram).itemFlag));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(w.ccCursor));
                if (call.callGuest(8, 0x22d0e0, 0x229ec4)) // MenuTextureReload
                    return;
            L229ec4:
                r[2].ud[0] = 0xa6;
                word(call, call.sp() + 0xd0) = r[2].uw[0];
                word(call, call.sp() + 0xd4) = 0;
                r[3].ud[0] = 0x1a;
                word(call, call.sp() + 0xd8) = r[3].uw[0];
                r[2].ud[0] = 0x1c;
                word(call, call.sp() + 0xdc) = r[2].uw[0];
                r[2].ud[0] = 0x5c;
                word(call, call.sp() + 0xc0) = r[2].uw[0];
                r[2].ud[0] = 0x124;
                word(call, call.sp() + 0xc4) = r[2].uw[0];
                word(call, call.sp() + 0xc8) = r[3].uw[0];
                r[2].ud[0] = 0x1b;
                word(call, call.sp() + 0xcc) = r[2].uw[0];
                r[4].ud[0] = sx(w.ccTexture);
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[6].ud[0] = sx(call.sp() + 0xd0);
                r[7] = r[16];
                if (call.callGuest(8, 0x22cf20, 0x229f14)) // DrawMenu2DSprite
                    return;
            L229f14:
                r[2].ud[0] = 0xc0;
                word(call, call.sp() + 0xf0) = r[2].uw[0];
                word(call, call.sp() + 0xf4) = 0;
                r[2].ud[0] = 0x20;
                word(call, call.sp() + 0xf8) = r[2].uw[0];
                r[2].ud[0] = 0x1c;
                word(call, call.sp() + 0xfc) = r[2].uw[0];
                r[2].ud[0] = 0x76;
                word(call, call.sp() + 0xe0) = r[2].uw[0];
                r[2].ud[0] = 0x124;
                word(call, call.sp() + 0xe4) = r[2].uw[0];
                r[2].ud[0] = 0x30;
                word(call, call.sp() + 0xe8) = r[2].uw[0];
                r[2].ud[0] = 0x1b;
                word(call, call.sp() + 0xec) = r[2].uw[0];
                r[4].ud[0] = sx(w.ccTexture);
                r[5].ud[0] = sx(call.sp() + 0xe0);
                r[6].ud[0] = sx(call.sp() + 0xf0);
                r[7] = r[16];
                if (call.callGuest(8, 0x22cf20, 0x229f68)) // DrawMenu2DSprite
                    return;
            L229f68:
                r[2].ud[0] = 0xe0;
                word(call, call.sp() + 0x110) = r[2].uw[0];
                word(call, call.sp() + 0x114) = 0;
                r[3].ud[0] = 0x1a;
                word(call, call.sp() + 0x118) = r[3].uw[0];
                r[2].ud[0] = 0x1c;
                word(call, call.sp() + 0x11c) = r[2].uw[0];
                r[2].ud[0] = 0xa6;
                word(call, call.sp() + 0x100) = r[2].uw[0];
                r[2].ud[0] = 0x124;
                word(call, call.sp() + 0x104) = r[2].uw[0];
                word(call, call.sp() + 0x108) = r[3].uw[0];
                r[2].ud[0] = 0x1b;
                word(call, call.sp() + 0x10c) = r[2].uw[0];
                r[4].ud[0] = sx(w.ccTexture);
                r[5].ud[0] = sx(call.sp() + 0x100);
                r[6].ud[0] = sx(call.sp() + 0x110);
                r[7] = r[16];
                if (call.callGuest(8, 0x22cf20, 0x229fb8)) // DrawMenu2DSprite
                    return;
            L229fb8:
                r[2].ud[0] = sx(w.ccStatus);
                r[4].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[2].uw[0]);
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = 0x2942a0;
                r[8].ud[0] = sx(call.sp() + 0x80);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[8].uw[0], &r[2]);
                r[5].ud[0] = 0xb7;
                r[6].ud[0] = 0x12c;
                r[7].ud[0] = sx(w.ccTexture);
                r[9] = {};
                r[10] = r[16];
                if (call.callGuest(8, 0x217dc0, 0x229ff0)) // DrawMenuNumber
                    return;
            L229ff0:
                r[4].ud[0] = 0x64;
                r[5].ud[0] = 0x140;
                f[12] = gpWord(call, -0x79d4);
                f[13] = gpWord(call, -0x79d0);
                r[6] = r[16];
                if (call.callGuest(8, 0x217a60, 0x22a00c)) // MenuHelpWinDraw
                    return;
            L22a00c:
                word(call, call.sp() + 0x130) = 0;
                r[2].ud[0] = 0x60;
                word(call, call.sp() + 0x134) = r[2].uw[0];
                r[3].ud[0] = 0x20;
                word(call, call.sp() + 0x138) = r[3].uw[0];
                word(call, call.sp() + 0x13c) = r[3].uw[0];
                r[2].ud[0] = 0x76;
                word(call, call.sp() + 0x120) = r[2].uw[0];
                r[2].ud[0] = 0x150;
                word(call, call.sp() + 0x124) = r[2].uw[0];
                word(call, call.sp() + 0x128) = r[3].uw[0];
                word(call, call.sp() + 0x12c) = r[3].uw[0];
                r[4].ud[0] = sx(w.ccTexture);
                r[5].ud[0] = sx(call.sp() + 0x120);
                r[6].ud[0] = sx(call.sp() + 0x130);
                r[7] = r[16];
                if (call.callGuest(8, 0x22cf20, 0x22a054)) // DrawMenu2DSprite
                    return;
            L22a054:
                r[2].ud[0] = 0x20;
                word(call, call.sp() + 0x150) = r[2].uw[0];
                r[2].ud[0] = 0x60;
                word(call, call.sp() + 0x154) = r[2].uw[0];
                r[3].ud[0] = 0x10;
                word(call, call.sp() + 0x158) = r[3].uw[0];
                word(call, call.sp() + 0x15c) = r[3].uw[0];
                r[2].ud[0] = 0x104;
                word(call, call.sp() + 0x140) = r[2].uw[0];
                r[2].ud[0] = 0x158;
                word(call, call.sp() + 0x144) = r[2].uw[0];
                word(call, call.sp() + 0x148) = r[3].uw[0];
                word(call, call.sp() + 0x14c) = r[3].uw[0];
                r[4].ud[0] = sx(w.ccTexture);
                r[5].ud[0] = sx(call.sp() + 0x140);
                r[6].ud[0] = sx(call.sp() + 0x150);
                r[7] = r[16];
                if (call.callGuest(8, 0x22cf20, 0x22a0a0)) // DrawMenu2DSprite
                    return;
            L22a0a0:
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(commonMenuMes1(call.ram).fontTexture);
                if (call.callGuest(8, 0x22d0e0, 0x22a0b0)) // MenuTextureReload
                    return;
            L22a0b0:
                r[2].ud[0] = 0xa0;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).line0X = r[2].uw[0];
                r[2].ud[0] = 0x14a;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).line0Y = r[2].uw[0];
                r[2].ud[0] = 0xaa;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).line1X = r[2].uw[0];
                r[2].ud[0] = 0x15e;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes1(call.ram).line1Y = r[2].uw[0];
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da0b90;
                if (call.callGuest(8, 0x14dd90, 0x22a0f0)) // ClsMes::Step
                    return;
            L22a0f0:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da0b90;
                if (call.callGuest(8, 0x153310, 0x22a100)) // ClsMes::DrawMesWin
                    return;
            L22a100:
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = 0x2942b0;
                r[3].ud[0] = sx(call.sp() + 0x90);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[3].uw[0], &r[2]);
                r[2].ud[0] = sx(w.ccStatus);
                r[5].ud[0] = sx(r[2].uw[0] + 0x4360);
                r[4].ud[0] = 0xae;
                if (call.callGuest(8, 0x232130, 0x22a128)) // GetNowItemNum
                    return;
            L22a128:
                r[19] = r[2];
                r[20].ud[0] = 0x122;
                r[4] = r[19];
                if (call.callGuest(8, 0x22df00, 0x22a13c)) // GetNumberKeta
                    return;
            L22a13c:
                r[3].ud[0] = sx(word(call, call.sp() + 0x98));
                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 1));
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[20].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
                dword(call, call.sp()) = r[16].ud[0];
                r[4] = r[19];
                r[5] = r[20];
                r[6].ud[0] = 0x158;
                r[7].ud[0] = sx(call.sp() + 0x90);
                r[8].ud[0] = sx(world().stayTexture);
                r[9] = {};
                r[10] = {};
                r[11].ud[0] = 0x1c0;
                if (call.callGuest(8, 0x217fd0, 0x22a178)) // DrawMenuNumber
                    return;
            }
        L22a178:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(changeMenu(call.ram).step));
            r[2].ud[0] = 6;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 4;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[4] = r[17];
                            r[5] = r[18];
                            r[6].ud[0] = 1;
                            r[7].ud[0] = 0x40;
                            if (call.callGuest(8, 0x216f40, 0x22a1c8)) // DrawMenuObjectVibe
                                return;
                        }
                    }
                }
            }
        L22a1c8:
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x15bc10, 0x22a1d4)) // setbilinear
                return;
        }
    L22a1d4:
        f[22] = word(call, call.sp() + 0x18);
        f[21] = word(call, call.sp() + 0x14);
        f[20] = word(call, call.sp() + 0x10);
        call.close(0x160, saves);
    }
    DC_RESUMES(0x229740, 0x229774, 0x229784, 0x22979c, 0x2297b8, 0x2297dc, 0x2297f8, 0x22992c, 0x229938, 0x229948,
               0x229958, 0x229964, 0x229984, 0x229990, 0x2299a0, 0x2299b0, 0x2299bc, 0x2298e4, 0x229a70, 0x229a7c,
               0x229a8c, 0x229a9c, 0x229aa8, 0x229ac8, 0x229ad4, 0x229ae4, 0x229af4, 0x229b00, 0x229a2c, 0x229be8,
               0x229bf8, 0x229c2c, 0x229b38, 0x229ccc, 0x229d04, 0x229d2c, 0x229d3c, 0x229d4c, 0x229de8, 0x229dfc,
               0x229e3c, 0x229ec4, 0x229f14, 0x229f68, 0x229fb8, 0x229ff0, 0x22a00c, 0x22a054, 0x22a0a0, 0x22a0b0,
               0x22a0f0, 0x22a100, 0x22a128, 0x22a13c, 0x22a178, 0x22a1c8, 0x22a1d4);
}
