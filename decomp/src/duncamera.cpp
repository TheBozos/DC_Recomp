// The dungeon's automatic camera (autoCamTrial): its statics and the blocked distance left guest RAM for the
// native world (world.h: camTrial...).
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
        uint64_t sb(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void autoCamTrial(): the dungeon's automatic camera: the follow camera (dunCamera) turned and pulled toward
    // where the party faces (CameraAutoMove, sin and cos of its angle) when the way ahead is open: the camera's
    // distance (CCameraFollow::GetDistance), the party's distance to what blocks it (DistVector: camTrialDistance,
    // 80 when nothing) against the limit (gp - 0x74F8), its height and angle set; every 60 frames
    // (camTrialFrames, a function static) the test runs again. Its statics (one only cleared) and the distance
    // left guest RAM for the native world (world.h: camTrial...).
    DC_OVERLAY_ROUTINE(dun, 0x1dbe970, "autoCamTrial__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {23, 0x90}, {22, 0x80}, {21, 0x70},
                                                                    {20, 0x60}, {19, 0x50}, {18, 0x40}, {17, 0x30},
                                                                    {16, 0x20}};
        switch (call.from)
        {
        case 0x1dbe9dc: goto L1dbe9dc;
        case 0x1dbe9ec: goto L1dbe9ec;
        case 0x1dbea4c: goto L1dbea4c;
        case 0x1dbea90: goto L1dbea90;
        case 0x1dbebe8: goto L1dbebe8;
        case 0x1dbebfc: goto L1dbebfc;
        case 0x1dbec8c: goto L1dbec8c;
        case 0x1dbec9c: goto L1dbec9c;
        case 0x1dbecbc: goto L1dbecbc;
        case 0x1dbeba4: goto L1dbeba4;
        case 0x1dbee50: goto L1dbee50;
        case 0x1dbee88: goto L1dbee88;
        case 0x1dbeea8: goto L1dbeea8;
        case 0x1dbed0c: goto L1dbed0c;
        case 0x1dbed00: goto L1dbed00;
        case 0x1dbef14: goto L1dbef14;
        case 0x1dbef24: goto L1dbef24;
        case 0x1dbef38: goto L1dbef38;
        case 0x1dbef4c: goto L1dbef4c;
        case 0x1dbef60: goto L1dbef60;
        case 0x1dbef70: goto L1dbef70;
        case 0x1dbef88: goto L1dbef88;
        case 0x1dbefec: goto L1dbefec;
        case 0x1dbf010: goto L1dbf010;
        case 0x1dbf040: goto L1dbf040;
        case 0x1dbf06c: goto L1dbf06c;
        case 0x1dbf07c: goto L1dbf07c;
        case 0x1dbf050: goto L1dbf050;
        case 0x1dbf0e0: goto L1dbf0e0;
        case 0x1dbf0f0: goto L1dbf0f0;
        case 0x1dbf134: goto L1dbf134;
        case 0x1dbf154: goto L1dbf154;
        case 0x1dbf1b0: goto L1dbf1b0;
        case 0x1dbf1f4: goto L1dbf1f4;
        case 0x1dbf238: goto L1dbf238;
        case 0x1dbf284: goto L1dbf284;
        case 0x1dbf2b0: goto L1dbf2b0;
        case 0x1dbf2c0: goto L1dbf2c0;
        case 0x1dbf314: goto L1dbf314;
        case 0x1dbf324: goto L1dbf324;
        case 0x1dbf360: goto L1dbf360;
        case 0x1dbf3b8: goto L1dbf3b8;
        case 0x1dbf3cc: goto L1dbf3cc;
        case 0x1dbf3dc: goto L1dbf3dc;
        case 0x1dbf3ec: goto L1dbf3ec;
        case 0x1dbf414: goto L1dbf414;
        case 0x1dbf420: goto L1dbf420;
        case 0x1dbf440: goto L1dbf440;
        case 0x1dbf454: goto L1dbf454;
        case 0x1dbf474: goto L1dbf474;
        case 0x1dbf480: goto L1dbf480;
        case 0x1dbf4a8: goto L1dbf4a8;
        case 0x1dbf508: goto L1dbf508;
        case 0x1dbf514: goto L1dbf514;
        case 0x1dbf534: goto L1dbf534;
        case 0x1dbf55c: goto L1dbf55c;
        case 0x1dbf568: goto L1dbf568;
        case 0x1dbf588: goto L1dbf588;
        case 0x1dbf5b0: goto L1dbf5b0;
        case 0x1dbf5bc: goto L1dbf5bc;
        case 0x1dbf5dc: goto L1dbf5dc;
        case 0x1dbf604: goto L1dbf604;
        case 0x1dbf620: goto L1dbf620;
        case 0x1dbf648: goto L1dbf648;
        case 0x1dbf6dc: goto L1dbf6dc;
        case 0x1dbf750: goto L1dbf750;
        case 0x1dbf770: goto L1dbf770;
        case 0x1dbf7a4: goto L1dbf7a4;
        case 0x1dbf7b4: goto L1dbf7b4;
        case 0x1dbf7e8: goto L1dbf7e8;
        case 0x1dbf7f8: goto L1dbf7f8;
        case 0x1dbf804: goto L1dbf804;
        case 0x1dbf814: goto L1dbf814;
        case 0x1dbf820: goto L1dbf820;
        case 0x1dbf868: goto L1dbf868;
        case 0x1dbf924: goto L1dbf924;
        case 0x1dbf944: goto L1dbf944;
        case 0x1dbf958: goto L1dbf958;
        case 0x1dbf96c: goto L1dbf96c;
        case 0x1dbf988: goto L1dbf988;
        default: break;
        }
        call.open(0x480, saves);
        word(call, call.sp() + 0x18) = f[22];
        word(call, call.sp() + 0x14) = f[21];
        word(call, call.sp() + 0x10) = f[20];
        r[3].ud[0] = sb(w.camTrialUnusedSet);
        if (r[3].ud[0] == 0)
        {
            w.camTrialUnused = 0;
            r[3].ud[0] = 1;
            w.camTrialUnusedSet = static_cast<uint8_t>(r[3].uw[0]);
        }
        r[1].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(world().debugStatus.setting14);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().dunCamera);
            r[5].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x124670, 0x1dbe9dc))
                return;
        L1dbe9dc:
            r[4].ud[0] = sx(world().dunCamera);
            r[5].ud[0] = sx(call.sp() + 0xc0);
            if (call.callGuest(8, 0x1246a0, 0x1dbe9ec))
                return;
        L1dbe9ec:
            f[1] = word(call, call.sp() + 0xc0);
            f[0] = word(call, call.sp() + 0xb0);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0xd0) = f[0];
            r[17].ud[0] = sx(call.sp() + 0xc4);
            f[1] = word(call, r[17].uw[0]);
            r[16].ud[0] = sx(call.sp() + 0xb4);
            f[0] = word(call, r[16].uw[0]);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            r[18].ud[0] = sx(call.sp() + 0xd4);
            word(call, r[18].uw[0]) = f[0];
            r[21].ud[0] = sx(call.sp() + 0xc8);
            f[1] = word(call, r[21].uw[0]);
            r[20].ud[0] = sx(call.sp() + 0xb8);
            f[0] = word(call, r[20].uw[0]);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            r[19].ud[0] = sx(call.sp() + 0xd8);
            word(call, r[19].uw[0]) = f[0];
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0xdc) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5] = r[4];
            if (call.callGuest(8, 0x121648, 0x1dbea4c))
                return;
        L1dbea4c:
            r[2].ud[0] = 0x41f00000;
            f[1] = r[2].uw[0];
            f[0] = word(call, call.sp() + 0xd0);
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0xd0) = f[0];
            f[0] = word(call, r[18].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
            word(call, r[18].uw[0]) = f[0];
            f[0] = word(call, r[19].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
            word(call, r[19].uw[0]) = f[0];
            r[2].ud[0] = sx(world().workBuffer);
            DC_FIELD(CDataAlloc2, used, call.ram, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(world().workBuffer);
            r[5].ud[0] = 0x280;
            if (call.callGuest(8, 0x1278a0, 0x1dbea90))
                return;
        L1dbea90:
            r[18] = r[2];
            r[19] = {};
            f[1] = word(call, call.sp() + 0xc0);
            f[2] = word(call, call.sp() + 0xb0);
            {
                const bool c = bozo::ps2f::le(f[1], f[2]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbeabc;
            }
            f[0] = f[1];
            goto L1dbeac0;
        L1dbeabc:
            f[0] = f[2];
        L1dbeac0:
            word(call, call.sp() + 0xe0) = f[0];
            f[3] = word(call, r[17].uw[0]);
            f[4] = word(call, r[16].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[3], f[4]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbeae8;
            }
            f[0] = f[3];
            goto L1dbeaec;
        L1dbeae8:
            f[0] = f[4];
        L1dbeaec:
            word(call, call.sp() + 0xe4) = f[0];
            f[5] = word(call, r[21].uw[0]);
            f[6] = word(call, r[20].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[5], f[6]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbeb14;
            }
            f[0] = f[5];
            goto L1dbeb18;
        L1dbeb14:
            f[0] = f[6];
        L1dbeb18:
            word(call, call.sp() + 0xe8) = f[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[2]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbeb34;
            }
            goto L1dbeb38;
        L1dbeb34:
            f[1] = f[2];
        L1dbeb38:
            word(call, call.sp() + 0xf0) = f[1];
            {
                const bool c = bozo::ps2f::lt(f[3], f[4]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbeb54;
            }
            goto L1dbeb58;
        L1dbeb54:
            f[3] = f[4];
        L1dbeb58:
            word(call, call.sp() + 0xf4) = f[3];
            {
                const bool c = bozo::ps2f::lt(f[5], f[6]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbeb74;
            }
            goto L1dbeb78;
        L1dbeb74:
            f[5] = f[6];
        L1dbeb78:
            word(call, call.sp() + 0xf8) = f[5];
            r[2].ud[0] = sx(world().nowDngMap);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[17] = {};
                goto L1dbecc4;
            L1dbeba4:
                r[2].ud[0] = sx(0xffffffff);
                if (r[17].ud[0] == r[2].ud[0])
                {
                    r[16] = {};
                }
                else
                {
                    r[2].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
                    r[16].ud[0] = sx(word(call, r[2].uw[0] + 0x494));
                }
                if (r[16].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x490);
                    r[4].ud[0] = sx(call.sp() + 0xb0);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x110);
                    if (call.callGuest(8, 0x121830, 0x1dbebe8))
                        return;
                L1dbebe8:
                    r[21].ud[0] = sx(world().nowDngMap);
                    r[2].ud[0] = sx(r[21].uw[0] + r[20].uw[0]);
                    f[12] = word(call, r[2].uw[0] + 0x600);
                    if (call.callGuest(8, 0x1110b0, 0x1dbebfc))
                        return;
                L1dbebfc:
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[17].ud[0] == r[3].ud[0])
                    {
                        r[3] = {};
                    }
                    else
                    {
                        r[3].ud[0] = sx(r[20].uw[0] + r[21].uw[0]);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x498)));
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
                    f[1] = r[3].uw[0];
                    f[0] = r[2].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                    f[0] = gpWord(call, -0x7f50);
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x43340000;
                    f[0] = r[2].uw[0];
                    f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
                    f[12] = 0;
                    f[14] = f[12];
                    r[4] = r[16];
                    if (call.callGuest(8, 0x128dc0, 0x1dbec8c))
                        return;
                L1dbec8c:
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    if (call.callGuest(8, 0x127ee0, 0x1dbec9c))
                        return;
                L1dbec9c:
                    r[2].ud[0] = sx(r[19].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[5].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                    r[4] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0xe0);
                    if (call.callGuest(8, 0x12a390, 0x1dbecbc))
                        return;
                L1dbecbc:
                    r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                }
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1dbecc4:
                r[3].ud[0] = sx(world().nowDngMap);
                r[2].ud[0] = sx(r[17].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                r[20].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x640));
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1dbeba4))
                        return;
                    goto L1dbeba4;
                }
            }
            else
            {
                r[20] = {};
                goto L1dbeec0;
            L1dbed00:
                r[17] = {};
                goto L1dbeeb0;
            L1dbed0c:
                r[2].ud[0] = sx(world().nowDngMap);
                r[3].ud[0] = sx(r[20].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
                r[3].ud[0] = sx(0xffffffff);
                if (r[5].ud[0] == r[3].ud[0])
                {
                    r[16] = {};
                }
                else
                {
                    r[3].ud[0] = sx(r[5].uw[0] << 3);
                    r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                    r[3].ud[0] = sx(r[3].uw[0] << 4);
                    r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[16].ud[0] = sx(word(call, r[3].uw[0] + 0x494));
                }
                r[4].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] + 0x1c58);
                r[3].ud[0] = sx(r[3].uw[0] + 0x7ff8);
                if (r[16].ud[0] != 0)
                {
                    f[1] = word(call, r[3].uw[0] + 0x8);
                    r[3].ud[0] = 0x43700000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dbeeac;
                    }
                    r[1].ud[0] = 0x10000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x63ac));
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[2] = {};
                    }
                    else
                    {
                        r[3].ud[0] = sx(r[5].uw[0] << 3);
                        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                        r[3].ud[0] = sx(r[3].uw[0] << 4);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x498)));
                    }
                    r[4].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(r[4].uw[0] - 0x3);
                    }
                    r[2].ud[0] = 3;
                    if (r[4].ud[0] == r[2].ud[0])
                    {
                        r[4].ud[0] = sx(0xffffffff);
                    }
                    r[2].ud[0] = 0xffffffffc2b40000ull;
                    f[1] = r[2].uw[0];
                    f[0] = r[4].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                    f[0] = gpWord(call, -0x7f50);
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x43340000;
                    f[0] = r[2].uw[0];
                    f[13] = bozo::fdiv(call.ctx, f[1], f[0]);
                    f[12] = 0;
                    f[14] = f[12];
                    r[4] = r[16];
                    if (call.callGuest(8, 0x128dc0, 0x1dbee50))
                        return;
                L1dbee50:
                    r[2].ud[0] = 0x43200000;
                    f[1] = r[2].uw[0];
                    f[0] = r[17].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                    f[13] = 0;
                    f[0] = r[20].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[14] = bozo::fmul(call.ctx, f[1], f[0]);
                    r[4] = r[16];
                    if (call.callGuest(8, 0x127e80, 0x1dbee88))
                        return;
                L1dbee88:
                    r[2].ud[0] = sx(r[19].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[5].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                    r[4] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0xe0);
                    if (call.callGuest(8, 0x12a390, 0x1dbeea8))
                        return;
                L1dbeea8:
                    r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                }
            L1dbeeac:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1dbeeb0:
                r[2].ud[0] = sd(r[17].ud[0]) < 20 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1dbed0c))
                        return;
                    goto L1dbed0c;
                }
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L1dbeec0:
                r[2].ud[0] = sd(r[20].ud[0]) < 20 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1dbed00))
                        return;
                    goto L1dbed00;
                }
            }
            r[2].ud[0] = sb(w.camTrialFramesSet);
            if (r[2].ud[0] == 0)
            {
                w.camTrialFrames = 0;
                r[2].ud[0] = 1;
                w.camTrialFramesSet = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[2].ud[0] = sx(w.camTrialFrames);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            w.camTrialFrames = r[2].uw[0];
            r[2].ud[0] = sx(w.camTrialFrames);
            r[1].ud[0] = sd(r[2].ud[0]) < 61 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                w.camTrialFrames = 0;
            }
            r[4].ud[0] = sx(world().dunCamera);
            r[5].ud[0] = sx(call.sp() + 0x100);
            if (call.callGuest(8, 0x124670, 0x1dbef14))
                return;
        L1dbef14:
            r[4].ud[0] = sx(world().dunCamera);
            r[5].ud[0] = sx(call.sp() + 0x120);
            if (call.callGuest(8, 0x1246a0, 0x1dbef24))
                return;
        L1dbef24:
            r[4].ud[0] = sx(call.sp() + 0x140);
            r[5].ud[0] = sx(call.sp() + 0x120);
            r[6].ud[0] = sx(call.sp() + 0x100);
            if (call.callGuest(8, 0x1217b8, 0x1dbef38))
                return;
        L1dbef38:
            r[4].ud[0] = sx(call.sp() + 0x130);
            r[5].ud[0] = sx(call.sp() + 0x100);
            r[6].ud[0] = sx(call.sp() + 0x140);
            if (call.callGuest(8, 0x1217b8, 0x1dbef4c))
                return;
        L1dbef4c:
            r[4].ud[0] = sx(call.sp() + 0x130);
            r[5].ud[0] = sx(call.sp() + 0x100);
            r[6].ud[0] = sx(call.sp() + 0x120);
            if (call.callGuest(8, 0x1217b8, 0x1dbef60))
                return;
        L1dbef60:
            r[4].ud[0] = sx(call.sp() + 0x130);
            r[5] = r[4];
            if (call.callGuest(8, 0x121648, 0x1dbef70))
                return;
        L1dbef70:
            r[2].ud[0] = 0x42a00000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x130);
            r[5] = r[4];
            if (call.callGuest(8, 0x122118, 0x1dbef88))
                return;
        L1dbef88:
            f[1] = word(call, call.sp() + 0x130);
            f[0] = word(call, call.sp() + 0x120);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x130) = f[0];
            r[17].ud[0] = sx(call.sp() + 0x134);
            f[1] = word(call, r[17].uw[0]);
            r[23].ud[0] = sx(call.sp() + 0x124);
            f[0] = word(call, r[23].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[17].uw[0]) = f[0];
            f[1] = word(call, call.sp() + 0x138);
            f[0] = word(call, call.sp() + 0x128);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0x138) = f[0];
            dword(call, call.sp()) = 0;
            r[4] = r[18];
            r[5] = r[19];
            r[6].ud[0] = sx(call.sp() + 0x120);
            r[7].ud[0] = sx(call.sp() + 0x130);
            r[8].ud[0] = 0x20;
            r[9].ud[0] = sx(call.sp() + 0x160);
            r[10].ud[0] = sx(call.sp() + 0x1e0);
            r[11].ud[0] = 1;
            if (call.callGuest(8, 0x14a230, 0x1dbefec))
                return;
        L1dbefec:
            r[20] = r[2];
            r[2].ud[0] = 0x42a00000;
            w.camTrialDistance = r[2].uw[0];
            if (sd(r[20].ud[0]) > 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x120);
                r[5].ud[0] = sx(call.sp() + 0x1e0);
                if (call.callGuest(8, 0x123590, 0x1dbf010))
                    return;
            L1dbf010:
                w.camTrialDistance = f[0];
            }
            if (sd(r[20].ud[0]) > 0)
            {
                r[3].ud[0] = sx(word(call, call.sp() + 0x160));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x140);
                r[5].ud[0] = sx(r[2].uw[0] + 0x30);
                if (call.callGuest(8, 0x121620, 0x1dbf040))
                    return;
            L1dbf040:
                r[21].ud[0] = sx(0xffffffff);
                r[16] = {};
                goto L1dbf09c;
            L1dbf050:
                r[2].ud[0] = sx(r[16].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                r[4].ud[0] = sx(call.sp() + 0x150);
                r[5].ud[0] = sx(r[2].uw[0] + 0x1e0);
                r[6].ud[0] = sx(call.sp() + 0x100);
                if (call.callGuest(8, 0x1217b8, 0x1dbf06c))
                    return;
            L1dbf06c:
                r[4].ud[0] = sx(call.sp() + 0x140);
                r[5].ud[0] = sx(call.sp() + 0x150);
                if (call.callGuest(8, 0x121620, 0x1dbf07c))
                    return;
            L1dbf07c:
                f[1] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbf0a8;
                }
                r[21] = r[16];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1dbf09c:
                r[2].ud[0] = sd(r[16].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1dbf050))
                        return;
                    goto L1dbf050;
                }
            L1dbf0a8:
                if (sd(r[21].ud[0]) >= 0)
                {
                    r[22].ud[0] = sx(r[21].uw[0] << 2);
                    r[2].ud[0] = sx(r[22].uw[0] + call.sp());
                    r[16].ud[0] = sx(r[2].uw[0] + 0x160);
                    r[3].ud[0] = sx(word(call, r[16].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                    r[4].ud[0] = sx(call.sp() + 0x3e0);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x30);
                    if (call.callGuest(8, 0x121830, 0x1dbf0e0))
                        return;
                L1dbf0e0:
                    r[4].ud[0] = sx(call.sp() + 0x140);
                    r[5].ud[0] = sx(call.sp() + 0x3e0);
                    if (call.callGuest(8, 0x121620, 0x1dbf0f0))
                        return;
                L1dbf0f0:
                    f[1] = 0;
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1dbf314;
                    }
                    r[2].ud[0] = sx(r[21].uw[0] + 0x1);
                    r[1].ud[0] = sd(r[2].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                        r[20].ud[0] = sx(r[2].uw[0] + 0x1e0);
                        r[4].ud[0] = sx(call.sp() + 0x100);
                        r[5] = r[20];
                        if (call.callGuest(8, 0x123590, 0x1dbf134))
                            return;
                    L1dbf134:
                        f[20] = f[0];
                        r[2].ud[0] = sx(r[21].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                        r[21].ud[0] = sx(r[2].uw[0] + 0x1e0);
                        r[4].ud[0] = sx(call.sp() + 0x100);
                        r[5] = r[21];
                        if (call.callGuest(8, 0x123590, 0x1dbf154))
                            return;
                    L1dbf154:
                        f[1] = bozo::fsub(call.ctx, f[20], f[0]);
                        f[0] = 0;
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dbf1b8;
                        }
                        r[2].ud[0] = 0xf0000;
                        r[2].ud[0] = r[2].ud[0] | 0x4240;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::ps2f::fromInt(f[0]);
                        r[2].ud[0] = sx(r[22].uw[0] + call.sp());
                        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x164));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[5].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                        f[13] = f[12];
                        r[4].ud[0] = sx(world().dunCamera);
                        r[6] = r[20];
                        if (call.callGuest(8, 0x1dbe760, 0x1dbf1b0)) // CameraAutoMove
                            return;
                    L1dbf1b0:
                        goto L1dbf314;
                    L1dbf1b8:
                        r[2].ud[0] = 0xf0000;
                        r[2].ud[0] = r[2].ud[0] | 0x4240;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::ps2f::fromInt(f[0]);
                        r[3].ud[0] = sx(word(call, r[16].uw[0]));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[5].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                        f[13] = f[12];
                        r[4].ud[0] = sx(world().dunCamera);
                        r[6] = r[21];
                        if (call.callGuest(8, 0x1dbe760, 0x1dbf1f4)) // CameraAutoMove
                            return;
                    L1dbf1f4:
                        goto L1dbf314;
                    }
                    f[1] = w.camTrialDistance;
                    f[0] = gpWord(call, -0x74f8);
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1dbf240;
                    }
                    f[0] = gpWord(call, -0x74f4);
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dbf240;
                    }
                    r[4].ud[0] = sx(world().dunCamera);
                    r[5].ud[0] = sx(call.sp() + 0x1e0);
                    if (call.callGuest(8, 0x124290, 0x1dbf238))
                        return;
                L1dbf238:
                    goto L1dbf314;
                L1dbf240:
                    r[2].ud[0] = 0xf0000;
                    r[2].ud[0] = r[2].ud[0] | 0x4240;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::ps2f::fromInt(f[0]);
                    r[3].ud[0] = sx(word(call, r[16].uw[0]));
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[5].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[21].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                    f[13] = f[12];
                    r[4].ud[0] = sx(world().dunCamera);
                    r[6].ud[0] = sx(r[2].uw[0] + 0x1e0);
                    if (call.callGuest(8, 0x1dbe760, 0x1dbf284)) // CameraAutoMove
                        return;
                L1dbf284:
                    goto L1dbf314;
                }
                r[3].ud[0] = sx(word(call, call.sp() + 0x160));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x3f0);
                r[5].ud[0] = sx(r[2].uw[0] + 0x30);
                if (call.callGuest(8, 0x121830, 0x1dbf2b0))
                    return;
            L1dbf2b0:
                r[4].ud[0] = sx(call.sp() + 0x140);
                r[5].ud[0] = sx(call.sp() + 0x3f0);
                if (call.callGuest(8, 0x121620, 0x1dbf2c0))
                    return;
            L1dbf2c0:
                f[1] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbf314;
                }
                r[2].ud[0] = 0xf0000;
                r[2].ud[0] = r[2].ud[0] | 0x4240;
                f[0] = r[2].uw[0];
                f[12] = bozo::ps2f::fromInt(f[0]);
                r[3].ud[0] = sx(word(call, call.sp() + 0x160));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[5].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                f[13] = f[12];
                r[4].ud[0] = sx(world().dunCamera);
                r[6].ud[0] = sx(call.sp() + 0x1e0);
                if (call.callGuest(8, 0x1dbe760, 0x1dbf314)) // CameraAutoMove
                    return;
            }
        L1dbf314:
            r[4].ud[0] = sx(call.sp() + 0x130);
            r[5].ud[0] = sx(call.sp() + 0x100);
            if (call.callGuest(8, 0x121830, 0x1dbf324))
                return;
        L1dbf324:
            f[1] = word(call, r[17].uw[0]);
            r[2].ud[0] = 0x41a00000;
            f[0] = r[2].uw[0];
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[17].uw[0]) = f[0];
            r[2].ud[0] = 0xffffffffc2c80000ull;
            f[12] = r[2].uw[0];
            r[4] = r[18];
            r[5] = r[19];
            r[6].ud[0] = sx(call.sp() + 0x130);
            r[7].ud[0] = sx(call.sp() + 0x110);
            r[8] = {};
            if (call.callGuest(8, 0x14a080, 0x1dbf360))
                return;
        L1dbf360:
            if (sd(r[2].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(call.sp() + 0x104);
                f[0] = word(call, r[3].uw[0]);
                f[2] = word(call, call.sp() + 0x114);
                f[1] = bozo::fsub(call.ctx, f[0], f[2]);
                r[2].ud[0] = 0x41c80000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbf3b8;
                }
                f[1] = bozo::fadd(call.ctx, f[0], f[2]);
                word(call, r[3].uw[0]) = f[1];
                f[0] = word(call, r[23].uw[0]);
                f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                f[0] = gpWord(call, -0x7bec);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                r[4].ud[0] = sx(world().dunCamera);
                if (call.callGuest(8, 0x124bb0, 0x1dbf3b8))
                    return;
            }
        L1dbf3b8:
            r[4].ud[0] = sx(call.sp() + 0x410);
            r[2].ud[0] = 0x1ea0000;
            r[5].ud[0] = 0x1ea1d30;
            if (call.callGuest(8, 0x121830, 0x1dbf3cc))
                return;
        L1dbf3cc:
            r[4].ud[0] = sx(world().dunCamera);
            r[5].ud[0] = sx(call.sp() + 0x400);
            if (call.callGuest(8, 0x124670, 0x1dbf3dc))
                return;
        L1dbf3dc:
            r[4].ud[0] = sx(call.sp() + 0x410);
            r[5].ud[0] = sx(call.sp() + 0x400);
            if (call.callGuest(8, 0x123590, 0x1dbf3ec))
                return;
        L1dbf3ec:
            f[1] = gpWord(call, -0x74fc);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbf448;
            }
            r[2].ud[0] = 0x3f000000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124bd0, 0x1dbf414))
                return;
        L1dbf414:
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124bc0, 0x1dbf420))
                return;
        L1dbf420:
            f[12] = gpWord(call, -0x7bcc);
            {
                const bool c = bozo::ps2f::le(f[0], f[12]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbf508;
            }
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124bb0, 0x1dbf440))
                return;
        L1dbf440:
            goto L1dbf508;
        L1dbf448:
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124bc0, 0x1dbf454))
                return;
        L1dbf454:
            f[12] = gpWord(call, -0x7bcc);
            {
                const bool c = bozo::ps2f::le(f[0], f[12]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbf474;
            }
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124bb0, 0x1dbf474))
                return;
        L1dbf474:
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124bc0, 0x1dbf480))
                return;
        L1dbf480:
            r[2].ud[0] = 0x40a00000;
            f[1] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbf508;
            }
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124bc0, 0x1dbf4a8))
                return;
        L1dbf4a8:
            r[2].ud[0] = 0x40a00000;
            f[1] = r[2].uw[0];
            f[1] = bozo::fsub(call.ctx, f[0], f[1]);
            f[0] = gpWord(call, -0x7c20);
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            f[0] = gpWord(call, -0x7db8);
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbf4d8;
            }
            f[1] = f[0];
        L1dbf4d8:
            r[2].ud[0] = 0x3f000000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbf4f8;
            }
            f[1] = f[0];
        L1dbf4f8:
            f[12] = f[1] ^ 0x80000000;
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124bd0, 0x1dbf508))
                return;
        L1dbf508:
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124b80, 0x1dbf514))
                return;
        L1dbf514:
            f[1] = gpWord(call, -0x74f4);
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbf55c;
            }
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124b80, 0x1dbf534))
                return;
        L1dbf534:
            f[1] = gpWord(call, -0x74f4);
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            f[1] = f[0] ^ 0x80000000;
            r[2].ud[0] = 0x41200000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124b90, 0x1dbf55c))
                return;
        L1dbf55c:
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124b80, 0x1dbf568))
                return;
        L1dbf568:
            f[1] = gpWord(call, -0x74f8);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbf5b0;
            }
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124b80, 0x1dbf588))
                return;
        L1dbf588:
            f[1] = gpWord(call, -0x74f8);
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            f[1] = f[0] ^ 0x80000000;
            r[2].ud[0] = 0x41200000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124b90, 0x1dbf5b0))
                return;
        L1dbf5b0:
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124b80, 0x1dbf5bc))
                return;
        L1dbf5bc:
            f[1] = w.camTrialDistance;
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbf604;
            }
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124b80, 0x1dbf5dc))
                return;
        L1dbf5dc:
            f[1] = w.camTrialDistance;
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            f[1] = f[0] ^ 0x80000000;
            r[2].ud[0] = 0x41200000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[4].ud[0] = sx(world().dunCamera);
            if (call.callGuest(8, 0x124b90, 0x1dbf604))
                return;
        L1dbf604:
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).pushed);
            if (r[3].ud[0] == 0)
            {
                r[4].ud[0] = sx(world().dunCamera);
                if (call.callGuest(8, 0x124b80, 0x1dbf620))
                    return;
            L1dbf620:
                f[1] = gpWord(call, -0x74f4);
                {
                    const bool c = bozo::ps2f::lt(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbf750;
                }
                f[20] = w.dunCamAngle;
                r[2].ud[0] = 0x1f00000;
                r[4].ud[0] = 0x1f068a0;
                if (call.callGuest(8, 0x123560, 0x1dbf648))
                    return;
            L1dbf648:
                f[1] = gpWord(call, -0x7e30);
                f[1] = bozo::fdiv(call.ctx, f[0], f[1]);
                r[3].ud[0] = 0x40000000;
                f[0] = r[3].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = w.dunCamAngle;
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                w.dunCamAngle = f[1];
                f[0] = gpWord(call, -0x7f80);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbf6dc;
                }
                f[0] = gpWord(call, -0x7c94);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbf698;
                }
                f[20] = f[0];
            L1dbf698:
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbf6b8;
                }
                f[20] = f[0];
            L1dbf6b8:
                f[0] = gpWord(call, -0x7bc8);
                f[1] = bozo::fmul(call.ctx, f[0], f[20]);
                r[2].ud[0] = 0x40200000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                r[4].ud[0] = sx(world().dunCamera);
                if (call.callGuest(8, 0x124b50, 0x1dbf6dc))
                    return;
            L1dbf6dc:
                f[1] = w.dunCamAngle;
                f[0] = gpWord(call, -0x7bc4);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbf750;
                }
                f[0] = gpWord(call, -0x7bc0);
                {
                    const bool c = bozo::ps2f::le(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbf70c;
                }
                f[20] = f[0];
            L1dbf70c:
                r[2].ud[0] = 0xffffffffbf800000ull;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbf72c;
                }
                f[20] = f[0];
            L1dbf72c:
                f[0] = gpWord(call, -0x7bc8);
                f[1] = bozo::fmul(call.ctx, f[0], f[20]);
                r[2].ud[0] = 0x40200000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                r[4].ud[0] = sx(world().dunCamera);
                if (call.callGuest(8, 0x124b50, 0x1dbf750))
                    return;
            }
        L1dbf750:
            r[3].ud[0] = sx(world().dunTarget);
            if (r[3].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x420);
                r[2].ud[0] = 0x1ea0000;
                r[5].ud[0] = 0x1ea1d30;
                if (call.callGuest(8, 0x121830, 0x1dbf770))
                    return;
            L1dbf770:
                r[3].ud[0] = sx(world().dunLockOnIndex);
                r[2].ud[0] = 0x3510;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(world().nowMonstorUnit);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[5].ud[0] = sx(call.sp() + 0x430);
                r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x1dbf7a4))
                    return;
            L1dbf7a4:
                r[4].ud[0] = sx(call.sp() + 0x420);
                r[5].ud[0] = sx(call.sp() + 0x430);
                if (call.callGuest(8, 0x123590, 0x1dbf7b4))
                    return;
            L1dbf7b4:
                f[20] = f[0];
                r[3].ud[0] = 0x41f00000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbf988;
                }
                r[1].ud[0] = 0x1ea0000;
                r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
                r[5].ud[0] = sx(call.sp() + 0x440);
                if (call.callGuest(8, 0x1281b0, 0x1dbf7e8))
                    return;
            L1dbf7e8:
                f[12] = word(call, call.sp() + 0x460);
                f[13] = word(call, call.sp() + 0x468);
                if (call.callGuest(8, 0x11dd40, 0x1dbf7f8))
                    return;
            L1dbf7f8:
                f[12] = f[0];
                if (call.callGuest(8, 0x111240, 0x1dbf804))
                    return;
            L1dbf804:
                r[5].ud[0] = dword(call, call.gpRelative(-0x7fe8));
                r[4] = r[2];
                if (call.callGuest(8, 0x10fe10, 0x1dbf814))
                    return;
            L1dbf814:
                r[4] = r[2];
                if (call.callGuest(8, 0x110648, 0x1dbf820))
                    return;
            L1dbf820:
                f[21] = f[0];
                f[0] = gpWord(call, -0x7bbc);
                {
                    const bool c = bozo::ps2f::le(f[21], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbf840;
                }
                f[0] = gpWord(call, -0x7bb8);
                f[21] = bozo::fsub(call.ctx, f[21], f[0]);
            L1dbf840:
                f[0] = gpWord(call, -0x7bb4);
                {
                    const bool c = bozo::ps2f::lt(f[21], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbf85c;
                }
                f[0] = gpWord(call, -0x7bb0);
                f[21] = bozo::fadd(call.ctx, f[21], f[0]);
            L1dbf85c:
                r[4].ud[0] = sx(world().dunCamera);
                if (call.callGuest(8, 0x124b40, 0x1dbf868))
                    return;
            L1dbf868:
                f[22] = f[0];
                r[2].ud[0] = 0x42700000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fsub(call.ctx, f[0], f[20]);
                r[2].ud[0] = 0x41f00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x428c0000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x41a00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x42b40000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbf8cc;
                }
                f[1] = f[0];
            L1dbf8cc:
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbf8e8;
                }
                f[1] = f[0];
            L1dbf8e8:
                r[2].ud[0] = 0x42a00000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbf90c;
                }
                r[2].ud[0] = 0x41200000;
                f[1] = r[2].uw[0];
            L1dbf90c:
                f[0] = gpWord(call, -0x7e60);
                f[14] = bozo::fmul(call.ctx, f[0], f[1]);
                f[12] = f[21];
                f[13] = f[22];
                if (call.callGuest(8, 0x123b30, 0x1dbf924))
                    return;
            L1dbf924:
                if (r[2].ud[0] != 0)
                {
                    f[12] = f[22];
                    f[13] = f[21];
                    f[14] = gpWord(call, -0x7bac);
                    r[4] = {};
                    if (call.callGuest(8, 0x1239d0, 0x1dbf944))
                        return;
                L1dbf944:
                    f[22] = f[0];
                    r[4].ud[0] = sx(world().dunCamera);
                    f[12] = f[22];
                    if (call.callGuest(8, 0x124b20, 0x1dbf958))
                        return;
                L1dbf958:
                    f[12] = f[21];
                    f[13] = f[22];
                    f[14] = gpWord(call, -0x7ba8);
                    if (call.callGuest(8, 0x123b30, 0x1dbf96c))
                        return;
                L1dbf96c:
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x41000000;
                        f[12] = r[2].uw[0];
                        r[4].ud[0] = sx(world().dunCamera);
                        if (call.callGuest(8, 0x124650, 0x1dbf988))
                            return;
                    }
                }
            }
        }
    L1dbf988:
        f[22] = word(call, call.sp() + 0x18);
        f[21] = word(call, call.sp() + 0x14);
        f[20] = word(call, call.sp() + 0x10);
        call.close(0x480, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbe970, 0x1dbe9dc, 0x1dbe9ec, 0x1dbea4c, 0x1dbea90, 0x1dbebe8, 0x1dbebfc, 0x1dbec8c,
                            0x1dbec9c, 0x1dbecbc, 0x1dbeba4, 0x1dbee50, 0x1dbee88, 0x1dbeea8, 0x1dbed0c, 0x1dbed00,
                            0x1dbef14, 0x1dbef24, 0x1dbef38, 0x1dbef4c, 0x1dbef60, 0x1dbef70, 0x1dbef88, 0x1dbefec,
                            0x1dbf010, 0x1dbf040, 0x1dbf06c, 0x1dbf07c, 0x1dbf050, 0x1dbf0e0, 0x1dbf0f0, 0x1dbf134,
                            0x1dbf154, 0x1dbf1b0, 0x1dbf1f4, 0x1dbf238, 0x1dbf284, 0x1dbf2b0, 0x1dbf2c0, 0x1dbf314,
                            0x1dbf324, 0x1dbf360, 0x1dbf3b8, 0x1dbf3cc, 0x1dbf3dc, 0x1dbf3ec, 0x1dbf414, 0x1dbf420,
                            0x1dbf440, 0x1dbf454, 0x1dbf474, 0x1dbf480, 0x1dbf4a8, 0x1dbf508, 0x1dbf514, 0x1dbf534,
                            0x1dbf55c, 0x1dbf568, 0x1dbf588, 0x1dbf5b0, 0x1dbf5bc, 0x1dbf5dc, 0x1dbf604, 0x1dbf620,
                            0x1dbf648, 0x1dbf6dc, 0x1dbf750, 0x1dbf770, 0x1dbf7a4, 0x1dbf7b4, 0x1dbf7e8, 0x1dbf7f8,
                            0x1dbf804, 0x1dbf814, 0x1dbf820, 0x1dbf868, 0x1dbf924, 0x1dbf944, 0x1dbf958, 0x1dbf96c,
                            0x1dbf988);

    // void InitEyeCamera(): the eye camera's turn from the main character's rotation, its tilt 0, its place copied.
    DC_OVERLAY_ROUTINE(dun, 0x1dc1790, "InitEyeCamera__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dc17a8: goto L1dc17a8;
        case 0x1dc17c8: goto L1dc17c8;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea1d20;
        if (call.callGuest(8, 0x156f80, 0x1dc17a8)) // CObject::GetRotation
            return;
    L1dc17a8:
        f[0] = word(call, r[2].uw[0] + 0x4);
        w.dunEyeYaw = f[0];
        w.dunEyePitch = 0;
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1dc17c8)) // sceVu0CopyVector
            return;
    L1dc17c8:
        call.close(0x20, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dc1790, 0x1dc17a8, 0x1dc17c8);

    // void EyeCamera(): the eye (first person) camera turned and tilted by the right stick, placed at the eyes.
    DC_OVERLAY_ROUTINE(dun, 0x1dc17e0, "EyeCamera__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dc1804: goto L1dc1804;
        case 0x1dc1818: goto L1dc1818;
        case 0x1dc1974: goto L1dc1974;
        case 0x1dc1988: goto L1dc1988;
        case 0x1dc199c: goto L1dc199c;
        case 0x1dc19b0: goto L1dc19b0;
        case 0x1dc19c4: goto L1dc19c4;
        case 0x1dc1a54: goto L1dc1a54;
        case 0x1dc1a64: goto L1dc1a64;
        default: break;
        }
        call.open(0x100, saves);
        word(call, call.sp()) = f[20];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b710, 0x1dc1804)) // CGamePad::GetLXf
            return;
    L1dc1804:
        f[20] = f[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b750, 0x1dc1818)) // CGamePad::GetLYf
            return;
    L1dc1818:
        f[2] = f[0] ^ 0x80000000;
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dc186c;
        }
        f[1] = w.dunEyeYaw;
        f[0] = gpWord(call, -0x7ab4);
        f[0] = bozo::fmul(call.ctx, f[20], f[0]);
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        w.dunEyeYaw = f[1];
        f[0] = gpWord(call, -0x7ab0);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dc186c;
        }
        f[1] = w.dunEyeYaw;
        f[0] = gpWord(call, -0x7aac);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        w.dunEyeYaw = f[0];
    L1dc186c:
        r[2].ud[0] = 0xffffffff80000000ull;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dc18c0;
        }
        f[1] = w.dunEyeYaw;
        f[0] = gpWord(call, -0x7ab4);
        f[0] = bozo::fmul(call.ctx, f[20], f[0]);
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        w.dunEyeYaw = f[1];
        f[0] = gpWord(call, -0x7f50);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dc18c0;
        }
        f[1] = w.dunEyeYaw;
        f[0] = gpWord(call, -0x7aac);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        w.dunEyeYaw = f[0];
    L1dc18c0:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dc1900;
        }
        f[1] = w.dunEyePitch;
        f[0] = gpWord(call, -0x7aa8);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dc1900;
        }
        f[0] = gpWord(call, -0x7ab4);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        w.dunEyePitch = f[0];
    L1dc1900:
        r[2].ud[0] = 0xffffffff80000000ull;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dc194c;
        }
        f[1] = w.dunEyePitch;
        r[2].ud[0] = 0xffffffffbf800000ull;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dc194c;
        }
        f[0] = gpWord(call, -0x7ab4);
        f[0] = bozo::fmul(call.ctx, f[2], f[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        w.dunEyePitch = f[0];
    L1dc194c:
        word(call, call.sp() + 0x50) = 0;
        r[16].ud[0] = sx(call.sp() + 0x54);
        word(call, r[16].uw[0]) = 0;
        r[2].ud[0] = 0x41200000;
        r[17].ud[0] = sx(call.sp() + 0x58);
        word(call, r[17].uw[0]) = r[2].uw[0];
        word(call, call.sp() + 0x5c) = 0;
        r[4].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1218a8, 0x1dc1974)) // sceVu0UnitMatrix
            return;
    L1dc1974:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        f[12] = w.dunEyePitch;
        if (call.callGuest(8, 0x1219f0, 0x1dc1988)) // sceVu0RotMatrixX
            return;
    L1dc1988:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        f[12] = w.dunEyeYaw;
        if (call.callGuest(8, 0x121a98, 0x1dc199c)) // sceVu0RotMatrixY
            return;
    L1dc199c:
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6] = r[4];
        if (call.callGuest(8, 0x121588, 0x1dc19b0)) // sceVu0ApplyMatrix
            return;
    L1dc19b0:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1dc19c4)) // sceVu0CopyVector
            return;
    L1dc19c4:
        r[5].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc1b40;
        r[4].ud[0] = sx(call.sp() + 0xe0);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = dunCharaHitHeights(call.ram).heights45;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[5].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        f[2] = word(call, r[2].uw[0] + 0xe0);
        r[3].ud[0] = sx(call.sp() + 0x44);
        f[1] = word(call, r[3].uw[0]);
        r[2].ud[0] = 0x3fc00000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[2], f[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[3].uw[0]) = f[0];
        f[1] = word(call, call.sp() + 0x50);
        f[0] = word(call, call.sp() + 0x40);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x50) = f[0];
        f[1] = word(call, r[16].uw[0]);
        f[0] = word(call, r[3].uw[0]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0]) = f[0];
        f[1] = word(call, r[17].uw[0]);
        f[0] = word(call, call.sp() + 0x48);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[17].uw[0]) = f[0];
        r[4].ud[0] = sx(world().dunCamera);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x124290, 0x1dc1a54)) // CCamera::SetPos
            return;
    L1dc1a54:
        r[4].ud[0] = sx(world().dunCamera);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x124310, 0x1dc1a64)) // CCamera::SetRef
            return;
    L1dc1a64:
        f[20] = word(call, call.sp());
        call.close(0x100, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dc17e0, 0x1dc1804, 0x1dc1818, 0x1dc1974, 0x1dc1988, 0x1dc199c, 0x1dc19b0, 0x1dc19c4,
                            0x1dc1a54, 0x1dc1a64);

    // void CameraAutoMove(CCameraFollow *, CCPoly *, float *, float, float, float): the follow camera moved toward its
    // place.
    DC_OVERLAY_ROUTINE(dun, 0x1dbe760, "CameraAutoMove__FP13CCameraFollowP6CCPolyPfff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dbe798: goto L1dbe798;
        case 0x1dbe7cc: goto L1dbe7cc;
        case 0x1dbe7e0: goto L1dbe7e0;
        case 0x1dbe7f0: goto L1dbe7f0;
        case 0x1dbe8b8: goto L1dbe8b8;
        case 0x1dbe8c8: goto L1dbe8c8;
        case 0x1dbe8f0: goto L1dbe8f0;
        case 0x1dbe90c: goto L1dbe90c;
        case 0x1dbe918: goto L1dbe918;
        case 0x1dbe948: goto L1dbe948;
        default: break;
        }
        call.open(0x60, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[17] = r[6];
        f[21] = f[12];
        f[20] = f[13];
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1246a0, 0x1dbe798)) // CCamera::GetRef
            return;
    L1dbe798:
        f[1] = word(call, r[17].uw[0]);
        f[0] = word(call, call.sp() + 0x40);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x50) = f[0];
        f[1] = word(call, r[17].uw[0] + 0x8);
        f[0] = word(call, call.sp() + 0x48);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        r[17].ud[0] = sx(call.sp() + 0x58);
        word(call, r[17].uw[0]) = f[0];
        word(call, call.sp() + 0x54) = 0;
        r[4].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x123560, 0x1dbe7cc)) // DistVector
            return;
    L1dbe7cc:
        f[1] = gpWord(call, -0x7f80);
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        r[4] = r[16];
        if (call.callGuest(8, 0x124b70, 0x1dbe7e0)) // CCameraFollow::SetDistance
            return;
    L1dbe7e0:
        f[22] = 0;
        r[4] = r[16];
        if (call.callGuest(8, 0x124b80, 0x1dbe7f0)) // CCameraFollow::GetDistance
            return;
    L1dbe7f0:
        f[1] = gpWord(call, -0x74f8);
        f[2] = bozo::fsub(call.ctx, f[0], f[1]);
        f[0] = f[22];
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dbe820;
        }
        f[1] = f[2] ^ 0x80000000;
        r[2].ud[0] = 0x41a00000;
        f[0] = r[2].uw[0];
        f[22] = bozo::fdiv(call.ctx, f[1], f[0]);
    L1dbe820:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dbe848;
        }
        r[2].ud[0] = 0x41f00000;
        f[0] = r[2].uw[0];
        f[22] = bozo::fdiv(call.ctx, f[2], f[0]);
    L1dbe848:
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[22], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1dbe868;
        }
        f[22] = f[0];
    L1dbe868:
        f[0] = gpWord(call, -0x7c20);
        {
            const bool c = bozo::ps2f::lt(f[22], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dbe880;
        }
        f[22] = f[0];
    L1dbe880:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dbe8a8;
        }
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[22] = bozo::fmul(call.ctx, f[22], f[0]);
    L1dbe8a8:
        f[12] = word(call, call.sp() + 0x50);
        f[13] = word(call, r[17].uw[0]);
        if (call.callGuest(8, 0x11dd40, 0x1dbe8b8)) // atan2f
            return;
    L1dbe8b8:
        r[4].ud[0] = sx(w.dunCamera);
        f[12] = f[0];
        if (call.callGuest(8, 0x124b20, 0x1dbe8c8)) // CCameraFollow::SetAngle
            return;
    L1dbe8c8:
        {
            const bool c = bozo::ps2f::lt(f[21], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L1dbe8f8;
        }
        f[1] = f[22] ^ 0x80000000;
        f[0] = gpWord(call, -0x7d64);
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        r[4].ud[0] = sx(w.dunCamera);
        if (call.callGuest(8, 0x124b50, 0x1dbe8f0)) // CCameraFollow::AddAngle
            return;
    L1dbe8f0:
        goto L1dbe90c;
    L1dbe8f8:
        f[0] = gpWord(call, -0x7d64);
        f[12] = bozo::fmul(call.ctx, f[0], f[22]);
        r[4].ud[0] = sx(w.dunCamera);
        if (call.callGuest(8, 0x124b50, 0x1dbe90c)) // CCameraFollow::AddAngle
            return;
    L1dbe90c:
        r[4] = r[16];
        if (call.callGuest(8, 0x124b80, 0x1dbe918)) // CCameraFollow::GetDistance
            return;
    L1dbe918:
        f[2] = gpWord(call, -0x7c24);
        f[1] = gpWord(call, -0x74f8);
        f[1] = bozo::fmul(call.ctx, f[2], f[1]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1dbe948;
        }
        r[2].ud[0] = 0x3f800000;
        f[12] = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x124bd0, 0x1dbe948)) // CCameraFollow::AddHeight
            return;
    L1dbe948:
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbe760, 0x1dbe798, 0x1dbe7cc, 0x1dbe7e0, 0x1dbe7f0, 0x1dbe8b8, 0x1dbe8c8, 0x1dbe8f0,
                            0x1dbe90c, 0x1dbe918, 0x1dbe948);
}
