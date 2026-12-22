// The town editor's drawing (MainDraw): the map's two flags, the black frame flag and a word main also clears left
// guest RAM for the native world (world.h: edMapFlag, edBlackFrame, mainClearedWord).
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void MainDraw(): one frame of the town editor's drawing. The map's two flags copied (0x1D3D4AC, 0x1D3D4B0:
    // edMapFlag); the sky and the ground (CEditGround: its base, its parts by the altitude, the water, its surface
    // and ripples) unless the first flag is set, the depth of field, the fishing check, the event's back sprites; a
    // word cleared (mainClearedWord); the items, the view mode, the near parts and the characters with their point
    // lights (EdDrawCharacter) unless the second flag is set, their shadows (CEditGround::DrawShadow); the lighting,
    // the wind and the effects (CRunEffect, CEffectGroup, EditEffectStep, EditEffectStep2), the lens flare, the
    // event's sprites, the system graphics (DrawSysGra), the parameters (ParamDraw), the messages, the Atla build
    // count; one black frame when edBlackFrame is set (nothing sets it), then it cleared.
    DC_ROUTINE(0x17b7d0, "MainDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xb0}, {30, 0xa0}, {23, 0x90}, {22, 0x80},
                                                                    {21, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x17b864: goto L17b864;
        case 0x17b8c0: goto L17b8c0;
        case 0x17b8d8: goto L17b8d8;
        case 0x17b8ec: goto L17b8ec;
        case 0x17b8f8: goto L17b8f8;
        case 0x17b94c: goto L17b94c;
        case 0x17b95c: goto L17b95c;
        case 0x17b96c: goto L17b96c;
        case 0x17b97c: goto L17b97c;
        case 0x17b9a0: goto L17b9a0;
        case 0x17b9d4: goto L17b9d4;
        case 0x17b9f8: goto L17b9f8;
        case 0x17ba24: goto L17ba24;
        case 0x17ba3c: goto L17ba3c;
        case 0x17ba50: goto L17ba50;
        case 0x17ba5c: goto L17ba5c;
        case 0x17ba6c: goto L17ba6c;
        case 0x17ba90: goto L17ba90;
        case 0x17bac4: goto L17bac4;
        case 0x17bae8: goto L17bae8;
        case 0x17bb14: goto L17bb14;
        case 0x17bb1c: goto L17bb1c;
        case 0x17bb2c: goto L17bb2c;
        case 0x17bb38: goto L17bb38;
        case 0x17bb50: goto L17bb50;
        case 0x17bb64: goto L17bb64;
        case 0x17bb74: goto L17bb74;
        case 0x17bc0c: goto L17bc0c;
        case 0x17bc40: goto L17bc40;
        case 0x17bc68: goto L17bc68;
        case 0x17bc7c: goto L17bc7c;
        case 0x17bca8: goto L17bca8;
        case 0x17bcb8: goto L17bcb8;
        case 0x17bcc4: goto L17bcc4;
        case 0x17bcd4: goto L17bcd4;
        case 0x17bcfc: goto L17bcfc;
        case 0x17bd18: goto L17bd18;
        case 0x17bd20: goto L17bd20;
        case 0x17bd34: goto L17bd34;
        case 0x17bd4c: goto L17bd4c;
        case 0x17bd68: goto L17bd68;
        case 0x17bdf0: goto L17bdf0;
        case 0x17be04: goto L17be04;
        case 0x17be70: goto L17be70;
        case 0x17be84: goto L17be84;
        case 0x17be10: goto L17be10;
        case 0x17bec4: goto L17bec4;
        case 0x17bed8: goto L17bed8;
        case 0x17bf0c: goto L17bf0c;
        case 0x17bf58: goto L17bf58;
        case 0x17bfe4: goto L17bfe4;
        case 0x17bff4: goto L17bff4;
        case 0x17c028: goto L17c028;
        case 0x17c038: goto L17c038;
        case 0x17c050: goto L17c050;
        case 0x17c068: goto L17c068;
        case 0x17c0dc: goto L17c0dc;
        case 0x17c0f8: goto L17c0f8;
        case 0x17c108: goto L17c108;
        case 0x17c130: goto L17c130;
        case 0x17c194: goto L17c194;
        case 0x17c074: goto L17c074;
        case 0x17c000: goto L17c000;
        case 0x17c1dc: goto L17c1dc;
        case 0x17c204: goto L17c204;
        case 0x17c214: goto L17c214;
        case 0x17c228: goto L17c228;
        case 0x17c238: goto L17c238;
        case 0x17c250: goto L17c250;
        case 0x17c2b0: goto L17c2b0;
        case 0x17c2bc: goto L17c2bc;
        case 0x17c2e4: goto L17c2e4;
        case 0x17c2f0: goto L17c2f0;
        case 0x17c328: goto L17c328;
        case 0x17c334: goto L17c334;
        case 0x17c34c: goto L17c34c;
        case 0x17c364: goto L17c364;
        case 0x17c39c: goto L17c39c;
        case 0x17c3a8: goto L17c3a8;
        case 0x17c3c0: goto L17c3c0;
        case 0x17c3d8: goto L17c3d8;
        case 0x17c3e8: goto L17c3e8;
        case 0x17c40c: goto L17c40c;
        case 0x17c428: goto L17c428;
        case 0x17c440: goto L17c440;
        case 0x17c3f4: goto L17c3f4;
        case 0x17c474: goto L17c474;
        case 0x17c488: goto L17c488;
        case 0x17c498: goto L17c498;
        case 0x17c4c4: goto L17c4c4;
        case 0x17c5cc: goto L17c5cc;
        case 0x17c5a0: goto L17c5a0;
        case 0x17c4d8: goto L17c4d8;
        case 0x17c4ec: goto L17c4ec;
        case 0x17c4f8: goto L17c4f8;
        case 0x17c508: goto L17c508;
        case 0x17c518: goto L17c518;
        case 0x17c578: goto L17c578;
        case 0x17c55c: goto L17c55c;
        case 0x17c5a8: goto L17c5a8;
        case 0x17c5c0: goto L17c5c0;
        case 0x17c5ec: goto L17c5ec;
        case 0x17c604: goto L17c604;
        case 0x17c60c: goto L17c60c;
        case 0x17c630: goto L17c630;
        case 0x17c654: goto L17c654;
        case 0x17c664: goto L17c664;
        case 0x17c674: goto L17c674;
        case 0x17c684: goto L17c684;
        case 0x17c6a0: goto L17c6a0;
        case 0x17c6b8: goto L17c6b8;
        case 0x17c6d0: goto L17c6d0;
        case 0x17c6ec: goto L17c6ec;
        case 0x17c6fc: goto L17c6fc;
        case 0x17c70c: goto L17c70c;
        case 0x17c75c: goto L17c75c;
        case 0x17c76c: goto L17c76c;
        case 0x17c78c: goto L17c78c;
        case 0x17c79c: goto L17c79c;
        case 0x17c7b4: goto L17c7b4;
        case 0x17c7c8: goto L17c7c8;
        case 0x17c7d0: goto L17c7d0;
        case 0x17c7d8: goto L17c7d8;
        case 0x17c810: goto L17c810;
        case 0x17c88c: goto L17c88c;
        case 0x17c8c8: goto L17c8c8;
        case 0x17c904: goto L17c904;
        case 0x17c91c: goto L17c91c;
        case 0x17c924: goto L17c924;
        case 0x17c964: goto L17c964;
        default: break;
        }
        call.open(0x430, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10) = f[20];
        r[3].ud[0] = sx(w.edDrawOff);
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = sx(w.edPaused);
            if (r[2].ud[0] != 0)
                goto L17b834;
            r[2].ud[0] = sx(world().gameMode);
            r[2].ud[0] = sx(r[2].uw[0] - 0x9);
            r[1].ud[0] = r[2].ud[0] < 0x2 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
            L17b834:
                r[2].ud[0] = 1;
                world().texAnimeStopped = r[2].uw[0];
            }
            else
            {
                world().texAnimeStopped = 0;
                r[2].ud[0] = sx(w.edThunder);
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(world().mapNo);
                    r[5].ud[0] = sx(world().editGround);
                    if (call.callGuest(8, 0x172370, 0x17b864))
                        return;
                }
            }
        L17b864:
            r[1].ud[0] = 0x1d40000;
            w.edMapFlag[0] = edEventInfo(call.ram).drawBack;
            r[1].ud[0] = 0x1d40000;
            w.edMapFlag[1] = edEventInfo(call.ram).drawShadow;
            r[2].ud[0] = sx(w.edMapFlag[0]);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(world().edDrawSwitches[4]);
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(world().editMapList);
                    f[12] = world().editNowTime;
                    r[2].ud[0] = 0x1d30000;
                    r[4].ud[0] = 0x1d35730;
                    r[2].ud[0] = 0x1d30000;
                    r[5].ud[0] = 0x1d35740;
                    r[6].ud[0] = sx(w.edSky5Frame);
                    r[7].ud[0] = sx(world().talkCamera);
                    r[8].ud[0] = sx(r[3].uw[0] + 0x1be0);
                    if (call.callGuest(8, 0x187f90, 0x17b8c0))
                        return;
                }
            L17b8c0:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x133070, 0x17b8d8))
                    return;
            L17b8d8:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d35c60;
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x167170, 0x17b8ec))
                    return;
            L17b8ec:
                r[4].ud[0] = sx(world().editGround);
                if (call.callGuest(8, 0x1a2ea0, 0x17b8f8)) // DrawBaseGround__11CEditGroundFv
                    return;
            L17b8f8:
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = 0x269400;
                r[3].ud[0] = sx(call.sp() + 0xc0);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[3].uw[0], &r[2]);
                f[21] = 0x40000000;
                f[20] = 0;
                f[22] = f[20];
                r[2].ud[0] = sx(world().edDrawSwitches[0]);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x40400000;
                    f[21] = r[2].uw[0];
                    f[20] = f[21];
                    f[22] = f[21];
                }
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x17b94c)) // fptosi
                    return;
            L17b94c:
                r[18] = r[2];
                f[12] = f[21];
                if (call.callGuest(8, 0x1110b0, 0x17b95c)) // fptosi
                    return;
            L17b95c:
                r[17] = r[2];
                f[12] = f[22];
                if (call.callGuest(8, 0x1110b0, 0x17b96c)) // fptosi
                    return;
            L17b96c:
                r[16] = r[2];
                f[12] = f[21];
                if (call.callGuest(8, 0x1110b0, 0x17b97c)) // fptosi
                    return;
            L17b97c:
                r[4].ud[0] = sx(world().editGround);
                f[12] = world().editNowTime;
                r[5].ud[0] = 1;
                r[6] = r[18];
                r[7] = r[17];
                r[8] = r[16];
                r[9] = r[2];
                if (call.callGuest(8, 0x1a2f10, 0x17b9a0)) // Draw__11CEditGroundFfiiiii
                    return;
            L17b9a0:
                r[2].ud[0] = sx(world().edDrawSwitches[0]);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x270000;
                    r[2].ud[0] = 0x269410;
                    r[3].ud[0] = sx(call.sp() + 0xe0);
                    lq(call.ram, r[2].uw[0], &r[2]);
                    sq(call.ram, r[3].uw[0], &r[2]);
                    r[2].ud[0] = sx(gpWord(call, -0x7890));
                    r[4].ud[0] = sx(call.sp() + 0xd0);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                    if (call.callGuest(8, 0x121830, 0x17b9d4))
                        return;
                L17b9d4:
                    f[0] = world().edAngleNow;
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0xe4) = f[0];
                    r[16].ud[0] = sx(call.sp() + 0xd4);
                    r[4].ud[0] = sx(world().editGround);
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0);
                    f[13] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
                    f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8);
                    if (call.callGuest(8, 0x1a1760, 0x17b9f8)) // GetAlt__11CEditGroundFfff
                        return;
                L17b9f8:
                    DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = f[0];
                    r[4].ud[0] = sx(world().editGround);
                    r[5].ud[0] = sx(world().edCursorPart);
                    r[6].ud[0] = sx(call.sp() + 0xd0);
                    r[2].ud[0] = 0x1d30000;
                    r[7].ud[0] = 0x1d359c0;
                    r[8].ud[0] = sx(world().edAngle);
                    r[9].ud[0] = sx(call.sp() + 0xe0);
                    r[10].ud[0] = 1;
                    if (call.callGuest(8, 0x1a3f30, 0x17ba24))
                        return;
                }
            L17ba24:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 2;
                if (call.callGuest(8, 0x133070, 0x17ba3c))
                    return;
            L17ba3c:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d35c60;
                r[5].ud[0] = 2;
                if (call.callGuest(8, 0x167170, 0x17ba50))
                    return;
            L17ba50:
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x17ba5c)) // fptosi
                    return;
            L17ba5c:
                r[16] = r[2];
                f[12] = f[21];
                if (call.callGuest(8, 0x1110b0, 0x17ba6c)) // fptosi
                    return;
            L17ba6c:
                r[4].ud[0] = sx(world().editGround);
                f[12] = world().editNowTime;
                r[5].ud[0] = 2;
                r[6] = r[16];
                r[7] = r[2];
                r[8] = {};
                r[9].ud[0] = 3;
                if (call.callGuest(8, 0x1a2f10, 0x17ba90)) // Draw__11CEditGroundFfiiiii
                    return;
            L17ba90:
                r[2].ud[0] = sx(world().edDrawSwitches[0]);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x270000;
                    r[2].ud[0] = 0x269420;
                    r[3].ud[0] = sx(call.sp() + 0x100);
                    lq(call.ram, r[2].uw[0], &r[2]);
                    sq(call.ram, r[3].uw[0], &r[2]);
                    r[2].ud[0] = sx(gpWord(call, -0x7890));
                    r[4].ud[0] = sx(call.sp() + 0xf0);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                    if (call.callGuest(8, 0x121830, 0x17bac4))
                        return;
                L17bac4:
                    f[0] = world().edAngleNow;
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0x104) = f[0];
                    r[16].ud[0] = sx(call.sp() + 0xf4);
                    r[4].ud[0] = sx(world().editGround);
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0);
                    f[13] = DC_MEMBER(FVector, y, call.ram, r[16].uw[0]);
                    f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8);
                    if (call.callGuest(8, 0x1a1760, 0x17bae8)) // GetAlt__11CEditGroundFfff
                        return;
                L17bae8:
                    DC_MEMBER(FVector, y, call.ram, r[16].uw[0]) = f[0];
                    r[4].ud[0] = sx(world().editGround);
                    r[5].ud[0] = sx(world().edCursorPart);
                    r[6].ud[0] = sx(call.sp() + 0xf0);
                    r[2].ud[0] = 0x1d30000;
                    r[7].ud[0] = 0x1d359c0;
                    r[8].ud[0] = sx(world().edAngle);
                    r[9].ud[0] = sx(call.sp() + 0x100);
                    r[10].ud[0] = 2;
                    if (call.callGuest(8, 0x1a3f30, 0x17bb14))
                        return;
                }
            L17bb14:
                if (call.callGuest(8, 0x1775c0, 0x17bb1c)) // FishingDrawCheck__Fv
                    return;
            L17bb1c:
                if (r[2].ud[0] != 0)
                {
                    if (call.callGuest(8, 0x1a9a80, 0x17bb2c))
                        return;
                L17bb2c:
                    r[4] = {};
                    if (call.callGuest(8, 0x1ab0f0, 0x17bb38))
                        return;
                }
            L17bb38:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x15;
                if (call.callGuest(8, 0x133070, 0x17bb50))
                    return;
            L17bb50:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d35c60;
                r[5].ud[0] = 0x15;
                if (call.callGuest(8, 0x167170, 0x17bb64))
                    return;
            L17bb64:
                r[4].ud[0] = sx(world().editGround);
                r[5].ud[0] = 0x15;
                if (call.callGuest(8, 0x1a3620, 0x17bb74)) // DrawWater__11CEditGroundFi
                    return;
            L17bb74:
                r[3].ud[0] = sx(world().gameMode);
                r[2].ud[0] = 0xa;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 5;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 7;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 9;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                if (r[3].ud[0] != 0)
                                {
                                    r[2].ud[0] = 3;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 0xe;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 2;
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 4;
                                                if (r[3].ud[0] != r[2].ud[0])
                                                {
                                                    r[2].ud[0] = 0x10;
                                                    if (r[3].ud[0] != r[2].ud[0])
                                                    {
                                                        r[2].ud[0] = 1;
                                                        if (r[3].ud[0] != r[2].ud[0])
                                                        {
                                                            goto L17bcc4;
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
                r[4].ud[0] = sx(call.sp() + 0x410);
                if (call.callGuest(8, 0x12f130, 0x17bc0c))
                    return;
            L17bc0c:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = 0x280;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = 0xe0;
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29ab88;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x17bc40))
                    return;
            L17bc40:
                r[6].ud[0] = sx(call.sp() + 0x418);
                r[2].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
                DC_FIELD(GsTex0Reg, value, call.ram, r[6].uw[0]) = r[2].ud[0];
                r[4].ud[0] = sx(call.sp() + 0x410);
                r[5].ud[0] = sx(call.sp() + 0x110);
                r[7] = {};
                r[8] = {};
                r[9] = {};
                if (call.callGuest(8, 0x12f210, 0x17bc68))
                    return;
            L17bc68:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34540;
                r[5].ud[0] = sx(call.sp() + 0x120);
                if (call.callGuest(8, 0x1246a0, 0x17bc7c))
                    return;
            L17bc7c:
                r[4].ud[0] = sx(call.sp() + 0x420);
                DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7410));
                r[5].ud[0] = DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0x424);
                r[3].ud[0] = 0 + 0x1;
                r[2].ud[0] = (r[5].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
                DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0x424) = static_cast<uint8_t>(r[2].uw[0]);
                if (call.callGuest(8, 0x12eec0, 0x17bca8))
                    return;
            L17bca8:
                r[4].ud[0] = sx(world().editGround);
                r[5].ud[0] = sx(world().talkCamera);
                if (call.callGuest(8, 0x1a3360, 0x17bcb8)) // DrawWaterSurface__11CEditGroundFP7CCamera
                    return;
            L17bcb8:
                r[4].ud[0] = sx(call.gpRelative(-0x7410));
                if (call.callGuest(8, 0x12eec0, 0x17bcc4))
                    return;
            L17bcc4:
                r[4].ud[0] = sx(world().editGround);
                r[5].ud[0] = 0x15;
                if (call.callGuest(8, 0x1a3940, 0x17bcd4)) // DrawRipple__11CEditGroundFi
                    return;
            L17bcd4:
                r[3].ud[0] = sx(call.sp() + 0x428);
                dword(call, r[3].uw[0]) = dword(call, call.gpRelative(-0x7880));
                r[2].ud[0] = sx(world().edDrawSwitches[2]);
                if (r[2].ud[0] != 0)
                {
                    r[16].ud[0] = 2;
                    r[4].ud[0] = sx(world().saveDataPtr);
                    if (call.callGuest(8, 0x157b30, 0x17bcfc))
                        return;
                L17bcfc:
                    r[2].ud[0] = sx(DC_FIELD(CSaveData, depthOfField, call.ram, r[2].uw[0]));
                    if (r[2].ud[0] != 0)
                    {
                        r[16].ud[0] = 1;
                    }
                    r[4] = r[16];
                    if (call.callGuest(8, 0x1722f0, 0x17bd18)) // EdDrawDOF__Fi
                        return;
                }
            }
        L17bd18:
            if (call.callGuest(8, 0x1775c0, 0x17bd20)) // FishingDrawCheck__Fv
                return;
        L17bd20:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x1ab0f0, 0x17bd34))
                    return;
            }
        L17bd34:
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 0xe;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x198c70, 0x17bd4c)) // EdEventBackSpriteDraw__Fv
                    return;
            }
        L17bd4c:
            w.mainClearedWord = 0;
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 0xe;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x173380, 0x17bd68)) // EdDrawItem__Fv
                    return;
            }
        L17bd68:
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 0xb;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0xe;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 2;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x10;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 1;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 7;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 9;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            goto L17c1dc;
                                        }
                                    }
                                    r[2].ud[0] = 1;
                                    world().charaStepHold = r[2].uw[0];
                                    r[4].ud[0] = sx(world().edChara);
                                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, step, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x8));
                                    if (call.callGuest(8, r[25].uw[0], 0x17bdf0))
                                        return;
                                L17bdf0:
                                    r[4].ud[0] = sx(world().edChara);
                                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, shadowStep, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0x90));
                                    if (call.callGuest(8, r[25].uw[0], 0x17be04))
                                        return;
                                L17be04:
                                    r[18] = {};
                                    goto L17be8c;
                                    for (;;)
                                    {
                                    L17be10:
                                        r[3].ud[0] = sx((r[18].uw[0] << 5) + r[18].uw[0]);
                                        r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
                                        r[2].ud[0] = 0x1d20000;
                                        r[16].ud[0] = sx(0x1d25b90u + r[3].uw[0]);
                                        r[2].ud[0] = 0 < sx(DC_FIELD(CNPCharacter, on, call.ram, r[16].uw[0])) ? 1 : 0;
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[2].ud[0] = 0 < sx(DC_FIELD(CNPCharacter, homeReady, call.ram, r[16].uw[0])) ? 1 : 0;
                                        }
                                        r[2].ud[0] = r[2].ud[0] & 0xff;
                                        if (r[2].ud[0] != 0)
                                        {
                                            r[17].ud[0] = sx(DC_FIELD(CNPCharacter, seqOn, call.ram, r[16].uw[0]));
                                            DC_FIELD(CNPCharacter, seqOn, call.ram, r[16].uw[0]) = 0;
                                            r[4] = r[16];
                                            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, step, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[16].uw[0]) + 0x8));
                                            if (call.callGuest(8, r[25].uw[0], 0x17be70))
                                                return;
                                        L17be70:
                                            r[4] = r[16];
                                            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, shadowStep, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[16].uw[0]) + 0x90));
                                            if (call.callGuest(8, r[25].uw[0], 0x17be84))
                                                return;
                                        L17be84:
                                            DC_FIELD(CNPCharacter, seqOn, call.ram, r[16].uw[0]) = r[17].uw[0];
                                        }
                                        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                                    L17be8c:
                                        r[2].ud[0] = sd(r[18].ud[0]) < 10 ? 1 : 0;
                                        if (r[2].ud[0] == 0)
                                            break;
                                        if (call.checkpoint(32, 0x17be10))
                                            return;
                                    }
                                    world().charaStepHold = 0;
                                }
                            }
                        }
                    }
                }
            }
            r[23] = {};
            r[22].ud[0] = 1;
            r[16].ud[0] = 3;
            r[17].ud[0] = sx(call.sp() + 0x130);
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
                goto L17becc;
            if (call.callGuest(8, 0x173640, 0x17bec4))
                return;
        L17bec4:
            if (r[2].ud[0] != 0)
            {
            L17becc:
                r[22] = {};
            }
            if (call.callGuest(8, 0x16a120, 0x17bed8)) // EdCheckViewMode__Fv
                return;
        L17bed8:
            if (r[2].ud[0] != 0)
            {
                r[16] = {};
            }
            r[4].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 0xb;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[17] = {};
            }
            else
            {
                r[18] = {};
                goto L17bf20;
                for (;;)
                {
                L17bf0c:
                    r[3].ud[0] = 3;
                    r[2].ud[0] = sx((r[18].uw[0] << 2) + call.sp());
                    word(call, r[2].uw[0] + 0x130) = r[3].uw[0];
                    r[18].ud[0] = sx(r[18].uw[0] + 0x1);
                L17bf20:
                    r[2].ud[0] = sd(r[18].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x17bf0c))
                        return;
                }
            }
            r[2].ud[0] = 0xe;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d40000;
                r[23].ud[0] = 0x1d3d1d0;
            }
            r[4].ud[0] = sx(world().edChara);
            r[5].ud[0] = sx(call.sp() + 0x160);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CMainChara, chara.vtable, call.ram, r[4].uw[0]) + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x17bf58))
                return;
        L17bf58:
            r[3].ud[0] = sx(call.sp() + 0x164);
            DC_MEMBER(FVector, y, call.ram, r[3].uw[0]) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[3].uw[0]), 0x41200000u);
            f[2] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x160);
            f[1] = 0x42c80000;
            DC_MEMBER(BoxCorners, minX, call.ram, call.sp() + 0x180) = bozo::fsub(call.ctx, f[2], f[1]);
            f[3] = DC_MEMBER(FVector, y, call.ram, r[3].uw[0]);
            DC_MEMBER(BoxCorners, minY, call.ram, call.sp() + 0x184) = bozo::fsub(call.ctx, f[3], f[1]);
            f[4] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x168);
            DC_MEMBER(BoxCorners, minZ, call.ram, call.sp() + 0x188) = bozo::fsub(call.ctx, f[4], f[1]);
            r[2].ud[0] = 0x3f800000;
            DC_MEMBER(BoxCorners, minW, call.ram, call.sp() + 0x18c) = r[2].uw[0];
            DC_MEMBER(BoxCorners, maxX, call.ram, call.sp() + 0x170) = bozo::fadd(call.ctx, f[1], f[2]);
            DC_MEMBER(BoxCorners, maxY, call.ram, call.sp() + 0x174) = bozo::fadd(call.ctx, f[1], f[3]);
            f[0] = bozo::fadd(call.ctx, f[1], f[4]);
            DC_MEMBER(BoxCorners, maxZ, call.ram, call.sp() + 0x178) = f[0];
            DC_MEMBER(BoxCorners, maxW, call.ram, call.sp() + 0x17c) = r[2].uw[0];
            r[4].ud[0] = sx(world().editGround);
            r[5].ud[0] = sx(call.sp() + 0x190);
            r[6].ud[0] = 0x40;
            r[7].ud[0] = sx(call.sp() + 0x170);
            r[8] = {};
            if (call.callGuest(8, 0x1a2a90, 0x17bfe4)) // GetNearParts__11CEditGroundFPP9CMapPartsiP7CBoxVu0P7CBoxVu0
                return;
        L17bfe4:
            r[30] = r[2];
            r[4].ud[0] = sx(world().edChara);
            if (call.callGuest(8, 0x137ea0, 0x17bff4)) // ClearPointLight__10CCharacterFv
                return;
        L17bff4:
            r[18] = {};
            goto L17c1a8;
            for (;;)
            {
            L17c000:
                r[2].ud[0] = sx((r[18].uw[0] << 2) + call.sp());
                r[21].ud[0] = sx(r[2].uw[0] + 0x190);
                r[4].ud[0] = sx(word(call, r[21].uw[0]));
                r[19].ud[0] = sx(DC_FIELD(CMapParts, frames[0], call.ram, r[4].uw[0]));
                if (r[19].ud[0] != 0)
                {
                    r[5].ud[0] = sx(call.sp() + 0x290);
                    if (call.callGuest(8, 0x19a7b0, 0x17c028))
                        return;
                L17c028:
                    r[4] = r[19];
                    r[5].ud[0] = sx(call.sp() + 0x290);
                    if (call.callGuest(8, 0x127ee0, 0x17c038))
                        return;
                L17c038:
                    r[4].ud[0] = sx(word(call, r[21].uw[0]));
                    r[5].ud[0] = sx(call.sp() + 0x290);
                    r[25].ud[0] = sx(word(call, word(call, r[4].uw[0] + 0xa0) + 0x58));
                    if (call.callGuest(8, r[25].uw[0], 0x17c050))
                        return;
                L17c050:
                    r[4] = r[19];
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x290);
                    f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x294);
                    f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x298);
                    if (call.callGuest(8, 0x128dc0, 0x17c068))
                        return;
                L17c068:
                    r[19] = {};
                    goto L17c198;
                    for (;;)
                    {
                    L17c074:
                        r[3].ud[0] = sx(word(call, r[21].uw[0]));
                        r[2].ud[0] = sx((r[19].uw[0] << 2) + r[3].uw[0]);
                        r[20].ud[0] = sx(word(call, r[2].uw[0] + 0x238));
                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x1d8));
                        if (r[2].ud[0] != 0)
                        {
                            if (r[20].ud[0] != 0)
                            {
                                r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x10));
                                r[2].ud[0] = 1;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 3;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 2;
                                        if (r[3].ud[0] != r[2].ud[0])
                                            goto L17c194;
                                    }
                                }
                                r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x20));
                                if (r[2].ud[0] != 0)
                                {
                                    r[4] = r[20];
                                    f[12] = world().editNowTime;
                                    if (call.callGuest(8, 0x166bb0, 0x17c0dc))
                                        return;
                                L17c0dc:
                                    if (r[2].ud[0] != 0)
                                    {
                                        r[4].ud[0] = sx(word(call, r[20].uw[0] + 0x20));
                                        r[5].ud[0] = sx(call.sp() + 0x2a0);
                                        r[6].ud[0] = sx(r[20].uw[0] + 0x30);
                                        if (call.callGuest(8, 0x128d60, 0x17c0f8))
                                            return;
                                    L17c0f8:
                                        r[4].ud[0] = sx(call.sp() + 0x160);
                                        r[5].ud[0] = sx(call.sp() + 0x2a0);
                                        if (call.callGuest(8, 0x123590, 0x17c108))
                                            return;
                                    L17c108:
                                        f[20] = f[0];
                                        r[2].ud[0] = 0x42200000;
                                        f[0] = r[2].uw[0];
                                        {
                                            const bool c = bozo::ps2f::le(f[20], f[0]);
                                            call.leaveCondition(c);
                                            if (!c)
                                                goto L17c194;
                                        }
                                        if (call.callGuest(8, 0x1046f8, 0x17c130))
                                            return;
                                    L17c130:
                                        r[3].ud[0] = 0x30;
                                        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
                                        r[2].ud[0] = call.ctx->hi;
                                        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                                        f[0] = 0x42a00000;
                                        f[14] = bozo::fadd(call.ctx, f[0], f[1]);
                                        DC_MEMBER(EditMainDrawFrame, lightPos.w, call.ram, call.sp() + 0x2ac) = f[20];
                                        f[17] = 0x43000000;
                                        f[12] = 0x40a00000;
                                        r[2].ud[0] = 0x42200000;
                                        f[13] = r[2].uw[0];
                                        r[4].ud[0] = sx(world().edChara);
                                        r[5].ud[0] = sx(call.sp() + 0x2a0);
                                        f[15] = f[14];
                                        f[16] = f[14];
                                        if (call.callGuest(8, 0x137ee0, 0x17c194)) // SetPointLight__10CCharacterFPfffffff
                                            return;
                                    }
                                }
                            }
                        }
                    L17c194:
                        r[19].ud[0] = sx(r[19].uw[0] + 0x1);
                    L17c198:
                        r[2].ud[0] = sd(r[19].ud[0]) < 24 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x17c074))
                            return;
                    }
                }
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L17c1a8:
                r[2].ud[0] = sd(r[18].ud[0]) < sd(r[30].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x17c000))
                    return;
            }
            r[4].ud[0] = sx(world().edChara);
            r[5] = r[16];
            r[6].ud[0] = 0xa;
            r[2].ud[0] = 0x1d20000;
            r[7].ud[0] = 0x1d25b90;
            r[8] = r[17];
            r[9] = r[22];
            r[10] = r[23];
            if (call.callGuest(8, 0x1725f0, 0x17c1dc)) // EdDrawCharacter
                return;
        L17c1dc:
            r[2].ud[0] = sx(w.edMapFlag[1]);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(w.edMapFlag[0]);
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0x2b0);
                    r[5].ud[0] = sx(call.sp() + 0x330);
                    if (call.callGuest(8, 0x12dcb0, 0x17c204))
                        return;
                L17c204:
                    r[4].ud[0] = sx(call.sp() + 0x2f0);
                    r[5].ud[0] = sx(call.sp() + 0x2b0);
                    if (call.callGuest(8, 0x121840, 0x17c214))
                        return;
                L17c214:
                    r[2].ud[0] = 0x40400000;
                    f[12] = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0x2f0);
                    if (call.callGuest(8, 0x187f50, 0x17c228)) // EdLimitShadowLight__FPA4_ff
                        return;
                L17c228:
                    r[4].ud[0] = sx(call.sp() + 0x2f0);
                    r[5].ud[0] = sx(call.sp() + 0x330);
                    if (call.callGuest(8, 0x12dc20, 0x17c238))
                        return;
                L17c238:
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = 0;
                    r[6].ud[0] = 0x16;
                    if (call.callGuest(8, 0x133070, 0x17c250))
                        return;
                L17c250:
                    r[2].ud[0] = 0x270000;
                    r[2].ud[0] = 0x269430;
                    r[3].ud[0] = sx(call.sp() + 0x370);
                    lq(call.ram, r[2].uw[0], &r[2]);
                    sq(call.ram, r[3].uw[0], &r[2]);
                    r[3].ud[0] = sx(world().editMapList);
                    r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                    DC_MEMBER(EditMainDrawFrame, shadowDepths[1], call.ram, call.sp() + 0x374) = DC_MEMBER(EditMapInfo, shadowNear, call.ram, r[1].uw[0] - 0x7c14);
                    r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                    f[0] = DC_MEMBER(EditMapInfo, shadowFar, call.ram, r[1].uw[0] - 0x7c10);
                    DC_MEMBER(EditMainDrawFrame, shadowDepths[2], call.ram, call.sp() + 0x378) = f[0];
                    r[2].ud[0] = sx(world().edDrawSwitches[0]);
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1c70000;
                        r[4].ud[0] = 0x1c75870;
                        r[2].ud[0] = 0x2a0000;
                        r[5].ud[0] = 0x29ab98;
                        r[6].ud[0] = sx(0xffffffff);
                        if (call.callGuest(8, 0x1312d0, 0x17c2b0))
                            return;
                    L17c2b0:
                        r[4].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
                        if (call.callGuest(8, 0x1308a0, 0x17c2bc))
                            return;
                    L17c2bc:
                        f[12] = 0;
                        r[2].ud[0] = 0x10000;
                        r[2].ud[0] = r[2].ud[0] | 0x86a0;
                        f[0] = r[2].uw[0];
                        f[13] = bozo::ps2f::fromInt(f[0]);
                        r[4].ud[0] = sx(world().editGround);
                        r[5].ud[0] = 1;
                        if (call.callGuest(8, 0x1a3be0, 0x17c2e4)) // DrawShadow__11CEditGroundFiff
                            return;
                    L17c2e4:
                        r[4].ud[0] = 0x20;
                        if (call.callGuest(8, 0x130b30, 0x17c2f0))
                            return;
                    L17c2f0:
                    }
                    else
                    {
                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                        r[2].ud[0] = sx(DC_MEMBER(EditMapInfo, shadowLevel, call.ram, r[1].uw[0] - 0x7c0c));
                        if (sd(r[2].ud[0]) > 0)
                        {
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[2].ud[0] = 0x2a0000;
                            r[5].ud[0] = 0x29ab98;
                            r[6].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x1312d0, 0x17c328))
                                return;
                        L17c328:
                            r[4].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
                            if (call.callGuest(8, 0x1308a0, 0x17c334))
                                return;
                        L17c334:
                            r[4].ud[0] = sx(world().editGround);
                            r[5] = {};
                            f[12] = DC_MEMBER(EditMainDrawFrame, shadowDepths[0], call.ram, call.sp() + 0x370);
                            f[13] = DC_MEMBER(EditMainDrawFrame, shadowDepths[1], call.ram, call.sp() + 0x374);
                            if (call.callGuest(8, 0x1a3be0, 0x17c34c)) // DrawShadow__11CEditGroundFiff
                                return;
                        L17c34c:
                            r[2].ud[0] = sx(world().editMapList);
                            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                            r[4].ud[0] = static_cast<uint8_t>(DC_MEMBER(EditMapInfo, shadowAlphaNear, call.ram, r[1].uw[0] - 0x7c08));
                            if (call.callGuest(8, 0x130b30, 0x17c364))
                                return;
                        }
                    L17c364:
                        r[1].ud[0] = sx(world().editMapList + 0x20000u);
                        r[2].ud[0] = sd(sx(DC_MEMBER(EditMapInfo, shadowLevel, call.ram, r[1].uw[0] - 0x7c0c))) < 2 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[2].ud[0] = 0x2a0000;
                            r[5].ud[0] = 0x29ab98;
                            r[6].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x1312d0, 0x17c39c))
                                return;
                        L17c39c:
                            r[4].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
                            if (call.callGuest(8, 0x1308a0, 0x17c3a8))
                                return;
                        L17c3a8:
                            r[4].ud[0] = sx(world().editGround);
                            r[5] = {};
                            f[12] = DC_MEMBER(EditMainDrawFrame, shadowDepths[1], call.ram, call.sp() + 0x374);
                            f[13] = DC_MEMBER(EditMainDrawFrame, shadowDepths[2], call.ram, call.sp() + 0x378);
                            if (call.callGuest(8, 0x1a3be0, 0x17c3c0)) // DrawShadow__11CEditGroundFiff
                                return;
                        L17c3c0:
                            r[2].ud[0] = sx(world().editMapList);
                            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                            r[4].ud[0] = static_cast<uint8_t>(DC_MEMBER(EditMapInfo, shadowAlphaFar, call.ram, r[1].uw[0] - 0x7c04));
                            if (call.callGuest(8, 0x130b30, 0x17c3d8))
                                return;
                        }
                    }
                L17c3d8:
                    r[4].ud[0] = sx(call.sp() + 0x2b0);
                    r[5].ud[0] = sx(call.sp() + 0x330);
                    if (call.callGuest(8, 0x12dc20, 0x17c3e8))
                        return;
                }
            }
        L17c3e8:
            r[18] = {};
            goto L17c444;
            for (;;)
            {
            L17c3f4:
                r[6].ud[0] = sx(r[18].uw[0] + 0x1b);
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                if (call.callGuest(8, 0x133070, 0x17c40c))
                    return;
            L17c40c:
                r[2].ud[0] = 0x11b0;
                r[16].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(w.edVillagers);
                r[4].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[5].ud[0] = sx(r[18].uw[0] + 0x1b);
                if (call.callGuest(8, 0x138050, 0x17c428))
                    return;
            L17c428:
                r[2].ud[0] = sx(w.edVillagers);
                r[4].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, draw, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0xac));
                if (call.callGuest(8, r[25].uw[0], 0x17c440))
                    return;
            L17c440:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L17c444:
                r[2].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x17c3f4))
                    return;
            }
            r[2].ud[0] = sx(w.edMapFlag[0]);
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x18;
                if (call.callGuest(8, 0x133070, 0x17c474))
                    return;
            L17c474:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34460;
                r[5].ud[0] = 1;
                if (call.callGuest(8, 0x163470, 0x17c488)) // Lighting__10CRunEffectFi
                    return;
            L17c488:
                r[2].ud[0] = 0x1d30000;
                r[4].ud[0] = 0x1d34460;
                if (call.callGuest(8, 0x163480, 0x17c498))
                    return;
            L17c498:
                r[4].ud[0] = sx(world().gameMode);
                r[1].ud[0] = r[4].ud[0] < 0x11 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 0x2a0000;
                    r[3].ud[0] = 0x29abb0;
                    r[2].ud[0] = sx(word(call, (r[4].uw[0] << 2) + r[3].uw[0]));
                    {
                        const uint32_t target = r[2].uw[0];
                        if (call.checkpoint(8, target))
                            return;
                        if (call.jump(target))
                            return;
                        switch (target)
                        {
                        case 0x17c4c4: goto L17c4c4;
                        case 0x17c5cc: goto L17c5cc;
                        case 0x17c5a0: goto L17c5a0;
                        default: break;
                        }
                        call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                        return;
                    }
                L17c4c4:
                    r[2].ud[0] = sx(w.edPaused);
                    if (r[2].ud[0] == 0)
                    {
                        if (call.callGuest(8, 0x166d10, 0x17c4d8)) // EditEffectStep__Fv
                            return;
                    L17c4d8:
                        r[2].ud[0] = 0x1d20000;
                        r[4].ud[0] = 0x1d1b520;
                        r[5].ud[0] = sx(call.sp() + 0x380);
                        if (call.callGuest(8, 0x13b4c0, 0x17c4ec)) // GetWind__5CWindFPf
                            return;
                    L17c4ec:
                        r[4].ud[0] = sx(call.sp() + 0x380);
                        if (call.callGuest(8, 0x164b30, 0x17c4f8))
                            return;
                    L17c4f8:
                        r[2].ud[0] = 0x1d30000;
                        r[4].ud[0] = 0x1d34460;
                        if (call.callGuest(8, 0x163980, 0x17c508)) // Step__10CRunEffectFv
                            return;
                    L17c508:
                        r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
                        r[5].ud[0] = 1;
                        if (call.callGuest(8, 0x1649f0, 0x17c518)) // Step__12CEffectGroupFi
                            return;
                    L17c518:
                        r[3].ud[0] = sx(world().edNowMap);
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 0x270000;
                            r[2].ud[0] = 0x269440;
                            r[3].ud[0] = sx(call.sp() + 0x390);
                            lq(call.ram, r[2].uw[0], &r[2]);
                            sq(call.ram, r[3].uw[0], &r[2]);
                            r[2].ud[0] = 0x270000;
                            r[2].ud[0] = 0x269450;
                            r[3].ud[0] = sx(call.sp() + 0x3a0);
                            lq(call.ram, r[2].uw[0], &r[2]);
                            sq(call.ram, r[3].uw[0], &r[2]);
                            r[16] = {};
                            goto L17c594;
                            for (;;)
                            {
                            L17c55c:
                                r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
                                r[5].ud[0] = sx(call.sp() + 0x390);
                                r[6].ud[0] = sx(call.sp() + 0x3a0);
                                r[7].ud[0] = 0xa;
                                r[8] = r[16];
                                if (call.callGuest(8, 0x164f20, 0x17c578))
                                    return;
                            L17c578:
                                f[1] = DC_MEMBER(EditMainDrawFrame, sprayPos.x, call.ram, call.sp() + 0x390);
                                r[2].ud[0] = 0x41a00000;
                                f[0] = bozo::fadd(call.ctx, f[1], r[2].uw[0]);
                                DC_MEMBER(EditMainDrawFrame, sprayPos.x, call.ram, call.sp() + 0x390) = f[0];
                                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                            L17c594:
                                r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x17c55c))
                                    return;
                            }
                        }
                    }
                L17c5a0:
                    if (call.callGuest(8, 0x166de0, 0x17c5a8)) // EditEffectStep2__Fv
                        return;
                L17c5a8:
                    r[4].ud[0] = sx(world().editGround);
                    r[5].ud[0] = sx(world().talkCamera);
                    f[12] = world().editNowTime;
                    r[6].ud[0] = sx(call.gpRelative(-0x6fb8));
                    if (call.callGuest(8, 0x1a4610, 0x17c5c0)) // DrawEffect__11CEditGroundFP13CCameraFollowfP12CEffectGroup
                        return;
                L17c5c0:
                    r[4].ud[0] = sx(call.gpRelative(-0x6fb8));
                    if (call.callGuest(8, 0x164a60, 0x17c5cc)) // Draw__12CEffectGroupFv
                        return;
                }
            L17c5cc:
                r[2].ud[0] = sx(world().edDrawSwitches[0]);
                if (r[2].ud[0] == 0)
                {
                    f[12] = world().editNowTime;
                    r[2].ud[0] = 0x1d30000;
                    r[4].ud[0] = 0x1d35740;
                    if (call.callGuest(8, 0x188a20, 0x17c5ec)) // EdDrawLensFlare__FfPP6CFrame
                        return;
                }
            }
        L17c5ec:
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 0xe;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x1989d0, 0x17c604)) // EdEventSpriteDraw__Fv
                    return;
            L17c604:
                if (call.callGuest(8, 0x168b80, 0x17c60c))
                    return;
            L17c60c:
                r[1].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(edEventInfo(call.ram).screenFilter);
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0x3b0);
                    r[2].ud[0] = 0x1d40000;
                    r[5].ud[0] = 0x1d3d4e0;
                    if (call.callGuest(8, 0x121830, 0x17c630))
                        return;
                L17c630:
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3c0) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3c4) = 0;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3c8) = 0x2800;
                    r[2].ud[0] = 0xe00;
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3cc) = r[2].uw[0];
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x3b0);
                    if (call.callGuest(8, 0x1110b0, 0x17c654)) // fptosi
                        return;
                L17c654:
                    r[18].ud[0] = r[2].ud[0] & 0xff;
                    f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x3b4);
                    if (call.callGuest(8, 0x1110b0, 0x17c664)) // fptosi
                        return;
                L17c664:
                    r[17].ud[0] = r[2].ud[0] & 0xff;
                    f[12] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x3b8);
                    if (call.callGuest(8, 0x1110b0, 0x17c674)) // fptosi
                        return;
                L17c674:
                    r[16].ud[0] = r[2].ud[0] & 0xff;
                    f[12] = DC_MEMBER(FVector, w, call.ram, call.sp() + 0x3bc);
                    if (call.callGuest(8, 0x1110b0, 0x17c684)) // fptosi
                        return;
                L17c684:
                    r[8].ud[0] = r[2].ud[0] & 0xff;
                    r[4].ud[0] = sx(call.sp() + 0x3c0);
                    r[5] = r[18];
                    r[6] = r[17];
                    r[7] = r[16];
                    if (call.callGuest(8, 0x12fa70, 0x17c6a0))
                        return;
                }
            }
        L17c6a0:
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (call.callGuest(8, 0x17d9f0, 0x17c6b8)) // DrawSysGra__Fv
                    return;
            }
        L17c6b8:
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 4;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x17c9b0, 0x17c6d0)) // ParamDraw__Fv
                    return;
            L17c6d0:
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[1].ud[0] = 0x1d20000;
                r[6].ud[0] = sx(editMes1(call.ram).fontTexture);
                if (call.callGuest(8, 0x133070, 0x17c6ec))
                    return;
            L17c6ec:
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d21450;
                if (call.callGuest(8, 0x14dd90, 0x17c6fc)) // Step__6ClsMesFv
                    return;
            L17c6fc:
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d21450;
                if (call.callGuest(8, 0x153310, 0x17c70c))
                    return;
            }
        L17c70c:
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x10;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0xe;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 4;
                        if (r[3].ud[0] != r[2].ud[0])
                            goto L17c79c;
                    }
                }
            }
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[1].ud[0] = 0x1d20000;
            r[6].ud[0] = sx(editMes1(call.ram).fontTexture);
            if (call.callGuest(8, 0x133070, 0x17c75c))
                return;
        L17c75c:
            r[2].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d1b550;
            if (call.callGuest(8, 0x153310, 0x17c76c))
                return;
        L17c76c:
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 0xe;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d1e4d0;
                if (call.callGuest(8, 0x153310, 0x17c78c))
                    return;
            L17c78c:
                r[2].ud[0] = 0x1d20000;
                r[4].ud[0] = 0x1d22c10;
                if (call.callGuest(8, 0x153310, 0x17c79c))
                    return;
            }
        L17c79c:
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x20ee70, 0x17c7b4))
                    return;
            L17c7b4:
            }
            else
            {
                r[4].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x20ed90, 0x17c7c8))
                    return;
            }
        L17c7c8:
            if (call.callGuest(8, 0x173660, 0x17c7d0))
                return;
        L17c7d0:
            if (call.callGuest(8, 0x173750, 0x17c7d8))
                return;
        L17c7d8:
            r[3].ud[0] = sx(world().gameMode);
            r[2].ud[0] = 4;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1d20000;
                r[2].ud[0] = sx(world().editMenuStatus.mode);
                r[1].ud[0] = r[2].ud[0] < 0x2 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1d20000;
                    r[4].ud[0] = 0x1d19bf0;
                    r[5].ud[0] = sx(world().edCursorPart);
                    if (call.callGuest(8, 0x199fd0, 0x17c810))
                        return;
                L17c810:
                    r[16] = r[2];
                    if (r[16].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(DC_FIELD(EditPartRecord, totalCount, call.ram, r[16].uw[0]));
                        r[3].ud[0] = sx(r[4].uw[0] - DC_FIELD(EditPartRecord, placedCount, call.ram, r[16].uw[0]));
                        r[3].ud[0] = sx((r[3].uw[0] << 2) + r[3].uw[0]);
                        r[2].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 2);
                        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[4].uw[0]);
                        if (r[4].ud[0] == 0)
                        {
                            call.ctx->pc = 0x17c848; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                        }
                        r[17].ud[0] = call.ctx->lo;
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3d0) = 0x1ca0;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3d4) = 0xbf8;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3d8) = 0x680;
                        r[2].ud[0] = 0x70;
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3dc) = r[2].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0x3d0);
                        r[5].ud[0] = 0x14;
                        r[6] = r[5];
                        r[7] = r[5];
                        r[8].ud[0] = 0x80;
                        if (call.callGuest(8, 0x12fa70, 0x17c88c))
                            return;
                    L17c88c:
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3e0) = 0x1cc0;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3e4) = 0xc08;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3e8) = 0x640;
                        r[2].ud[0] = 0x50;
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3ec) = r[2].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0x3e0);
                        r[5].ud[0] = 0x64;
                        r[6] = r[5];
                        r[7] = r[5];
                        r[8].ud[0] = 0x80;
                        if (call.callGuest(8, 0x12fa70, 0x17c8c8))
                            return;
                    L17c8c8:
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3f0) = 0x1cc0;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3f4) = 0xc08;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3f8) = r[17].uw[0] << 4;
                        r[2].ud[0] = 0x50;
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3fc) = r[2].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0x3f0);
                        r[5].ud[0] = 0xb4;
                        r[6].ud[0] = 0x64;
                        r[7].ud[0] = 0x28;
                        r[8].ud[0] = 0x80;
                        if (call.callGuest(8, 0x12fa70, 0x17c904))
                            return;
                    L17c904:
                        r[4] = r[16];
                        r[5].ud[0] = 0x1cc;
                        r[6].ud[0] = 0x181;
                        r[7].ud[0] = 0x80;
                        if (call.callGuest(8, 0x2192f0, 0x17c91c)) // DrawAtraBuildNum__FP14EDITPARTS_INFOiii
                            return;
                    }
                }
            }
        L17c91c:
            if (call.callGuest(8, 0x189860, 0x17c924))
                return;
        L17c924:
            r[3].ud[0] = sx(w.edBlackFrame);
            if (r[3].ud[0] != 0)
            {
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x400) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x404) = 0;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x408) = 0x2800;
                r[2].ud[0] = 0xe00;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x40c) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x400);
                r[5] = {};
                r[6] = {};
                r[7] = {};
                r[8].ud[0] = 0x80;
                if (call.callGuest(8, 0x12fa70, 0x17c964))
                    return;
            }
        L17c964:
            w.edBlackFrame = 0;
        }
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x18);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x14);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp() + 0x10);
        call.close(0x430, saves);
    }
    DC_RESUMES(0x17b7d0, 0x17b864, 0x17b8c0, 0x17b8d8, 0x17b8ec, 0x17b8f8, 0x17b94c, 0x17b95c, 0x17b96c, 0x17b97c,
               0x17b9a0, 0x17b9d4, 0x17b9f8, 0x17ba24, 0x17ba3c, 0x17ba50, 0x17ba5c, 0x17ba6c, 0x17ba90, 0x17bac4,
               0x17bae8, 0x17bb14, 0x17bb1c, 0x17bb2c, 0x17bb38, 0x17bb50, 0x17bb64, 0x17bb74, 0x17bc0c, 0x17bc40,
               0x17bc68, 0x17bc7c, 0x17bca8, 0x17bcb8, 0x17bcc4, 0x17bcd4, 0x17bcfc, 0x17bd18, 0x17bd20, 0x17bd34,
               0x17bd4c, 0x17bd68, 0x17bdf0, 0x17be04, 0x17be70, 0x17be84, 0x17be10, 0x17bec4, 0x17bed8, 0x17bf0c,
               0x17bf58, 0x17bfe4, 0x17bff4, 0x17c028, 0x17c038, 0x17c050, 0x17c068, 0x17c0dc, 0x17c0f8, 0x17c108,
               0x17c130, 0x17c194, 0x17c074, 0x17c000, 0x17c1dc, 0x17c204, 0x17c214, 0x17c228, 0x17c238, 0x17c250,
               0x17c2b0, 0x17c2bc, 0x17c2e4, 0x17c2f0, 0x17c328, 0x17c334, 0x17c34c, 0x17c364, 0x17c39c, 0x17c3a8,
               0x17c3c0, 0x17c3d8, 0x17c3e8, 0x17c40c, 0x17c428, 0x17c440, 0x17c3f4, 0x17c474, 0x17c488, 0x17c498,
               0x17c4c4, 0x17c5cc, 0x17c5a0, 0x17c4d8, 0x17c4ec, 0x17c4f8, 0x17c508, 0x17c518, 0x17c578, 0x17c55c,
               0x17c5a8, 0x17c5c0, 0x17c5ec, 0x17c604, 0x17c60c, 0x17c630, 0x17c654, 0x17c664, 0x17c674, 0x17c684,
               0x17c6a0, 0x17c6b8, 0x17c6d0, 0x17c6ec, 0x17c6fc, 0x17c70c, 0x17c75c, 0x17c76c, 0x17c78c, 0x17c79c,
               0x17c7b4, 0x17c7c8, 0x17c7d0, 0x17c7d8, 0x17c810, 0x17c88c, 0x17c8c8, 0x17c904, 0x17c91c, 0x17c924,
               0x17c964);

    // void DrawSysGra(): the town editor's 2D over the frame, unless gp - 0x70BC is set: texture group 0x14 reloaded,
    // the event points' cursor (EdDrawSysCursor, the ground's + 0x23260, 0x100), the clock unless fishing
    // (FishingDrawCheck, EdDrawClock(0, 0)), the day (DrawDay); in event modes 9 and 10 (gameMode), or while paused
    // (edPaused, which EdEventMode sets), a dark box over the screen (MGFillBox, alpha 0x40) and the "pause" sprite
    // (.sdata gp - 0x7878, 128 x 40 at 256, 204) with the filter off. Its texture reload, MGFillBox, GetVif1Packet and
    // set2DSprite are GS-era calls the port runs natively.
    DC_ROUTINE(0x17d9f0, "DrawSysGra__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x17da20: goto L17da20;
        case 0x17da3c: goto L17da3c;
        case 0x17da44: goto L17da44;
        case 0x17da5c: goto L17da5c;
        case 0x17da64: goto L17da64;
        case 0x17dacc: goto L17dacc;
        case 0x17dad8: goto L17dad8;
        case 0x17db10: goto L17db10;
        case 0x17db2c: goto L17db2c;
        case 0x17db48: goto L17db48;
        default: break;
        }
        call.open(0x60, saves);
        r[3].ud[0] = sx(gpWord(call, -0x70bc));
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[6].ud[0] = 0x14;
            if (call.callGuest(8, 0x133070, 0x17da20)) // CTextureManager::ReloadTexture
                return;
        L17da20:
            r[2].ud[0] = sx(world().editMapList);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = r[1].ud[0] | 0x3260;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5].ud[0] = 0x100;
            if (call.callGuest(8, 0x17cbf0, 0x17da3c)) // EdDrawSysCursor
                return;
        L17da3c:
            if (call.callGuest(8, 0x1775c0, 0x17da44)) // FishingDrawCheck
                return;
        L17da44:
            if (r[2].ud[0] == 0)
            {
                r[4] = {};
                r[5] = {};
                if (call.callGuest(8, 0x17db60, 0x17da5c)) // EdDrawClock
                    return;
            }
        L17da5c:
            if (call.callGuest(8, 0x17d040, 0x17da64)) // DrawDay
                return;
        L17da64:
            r[4].ud[0] = sx(call.sp() + 0x58);
            f[0] = gpWord(call, -0x7878);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x7874))));
            word(call, r[4].uw[0]) = f[0];
            half(call, r[4].uw[0] + 0x4) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = sx(world().gameMode);
            r[3].ud[0] = sx(r[3].uw[0] - 0x9);
            r[1].ud[0] = r[3].ud[0] < 0x2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = sx(w.edPaused);
                if (r[3].ud[0] == 0)
                    goto L17db48;
            }
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x20) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x24) = 0;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x28) = 0x2800;
            r[2].ud[0] = 0xe00;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2c) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[5] = {};
            r[6] = {};
            r[7] = {};
            r[8].ud[0] = 0x40;
            if (call.callGuest(8, 0x12fa70, 0x17dacc)) // MGFillBox
                return;
        L17dacc:
            r[4] = {};
            if (call.callGuest(8, 0x15bc10, 0x17dad8)) // setbilinear
                return;
        L17dad8:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x40) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x44) = 0;
            r[4].ud[0] = 0x80;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x48) = r[4].uw[0];
            r[3].ud[0] = 0x28;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4c) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x30) = 0x100;
            r[2].ud[0] = 0xcc;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x34) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x38) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3c) = r[3].uw[0];
            if (call.callGuest(8, 0x12e280, 0x17db10)) // GetVif1Packet
                return;
        L17db10:
            r[16] = r[2];
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = sx(call.sp() + 0x58);
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x17db2c)) // CTextureManager::GetTexture
                return;
        L17db2c:
            r[4] = r[16];
            r[5] = r[2];
            r[6].ud[0] = sx(call.sp() + 0x30);
            r[7].ud[0] = sx(call.sp() + 0x40);
            r[8].ud[0] = 0x80;
            if (call.callGuest(8, 0x15c310, 0x17db48)) // set2DSprite
                return;
        }
    L17db48:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x17d9f0, 0x17da20, 0x17da3c, 0x17da44, 0x17da5c, 0x17da64, 0x17dacc, 0x17dad8, 0x17db10, 0x17db2c,
               0x17db48);

    // void EdDrawOffAll(): the town's drawing off (edDrawOff: MainDraw, the interior's and EditInit's read it).
    DC_ROUTINE(0x178120, "EdDrawOffAll__Fv", leaf, none)
    {
        call.ctx->r[3].ud[0] = 1;
        world().edDrawOff = 1;
    }

    // void EdDrawOnAll(): the town's drawing back on.
    DC_ROUTINE(0x178130, "EdDrawOnAll__Fv", leaf, none) { world().edDrawOff = 0; }

    // void CheckKeyLock(): an event started by the run check locks the keys (edEventLock): the key mode 0 while an
    // event runs or the town state is 2 and up.
    DC_ROUTINE(0x177f40, "CheckKeyLock__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x177f50: goto L177f50;
        case 0x177f88: goto L177f88;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x177ec0, 0x177f50)) // run_event_check
            return;
    L177f50:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 1;
            w.edEventLock = r[3].uw[0];
        }
        r[3].ud[0] = sx(w.edEventLock);
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = sx(world().edFrames);
            r[1].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto L177f88;
        }
        r[4] = {};
        if (call.callGuest(8, 0x1697f0, 0x177f88)) // EdSetKeyMode
            return;
    L177f88:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x177f40, 0x177f50, 0x177f88);

    // void EdSetFlag(): the town's flags for the frame from its state, the event lock and the menus.
    DC_ROUTINE(0x177fa0, "EdSetFlag__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x177fb4: goto L177fb4;
        case 0x177fdc: goto L177fdc;
        case 0x177ff0: goto L177ff0;
        case 0x17801c: goto L17801c;
        default: break;
        }
        call.open(0x10, saves);
        w.edEventLock = 0;
        if (call.callGuest(8, 0x177ec0, 0x177fb4)) // run_event_check
            return;
    L177fb4:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            w.edEventLock = r[2].uw[0];
        }
        r[2].ud[0] = sx(w.edEventLock);
        if (r[2].ud[0] != 0)
        {
            r[4] = {};
            if (call.callGuest(8, 0x1697f0, 0x177fdc)) // EdSetKeyMode
                return;
        L177fdc:
        }
        else
        {
            r[4].ud[0] = 0xffff;
            if (call.callGuest(8, 0x1697f0, 0x177ff0)) // EdSetKeyMode
                return;
        }
    L177ff0:
        r[2].ud[0] = (sx(world().gameMode) ^ 0x1) < 0x1 ? 1 : 0;
        world().drawNpcCursor = r[2].uw[0];
        r[2].ud[0] = sx(w.edEventLock);
        if (r[2].ud[0] != 0)
        {
            world().drawNpcCursor = 0;
        }
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x17801c)) // CSaveData::GetConfigData
            return;
    L17801c:
        r[3].ud[0] = 0 < sx(DC_FIELD(CSaveData, clockOption, call.ram, r[2].uw[0])) ? 1 : 0;
        r[3].ud[0] = (r[3].ud[0] ^ 0x1) & 0xff;
        world().drawClock = r[3].uw[0];
        r[3].ud[0] = sx(w.edEventLock);
        if (r[3].ud[0] != 0)
        {
            world().drawClock = 0;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x177fa0, 0x177fb4, 0x177fdc, 0x177ff0, 0x17801c);

    // void EdDrawSky(float, CFrameVu1 **, CFrame **, CFrameVu1 *, CCamera *, int *): the town's sky drawn by the time
    // of day (its models' place, scale and turn, the sun and the clouds, their ambient light).
    DC_ROUTINE(0x187f90, "EdDrawSky__FfPP9CFrameVu1PP6CFrameP9CFrameVu1P7CCameraPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x187ff0: goto L187ff0;
        case 0x18801c: goto L18801c;
        case 0x1880b0: goto L1880b0;
        case 0x1880f0: goto L1880f0;
        case 0x18812c: goto L18812c;
        case 0x188154: goto L188154;
        case 0x188160: goto L188160;
        case 0x188178: goto L188178;
        case 0x1881a4: goto L1881a4;
        case 0x1881b0: goto L1881b0;
        case 0x1881c4: goto L1881c4;
        case 0x1881d4: goto L1881d4;
        case 0x1884d8: goto L1884d8;
        case 0x188500: goto L188500;
        case 0x188524: goto L188524;
        case 0x188540: goto L188540;
        case 0x188550: goto L188550;
        case 0x18855c: goto L18855c;
        case 0x188584: goto L188584;
        case 0x188590: goto L188590;
        case 0x1885ac: goto L1885ac;
        case 0x1885bc: goto L1885bc;
        case 0x1885c8: goto L1885c8;
        case 0x1885ec: goto L1885ec;
        case 0x188618: goto L188618;
        case 0x188624: goto L188624;
        case 0x18879c: goto L18879c;
        case 0x1887b4: goto L1887b4;
        case 0x1887d0: goto L1887d0;
        case 0x1887dc: goto L1887dc;
        case 0x1887ec: goto L1887ec;
        case 0x188808: goto L188808;
        case 0x188824: goto L188824;
        case 0x188830: goto L188830;
        case 0x18883c: goto L18883c;
        case 0x18887c: goto L18887c;
        case 0x188890: goto L188890;
        case 0x1888b0: goto L1888b0;
        case 0x188980: goto L188980;
        case 0x188990: goto L188990;
        case 0x1889ac: goto L1889ac;
        case 0x1889bc: goto L1889bc;
        case 0x1889c8: goto L1889c8;
        case 0x1889d4: goto L1889d4;
        default: break;
        }
        call.open(0x160, saves);
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[23] = f[12];
        r[18] = r[4];
        r[20] = r[5];
        r[21] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        r[4].ud[0] = sx(call.sp() + 0x100);
        if (call.callGuest(8, 0x1218a8, 0x187ff0)) // sceVu0UnitMatrix
            return;
    L187ff0:
        DC_MEMBER(FMatrix, m31, call.ram, call.sp() + 0x134) = bozo::ps2f::fromInt(0x834u);
        r[2].ud[0] = 0x40400000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[23], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x18801c)) // fptosi
            return;
    L18801c:
        DC_MEMBER(EdDrawSkyFrame, period, call.ram, call.sp() + 0xdc) = r[2].uw[0];
        r[2].ud[0] = sx(DC_MEMBER(EdDrawSkyFrame, period, call.ram, call.sp() + 0xdc));
        r[30].ud[0] = sx(r[2].uw[0] + 0x1);
        r[3].ud[0] = sx(r[2].uw[0] - 0x1);
        r[2].ud[0] = sx(DC_FIELD(EditMapInfo, timeStop, call.ram, world().editMapList));
        if (r[2].ud[0] != 0)
        {
            f[23] = 0;
            DC_MEMBER(EdDrawSkyFrame, period, call.ram, call.sp() + 0xdc) = 0;
            r[30] = {};
            r[3] = {};
        }
        r[1].ud[0] = sd(r[30].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[30] = {};
        }
        if (sd(r[3].ud[0]) >= 0)
            goto L188064;
    L188064:
        DC_MEMBER(EdDrawSkyFrame, skyNow, call.ram, call.sp() + 0xb0) = word(call, r[18].uw[0] + (DC_MEMBER(EdDrawSkyFrame, period, call.ram, call.sp() + 0xdc) << 2));
        DC_MEMBER(EdDrawSkyFrame, skyNext, call.ram, call.sp() + 0xc0) = word(call, r[18].uw[0] + (r[30].uw[0] << 2));
        r[2].ud[0] = sx(DC_MEMBER(EdDrawSkyFrame, skyNow, call.ram, call.sp() + 0xb0));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_MEMBER(EdDrawSkyFrame, skyNext, call.ram, call.sp() + 0xc0));
            if (r[2].ud[0] != 0)
                goto L1880a0;
        }
    L1880a0:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, 0x124670, 0x1880b0)) // CCamera::GetPos
            return;
    L1880b0:
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        if (r[2].ud[0] == 0)
        {
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x140) = 0;
        }
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x4));
        if (r[2].ud[0] == 0)
        {
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x144) = 0;
        }
        r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x8));
        if (r[2].ud[0] == 0)
        {
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x148) = 0;
        }
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[5].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, 0x121830, 0x1880f0)) // sceVu0CopyVector
            return;
    L1880f0:
        f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x154);
        f[0] = bozo::fsub(call.ctx, f[1], 0x42480000u);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x154) = f[0];
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).skyFlag = r[2].uw[0];
        if (r[21].ud[0] != 0)
        {
            r[4] = r[21];
            r[5].ud[0] = sx(call.sp() + 0x150);
            if (call.callGuest(8, 0x127ee0, 0x18812c)) // CFrame::SetPosition
                return;
        }
    L18812c:
        if (r[21].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            f[12] = r[2].uw[0];
            f[13] = f[12];
            f[14] = f[12];
            r[4] = r[21];
            if (call.callGuest(8, 0x127f50, 0x188154)) // CFrame::SetScale
                return;
        }
    L188154:
        r[4] = r[21];
        if (call.callGuest(8, 0x12ed80, 0x188160)) // MGDraw
            return;
    L188160:
        if (r[21].ud[0] != 0)
        {
            r[4] = r[21];
            r[5].ud[0] = sx(call.sp() + 0x150);
            if (call.callGuest(8, 0x127ee0, 0x188178)) // CFrame::SetPosition
                return;
        }
    L188178:
        if (r[21].ud[0] != 0)
        {
            f[14] = 0x3f800000;
            f[12] = f[14];
            r[2].ud[0] = 0xffffffffbf800000ull;
            f[13] = r[2].uw[0];
            r[4] = r[21];
            if (call.callGuest(8, 0x127f50, 0x1881a4)) // CFrame::SetScale
                return;
        }
    L1881a4:
        r[4] = r[21];
        if (call.callGuest(8, 0x12ed80, 0x1881b0)) // MGDraw
            return;
    L1881b0:
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).skyFlag = 0;
        r[4].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x12dd30, 0x1881c4)) // MGGetAmbient
            return;
    L1881c4:
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x121830, 0x1881d4)) // sceVu0CopyVector
            return;
    L1881d4:
        r[16] = {};
        r[18].ud[0] = 2;
        r[2].ud[0] = 0x41100000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[23], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L188218;
        }
        r[2].ud[0] = 0x41400000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[23], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L188218;
        }
        r[18].ud[0] = 3;
    L188218:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[23], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L188250;
        }
        r[2].ud[0] = 0x40600000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[23], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L188250;
        }
        r[18] = {};
    L188250:
        r[2].ud[0] = 0x40600000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[23], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L18828c;
        }
        r[2].ud[0] = 0x40b00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[23], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L18828c;
        }
        r[18].ud[0] = 1;
    L18828c:
        r[23].ud[0] = sx(r[18].uw[0] + 0x1);
        r[1].ud[0] = sd(r[23].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[23] = {};
        }
        r[22].ud[0] = sx(word(call, r[20].uw[0] + (r[18].uw[0] << 2)));
        r[19].ud[0] = sx(word(call, r[20].uw[0] + (r[23].uw[0] << 2)));
        r[17].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
        r[2].ud[0] = sx(DC_FIELD(EditMapInfo, timeStop, call.ram, world().editMapList));
        if (r[2].ud[0] != 0)
        {
            r[23] = {};
            r[18] = {};
            r[19].ud[0] = sx(DC_FIELD(CFrame, collisionFlags, call.ram, r[20].uw[0]));
            r[22] = r[19];
            r[17] = r[19];
        }
        if (r[22].ud[0] != 0)
        {
            if (r[19].ud[0] != 0)
            {
                if (r[17].ud[0] != 0)
                    goto L1882f8;
            }
        }
    L1882f8:
        r[2].ud[0] = 0x41380000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[23], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L18835c;
        }
        r[2].ud[0] = 0x41400000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[23], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L18835c;
        }
        f[1] = bozo::fmul(call.ctx, 0x43000000u, bozo::fsub(call.ctx, f[0], f[23]));
        r[2].ud[0] = 0x40000000;
        f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[1]);
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0xec) = f[0];
        r[16].ud[0] = 1;
    L18835c:
        r[2].ud[0] = 0x40400000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[23], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1883c0;
        }
        r[2].ud[0] = 0x40600000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[23], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1883c0;
        }
        f[1] = bozo::fmul(call.ctx, 0x43000000u, bozo::fsub(call.ctx, f[0], f[23]));
        r[2].ud[0] = 0x40000000;
        f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[1]);
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0xec) = f[0];
        r[16].ud[0] = 1;
    L1883c0:
        r[20].ud[0] = sx(call.sp() + 0xec);
        f[20] = DC_MEMBER(FVector, w, call.ram, r[20].uw[0]);
        f[1] = f[23];
        r[2].ud[0] = 0x41200000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[23], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1883f8;
        }
        r[2].ud[0] = 0x41400000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fsub(call.ctx, f[23], f[0]);
    L1883f8:
        r[2].ud[0] = 0x40c00000;
        f[2] = gpWord(call, -0x7ed8);
        f[1] = bozo::fmul(call.ctx, f[2], bozo::fdiv(call.ctx, bozo::fadd(call.ctx, 0x40000000u, f[1]), r[2].uw[0]));
        f[0] = gpWord(call, -0x7f38);
        f[21] = bozo::fsub(call.ctx, f[1], f[0]);
        {
            const bool c = bozo::ps2f::le(f[21], f[2]);
            call.leaveCondition(c);
            if (c)
                goto L188440;
        }
        f[0] = gpWord(call, -0x7cc8);
        f[21] = bozo::fsub(call.ctx, f[21], f[0]);
    L188440:
        f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7ed8), bozo::fdiv(call.ctx, bozo::fsub(call.ctx, f[23], 0x40800000u), 0x40c00000u));
        f[1] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7f38));
        f[0] = gpWord(call, -0x7cf8);
        f[22] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 2;
        if (r[18].ud[0] != r[2].ud[0])
        {
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[21], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1884a8;
            }
            f[1] = f[21] ^ 0x80000000;
            goto L1884ac;
        L1884a8:
            f[1] = f[21];
        L1884ac:
            f[0] = gpWord(call, -0x7eec);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1885c8;
            }
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[6].ud[0] = 7;
            if (call.callGuest(8, 0x133070, 0x1884d8)) // CTextureManager::ReloadTexture
                return;
        L1884d8:
            if (r[16].ud[0] != 0)
            {
                r[2].ud[0] = 0x43000000;
                f[0] = bozo::fsub(call.ctx, r[2].uw[0], f[20]);
                DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]) = f[0];
                r[4].ud[0] = sx(call.sp() + 0xe0);
                if (call.callGuest(8, 0x12dd00, 0x188500)) // MGSetAmbient
                    return;
            L188500:
                r[2].ud[0] = 2;
                if (r[23].ud[0] != r[2].ud[0])
                {
                    if (r[19].ud[0] != 0)
                    {
                        r[4] = r[19];
                        r[5].ud[0] = sx(call.sp() + 0x100);
                        if (call.callGuest(8, 0x128560, 0x188524)) // C::SetTransMatrix
                            return;
                    L188524:
                        f[13] = 0;
                        f[12] = f[13];
                        r[4] = r[19];
                        f[14] = f[21];
                        if (call.callGuest(8, 0x128dc0, 0x188540)) // CFrame::SetRotation
                            return;
                    L188540:
                        r[4] = r[19];
                        r[5].ud[0] = sx(call.sp() + 0x140);
                        if (call.callGuest(8, 0x127ee0, 0x188550)) // CFrame::SetPosition
                            return;
                    L188550:
                        r[4] = r[19];
                        if (call.callGuest(8, 0x12ed80, 0x18855c)) // MGDraw
                            return;
                    }
                }
            }
        L18855c:
            DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]) = f[20];
            r[2].ud[0] = 2;
            if (r[18].ud[0] != r[2].ud[0])
            {
                if (r[22].ud[0] != 0)
                {
                    r[4] = r[22];
                    r[5].ud[0] = sx(call.sp() + 0x100);
                    if (call.callGuest(8, 0x128560, 0x188584)) // C::SetTransMatrix
                        return;
                L188584:
                    r[4].ud[0] = sx(call.sp() + 0xe0);
                    if (call.callGuest(8, 0x12dd00, 0x188590)) // MGSetAmbient
                        return;
                L188590:
                    f[13] = 0;
                    f[12] = f[13];
                    r[4] = r[22];
                    f[14] = f[21];
                    if (call.callGuest(8, 0x128dc0, 0x1885ac)) // CFrame::SetRotation
                        return;
                L1885ac:
                    r[4] = r[22];
                    r[5].ud[0] = sx(call.sp() + 0x140);
                    if (call.callGuest(8, 0x127ee0, 0x1885bc)) // CFrame::SetPosition
                        return;
                L1885bc:
                    r[4] = r[22];
                    if (call.callGuest(8, 0x12ed80, 0x1885c8)) // MGDraw
                        return;
                }
            }
        }
    L1885c8:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).skyFlag = r[2].uw[0];
        if (r[21].ud[0] != 0)
        {
            r[4] = r[21];
            r[5].ud[0] = sx(call.sp() + 0x150);
            if (call.callGuest(8, 0x127ee0, 0x1885ec)) // CFrame::SetPosition
                return;
        }
    L1885ec:
        if (r[21].ud[0] != 0)
        {
            r[2].ud[0] = 0xffffffffbf800000ull;
            f[13] = r[2].uw[0];
            r[2].ud[0] = 0x3f800000;
            f[12] = r[2].uw[0];
            f[14] = f[12];
            r[4] = r[21];
            if (call.callGuest(8, 0x127f50, 0x188618)) // CFrame::SetScale
                return;
        }
    L188618:
        r[4] = r[21];
        if (call.callGuest(8, 0x12ed80, 0x188624)) // MGDraw
            return;
    L188624:
        r[1].ud[0] = 0x1c70000;
        mgRenderInfo(call.ram).skyFlag = 0;
        r[3].ud[0] = 0x43000000;
        DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]) = r[3].uw[0];
        r[16] = {};
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[23], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L188688;
        }
        r[2].ud[0] = 0x40400000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[23], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L188688;
        }
        f[1] = r[3].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], bozo::fsub(call.ctx, f[0], f[23]));
        DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]) = f[0];
        r[16].ud[0] = 1;
    L188688:
        r[2].ud[0] = 0x40a00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[23], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1886dc;
        }
        r[2].ud[0] = 0x40c00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[23], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1886dc;
        }
        r[2].ud[0] = 0x43000000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], bozo::fsub(call.ctx, f[0], f[23]));
        DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]) = f[0];
        r[16].ud[0] = 1;
    L1886dc:
        r[2].ud[0] = 0x41000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[23], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L188730;
        }
        r[2].ud[0] = 0x41100000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[23], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L188730;
        }
        r[2].ud[0] = 0x43000000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fmul(call.ctx, f[1], bozo::fsub(call.ctx, f[0], f[23]));
        DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]) = f[0];
        r[16].ud[0] = 1;
    L188730:
        r[2].ud[0] = 0x41300000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[23], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L188770;
        }
        f[1] = 0x43000000;
        r[2].ud[0] = 0x41400000;
        f[0] = bozo::fmul(call.ctx, f[1], bozo::fsub(call.ctx, r[2].uw[0], f[23]));
        DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]) = f[0];
        r[16].ud[0] = 1;
    L188770:
        f[20] = DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]);
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = 0x43000000;
            f[0] = bozo::fsub(call.ctx, r[2].uw[0], f[20]);
            DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]) = f[0];
            r[4].ud[0] = sx(call.sp() + 0xe0);
            if (call.callGuest(8, 0x12dd00, 0x18879c)) // MGSetAmbient
                return;
        L18879c:
            r[6].ud[0] = sx(r[30].uw[0] + 0x3);
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            if (call.callGuest(8, 0x133070, 0x1887b4)) // CTextureManager::ReloadTexture
                return;
        L1887b4:
            r[2].ud[0] = sx(DC_MEMBER(EdDrawSkyFrame, skyNext, call.ram, call.sp() + 0xc0));
            if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                r[5].ud[0] = sx(call.sp() + 0x140);
                if (call.callGuest(8, 0x127ee0, 0x1887d0)) // CFrame::SetPosition
                    return;
            }
        L1887d0:
            r[4].ud[0] = sx(DC_MEMBER(EdDrawSkyFrame, skyNext, call.ram, call.sp() + 0xc0));
            if (call.callGuest(8, 0x12ed80, 0x1887dc)) // MGDraw
                return;
        }
    L1887dc:
        DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]) = f[20];
        r[4].ud[0] = sx(call.sp() + 0xe0);
        if (call.callGuest(8, 0x12dd00, 0x1887ec)) // MGSetAmbient
            return;
    L1887ec:
        r[6].ud[0] = sx(DC_MEMBER(EdDrawSkyFrame, period, call.ram, call.sp() + 0xdc) + 0x3);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0;
        if (call.callGuest(8, 0x133070, 0x188808)) // CTextureManager::ReloadTexture
            return;
    L188808:
        r[2].ud[0] = sx(DC_MEMBER(EdDrawSkyFrame, skyNow, call.ram, call.sp() + 0xb0));
        if (r[2].ud[0] != 0)
        {
            r[4] = r[2];
            r[5].ud[0] = sx(call.sp() + 0x140);
            if (call.callGuest(8, 0x127ee0, 0x188824)) // CFrame::SetPosition
                return;
        }
    L188824:
        r[4].ud[0] = sx(DC_MEMBER(EdDrawSkyFrame, skyNow, call.ram, call.sp() + 0xb0));
        if (call.callGuest(8, 0x12ed80, 0x188830)) // MGDraw
            return;
    L188830:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x12dd00, 0x18883c)) // MGSetAmbient
            return;
    L18883c:
        r[2].ud[0] = 2;
        if (r[18].ud[0] == r[2].ud[0])
        {
            if (r[17].ud[0] != 0)
            {
                DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]) = 0;
                r[2].ud[0] = 0x40b00000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[23], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1889c8;
                }
                f[12] = f[23];
                if (call.callGuest(8, 0x111240, 0x18887c)) // fptodp
                    return;
            L18887c:
                r[3].ud[0] = 0x40220000;
                r[5].ud[0] = r[3].ud[0] << 32;
                r[4] = r[2];
                if (call.callGuest(8, 0x100110, 0x188890)) // _dpflt
                    return;
            L188890:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[5].ud[0] = 0;
                    r[6].ud[0] = 7;
                    if (call.callGuest(8, 0x133070, 0x1888b0)) // CTextureManager::ReloadTexture
                        return;
                L1888b0:
                    r[3].ud[0] = 0x43000000;
                    DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]) = r[3].uw[0];
                    r[2].ud[0] = 0x40b00000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[23], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L188914;
                    }
                    r[2].ud[0] = 0x40c00000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[23], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L188914;
                    }
                    f[2] = r[3].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[2], bozo::fsub(call.ctx, f[0], f[23]));
                    r[2].ud[0] = 0x40000000;
                    f[0] = bozo::fsub(call.ctx, f[2], bozo::fmul(call.ctx, r[2].uw[0], f[1]));
                    DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]) = f[0];
                L188914:
                    r[2].ud[0] = 0x41080000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[23], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L188974;
                    }
                    r[2].ud[0] = 0x41100000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[23], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L188974;
                    }
                    f[1] = bozo::fmul(call.ctx, 0x43000000u, bozo::fsub(call.ctx, f[0], f[23]));
                    r[2].ud[0] = 0x40000000;
                    f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[1]);
                    DC_MEMBER(EdDrawSkyFrame, ambient.w, call.ram, r[20].uw[0]) = f[0];
                L188974:
                    r[4].ud[0] = sx(call.sp() + 0xe0);
                    if (call.callGuest(8, 0x12dd00, 0x188980)) // MGSetAmbient
                        return;
                L188980:
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x100);
                    if (call.callGuest(8, 0x128560, 0x188990)) // C::SetTransMatrix
                        return;
                L188990:
                    f[13] = 0;
                    f[12] = f[13];
                    r[4] = r[17];
                    f[14] = f[22];
                    if (call.callGuest(8, 0x128dc0, 0x1889ac)) // CFrame::SetRotation
                        return;
                L1889ac:
                    r[4] = r[17];
                    r[5].ud[0] = sx(call.sp() + 0x140);
                    if (call.callGuest(8, 0x127ee0, 0x1889bc)) // CFrame::SetPosition
                        return;
                L1889bc:
                    r[4] = r[17];
                    if (call.callGuest(8, 0x12ed80, 0x1889c8)) // MGDraw
                        return;
                }
            }
        }
    L1889c8:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x12dd00, 0x1889d4)) // MGSetAmbient
            return;
    L1889d4:
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x160, saves);
    }
    DC_RESUMES(0x187f90, 0x187ff0, 0x18801c, 0x1880b0, 0x1880f0, 0x18812c, 0x188154, 0x188160, 0x188178, 0x1881a4,
               0x1881b0, 0x1881c4, 0x1881d4, 0x1884d8, 0x188500, 0x188524, 0x188540, 0x188550, 0x18855c, 0x188584,
               0x188590, 0x1885ac, 0x1885bc, 0x1885c8, 0x1885ec, 0x188618, 0x188624, 0x18879c, 0x1887b4, 0x1887d0,
               0x1887dc, 0x1887ec, 0x188808, 0x188824, 0x188830, 0x18883c, 0x18887c, 0x188890, 0x1888b0, 0x188980,
               0x188990, 0x1889ac, 0x1889bc, 0x1889c8, 0x1889d4);

    // void EdDrawClock(int, int): the towns' day clock drawn, top right (its face and its hand).
    DC_ROUTINE(0x17db60, "EdDrawClock__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x17dbb4: goto L17dbb4;
        case 0x17dbc0: goto L17dbc0;
        case 0x17dbf8: goto L17dbf8;
        case 0x17dc18: goto L17dc18;
        case 0x17dc34: goto L17dc34;
        case 0x17dca4: goto L17dca4;
        case 0x17dcc4: goto L17dcc4;
        case 0x17dcec: goto L17dcec;
        default: break;
        }
        call.open(0x90, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        r[16] = r[5];
        r[3].ud[0] = sx(world().drawClock);
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_FIELD(EditMapInfo, timeStop, call.ram, world().editMapList));
            if (r[3].ud[0] == 0)
            {
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[5].ud[0] = 0;
                r[6].ud[0] = 0x14;
                if (call.callGuest(8, 0x133070, 0x17dbb4)) // CTextureManager::ReloadTexture
                    return;
            L17dbb4:
                r[4] = {};
                if (call.callGuest(8, 0x15bc10, 0x17dbc0)) // setbilinear
                    return;
            L17dbc0:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = 0;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = 0;
                r[4].ud[0] = 0x58;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[4].uw[0];
                r[3].ud[0] = 0x50;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[3].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = r[17].uw[0] + 0x208;
                r[2].ud[0] = sx(r[16].uw[0] + 0xe);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x54) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x58) = r[4].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x5c) = r[3].uw[0];
                if (call.callGuest(8, 0x12e280, 0x17dbf8)) // GetVif1Packet
                    return;
            L17dbf8:
                r[18] = r[2];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29ac18;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x17dc18)) // CTextureManager::GetTexture
                    return;
            L17dc18:
                r[4] = r[18];
                r[5] = r[2];
                r[6].ud[0] = sx(call.sp() + 0x50);
                r[7].ud[0] = sx(call.sp() + 0x60);
                r[8].ud[0] = 0x80;
                if (call.callGuest(8, 0x15c310, 0x17dc34)) // set2DSprite
                    return;
            L17dc34:
                f[1] = bozo::fmul(call.ctx, 0x40000000u, bozo::fdiv(call.ctx, world().editNowTime, 0x41400000u));
                f[0] = gpWord(call, -0x7ed8);
                f[20] = bozo::fmul(call.ctx, f[0], f[1]);
                f[1] = gpWord(call, -0x7c80);
                f[0] = bozo::fsub(call.ctx, f[0], f[20]);
                f[20] = bozo::fadd(call.ctx, f[1], f[0]);
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = 0x58;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = 0;
                r[4].ud[0] = 0x16;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[4].uw[0];
                r[3].ud[0] = 0x28;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[3].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = r[17].uw[0] + 0x234;
                r[2].ud[0] = sx(r[16].uw[0] + 0x36);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[4].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[3].uw[0];
                if (call.callGuest(8, 0x12e280, 0x17dca4)) // GetVif1Packet
                    return;
            L17dca4:
                r[16] = r[2];
                r[2].ud[0] = 0x1c70000;
                r[4].ud[0] = 0x1c75870;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29ac18;
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x1312d0, 0x17dcc4)) // CTextureManager::GetTexture
                    return;
            L17dcc4:
                r[4] = r[16];
                r[5] = r[2];
                r[6].ud[0] = sx(call.sp() + 0x70);
                r[7].ud[0] = sx(call.sp() + 0x80);
                r[8].ud[0] = 0xc;
                r[9].ud[0] = 0x28;
                f[12] = f[20];
                r[10].ud[0] = 0x80;
                if (call.callGuest(8, 0x1831d0, 0x17dcec)) // set2DSpriteRot
                    return;
            }
        }
    L17dcec:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x90, saves);
    }
    DC_RESUMES(0x17db60, 0x17dbb4, 0x17dbc0, 0x17dbf8, 0x17dc18, 0x17dc34, 0x17dca4, 0x17dcc4, 0x17dcec);

    // EdLimitShadowLight(float (*)[4], float): a leaf (no calls).
    DC_ROUTINE(0x187f50, "EdLimitShadowLight__FPA4_ff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[1] = bozo::fmul(call.ctx, word(call, r[4].uw[0] + 0x10), f[12]);
        word(call, r[4].uw[0] + 0x10) = f[1];
        r[3].ud[0] = 0x3f800000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L187f7c;
        }
        word(call, r[4].uw[0] + 0x10) = r[3].uw[0];
    L187f7c:
        return;
    }

    // EdDrawLensFlare(float, CFrame **): it calls fptosi, EdCheckTime, CFrame::SearchFrame, CFrame::GetWorldPosition,
    // fptoui, MGRotTransPers2D, GetVif1Packet, CTextureManager::ReloadTexture and others.
    DC_ROUTINE(0x188a20, "EdDrawLensFlare__FfPP6CFrame", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x188a64: goto L188a64;
        case 0x188a84: goto L188a84;
        case 0x188ad4: goto L188ad4;
        case 0x188af8: goto L188af8;
        case 0x188b1c: goto L188b1c;
        case 0x188b3c: goto L188b3c;
        case 0x188b68: goto L188b68;
        case 0x188b94: goto L188b94;
        case 0x188bf0: goto L188bf0;
        case 0x188c24: goto L188c24;
        case 0x188c58: goto L188c58;
        case 0x188c70: goto L188c70;
        case 0x188cc8: goto L188cc8;
        case 0x188ce0: goto L188ce0;
        case 0x188cfc: goto L188cfc;
        case 0x188d20: goto L188d20;
        default: break;
        }
        call.open(0x90, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[22] = f[12];
        r[17] = r[4];
        r[2].ud[0] = 0x40400000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[22], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x188a64)) // fptosi
            return;
    L188a64:
        r[16] = r[2];
        f[13] = 0x41200000;
        r[2].ud[0] = 0x40800000;
        f[14] = r[2].uw[0];
        f[12] = f[22];
        if (call.callGuest(8, 0x187dd0, 0x188a84)) // EdCheckTime
            return;
    L188a84:
        if (r[2].ud[0] != 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] + (r[16].uw[0] << 2));
            r[3].ud[0] = sx(word(call, r[17].uw[0]));
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0x270000;
                r[3].ud[0] = 0x269a30;
                r[6].ud[0] = sx(call.sp() + 0x80);
                lq(call.ram, r[3].uw[0], &r[3]);
                sq(call.ram, r[6].uw[0], &r[3]);
                r[6] = {};
                if (r[16].ud[0] == 0)
                {
                    r[4].ud[0] = sx(word(call, r[17].uw[0]));
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29b0c8;
                    if (call.callGuest(8, 0x128700, 0x188ad4)) // CFrame::SearchFrame
                        return;
                L188ad4:
                    r[6] = r[2];
                }
                r[3].ud[0] = 1;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = sx(word(call, r[17].uw[0]));
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29b0d0;
                    if (call.callGuest(8, 0x128700, 0x188af8)) // CFrame::SearchFrame
                        return;
                L188af8:
                    r[6] = r[2];
                }
                r[3].ud[0] = 3;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = sx(word(call, r[17].uw[0]));
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29b0d8;
                    if (call.callGuest(8, 0x128700, 0x188b1c)) // CFrame::SearchFrame
                        return;
                L188b1c:
                    r[6] = r[2];
                }
                if (r[6].ud[0] != 0)
                {
                    r[4] = r[6];
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    r[6].ud[0] = sx(call.sp() + 0x80);
                    if (call.callGuest(8, 0x128d60, 0x188b3c)) // CFrame::GetWorldPosition
                        return;
                }
            L188b3c:
                f[1] = word(call, call.sp() + 0x64);
                r[3].ud[0] = 0xffffffffc2c80000ull;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L188d20;
                }
                f[12] = f[22];
                if (call.callGuest(8, 0x1110b0, 0x188b68)) // fptosi
                    return;
            L188b68:
                f[20] = bozo::fsub(call.ctx, f[22], bozo::ps2f::fromInt(r[2].uw[0]));
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                f[21] = bozo::fsub(call.ctx, f[0], f[20]);
                f[12] = f[22];
                if (call.callGuest(8, 0x1110b0, 0x188b94)) // fptosi
                    return;
            L188b94:
                r[6].ud[0] = sx(r[2].uw[0] + 0x1);
                r[3].ud[0] = sd(r[6].ud[0]) < 12 ? 1 : 0;
                if (r[3].ud[0] == 0)
                {
                    r[6] = {};
                }
                r[3].ud[0] = sx(r[2].uw[0] << 1);
                r[19].ud[0] = sx((r[3].uw[0] + r[2].uw[0]) << 2);
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = sx(0x269a40u + r[19].uw[0]);
                f[0] = DC_MEMBER(LensFlareColor, red, call.ram, r[2].uw[0]);
                call.ctx->facc = bozo::fmul(call.ctx, f[21], f[0]);
                r[18].ud[0] = sx(((r[6].uw[0] << 1) + r[6].uw[0]) << 2);
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = sx(0x269a40u + r[18].uw[0]);
                f[0] = DC_MEMBER(LensFlareColor, red, call.ram, r[2].uw[0]);
                f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[20], f[0]);
                if (call.callGuest(8, 0x111140, 0x188bf0)) // fptoui
                    return;
            L188bf0:
                r[16].ud[0] = r[2].ud[0] & 0xff;
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = sx(0x269a44u + r[19].uw[0]);
                f[0] = DC_MEMBER(LensFlareColor, green, call.ram, r[2].uw[0]);
                call.ctx->facc = bozo::fmul(call.ctx, f[21], f[0]);
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = sx(0x269a44u + r[18].uw[0]);
                f[0] = DC_MEMBER(LensFlareColor, green, call.ram, r[2].uw[0]);
                f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[20], f[0]);
                if (call.callGuest(8, 0x111140, 0x188c24)) // fptoui
                    return;
            L188c24:
                r[17].ud[0] = r[2].ud[0] & 0xff;
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = sx(0x269a48u + r[19].uw[0]);
                f[0] = DC_MEMBER(LensFlareColor, blue, call.ram, r[2].uw[0]);
                call.ctx->facc = bozo::fmul(call.ctx, f[21], f[0]);
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = sx(0x269a48u + r[18].uw[0]);
                f[0] = DC_MEMBER(LensFlareColor, blue, call.ram, r[2].uw[0]);
                f[12] = bozo::fmadd(call.ctx, call.ctx->facc, f[20], f[0]);
                if (call.callGuest(8, 0x111140, 0x188c58)) // fptoui
                    return;
            L188c58:
                r[18].ud[0] = r[2].ud[0] & 0xff;
                r[4].ud[0] = sx(call.sp() + 0x70);
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[6] = {};
                if (call.callGuest(8, 0x12e4e0, 0x188c70)) // MGRotTransPers2D
                    return;
            L188c70:
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1c70000;
                    mgPickZBuff(call.ram).on = 1u;
                    r[1].ud[0] = 0x1c70000;
                    mgPickZBuff(call.ram).x = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x70);
                    r[3].ud[0] = sx(DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x74));
                    r[1].ud[0] = 0x1c70000;
                    mgPickZBuff(call.ram).y = r[3].uw[0];
                    r[1].ud[0] = 0x1c70000;
                    r[4].ud[0] = sx(mgPickZBuff(call.ram).depth);
                    if (sd(r[4].ud[0]) >= 0)
                    {
                        r[3].ud[0] = sx(DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x78) + 0x64);
                        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[4].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            if (call.callGuest(8, 0x12e280, 0x188cc8)) // GetVif1Packet
                                return;
                        L188cc8:
                            r[3].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[5] = r[2];
                            r[6].ud[0] = 0x17;
                            if (call.callGuest(8, 0x133070, 0x188ce0)) // CTextureManager::ReloadTexture
                                return;
                        L188ce0:
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[2].ud[0] = 0x2a0000;
                            r[5].ud[0] = 0x29b0e0;
                            r[6].ud[0] = 0x17;
                            if (call.callGuest(8, 0x1312d0, 0x188cfc)) // CTextureManager::GetTexture
                                return;
                        L188cfc:
                            r[4] = r[2];
                            if (r[4].ud[0] != 0)
                            {
                                r[5].ud[0] = sx(call.sp() + 0x60);
                                r[6] = r[16];
                                r[7] = r[17];
                                r[8] = r[18];
                                if (call.callGuest(8, 0x158eb0, 0x188d20)) // LensFlare
                                    return;
                            }
                        }
                    }
                }
            }
        }
    L188d20:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x90, saves);
    }
    DC_RESUMES(0x188a20, 0x188a64, 0x188a84, 0x188ad4, 0x188af8, 0x188b1c, 0x188b3c, 0x188b68, 0x188b94, 0x188bf0,
               0x188c24, 0x188c58, 0x188c70, 0x188cc8, 0x188ce0, 0x188cfc, 0x188d20);

    // EdGetClock(): it calls InvertTime.
    DC_ROUTINE(0x178140, "EdGetClock__Fv", calls, v0)
    {
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x178154: goto L178154;
        default: break;
        }
        call.open(0x10, saves);
        f[12] = world().editNowTime;
        if (call.callGuest(8, 0x174150, 0x178154)) // InvertTime
            return;
    L178154:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x178140, 0x178154);

    // EdSetClock(float): it calls ConvertTime.
    DC_ROUTINE(0x178170, "EdSetClock__Ff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1781bc: goto L1781bc;
        default: break;
        }
        call.open(0x10, saves);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1781ac;
        }
        r[3].ud[0] = 0x41c00000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[12], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1781b4;
        }
    L1781ac:
        goto L1781c0;
    L1781b4:
        if (call.callGuest(8, 0x1740f0, 0x1781bc)) // ConvertTime
            return;
    L1781bc:
        world().editNowTime = f[0];
    L1781c0:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x178170, 0x1781bc);

    // EdExitLoop(): a leaf (no calls).
    DC_ROUTINE(0x178110, "EdExitLoop__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 1;
        world().editExitLoop = r[2].uw[0];
        return;
    }
}
