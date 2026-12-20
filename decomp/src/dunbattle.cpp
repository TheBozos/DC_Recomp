// The dungeon's damage checks (BtCheckDamageProc) and motions (motionDrive): their statics left guest RAM for the
// native world (world.h: btDamage..., motion...).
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
        uint64_t sb(uint8_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void BtCheckDamageProc(): the dungeon's damage checks for a frame: the hit wait counted down
    // (btDamageSoundWait, a function static); the party's state (its status errors: BtSetStatusErr), the active
    // items used up when their slot runs out (CDngStatusData::CheckActItemSlot, DelActiveItem, their system message),
    // the life added (CUserStatus::AddNowLife), the hit sound 0xA2 (SndSePlay, then 30 frames' wait), the units'
    // ambient animation, the hit values (HitValueEntry into the ring at 0x1EC4940: btDamageEffectSlot, 16 slots of
    // 32 bytes, a function static). Its statics left guest RAM for the native world (world.h: btDamage...).
    DC_OVERLAY_ROUTINE(dun, 0x1dbafd0, "BtCheckDamageProc__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dbb09c: goto L1dbb09c;
        case 0x1dbb0e0: goto L1dbb0e0;
        case 0x1dbb15c: goto L1dbb15c;
        case 0x1dbb1bc: goto L1dbb1bc;
        case 0x1dbb1fc: goto L1dbb1fc;
        case 0x1dbb2b8: goto L1dbb2b8;
        case 0x1dbb2c0: goto L1dbb2c0;
        case 0x1dbb2f4: goto L1dbb2f4;
        case 0x1dbb374: goto L1dbb374;
        case 0x1dbb3f4: goto L1dbb3f4;
        case 0x1dbb414: goto L1dbb414;
        case 0x1dbb440: goto L1dbb440;
        case 0x1dbb458: goto L1dbb458;
        case 0x1dbb494: goto L1dbb494;
        case 0x1dbb4ac: goto L1dbb4ac;
        case 0x1dbb510: goto L1dbb510;
        case 0x1dbb528: goto L1dbb528;
        case 0x1dbb584: goto L1dbb584;
        case 0x1dbb59c: goto L1dbb59c;
        case 0x1dbb600: goto L1dbb600;
        case 0x1dbb618: goto L1dbb618;
        case 0x1dbb674: goto L1dbb674;
        case 0x1dbb68c: goto L1dbb68c;
        case 0x1dbb6f0: goto L1dbb6f0;
        case 0x1dbb708: goto L1dbb708;
        case 0x1dbb764: goto L1dbb764;
        case 0x1dbb77c: goto L1dbb77c;
        case 0x1dbb7e8: goto L1dbb7e8;
        case 0x1dbb804: goto L1dbb804;
        case 0x1dbb834: goto L1dbb834;
        case 0x1dbb8a8: goto L1dbb8a8;
        case 0x1dbb8cc: goto L1dbb8cc;
        case 0x1dbb8e0: goto L1dbb8e0;
        case 0x1dbb918: goto L1dbb918;
        case 0x1dbb93c: goto L1dbb93c;
        case 0x1dbb9a0: goto L1dbb9a0;
        case 0x1dbb9bc: goto L1dbb9bc;
        case 0x1dbb9cc: goto L1dbb9cc;
        case 0x1dbbac0: goto L1dbbac0;
        case 0x1dbbadc: goto L1dbbadc;
        case 0x1dbbaf8: goto L1dbbaf8;
        case 0x1dbbb68: goto L1dbbb68;
        case 0x1dbbbf4: goto L1dbbbf4;
        case 0x1dbbc18: goto L1dbbc18;
        case 0x1dbbc2c: goto L1dbbc2c;
        case 0x1dbbc64: goto L1dbbc64;
        case 0x1dbbc88: goto L1dbbc88;
        case 0x1dbbd10: goto L1dbbd10;
        case 0x1dbbd4c: goto L1dbbd4c;
        case 0x1dbbe48: goto L1dbbe48;
        case 0x1dbbe7c: goto L1dbbe7c;
        default: break;
        }
        call.open(0x170, saves);
        r[22] = {};
        r[30] = {};
        r[2].ud[0] = sb(w.btDamageSoundWaitSet);
        if (r[2].ud[0] == 0)
        {
            w.btDamageSoundWait = 0;
            r[2].ud[0] = 1;
            w.btDamageSoundWaitSet = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = sx(w.btDamageSoundWait);
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
            w.btDamageSoundWait = r[2].uw[0];
        }
        r[1].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(world().debugStatus.setting50);
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = sx(world().dunStatus);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6)));
            half(call, r[3].uw[0] + 0x12) = static_cast<uint16_t>(r[2].uw[0]);
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1dc0000;
            r[2].ud[0] = sx(btActStatus(call.ram).hitRecover);
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = sx(btActStatus(call.ram).attackGuard);
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0xa0);
                    r[2].ud[0] = 0x1ea0000;
                    r[5].ud[0] = 0x1ea1d30;
                    if (call.callGuest(8, 0x121830, 0x1dbb09c))
                        return;
                L1dbb09c:
                    r[5].ud[0] = sx(world().dunStatus);
                    r[2].ud[0] = 0x1dc0000;
                    r[2].ud[0] = 0x1dc1b40;
                    r[4].ud[0] = sx(call.sp() + 0x110);
                    lq(call.ram, r[2].uw[0], &r[3]);
                    r[2].ud[0] = dunCharaHitHeights(call.ram).heights45;
                    sq(call.ram, r[4].uw[0], &r[3]);
                    dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[5].uw[0])));
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                    f[12] = word(call, r[2].uw[0] + 0x110);
                    r[4].ud[0] = sx(world().dunCollision);
                    r[5].ud[0] = sx(call.sp() + 0xa0);
                    r[6].ud[0] = 1;
                    if (call.callGuest(8, 0x1b5920, 0x1dbb0e0))
                        return;
                L1dbb0e0:
                    r[16] = r[2];
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[16].ud[0] != r[2].ud[0])
                    {
                        r[22].ud[0] = 1;
                        r[1].ud[0] = 0x1dc0000;
                        r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
                        r[2].ud[0] = 6;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[30] = r[22];
                        }
                        r[1].ud[0] = 0x1eb0000;
                        bombInfo(call.ram).aiming = 0;
                        r[3].ud[0] = sx(0xffffffff);
                        r[1].ud[0] = 0x1eb0000;
                        bombInfo(call.ram).throwStep = r[3].uw[0];
                        r[2].ud[0] = 1;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).padOn = static_cast<uint16_t>(r[2].uw[0]);
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).attackRunning = 0;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).attackProtect = 0;
                        r[1].ud[0] = 0x1ec0000;
                        r[2].ud[0] = sx(activeItem(call.ram).modelHandle);
                        if (r[2].ud[0] != r[3].ud[0])
                        {
                            r[1].ud[0] = 0x1ec0000;
                            r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                            if (call.callGuest(8, 0x1d4940, 0x1dbb15c))
                                return;
                        L1dbb15c:
                            r[2].ud[0] = sx(0xffffffff);
                            r[1].ud[0] = 0x1ec0000;
                            activeItem(call.ram).modelHandle = r[2].uw[0];
                        }
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).lungeSpeed = 0;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).ozumondPending = 0;
                        r[2].ud[0] = 0x42c80000;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).gauge = r[2].uw[0];
                        world().dunHudFlag3 = 0;
                        world().dunHudFlag4 = 0;
                        r[5].ud[0] = sx(world().dunRubyShot);
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[5].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = sx(world().dunStatus);
                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                            r[2].ud[0] = 3;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[4].ud[0] = sx(world().dunShotEffect);
                                if (call.callGuest(8, 0x1acc10, 0x1dbb1bc))
                                    return;
                            L1dbb1bc:
                                r[2].ud[0] = sx(0xffffffff);
                                world().dunRubyShot = r[2].uw[0];
                            }
                        }
                        r[3].ud[0] = sx(world().dunCollision);
                        r[2].ud[0] = sx(r[16].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                        r[21].ud[0] = sx(r[2].uw[0] << 5);
                        r[20].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                        r[17].ud[0] = sx(word(call, r[20].uw[0] + 0x34));
                        r[3].ud[0] = sx(world().dunStatus);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[18].ud[0] = sx(word(call, r[2].uw[0] + 0x4348));
                        r[4].ud[0] = 8;
                        if (call.callGuest(8, 0x1b1930, 0x1dbb1fc))
                            return;
                    L1dbb1fc:
                        if (r[2].ud[0] != 0)
                        {
                            r[18].ud[0] = sx(r[18].uw[0] << 1);
                        }
                        r[17].ud[0] = sx(r[17].uw[0] - r[18].uw[0]);
                        if (sd(r[17].ud[0]) <= 0)
                        {
                            r[17] = {};
                        }
                        r[2].ud[0] = sx(world().dunCollision);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x58));
                        r[18].ud[0] = sx(0xffffffff);
                        if (r[2].ud[0] != r[18].ud[0])
                        {
                            r[3].ud[0] = sx(r[2].uw[0] - 0xc8);
                            r[2].ud[0] = 5;
                            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                            if (r[2].ud[0] == 0)
                            {
                                call.ctx->pc = 0x1dbb244; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                            }
                            r[18].ud[0] = call.ctx->lo;
                            r[4].ud[0] = sx(world().nowMonstorUnit);
                            if (sd(r[18].ud[0]) >= 0)
                            {
                                r[1].ud[0] = sd(r[18].ud[0]) < 16 ? 1 : 0;
                                if (r[1].ud[0] != 0)
                                {
                                    r[2].ud[0] = sx(r[18].uw[0] << 2);
                                    r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                    r[1].ud[0] = 0x20000;
                                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                                    word(call, r[1].uw[0] - 0x1b70) = r[17].uw[0];
                                }
                            }
                            r[2].ud[0] = 0x3510;
                            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(world().nowMonstorUnit);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0xb0);
                            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                            if (call.callGuest(8, r[25].uw[0], 0x1dbb2b8))
                                return;
                        }
                    L1dbb2b8:
                        if (call.callGuest(8, 0x1046f8, 0x1dbb2c0))
                            return;
                    L1dbb2c0:
                        f[0] = r[2].uw[0];
                        f[1] = bozo::ps2f::fromInt(f[0]);
                        r[2].ud[0] = 0x42c80000;
                        f[0] = r[2].uw[0];
                        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                        r[2].ud[0] = 0x4f000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1dbb2f4))
                            return;
                    L1dbb2f4:
                        r[19] = r[2];
                        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x50));
                        r[2].ud[0] = 0x40000;
                        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = sd(r[19].ud[0]) < 20 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(0xffffffff);
                                if (r[18].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = sx(world().dunStatus);
                                    r[4].ud[0] = sx(r[2].uw[0] + 0x4346);
                                    r[3].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[2].uw[0]);
                                    r[1].ud[0] = sd(r[3].ud[0]) < 11 ? 1 : 0;
                                    if (r[1].ud[0] == 0)
                                    {
                                        r[2].ud[0] = 5;
                                        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                                        if (r[2].ud[0] == 0)
                                        {
                                            call.ctx->pc = 0x1dbb34c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                                        }
                                        r[23].ud[0] = call.ctx->lo;
                                        r[2].ud[0] = half(call, r[4].uw[0]);
                                        r[2].ud[0] = sx(r[2].uw[0] - r[23].uw[0]);
                                        half(call, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                        r[4].ud[0] = 0xdf;
                                        r[5].ud[0] = sx(0xffffffff);
                                        r[6] = {};
                                        if (call.callGuest(8, 0x15a6b0, 0x1dbb374))
                                            return;
                                    L1dbb374:
                                        r[4].ud[0] = sx(world().nowMonstorUnit);
                                        r[2].ud[0] = sx(r[18].uw[0] << 2);
                                        r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                                        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                        r[1].ud[0] = 0x20000;
                                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1bf4));
                                        r[2].ud[0] = sx(r[2].uw[0] + r[23].uw[0]);
                                        r[1].ud[0] = 0x20000;
                                        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                                        word(call, r[1].uw[0] - 0x1bf4) = r[2].uw[0];
                                        r[2].ud[0] = 0xb5;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).messageId = r[2].uw[0];
                                        r[2].ud[0] = 0xb4;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).framesLeft = r[2].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).altWindow = 0;
                                    }
                                }
                            }
                        }
                        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x50));
                        r[2].ud[0] = r[2].ud[0] & 0x1000;
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = sd(r[19].ud[0]) < 65 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[4].ud[0] = 8;
                                if (call.callGuest(8, 0x1b1bb0, 0x1dbb3f4))
                                    return;
                            }
                        }
                    L1dbb3f4:
                        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x50));
                        r[2].ud[0] = 0x100000;
                        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = 4;
                            if (call.callGuest(8, 0x1b1bb0, 0x1dbb414))
                                return;
                        }
                    L1dbb414:
                        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x50));
                        r[2].ud[0] = r[2].ud[0] & 0x100;
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = sd(r[19].ud[0]) < 65 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[4].ud[0] = sx(world().dunStatus);
                                r[5].ud[0] = 0x84;
                                if (call.callGuest(8, 0x1be460, 0x1dbb440))
                                    return;
                            L1dbb440:
                                r[3].ud[0] = sx(0xffffffff);
                                if (r[2].ud[0] == r[3].ud[0])
                                {
                                    r[4].ud[0] = 4;
                                    if (call.callGuest(8, 0x1b1bb0, 0x1dbb458))
                                        return;
                                L1dbb458:
                                    goto L1dbb4c8;
                                }
                                r[4].ud[0] = sx(world().dunStatus);
                                r[3].ud[0] = sx(r[2].uw[0] << 2);
                                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                r[4].ud[0] = sx(r[3].uw[0] + 0xb1c);
                                r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                                r[3].ud[0] = sx(word(call, r[4].uw[0]));
                                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                                word(call, r[4].uw[0]) = r[3].uw[0];
                                if (sd(r[3].ud[0]) <= 0)
                                {
                                    r[4].ud[0] = sx(r[2].uw[0] + 0x1);
                                    if (call.callGuest(8, 0x1dbf9d0, 0x1dbb494)) // DelActiveItem
                                        return;
                                L1dbb494:
                                    r[2].ud[0] = 0xb7;
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).messageId = r[2].uw[0];
                                    r[4].ud[0] = 0x84;
                                    if (call.callGuest(8, 0x1d1000, 0x1dbb4ac))
                                        return;
                                L1dbb4ac:
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).itemName1 = r[2].uw[0];
                                    r[2].ud[0] = 0xb4;
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).framesLeft = r[2].uw[0];
                                    r[1].ud[0] = 0x1ea0000;
                                    dngMessMan(call.ram).altWindow = 0;
                                }
                            }
                        }
                    L1dbb4c8:
                        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x50));
                        r[2].ud[0] = r[2].ud[0] & 0x200;
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = sd(r[19].ud[0]) < 65 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[4].ud[0] = sx(world().dunStatus);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                                r[2].ud[0] = sx(r[2].uw[0] << 2);
                                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x42c8));
                                r[2].ud[0] = r[2].ud[0] & 0x10;
                                if (r[2].ud[0] == 0)
                                {
                                    r[5].ud[0] = 0x87;
                                    if (call.callGuest(8, 0x1be460, 0x1dbb510))
                                        return;
                                L1dbb510:
                                    r[3].ud[0] = sx(0xffffffff);
                                    if (r[2].ud[0] == r[3].ud[0])
                                    {
                                        r[4].ud[0] = 0x10;
                                        if (call.callGuest(8, 0x1b1bb0, 0x1dbb528))
                                            return;
                                    L1dbb528:
                                        r[2].ud[0] = 0xbb;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).messageId = r[2].uw[0];
                                        r[2].ud[0] = 0xb4;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).framesLeft = r[2].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).altWindow = 0;
                                        goto L1dbb5b8;
                                    }
                                    r[4].ud[0] = sx(world().dunStatus);
                                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                    r[4].ud[0] = sx(r[3].uw[0] + 0xb1c);
                                    r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                                    r[3].ud[0] = sx(word(call, r[4].uw[0]));
                                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                                    word(call, r[4].uw[0]) = r[3].uw[0];
                                    if (sd(r[3].ud[0]) <= 0)
                                    {
                                        r[4].ud[0] = sx(r[2].uw[0] + 0x1);
                                        if (call.callGuest(8, 0x1dbf9d0, 0x1dbb584)) // DelActiveItem
                                            return;
                                    L1dbb584:
                                        r[2].ud[0] = 0xb7;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).messageId = r[2].uw[0];
                                        r[4].ud[0] = 0x87;
                                        if (call.callGuest(8, 0x1d1000, 0x1dbb59c))
                                            return;
                                    L1dbb59c:
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).itemName1 = r[2].uw[0];
                                        r[2].ud[0] = 0xb4;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).framesLeft = r[2].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).altWindow = 0;
                                    }
                                }
                            }
                        }
                    L1dbb5b8:
                        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x50));
                        r[2].ud[0] = r[2].ud[0] & 0x400;
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = sd(r[19].ud[0]) < 65 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[4].ud[0] = sx(world().dunStatus);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                                r[2].ud[0] = sx(r[2].uw[0] << 2);
                                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x42c8));
                                r[2].ud[0] = r[2].ud[0] & 0x20;
                                if (r[2].ud[0] == 0)
                                {
                                    r[5].ud[0] = 0x85;
                                    if (call.callGuest(8, 0x1be460, 0x1dbb600))
                                        return;
                                L1dbb600:
                                    r[3].ud[0] = sx(0xffffffff);
                                    if (r[2].ud[0] == r[3].ud[0])
                                    {
                                        r[4].ud[0] = 0x20;
                                        if (call.callGuest(8, 0x1b1bb0, 0x1dbb618))
                                            return;
                                    L1dbb618:
                                        r[2].ud[0] = 0xb9;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).messageId = r[2].uw[0];
                                        r[2].ud[0] = 0xb4;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).framesLeft = r[2].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).altWindow = 0;
                                        goto L1dbb6a8;
                                    }
                                    r[4].ud[0] = sx(world().dunStatus);
                                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                    r[4].ud[0] = sx(r[3].uw[0] + 0xb1c);
                                    r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                                    r[3].ud[0] = sx(word(call, r[4].uw[0]));
                                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                                    word(call, r[4].uw[0]) = r[3].uw[0];
                                    if (sd(r[3].ud[0]) <= 0)
                                    {
                                        r[4].ud[0] = sx(r[2].uw[0] + 0x1);
                                        if (call.callGuest(8, 0x1dbf9d0, 0x1dbb674)) // DelActiveItem
                                            return;
                                    L1dbb674:
                                        r[2].ud[0] = 0xb7;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).messageId = r[2].uw[0];
                                        r[4].ud[0] = 0x85;
                                        if (call.callGuest(8, 0x1d1000, 0x1dbb68c))
                                            return;
                                    L1dbb68c:
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).itemName1 = r[2].uw[0];
                                        r[2].ud[0] = 0xb4;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).framesLeft = r[2].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).altWindow = 0;
                                    }
                                }
                            }
                        }
                    L1dbb6a8:
                        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x50));
                        r[2].ud[0] = r[2].ud[0] & 0x800;
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = sd(r[19].ud[0]) < 65 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[4].ud[0] = sx(world().dunStatus);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                                r[2].ud[0] = sx(r[2].uw[0] << 2);
                                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x42c8));
                                r[2].ud[0] = r[2].ud[0] & 0x40;
                                if (r[2].ud[0] == 0)
                                {
                                    r[5].ud[0] = 0x86;
                                    if (call.callGuest(8, 0x1be460, 0x1dbb6f0))
                                        return;
                                L1dbb6f0:
                                    r[3].ud[0] = sx(0xffffffff);
                                    if (r[2].ud[0] == r[3].ud[0])
                                    {
                                        r[4].ud[0] = 0x40;
                                        if (call.callGuest(8, 0x1b1bb0, 0x1dbb708))
                                            return;
                                    L1dbb708:
                                        r[2].ud[0] = 0xba;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).messageId = r[2].uw[0];
                                        r[2].ud[0] = 0xb4;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).framesLeft = r[2].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).altWindow = 0;
                                        goto L1dbb798;
                                    }
                                    r[4].ud[0] = sx(world().dunStatus);
                                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                                    r[4].ud[0] = sx(r[3].uw[0] + 0xb1c);
                                    r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
                                    r[3].ud[0] = sx(word(call, r[4].uw[0]));
                                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                                    word(call, r[4].uw[0]) = r[3].uw[0];
                                    if (sd(r[3].ud[0]) <= 0)
                                    {
                                        r[4].ud[0] = sx(r[2].uw[0] + 0x1);
                                        if (call.callGuest(8, 0x1dbf9d0, 0x1dbb764)) // DelActiveItem
                                            return;
                                    L1dbb764:
                                        r[2].ud[0] = 0xb7;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).messageId = r[2].uw[0];
                                        r[4].ud[0] = 0x86;
                                        if (call.callGuest(8, 0x1d1000, 0x1dbb77c))
                                            return;
                                    L1dbb77c:
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).itemName1 = r[2].uw[0];
                                        r[2].ud[0] = 0xb4;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).framesLeft = r[2].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).altWindow = 0;
                                    }
                                }
                            }
                        }
                    L1dbb798:
                        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x50));
                        r[2].ud[0] = 0x80000;
                        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(world().dunStatus);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                            r[2].ud[0] = sx(r[2].uw[0] << 1);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
                            r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                        }
                        r[2].ud[0] = sx(world().dunCollision);
                        r[5].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x4c));
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[4].ud[0] = sx(call.sp() + 0xc0);
                            if (call.callGuest(8, 0x121830, 0x1dbb7e8))
                                return;
                        L1dbb7e8:
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            r[5].ud[0] = 1;
                            r[6].ud[0] = 0xe6;
                            r[7].ud[0] = 0x16;
                            if (call.callGuest(8, 0x12b940, 0x1dbb804))
                                return;
                        L1dbb804:
                            r[1].ud[0] = 0x1dc0000;
                            r[3].ud[0] = sx(btActStatus(call.ram).attackKind);
                            r[2].ud[0] = 9;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[2].ud[0] = sx(world().dunCollision);
                                r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                                r[2].ud[0] = 0x1dc0000;
                                r[4].ud[0] = 0x1dc2570;
                                r[5].ud[0] = sx(r[3].uw[0] + 0x20);
                                if (call.callGuest(8, 0x121830, 0x1dbb834))
                                    return;
                            L1dbb834:
                                r[2].ud[0] = 0x41200000;
                                f[1] = r[2].uw[0];
                                r[1].ud[0] = 0x1dc0000;
                                f[0] = blowVelo(call.ram).x;
                                f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
                                r[1].ud[0] = 0x1dc0000;
                                velo(call.ram).velX = f[0];
                                r[1].ud[0] = 0x1dc0000;
                                f[0] = blowVelo(call.ram).z;
                                f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
                                r[1].ud[0] = 0x1dc0000;
                                velo(call.ram).velZ = f[0];
                                r[4].ud[0] = sx(world().dunCollision);
                                r[2].ud[0] = sx(r[21].uw[0] + r[4].uw[0]);
                                r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x48));
                                r[2].ud[0] = 3;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = sx(r[16].uw[0] << 2);
                                    r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                    word(call, r[2].uw[0] + 0x3c00) = 0;
                                }
                                r[2].ud[0] = sx(w.btDamageSoundWait);
                                if (sd(r[2].ud[0]) > 0)
                                    goto L1dbba8c;
                                r[4].ud[0] = 0xa2;
                                r[5].ud[0] = sx(0xffffffff);
                                r[6] = {};
                                if (call.callGuest(8, 0x15a6b0, 0x1dbb8a8))
                                    return;
                            L1dbb8a8:
                                r[2].ud[0] = 0x1e;
                                w.btDamageSoundWait = r[2].uw[0];
                                goto L1dbba8c;
                            }
                            r[4].ud[0] = 0x1af;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1dbb8cc))
                                return;
                        L1dbb8cc:
                            r[4].ud[0] = 0xa1;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1dbb8e0))
                                return;
                        L1dbb8e0:
                            r[2].ud[0] = 0xf;
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).hurtFrames = static_cast<uint16_t>(r[2].uw[0]);
                            r[2].ud[0] = 0x43200000;
                            f[12] = r[2].uw[0];
                            r[2].ud[0] = 0x437f0000;
                            f[14] = r[2].uw[0];
                            r[2].ud[0] = 0x3f800000;
                            f[13] = r[2].uw[0];
                            f[15] = 0;
                            f[16] = f[15];
                            if (call.callGuest(8, 0x1dc1000, 0x1dbb918))
                                return;
                        L1dbb918:
                            r[4].ud[0] = sx(world().dunStatus);
                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                            r[2].ud[0] = sx(0 - r[17].uw[0]);
                            r[6].ud[0] = r[2].ud[0] << 48;
                            r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 48);
                            r[2].ud[0] = 0x41200000;
                            f[12] = r[2].uw[0];
                            if (call.callGuest(8, 0x1be710, 0x1dbb93c))
                                return;
                        L1dbb93c:
                            r[2].ud[0] = 0x1dc0000;
                            r[2].ud[0] = 0x1dc2840;
                            r[5].ud[0] = sx(call.sp() + 0xd0);
                            lq(call.ram, r[2].uw[0], &r[2]);
                            sq(call.ram, r[5].uw[0], &r[2]);
                            r[6].ud[0] = sx(world().dunStatus);
                            r[2].ud[0] = 0x1dc0000;
                            r[2].ud[0] = 0x1dc1b40;
                            r[4].ud[0] = sx(call.sp() + 0x130);
                            lq(call.ram, r[2].uw[0], &r[3]);
                            r[2].ud[0] = dunCharaHitHeights(call.ram).heights45;
                            sq(call.ram, r[4].uw[0], &r[3]);
                            dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[6].uw[0])));
                            r[2].ud[0] = sx(r[2].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                            f[0] = word(call, r[2].uw[0] + 0x130);
                            word(call, call.sp() + 0xd4) = f[0];
                            r[4].ud[0] = sx(world().dunHitValues);
                            r[6] = r[17];
                            r[7].ud[0] = 2;
                            r[1].ud[0] = 0x1ea0000;
                            r[8].ud[0] = sx(charaMain(call.ram).rootFrame);
                            if (call.callGuest(8, 0x1b6300, 0x1dbb9a0))
                                return;
                        L1dbb9a0:
                            r[2].ud[0] = sx(world().dunCollision);
                            r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
                            r[2].ud[0] = 0x1dc0000;
                            r[4].ud[0] = 0x1dc2570;
                            r[5].ud[0] = sx(r[3].uw[0] + 0x20);
                            if (call.callGuest(8, 0x121830, 0x1dbb9bc))
                                return;
                        L1dbb9bc:
                            r[2].ud[0] = 0x1dc0000;
                            r[4].ud[0] = 0x1dc2570;
                            if (call.callGuest(8, 0x1dc0e80, 0x1dbb9cc)) // unitBlowActionRot
                                return;
                        L1dbb9cc:
                            r[4].ud[0] = sx(world().dunCollision);
                            r[2].ud[0] = sx(r[21].uw[0] + r[4].uw[0]);
                            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x48));
                            r[2].ud[0] = 3;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = sx(r[16].uw[0] << 2);
                                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                word(call, r[2].uw[0] + 0x3c00) = 0;
                            }
                            r[3].ud[0] = sx(world().dunStatus);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                            r[2].ud[0] = sx(r[2].uw[0] << 1);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x12)));
                            r[1].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[2].ud[0] = 5;
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).attackRunning = r[2].uw[0];
                                r[2].ud[0] = 6;
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).motion = r[2].uw[0];
                                r[1].ud[0] = 0x1ea0000;
                                r[2].ud[0] = sx(charaMain(call.ram).keyData);
                                f[0] = word(call, r[2].uw[0] + 0x60);
                                f[0] = bozo::ps2f::fromInt(f[0]);
                                r[1].ud[0] = 0x1ea0000;
                                charaMain(call.ram).motionFrame = f[0];
                            }
                            else
                            {
                                r[2].ud[0] = 4;
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).attackRunning = r[2].uw[0];
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).motion = r[2].uw[0];
                                r[1].ud[0] = 0x1ea0000;
                                r[2].ud[0] = sx(charaMain(call.ram).keyData);
                                f[0] = word(call, r[2].uw[0] + 0x40);
                                f[0] = bozo::ps2f::fromInt(f[0]);
                                r[1].ud[0] = 0x1ea0000;
                                charaMain(call.ram).motionFrame = f[0];
                            }
                            r[2].ud[0] = 1;
                            world().dunBattleTold = r[2].uw[0];
                            world().dunTarget = 0;
                            r[2].ud[0] = 0xa0;
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).hitRecover = r[2].uw[0];
                        }
                    L1dbba8c:
                        r[3].ud[0] = sx(world().dunCollision);
                        r[2].ud[0] = sx(r[21].uw[0] + r[3].uw[0]);
                        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x4c));
                        r[2].ud[0] = 2;
                        if (r[4].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 4;
                            if (r[4].ud[0] != r[2].ud[0])
                                goto L1dbbe7c;
                        }
                        r[5].ud[0] = sx(r[3].uw[0] + r[21].uw[0]);
                        r[4].ud[0] = sx(call.sp() + 0xe0);
                        if (call.callGuest(8, 0x121830, 0x1dbbac0))
                            return;
                    L1dbbac0:
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        r[5].ud[0] = 1;
                        r[6].ud[0] = 0xdc;
                        r[7].ud[0] = 0xc;
                        if (call.callGuest(8, 0x12b940, 0x1dbbadc))
                            return;
                    L1dbbadc:
                        if (r[30].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(call.sp() + 0xf0);
                            r[2].ud[0] = 0x1ea0000;
                            r[5].ud[0] = 0x1ea1d30;
                            if (call.callGuest(8, 0x121830, 0x1dbbaf8))
                                return;
                        L1dbbaf8:
                            r[2].ud[0] = sx(0xffffffff);
                            if (r[18].ud[0] != r[2].ud[0])
                            {
                                f[1] = word(call, call.sp() + 0xf0);
                                f[0] = word(call, call.sp() + 0xb0);
                                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                                word(call, call.sp() + 0xf0) = f[0];
                                word(call, call.sp() + 0xf4) = 0;
                                f[1] = word(call, call.sp() + 0xf8);
                                f[0] = word(call, call.sp() + 0xb8);
                                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                                word(call, call.sp() + 0xf8) = f[0];
                            }
                            else
                            {
                                f[1] = word(call, call.sp() + 0xf0);
                                f[0] = word(call, call.sp() + 0xe0);
                                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                                word(call, call.sp() + 0xf0) = f[0];
                                word(call, call.sp() + 0xf4) = 0;
                                f[1] = word(call, call.sp() + 0xf8);
                                f[0] = word(call, call.sp() + 0xe8);
                                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                                word(call, call.sp() + 0xf8) = f[0];
                            }
                            r[2].ud[0] = 0x1ec0000;
                            r[4].ud[0] = 0x1ec4940;
                            r[5].ud[0] = sx(call.sp() + 0xe0);
                            if (call.callGuest(8, 0x121830, 0x1dbbb68))
                                return;
                        L1dbbb68:
                            r[2].ud[0] = 1;
                            r[1].ud[0] = 0x1ec0000;
                            myHitPointMark(call.ram).shown = r[2].uw[0];
                            r[1].ud[0] = 0x1ec0000;
                            myHitPointMark(call.ram).blink = 0;
                            r[2].ud[0] = 0x10;
                            r[1].ud[0] = 0x1ec0000;
                            myHitPointMark(call.ram).timer = r[2].uw[0];
                            r[2].ud[0] = 0x40000000;
                            f[1] = r[2].uw[0];
                            f[0] = word(call, call.sp() + 0xf0);
                            f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
                            r[1].ud[0] = 0x1dc0000;
                            velo(call.ram).velX = f[0];
                            f[0] = word(call, call.sp() + 0xf8);
                            f[0] = bozo::fdiv(call.ctx, f[0], f[1]);
                            r[1].ud[0] = 0x1dc0000;
                            velo(call.ram).velZ = f[0];
                            r[4].ud[0] = sx(world().dunCollision);
                            r[2].ud[0] = sx(r[21].uw[0] + r[4].uw[0]);
                            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x48));
                            r[2].ud[0] = 3;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = sx(r[16].uw[0] << 2);
                                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                                word(call, r[2].uw[0] + 0x3c00) = 0;
                            }
                            r[2].ud[0] = sx(w.btDamageSoundWait);
                            if (sd(r[2].ud[0]) > 0)
                                goto L1dbbe7c;
                            r[4].ud[0] = 0xa2;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1dbbbf4))
                                return;
                        L1dbbbf4:
                            r[2].ud[0] = 0x1e;
                            w.btDamageSoundWait = r[2].uw[0];
                            goto L1dbbe7c;
                        }
                        r[4].ud[0] = 0x1ae;
                        r[5].ud[0] = sx(0xffffffff);
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x1dbbc18))
                            return;
                    L1dbbc18:
                        r[4].ud[0] = 0xa1;
                        r[5].ud[0] = sx(0xffffffff);
                        r[6] = {};
                        if (call.callGuest(8, 0x15a6b0, 0x1dbbc2c))
                            return;
                    L1dbbc2c:
                        r[2].ud[0] = 0x19;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).hurtFrames = static_cast<uint16_t>(r[2].uw[0]);
                        r[2].ud[0] = 0x42a00000;
                        f[12] = r[2].uw[0];
                        r[2].ud[0] = 0x3f800000;
                        f[13] = r[2].uw[0];
                        r[2].ud[0] = 0x437f0000;
                        f[14] = r[2].uw[0];
                        f[15] = 0;
                        f[16] = f[15];
                        if (call.callGuest(8, 0x1dc1000, 0x1dbbc64))
                            return;
                    L1dbbc64:
                        r[4].ud[0] = sx(world().dunStatus);
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                        r[2].ud[0] = sx(0 - r[17].uw[0]);
                        r[6].ud[0] = r[2].ud[0] << 48;
                        r[6].ud[0] = static_cast<uint64_t>(sd(r[6].ud[0]) >> 48);
                        r[2].ud[0] = 0x41200000;
                        f[12] = r[2].uw[0];
                        if (call.callGuest(8, 0x1be710, 0x1dbbc88))
                            return;
                    L1dbbc88:
                        r[4].ud[0] = sx(world().dunCollision);
                        r[2].ud[0] = sx(r[21].uw[0] + r[4].uw[0]);
                        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x48));
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = sx(r[16].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                            word(call, r[2].uw[0] + 0x3c00) = 0;
                        }
                        r[2].ud[0] = 0x1dc0000;
                        r[2].ud[0] = 0x1dc2850;
                        r[5].ud[0] = sx(call.sp() + 0x100);
                        lq(call.ram, r[2].uw[0], &r[2]);
                        sq(call.ram, r[5].uw[0], &r[2]);
                        r[6].ud[0] = sx(world().dunStatus);
                        r[2].ud[0] = 0x1dc0000;
                        r[2].ud[0] = 0x1dc1b40;
                        r[4].ud[0] = sx(call.sp() + 0x150);
                        lq(call.ram, r[2].uw[0], &r[3]);
                        r[2].ud[0] = dunCharaHitHeights(call.ram).heights45;
                        sq(call.ram, r[4].uw[0], &r[3]);
                        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[6].uw[0])));
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                        f[0] = word(call, r[2].uw[0] + 0x150);
                        word(call, call.sp() + 0x104) = f[0];
                        r[4].ud[0] = sx(world().dunHitValues);
                        r[6] = r[17];
                        r[7].ud[0] = 2;
                        r[1].ud[0] = 0x1ea0000;
                        r[8].ud[0] = sx(charaMain(call.ram).rootFrame);
                        if (call.callGuest(8, 0x1b6300, 0x1dbbd10))
                            return;
                    L1dbbd10:
                        r[2].ud[0] = sb(w.btDamageEffectSlotSet);
                        if (r[2].ud[0] == 0)
                        {
                            w.btDamageEffectSlot = 0;
                            r[2].ud[0] = 1;
                            w.btDamageEffectSlotSet = static_cast<uint8_t>(r[2].uw[0]);
                        }
                        r[2].ud[0] = sx(w.btDamageEffectSlot);
                        r[3].ud[0] = sx(r[2].uw[0] << 5);
                        r[2].ud[0] = 0x1ec0000;
                        r[2].ud[0] = 0x1ec4940;
                        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[4] = r[16];
                        r[5].ud[0] = sx(call.sp() + 0xe0);
                        if (call.callGuest(8, 0x121830, 0x1dbbd4c))
                            return;
                    L1dbbd4c:
                        r[2].ud[0] = 1;
                        word(call, r[16].uw[0] + 0x18) = r[2].uw[0];
                        word(call, r[16].uw[0] + 0x14) = 0;
                        r[2].ud[0] = 0x10;
                        word(call, r[16].uw[0] + 0x10) = r[2].uw[0];
                        r[3].ud[0] = sx(w.btDamageEffectSlot);
                        r[2].ud[0] = sd(r[3].ud[0]) < 15 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            w.btDamageEffectSlot = 0;
                        }
                        else
                        {
                            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                            w.btDamageEffectSlot = r[2].uw[0];
                        }
                        f[1] = w.dunMoveDist;
                        f[0] = gpWord(call, -0x7c24);
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dbbdb8;
                        }
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).attackRunning = 0;
                        r[2].ud[0] = 0x1d;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).motion = r[2].uw[0];
                        goto L1dbbde4;
                    L1dbbdb8:
                        r[2].ud[0] = 4;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).attackRunning = r[2].uw[0];
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).motion = r[2].uw[0];
                        r[1].ud[0] = 0x1ea0000;
                        r[2].ud[0] = sx(charaMain(call.ram).keyData);
                        f[0] = word(call, r[2].uw[0] + 0x40);
                        f[0] = bozo::ps2f::fromInt(f[0]);
                        r[1].ud[0] = 0x1ea0000;
                        charaMain(call.ram).motionFrame = f[0];
                    L1dbbde4:
                        r[2].ud[0] = 1;
                        world().dunBattleTold = r[2].uw[0];
                        r[2].ud[0] = 0x50;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).hitRecover = r[2].uw[0];
                        r[2].ud[0] = sx(world().dunCollision);
                        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
                        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x4c));
                        r[2].ud[0] = 4;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 8;
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).hitRecover = r[2].uw[0];
                            r[2].ud[0] = 0x41200000;
                            f[12] = r[2].uw[0];
                            r[2].ud[0] = 0x3f800000;
                            f[13] = r[2].uw[0];
                            r[2].ud[0] = 0x437f0000;
                            f[14] = r[2].uw[0];
                            f[15] = 0;
                            f[16] = f[15];
                            if (call.callGuest(8, 0x1dc1000, 0x1dbbe48))
                                return;
                        L1dbbe48:
                            goto L1dbbe7c;
                        }
                        r[2].ud[0] = 0x42a00000;
                        f[12] = r[2].uw[0];
                        r[2].ud[0] = 0x437f0000;
                        f[14] = r[2].uw[0];
                        r[2].ud[0] = 0x3f800000;
                        f[13] = r[2].uw[0];
                        f[15] = 0;
                        f[16] = f[15];
                        if (call.callGuest(8, 0x1dc1000, 0x1dbbe7c))
                            return;
                    }
                }
            }
        L1dbbe7c:
            r[1].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(world().debugStatus.setting50);
            if (sd(r[2].ud[0]) > 0)
            {
                r[3].ud[0] = sx(world().dunStatus);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x6)));
                half(call, r[3].uw[0] + 0x12) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2] = r[22];
        }
        call.close(0x170, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbafd0, 0x1dbb09c, 0x1dbb0e0, 0x1dbb15c, 0x1dbb1bc, 0x1dbb1fc, 0x1dbb2b8, 0x1dbb2c0,
                            0x1dbb2f4, 0x1dbb374, 0x1dbb3f4, 0x1dbb414, 0x1dbb440, 0x1dbb458, 0x1dbb494, 0x1dbb4ac,
                            0x1dbb510, 0x1dbb528, 0x1dbb584, 0x1dbb59c, 0x1dbb600, 0x1dbb618, 0x1dbb674, 0x1dbb68c,
                            0x1dbb6f0, 0x1dbb708, 0x1dbb764, 0x1dbb77c, 0x1dbb7e8, 0x1dbb804, 0x1dbb834, 0x1dbb8a8,
                            0x1dbb8cc, 0x1dbb8e0, 0x1dbb918, 0x1dbb93c, 0x1dbb9a0, 0x1dbb9bc, 0x1dbb9cc, 0x1dbbac0,
                            0x1dbbadc, 0x1dbbaf8, 0x1dbbb68, 0x1dbbbf4, 0x1dbbc18, 0x1dbbc2c, 0x1dbbc64, 0x1dbbc88,
                            0x1dbbd10, 0x1dbbd4c, 0x1dbbe48, 0x1dbbe7c);

    // void motionDrive(): one frame of the dungeon's motions: the characters and motion models stepped
    // (CCharacter::Step, CMotionModel::Step), their frames placed and turned (CFrame::SearchFrame, SetRotType,
    // SetRotation; a spinning part turned by gp - 0x7A60 a frame, kept within pi: motionSpin, a function static), the
    // status errors (StatusErrCheck) with their sound 0x16 every few frames (motionSoundWait, a static), the shots'
    // effects and the hit marks (CSHOT_EFFECT, CHitMark, CHitPointMark); with the 0x800 status every 240 frames
    // (motionRegenFrames, a static) the life added (CUserStatus::AddNowLife). Its statics left guest RAM for the
    // native world (world.h: motion...).
    DC_OVERLAY_ROUTINE(dun, 0x1db7450, "motionDrive__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1db74a4: goto L1db74a4;
        case 0x1db74d8: goto L1db74d8;
        case 0x1db74e8: goto L1db74e8;
        case 0x1db74fc: goto L1db74fc;
        case 0x1db7518: goto L1db7518;
        case 0x1db763c: goto L1db763c;
        case 0x1db7658: goto L1db7658;
        case 0x1db76c0: goto L1db76c0;
        case 0x1db76cc: goto L1db76cc;
        case 0x1db76e8: goto L1db76e8;
        case 0x1db7700: goto L1db7700;
        case 0x1db770c: goto L1db770c;
        case 0x1db7728: goto L1db7728;
        case 0x1db7768: goto L1db7768;
        case 0x1db7788: goto L1db7788;
        case 0x1db77c0: goto L1db77c0;
        case 0x1db77e0: goto L1db77e0;
        case 0x1db7800: goto L1db7800;
        case 0x1db7848: goto L1db7848;
        case 0x1db78a8: goto L1db78a8;
        case 0x1db79b0: goto L1db79b0;
        case 0x1db79c0: goto L1db79c0;
        case 0x1db7a20: goto L1db7a20;
        case 0x1db7a2c: goto L1db7a2c;
        case 0x1db79d8: goto L1db79d8;
        case 0x1db7b34: goto L1db7b34;
        case 0x1db7b74: goto L1db7b74;
        case 0x1db7bb8: goto L1db7bb8;
        case 0x1db7be0: goto L1db7be0;
        case 0x1db7bfc: goto L1db7bfc;
        case 0x1db7c50: goto L1db7c50;
        case 0x1db7c5c: goto L1db7c5c;
        case 0x1db7c6c: goto L1db7c6c;
        case 0x1db7c88: goto L1db7c88;
        case 0x1db7c9c: goto L1db7c9c;
        case 0x1db7ca8: goto L1db7ca8;
        case 0x1db7cb4: goto L1db7cb4;
        case 0x1db7cc4: goto L1db7cc4;
        case 0x1db7df8: goto L1db7df8;
        case 0x1db7d40: goto L1db7d40;
        case 0x1db7e14: goto L1db7e14;
        case 0x1db7e28: goto L1db7e28;
        case 0x1db7ed0: goto L1db7ed0;
        case 0x1db7f2c: goto L1db7f2c;
        case 0x1db7f50: goto L1db7f50;
        case 0x1db80e0: goto L1db80e0;
        case 0x1db8148: goto L1db8148;
        case 0x1db817c: goto L1db817c;
        case 0x1db81f0: goto L1db81f0;
        case 0x1db8288: goto L1db8288;
        case 0x1db829c: goto L1db829c;
        case 0x1db82c8: goto L1db82c8;
        case 0x1db82d0: goto L1db82d0;
        case 0x1db82fc: goto L1db82fc;
        case 0x1db82dc: goto L1db82dc;
        case 0x1db8320: goto L1db8320;
        case 0x1db832c: goto L1db832c;
        case 0x1db833c: goto L1db833c;
        case 0x1db8368: goto L1db8368;
        case 0x1db8348: goto L1db8348;
        case 0x1db83a4: goto L1db83a4;
        case 0x1db8384: goto L1db8384;
        case 0x1db83c4: goto L1db83c4;
        case 0x1db83d4: goto L1db83d4;
        case 0x1db8408: goto L1db8408;
        case 0x1db8420: goto L1db8420;
        case 0x1db8434: goto L1db8434;
        case 0x1db83e0: goto L1db83e0;
        case 0x1db8460: goto L1db8460;
        case 0x1db84cc: goto L1db84cc;
        case 0x1db84ec: goto L1db84ec;
        case 0x1db84fc: goto L1db84fc;
        case 0x1db851c: goto L1db851c;
        case 0x1db852c: goto L1db852c;
        case 0x1db856c: goto L1db856c;
        case 0x1db8610: goto L1db8610;
        case 0x1db8648: goto L1db8648;
        case 0x1db8658: goto L1db8658;
        case 0x1db8684: goto L1db8684;
        case 0x1db8664: goto L1db8664;
        case 0x1db86bc: goto L1db86bc;
        case 0x1db86a0: goto L1db86a0;
        case 0x1db86d8: goto L1db86d8;
        case 0x1db86fc: goto L1db86fc;
        case 0x1db86e8: goto L1db86e8;
        case 0x1db871c: goto L1db871c;
        case 0x1db872c: goto L1db872c;
        case 0x1db873c: goto L1db873c;
        case 0x1db8748: goto L1db8748;
        case 0x1db8754: goto L1db8754;
        case 0x1db8764: goto L1db8764;
        default: break;
        }
        call.open(0xa0, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[3].ud[0] = sx(world().dunStatus);
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
        r[3].ud[0] = sx(w.dunAllDraw);
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(world().dunEventMode);
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = sx(w.dunPaused);
                r[2].ud[0] = sx(world().dunHudFlag3);
                r[5].ud[0] = r[3].ud[0] | r[2].ud[0];
                r[4].ud[0] = sx(world().nowMonstorUnit);
                if (call.callGuest(8, 0x1dd540, 0x1db74a4))
                    return;
            }
        L1db74a4:
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).charaOn);
            if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = 0x1d40000;
                r[3].ud[0] = sx(edEventInfo(call.ram).npcDraw);
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = sx(world().dunMainChara);
                    r[4].ud[0] = sx(call.sp() + 0x50);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                    if (call.callGuest(8, 0x121830, 0x1db74d8))
                        return;
                L1db74d8:
                    r[4].ud[0] = sx(world().dunMainChara);
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x128e30, 0x1db74e8))
                        return;
                L1db74e8:
                    r[2].ud[0] = 0x1ea0000;
                    r[4].ud[0] = 0x1ea1d20;
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    if (call.callGuest(8, 0x1390e0, 0x1db74fc))
                        return;
                L1db74fc:
                    r[2].ud[0] = 0x1ea0000;
                    r[4].ud[0] = 0x1ea1d20;
                    f[12] = word(call, call.sp() + 0x60);
                    f[13] = word(call, call.sp() + 0x64);
                    f[14] = word(call, call.sp() + 0x68);
                    if (call.callGuest(8, 0x139150, 0x1db7518))
                        return;
                L1db7518:
                    r[4] = {};
                    r[2].ud[0] = sx(world().dunBattleTold);
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = 4;
                        world().dunBattleTold = 0;
                    }
                    r[2].ud[0] = sx(w.dunPaused);
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = 0x1d40000;
                        r[2].ud[0] = sx(edEventInfo(call.ram).npcStop);
                        if (r[2].ud[0] == 0)
                        {
                            r[1].ud[0] = 0x1dc0000;
                            r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                            if (r[2].ud[0] == 0)
                                goto L1db75b0;
                        }
                    }
                    r[1].ud[0] = 0x1dc0000;
                    r[4].ud[0] = sx(btActStatus(call.ram).motion);
                    r[1].ud[0] = 0x1ea0000;
                    charaMain(call.ram).motionNo = r[4].uw[0];
                    r[3].ud[0] = 1;
                    r[1].ud[0] = 0x1ea0000;
                    charaMain(call.ram).motionFlags = r[3].uw[0];
                    r[2].ud[0] = 0xffffffffbf800000ull;
                    r[1].ud[0] = 0x1ea0000;
                    charaMain(call.ram).motionOverride = r[2].uw[0];
                    if (r[16].ud[0] == r[3].ud[0])
                    {
                        r[5].ud[0] = sx(world().dunPlayerChara);
                        DC_FIELD(CCharacter, motionNo, call.ram, r[5].uw[0]) = r[4].uw[0];
                        DC_FIELD(CCharacter, motionFlags, call.ram, r[5].uw[0]) = r[3].uw[0];
                        DC_FIELD(CCharacter, motionOverride, call.ram, r[5].uw[0]) = r[2].uw[0];
                    }
                    r[2].ud[0] = sx(0xffffffff);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).lastMotion = r[2].uw[0];
                    goto L1db7610;
                L1db75b0:
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = sx(btActStatus(call.ram).lastMotion);
                    r[1].ud[0] = 0x1dc0000;
                    r[5].ud[0] = sx(btActStatus(call.ram).motion);
                    if (r[2].ud[0] != r[5].ud[0])
                    {
                        r[1].ud[0] = 0x1ea0000;
                        charaMain(call.ram).motionNo = r[5].uw[0];
                        r[1].ud[0] = 0x1ea0000;
                        charaMain(call.ram).motionFlags = r[4].uw[0];
                        r[3].ud[0] = 0xffffffffbf800000ull;
                        r[1].ud[0] = 0x1ea0000;
                        charaMain(call.ram).motionOverride = r[3].uw[0];
                        r[2].ud[0] = 1;
                        if (r[16].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = sx(world().dunPlayerChara);
                            DC_FIELD(CCharacter, motionNo, call.ram, r[2].uw[0]) = r[5].uw[0];
                            DC_FIELD(CCharacter, motionFlags, call.ram, r[2].uw[0]) = r[4].uw[0];
                            DC_FIELD(CCharacter, motionOverride, call.ram, r[2].uw[0]) = r[3].uw[0];
                        }
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).motion);
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).lastMotion = r[2].uw[0];
                    }
                L1db7610:
                    r[2].ud[0] = sx(world().dunStatus);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                    r[2].ud[0] = 5;
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1ea0000;
                        r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
                        r[2].ud[0] = 0x1dc0000;
                        r[5].ud[0] = 0x1dc30a0;
                        if (call.callGuest(8, 0x128700, 0x1db763c))
                            return;
                    L1db763c:
                        r[17] = r[2];
                        r[1].ud[0] = 0x1ea0000;
                        r[4].ud[0] = sx(charaMain(call.ram).partFrame);
                        r[2].ud[0] = 0x1dc0000;
                        r[5].ud[0] = 0x1dc30a8;
                        if (call.callGuest(8, 0x128700, 0x1db7658))
                            return;
                    L1db7658:
                        r[18] = r[2];
                        if (r[17].ud[0] != 0)
                        {
                            r[2].ud[0] = sb(w.motionSpinSet);
                            if (r[2].ud[0] == 0)
                            {
                                w.motionSpin = 0;
                                r[2].ud[0] = 1;
                                w.motionSpinSet = static_cast<uint8_t>(r[2].uw[0]);
                            }
                            f[1] = w.motionSpin;
                            f[0] = gpWord(call, -0x7a60);
                            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
                            w.motionSpin = f[1];
                            f[0] = gpWord(call, -0x7bbc);
                            {
                                const bool c = bozo::ps2f::lt(f[1], f[0]);
                                call.leaveCondition(c);
                                if (c)
                                    goto L1db76b0;
                            }
                            f[1] = w.motionSpin;
                            f[0] = gpWord(call, -0x7a5c);
                            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                            w.motionSpin = f[0];
                        L1db76b0:
                            r[4] = r[17];
                            r[5].ud[0] = 2;
                            if (call.callGuest(8, 0x128e80, 0x1db76c0))
                                return;
                        L1db76c0:
                            f[12] = w.motionSpin;
                            if (call.callGuest(8, 0x123be0, 0x1db76cc))
                                return;
                        L1db76cc:
                            f[12] = 0;
                            f[14] = f[12];
                            r[4] = r[17];
                            f[13] = f[0];
                            if (call.callGuest(8, 0x128dc0, 0x1db76e8))
                                return;
                        L1db76e8:
                            if (r[18].ud[0] != 0)
                            {
                                r[4] = r[18];
                                r[5].ud[0] = 2;
                                if (call.callGuest(8, 0x128e80, 0x1db7700))
                                    return;
                            L1db7700:
                                f[12] = w.motionSpin;
                                if (call.callGuest(8, 0x123be0, 0x1db770c))
                                    return;
                            L1db770c:
                                f[12] = 0;
                                f[14] = f[12];
                                r[4] = r[18];
                                f[13] = f[0];
                                if (call.callGuest(8, 0x128dc0, 0x1db7728))
                                    return;
                            }
                        }
                    }
                L1db7728:
                    r[2].ud[0] = sx(world().dunTarget);
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(world().dunStatus);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = sx(world().dunWeaponFlag);
                            if (r[2].ud[0] == 0)
                            {
                                r[4].ud[0] = sx(world().dunMainChara);
                                r[2].ud[0] = 0x1dc0000;
                                r[5].ud[0] = 0x1dc30b0;
                                if (call.callGuest(8, 0x128700, 0x1db7768))
                                    return;
                            L1db7768:
                                r[1].ud[0] = 0x1ea0000;
                                charaMain(call.ram).heldFrame = r[2].uw[0];
                                r[2].ud[0] = 0x1ea0000;
                                r[4].ud[0] = 0x1ea2040;
                                r[2].ud[0] = 0x1dc0000;
                                r[5].ud[0] = 0x1dc4500;
                                if (call.callGuest(8, 0x121830, 0x1db7788))
                                    return;
                            L1db7788:
                                r[2].ud[0] = 1;
                                r[1].ud[0] = 0x1ea0000;
                                charaMain(call.ram).frameHeld = r[2].uw[0];
                                r[2].ud[0] = 2;
                                r[1].ud[0] = 0x1ea0000;
                                charaMain(call.ram).heldMode = r[2].uw[0];
                                goto L1db77b0;
                            }
                        }
                    }
                    r[1].ud[0] = 0x1ea0000;
                    charaMain(call.ram).frameHeld = 0;
                L1db77b0:
                    r[2].ud[0] = 0x1ea0000;
                    r[4].ud[0] = 0x1ea1d20;
                    if (call.callGuest(8, 0x138530, 0x1db77c0))
                        return;
                L1db77c0:
                    r[3].ud[0] = 1;
                    if (r[16].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = sx(world().dunPlayerChara);
                        r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                        if (call.callGuest(8, r[25].uw[0], 0x1db77e0))
                            return;
                    }
                L1db77e0:
                    r[1].ud[0] = 0x1dc0000;
                    r[3].ud[0] = sx(btActStatus(call.ram).shadowOn);
                    if (r[3].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1ea0000;
                        r[4].ud[0] = 0x1ea1d20;
                        if (call.callGuest(8, 0x138c90, 0x1db7800))
                            return;
                    }
                }
            }
        L1db7800:
            r[3].ud[0] = sx(world().dunWeaponFlag);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(world().dunStatus);
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                r[3].ud[0] = 1;
                if (r[6].ud[0] == r[3].ud[0])
                    goto L1db7834;
            }
            r[3].ud[0] = sx(world().dunStatus);
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
            r[3].ud[0] = 3;
            if (r[6].ud[0] == r[3].ud[0])
            {
            L1db7834:
                r[2].ud[0] = sx(world().dunMainChara);
                r[4].ud[0] = sx(call.sp() + 0x70);
                r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                if (call.callGuest(8, 0x121830, 0x1db7848))
                    return;
            L1db7848:
                r[5].ud[0] = sx(world().dunStatus);
                r[2].ud[0] = 0x1dc0000;
                r[2].ud[0] = 0x1dc1b40;
                r[4].ud[0] = sx(call.sp() + 0x80);
                lq(call.ram, r[2].uw[0], &r[3]);
                r[2].ud[0] = dunCharaHitHeights(call.ram).heights45;
                sq(call.ram, r[4].uw[0], &r[3]);
                dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[5].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                f[2] = word(call, r[2].uw[0] + 0x80);
                f[1] = word(call, call.sp() + 0x74);
                r[2].ud[0] = 0x40400000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fsub(call.ctx, f[2], f[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0x74) = f[0];
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = 0x1ea2ed0;
                r[5].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x1390e0, 0x1db78a8))
                    return;
            L1db78a8:
                r[4] = {};
                r[2].ud[0] = sx(world().dunBattleTold);
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 4;
                    world().dunBattleTold = 0;
                }
                r[2].ud[0] = sx(w.dunPaused);
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = sx(btActStatus(call.ram).frozen);
                    if (r[2].ud[0] == 0)
                        goto L1db7930;
                }
                r[1].ud[0] = 0x1dc0000;
                r[4].ud[0] = sx(btActStatus(call.ram).motion);
                r[1].ud[0] = 0x1ea0000;
                charaHand(call.ram).motionNo = r[4].uw[0];
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1ea0000;
                charaHand(call.ram).motionFlags = r[3].uw[0];
                r[2].ud[0] = 0xffffffffbf800000ull;
                r[1].ud[0] = 0x1ea0000;
                charaHand(call.ram).motionOverride = r[2].uw[0];
                if (r[16].ud[0] == r[3].ud[0])
                {
                    r[5].ud[0] = sx(world().dunPlayerChara);
                    DC_FIELD(CCharacter, motionNo, call.ram, r[5].uw[0]) = r[4].uw[0];
                    DC_FIELD(CCharacter, motionFlags, call.ram, r[5].uw[0]) = r[3].uw[0];
                    DC_FIELD(CCharacter, motionOverride, call.ram, r[5].uw[0]) = r[2].uw[0];
                }
                r[2].ud[0] = sx(0xffffffff);
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).lastMotion2 = r[2].uw[0];
                goto L1db7990;
            L1db7930:
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = sx(btActStatus(call.ram).lastMotion2);
                r[1].ud[0] = 0x1dc0000;
                r[5].ud[0] = sx(btActStatus(call.ram).motion);
                if (r[2].ud[0] != r[5].ud[0])
                {
                    r[1].ud[0] = 0x1ea0000;
                    charaHand(call.ram).motionNo = r[5].uw[0];
                    r[1].ud[0] = 0x1ea0000;
                    charaHand(call.ram).motionFlags = r[4].uw[0];
                    r[3].ud[0] = 0xffffffffbf800000ull;
                    r[1].ud[0] = 0x1ea0000;
                    charaHand(call.ram).motionOverride = r[3].uw[0];
                    r[2].ud[0] = 1;
                    if (r[16].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = sx(world().dunPlayerChara);
                        DC_FIELD(CCharacter, motionNo, call.ram, r[2].uw[0]) = r[5].uw[0];
                        DC_FIELD(CCharacter, motionFlags, call.ram, r[2].uw[0]) = r[4].uw[0];
                        DC_FIELD(CCharacter, motionOverride, call.ram, r[2].uw[0]) = r[3].uw[0];
                    }
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = sx(btActStatus(call.ram).motion);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).lastMotion2 = r[2].uw[0];
                }
            L1db7990:
                r[2].ud[0] = 1;
                if (r[16].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = sx(world().dunPlayerChara);
                    r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                    if (call.callGuest(8, r[25].uw[0], 0x1db79b0))
                        return;
                }
            L1db79b0:
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = 0x1ea2ed0;
                if (call.callGuest(8, 0x138530, 0x1db79c0))
                    return;
            }
        L1db79c0:
            r[3].ud[0] = sx(world().dunEventMode);
            if (r[3].ud[0] != 0)
            {
                r[16] = {};
                goto L1db7a30;
            L1db79d8:
                r[6].ud[0] = sx(r[16].uw[0] << 2);
                r[3].ud[0] = 0x1d40000;
                r[3].ud[0] = 0x1d3d344;
                r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                r[3].ud[0] = sx(word(call, r[3].uw[0]));
                if (r[3].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[16].uw[0] << 5);
                    r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[3].ud[0] = sx(r[2].uw[0] << 5);
                    r[2].ud[0] = 0x1eb0000;
                    r[2].ud[0] = 0x1ea8460;
                    r[17].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[4] = r[17];
                    if (call.callGuest(8, 0x1560f0, 0x1db7a20))
                        return;
                L1db7a20:
                    r[4] = r[17];
                    if (call.callGuest(8, 0x155fb0, 0x1db7a2c))
                        return;
                }
            L1db7a2c:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1db7a30:
                r[3].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1db79d8))
                        return;
                    goto L1db79d8;
                }
            }
            r[6].ud[0] = sx(w.dunPaused);
            r[3].ud[0] = 1;
            if (r[6].ud[0] != r[3].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).bombWait));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).bombWait = static_cast<uint16_t>(r[2].uw[0]);
                }
                r[2].ud[0] = sx(world().dunEventMode);
                if (r[2].ud[0] == 0)
                {
                    r[9].ud[0] = sx(world().dunStatus);
                    r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[9].uw[0])));
                    r[10].ud[0] = sx(r[9].uw[0] + 0x4340);
                    r[2].ud[0] = sx(r[10].uw[0] + r[7].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
                    r[2].ud[0] = sx(r[3].uw[0] << 5);
                    r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                    r[6].ud[0] = sx(r[2].uw[0] << 3);
                    r[3].ud[0] = 0xaa8;
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[3].uw[0]);
                    r[2].ud[0] = sx(r[9].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                    r[8].ud[0] = sx(r[2].uw[0] + 0x450c);
                    f[1] = word(call, r[2].uw[0] + 0x451c);
                    r[2].ud[0] = 0x41200000;
                    f[0] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1db7b84;
                    }
                    r[7].ud[0] = r[7].ud[0] << 56;
                    r[7].ud[0] = static_cast<uint64_t>(sd(r[7].ud[0]) >> 56);
                    r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[3].uw[0]);
                    r[6].ud[0] = sx(r[2].uw[0] + r[9].uw[0]);
                    r[2].ud[0] = sx(r[10].uw[0] + r[7].uw[0]);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
                    r[2].ud[0] = sx(r[3].uw[0] << 5);
                    r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 3);
                    r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x450c)));
                    r[3].ud[0] = sx(r[7].uw[0] << 2);
                    r[2].ud[0] = 0x1dc0000;
                    r[2].ud[0] = 0x1dc1b00;
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(word(call, r[2].uw[0]));
                    if (r[6].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = sb(w.motionSoundWaitSet);
                        if (r[2].ud[0] == 0)
                        {
                            w.motionSoundWait = 0;
                            r[2].ud[0] = 1;
                            w.motionSoundWaitSet = static_cast<uint8_t>(r[2].uw[0]);
                        }
                        f[12] = word(call, r[8].uw[0] + 0x10);
                        if (call.callGuest(8, 0x1110b0, 0x1db7b34))
                            return;
                    L1db7b34:
                        r[3].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[3].ud[0] = sx(r[2].uw[0] << 1);
                        r[1].ud[0] = sd(r[3].ud[0]) < 11 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[3].ud[0] = 0xa;
                        }
                        r[2].ud[0] = sx(w.motionSoundWait);
                        if (sd(r[2].ud[0]) <= 0)
                        {
                            w.motionSoundWait = r[3].uw[0];
                            r[4].ud[0] = 0x16;
                            r[5].ud[0] = sx(0xffffffff);
                            r[6] = {};
                            if (call.callGuest(8, 0x15a6b0, 0x1db7b74))
                                return;
                        L1db7b74:
                            goto L1db7b84;
                        }
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        w.motionSoundWait = r[2].uw[0];
                    }
                }
            L1db7b84:
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = sx(btActStatus(call.ram).charaOn);
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1d40000;
                    r[2].ud[0] = sx(edEventInfo(call.ram).npcDraw);
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1ea0000;
                        r[4].ud[0] = 0x1ea1d20;
                        r[5] = {};
                        if (call.callGuest(8, 0x138e50, 0x1db7bb8))
                            return;
                    }
                }
            L1db7bb8:
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = sx(btActStatus(call.ram).word6C);
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = sx(world().dunCamera);
                    r[5].ud[0] = 1;
                    r[25].ud[0] = sx(DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]));
                    r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                    if (call.callGuest(8, r[25].uw[0], 0x1db7be0))
                        return;
                }
            L1db7be0:
                r[2].ud[0] = sx(w.btWaterSplashed);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1eb0000;
                    r[4].ud[0] = 0x1eb0020;
                    if (call.callGuest(8, 0x138530, 0x1db7bfc))
                        return;
                L1db7bfc:
                    r[1].ud[0] = 0x1eb0000;
                    r[2].ud[0] = sx(waterSplash(call.ram).keyData);
                    f[0] = word(call, r[2].uw[0] + 0x4);
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    r[1].ud[0] = 0x1eb0000;
                    f[2] = waterSplash(call.ram).motionFrame;
                    r[2].ud[0] = 0x3f000000;
                    f[0] = r[2].uw[0];
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    {
                        const bool c = bozo::ps2f::lt(f[2], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1db7c48;
                    }
                    {
                        const bool c = bozo::ps2f::lt(f[2], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1db7c48;
                    }
                    w.btWaterSplashed = 0;
                }
            L1db7c48:
                if (call.callGuest(8, 0x1afd60, 0x1db7c50))
                    return;
            L1db7c50:
                r[4].ud[0] = sx(world().nowDngMap);
                if (call.callGuest(8, 0x1c7e60, 0x1db7c5c))
                    return;
            L1db7c5c:
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = 0x1eb11d0;
                if (call.callGuest(8, 0x138530, 0x1db7c6c))
                    return;
            L1db7c6c:
                r[2].ud[0] = sx(w.btEscapeShown);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1eb0000;
                    r[4].ud[0] = 0x1eb2900;
                    if (call.callGuest(8, 0x138530, 0x1db7c88))
                        return;
                }
            L1db7c88:
                r[2].ud[0] = 0x1db0000;
                r[4].ud[0] = 0x1dabc10;
                r[5].ud[0] = 0x3c;
                if (call.callGuest(8, 0x2356d0, 0x1db7c9c))
                    return;
            L1db7c9c:
                r[4].ud[0] = sx(world().nowDngMap);
                if (call.callGuest(8, 0x1c21f0, 0x1db7ca8))
                    return;
            L1db7ca8:
                r[4].ud[0] = sx(world().nowDranMapField);
                if (call.callGuest(8, 0x1cd7d0, 0x1db7cb4))
                    return;
            L1db7cb4:
                r[2].ud[0] = 0x1ec0000;
                r[4].ud[0] = 0x1eb93a0;
                if (call.callGuest(8, 0x14dd90, 0x1db7cc4))
                    return;
            L1db7cc4:
                r[1].ud[0] = 0x1ea0000;
                r[2].ud[0] = sx(dngMessMan(call.ram).framesLeft);
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).framesLeft = r[2].uw[0];
                    r[1].ud[0] = 0x1ea0000;
                    r[2].ud[0] = sx(dngMessMan(call.ram).framesLeft);
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = 0x1ea0000;
                        dngMessMan(call.ram).altWindow = 0;
                        r[2].ud[0] = sx(0xffffffff);
                        r[1].ud[0] = 0x1ea0000;
                        dngMessMan(call.ram).messageId = r[2].uw[0];
                    }
                }
                r[1].ud[0] = 0x1ea0000;
                r[2].ud[0] = sx(dngMessMan(call.ram).holdFrames);
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).holdFrames = r[2].uw[0];
                }
                else
                {
                    r[1].ud[0] = 0x1ea0000;
                    dngMessMan(call.ram).holdFrames = 0;
                }
                r[17].ud[0] = sx(world().dunCollision);
                r[16] = {};
                goto L1db7dfc;
            L1db7d40:
                r[3].ud[0] = sx(r[16].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                r[6].ud[0] = sx(r[2].uw[0] + 0x3c00);
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x3c00));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
                    r[5].ud[0] = sx(r[2].uw[0] << 5);
                    r[3].ud[0] = sx(r[5].uw[0] + r[17].uw[0]);
                    r[4].ud[0] = sx(r[3].uw[0] + 0x70);
                    r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x70));
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(word(call, r[4].uw[0]));
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        word(call, r[4].uw[0]) = r[2].uw[0];
                    }
                    else
                    {
                        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x74));
                        word(call, r[4].uw[0]) = r[2].uw[0];
                    }
                    r[3].ud[0] = sx(r[5].uw[0] + r[17].uw[0]);
                    r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x44));
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    word(call, r[3].uw[0] + 0x44) = r[2].uw[0];
                    r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x44));
                    if (sd(r[2].ud[0]) <= 0)
                    {
                        word(call, r[6].uw[0]) = 0;
                        word(call, r[3].uw[0] + 0x38) = 0;
                        goto L1db7df8;
                    }
                    f[1] = word(call, r[3].uw[0] + 0x40);
                    f[0] = word(call, r[3].uw[0] + 0x3c);
                    f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                    word(call, r[3].uw[0] + 0x3c) = f[0];
                    f[12] = word(call, r[3].uw[0] + 0x38);
                    f[0] = 0;
                    {
                        const bool c = bozo::ps2f::eq(f[0], f[12]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1db7df8;
                    }
                    r[4].ud[0] = sx(r[3].uw[0] + 0x10);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x122118, 0x1db7df8))
                        return;
                }
            L1db7df8:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1db7dfc:
                r[2].ud[0] = sd(r[16].ud[0]) < 96 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1db7d40))
                        return;
                    goto L1db7d40;
                }
                r[4].ud[0] = 4;
                if (call.callGuest(8, 0x1b1930, 0x1db7e14))
                    return;
            L1db7e14:
                if (r[2].ud[0] == 0)
                {
                    r[4].ud[0] = 8;
                    if (call.callGuest(8, 0x1b1930, 0x1db7e28))
                        return;
                L1db7e28:
                    if (r[2].ud[0] == 0)
                        goto L1db7ea4;
                }
                r[2].ud[0] = sx(world().dunStatus);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                r[6].ud[0] = sx(r[2].uw[0] + 0x42e0);
                r[2].ud[0] = sx(r[3].uw[0] << 1);
                r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = r[3].ud[0] << 56;
                    r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 56);
                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                    r[3].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    half(call, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    r[6].ud[0] = sx(world().dunStatus);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[6].uw[0])));
                    r[2].ud[0] = sx(r[3].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x42e0)));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = r[3].ud[0] << 56;
                        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 56);
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
                        word(call, r[2].uw[0] + 0x42c8) = 0;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).frozen = 0;
                    }
                }
            L1db7ea4:
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).attackCooldown));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackCooldown = static_cast<uint16_t>(r[2].uw[0]);
                }
                r[1].ud[0] = 0x1dc0000;
                f[12] = btActStatus(call.ram).gauge;
                if (call.callGuest(8, 0x1110b0, 0x1db7ed0))
                    return;
            L1db7ed0:
                r[1].ud[0] = sd(r[2].ud[0]) < 100 ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto L1db8114;
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = sx(btActStatus(call.ram).comboTimer);
                r[1].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).comboTimer = r[2].uw[0];
                }
                r[2].ud[0] = sx(world().nowWeaponHave);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half08, call.ram, r[2].uw[0])));
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x41f00000;
                f[0] = r[2].uw[0];
                f[20] = bozo::fdiv(call.ctx, f[1], f[0]);
                r[4].ud[0] = 0x40;
                if (call.callGuest(8, 0x1b1930, 0x1db7f2c))
                    return;
            L1db7f2c:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x40000000;
                    f[0] = r[2].uw[0];
                    f[20] = bozo::fdiv(call.ctx, f[20], f[0]);
                }
                r[4].ud[0] = 8;
                if (call.callGuest(8, 0x1b1930, 0x1db7f50))
                    return;
            L1db7f50:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x40000000;
                    f[0] = r[2].uw[0];
                    f[20] = bozo::fmul(call.ctx, f[20], f[0]);
                }
                r[2].ud[0] = 0x3f800000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1db7f88;
                }
                f[20] = f[0];
            L1db7f88:
                r[2].ud[0] = sx(world().dunStatus);
                r[6].ud[0] = sx(r[2].uw[0] + 0x4);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).gaugeGainBlock));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x3e800000;
                        f[0] = r[2].uw[0];
                        f[20] = bozo::fmul(call.ctx, f[20], f[0]);
                    }
                    else
                    {
                        f[20] = 0;
                    }
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).gaugeGainBlock = static_cast<uint16_t>(0);
                }
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0])));
                r[2].ud[0] = 4;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).gaugeGainBlock));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x3e800000;
                        f[0] = r[2].uw[0];
                        f[20] = bozo::fmul(call.ctx, f[20], f[0]);
                    }
                    else
                    {
                        f[20] = 0;
                    }
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).gaugeGainBlock = static_cast<uint16_t>(0);
                }
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0])));
                r[2].ud[0] = 5;
                if (r[6].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1dc0000;
                    r[3].ud[0] = sx(btActStatus(call.ram).weaponEffectKind);
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1dc0000;
                        r[2].ud[0] = sx(btActStatus(call.ram).ozumondPending);
                        if (r[2].ud[0] == 0)
                        {
                            f[20] = 0;
                            goto L1db807c;
                        }
                        r[2].ud[0] = 0x3f000000;
                        f[0] = r[2].uw[0];
                        f[20] = bozo::fmul(call.ctx, f[20], f[0]);
                        goto L1db807c;
                    }
                    r[2].ud[0] = 0x3fc00000;
                    f[0] = r[2].uw[0];
                    f[20] = bozo::fmul(call.ctx, f[20], f[0]);
                }
            L1db807c:
                r[3].ud[0] = r[6].ud[0] << 56;
                r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 0x3fc00000;
                    f[0] = r[2].uw[0];
                    f[20] = bozo::fmul(call.ctx, f[20], f[0]);
                }
                r[3].ud[0] = r[6].ud[0] << 56;
                r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 56);
                r[2].ud[0] = 3;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 0x3fc00000;
                    f[0] = r[2].uw[0];
                    f[20] = bozo::fmul(call.ctx, f[20], f[0]);
                }
                r[1].ud[0] = 0x1dc0000;
                f[0] = btActStatus(call.ram).gauge;
                f[12] = bozo::fadd(call.ctx, f[0], f[20]);
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = f[12];
                if (call.callGuest(8, 0x1110b0, 0x1db80e0))
                    return;
            L1db80e0:
                r[2].ud[0] = sd(r[2].ud[0]) < 100 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x42c80000;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).gauge = r[2].uw[0];
                    r[2].ud[0] = 0xa;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).gaugeFullBlink = r[2].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).ozumondPending = 0;
                    goto L1db8130;
                L1db8114:
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = sx(btActStatus(call.ram).gaugeFullBlink);
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).gaugeFullBlink = r[2].uw[0];
                    }
                }
            L1db8130:
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).hurtFrames));
                if (sd(r[2].ud[0]) > 0)
                {
                    if (call.callGuest(8, 0x1046f8, 0x1db8148))
                        return;
                L1db8148:
                    f[0] = r[2].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    r[2].ud[0] = 0x41800000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1db817c))
                        return;
                L1db817c:
                    r[2].ud[0] = sx(r[2].uw[0] - 0x8);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).hurtShake = static_cast<uint16_t>(r[2].uw[0]);
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).hurtFrames));
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).hurtFrames = static_cast<uint16_t>(r[2].uw[0]);
                }
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = sx(btActStatus(call.ram).sinceAttack);
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).sinceAttack = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = sx(btActStatus(call.ram).sinceAttack);
                r[2].ud[0] = sd(r[2].ud[0]) < 3600 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0xe10;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).sinceAttack = r[2].uw[0];
                }
                r[2].ud[0] = sx(world().dunStatus);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x74f4));
                if (r[2].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x1b1a50, 0x1db81f0))
                        return;
                }
            L1db81f0:
                r[4].ud[0] = sx(world().dunStatus);
                r[3].ud[0] = sx(r[4].uw[0] + 0x4);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                f[20] = word(call, r[2].uw[0] + 0x42ec);
                f[21] = word(call, r[2].uw[0] + 0x4304);
                r[2].ud[0] = sb(w.motionRegenFramesSet);
                if (r[2].ud[0] == 0)
                {
                    w.motionRegenFrames = 0;
                    r[2].ud[0] = 1;
                    w.motionRegenFramesSet = static_cast<uint8_t>(r[2].uw[0]);
                }
                r[2].ud[0] = sx(w.motionRegenFrames);
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                w.motionRegenFrames = r[2].uw[0];
                r[2].ud[0] = sx(w.motionRegenFrames);
                r[2].ud[0] = sd(r[2].ud[0]) < 240 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = sx(world().nowWeaponHave);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[2].uw[0])));
                    r[2].ud[0] = r[2].ud[0] & 0x800;
                    if (r[2].ud[0] != 0)
                    {
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
                        r[2].ud[0] = sx(r[3].uw[0] << 1);
                        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x12)));
                        if (sd(r[2].ud[0]) > 0)
                        {
                            r[2].ud[0] = 0x437f0000;
                            f[12] = r[2].uw[0];
                            r[5].ud[0] = r[3].ud[0] << 56;
                            r[5].ud[0] = static_cast<uint64_t>(sd(r[5].ud[0]) >> 56);
                            r[6].ud[0] = 1;
                            if (call.callGuest(8, 0x1be710, 0x1db8288))
                                return;
                        }
                    }
                L1db8288:
                    w.motionRegenFrames = 0;
                }
                r[4].ud[0] = sx(world().dunStatus);
                r[5] = {};
                if (call.callGuest(8, 0x1bea50, 0x1db829c))
                    return;
            L1db829c:
                r[3].ud[0] = sx(world().dunStatus);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                f[14] = word(call, r[2].uw[0] + 0x4304);
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = 0x1ea7690;
                f[12] = f[20];
                f[13] = f[21];
                if (call.callGuest(8, 0x1b5c30, 0x1db82c8))
                    return;
            L1db82c8:
                if (call.callGuest(8, 0x1b0320, 0x1db82d0))
                    return;
            L1db82d0:
                r[16] = {};
                goto L1db8300;
            L1db82dc:
                r[2].ud[0] = sx(r[16].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = 0x1d80000;
                r[2].ud[0] = 0x1d81f20;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x1661e0, 0x1db82fc))
                    return;
            L1db82fc:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1db8300:
                r[2].ud[0] = sx(w.teigiFrameAnimCount);
                r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1db82dc))
                        return;
                    goto L1db82dc;
                }
                r[16].ud[0] = sx(world().nowDngMap);
                r[4].ud[0] = sx(r[16].uw[0] + 0x50);
                if (call.callGuest(8, 0x1616f0, 0x1db8320))
                    return;
            L1db8320:
                r[4].ud[0] = sx(r[16].uw[0] + 0x50);
                if (call.callGuest(8, 0x162280, 0x1db832c))
                    return;
            L1db832c:
                r[2].ud[0] = 0x1e60000;
                r[4].ud[0] = 0x1e58f40;
                if (call.callGuest(8, 0x1d6760, 0x1db833c))
                    return;
            L1db833c:
                r[16] = {};
                goto L1db836c;
            L1db8348:
                r[2].ud[0] = sx(r[16].uw[0] << 5);
                r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 6);
                r[2].ud[0] = 0x1e60000;
                r[2].ud[0] = 0x1e59480;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x1b7940, 0x1db8368))
                    return;
            L1db8368:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1db836c:
                r[2].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1db8348))
                        return;
                    goto L1db8348;
                }
                r[16] = {};
                goto L1db83a8;
            L1db8384:
                r[2].ud[0] = sx(r[16].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 5);
                r[2].ud[0] = 0x1ec0000;
                r[2].ud[0] = 0x1ec7940;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x1b6850, 0x1db83a4))
                    return;
            L1db83a4:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1db83a8:
                r[2].ud[0] = sd(r[16].ud[0]) < 32 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1db8384))
                        return;
                    goto L1db8384;
                }
                r[2].ud[0] = 0x1ec0000;
                r[4].ud[0] = 0x1ec5060;
                if (call.callGuest(8, 0x1d4e20, 0x1db83c4))
                    return;
            L1db83c4:
                r[2].ud[0] = 0x1ec0000;
                r[4].ud[0] = 0x1ebdae0;
                if (call.callGuest(8, 0x1b3490, 0x1db83d4))
                    return;
            L1db83d4:
                r[16] = {};
                goto L1db8438;
            L1db83e0:
                r[2].ud[0] = sx(r[16].uw[0] << 4);
                r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 5);
                r[2].ud[0] = 0x1ec0000;
                r[2].ud[0] = 0x1ebe140;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x1b3490, 0x1db8408))
                    return;
            L1db8408:
                r[17].ud[0] = sx(r[16].uw[0] << 5);
                r[2].ud[0] = 0x1ec0000;
                r[2].ud[0] = 0x1ec4740;
                r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                if (call.callGuest(8, 0x1b3710, 0x1db8420))
                    return;
            L1db8420:
                r[2].ud[0] = 0x1ec0000;
                r[2].ud[0] = 0x1ec4940;
                r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
                if (call.callGuest(8, 0x1b3710, 0x1db8434))
                    return;
            L1db8434:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1db8438:
                r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
                if (r[3].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1db83e0))
                        return;
                    goto L1db83e0;
                }
                r[3].ud[0] = sx(w.dunSeStopped);
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1eb0000;
                    r[4].ud[0] = 0x1eb3ad0;
                    if (call.callGuest(8, 0x138530, 0x1db8460))
                        return;
                L1db8460:
                    r[1].ud[0] = 0x1eb0000;
                    r[3].ud[0] = sx(newChangeFx(call.ram).keyData);
                    f[0] = word(call, r[3].uw[0] + 0x4);
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    r[1].ud[0] = 0x1eb0000;
                    f[2] = newChangeFx(call.ram).motionFrame;
                    f[0] = gpWord(call, -0x7d70);
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    {
                        const bool c = bozo::ps2f::lt(f[2], f[0]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1db84a4;
                    }
                    {
                        const bool c = bozo::ps2f::lt(f[2], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1db84a4;
                    }
                    w.dunSeStopped = 0;
                }
            L1db84a4:
                r[3].ud[0] = sx(w.btAtraShortStarted);
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx(w.dunLampState);
                    if (r[3].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x1eb0000;
                        r[4].ud[0] = 0x1eb4ca0;
                        if (call.callGuest(8, 0x138530, 0x1db84cc))
                            return;
                    }
                }
            L1db84cc:
                r[4].ud[0] = sx(w.btSmallBoxShown);
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = 0x1eb0000;
                    r[4].ud[0] = 0x1eb5e50;
                    if (call.callGuest(8, 0x1b6cd0, 0x1db84ec))
                        return;
                L1db84ec:
                    r[2].ud[0] = 0x1eb0000;
                    r[4].ud[0] = 0x1eb5ef0;
                    if (call.callGuest(8, 0x1b6cd0, 0x1db84fc))
                        return;
                }
            L1db84fc:
                r[4].ud[0] = sx(w.btBigBoxShown);
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = 0x1eb0000;
                    r[4].ud[0] = 0x1eb5f90;
                    if (call.callGuest(8, 0x1b6cd0, 0x1db851c))
                        return;
                L1db851c:
                    r[2].ud[0] = 0x1eb0000;
                    r[4].ud[0] = 0x1eb6030;
                    if (call.callGuest(8, 0x1b6cd0, 0x1db852c))
                        return;
                }
            L1db852c:
                r[3].ud[0] = sx(world().dunHudFlag4);
                if (r[3].ud[0] != 0)
                    goto L1db8544;
                r[3].ud[0] = sx(world().dunEventMode);
                if (r[3].ud[0] != 0)
                {
                L1db8544:
                    goto L1db8764;
                }
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = sx(btActStatus(call.ram).shakeFrames);
                if (sd(r[2].ud[0]) > 0)
                {
                    r[1].ud[0] = 0x1dc0000;
                    f[20] = btActStatus(call.ram).shakeAmount;
                    if (call.callGuest(8, 0x1046f8, 0x1db856c))
                        return;
                L1db856c:
                    f[0] = r[2].uw[0];
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[1] = bozo::fmul(call.ctx, f[20], f[0]);
                    r[2].ud[0] = 0x40000000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
                    f[0] = bozo::fsub(call.ctx, f[0], f[20]);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).shakeOffset = f[0];
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = btActStatus(call.ram).shakeAmount;
                    r[1].ud[0] = 0x1dc0000;
                    f[0] = btActStatus(call.ram).shakeDecay;
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).shakeAmount = f[0];
                    r[1].ud[0] = 0x1dc0000;
                    r[2].ud[0] = sx(btActStatus(call.ram).shakeFrames);
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).shakeFrames = r[2].uw[0];
                }
                else
                {
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).shakeOffset = 0;
                }
                r[1].ud[0] = 0x1dc0000;
                r[2].ud[0] = sx(btActStatus(call.ram).camFastFrames);
                if (sd(r[2].ud[0]) > 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).camFastFrames = r[2].uw[0];
                }
                r[4].ud[0] = sx(world().dunRandomItem);
                if (call.callGuest(8, 0x1d6fa0, 0x1db8610))
                    return;
            L1db8610:
                r[5].ud[0] = sx(world().dunStatus);
                r[3].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[5].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = 0xffff;
                r[2].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    DC_FIELD(CDngStatusData, money, call.ram, r[5].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                }
                else
                {
                    half(call, r[5].uw[0] + 0x4346) = static_cast<uint16_t>(r[4].uw[0]);
                }
                r[4].ud[0] = sx(world().dunRandomItem);
                if (call.callGuest(8, 0x1d7380, 0x1db8648))
                    return;
            L1db8648:
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = 0x1ea8300;
                if (call.callGuest(8, 0x1d7600, 0x1db8658))
                    return;
            L1db8658:
                r[16] = {};
                goto L1db8688;
            L1db8664:
                r[2].ud[0] = sx(r[16].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 6);
                r[2].ud[0] = 0x1f00000;
                r[2].ud[0] = 0x1effed0;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x1d5eb0, 0x1db8684))
                    return;
            L1db8684:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1db8688:
                r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1db8664))
                        return;
                    goto L1db8664;
                }
                r[16] = {};
                goto L1db86c0;
            L1db86a0:
                r[2].ud[0] = 0xa160;
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = 0x1e60000;
                r[2].ud[0] = 0x1e5b380;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                if (call.callGuest(8, 0x1ac180, 0x1db86bc))
                    return;
            L1db86bc:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1db86c0:
                r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1db86a0))
                        return;
                    goto L1db86a0;
                }
                r[4].ud[0] = sx(w.dunBombLight);
                if (call.callGuest(8, 0x1d64e0, 0x1db86d8))
                    return;
            L1db86d8:
                r[17].ud[0] = sx(world().dunMonsterData);
                r[16] = {};
                goto L1db8700;
            L1db86e8:
                r[2].ud[0] = 0xa160;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[4].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
                if (call.callGuest(8, 0x1ac180, 0x1db86fc))
                    return;
            L1db86fc:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1db8700:
                r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1db86e8))
                        return;
                    goto L1db86e8;
                }
                r[2].ud[0] = 0x1f00000;
                r[4].ud[0] = 0x1efb030;
                if (call.callGuest(8, 0x1ae750, 0x1db871c))
                    return;
            L1db871c:
                r[2].ud[0] = 0x1f00000;
                r[4].ud[0] = 0x1efb2f0;
                if (call.callGuest(8, 0x1aefa0, 0x1db872c))
                    return;
            L1db872c:
                r[2].ud[0] = 0x1f00000;
                r[4].ud[0] = 0x1efc000;
                if (call.callGuest(8, 0x1aead0, 0x1db873c))
                    return;
            L1db873c:
                r[4].ud[0] = sx(world().dunShotEffect);
                if (call.callGuest(8, 0x1ac180, 0x1db8748))
                    return;
            L1db8748:
                r[4].ud[0] = sx(w.dunShots);
                if (call.callGuest(8, 0x1abd10, 0x1db8754))
                    return;
            L1db8754:
                r[2].ud[0] = 0x1ec0000;
                r[4].ud[0] = 0x1ec4b40;
                if (call.callGuest(8, 0x1b2b00, 0x1db8764))
                    return;
            }
        }
    L1db8764:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0xa0, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db7450, 0x1db74a4, 0x1db74d8, 0x1db74e8, 0x1db74fc, 0x1db7518, 0x1db763c, 0x1db7658,
                            0x1db76c0, 0x1db76cc, 0x1db76e8, 0x1db7700, 0x1db770c, 0x1db7728, 0x1db7768, 0x1db7788,
                            0x1db77c0, 0x1db77e0, 0x1db7800, 0x1db7848, 0x1db78a8, 0x1db79b0, 0x1db79c0, 0x1db7a20,
                            0x1db7a2c, 0x1db79d8, 0x1db7b34, 0x1db7b74, 0x1db7bb8, 0x1db7be0, 0x1db7bfc, 0x1db7c50,
                            0x1db7c5c, 0x1db7c6c, 0x1db7c88, 0x1db7c9c, 0x1db7ca8, 0x1db7cb4, 0x1db7cc4, 0x1db7df8,
                            0x1db7d40, 0x1db7e14, 0x1db7e28, 0x1db7ed0, 0x1db7f2c, 0x1db7f50, 0x1db80e0, 0x1db8148,
                            0x1db817c, 0x1db81f0, 0x1db8288, 0x1db829c, 0x1db82c8, 0x1db82d0, 0x1db82fc, 0x1db82dc,
                            0x1db8320, 0x1db832c, 0x1db833c, 0x1db8368, 0x1db8348, 0x1db83a4, 0x1db8384, 0x1db83c4,
                            0x1db83d4, 0x1db8408, 0x1db8420, 0x1db8434, 0x1db83e0, 0x1db8460, 0x1db84cc, 0x1db84ec,
                            0x1db84fc, 0x1db851c, 0x1db852c, 0x1db856c, 0x1db8610, 0x1db8648, 0x1db8658, 0x1db8684,
                            0x1db8664, 0x1db86bc, 0x1db86a0, 0x1db86d8, 0x1db86fc, 0x1db86e8, 0x1db871c, 0x1db872c,
                            0x1db873c, 0x1db8748, 0x1db8754, 0x1db8764);

    // int BattleActionPlay_Jinn(CCharacter *c, int frame): one frame of the genie's attack (unless a status error,
    // StatusErrCheck): the button held (CGamePad::On) charges it between frames 251 and 252, its sounds; at the
    // weapon's tip (CFrame::SearchFrame, GetWorldPosition) aimed at the target (dunTarget) or ahead by the
    // character's turn (setShotVector, 5.0), the shot started in the first free one of the shots (dunShots: their
    // 16 vectors at + 0x40 / + 0x1C0, busy flags at + 0x3D0), its sound; the sword's damage (SwordDmgCheck1).
    DC_OVERLAY_ROUTINE(dun, 0x1dbc930, "BattleActionPlay_Jinn__FP10CCharacteri", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dbc974: goto L1dbc974;
        case 0x1dbc9a8: goto L1dbc9a8;
        case 0x1dbcaa4: goto L1dbcaa4;
        case 0x1dbcab8: goto L1dbcab8;
        case 0x1dbcae4: goto L1dbcae4;
        case 0x1dbcb00: goto L1dbcb00;
        case 0x1dbcb1c: goto L1dbcb1c;
        case 0x1dbcb38: goto L1dbcb38;
        case 0x1dbcb94: goto L1dbcb94;
        case 0x1dbcc00: goto L1dbcc00;
        case 0x1dbcc10: goto L1dbcc10;
        case 0x1dbcbd0: goto L1dbcbd0;
        case 0x1dbcc6c: goto L1dbcc6c;
        case 0x1dbccc0: goto L1dbccc0;
        case 0x1dbccd4: goto L1dbccd4;
        case 0x1dbcd00: goto L1dbcd00;
        case 0x1dbcd1c: goto L1dbcd1c;
        case 0x1dbcd38: goto L1dbcd38;
        case 0x1dbcd78: goto L1dbcd78;
        case 0x1dbcd88: goto L1dbcd88;
        case 0x1dbcd48: goto L1dbcd48;
        case 0x1dbcde4: goto L1dbcde4;
        case 0x1dbce88: goto L1dbce88;
        default: break;
        }
        call.open(0xe0, saves);
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[18] = r[5];
        f[20] = DC_FIELD(CCharacter, motionFrame, call.ram, r[4].uw[0]);
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half04, call.ram, r[2].uw[0])));
        r[4].ud[0] = 8;
        if (call.callGuest(8, 0x1b1930, 0x1dbc974)) // StatusErrCheck
            return;
    L1dbc974:
        if (r[2].ud[0] != 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] << 1);
        }
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xb;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = sx(world().dunActionButton);
            if (call.callGuest(8, 0x12b810, 0x1dbc9a8)) // CGamePad::On
                return;
        L1dbc9a8:
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = r[3].uw[0];
            }
            r[3].ud[0] = 0xb;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[3].ud[0] = sx(DC_FIELD(CCharacter, keyData, call.ram, r[16].uw[0]));
            f[0] = word(call, r[3].uw[0] + 0xb4);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x40000000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbca34;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbca34;
            }
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).buttonReleased);
            if (r[3].ud[0] == 0)
            {
                r[3].ud[0] = 0xc;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[3].uw[0];
                goto L1dbca34;
            }
            r[3].ud[0] = 0xd;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackKind = r[3].uw[0];
        }
    L1dbca34:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xd;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            if (r[18].ud[0] == 0)
            {
                r[3].ud[0] = 0x437b0000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbcde4;
                }
                r[3].ud[0] = 0x437c0000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbcde4;
                }
                r[4].ud[0] = 0x191;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbcaa4)) // SndSePlay
                    return;
            L1dbcaa4:
                r[4].ud[0] = 0x1a5;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbcab8)) // SndSePlay
                    return;
            L1dbcab8:
                r[2].ud[0] = 0x1dc0000;
                r[2].ud[0] = 0x1dc28c0;
                r[3].ud[0] = sx(call.sp() + 0xa0);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[3].uw[0], &r[2]);
                r[2].ud[0] = sx(world().dunPlayerChara);
                r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
                r[2].ud[0] = 0x1dc0000;
                r[5].ud[0] = 0x1dc3398;
                if (call.callGuest(8, 0x128700, 0x1dbcae4)) // CFrame::SearchFrame
                    return;
            L1dbcae4:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[2];
                    r[5].ud[0] = sx(call.sp() + 0x80);
                    r[6].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x128d60, 0x1dbcb00)) // CFrame::GetWorldPosition
                        return;
                L1dbcb00:
                    r[2].ud[0] = sx(world().dunTarget);
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x1ea0000;
                        r[4].ud[0] = 0x1ea1d20;
                        if (call.callGuest(8, 0x156f80, 0x1dbcb1c)) // CObject::GetRotation
                            return;
                    L1dbcb1c:
                        f[13] = word(call, r[2].uw[0] + 0x4);
                        f[14] = 0;
                        r[2].ud[0] = 0x40a00000;
                        f[12] = r[2].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0x90);
                        if (call.callGuest(8, 0x1d4100, 0x1dbcb38)) // setShotVector
                            return;
                    L1dbcb38:
                    }
                    else
                    {
                        r[1].ud[0] = 0x1dc0000;
                        f[1] = btActStatus(call.ram).tipX;
                        f[0] = word(call, call.sp() + 0x80);
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        word(call, call.sp() + 0x90) = f[0];
                        r[1].ud[0] = 0x1dc0000;
                        f[1] = btActStatus(call.ram).tipY;
                        f[0] = word(call, call.sp() + 0x84);
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        r[18].ud[0] = sx(call.sp() + 0x94);
                        word(call, r[18].uw[0]) = f[0];
                        r[1].ud[0] = 0x1dc0000;
                        f[1] = btActStatus(call.ram).tipZ;
                        f[0] = word(call, call.sp() + 0x88);
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        r[19].ud[0] = sx(call.sp() + 0x98);
                        word(call, r[19].uw[0]) = f[0];
                        r[4].ud[0] = sx(call.sp() + 0x90);
                        r[5] = r[4];
                        if (call.callGuest(8, 0x121648, 0x1dbcb94)) // sceVu0Normalize
                            return;
                    L1dbcb94:
                        r[2].ud[0] = 0x40a00000;
                        f[1] = r[2].uw[0];
                        f[0] = word(call, call.sp() + 0x90);
                        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                        word(call, call.sp() + 0x90) = f[0];
                        f[0] = word(call, r[18].uw[0]);
                        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                        word(call, r[18].uw[0]) = f[0];
                        f[0] = word(call, r[19].uw[0]);
                        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                        word(call, r[19].uw[0]) = f[0];
                    }
                    r[18].ud[0] = sx(w.dunShots);
                    r[3] = {};
                    goto L1dbcc44;
                L1dbcbd0:
                    r[19].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[19].uw[0] + r[18].uw[0]);
                    r[20].ud[0] = sx(r[2].uw[0] + 0x3d0);
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x3d0));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(r[3].uw[0] << 4);
                        r[21].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(r[21].uw[0] + 0x40);
                        r[5].ud[0] = sx(call.sp() + 0x80);
                        if (call.callGuest(8, 0x121830, 0x1dbcc00)) // sceVu0CopyVector
                            return;
                    L1dbcc00:
                        r[4].ud[0] = sx(r[21].uw[0] + 0x1c0);
                        r[5].ud[0] = sx(call.sp() + 0x90);
                        if (call.callGuest(8, 0x121830, 0x1dbcc10)) // sceVu0CopyVector
                            return;
                    L1dbcc10:
                        r[2].ud[0] = 0x78;
                        r[3].ud[0] = sx(r[19].uw[0] + r[18].uw[0]);
                        word(call, r[3].uw[0] + 0x2b0) = r[2].uw[0];
                        word(call, r[3].uw[0] + 0x2e0) = r[17].uw[0];
                        r[2].ud[0] = 0x3f800000;
                        word(call, r[3].uw[0] + 0x310) = r[2].uw[0];
                        word(call, r[3].uw[0] + 0x280) = 0;
                        word(call, r[3].uw[0] + 0x3a0) = 0;
                        r[2].ud[0] = 1;
                        word(call, r[20].uw[0]) = r[2].uw[0];
                    }
                    else
                    {
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L1dbcc44:
                        r[2].ud[0] = sd(r[3].ud[0]) < 12 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1dbcbd0))
                                return;
                            goto L1dbcbd0;
                        }
                    }
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).sinceAttack = 0;
                }
                r[2].ud[0] = 0x3f800000;
                f[12] = r[2].uw[0];
                r[4] = {};
                if (call.callGuest(8, 0x1db9b30, 0x1dbcc6c)) // SwordDmgCheck1
                    return;
            L1dbcc6c:
            }
            else
            {
                r[3].ud[0] = 0x41a80000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::le(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbcde4;
                }
                r[3].ud[0] = 0x41ac0000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbcde4;
                }
                r[4].ud[0] = 0x191;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbccc0)) // SndSePlay
                    return;
            L1dbccc0:
                r[4].ud[0] = 0x1a5;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbccd4)) // SndSePlay
                    return;
            L1dbccd4:
                r[2].ud[0] = 0x1dc0000;
                r[2].ud[0] = 0x1dc28d0;
                r[3].ud[0] = sx(call.sp() + 0xd0);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[3].uw[0], &r[2]);
                r[2].ud[0] = sx(world().dunPlayerChara);
                r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
                r[2].ud[0] = 0x1dc0000;
                r[5].ud[0] = 0x1dc3398;
                if (call.callGuest(8, 0x128700, 0x1dbcd00)) // CFrame::SearchFrame
                    return;
            L1dbcd00:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[2];
                    r[5].ud[0] = sx(call.sp() + 0xb0);
                    r[6].ud[0] = sx(call.sp() + 0xd0);
                    if (call.callGuest(8, 0x128d60, 0x1dbcd1c)) // CFrame::GetWorldPosition
                        return;
                L1dbcd1c:
                    r[2].ud[0] = 0x40600000;
                    f[12] = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0xc0);
                    f[13] = world().dunEyeYaw;
                    f[14] = world().dunEyePitch;
                    if (call.callGuest(8, 0x1d4100, 0x1dbcd38)) // setShotVector
                        return;
                L1dbcd38:
                    r[18].ud[0] = sx(w.dunShots);
                    r[3] = {};
                    goto L1dbcdbc;
                L1dbcd48:
                    r[19].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[19].uw[0] + r[18].uw[0]);
                    r[20].ud[0] = sx(r[2].uw[0] + 0x3d0);
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x3d0));
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(r[3].uw[0] << 4);
                        r[21].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                        r[4].ud[0] = sx(r[21].uw[0] + 0x40);
                        r[5].ud[0] = sx(call.sp() + 0xb0);
                        if (call.callGuest(8, 0x121830, 0x1dbcd78)) // sceVu0CopyVector
                            return;
                    L1dbcd78:
                        r[4].ud[0] = sx(r[21].uw[0] + 0x1c0);
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        if (call.callGuest(8, 0x121830, 0x1dbcd88)) // sceVu0CopyVector
                            return;
                    L1dbcd88:
                        r[2].ud[0] = 0x78;
                        r[3].ud[0] = sx(r[19].uw[0] + r[18].uw[0]);
                        word(call, r[3].uw[0] + 0x2b0) = r[2].uw[0];
                        word(call, r[3].uw[0] + 0x2e0) = r[17].uw[0];
                        r[2].ud[0] = 0x3f800000;
                        word(call, r[3].uw[0] + 0x310) = r[2].uw[0];
                        word(call, r[3].uw[0] + 0x280) = 0;
                        word(call, r[3].uw[0] + 0x3a0) = 0;
                        r[2].ud[0] = 1;
                        word(call, r[20].uw[0]) = r[2].uw[0];
                    }
                    else
                    {
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L1dbcdbc:
                        r[2].ud[0] = sd(r[3].ud[0]) < 12 ? 1 : 0;
                        if (r[2].ud[0] != 0)
                        {
                            if (call.checkpoint(32, 0x1dbcd48))
                                return;
                            goto L1dbcd48;
                        }
                    }
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).sinceAttack = 0;
                }
                r[2].ud[0] = 0x3f800000;
                f[12] = r[2].uw[0];
                r[4] = {};
                if (call.callGuest(8, 0x1db9b30, 0x1dbcde4)) // SwordDmgCheck1
                    return;
            }
        L1dbcde4:
            r[3].ud[0] = sx(DC_FIELD(CCharacter, keyData, call.ram, r[16].uw[0]));
            f[0] = word(call, r[3].uw[0] + 0xd4);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x40000000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbce60;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbce60;
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).effectState = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = 0;
            r[3].ud[0] = sx(world().dunTarget);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0x12;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
            }
            r[4].ud[0] = sx(w.dunMode);
            r[3].ud[0] = 0xa;
            if (r[4].ud[0] != r[3].ud[0])
                goto L1dbce60;
        }
    L1dbce60:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xc;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = sx(world().dunActionButton);
            if (call.callGuest(8, 0x12b810, 0x1dbce88)) // CGamePad::On
                return;
        L1dbce88:
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = r[3].uw[0];
            }
            r[3].ud[0] = 0xc;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[4].ud[0] = 1;
            world().dunBattleTold = r[4].uw[0];
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).buttonReleased);
            if (r[3].ud[0] != 0)
            {
                world().dunBattleTold = r[4].uw[0];
                r[3].ud[0] = 0xd;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[3].uw[0];
            }
        }
        f[20] = word(call, call.sp());
        call.close(0xe0, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbc930, 0x1dbc974, 0x1dbc9a8, 0x1dbcaa4, 0x1dbcab8, 0x1dbcae4, 0x1dbcb00, 0x1dbcb1c,
                            0x1dbcb38, 0x1dbcb94, 0x1dbcc00, 0x1dbcc10, 0x1dbcbd0, 0x1dbcc6c, 0x1dbccc0, 0x1dbccd4,
                            0x1dbcd00, 0x1dbcd1c, 0x1dbcd38, 0x1dbcd78, 0x1dbcd88, 0x1dbcd48, 0x1dbcde4, 0x1dbce88);

    // void BattleActionDrink(): the main character drinks the item in use: its motion, the item's effect, the HUD.
    DC_OVERLAY_ROUTINE(dun, 0x1dbc600, "BattleActionDrink__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x1dbc6a4: goto L1dbc6a4;
        case 0x1dbc708: goto L1dbc708;
        case 0x1dbc71c: goto L1dbc71c;
        case 0x1dbc78c: goto L1dbc78c;
        case 0x1dbc804: goto L1dbc804;
        case 0x1dbc820: goto L1dbc820;
        default: break;
        }
        call.open(0x40, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackRunning);
        r[3].ud[0] = 3;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 0x1dc0000;
            r[3].ud[0] = 0x1dc28a0;
            r[5].ud[0] = sx(call.sp() + 0x20);
            lq(call.ram, r[3].uw[0], &r[4]);
            r[3].ud[0] = drinkFrame(call.ram).chara4And5;
            sq(call.ram, r[5].uw[0], &r[4]);
            dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
            r[3].ud[0] = 0x1c;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[3].ud[0] = sx(world().dunStatus);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + call.sp());
            f[20] = word(call, r[3].uw[0] + 0x20);
            r[1].ud[0] = 0x1ea0000;
            f[21] = charaMain(call.ram).motionFrame;
            {
                const bool c = bozo::ps2f::lt(f[21], f[20]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbc6a4;
            }
            f[0] = gpWord(call, -0x7d70);
            f[0] = bozo::fadd(call.ctx, f[0], f[20]);
            {
                const bool c = bozo::ps2f::lt(f[21], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbc6a4;
            }
            r[4].ud[0] = 0x97;
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1dbc6a4)) // SndSePlay
                return;
        L1dbc6a4:
            r[3].ud[0] = 0x41200000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fadd(call.ctx, f[0], f[20]);
            {
                const bool c = bozo::ps2f::lt(f[21], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbc71c;
            }
            f[0] = gpWord(call, -0x7adc);
            f[0] = bozo::fadd(call.ctx, f[0], f[20]);
            {
                const bool c = bozo::ps2f::lt(f[21], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbc71c;
            }
            r[2].ud[0] = 0x42800000;
            f[12] = r[2].uw[0];
            r[2].ud[0] = 0x3f800000;
            f[13] = r[2].uw[0];
            r[2].ud[0] = 0x42f40000;
            f[15] = r[2].uw[0];
            r[2].ud[0] = 0x43500000;
            f[16] = r[2].uw[0];
            f[14] = 0;
            if (call.callGuest(8, 0x1dc1000, 0x1dbc708)) // setUnitAmbientAnime
                return;
        L1dbc708:
            r[4].ud[0] = 0x13;
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1dbc71c)) // SndSePlay
                return;
        L1dbc71c:
            r[1].ud[0] = 0x1ea0000;
            r[3].ud[0] = sx(charaMain(call.ram).keyData);
            f[0] = word(call, r[3].uw[0] + 0x1c4);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[1].ud[0] = 0x1ea0000;
            f[2] = charaMain(call.ram).motionFrame;
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[2], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbc87c;
            }
            {
                const bool c = bozo::ps2f::le(f[2], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbc87c;
            }
            r[1].ud[0] = 0x1ec0000;
            r[2].ud[0] = sx(activeItem(call.ram).selectedSlot);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x1ec0000;
            r[2].ud[0] = 0x1ec7874;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            r[4].ud[0] = sx(world().dunStatus);
            if (call.callGuest(8, 0x1d56f0, 0x1dbc78c)) // usedActiveItem
                return;
        L1dbc78c:
            r[2].ud[0] = sx(world().dunStatus);
            r[5].ud[0] = sx(r[2].uw[0] + 0x4360);
            r[2].ud[0] = sx(world().dunItemSlot);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[4].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[6].ud[0] = sx(r[4].uw[0] + 0x6);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x6)));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(0xffffffff);
                half(call, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                r[2].ud[0] = sx(world().dunItemSlot);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                half(call, r[2].uw[0] + 0x6) = static_cast<uint16_t>(0);
            }
            else
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                half(call, r[6].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[1].ud[0] = 0x1ec0000;
            r[5].ud[0] = sx(activeItem(call.ram).modelHandle);
            r[2].ud[0] = sx(0xffffffff);
            if (r[5].ud[0] != r[2].ud[0])
            {
                r[1].ud[0] = 0x1ec0000;
                r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                if (call.callGuest(8, 0x1d4770, 0x1dbc804)) // CMainItemModel::DeleteModel
                    return;
            }
        L1dbc804:
            r[5].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1ec0000;
            activeItem(call.ram).modelHandle = r[5].uw[0];
            r[4].ud[0] = 0x1b8;
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1dbc820)) // SndSePlay
                return;
        L1dbc820:
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = 0;
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).padOn = static_cast<uint16_t>(r[3].uw[0]);
            world().dunBattleTold = r[3].uw[0];
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackProtect = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = 0;
            w.dunHudFlag3 = 0;
            w.dunHudFlag4 = 0;
            r[3].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).messageId = r[3].uw[0];
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).framesLeft = 0;
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).altWindow = 0;
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).word20 = 0;
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).holdFrames = 0;
        }
    L1dbc87c:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x40, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbc600, 0x1dbc6a4, 0x1dbc708, 0x1dbc71c, 0x1dbc78c, 0x1dbc804, 0x1dbc820);

    // void BattleActionShotRuby(CCharacter *, int, float, int): Ruby's magic shot toward the target, from the eye
    // camera's turn and tilt when it is on.
    DC_OVERLAY_ROUTINE(dun, 0x1dbcf80, "BattleActionShotRuby__FP10CCharacterifi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dbcfdc: goto L1dbcfdc;
        case 0x1dbcfec: goto L1dbcfec;
        case 0x1dbd030: goto L1dbd030;
        case 0x1dbd050: goto L1dbd050;
        case 0x1dbd064: goto L1dbd064;
        case 0x1dbd074: goto L1dbd074;
        case 0x1dbd088: goto L1dbd088;
        case 0x1dbd094: goto L1dbd094;
        case 0x1dbd0c0: goto L1dbd0c0;
        case 0x1dbd0e0: goto L1dbd0e0;
        case 0x1dbd164: goto L1dbd164;
        case 0x1dbd184: goto L1dbd184;
        case 0x1dbd1b4: goto L1dbd1b4;
        case 0x1dbd1d4: goto L1dbd1d4;
        case 0x1dbd1e8: goto L1dbd1e8;
        case 0x1dbd1f8: goto L1dbd1f8;
        case 0x1dbd228: goto L1dbd228;
        case 0x1dbd240: goto L1dbd240;
        case 0x1dbd260: goto L1dbd260;
        case 0x1dbd2e4: goto L1dbd2e4;
        case 0x1dbd304: goto L1dbd304;
        case 0x1dbd318: goto L1dbd318;
        case 0x1dbd328: goto L1dbd328;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[6].ud[0] = sx(world().nowWeaponHave);
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[6].uw[0])));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half04, call.ram, r[6].uw[0])));
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half0A, call.ram, r[6].uw[0])));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
        r[17].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fmul(call.ctx, f[0], f[12]);
        if (call.callGuest(8, 0x1110b0, 0x1dbcfdc)) // fptosi
            return;
    L1dbcfdc:
        r[17] = r[2];
        r[4].ud[0] = 8;
        if (call.callGuest(8, 0x1b1930, 0x1dbcfec)) // StatusErrCheck
            return;
    L1dbcfec:
        if (r[2].ud[0] != 0)
        {
            r[17].ud[0] = sx(r[17].uw[0] << 1);
        }
        if (r[18].ud[0] != 0)
        {
            r[4].ud[0] = sx(world().dunShotEffect);
            r[2].ud[0] = 0x1f00000;
            r[5].ud[0] = 0x1f068b0;
            r[2].ud[0] = 0x1f00000;
            r[6].ud[0] = 0x1f068c0;
            r[7].ud[0] = 3;
            r[8] = r[16];
            r[9] = {};
            r[10] = {};
            r[11].ud[0] = 1;
            if (call.callGuest(8, 0x1add60, 0x1dbd030)) // CSHOT_EFFECT::Set
                return;
        L1dbd030:
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[2].ud[0] = sx(world().nowWeaponHave);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[2].uw[0])));
                r[4].ud[0] = sx(world().dunShotEffect);
                if (call.callGuest(8, 0x1ae380, 0x1dbd050)) // CSHOT_EFFECT::SetWepStatus
                    return;
            L1dbd050:
                r[2].ud[0] = sx(world().nowWeaponHave);
                r[4].ud[0] = sx(world().dunShotEffect);
                r[5].ud[0] = sx(r[2].uw[0] + 0x1c);
                if (call.callGuest(8, 0x1ae3c0, 0x1dbd064)) // CSHOT_EFFECT::SetVsMonster
                    return;
            L1dbd064:
                r[4].ud[0] = sx(world().dunShotEffect);
                r[5] = r[17];
                if (call.callGuest(8, 0x1ae310, 0x1dbd074)) // CSHOT_EFFECT::SetDmg
                    return;
            L1dbd074:
                r[2].ud[0] = 0x40000000;
                f[12] = r[2].uw[0];
                r[4].ud[0] = sx(world().dunShotEffect);
                if (call.callGuest(8, 0x1ae250, 0x1dbd088)) // CSHOT_EFFECT::SetRandomRate
                    return;
            L1dbd088:
                r[4].ud[0] = sx(world().dunShotEffect);
                if (call.callGuest(8, 0x1ae210, 0x1dbd094)) // CSHOT_EFFECT::SetNoSound
                    return;
            }
        L1dbd094:
        }
        else
        {
            if (r[19].ud[0] == 0)
            {
                r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[20].uw[0]));
                r[2].ud[0] = 0x1dc0000;
                r[5].ud[0] = 0x1dc30e0;
                r[2].ud[0] = 0x1f00000;
                r[6].ud[0] = 0x1f068b0;
                if (call.callGuest(8, 0x1b6f30, 0x1dbd0c0)) // getFramePos
                    return;
            L1dbd0c0:
                r[2].ud[0] = sx(world().dunTarget);
                if (r[2].ud[0] == 0)
                {
                    f[12] = 0;
                    r[2].ud[0] = 0x1f00000;
                    r[4].ud[0] = 0x1f068c0;
                    if (call.callGuest(8, 0x1d41a0, 0x1dbd0e0)) // getCharacterVector
                        return;
                L1dbd0e0:
                    r[1].ud[0] = 0x1f00000;
                    f[1] = rubyEffectVec(call.ram).destX;
                    r[1].ud[0] = 0x1f00000;
                    f[0] = rubyEffectPos(call.ram).x;
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1f00000;
                    rubyEffectVec(call.ram).destX = f[0];
                    r[1].ud[0] = 0x1f00000;
                    f[1] = rubyEffectVec(call.ram).destY;
                    r[1].ud[0] = 0x1f00000;
                    f[0] = rubyEffectPos(call.ram).y;
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1f00000;
                    rubyEffectVec(call.ram).destY = f[0];
                    r[1].ud[0] = 0x1f00000;
                    f[1] = rubyEffectVec(call.ram).destZ;
                    r[1].ud[0] = 0x1f00000;
                    f[0] = rubyEffectPos(call.ram).z;
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1f00000;
                    rubyEffectVec(call.ram).destZ = f[0];
                    r[4].ud[0] = sx(world().dunShotEffect);
                    r[2].ud[0] = 0x1f00000;
                    r[5].ud[0] = 0x1f068b0;
                    r[2].ud[0] = 0x1f00000;
                    r[6].ud[0] = 0x1f068c0;
                    r[7].ud[0] = 3;
                    r[8] = r[16];
                    r[9] = {};
                    r[10] = {};
                    r[11].ud[0] = 1;
                    if (call.callGuest(8, 0x1add60, 0x1dbd164)) // CSHOT_EFFECT::Set
                        return;
                L1dbd164:
                }
                else
                {
                    r[2].ud[0] = 0x1f00000;
                    r[4].ud[0] = 0x1f068c0;
                    r[2].ud[0] = 0x1dc0000;
                    r[5].ud[0] = 0x1dc4500;
                    if (call.callGuest(8, 0x121830, 0x1dbd184)) // sceVu0CopyVector
                        return;
                L1dbd184:
                    r[4].ud[0] = sx(world().dunShotEffect);
                    r[2].ud[0] = 0x1f00000;
                    r[5].ud[0] = 0x1f068b0;
                    r[2].ud[0] = 0x1f00000;
                    r[6].ud[0] = 0x1f068c0;
                    r[7].ud[0] = 3;
                    r[8] = r[16];
                    r[9] = {};
                    r[10] = {};
                    r[11].ud[0] = 1;
                    if (call.callGuest(8, 0x1add60, 0x1dbd1b4)) // CSHOT_EFFECT::Set
                        return;
                }
            L1dbd1b4:
                r[3].ud[0] = sx(0xffffffff);
                if (r[2].ud[0] == r[3].ud[0])
                    goto L1dbd328;
                r[2].ud[0] = sx(world().nowWeaponHave);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[2].uw[0])));
                r[4].ud[0] = sx(world().dunShotEffect);
                if (call.callGuest(8, 0x1ae380, 0x1dbd1d4)) // CSHOT_EFFECT::SetWepStatus
                    return;
            L1dbd1d4:
                r[2].ud[0] = sx(world().nowWeaponHave);
                r[4].ud[0] = sx(world().dunShotEffect);
                r[5].ud[0] = sx(r[2].uw[0] + 0x1c);
                if (call.callGuest(8, 0x1ae3c0, 0x1dbd1e8)) // CSHOT_EFFECT::SetVsMonster
                    return;
            L1dbd1e8:
                r[4].ud[0] = sx(world().dunShotEffect);
                r[5] = r[17];
                if (call.callGuest(8, 0x1ae310, 0x1dbd1f8)) // CSHOT_EFFECT::SetDmg
                    return;
            L1dbd1f8:
                goto L1dbd328;
            }
            r[2].ud[0] = 0x1dc0000;
            r[2].ud[0] = 0x1dc28e0;
            r[3].ud[0] = sx(call.sp() + 0x60);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[20].uw[0]));
            r[2].ud[0] = 0x1dc0000;
            r[5].ud[0] = 0x1dc30e0;
            if (call.callGuest(8, 0x128700, 0x1dbd228)) // CFrame::SearchFrame
                return;
        L1dbd228:
            r[4] = r[2];
            r[2].ud[0] = 0x1f00000;
            r[5].ud[0] = 0x1f068b0;
            r[6].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x128d60, 0x1dbd240)) // CFrame::GetWorldPosition
                return;
        L1dbd240:
            r[2].ud[0] = 0x40600000;
            f[12] = r[2].uw[0];
            r[2].ud[0] = 0x1f00000;
            r[4].ud[0] = 0x1f068c0;
            f[13] = w.dunEyeYaw;
            f[14] = w.dunEyePitch;
            if (call.callGuest(8, 0x1d4100, 0x1dbd260)) // setShotVector
                return;
        L1dbd260:
            r[1].ud[0] = 0x1f00000;
            f[1] = rubyEffectVec(call.ram).destX;
            r[1].ud[0] = 0x1f00000;
            f[0] = rubyEffectPos(call.ram).x;
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            r[1].ud[0] = 0x1f00000;
            rubyEffectVec(call.ram).destX = f[0];
            r[1].ud[0] = 0x1f00000;
            f[1] = rubyEffectVec(call.ram).destY;
            r[1].ud[0] = 0x1f00000;
            f[0] = rubyEffectPos(call.ram).y;
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            r[1].ud[0] = 0x1f00000;
            rubyEffectVec(call.ram).destY = f[0];
            r[1].ud[0] = 0x1f00000;
            f[1] = rubyEffectVec(call.ram).destZ;
            r[1].ud[0] = 0x1f00000;
            f[0] = rubyEffectPos(call.ram).z;
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            r[1].ud[0] = 0x1f00000;
            rubyEffectVec(call.ram).destZ = f[0];
            r[4].ud[0] = sx(world().dunShotEffect);
            r[2].ud[0] = 0x1f00000;
            r[5].ud[0] = 0x1f068b0;
            r[2].ud[0] = 0x1f00000;
            r[6].ud[0] = 0x1f068c0;
            r[7].ud[0] = 3;
            r[8] = r[16];
            r[9] = {};
            r[10] = {};
            r[11].ud[0] = 1;
            if (call.callGuest(8, 0x1add60, 0x1dbd2e4)) // CSHOT_EFFECT::Set
                return;
        L1dbd2e4:
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] != r[3].ud[0])
            {
                r[2].ud[0] = sx(world().nowWeaponHave);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[2].uw[0])));
                r[4].ud[0] = sx(world().dunShotEffect);
                if (call.callGuest(8, 0x1ae380, 0x1dbd304)) // CSHOT_EFFECT::SetWepStatus
                    return;
            L1dbd304:
                r[2].ud[0] = sx(world().nowWeaponHave);
                r[4].ud[0] = sx(world().dunShotEffect);
                r[5].ud[0] = sx(r[2].uw[0] + 0x1c);
                if (call.callGuest(8, 0x1ae3c0, 0x1dbd318)) // CSHOT_EFFECT::SetVsMonster
                    return;
            L1dbd318:
                r[4].ud[0] = sx(world().dunShotEffect);
                r[5] = r[17];
                if (call.callGuest(8, 0x1ae310, 0x1dbd328)) // CSHOT_EFFECT::SetDmg
                    return;
            }
        }
    L1dbd328:
        call.close(0x70, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbcf80, 0x1dbcfdc, 0x1dbcfec, 0x1dbd030, 0x1dbd050, 0x1dbd064, 0x1dbd074, 0x1dbd088,
                            0x1dbd094, 0x1dbd0c0, 0x1dbd0e0, 0x1dbd164, 0x1dbd184, 0x1dbd1b4, 0x1dbd1d4, 0x1dbd1e8,
                            0x1dbd1f8, 0x1dbd228, 0x1dbd240, 0x1dbd260, 0x1dbd2e4, 0x1dbd304, 0x1dbd318, 0x1dbd328);

    // void BattleActionThlow(): the main character throws the active item (dunItemSlot) toward the target.
    DC_OVERLAY_ROUTINE(dun, 0x1dbbee0, "BattleActionThlow__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dbbf08: goto L1dbbf08;
        case 0x1dbbf44: goto L1dbbf44;
        case 0x1dbbf5c: goto L1dbbf5c;
        case 0x1dbbf70: goto L1dbbf70;
        case 0x1dbbf88: goto L1dbbf88;
        case 0x1dbbf94: goto L1dbbf94;
        case 0x1dbbfa0: goto L1dbbfa0;
        case 0x1dbbfb0: goto L1dbbfb0;
        case 0x1dbbfc0: goto L1dbbfc0;
        case 0x1dbbfd4: goto L1dbbfd4;
        case 0x1dbbfe4: goto L1dbbfe4;
        case 0x1dbbff4: goto L1dbbff4;
        case 0x1dbc000: goto L1dbc000;
        case 0x1dbc010: goto L1dbc010;
        case 0x1dbc01c: goto L1dbc01c;
        case 0x1dbc02c: goto L1dbc02c;
        case 0x1dbc038: goto L1dbc038;
        case 0x1dbc048: goto L1dbc048;
        case 0x1dbc058: goto L1dbc058;
        case 0x1dbc06c: goto L1dbc06c;
        case 0x1dbc07c: goto L1dbc07c;
        case 0x1dbc08c: goto L1dbc08c;
        case 0x1dbc098: goto L1dbc098;
        case 0x1dbc0a8: goto L1dbc0a8;
        case 0x1dbc0b4: goto L1dbc0b4;
        case 0x1dbc0e0: goto L1dbc0e0;
        case 0x1dbc12c: goto L1dbc12c;
        case 0x1dbc14c: goto L1dbc14c;
        case 0x1dbc15c: goto L1dbc15c;
        case 0x1dbc178: goto L1dbc178;
        case 0x1dbc23c: goto L1dbc23c;
        case 0x1dbc2c0: goto L1dbc2c0;
        case 0x1dbc2f8: goto L1dbc2f8;
        case 0x1dbc30c: goto L1dbc30c;
        case 0x1dbc320: goto L1dbc320;
        case 0x1dbc344: goto L1dbc344;
        case 0x1dbc358: goto L1dbc358;
        case 0x1dbc3a0: goto L1dbc3a0;
        case 0x1dbc3e0: goto L1dbc3e0;
        case 0x1dbc418: goto L1dbc418;
        case 0x1dbc434: goto L1dbc434;
        case 0x1dbc498: goto L1dbc498;
        case 0x1dbc50c: goto L1dbc50c;
        default: break;
        }
        call.open(0xe0, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[4].ud[0] = sx(world().dunCamera);
        if (call.callGuest(8, 0x124b40, 0x1dbbf08)) // CCameraFollow::GetAngle
            return;
    L1dbbf08:
        f[20] = f[0];
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackRunning);
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1eb0000;
            r[3].ud[0] = sx(bombInfo(call.ram).aiming);
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x80;
                if (call.callGuest(8, 0x12b810, 0x1dbbf44)) // CGamePad::On
                    return;
            L1dbbf44:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    if (call.callGuest(8, 0x12b710, 0x1dbbf5c)) // CGamePad::GetLXf
                        return;
                L1dbbf5c:
                    f[21] = f[0];
                    r[2].ud[0] = 0x1cc0000;
                    r[4].ud[0] = 0x1cbc540;
                    if (call.callGuest(8, 0x12b750, 0x1dbbf70)) // CGamePad::GetLYf
                        return;
                L1dbbf70:
                    f[22] = f[0];
                    r[4].ud[0] = sx(call.sp() + 0x40);
                    r[2].ud[0] = 0x1ea0000;
                    r[5].ud[0] = 0x1ea1d30;
                    if (call.callGuest(8, 0x121830, 0x1dbbf88)) // sceVu0CopyVector
                        return;
                L1dbbf88:
                    f[12] = f[20];
                    if (call.callGuest(8, 0x111240, 0x1dbbf94)) // fptodp
                        return;
                L1dbbf94:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x11cfd0, 0x1dbbfa0)) // cos
                        return;
                L1dbbfa0:
                    r[16] = r[2];
                    f[12] = f[21];
                    if (call.callGuest(8, 0x111240, 0x1dbbfb0)) // fptodp
                        return;
                L1dbbfb0:
                    r[4] = r[2];
                    r[5] = r[16];
                    if (call.callGuest(8, 0x10fe78, 0x1dbbfc0)) // dpmul
                        return;
                L1dbbfc0:
                    r[16] = r[2];
                    r[1].ud[0] = 0x1eb0000;
                    f[12] = bombInfo(call.ram).targetX;
                    if (call.callGuest(8, 0x111240, 0x1dbbfd4)) // fptodp
                        return;
                L1dbbfd4:
                    r[4] = r[2];
                    r[5] = r[16];
                    if (call.callGuest(8, 0x10fdb8, 0x1dbbfe4)) // dpadd
                        return;
                L1dbbfe4:
                    r[16] = r[2];
                    f[12] = f[20];
                    if (call.callGuest(8, 0x11d8a0, 0x1dbbff4)) // sinf
                        return;
                L1dbbff4:
                    f[12] = bozo::fmul(call.ctx, f[22], f[0]);
                    if (call.callGuest(8, 0x111240, 0x1dbc000)) // fptodp
                        return;
                L1dbc000:
                    r[4] = r[16];
                    r[5] = r[2];
                    if (call.callGuest(8, 0x10fdb8, 0x1dbc010)) // dpadd
                        return;
                L1dbc010:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x110648, 0x1dbc01c)) // dptofp
                        return;
                L1dbc01c:
                    word(call, call.sp() + 0x50) = f[0];
                    f[12] = f[20];
                    if (call.callGuest(8, 0x111240, 0x1dbc02c)) // fptodp
                        return;
                L1dbc02c:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x11cfd0, 0x1dbc038)) // cos
                        return;
                L1dbc038:
                    r[16] = r[2];
                    f[12] = f[22];
                    if (call.callGuest(8, 0x111240, 0x1dbc048)) // fptodp
                        return;
                L1dbc048:
                    r[4] = r[2];
                    r[5] = r[16];
                    if (call.callGuest(8, 0x10fe78, 0x1dbc058)) // dpmul
                        return;
                L1dbc058:
                    r[16] = r[2];
                    r[1].ud[0] = 0x1eb0000;
                    f[12] = bombInfo(call.ram).targetZ;
                    if (call.callGuest(8, 0x111240, 0x1dbc06c)) // fptodp
                        return;
                L1dbc06c:
                    r[4] = r[2];
                    r[5] = r[16];
                    if (call.callGuest(8, 0x10fdb8, 0x1dbc07c)) // dpadd
                        return;
                L1dbc07c:
                    r[16] = r[2];
                    f[12] = f[20];
                    if (call.callGuest(8, 0x11d8a0, 0x1dbc08c)) // sinf
                        return;
                L1dbc08c:
                    f[12] = bozo::fmul(call.ctx, f[21], f[0]);
                    if (call.callGuest(8, 0x111240, 0x1dbc098)) // fptodp
                        return;
                L1dbc098:
                    r[4] = r[16];
                    r[5] = r[2];
                    if (call.callGuest(8, 0x10fe10, 0x1dbc0a8)) // dpsub
                        return;
                L1dbc0a8:
                    r[4] = r[2];
                    if (call.callGuest(8, 0x110648, 0x1dbc0b4)) // dptofp
                        return;
                L1dbc0b4:
                    r[16].ud[0] = sx(call.sp() + 0x58);
                    word(call, r[16].uw[0]) = f[0];
                    r[1].ud[0] = 0x1eb0000;
                    f[0] = bombInfo(call.ram).targetY;
                    word(call, call.sp() + 0x54) = f[0];
                    r[2].ud[0] = 0x3f800000;
                    word(call, call.sp() + 0x5c) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0x50);
                    r[5].ud[0] = sx(call.sp() + 0x40);
                    if (call.callGuest(8, 0x123590, 0x1dbc0e0)) // DistVector
                        return;
                L1dbc0e0:
                    r[2].ud[0] = 0x41f00000;
                    f[1] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[1]);
                        call.leaveCondition(c);
                        if (c)
                            goto L1dbc12c;
                    }
                    r[2].ud[0] = 0x42f00000;
                    f[1] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dbc12c;
                    }
                    r[2].ud[0] = 0x1eb0000;
                    r[4].ud[0] = 0x1eb62f0;
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    if (call.callGuest(8, 0x121830, 0x1dbc12c)) // sceVu0CopyVector
                        return;
                L1dbc12c:
                    f[1] = word(call, call.sp() + 0x50);
                    f[0] = word(call, call.sp() + 0x40);
                    f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                    f[1] = word(call, r[16].uw[0]);
                    f[0] = word(call, call.sp() + 0x48);
                    f[13] = bozo::fsub(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x11dd40, 0x1dbc14c)) // atan2f
                        return;
                L1dbc14c:
                    r[4].ud[0] = sx(w.dunMainChara);
                    f[12] = f[0];
                    if (call.callGuest(8, 0x140810, 0x1dbc15c)) // unitRotation
                        return;
                L1dbc15c:
                    f[12] = 0;
                    f[14] = f[12];
                    r[4].ud[0] = sx(w.dunMainChara);
                    f[13] = f[0];
                    if (call.callGuest(8, 0x128dc0, 0x1dbc178)) // CFrame::SetRotation
                        return;
                L1dbc178:
                    r[3].ud[0] = 0x1a;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[3].uw[0];
                    goto L1dbc1ac;
                }
                r[1].ud[0] = 0x1eb0000;
                bombInfo(call.ram).aiming = 0;
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1eb0000;
                bombInfo(call.ram).throwStep = r[3].uw[0];
                r[3].ud[0] = 0x1b;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
            }
        L1dbc1ac:
            r[1].ud[0] = 0x1eb0000;
            r[4].ud[0] = sx(bombInfo(call.ram).throwStep);
            r[3].ud[0] = 1;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = 0x1dc0000;
                r[3].ud[0] = 0x1dc2860;
                r[5].ud[0] = sx(call.sp() + 0x60);
                lq(call.ram, r[3].uw[0], &r[4]);
                r[3].ud[0] = throwReleaseFrame(call.ram).chara4And5;
                sq(call.ram, r[5].uw[0], &r[4]);
                dword(call, r[5].uw[0] + 0x10) = r[3].ud[0];
                r[1].ud[0] = 0x1ea0000;
                r[3].ud[0] = sx(charaMain(call.ram).keyData);
                f[0] = word(call, r[3].uw[0] + 0x1b4);
                f[0] = bozo::ps2f::fromInt(f[0]);
                r[3].ud[0] = sx(world().dunStatus);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + call.sp());
                f[1] = word(call, r[3].uw[0] + 0x60);
                r[1].ud[0] = 0x1ea0000;
                f[2] = charaMain(call.ram).motionFrame;
                {
                    const bool c = bozo::ps2f::lt(f[2], f[1]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbc520;
                }
                {
                    const bool c = bozo::ps2f::le(f[2], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbc520;
                }
                r[4].ud[0] = 0x96;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbc23c)) // SndSePlay
                    return;
            L1dbc23c:
                r[2].ud[0] = sx(world().dunStatus);
                r[5].ud[0] = sx(r[2].uw[0] + 0x4360);
                r[2].ud[0] = sx(w.dunItemSlot);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[4].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                r[6].ud[0] = sx(r[4].uw[0] + 0x6);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 0x6)));
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = sx(0xffffffff);
                    half(call, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    r[2].ud[0] = sx(w.dunItemSlot);
                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                    half(call, r[2].uw[0] + 0x6) = static_cast<uint16_t>(0);
                }
                else
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    half(call, r[6].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                }
                r[2].ud[0] = sx(world().dunTarget);
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1ec0000;
                    r[5].ud[0] = sx(activeItem(call.ram).modelHandle);
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[5].ud[0] != r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1ec0000;
                        r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                        if (call.callGuest(8, 0x1d4770, 0x1dbc2c0)) // CMainItemModel::DeleteModel
                            return;
                    }
                L1dbc2c0:
                    r[2].ud[0] = sx(0xffffffff);
                    r[1].ud[0] = 0x1ec0000;
                    activeItem(call.ram).modelHandle = r[2].uw[0];
                    r[2].ud[0] = 0x1dc0000;
                    r[2].ud[0] = 0x1dc2880;
                    r[3].ud[0] = sx(call.sp() + 0xa0);
                    lq(call.ram, r[2].uw[0], &r[2]);
                    sq(call.ram, r[3].uw[0], &r[2]);
                    r[1].ud[0] = 0x1ea0000;
                    r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
                    r[2].ud[0] = 0x1dc0000;
                    r[5].ud[0] = 0x1dc3390;
                    if (call.callGuest(8, 0x128700, 0x1dbc2f8)) // CFrame::SearchFrame
                        return;
                L1dbc2f8:
                    r[4] = r[2];
                    r[5].ud[0] = sx(call.sp() + 0x90);
                    r[6].ud[0] = sx(call.sp() + 0xa0);
                    if (call.callGuest(8, 0x128d60, 0x1dbc30c)) // CFrame::GetWorldPosition
                        return;
                L1dbc30c:
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    r[2].ud[0] = 0x1eb0000;
                    r[5].ud[0] = 0x1eb62f0;
                    if (call.callGuest(8, 0x123590, 0x1dbc320)) // DistVector
                        return;
                L1dbc320:
                    r[2].ud[0] = 0x41a00000;
                    f[13] = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0x80);
                    r[5].ud[0] = sx(call.sp() + 0x90);
                    r[2].ud[0] = 0x1eb0000;
                    r[6].ud[0] = 0x1eb62f0;
                    f[12] = gpWord(call, -0x7ae0);
                    if (call.callGuest(8, 0x1d4080, 0x1dbc344)) // ParabolicInitialVector
                        return;
                L1dbc344:
                    r[4].ud[0] = sx(call.sp() + 0x80);
                    r[5] = r[4];
                    f[12] = gpWord(call, -0x7c24);
                    if (call.callGuest(8, 0x122118, 0x1dbc358)) // sceVu0ScaleVectorXYZ
                        return;
                L1dbc358:
                    r[1].ud[0] = 0x1ec0000;
                    r[4].ud[0] = sx(activeItem(call.ram).modelHandle);
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[1].ud[0] = 0x1ec0000;
                        r[2].ud[0] = sx(activeItem(call.ram).selectedSlot);
                        r[3].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = 0x1ec0000;
                        r[2].ud[0] = 0x1ec7884;
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[1].ud[0] = 0x1ec0000;
                        r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                        r[5].ud[0] = sx(word(call, r[2].uw[0]));
                        r[6].ud[0] = sx(call.sp() + 0x90);
                        r[7].ud[0] = sx(call.sp() + 0x80);
                        if (call.callGuest(8, 0x1d49c0, 0x1dbc3a0)) // CMainItemModel::SetThrowModel
                            return;
                    }
                L1dbc3a0:
                    r[1].ud[0] = 0x1eb0000;
                    r[3].ud[0] = sx(bombInfo(call.ram).throwStep);
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    r[1].ud[0] = 0x1eb0000;
                    bombInfo(call.ram).throwStep = r[3].uw[0];
                }
                else
                {
                    r[1].ud[0] = 0x1ec0000;
                    r[5].ud[0] = sx(activeItem(call.ram).modelHandle);
                    r[2].ud[0] = sx(0xffffffff);
                    if (r[5].ud[0] != r[2].ud[0])
                    {
                        r[1].ud[0] = 0x1ec0000;
                        r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                        if (call.callGuest(8, 0x1d4770, 0x1dbc3e0)) // CMainItemModel::DeleteModel
                            return;
                    }
                L1dbc3e0:
                    r[2].ud[0] = sx(0xffffffff);
                    r[1].ud[0] = 0x1ec0000;
                    activeItem(call.ram).modelHandle = r[2].uw[0];
                    r[2].ud[0] = 0x1dc0000;
                    r[2].ud[0] = 0x1dc2890;
                    r[3].ud[0] = sx(call.sp() + 0xd0);
                    lq(call.ram, r[2].uw[0], &r[2]);
                    sq(call.ram, r[3].uw[0], &r[2]);
                    r[1].ud[0] = 0x1ea0000;
                    r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
                    r[2].ud[0] = 0x1dc0000;
                    r[5].ud[0] = 0x1dc3390;
                    if (call.callGuest(8, 0x128700, 0x1dbc418)) // CFrame::SearchFrame
                        return;
                L1dbc418:
                    if (r[2].ud[0] != 0)
                    {
                        r[4] = r[2];
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        r[6].ud[0] = sx(call.sp() + 0xd0);
                        if (call.callGuest(8, 0x128d60, 0x1dbc434)) // CFrame::GetWorldPosition
                            return;
                    }
                L1dbc434:
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = btActStatus(call.ram).tipX;
                    f[0] = word(call, call.sp() + 0xc0);
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    word(call, call.sp() + 0xb0) = f[0];
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = btActStatus(call.ram).tipY;
                    f[0] = word(call, call.sp() + 0xc4);
                    f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                    r[2].ud[0] = 0x40a00000;
                    f[0] = r[2].uw[0];
                    f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                    r[16].ud[0] = sx(call.sp() + 0xb4);
                    word(call, r[16].uw[0]) = f[0];
                    r[1].ud[0] = 0x1dc0000;
                    f[1] = btActStatus(call.ram).tipZ;
                    f[0] = word(call, call.sp() + 0xc8);
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    r[17].ud[0] = sx(call.sp() + 0xb8);
                    word(call, r[17].uw[0]) = f[0];
                    r[4].ud[0] = sx(call.sp() + 0xb0);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x121648, 0x1dbc498)) // sceVu0Normalize
                        return;
                L1dbc498:
                    r[3].ud[0] = 0x40900000;
                    f[1] = r[3].uw[0];
                    f[0] = word(call, call.sp() + 0xb0);
                    f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                    word(call, call.sp() + 0xb0) = f[0];
                    f[0] = word(call, r[16].uw[0]);
                    f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                    word(call, r[16].uw[0]) = f[0];
                    f[0] = word(call, r[17].uw[0]);
                    f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                    word(call, r[17].uw[0]) = f[0];
                    r[1].ud[0] = 0x1ec0000;
                    r[4].ud[0] = sx(activeItem(call.ram).modelHandle);
                    r[3].ud[0] = sx(0xffffffff);
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                        r[1].ud[0] = 0x1ec0000;
                        r[2].ud[0] = sx(activeItem(call.ram).selectedSlot);
                        r[3].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = 0x1ec0000;
                        r[2].ud[0] = 0x1ec7884;
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[1].ud[0] = 0x1ec0000;
                        r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                        r[5].ud[0] = sx(word(call, r[2].uw[0]));
                        r[6].ud[0] = sx(call.sp() + 0xc0);
                        r[7].ud[0] = sx(call.sp() + 0xb0);
                        if (call.callGuest(8, 0x1d49c0, 0x1dbc50c)) // CMainItemModel::SetThrowModel
                            return;
                    }
                L1dbc50c:
                    r[1].ud[0] = 0x1eb0000;
                    r[3].ud[0] = sx(bombInfo(call.ram).throwStep);
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    r[1].ud[0] = 0x1eb0000;
                    bombInfo(call.ram).throwStep = r[3].uw[0];
                }
            L1dbc520:
                r[3].ud[0] = 0x1b;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
            }
            r[1].ud[0] = 0x1eb0000;
            r[4].ud[0] = sx(bombInfo(call.ram).throwStep);
            r[3].ud[0] = 2;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = 0x1b;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = r[3].uw[0];
                r[1].ud[0] = 0x1ea0000;
                r[3].ud[0] = sx(charaMain(call.ram).keyData);
                f[0] = word(call, r[3].uw[0] + 0x1b4);
                f[1] = bozo::ps2f::fromInt(f[0]);
                r[1].ud[0] = 0x1ea0000;
                f[2] = charaMain(call.ram).motionFrame;
                r[3].ud[0] = 0x40000000;
                f[0] = r[3].uw[0];
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                {
                    const bool c = bozo::ps2f::lt(f[2], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbc5dc;
                }
                {
                    const bool c = bozo::ps2f::le(f[2], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbc5dc;
                }
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = 0;
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).padOn = static_cast<uint16_t>(r[3].uw[0]);
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).effectState = 0;
                world().dunBattleTold = r[3].uw[0];
                r[3].ud[0] = sx(world().dunTarget);
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = 0x12;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[3].uw[0];
                }
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackProtect = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).motion = 0;
            }
        }
    L1dbc5dc:
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0xe0, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbbee0, 0x1dbbf08, 0x1dbbf44, 0x1dbbf5c, 0x1dbbf70, 0x1dbbf88, 0x1dbbf94, 0x1dbbfa0,
                            0x1dbbfb0, 0x1dbbfc0, 0x1dbbfd4, 0x1dbbfe4, 0x1dbbff4, 0x1dbc000, 0x1dbc010, 0x1dbc01c,
                            0x1dbc02c, 0x1dbc038, 0x1dbc048, 0x1dbc058, 0x1dbc06c, 0x1dbc07c, 0x1dbc08c, 0x1dbc098,
                            0x1dbc0a8, 0x1dbc0b4, 0x1dbc0e0, 0x1dbc12c, 0x1dbc14c, 0x1dbc15c, 0x1dbc178, 0x1dbc23c,
                            0x1dbc2c0, 0x1dbc2f8, 0x1dbc30c, 0x1dbc320, 0x1dbc344, 0x1dbc358, 0x1dbc3a0, 0x1dbc3e0,
                            0x1dbc418, 0x1dbc434, 0x1dbc498, 0x1dbc50c);

    // void BattleActionPlay_Ruby(CCharacter *, int): Ruby's attack: her magic charged and shot (dunRubyShot).
    DC_OVERLAY_ROUTINE(dun, 0x1dbd350, "BattleActionPlay_Ruby__FP10CCharacteri", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dbd3a4: goto L1dbd3a4;
        case 0x1dbd444: goto L1dbd444;
        case 0x1dbd46c: goto L1dbd46c;
        case 0x1dbd480: goto L1dbd480;
        case 0x1dbd4cc: goto L1dbd4cc;
        case 0x1dbd4e4: goto L1dbd4e4;
        case 0x1dbd4f8: goto L1dbd4f8;
        case 0x1dbd50c: goto L1dbd50c;
        case 0x1dbd584: goto L1dbd584;
        case 0x1dbd5ac: goto L1dbd5ac;
        case 0x1dbd5c0: goto L1dbd5c0;
        case 0x1dbd60c: goto L1dbd60c;
        case 0x1dbd624: goto L1dbd624;
        case 0x1dbd638: goto L1dbd638;
        case 0x1dbd64c: goto L1dbd64c;
        case 0x1dbd6e8: goto L1dbd6e8;
        case 0x1dbd71c: goto L1dbd71c;
        case 0x1dbd7cc: goto L1dbd7cc;
        case 0x1dbd87c: goto L1dbd87c;
        case 0x1dbd8d4: goto L1dbd8d4;
        case 0x1dbd8ec: goto L1dbd8ec;
        case 0x1dbd904: goto L1dbd904;
        case 0x1dbd918: goto L1dbd918;
        case 0x1dbd92c: goto L1dbd92c;
        case 0x1dbd97c: goto L1dbd97c;
        case 0x1dbd994: goto L1dbd994;
        case 0x1dbd9ac: goto L1dbd9ac;
        case 0x1dbd9c0: goto L1dbd9c0;
        case 0x1dbd9d4: goto L1dbd9d4;
        case 0x1dbda20: goto L1dbda20;
        case 0x1dbda6c: goto L1dbda6c;
        case 0x1dbda84: goto L1dbda84;
        case 0x1dbda98: goto L1dbda98;
        case 0x1dbdaac: goto L1dbdaac;
        default: break;
        }
        call.open(0x90, saves);
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        f[20] = DC_FIELD(CCharacter, motionFrame, call.ram, r[4].uw[0]);
        r[3].ud[0] = sx(world().nowWeaponHave);
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[3].uw[0])));
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xb;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = sx(world().dunActionButton);
            if (call.callGuest(8, 0x12b810, 0x1dbd3a4)) // CGamePad::On
                return;
        L1dbd3a4:
            if (r[2].ud[0] == 0)
            {
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = r[3].uw[0];
            }
            r[3].ud[0] = 0xb;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[3].ud[0] = sx(0xffffffff);
            w.dunRubyShot = r[3].uw[0];
            if (r[17].ud[0] == 0)
            {
                r[3].ud[0] = 0x42fc0000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbd480;
                }
                f[0] = gpWord(call, -0x7b1c);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbd480;
                }
                r[1].ud[0] = 0x1dc0000;
                r[3].ud[0] = sx(btActStatus(call.ram).buttonReleased);
                if (r[3].ud[0] == 0)
                {
                    r[2].ud[0] = 0xe;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[2].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackKind = r[2].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackScale = 0;
                    r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[18].uw[0]));
                    r[2].ud[0] = 0x1dc0000;
                    r[5].ud[0] = 0x1dc3390;
                    if (call.callGuest(8, 0x128700, 0x1dbd444)) // CFrame::SearchFrame
                        return;
                L1dbd444:
                    r[4].ud[0] = sx(world().dunShotEffect);
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    r[6].ud[0] = sx(call.sp() + 0x60);
                    r[7].ud[0] = 3;
                    r[8] = r[16];
                    r[9] = {};
                    r[10] = r[2];
                    r[11] = {};
                    if (call.callGuest(8, 0x1add60, 0x1dbd46c)) // CSHOT_EFFECT::Set
                        return;
                L1dbd46c:
                    w.dunRubyShot = r[2].uw[0];
                    r[4].ud[0] = sx(world().dunShotEffect);
                    r[5].ud[0] = 1;
                    if (call.callGuest(8, 0x1add20, 0x1dbd480)) // CSHOT_EFFECT::SetLoop
                        return;
                }
            L1dbd480:
                r[3].ud[0] = 0x43000000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbd64c;
                }
                f[0] = gpWord(call, -0x7b18);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbd64c;
                }
                r[2].ud[0] = 0x3f800000;
                f[12] = r[2].uw[0];
                r[4] = r[18];
                r[5] = r[17];
                r[6] = {};
                if (call.callGuest(8, 0x1dbcf80, 0x1dbd4cc)) // BattleActionShotRuby
                    return;
            L1dbd4cc:
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).sinceAttack = 0;
                f[12] = gpWord(call, -0x7c24);
                r[4] = {};
                if (call.callGuest(8, 0x1db9b30, 0x1dbd4e4)) // SwordDmgCheck1
                    return;
            L1dbd4e4:
                r[4].ud[0] = 0x190;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbd4f8)) // SndSePlay
                    return;
            L1dbd4f8:
                r[4].ud[0] = 0x1a4;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbd50c)) // SndSePlay
                    return;
            L1dbd50c:
            }
            else
            {
                r[3].ud[0] = 0x42fc0000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbd5c0;
                }
                f[0] = gpWord(call, -0x7b1c);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbd5c0;
                }
                r[1].ud[0] = 0x1dc0000;
                r[3].ud[0] = sx(btActStatus(call.ram).buttonReleased);
                if (r[3].ud[0] == 0)
                {
                    r[2].ud[0] = 0xe;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[2].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackKind = r[2].uw[0];
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).attackScale = 0;
                    r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[18].uw[0]));
                    r[2].ud[0] = 0x1dc0000;
                    r[5].ud[0] = 0x1dc3390;
                    if (call.callGuest(8, 0x128700, 0x1dbd584)) // CFrame::SearchFrame
                        return;
                L1dbd584:
                    r[4].ud[0] = sx(world().dunShotEffect);
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    r[6].ud[0] = sx(call.sp() + 0x80);
                    r[7].ud[0] = 3;
                    r[8] = r[16];
                    r[9] = {};
                    r[10] = r[2];
                    r[11] = {};
                    if (call.callGuest(8, 0x1add60, 0x1dbd5ac)) // CSHOT_EFFECT::Set
                        return;
                L1dbd5ac:
                    w.dunRubyShot = r[2].uw[0];
                    r[4].ud[0] = sx(world().dunShotEffect);
                    r[5].ud[0] = 1;
                    if (call.callGuest(8, 0x1add20, 0x1dbd5c0)) // CSHOT_EFFECT::SetLoop
                        return;
                }
            L1dbd5c0:
                r[3].ud[0] = 0x43000000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbd64c;
                }
                f[0] = gpWord(call, -0x7b18);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbd64c;
                }
                r[2].ud[0] = 0x3f800000;
                f[12] = r[2].uw[0];
                r[4] = r[18];
                r[5] = r[17];
                r[6] = {};
                if (call.callGuest(8, 0x1dbcf80, 0x1dbd60c)) // BattleActionShotRuby
                    return;
            L1dbd60c:
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).sinceAttack = 0;
                f[12] = gpWord(call, -0x7c24);
                r[4] = {};
                if (call.callGuest(8, 0x1db9b30, 0x1dbd624)) // SwordDmgCheck1
                    return;
            L1dbd624:
                r[4].ud[0] = 0x190;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbd638)) // SndSePlay
                    return;
            L1dbd638:
                r[4].ud[0] = 0x1a4;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbd64c)) // SndSePlay
                    return;
            }
        L1dbd64c:
            r[3].ud[0] = sx(DC_FIELD(CCharacter, keyData, call.ram, r[18].uw[0]));
            f[0] = word(call, r[3].uw[0] + 0xb4);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbd6c0;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbd6c0;
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).effectState = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = 0;
            r[3].ud[0] = sx(world().dunTarget);
            if (r[3].ud[0] != 0)
            {
                if (r[17].ud[0] == 0)
                {
                    r[3].ud[0] = 0x12;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[3].uw[0];
                }
            }
        }
    L1dbd6c0:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xe;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = sx(world().dunActionButton);
            if (call.callGuest(8, 0x12b810, 0x1dbd6e8)) // CGamePad::On
                return;
        L1dbd6e8:
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = r[2].uw[0];
            }
            r[2].ud[0] = 0xe;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[2].uw[0];
            r[4].ud[0] = 0x193;
            r[5].ud[0] = 5;
            r[6] = {};
            if (call.callGuest(8, 0x15af20, 0x1dbd71c)) // SndSeSeqPlayStop
                return;
        L1dbd71c:
            r[1].ud[0] = 0x1dc0000;
            f[1] = btActStatus(call.ram).attackScale;
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[1] = bozo::fadd(call.ctx, f[1], f[0]);
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackScale = f[1];
            r[3].ud[0] = 0x42700000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbd760;
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackScale = r[3].uw[0];
        L1dbd760:
            r[1].ud[0] = 0x1dc0000;
            f[1] = btActStatus(call.ram).attackScale;
            r[3].ud[0] = 0x42680000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbd7cc;
            }
            r[3].ud[0] = 0x426a0000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbd7cc;
            }
            r[2].ud[0] = 0x41700000;
            f[12] = r[2].uw[0];
            r[2].ud[0] = 0x42f40000;
            f[15] = r[2].uw[0];
            r[2].ud[0] = 0x43500000;
            f[16] = r[2].uw[0];
            r[2].ud[0] = 0x3f800000;
            f[13] = r[2].uw[0];
            f[14] = 0;
            if (call.callGuest(8, 0x1dc1000, 0x1dbd7cc)) // setUnitAmbientAnime
                return;
        L1dbd7cc:
            r[1].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(btActStatus(call.ram).buttonReleased);
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0x10;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = 0;
            }
        }
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0x10;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = r[3].uw[0];
            r[1].ud[0] = 0x1dc0000;
            f[1] = btActStatus(call.ram).attackScale;
            r[3].ud[0] = 0x42700000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbd9dc;
            }
            r[3].ud[0] = 0x43580000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbd884;
            }
            f[0] = gpWord(call, -0x7b14);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbd884;
            }
            r[5].ud[0] = sx(w.dunRubyShot);
            r[3].ud[0] = sx(0xffffffff);
            if (r[5].ud[0] != r[3].ud[0])
            {
                r[4].ud[0] = sx(world().dunShotEffect);
                if (call.callGuest(8, 0x1acc10, 0x1dbd87c)) // CSHOT_EFFECT::OffEffect
                    return;
            L1dbd87c:
                r[3].ud[0] = sx(0xffffffff);
                w.dunRubyShot = r[3].uw[0];
            }
        L1dbd884:
            if (r[17].ud[0] == 0)
            {
                r[3].ud[0] = 0x43580000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbdaac;
                }
                f[0] = gpWord(call, -0x7b10);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbdaac;
                }
                r[4] = r[18];
                r[5] = r[17];
                f[12] = gpWord(call, -0x7d24);
                r[6] = {};
                if (call.callGuest(8, 0x1dbcf80, 0x1dbd8d4)) // BattleActionShotRuby
                    return;
            L1dbd8d4:
                r[4] = r[18];
                r[5] = r[17];
                f[12] = gpWord(call, -0x7d24);
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x1dbcf80, 0x1dbd8ec)) // BattleActionShotRuby
                    return;
            L1dbd8ec:
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).sinceAttack = 0;
                f[12] = gpWord(call, -0x7b7c);
                r[4] = {};
                if (call.callGuest(8, 0x1db9b30, 0x1dbd904)) // SwordDmgCheck1
                    return;
            L1dbd904:
                r[4].ud[0] = 0x190;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbd918)) // SndSePlay
                    return;
            L1dbd918:
                r[4].ud[0] = 0x1a6;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbd92c)) // SndSePlay
                    return;
            L1dbd92c:
            }
            else
            {
                r[3].ud[0] = 0x43580000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbdaac;
                }
                f[0] = gpWord(call, -0x7b0c);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbdaac;
                }
                r[4] = r[18];
                r[5] = r[17];
                f[12] = gpWord(call, -0x7d24);
                r[6] = {};
                if (call.callGuest(8, 0x1dbcf80, 0x1dbd97c)) // BattleActionShotRuby
                    return;
            L1dbd97c:
                r[4] = r[18];
                r[5] = r[17];
                f[12] = gpWord(call, -0x7d24);
                r[6].ud[0] = 1;
                if (call.callGuest(8, 0x1dbcf80, 0x1dbd994)) // BattleActionShotRuby
                    return;
            L1dbd994:
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).sinceAttack = 0;
                f[12] = gpWord(call, -0x7b7c);
                r[4] = {};
                if (call.callGuest(8, 0x1db9b30, 0x1dbd9ac)) // SwordDmgCheck1
                    return;
            L1dbd9ac:
                r[4].ud[0] = 0x190;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbd9c0)) // SndSePlay
                    return;
            L1dbd9c0:
                r[4].ud[0] = 0x1a6;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbd9d4)) // SndSePlay
                    return;
            L1dbd9d4:
                goto L1dbdaac;
            L1dbd9dc:
                f[0] = gpWord(call, -0x7b08);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbda28;
                }
                f[0] = gpWord(call, -0x7b14);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbda28;
                }
                r[5].ud[0] = sx(w.dunRubyShot);
                r[3].ud[0] = sx(0xffffffff);
                if (r[5].ud[0] != r[3].ud[0])
                {
                    r[4].ud[0] = sx(world().dunShotEffect);
                    if (call.callGuest(8, 0x1acc10, 0x1dbda20)) // CSHOT_EFFECT::OffEffect
                        return;
                L1dbda20:
                    r[3].ud[0] = sx(0xffffffff);
                    w.dunRubyShot = r[3].uw[0];
                }
            L1dbda28:
                f[0] = gpWord(call, -0x7b08);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dbdaac;
                }
                f[0] = gpWord(call, -0x7b04);
                {
                    const bool c = bozo::ps2f::lt(f[20], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dbdaac;
                }
                r[2].ud[0] = 0x3fc00000;
                f[12] = r[2].uw[0];
                r[4] = r[18];
                r[5] = r[17];
                r[6] = {};
                if (call.callGuest(8, 0x1dbcf80, 0x1dbda6c)) // BattleActionShotRuby
                    return;
            L1dbda6c:
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).sinceAttack = 0;
                f[12] = gpWord(call, -0x7cf8);
                r[4] = {};
                if (call.callGuest(8, 0x1db9b30, 0x1dbda84)) // SwordDmgCheck1
                    return;
            L1dbda84:
                r[4].ud[0] = 0x190;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbda98)) // SndSePlay
                    return;
            L1dbda98:
                r[4].ud[0] = 0x1a6;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbdaac)) // SndSePlay
                    return;
            }
        L1dbdaac:
            r[3].ud[0] = sx(DC_FIELD(CCharacter, keyData, call.ram, r[18].uw[0]));
            f[0] = word(call, r[3].uw[0] + 0x104);
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1dbdb20;
            }
            {
                const bool c = bozo::ps2f::le(f[20], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1dbdb20;
            }
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).effectState = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).motion = 0;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).attackRunning = 0;
            r[3].ud[0] = sx(world().dunTarget);
            if (r[3].ud[0] != 0)
            {
                if (r[17].ud[0] == 0)
                {
                    r[3].ud[0] = 0x12;
                    r[1].ud[0] = 0x1dc0000;
                    btActStatus(call.ram).motion = r[3].uw[0];
                }
            }
        }
    L1dbdb20:
        f[20] = word(call, call.sp());
        call.close(0x90, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbd350, 0x1dbd3a4, 0x1dbd444, 0x1dbd46c, 0x1dbd480, 0x1dbd4cc, 0x1dbd4e4, 0x1dbd4f8,
                            0x1dbd50c, 0x1dbd584, 0x1dbd5ac, 0x1dbd5c0, 0x1dbd60c, 0x1dbd624, 0x1dbd638, 0x1dbd64c,
                            0x1dbd6e8, 0x1dbd71c, 0x1dbd7cc, 0x1dbd87c, 0x1dbd8d4, 0x1dbd8ec, 0x1dbd904, 0x1dbd918,
                            0x1dbd92c, 0x1dbd97c, 0x1dbd994, 0x1dbd9ac, 0x1dbd9c0, 0x1dbd9d4, 0x1dbda20, 0x1dbda6c,
                            0x1dbda84, 0x1dbda98, 0x1dbdaac);

    // void LoadWeapon2(uint *, uint *, uint *, int, int): the dungeon's weapon model loaded.
    DC_OVERLAY_ROUTINE(dun, 0x1db9840, "LoadWeapon2__FPUiPUiPUiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1db98c4: goto L1db98c4;
        case 0x1db98d8: goto L1db98d8;
        case 0x1db98e8: goto L1db98e8;
        case 0x1db98f8: goto L1db98f8;
        case 0x1db9920: goto L1db9920;
        case 0x1db9930: goto L1db9930;
        case 0x1db9964: goto L1db9964;
        case 0x1db997c: goto L1db997c;
        case 0x1db998c: goto L1db998c;
        case 0x1db99c0: goto L1db99c0;
        case 0x1db9a10: goto L1db9a10;
        case 0x1db9a20: goto L1db9a20;
        case 0x1db9a54: goto L1db9a54;
        case 0x1db9a6c: goto L1db9a6c;
        case 0x1db9af8: goto L1db9af8;
        default: break;
        }
        call.open(0x120, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc27b0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = loadWeapon2Table(call.ram).dword10;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc27d0;
        r[4].ud[0] = sx(call.sp() + 0x80);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = dunCharaFirstWeapon(call.ram).chara4And5;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[16].ud[0] = sx(r[7].uw[0] << 2);
        if (r[8].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0x1d;
            if (call.callGuest(8, 0x133700, 0x1db98c4)) // CTextureManager::DeleteTextureBlock
                return;
        L1db98c4:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0x10;
            if (call.callGuest(8, 0x133700, 0x1db98d8)) // CTextureManager::DeleteTextureBlock
                return;
        L1db98d8:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x1337f0, 0x1db98e8)) // CTextureManager::CleanUpBuffer
                return;
        L1db98e8:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x133a60, 0x1db98f8)) // CTextureManager::CleanUpTextureList
                return;
        L1db98f8:
            r[1].ud[0] = 0x1f00000;
            weaponModelBuffer(call.ram).used = 0;
            r[1].ud[0] = 0x1f00000;
            wEffectModelBuffer(call.ram).used = 0;
        }
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6] = r[17];
        r[7] = {};
        if (call.callGuest(8, 0x1b7250, 0x1db9920)) // BtGetWeaponNamePath2
            return;
    L1db9920:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea63e0;
        if (call.callGuest(8, 0x1399d0, 0x1db9930)) // CCharacter::Initialize
            return;
    L1db9930:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea63e0;
        r[5] = r[20];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[2].ud[0] = 0x1f00000;
        r[7].ud[0] = 0x1f06670;
        r[8].ud[0] = 0x1d;
        r[2].ud[0] = 0x1f00000;
        r[9].ud[0] = 0x1f06670;
        r[10].ud[0] = 1;
        r[11] = {};
        if (call.callGuest(8, 0x139890, 0x1db9964)) // CCharacter::LoadPackData3
            return;
    L1db9964:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6] = r[17];
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x1b7250, 0x1db997c)) // BtGetWeaponNamePath2
            return;
    L1db997c:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea5230;
        if (call.callGuest(8, 0x1399d0, 0x1db998c)) // CCharacter::Initialize
            return;
    L1db998c:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea5230;
        r[5] = r[19];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[2].ud[0] = 0x1f00000;
        r[7].ud[0] = 0x1f06670;
        r[8].ud[0] = 0x1d;
        r[2].ud[0] = 0x1f00000;
        r[9].ud[0] = 0x1f06670;
        r[10].ud[0] = 1;
        r[11] = {};
        if (call.callGuest(8, 0x139890, 0x1db99c0)) // CCharacter::LoadPackData3
            return;
    L1db99c0:
        r[5].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[5].uw[0])));
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x450c)));
        r[2].ud[0] = sx(r[16].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x80));
        r[7].ud[0] = sx(r[7].uw[0] - r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6] = r[17];
        if (call.callGuest(8, 0x1b7250, 0x1db9a10)) // BtGetWeaponNamePath2
            return;
    L1db9a10:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea4080;
        if (call.callGuest(8, 0x1399d0, 0x1db9a20)) // CCharacter::Initialize
            return;
    L1db9a20:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea4080;
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[2].ud[0] = 0x1f00000;
        r[7].ud[0] = 0x1f06670;
        r[8].ud[0] = 0x1d;
        r[2].ud[0] = 0x1f00000;
        r[9].ud[0] = 0x1f06670;
        r[10].ud[0] = 1;
        r[11] = {};
        if (call.callGuest(8, 0x139890, 0x1db9a54)) // CCharacter::LoadPackData3
            return;
    L1db9a54:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = 0x1ea4080;
        r[5] = r[17];
        r[6].ud[0] = sx(w.dunWeaponFlag);
        if (call.callGuest(8, 0x1db9660, 0x1db9a6c)) // EquipWeaponFrame
            return;
    L1db9a6c:
        r[1].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(weaponModelBuffer(call.ram).used);
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[1].ud[0] = 0x1f00000;
        r[2].ud[0] = sx(weaponModelBuffer(call.ram).base);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x30000;
        r[3].ud[0] = r[2].ud[0] | 0x3450;
        r[1].ud[0] = 0x1f00000;
        r[2].ud[0] = sx(charaModelBuffer(call.ram).used);
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[1].ud[0] = 0x1f00000;
        wEffectModelBuffer(call.ram).base = r[4].uw[0];
        r[1].ud[0] = 0x1f00000;
        wEffectModelBuffer(call.ram).size = r[2].uw[0];
        r[1].ud[0] = 0x1f00000;
        wEffectModelBuffer(call.ram).used = 0;
        r[5].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[5].uw[0])));
        r[2].ud[0] = sx(r[4].uw[0] + r[5].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[2].uw[0] + 0x450c);
        r[4].ud[0] = sx(world().dunPlayerChara);
        if (call.callGuest(8, 0x20cf30, 0x1db9af8)) // MenuWeaponSpSet
            return;
    L1db9af8:
        r[3].ud[0] = 0x42c80000;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).gauge = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).ozumondPending = 0;
        call.close(0x120, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db9840, 0x1db98c4, 0x1db98d8, 0x1db98e8, 0x1db98f8, 0x1db9920, 0x1db9930, 0x1db9964,
                            0x1db997c, 0x1db998c, 0x1db99c0, 0x1db9a10, 0x1db9a20, 0x1db9a54, 0x1db9a6c, 0x1db9af8);

    // void SwordDmgCheck1(float, int): the sword's damage checked against the monsters.
    DC_OVERLAY_ROUTINE(dun, 0x1db9b30, "SwordDmgCheck1__Ffi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1db9b94: goto L1db9b94;
        case 0x1db9ba4: goto L1db9ba4;
        case 0x1db9bb0: goto L1db9bb0;
        case 0x1db9bc4: goto L1db9bc4;
        case 0x1db9c08: goto L1db9c08;
        case 0x1db9c3c: goto L1db9c3c;
        case 0x1db9c4c: goto L1db9c4c;
        case 0x1db9c90: goto L1db9c90;
        case 0x1db9ca8: goto L1db9ca8;
        case 0x1db9cc4: goto L1db9cc4;
        case 0x1db9cfc: goto L1db9cfc;
        case 0x1db9d24: goto L1db9d24;
        case 0x1db9d90: goto L1db9d90;
        default: break;
        }
        call.open(0x80, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        f[22] = f[12];
        r[16] = r[4];
        r[6].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[6].uw[0])));
        r[2].ud[0] = sx(r[4].uw[0] + r[6].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[6].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] + 0x450c);
        f[20] = word(call, r[2].uw[0] + 0x451c);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4518)));
        if (call.callGuest(8, 0x1103f0, 0x1db9b94)) // litodp
            return;
    L1db9b94:
        r[4].ud[0] = dword(call, call.gpRelative(-0x7fd8));
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x1db9ba4)) // dpmul
            return;
    L1db9ba4:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1db9bb0)) // dptofp
            return;
    L1db9bb0:
        f[21] = f[0];
        f[12] = f[22];
        r[4] = r[16];
        if (call.callGuest(8, 0x1b5d90, 0x1db9bc4)) // BattleSubWeaponDmg
            return;
    L1db9bc4:
        r[16] = r[2];
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[17].uw[0])));
        r[3].ud[0] = 0x110;
        if (r[4].ud[0] == r[3].ud[0])
        {
            f[0] = DC_FIELD(WeaponHave, word10, call.ram, r[17].uw[0]);
            {
                const bool c = bozo::ps2f::le(f[0], f[21]);
                call.leaveCondition(c);
                if (!c)
                    goto L1db9c4c;
            }
            {
                const bool c = bozo::ps2f::lt(f[20], f[21]);
                call.leaveCondition(c);
                if (c)
                    goto L1db9c4c;
            }
            r[4].ud[0] = sx(world().nowWeaponHave);
            if (call.callGuest(8, 0x225aa0, 0x1db9c08)) // SetWeaponAttachStatus
                return;
        L1db9c08:
            r[2].ud[0] = 0xb8;
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).messageId = r[2].uw[0];
            r[2].ud[0] = 0xf0;
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).framesLeft = r[2].uw[0];
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).altWindow = 0;
            r[4].ud[0] = 0x6f;
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1db9c3c)) // SndSePlay
                return;
        L1db9c3c:
            r[4].ud[0] = sx(world().dunPlayerChara);
            r[5] = r[17];
            if (call.callGuest(8, 0x20cf30, 0x1db9c4c)) // MenuWeaponSpSet
                return;
        }
    L1db9c4c:
        if (r[16].ud[0] != 0)
        {
            r[2].ud[0] = 0x1dc0000;
            r[2].ud[0] = 0x1dc27f0;
            r[3].ud[0] = sx(call.sp() + 0x40);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[2].ud[0] = 0x1dc0000;
            r[2].ud[0] = 0x1dc2800;
            r[3].ud[0] = sx(call.sp() + 0x50);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[2].ud[0] = 0x1ea0000;
            r[5].ud[0] = 0x1ea1d30;
            if (call.callGuest(8, 0x121830, 0x1db9c90)) // sceVu0CopyVector
                return;
        L1db9c90:
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
            r[2].ud[0] = 0x1dc0000;
            r[5].ud[0] = 0x1dc30e0;
            if (call.callGuest(8, 0x128700, 0x1db9ca8)) // CFrame::SearchFrame
                return;
        L1db9ca8:
            r[4] = r[2];
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[6].ud[0] = sx(call.sp() + 0x50);
                if (call.callGuest(8, 0x128d60, 0x1db9cc4)) // CFrame::GetWorldPosition
                    return;
            L1db9cc4:
                r[2].ud[0] = 0x3fc00000;
                f[12] = r[2].uw[0];
                r[2].ud[0] = 0x1ec0000;
                r[4].ud[0] = 0x1ebdae0;
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[6].ud[0] = sx(call.sp() + 0x40);
                r[7].ud[0] = 4;
                f[13] = gpWord(call, -0x7bec);
                f[14] = f[13];
                f[15] = gpWord(call, -0x7d70);
                r[8].ud[0] = 0x20;
                f[16] = word(call, call.sp() + 0x74);
                if (call.callGuest(8, 0x1b2e90, 0x1db9cfc)) // CHitMark::Set
                    return;
            }
        L1db9cfc:
            r[3].ud[0] = 1;
            if (r[16].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = sx(world().dunStatus);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = 0x1ea63e0;
                r[6].ud[0] = sx(w.dunWeaponFlag);
                if (call.callGuest(8, 0x1db9660, 0x1db9d24)) // EquipWeaponFrame
                    return;
            L1db9d24:
                r[3].ud[0] = sx(world().dunStatus);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                r[3].ud[0] = 5;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[4].ud[0] = r[4].ud[0] << 56;
                    r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
                    r[3].ud[0] = 3;
                    if (r[4].ud[0] != r[3].ud[0])
                        goto L1db9d68;
                }
                r[3].ud[0] = 0x1e90000;
                r[3].ud[0] = 0x1e97bc0;
                world().dunShotEffect = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).weaponEffectKind = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = 0;
            }
        L1db9d68:
            r[3].ud[0] = 2;
            if (r[16].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = sx(world().dunStatus);
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = 0x1ea5230;
                r[6].ud[0] = sx(w.dunWeaponFlag);
                if (call.callGuest(8, 0x1db9660, 0x1db9d90)) // EquipWeaponFrame
                    return;
            L1db9d90:
                r[3].ud[0] = sx(world().dunStatus);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                r[3].ud[0] = 5;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[4].ud[0] = r[4].ud[0] << 56;
                    r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
                    r[3].ud[0] = 3;
                    if (r[4].ud[0] != r[3].ud[0])
                        goto L1db9dd4;
                }
                r[3].ud[0] = 0x1e90000;
                r[3].ud[0] = 0x1e97bc0;
                world().dunShotEffect = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).weaponEffectKind = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = 0;
            }
        }
    L1db9dd4:
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x80, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db9b30, 0x1db9b94, 0x1db9ba4, 0x1db9bb0, 0x1db9bc4, 0x1db9c08, 0x1db9c3c, 0x1db9c4c,
                            0x1db9c90, 0x1db9ca8, 0x1db9cc4, 0x1db9cfc, 0x1db9d24, 0x1db9d90);

    // void BattleActionOn_Jinn(): the Jinn character's action started.
    DC_OVERLAY_ROUTINE(dun, 0x1dbc8a0, "BattleActionOn_Jinn__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dbc8c8: goto L1dbc8c8;
        case 0x1dbc91c: goto L1dbc91c;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = 0x1dc0000;
            f[12] = btActStatus(call.ram).gauge;
            if (call.callGuest(8, 0x1110b0, 0x1dbc8c8)) // fptosi
                return;
        L1dbc8c8:
            r[3].ud[0] = 0x64;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackScale = 0;
                r[2].ud[0] = 0xb;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[2].uw[0];
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = r[2].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = 0;
                w.dunBattleTold = r[2].uw[0];
                r[4].ud[0] = 0x190;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dbc91c)) // SndSePlay
                    return;
            }
        }
    L1dbc91c:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbc8a0, 0x1dbc8c8, 0x1dbc91c);

    // void BattleActionOn_Ruby(): Ruby's action started.
    DC_OVERLAY_ROUTINE(dun, 0x1dbcf00, "BattleActionOn_Ruby__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dbcf28: goto L1dbcf28;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = 0x1dc0000;
            f[12] = btActStatus(call.ram).gauge;
            if (call.callGuest(8, 0x1110b0, 0x1dbcf28)) // fptosi
                return;
        L1dbcf28:
            r[3].ud[0] = 0x64;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).buttonReleased = 0;
                r[3].ud[0] = 0xb;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = r[3].uw[0];
                r[3].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackRunning = r[3].uw[0];
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).gauge = 0;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackScale = 0;
                w.dunBattleTold = r[3].uw[0];
            }
        }
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbcf00, 0x1dbcf28);

    // void EquipWeaponFrame(CCharacter *, int, int): the weapon put on the character's frame, its colour set.
    DC_OVERLAY_ROUTINE(dun, 0x1db9660, "EquipWeaponFrame__FP10CCharacterii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1db969c: goto L1db969c;
        case 0x1db96c0: goto L1db96c0;
        case 0x1db96dc: goto L1db96dc;
        case 0x1db9708: goto L1db9708;
        case 0x1db972c: goto L1db972c;
        case 0x1db9740: goto L1db9740;
        case 0x1db9754: goto L1db9754;
        case 0x1db9760: goto L1db9760;
        case 0x1db9824: goto L1db9824;
        case 0x1db982c: goto L1db982c;
        default: break;
        }
        call.open(0x20, saves);
        w.dunPlayerChara = r[4].uw[0];
        if (r[6].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[1].ud[0] = 0x1ea0000;
                r[4].ud[0] = sx(charaHand(call.ram).rootFrame);
                r[2].ud[0] = 0x1dc0000;
                r[5].ud[0] = 0x1dc30d8;
                if (call.callGuest(8, 0x128700, 0x1db969c)) // CFrame::SearchFrame
                    return;
            L1db969c:
                r[16] = r[2];
                goto L1db96c4;
            }
        }
        r[1].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = 0x1dc30e0;
        if (call.callGuest(8, 0x128700, 0x1db96c0)) // CFrame::SearchFrame
            return;
    L1db96c0:
        r[16] = r[2];
    L1db96c4:
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = 0x1dc30f0;
            if (call.callGuest(8, 0x104698, 0x1db96dc)) // printf
                return;
        L1db96dc:
        }
        else
        {
            f[12] = 0;
            f[13] = f[12];
            f[14] = f[12];
            r[4].ud[0] = sx(w.dunPlayerChara);
            r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x18));
            if (call.callGuest(8, r[25].uw[0], 0x1db9708))
                return;
        L1db9708:
            f[12] = 0;
            f[13] = f[12];
            f[14] = f[12];
            r[4].ud[0] = sx(w.dunPlayerChara);
            r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x30));
            if (call.callGuest(8, r[25].uw[0], 0x1db972c))
                return;
        L1db972c:
            r[2].ud[0] = sx(w.dunPlayerChara);
            r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
            r[5] = r[16];
            if (call.callGuest(8, 0x128180, 0x1db9740)) // CFrame::SetReference
                return;
        L1db9740:
            r[4].ud[0] = sx(w.dunPlayerChara);
            r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
            if (call.callGuest(8, r[25].uw[0], 0x1db9754))
                return;
        L1db9754:
            r[4] = {};
            goto L1db9778;
        L1db9760:
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = 0x1e60000;
            r[2].ud[0] = 0x1e593d0;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1db9778:
            r[2].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1db9760))
                    return;
                goto L1db9760;
            }
            r[2].ud[0] = 0x40;
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).colorR2 = static_cast<uint8_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).colorR = static_cast<uint8_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).colorG2 = static_cast<uint8_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).colorG = static_cast<uint8_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).colorB2 = static_cast<uint8_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).colorB = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = 6;
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).glowR2 = static_cast<uint8_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).glowR = static_cast<uint8_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).glowG2 = static_cast<uint8_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).glowG = static_cast<uint8_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).glowB2 = static_cast<uint8_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).glowB = static_cast<uint8_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).word520 = 0;
            r[1].ud[0] = 0x1e60000;
            weaponFx(call.ram).word524 = 0;
            r[3].ud[0] = sx(w.dunPlayerChara);
            r[2].ud[0] = 0x1e60000;
            r[4].ud[0] = 0x1e58f40;
            r[5].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[3].uw[0]));
            r[2].ud[0] = 0x1dc0000;
            r[6].ud[0] = 0x1dc2f98;
            r[2].ud[0] = 0x1dc0000;
            r[7].ud[0] = 0x1dc2fa0;
            if (call.callGuest(8, 0x1d65c0, 0x1db9824)) // CWeaponEffect::InitSet
                return;
        L1db9824:
            if (call.callGuest(8, 0x1db9e00, 0x1db982c)) // SetWeaponColor
                return;
        }
    L1db982c:
        call.close(0x20, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db9660, 0x1db969c, 0x1db96c0, 0x1db96dc, 0x1db9708, 0x1db972c, 0x1db9740, 0x1db9754,
                            0x1db9760, 0x1db9824, 0x1db982c);

    // void BtLoadMonstor(int): the floor's monsters loaded (dunMonsterData).
    DC_OVERLAY_ROUTINE(dun, 0x1db9330, "BtLoadMonstor__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1db936c: goto L1db936c;
        case 0x1db93a8: goto L1db93a8;
        case 0x1db93b0: goto L1db93b0;
        case 0x1db93e4: goto L1db93e4;
        case 0x1db93bc: goto L1db93bc;
        case 0x1db9408: goto L1db9408;
        case 0x1db941c: goto L1db941c;
        case 0x1db942c: goto L1db942c;
        case 0x1db943c: goto L1db943c;
        case 0x1db9454: goto L1db9454;
        case 0x1db945c: goto L1db945c;
        case 0x1db9470: goto L1db9470;
        case 0x1db949c: goto L1db949c;
        case 0x1db9488: goto L1db9488;
        case 0x1db9554: goto L1db9554;
        case 0x1db9518: goto L1db9518;
        case 0x1db9570: goto L1db9570;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[1].ud[0] = 0x1f00000;
        monstorModelBuffer(call.ram).used = 0;
        r[5].ud[0] = sx(world().btUraDungeon);
        r[4].ud[0] = sx(world().nowMonstorUnit);
        DC_FIELD(CMonstorUnit, baseModelCount, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(CMonstorUnit, currentUnit, call.ram, r[4].uw[0]) = 0;
        r[6] = {};
        goto L1db938c;
    L1db936c:
        r[3].ud[0] = sx(r[6].uw[0] << 4);
        r[2].ud[0] = 0x1f00000;
        r[2].ud[0] = 0x1f066e0;
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        word(call, r[2].uw[0]) = r[3].uw[0];
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1db938c:
        r[2].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db936c))
                return;
            goto L1db936c;
        }
        r[2].ud[0] = sx(0xffffffff);
        word(call, r[4].uw[0] + 0x94) = r[2].uw[0];
        if (call.callGuest(8, 0x1df9f0, 0x1db93a8)) // CMonstorUnit::CleanViewMonstor
            return;
    L1db93a8:
        if (call.callGuest(8, 0x1e67a0, 0x1db93b0)) // BtSetEventExtendTable
            return;
    L1db93b0:
        r[16] = {};
        goto L1db93e8;
    L1db93bc:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = 0x1d90000;
        r[2].ud[0] = 0x1d88c80;
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1670d0, 0x1db93e4)) // CTexAnimeData::Initialize
            return;
    L1db93e4:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1db93e8:
        r[2].ud[0] = sd(r[16].ud[0]) < 320 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db93bc))
                return;
            goto L1db93bc;
        }
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x2a;
        if (call.callGuest(8, 0x133700, 0x1db9408)) // CTextureManager::DeleteTextureBlock
            return;
    L1db9408:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x26;
        if (call.callGuest(8, 0x133700, 0x1db941c)) // CTextureManager::DeleteTextureBlock
            return;
    L1db941c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x1337f0, 0x1db942c)) // CTextureManager::CleanUpBuffer
            return;
    L1db942c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133a60, 0x1db943c)) // CTextureManager::CleanUpTextureList
            return;
    L1db943c:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc30c0;
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1db9454)) // LoadFile
            return;
    L1db9454:
        if (call.callGuest(8, 0x153f70, 0x1db945c)) // wait_now_loading_vsync
            return;
    L1db945c:
        r[4].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x1f00000;
        r[5].ud[0] = 0x1f066d0;
        if (call.callGuest(8, 0x126f70, 0x1db9470)) // LoadCollisionFile
            return;
    L1db9470:
        r[3].ud[0] = sx(world().nowMonstorUnit);
        DC_FIELD(CMonstorUnit, frame, call.ram, r[3].uw[0]) = r[2].uw[0];
        r[18].ud[0] = sx(w.dunMonsterData);
        r[16] = {};
        goto L1db94a0;
    L1db9488:
        r[2].ud[0] = 0xa160;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        if (call.callGuest(8, 0x1ae440, 0x1db949c)) // CSHOT_EFFECT::Initialize
            return;
    L1db949c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1db94a0:
        r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1db9488))
                return;
            goto L1db9488;
        }
        r[16] = {};
        if (r[17].ud[0] == 0)
        {
            r[2].ud[0] = sx(world().dunNumber);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x2917b0;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[17].ud[0] = sx(word(call, r[2].uw[0]));
        }
        else
        {
            r[2].ud[0] = sx(world().dunNumber);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = 0x2917d0;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[17].ud[0] = sx(word(call, r[2].uw[0]));
        }
        r[2].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, r[2].uw[0])));
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[18] = {};
        goto L1db955c;
    L1db9518:
        r[2].ud[0] = sx(r[18].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
        r[2].ud[0] = sx(0xffffffff);
        if (r[6].ud[0] != r[2].ud[0])
        {
            r[4].ud[0] = sx(world().nowMonstorUnit);
            r[5] = r[16];
            r[7].ud[0] = 0x26;
            r[2].ud[0] = 0x1f00000;
            r[8].ud[0] = 0x1f066d0;
            if (call.callGuest(8, 0x1dfe90, 0x1db9554)) // CMonstorUnit::SetupBaseModel
                return;
        L1db9554:
            r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1db955c:
            r[2].ud[0] = sd(r[18].ud[0]) < 9 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1db9518))
                    return;
                goto L1db9518;
            }
        }
        if (call.callGuest(8, 0x1dac070, 0x1db9570)) // MemoryMapDump
            return;
    L1db9570:
        call.close(0x40, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db9330, 0x1db936c, 0x1db93a8, 0x1db93b0, 0x1db93e4, 0x1db93bc, 0x1db9408, 0x1db941c,
                            0x1db942c, 0x1db943c, 0x1db9454, 0x1db945c, 0x1db9470, 0x1db949c, 0x1db9488, 0x1db9554,
                            0x1db9518, 0x1db9570);
    DC_OVERLAY_WAITS(dun, 0x1db9330);

    // void DrawTargetLife(): the target's life bar drawn (if the config shows it).
    DC_OVERLAY_ROUTINE(dun, 0x1dbfd10, "DrawTargetLife__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dbfd4c: goto L1dbfd4c;
        case 0x1dbfdac: goto L1dbfdac;
        case 0x1dbfe30: goto L1dbfe30;
        case 0x1dbfe70: goto L1dbfe70;
        case 0x1dbfeac: goto L1dbfeac;
        default: break;
        }
        call.open(0x60, saves);
        r[1].ud[0] = 0x1e60000;
        r[3].ud[0] = sx(enemyLifeGage(call.ram).targetSet);
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = 0x1e60000;
            r[3].ud[0] = sx(enemyLifeGage(call.ram).barEnabled);
            if (r[3].ud[0] != 0)
            {
                r[4].ud[0] = sx(world().saveDataPtr);
                if (call.callGuest(8, 0x157b30, 0x1dbfd4c)) // CSaveData::GetConfigData
                    return;
            L1dbfd4c:
                r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x2c));
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1e60000;
                    r[2].ud[0] = sx(enemyLifeGage(call.ram).gaugeX);
                    r[16].ud[0] = sx(r[2].uw[0] - 0x20);
                    r[1].ud[0] = 0x1e60000;
                    r[2].ud[0] = sx(enemyLifeGage(call.ram).gaugeY);
                    r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                    r[2].ud[0] = sx(r[2].uw[0] << 1);
                    r[1].ud[0] = 0x1e60000;
                    enemyLifeGage(call.ram).gaugeY = r[2].uw[0];
                    r[2].ud[0] = 0x42800000;
                    f[1] = r[2].uw[0];
                    r[1].ud[0] = 0x1e60000;
                    f[0] = enemyLifeGage(call.ram).lifeMax;
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1e60000;
                    f[0] = enemyLifeGage(call.ram).lifeNow;
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1dbfdac)) // fptosi
                        return;
                L1dbfdac:
                    r[17] = r[2];
                    r[1].ud[0] = sd(r[16].ud[0]) < 577 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        if (sd(r[16].ud[0]) >= 0)
                            goto L1dbfdcc;
                    }
                    goto L1dbfeac;
                L1dbfdcc:
                    r[1].ud[0] = 0x1e60000;
                    r[3].ud[0] = sx(enemyLifeGage(call.ram).gaugeY);
                    r[1].ud[0] = sd(r[3].ud[0]) < 481 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        if (sd(r[3].ud[0]) >= 0)
                            goto L1dbfdf0;
                    }
                    goto L1dbfeac;
                L1dbfdf0:
                    r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                    r[2].ud[0] = sx(r[16].uw[0] - 0x1);
                    word(call, call.sp() + 0x30) = r[2].uw[0];
                    word(call, call.sp() + 0x34) = r[3].uw[0];
                    r[2].ud[0] = 0x42;
                    word(call, call.sp() + 0x38) = r[2].uw[0];
                    r[2].ud[0] = 6;
                    word(call, call.sp() + 0x3c) = r[2].uw[0];
                    r[4].ud[0] = 0;
                    r[5].ud[0] = sx(call.sp() + 0x30);
                    r[6].ud[0] = sx(call.gpRelative(-0x74e8));
                    r[7].ud[0] = sx(call.gpRelative(-0x74e4));
                    r[8] = r[6];
                    r[9] = r[7];
                    if (call.callGuest(8, 0x15e120, 0x1dbfe30)) // set2DSpriteC4
                        return;
                L1dbfe30:
                    r[1].ud[0] = 0x1e60000;
                    r[2].ud[0] = sx(enemyLifeGage(call.ram).gaugeY);
                    word(call, call.sp() + 0x40) = r[16].uw[0];
                    word(call, call.sp() + 0x44) = r[2].uw[0];
                    r[2].ud[0] = 0x40;
                    word(call, call.sp() + 0x48) = r[2].uw[0];
                    r[2].ud[0] = 4;
                    word(call, call.sp() + 0x4c) = r[2].uw[0];
                    r[4].ud[0] = 0;
                    r[5].ud[0] = sx(call.sp() + 0x40);
                    r[6].ud[0] = sx(call.gpRelative(-0x74e0));
                    r[7] = r[6];
                    r[8] = r[6];
                    r[9] = r[6];
                    if (call.callGuest(8, 0x15e120, 0x1dbfe70)) // set2DSpriteC4
                        return;
                L1dbfe70:
                    r[1].ud[0] = 0x1e60000;
                    r[2].ud[0] = sx(enemyLifeGage(call.ram).gaugeY);
                    word(call, call.sp() + 0x50) = r[16].uw[0];
                    word(call, call.sp() + 0x54) = r[2].uw[0];
                    word(call, call.sp() + 0x58) = r[17].uw[0];
                    r[2].ud[0] = 4;
                    word(call, call.sp() + 0x5c) = r[2].uw[0];
                    r[4].ud[0] = 0;
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    r[6].ud[0] = sx(call.gpRelative(-0x74f0));
                    r[7].ud[0] = sx(call.gpRelative(-0x74ec));
                    r[8] = r[6];
                    r[9] = r[7];
                    if (call.callGuest(8, 0x15e120, 0x1dbfeac)) // set2DSpriteC4
                        return;
                }
            }
        }
    L1dbfeac:
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbfd10, 0x1dbfd4c, 0x1dbfdac, 0x1dbfe30, 0x1dbfe70, 0x1dbfeac);

    // EquipReAttach(CCharacter *, int): it calls CFrame::SearchFrame, CFrame::SetReference.
    DC_OVERLAY_ROUTINE(dun, 0x1db9590, "EquipReAttach__FP10CCharacteri", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1db95c4: goto L1db95c4;
        case 0x1db95e4: goto L1db95e4;
        case 0x1db960c: goto L1db960c;
        case 0x1db9630: goto L1db9630;
        case 0x1db9640: goto L1db9640;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        if (r[5].ud[0] != 0)
        {
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(charaHand(call.ram).rootFrame);
            r[2].ud[0] = 0x1dc0000;
            r[5].ud[0] = 0x1dc30d8;
            if (call.callGuest(8, 0x128700, 0x1db95c4)) // CFrame::SearchFrame
                return;
        L1db95c4:
        }
        else
        {
            r[1].ud[0] = 0x1ea0000;
            r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
            r[2].ud[0] = 0x1dc0000;
            r[5].ud[0] = 0x1dc30e0;
            if (call.callGuest(8, 0x128700, 0x1db95e4)) // CFrame::SearchFrame
                return;
        }
    L1db95e4:
        r[16] = r[2];
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[4] = r[17];
        r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[17].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x18));
        if (call.callGuest(8, r[25].uw[0], 0x1db960c))
            return;
    L1db960c:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[4] = r[17];
        r[25].ud[0] = sx(DC_FIELD(CCharacter, vtable, call.ram, r[17].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x30));
        if (call.callGuest(8, r[25].uw[0], 0x1db9630))
            return;
    L1db9630:
        r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[17].uw[0]));
        r[5] = r[16];
        if (call.callGuest(8, 0x128180, 0x1db9640)) // CFrame::SetReference
            return;
    L1db9640:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db9590, 0x1db95c4, 0x1db95e4, 0x1db960c, 0x1db9630, 0x1db9640);
}
