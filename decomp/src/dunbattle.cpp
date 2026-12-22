// The dungeon's damage checks (BtCheckDamageProc) and motions (motionDrive): their statics left guest RAM for the
// native world (world.h: btDamage..., motion...).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
            r[3].ud[0] = sx((r[2].uw[0] << 1) + r[3].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hpMax, call.ram, r[3].uw[0] + 0x6)));
            DC_ELEMENT(CDngStatusData, hp, call.ram, r[3].uw[0] + 0x12) = static_cast<uint16_t>(r[2].uw[0]);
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
                    r[2].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
                    f[12] = DC_ELEMENT(BtCheckDamageProcFrame, heights, call.ram, r[2].uw[0] + 0x110);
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
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).padOn = static_cast<uint16_t>(1);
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
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).gauge = 0x42c80000u;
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
                        r[21].ud[0] = sx(((r[16].uw[0] << 2) + r[16].uw[0]) << 5);
                        r[20].ud[0] = sx(world().dunCollision + r[21].uw[0]);
                        r[17].ud[0] = sx(DC_MEMBER(CollisionEntry, word34, call.ram, r[20].uw[0] + 0x34));
                        r[3].ud[0] = sx(world().dunStatus);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                        r[2].ud[0] = sx((r[2].uw[0] << 2) + r[3].uw[0]);
                        r[18].ud[0] = sx(DC_ELEMENT(CDngStatusData, defense, call.ram, r[2].uw[0] + 0x4348));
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
                        r[2].ud[0] = sx(word(call, (r[21].uw[0] + world().dunCollision) + 0x58));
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
                                    r[3].ud[0] = sx((r[18].uw[0] << 2) + r[18].uw[0]);
                                    r[2].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[4].uw[0]);
                                    r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
                                    DC_MEMBER(MonsterSlot, hitDmgVol, call.ram, r[1].uw[0] - 0x1b70) = r[17].uw[0];
                                }
                            }
                            r[2].ud[0] = 0x3510;
                            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
                            r[2].ud[0] = sx(world().nowMonstorUnit + r[3].uw[0]);
                            r[1].ud[0] = 0x10000;
                            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0xb0);
                            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(MonsterModel, charas[0].vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
                            if (call.callGuest(8, r[25].uw[0], 0x1dbb2b8))
                                return;
                        }
                    L1dbb2b8:
                        if (call.callGuest(8, 0x1046f8, 0x1dbb2c0))
                            return;
                    L1dbb2c0:
                        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                        f[1] = bozo::fmul(call.ctx, 0x42c80000u, f[1]);
                        r[2].ud[0] = 0x4f000000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                        if (call.callGuest(8, 0x1110b0, 0x1dbb2f4))
                            return;
                    L1dbb2f4:
                        r[19] = r[2];
                        r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, attribute, call.ram, r[20].uw[0] + 0x50));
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
                                        r[2].ud[0] = DC_MEMBER(CDngStatusData, money, call.ram, r[4].uw[0]);
                                        r[2].ud[0] = sx(r[2].uw[0] - r[23].uw[0]);
                                        DC_MEMBER(CDngStatusData, money, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                                        r[4].ud[0] = 0xdf;
                                        r[5].ud[0] = sx(0xffffffff);
                                        r[6] = {};
                                        if (call.callGuest(8, 0x15a6b0, 0x1dbb374))
                                            return;
                                    L1dbb374:
                                        r[4].ud[0] = sx(world().nowMonstorUnit);
                                        r[3].ud[0] = sx((r[18].uw[0] << 2) + r[18].uw[0]);
                                        r[3].ud[0] = sx(((r[3].uw[0] + (r[3].uw[0] << 2)) << 4) + r[4].uw[0]);
                                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                                        r[2].ud[0] = sx(DC_MEMBER(MonsterSlot, dropItem, call.ram, r[1].uw[0] - 0x1bf4) + r[23].uw[0]);
                                        r[1].ud[0] = sx(r[3].uw[0] + 0x20000u);
                                        DC_MEMBER(MonsterSlot, dropItem, call.ram, r[1].uw[0] - 0x1bf4) = r[2].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).messageId = 0xb5;
                                        r[2].ud[0] = 0xb4;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).framesLeft = r[2].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).altWindow = 0;
                                    }
                                }
                            }
                        }
                        r[2].ud[0] = sx(DC_MEMBER(CollisionEntry, attribute, call.ram, r[20].uw[0] + 0x50)) & 0x1000;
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
                        r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, attribute, call.ram, r[20].uw[0] + 0x50));
                        r[2].ud[0] = 0x100000;
                        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = 4;
                            if (call.callGuest(8, 0x1b1bb0, 0x1dbb414))
                                return;
                        }
                    L1dbb414:
                        r[2].ud[0] = sx(DC_MEMBER(CollisionEntry, attribute, call.ram, r[20].uw[0] + 0x50)) & 0x100;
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
                                r[4].ud[0] = sx((((r[2].uw[0] << 2) + world().dunStatus) + 0xb1c) + 0x7ff8);
                                r[3].ud[0] = sx(DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[4].uw[0]) - 0x1);
                                DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[4].uw[0]) = r[3].uw[0];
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
                        r[2].ud[0] = sx(DC_MEMBER(CollisionEntry, attribute, call.ram, r[20].uw[0] + 0x50)) & 0x200;
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = sd(r[19].ud[0]) < 65 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[4].ud[0] = sx(world().dunStatus);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                                r[2].ud[0] = sx(DC_ELEMENT(CDngStatusData, statusErrors, call.ram, ((r[2].uw[0] << 2) + r[4].uw[0]) + 0x42c8)) & 0x10;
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
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).messageId = 0xbb;
                                        r[2].ud[0] = 0xb4;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).framesLeft = r[2].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).altWindow = 0;
                                        goto L1dbb5b8;
                                    }
                                    r[4].ud[0] = sx((((r[2].uw[0] << 2) + world().dunStatus) + 0xb1c) + 0x7ff8);
                                    r[3].ud[0] = sx(DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[4].uw[0]) - 0x1);
                                    DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[4].uw[0]) = r[3].uw[0];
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
                        r[2].ud[0] = sx(DC_MEMBER(CollisionEntry, attribute, call.ram, r[20].uw[0] + 0x50)) & 0x400;
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = sd(r[19].ud[0]) < 65 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[4].ud[0] = sx(world().dunStatus);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                                r[2].ud[0] = sx(DC_ELEMENT(CDngStatusData, statusErrors, call.ram, ((r[2].uw[0] << 2) + r[4].uw[0]) + 0x42c8)) & 0x20;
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
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).messageId = 0xb9;
                                        r[2].ud[0] = 0xb4;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).framesLeft = r[2].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).altWindow = 0;
                                        goto L1dbb6a8;
                                    }
                                    r[4].ud[0] = sx((((r[2].uw[0] << 2) + world().dunStatus) + 0xb1c) + 0x7ff8);
                                    r[3].ud[0] = sx(DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[4].uw[0]) - 0x1);
                                    DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[4].uw[0]) = r[3].uw[0];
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
                        r[2].ud[0] = sx(DC_MEMBER(CollisionEntry, attribute, call.ram, r[20].uw[0] + 0x50)) & 0x800;
                        if (r[2].ud[0] != 0)
                        {
                            r[1].ud[0] = sd(r[19].ud[0]) < 65 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[4].ud[0] = sx(world().dunStatus);
                                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                                r[2].ud[0] = sx(DC_ELEMENT(CDngStatusData, statusErrors, call.ram, ((r[2].uw[0] << 2) + r[4].uw[0]) + 0x42c8)) & 0x40;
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
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).messageId = 0xba;
                                        r[2].ud[0] = 0xb4;
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).framesLeft = r[2].uw[0];
                                        r[1].ud[0] = 0x1ea0000;
                                        dngMessMan(call.ram).altWindow = 0;
                                        goto L1dbb798;
                                    }
                                    r[4].ud[0] = sx((((r[2].uw[0] << 2) + world().dunStatus) + 0xb1c) + 0x7ff8);
                                    r[3].ud[0] = sx(DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[4].uw[0]) - 0x1);
                                    DC_ELEMENT(CDngStatusData, activeItemUses, call.ram, r[4].uw[0]) = r[3].uw[0];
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
                        r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, attribute, call.ram, r[20].uw[0] + 0x50));
                        r[2].ud[0] = 0x80000;
                        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                        if (r[2].ud[0] != 0)
                        {
                            r[3].ud[0] = sx(world().dunStatus);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hpMax, call.ram, ((r[2].uw[0] << 1) + r[3].uw[0]) + 0x6)));
                            r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                        }
                        r[5].ud[0] = sx(r[21].uw[0] + world().dunCollision);
                        r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, word4C, call.ram, r[5].uw[0] + 0x4c));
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
                                r[3].ud[0] = sx(world().dunCollision + r[21].uw[0]);
                                r[2].ud[0] = 0x1dc0000;
                                r[4].ud[0] = 0x1dc2570;
                                r[5].ud[0] = sx(r[3].uw[0] + 0x20);
                                if (call.callGuest(8, 0x121830, 0x1dbb834))
                                    return;
                            L1dbb834:
                                f[1] = 0x41200000;
                                r[1].ud[0] = 0x1dc0000;
                                r[1].ud[0] = 0x1dc0000;
                                velo(call.ram).velX = bozo::fdiv(call.ctx, blowVelo(call.ram).x, f[1]);
                                r[1].ud[0] = 0x1dc0000;
                                f[0] = bozo::fdiv(call.ctx, blowVelo(call.ram).z, f[1]);
                                r[1].ud[0] = 0x1dc0000;
                                velo(call.ram).velZ = f[0];
                                r[4].ud[0] = sx(world().dunCollision);
                                r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, targetMask, call.ram, (r[21].uw[0] + r[4].uw[0]) + 0x48));
                                r[2].ud[0] = 3;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = sx((r[16].uw[0] << 2) + r[4].uw[0]);
                                    DC_ELEMENT(CCollisionData, used, call.ram, r[2].uw[0] + 0x3c00) = 0;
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
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).hurtFrames = static_cast<uint16_t>(0xf);
                            f[12] = 0x43200000;
                            f[14] = 0x437f0000;
                            r[2].ud[0] = 0x3f800000;
                            f[13] = r[2].uw[0];
                            f[15] = 0;
                            f[16] = f[15];
                            if (call.callGuest(8, 0x1dc1000, 0x1dbb918))
                                return;
                        L1dbb918:
                            r[4].ud[0] = sx(world().dunStatus);
                            r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                            r[6].ud[0] = static_cast<uint64_t>(sd(sx(0 - r[17].uw[0]) << 48) >> 48);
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
                            r[2].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
                            f[0] = DC_ELEMENT(BtCheckDamageProcFrame, blowHeights, call.ram, r[2].uw[0] + 0x130);
                            DC_MEMBER(BtCheckDamageProcFrame, blowPos.y, call.ram, call.sp() + 0xd4) = f[0];
                            r[4].ud[0] = sx(world().dunHitValues);
                            r[6] = r[17];
                            r[7].ud[0] = 2;
                            r[1].ud[0] = 0x1ea0000;
                            r[8].ud[0] = sx(charaMain(call.ram).rootFrame);
                            if (call.callGuest(8, 0x1b6300, 0x1dbb9a0))
                                return;
                        L1dbb9a0:
                            r[3].ud[0] = sx(world().dunCollision + r[21].uw[0]);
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
                            r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, targetMask, call.ram, (r[21].uw[0] + r[4].uw[0]) + 0x48));
                            r[2].ud[0] = 3;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = sx((r[16].uw[0] << 2) + r[4].uw[0]);
                                DC_ELEMENT(CCollisionData, used, call.ram, r[2].uw[0] + 0x3c00) = 0;
                            }
                            r[3].ud[0] = sx(world().dunStatus);
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, ((r[2].uw[0] << 1) + r[3].uw[0]) + 0x12)));
                            r[1].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).attackRunning = 5u;
                                r[1].ud[0] = 0x1dc0000;
                                btActStatus(call.ram).motion = 6u;
                                r[1].ud[0] = 0x1ea0000;
                                r[2].ud[0] = sx(charaMain(call.ram).keyData);
                                f[0] = bozo::ps2f::fromInt(DC_MEMBER(MotionInfo, startFrame, call.ram, r[2].uw[0] + 0x60));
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
                                f[0] = bozo::ps2f::fromInt(DC_MEMBER(MotionInfo, startFrame, call.ram, r[2].uw[0] + 0x40));
                                r[1].ud[0] = 0x1ea0000;
                                charaMain(call.ram).motionFrame = f[0];
                            }
                            world().dunBattleTold = 1;
                            world().dunTarget = 0;
                            r[2].ud[0] = 0xa0;
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).hitRecover = r[2].uw[0];
                        }
                    L1dbba8c:
                        r[3].ud[0] = sx(world().dunCollision);
                        r[4].ud[0] = sx(DC_MEMBER(CollisionEntry, word4C, call.ram, (r[21].uw[0] + r[3].uw[0]) + 0x4c));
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
                                f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0), DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0));
                                DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0) = f[0];
                                DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4) = 0;
                                f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8);
                                f[0] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0xb8));
                                DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8) = f[0];
                            }
                            else
                            {
                                f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0), DC_MEMBER(FVector, x, call.ram, call.sp() + 0xe0));
                                DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0) = f[0];
                                DC_MEMBER(FVector, y, call.ram, call.sp() + 0xf4) = 0;
                                f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8);
                                f[0] = bozo::fsub(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, call.sp() + 0xe8));
                                DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8) = f[0];
                            }
                            r[2].ud[0] = 0x1ec0000;
                            r[4].ud[0] = 0x1ec4940;
                            r[5].ud[0] = sx(call.sp() + 0xe0);
                            if (call.callGuest(8, 0x121830, 0x1dbbb68))
                                return;
                        L1dbbb68:
                            r[1].ud[0] = 0x1ec0000;
                            myHitPointMark(call.ram).shown = 1;
                            r[1].ud[0] = 0x1ec0000;
                            myHitPointMark(call.ram).blink = 0;
                            r[1].ud[0] = 0x1ec0000;
                            myHitPointMark(call.ram).timer = 0x10;
                            f[1] = 0x40000000;
                            r[1].ud[0] = 0x1dc0000;
                            velo(call.ram).velX = bozo::fdiv(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xf0), f[1]);
                            f[0] = bozo::fdiv(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0xf8), f[1]);
                            r[1].ud[0] = 0x1dc0000;
                            velo(call.ram).velZ = f[0];
                            r[4].ud[0] = sx(world().dunCollision);
                            r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, targetMask, call.ram, (r[21].uw[0] + r[4].uw[0]) + 0x48));
                            r[2].ud[0] = 3;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = sx((r[16].uw[0] << 2) + r[4].uw[0]);
                                DC_ELEMENT(CCollisionData, used, call.ram, r[2].uw[0] + 0x3c00) = 0;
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
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).hurtFrames = static_cast<uint16_t>(0x19);
                        f[12] = 0x42a00000;
                        f[13] = 0x3f800000;
                        r[2].ud[0] = 0x437f0000;
                        f[14] = r[2].uw[0];
                        f[15] = 0;
                        f[16] = f[15];
                        if (call.callGuest(8, 0x1dc1000, 0x1dbbc64))
                            return;
                    L1dbbc64:
                        r[4].ud[0] = sx(world().dunStatus);
                        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
                        r[6].ud[0] = static_cast<uint64_t>(sd(sx(0 - r[17].uw[0]) << 48) >> 48);
                        r[2].ud[0] = 0x41200000;
                        f[12] = r[2].uw[0];
                        if (call.callGuest(8, 0x1be710, 0x1dbbc88))
                            return;
                    L1dbbc88:
                        r[4].ud[0] = sx(world().dunCollision);
                        r[3].ud[0] = sx(DC_MEMBER(CollisionEntry, targetMask, call.ram, (r[21].uw[0] + r[4].uw[0]) + 0x48));
                        r[2].ud[0] = 3;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = sx((r[16].uw[0] << 2) + r[4].uw[0]);
                            DC_ELEMENT(CCollisionData, used, call.ram, r[2].uw[0] + 0x3c00) = 0;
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
                        r[2].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
                        f[0] = DC_ELEMENT(BtCheckDamageProcFrame, trapHeights, call.ram, r[2].uw[0] + 0x150);
                        DC_MEMBER(BtCheckDamageProcFrame, trapPos.y, call.ram, call.sp() + 0x104) = f[0];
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
                        DC_FIELD(CHitPointMark, shown, call.ram, r[16].uw[0]) = 1;
                        DC_FIELD(CHitPointMark, blink, call.ram, r[16].uw[0]) = 0;
                        DC_FIELD(CHitPointMark, timer, call.ram, r[16].uw[0]) = 0x10;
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
                        f[0] = bozo::ps2f::fromInt(DC_MEMBER(MotionInfo, startFrame, call.ram, r[2].uw[0] + 0x40));
                        r[1].ud[0] = 0x1ea0000;
                        charaMain(call.ram).motionFrame = f[0];
                    L1dbbde4:
                        world().dunBattleTold = 1;
                        r[1].ud[0] = 0x1dc0000;
                        btActStatus(call.ram).hitRecover = 0x50u;
                        r[3].ud[0] = sx(word(call, (r[21].uw[0] + world().dunCollision) + 0x4c));
                        r[2].ud[0] = 4;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[1].ud[0] = 0x1dc0000;
                            btActStatus(call.ram).hitRecover = 8u;
                            f[12] = 0x41200000;
                            f[13] = 0x3f800000;
                            r[2].ud[0] = 0x437f0000;
                            f[14] = r[2].uw[0];
                            f[15] = 0;
                            f[16] = f[15];
                            if (call.callGuest(8, 0x1dc1000, 0x1dbbe48))
                                return;
                        L1dbbe48:
                            goto L1dbbe7c;
                        }
                        f[12] = 0x42a00000;
                        f[14] = 0x437f0000;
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
                r[3].ud[0] = sx((r[2].uw[0] << 1) + r[3].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hpMax, call.ram, r[3].uw[0] + 0x6)));
                DC_ELEMENT(CDngStatusData, hp, call.ram, r[3].uw[0] + 0x12) = static_cast<uint16_t>(r[2].uw[0]);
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
    DC_OVERLAY_FUNCTION(dun, 0x1db7450, "motionDrive__Fv", void, motionDrive, ())
    {
        Frame<0xa0> frame;
        World &w = world();
        int chara = int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara);
        if (!w.dunAllDraw)
            return;
        if (!w.dunEventMode)
            CMonstorUnit_Step(w.nowMonstorUnit, w.dunPaused | w.dunHudFlag3);
        if (btActStatus().charaOn && edEventInfo().npcDraw)
        {
            sceVu0CopyVector(frame + 0x50, w.dunMainChara + 544);
            CFrame_GetRotation(w.dunMainChara, frame + 0x60);
            CCharacter_SetPosition(0x1ea1d20, frame + 0x50);
            CCharacter_SetRotation3(0x1ea1d20, asFloat(Pointer<FVector>(frame + 0x60)->x), asFloat(Member(FVector, y, frame + 0x64)), asFloat(Member(FVector, z, frame + 0x68)));
            int n = 0;
            if (w.dunBattleTold)
            {
                n = 4;
                w.dunBattleTold = 0;
            }
            if (!w.dunPaused && !edEventInfo().npcStop && !btActStatus().frozen)
            {
                int motion = btActStatus().motion;
                if (btActStatus().lastMotion != motion)
                {
                    charaMain().motionNo = motion;
                    charaMain().motionFlags = n;
                    charaMain().motionOverride = Float(-1.0f).bits;
                    if (chara == 1)
                    {
                        Pointer<CCharacter> dunPlayerChara(w.dunPlayerChara);
                        dunPlayerChara->motionNo = motion;
                        dunPlayerChara->motionFlags = n;
                        dunPlayerChara->motionOverride = Float(-1.0f).bits;
                    }
                    btActStatus().lastMotion = btActStatus().motion;
                }
            }
            else
            {
                int motion2 = btActStatus().motion;
                charaMain().motionNo = motion2;
                charaMain().motionFlags = 1;
                charaMain().motionOverride = Float(-1.0f).bits;
                if (chara == 1)
                {
                    Pointer<CCharacter> dunPlayerChara2(w.dunPlayerChara);
                    dunPlayerChara2->motionNo = motion2;
                    dunPlayerChara2->motionFlags = 1;
                    dunPlayerChara2->motionOverride = Float(-1.0f).bits;
                }
                btActStatus().lastMotion = -1;
            }
            if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 5)
            {
                int frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x1dc30a0);
                int frame3 = CFrame_SearchFrame(charaMain().partFrame, 0x1dc30a8);
                if (frame2)
                {
                    if (!w.motionSpinSet)
                    {
                        w.motionSpin = 0;
                        w.motionSpinSet = 1;
                    }
                    Float f = asFloat(w.motionSpin) + asFloat(*Pointer<uint32_t>(0x2a1d90));
                    w.motionSpin = f.bits;
                    if (f >= asFloat(*Pointer<uint32_t>(0x2a1c34)))
                        w.motionSpin = (asFloat(w.motionSpin) - asFloat(*Pointer<uint32_t>(0x2a1d94))).bits;
                    CFrame_SetRotType(frame2, 2);
                    CFrame_SetRotation(frame2, 0.0f, AngleLimit(asFloat(w.motionSpin)), 0.0f);
                    if (frame3)
                    {
                        CFrame_SetRotType(frame3, 2);
                        CFrame_SetRotation(frame3, 0.0f, AngleLimit(asFloat(w.motionSpin)), 0.0f);
                    }
                }
            }
            if (w.dunTarget && int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 1 && !w.dunWeaponFlag)
            {
                charaMain().heldFrame = CFrame_SearchFrame(w.dunMainChara, 0x1dc30b0);
                sceVu0CopyVector(0x1ea2040, 0x1dc4500);
                charaMain().frameHeld = 1;
                charaMain().heldMode = 2;
            }
            else
                charaMain().frameHeld = 0;
            CCharacter_Step(0x1ea1d20);
            if (chara == 1)
            {
                Pointer<CCharacter> dunPlayerChara3(w.dunPlayerChara);
                callAt<void>(Pointer<CCharacterVtbl>(dunPlayerChara3->vtable)->step, int(dunPlayerChara3.address));
            }
            if (btActStatus().shadowOn)
                CCharacter_ShadowStep(0x1ea1d20);
        }
        if ((w.dunWeaponFlag && int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 1) || int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) == 3)
        {
            sceVu0CopyVector(frame + 0x70, w.dunMainChara + 544);
            int n2 = frame + 0x80;
            uint64_t heights45 = dunCharaHitHeights().heights45;
            *Pointer<Quad>(n2) = *Pointer<Quad>(0x1dc1b40);
            *Pointer<uint64_t>(n2 + 16) = heights45;
            Member(FVector, y, frame + 0x74) = (asFloat(Member(FVector, y, frame + 0x74)) + (asFloat(Pointer<MotionDriveFrame>(frame + 0)->heights[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)]) - 3.0f)).bits;
            Pointer<CCharacter> motion3(frame + 0x70);
            CCharacter_SetPosition(0x1ea2ed0, motion3);
            int n3 = 0;
            if (w.dunBattleTold)
            {
                n3 = 4;
                w.dunBattleTold = 0;
            }
            if (!w.dunPaused && !btActStatus().frozen)
            {
                motion3 = Pointer<CCharacter>(btActStatus().motion);
                if (btActStatus().lastMotion2 != motion3.address)
                {
                    charaHand().motionNo = motion3.address;
                    charaHand().motionFlags = n3;
                    charaHand().motionOverride = Float(-1.0f).bits;
                    if (chara == 1)
                    {
                        Pointer<CCharacter> dunPlayerChara4(w.dunPlayerChara);
                        dunPlayerChara4->motionNo = motion3.address;
                        dunPlayerChara4->motionFlags = n3;
                        dunPlayerChara4->motionOverride = Float(-1.0f).bits;
                    }
                    btActStatus().lastMotion2 = btActStatus().motion;
                }
            }
            else
            {
                int motion4 = btActStatus().motion;
                charaHand().motionNo = motion4;
                charaHand().motionFlags = 1;
                charaHand().motionOverride = Float(-1.0f).bits;
                if (chara == 1)
                {
                    motion3 = Pointer<CCharacter>(w.dunPlayerChara);
                    motion3->motionNo = motion4;
                    motion3->motionFlags = 1;
                    motion3->motionOverride = Float(-1.0f).bits;
                }
                btActStatus().lastMotion2 = -1;
            }
            if (chara == 1)
            {
                Pointer<CCharacter> dunPlayerChara5(w.dunPlayerChara);
                callAt<void>(Pointer<CCharacterVtbl>(dunPlayerChara5->vtable)->step, int(dunPlayerChara5.address), int(motion3.address));
            }
            CCharacter_Step(0x1ea2ed0);
        }
        if (w.dunEventMode)
        {
            for (int i = 0; turn(i < 6); i++)
            {
                if (!Element(EdEventInfo, npcStopOf, uint32_t((i << 2) + 0x1d3d344)))
                {
                    int n4 = (i << 5) + i;
                    int n5 = ((n4 + (n4 << 2)) << 5) + 0x1ea8460;
                    CNPCharacter_ShadowStep(n5);
                    CNPCharacter_Step(n5);
                }
            }
        }
        if (w.dunPaused == 1)
            return;
        int bombWait = int16_t(btActStatus().bombWait);
        if (bombWait > 0)
            btActStatus().bombWait = bombWait - 1;
        if (!w.dunEventMode)
        {
            Pointer<CDngStatusData> dunStatus(w.dunStatus);
            int chara2 = int8_t(dunStatus->chara);
            int n6 = dunStatus.address + 17216;
            int n7 = int8_t(*Pointer<uint8_t>(n6 + chara2));
            int n8 = dunStatus.address + chara2 * 2728 + (((n7 << 5) - n7) << 3);
            Pointer<WeaponHave> weaponHave(n8 + 17676);
            if (asFloat(Member(WeaponHave, whp, uint32_t(n8 + 17692))) <= 10.0f)
            {
                int n9 = int8_t(chara2);
                int n10 = int8_t(*Pointer<uint8_t>(n6 + n9));
                if (int16_t(Pointer<WeaponHave>((((n10 << 5) - n10) << 3) + (n9 * 2728 + dunStatus.address) + 17676)->weaponId) != *Pointer<uint32_t>((n9 << 2) + 0x1dc1b00))
                {
                    if (!w.motionSoundWaitSet)
                    {
                        w.motionSoundWait = 0;
                        w.motionSoundWaitSet = 1;
                    }
                    int fptosi2 = fptosi(asFloat(weaponHave->whp));
                    int n11 = ((fptosi2 << 2) + fptosi2) << 1;
                    if (n11 < 11)
                        n11 = 10;
                    int motionSoundWait = w.motionSoundWait;
                    if (motionSoundWait <= 0)
                    {
                        w.motionSoundWait = n11;
                        SndSePlay(22, -1, 0);
                    }
                    else
                        w.motionSoundWait = motionSoundWait - 1;
                }
            }
        }
        if (btActStatus().charaOn && edEventInfo().npcDraw)
            CCharacter_ClothStep(0x1ea1d20, 0);
        if (!btActStatus().word6C)
        {
            Pointer<decomp::CCamera> dunCamera(w.dunCamera);
            callAt<void>(Pointer<CCameraVtbl>(dunCamera->vtable)->step, int(dunCamera.address), 1);
        }
        if (w.btWaterSplashed)
        {
            CCharacter_Step(0x1eb0020);
            Float f2 = Float(int(Pointer<MotionTable>(waterSplash().keyData)->motions[0].endFrame));
            Float motionFrame = asFloat(waterSplash().motionFrame);
            if (motionFrame >= f2 - 0.5f && motionFrame < f2)
                w.btWaterSplashed = 0;
        }
        StepWaterLing();
        CDungeonMap_StepTrapCircle(w.nowDngMap);
        CCharacter_Step(0x1eb11d0);
        if (w.btEscapeShown)
            CCharacter_Step(0x1eb2900);
        CMenuItemStep_LoopStep(0x1dabc10, 60);
        CDungeonMap_StepNPC(w.nowDngMap);
        CDranMapField_Step(w.nowDranMapField);
        ClsMes_Step(0x1eb93a0);
        int framesLeft = dngMessMan().framesLeft;
        if (framesLeft > 0)
        {
            dngMessMan().framesLeft = framesLeft - 1;
            if (!dngMessMan().framesLeft)
            {
                dngMessMan().altWindow = 0;
                dngMessMan().messageId = -1;
            }
        }
        int holdFrames = dngMessMan().holdFrames;
        if (holdFrames > 0)
            dngMessMan().holdFrames = holdFrames - 1;
        else
            dngMessMan().holdFrames = 0;
        int dunCollision = w.dunCollision;
        for (int i2 = 0; turn(i2 < 96); i2++)
        {
            int n12 = i2 << 2;
            Pointer<CCollisionData> collisionData(n12 + dunCollision);
            int n13 = collisionData.address + 15360;
            if (collisionData->used[0])
            {
                int n14 = (n12 + i2) << 5;
                Pointer<CollisionEntry> collisionEntry(n14 + dunCollision);
                int n15 = collisionEntry.address + 112;
                if (int(collisionEntry->hitTimer) > 0)
                    Member(CollisionEntry, hitTimer, uint32_t(n15))--;
                else
                    Member(CollisionEntry, hitTimer, uint32_t(n15)) = collisionEntry->hitInterval;
                Pointer<CollisionEntry> collisionEntry2(n14 + dunCollision);
                collisionEntry2->life--;
                if (int(collisionEntry2->life) <= 0)
                {
                    Element(CCollisionData, used, uint32_t(n13)) = 0;
                    collisionEntry2->vecScale = 0;
                }
                else
                {
                    collisionEntry2->radius = (asFloat(collisionEntry2->radius) + asFloat(collisionEntry2->radiusGrowth)).bits;
                    Float vecScale = asFloat(collisionEntry2->vecScale);
                    if (0.0f != vecScale)
                    {
                        int n16 = collisionEntry2.address + 16;
                        sceVu0ScaleVectorXYZ(n16, n16, vecScale);
                    }
                }
            }
        }
        if (StatusErrCheck(4) || StatusErrCheck(8))
        {
            Pointer<CDngStatusData> dunStatus2(w.dunStatus);
            int chara3 = int8_t(dunStatus2->chara);
            int n17 = dunStatus2.address + 17120;
            if (int16_t(Element(CDngStatusData, statusTimers, uint32_t(n17 + (chara3 << 1)))) > 0)
            {
                int n18 = n17 + (int8_t(chara3) << 1);
                Element(CDngStatusData, statusTimers, uint32_t(n18))--;
                Pointer<CDngStatusData> dunStatus3(w.dunStatus);
                int chara4 = int8_t(dunStatus3->chara);
                if (!dunStatus3->statusTimers[chara4])
                {
                    dunStatus3->statusErrors[int8_t(chara4)] = 0;
                    btActStatus().frozen = 0;
                }
            }
        }
        int attackCooldown = int16_t(btActStatus().attackCooldown);
        if (attackCooldown > 0)
            btActStatus().attackCooldown = attackCooldown - 1;
        if (fptosi(asFloat(btActStatus().gauge)) >= 100)
        {
            int gaugeFullBlink = btActStatus().gaugeFullBlink;
            if (gaugeFullBlink > 0)
                btActStatus().gaugeFullBlink = gaugeFullBlink - 1;
        }
        else
        {
            int comboTimer = btActStatus().comboTimer;
            if (comboTimer < 10)
                btActStatus().comboTimer = comboTimer + 1;
            Float f3 = Float(int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->speed)) / 30.0f;
            if (StatusErrCheck(64))
                f3 /= 2.0f;
            if (StatusErrCheck(8))
                f3 *= 2.0f;
            if (f3 < 1.0f)
                f3 = 1.0f;
            Pointer<CDngStatusData> dunStatus4(w.dunStatus);
            int n19 = dunStatus4.address + 4;
            if (!dunStatus4->chara)
            {
                if (!btActStatus().gaugeGainBlock)
                    f3 *= 0.25f;
                else
                    f3 = 0.0f;
                btActStatus().gaugeGainBlock = 0;
            }
            if (int8_t(Member(CDngStatusData, chara, uint32_t(n19))) == 4)
            {
                if (!btActStatus().gaugeGainBlock)
                    f3 *= 0.25f;
                else
                    f3 = 0.0f;
                btActStatus().gaugeGainBlock = 0;
            }
            int chara5 = int8_t(Member(CDngStatusData, chara, uint32_t(n19)));
            if (chara5 == 5)
            {
                if (btActStatus().weaponEffectKind != 1)
                {
                    if (!btActStatus().ozumondPending)
                        f3 = 0.0f;
                    else
                        f3 *= 0.5f;
                }
                else
                    f3 *= 1.5f;
            }
            if (int8_t(chara5) == 1)
                f3 *= 1.5f;
            if (int8_t(chara5) == 3)
                f3 *= 1.5f;
            Float f4 = asFloat(btActStatus().gauge) + f3;
            btActStatus().gauge = f4.bits;
            if (fptosi(f4) >= 100)
            {
                btActStatus().gauge = Float(100.0f).bits;
                btActStatus().gaugeFullBlink = 10;
                btActStatus().ozumondPending = 0;
            }
        }
        if (int16_t(btActStatus().hurtFrames) > 0)
        {
            btActStatus().hurtShake = fptosi(16.0f * Float(at_1046f8()) / 2.1474836e+09f) - 8;
            btActStatus().hurtFrames--;
        }
        btActStatus().sinceAttack++;
        if (int(btActStatus().sinceAttack) >= 3600)
            btActStatus().sinceAttack = 3600;
        if (!Pointer<CDngStatusData>(w.dunStatus)->pickUpShown)
            BtStatusErrStep();
        Pointer<CDngStatusData> dunStatus5(w.dunStatus);
        int n20 = dunStatus5.address + 4;
        Pointer<CDngStatusData> dngStatusData((int8_t(dunStatus5->chara) << 2) + dunStatus5.address);
        Float waterMax = asFloat(dngStatusData->waterMax[0]);
        Float water = asFloat(dngStatusData->water[0]);
        if (!w.motionRegenFramesSet)
        {
            w.motionRegenFrames = 0;
            w.motionRegenFramesSet = 1;
        }
        w.motionRegenFrames++;
        if (w.motionRegenFrames >= 240)
        {
            if (int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags) & 2048)
            {
                int chara6 = int8_t(Member(CDngStatusData, chara, uint32_t(n20)));
                if (int16_t(dunStatus5->hp[chara6]) > 0)
                    CUserStatus_AddNowLife(dunStatus5, int8_t(chara6), 1, 255.0f);
            }
            w.motionRegenFrames = 0;
        }
        CUserStatus_Step(w.dunStatus, 0);
        Pointer<CDngStatusData> dunStatus6(w.dunStatus);
        CDngMessageMan_SetStatus_Dry(0x1ea7690, waterMax, water, asFloat(dunStatus6->water[int8_t(dunStatus6->chara)]));
        BtStatusAlarmAnime();
        for (int i3 = 0; turn(i3 < w.teigiFrameAnimCount); i3++)
            ObjAnimePlay((((i3 << 3) + i3) << 4) + 0x1d81f20);
        int nowDngMap = w.nowDngMap;
        CFireOmni_FireStep(nowDngMap + 80);
        CFireOmni_RasterStep(nowDngMap + 80);
        CWeaponEffect_Step(0x1e58f40);
        for (int i4 = 0; turn(i4 < 4); i4++)
            CWeaponElement_Step((((i4 << 5) - i4) << 6) + 0x1e59480);
        for (int i5 = 0; turn(i5 < 32); i5++)
            CHitValue_Step((((i5 << 1) + i5) << 5) + 0x1ec7940);
        CMainItemModel_Step(0x1ec5060);
        CHitMark_Step(0x1ebdae0);
        for (int i6 = 0; turn(i6 < 16); i6++)
        {
            int n21 = (i6 << 4) + i6;
            CHitMark_Step((((n21 << 2) - n21) << 5) + 0x1ebe140);
            int n22 = i6 << 5;
            CHitPointMark_Step(n22 + 0x1ec4740);
            CHitPointMark_Step(n22 + 0x1ec4940);
        }
        if (w.dunSeStopped)
        {
            CCharacter_Step(0x1eb3ad0);
            Float f5 = Float(int(Pointer<MotionInfo>(newChangeFx().keyData)->endFrame));
            Float motionFrame2 = asFloat(newChangeFx().motionFrame);
            if (motionFrame2 >= f5 - asFloat(*Pointer<uint32_t>(0x2a1a80)) && motionFrame2 < f5)
                w.dunSeStopped = 0;
        }
        if (w.btAtraShortStarted && w.dunLampState)
            CCharacter_Step(0x1eb4ca0);
        if (w.btSmallBoxShown == 1)
        {
            CMotionModel_Step(0x1eb5e50);
            CMotionModel_Step(0x1eb5ef0);
        }
        if (w.btBigBoxShown == 1)
        {
            CMotionModel_Step(0x1eb5f90);
            CMotionModel_Step(0x1eb6030);
        }
        if (w.dunHudFlag4)
            return;
        if (w.dunEventMode)
            return;
        if (int(btActStatus().shakeFrames) > 0)
        {
            Float shakeAmount = asFloat(btActStatus().shakeAmount);
            btActStatus().shakeOffset = (2.0f * (shakeAmount * Float(at_1046f8())) / 2.1474836e+09f - shakeAmount).bits;
            btActStatus().shakeAmount = (asFloat(btActStatus().shakeAmount) - asFloat(btActStatus().shakeDecay)).bits;
            btActStatus().shakeFrames--;
        }
        else
            btActStatus().shakeOffset = 0;
        int camFastFrames = btActStatus().camFastFrames;
        if (camFastFrames > 0)
            btActStatus().camFastFrames = camFastFrames - 1;
        int position = CRandomItem_CheckPosition(w.dunRandomItem);
        Pointer<CDngStatusData> dunStatus7(w.dunStatus);
        int n23 = dunStatus7->money + position;
        if (n23 >= 65535)
            dunStatus7->money = 65535;
        else
            dunStatus7->money = n23;
        CRandomItem_Step(w.dunRandomItem);
        CStealItem_Step(0x1ea8300);
        for (int i7 = 0; turn(i7 < 3); i7++)
            CItemBombEffect_Step((((i7 << 1) + i7) << 6) + 0x1effed0);
        for (int i8 = 0; turn(i8 < 5); i8++)
            CSHOT_EFFECT_Step(i8 * 41312 + 0x1e5b380);
        CShockWave_Step(w.dunBombLight);
        int dunMonsterData = w.dunMonsterData;
        for (int i9 = 0; turn(i9 < 5); i9++)
            CSHOT_EFFECT_Step(dunMonsterData + i9 * 41312);
        CSHOT_MACHINGUN_Step(0x1efb030);
        CSHOT_FIREBAR_Step(0x1efb2f0);
        CHIT_MACHINGUN_EFFECT_Step(0x1efc000);
        CSHOT_EFFECT_Step(w.dunShotEffect);
        CSHOT_step(w.dunShots);
        CHealEffect_Step(0x1ec4b40);
    }

    // int BattleActionPlay_Jinn(CCharacter *c, int frame): one frame of the genie's attack (unless a status error,
    // StatusErrCheck): the button held (CGamePad::On) charges it between frames 251 and 252, its sounds; at the
    // weapon's tip (CFrame::SearchFrame, GetWorldPosition) aimed at the target (dunTarget) or ahead by the
    // character's turn (setShotVector, 5.0), the shot started in the first free one of the shots (dunShots: their
    // 12 places and velocities at + 0x40 / + 0x1C0, active flags at + 0x3D0), its sound; the sword's damage
    // (SwordDmgCheck1).
    DC_OVERLAY_FUNCTION(dun, 0x1dbc930, "BattleActionPlay_Jinn__FP10CCharacteri", void, BattleActionPlay_Jinn, (Pointer<CCharacter> c, int frame2))
    {
        Frame<0xe0> frame;
        World &w = world();
        Float motionFrame, f, f2;
        int attack, frame3, n, n2, n3, dunShots, i, n4, n5, n6;
        int frame4, dunShots2, i2, n7, n8, n9;
        Pointer<FVector> rotation;
        Pointer<CShot> shot, shot2, shot3, shot4;
        motionFrame = asFloat(c->motionFrame);
        attack = int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->attack);
        if (StatusErrCheck(8))
            attack = attack << 1;
        if (btActStatus().attackKind == 11)
        {
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 11;
            f = Float(int(Member(MotionInfo, endFrame, c->keyData + 180)));
            if (motionFrame >= f - 2.0f && motionFrame <= f)
            {
                if (!btActStatus().buttonReleased)
                    btActStatus().attackKind = 12;
                else
                    btActStatus().attackKind = 13;
            }
        }
        if (btActStatus().attackKind == 13)
        {
            btActStatus().motion = 13;
            if (!frame2)
            {
                if (motionFrame > 251.0f && motionFrame < 252.0f)
                {
                    SndSePlay(401, -1, 0);
                    SndSePlay(421, -1, 0);
                    *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x1dc28c0);
                    frame3 = CFrame_SearchFrame(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x1dc3398);
                    if (frame3)
                    {
                        CFrame_GetWorldPosition(frame3, frame + 0x80, frame + 0xa0);
                        if (!w.dunTarget)
                        {
                            rotation = Pointer<FVector>(CObject_GetRotation(0x1ea1d20));
                            setShotVector(frame + 0x90, 5.0f, asFloat(rotation->y), 0.0f);
                        }
                        else
                        {
                            Pointer<FVector>(frame + 0x90)->x = (asFloat(btActStatus().tipX) - asFloat(Pointer<FVector>(frame + 0x80)->x)).bits;
                            n = frame + 0x94;
                            Member(FVector, y, uint32_t(n)) = (asFloat(btActStatus().tipY) - asFloat(Member(FVector, y, frame + 0x84))).bits;
                            n2 = frame + 0x98;
                            Member(FVector, z, uint32_t(n2)) = (asFloat(btActStatus().tipZ) - asFloat(Member(FVector, z, frame + 0x88))).bits;
                            n3 = frame + 0x90;
                            sceVu0Normalize(n3, n3);
                            Pointer<FVector>(frame + 0x90)->x = (asFloat(Pointer<FVector>(frame + 0x90)->x) * 5.0f).bits;
                            Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) * 5.0f).bits;
                            Member(FVector, z, uint32_t(n2)) = (asFloat(Member(FVector, z, uint32_t(n2))) * 5.0f).bits;
                        }
                        dunShots = w.dunShots;
                        i = 0;
                        for (;;)
                        {
                            if (i >= 12)
                                goto L1;
                            loopTurned();
                            n4 = i << 2;
                            shot = Pointer<CShot>(n4 + dunShots);
                            n5 = shot.address + 976;
                            if (!shot->active[0])
                                break;
                            i++;
                        }
                        n6 = dunShots + (i << 4);
                        sceVu0CopyVector(n6 + 64, frame + 0x80);
                        sceVu0CopyVector(n6 + 448, frame + 0x90);
                        shot2 = Pointer<CShot>(n4 + dunShots);
                        shot2->life[0] = 120;
                        shot2->power[0] = attack;
                        shot2->scale[0] = Float(1.0f).bits;
                        shot2->stopped[0] = 0;
                        shot2->word3A0[0] = 0;
                        Element(CShot, active, uint32_t(n5)) = 1;
                    L1:
                        btActStatus().sinceAttack = 0;
                    }
                    SwordDmgCheck1(1.0f, 0);
                }
            }
            else if (motionFrame > 21.0f && motionFrame < 21.5f)
            {
                SndSePlay(401, -1, 0);
                SndSePlay(421, -1, 0);
                *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x1dc28d0);
                frame4 = CFrame_SearchFrame(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x1dc3398);
                if (frame4)
                {
                    CFrame_GetWorldPosition(frame4, frame + 0xb0, frame + 0xd0);
                    setShotVector(frame + 0xc0, 3.5f, asFloat(w.dunEyeYaw), asFloat(w.dunEyePitch));
                    dunShots2 = w.dunShots;
                    i2 = 0;
                    for (;;)
                    {
                        if (i2 >= 12)
                            goto L2;
                        loopTurned();
                        n7 = i2 << 2;
                        shot3 = Pointer<CShot>(n7 + dunShots2);
                        n8 = shot3.address + 976;
                        if (!shot3->active[0])
                            break;
                        i2++;
                    }
                    n9 = dunShots2 + (i2 << 4);
                    sceVu0CopyVector(n9 + 64, frame + 0xb0);
                    sceVu0CopyVector(n9 + 448, frame + 0xc0);
                    shot4 = Pointer<CShot>(n7 + dunShots2);
                    shot4->life[0] = 120;
                    shot4->power[0] = attack;
                    shot4->scale[0] = Float(1.0f).bits;
                    shot4->stopped[0] = 0;
                    shot4->word3A0[0] = 0;
                    Element(CShot, active, uint32_t(n8)) = 1;
                L2:
                    btActStatus().sinceAttack = 0;
                }
                SwordDmgCheck1(1.0f, 0);
            }
            f2 = Float(int(Member(MotionInfo, endFrame, c->keyData + 212)));
            if (motionFrame >= f2 - 2.0f && motionFrame <= f2)
            {
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                if (w.dunTarget)
                    btActStatus().motion = 18;
            }
        }
        if (btActStatus().attackKind != 12)
            return;
        if (!CGamePad_On(0x1cbc540, w.dunActionButton))
            btActStatus().buttonReleased = 1;
        btActStatus().motion = 12;
        w.dunBattleTold = 1;
        if (!btActStatus().buttonReleased)
            return;
        w.dunBattleTold = 1;
        btActStatus().attackKind = 13;
    }

    // void BattleActionDrink(): the main character drinks the item in use: its motion, the item's effect, the HUD.
    DC_OVERLAY_FUNCTION(dun, 0x1dbc600, "BattleActionDrink__Fv", void, BattleActionDrink, ())
    {
        Frame<0x40> frame;
        World &w = world();
        if (btActStatus().attackRunning != 3)
            return;
        int n = frame + 0x20;
        uint64_t chara4And5 = drinkFrame().chara4And5;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x1dc28a0);
        *Pointer<uint64_t>(n + 16) = chara4And5;
        btActStatus().motion = 28;
        Float drinkFrames = asFloat(Pointer<BattleActionDrinkFrame>(frame + 0)->drinkFrames[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)]);
        Float motionFrame = asFloat(charaMain().motionFrame);
        if (motionFrame >= drinkFrames && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1a80)) + drinkFrames)
            SndSePlay(151, -1, 0);
        if (motionFrame >= 10.0f + drinkFrames && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1d14)) + drinkFrames)
        {
            setUnitAmbientAnime(64.0f, 1.0f, 0.0f, 122.0f, 208.0f);
            SndSePlay(19, -1, 0);
        }
        Float f = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[28].endFrame));
        Float motionFrame2 = asFloat(charaMain().motionFrame);
        if (motionFrame2 < f - 1.0f)
            return;
        if (motionFrame2 > f)
            return;
        usedActiveItem(w.dunStatus, Element(ActiveItem, itemIds, uint32_t((activeItem().selectedSlot << 2) + 0x1ec7874)));
        int n2 = w.dunStatus + 17248;
        int n3 = (w.dunItemSlot << 1) + n2;
        int n4 = n3 + 6;
        if (int16_t(Element(CDngStatusData, slotCounts, uint32_t(n3 + 6))) == 1)
        {
            Element(CDngStatusData, slotItems, uint32_t(n3)) = 65535;
            Element(CDngStatusData, slotCounts, uint32_t((w.dunItemSlot << 1) + n2 + 6)) = 0;
        }
        else
            Element(CDngStatusData, slotCounts, uint32_t(n4))--;
        int modelHandle = activeItem().modelHandle;
        if (modelHandle != -1)
            CMainItemModel_DeleteModel(activeItem().modelMan, modelHandle);
        activeItem().modelHandle = -1;
        SndSePlay(440, -1, 0);
        btActStatus().attackRunning = 0;
        btActStatus().padOn = 1;
        w.dunBattleTold = 1;
        btActStatus().attackProtect = 0;
        btActStatus().motion = 0;
        w.dunHudFlag3 = 0;
        w.dunHudFlag4 = 0;
        dngMessMan().messageId = -1;
        dngMessMan().framesLeft = 0;
        dngMessMan().altWindow = 0;
        dngMessMan().word20 = 0;
        dngMessMan().holdFrames = 0;
    }

    // void BattleActionShotRuby(CCharacter *, int, float, int): Ruby's magic shot toward the target, from the eye
    // camera's turn and tilt when it is on.
    DC_OVERLAY_FUNCTION(dun, 0x1dbcf80, "BattleActionShotRuby__FP10CCharacterifi", void, BattleActionShotRuby, (Pointer<CCharacter> a0, int a1, Float a2, int a3))
    {
        Frame<0x70> frame;
        World &w = world();
        Pointer<WeaponHave> nowWeaponHave(w.nowWeaponHave);
        int element = int8_t(nowWeaponHave->element);
        int fptosi2 = fptosi(Float((int16_t(nowWeaponHave->attack) >> 1) + (int16_t(nowWeaponHave->magic) >> 1)) * a2);
        if (StatusErrCheck(8))
            fptosi2 = fptosi2 << 1;
        if (a3)
        {
            if (CSHOT_EFFECT_Set(w.dunShotEffect, 0x1f068b0, 0x1f068c0, 3, element, 0, 0, 1) == -1)
                return;
            CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags));
            CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, w.nowWeaponHave + 28);
            CSHOT_EFFECT_SetDmg(w.dunShotEffect, fptosi2);
            CSHOT_EFFECT_SetRandomRate(w.dunShotEffect, 2.0f);
            CSHOT_EFFECT_SetNoSound(w.dunShotEffect);
            return;
        }
        if (a1)
        {
            *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x1dc28e0);
            CFrame_GetWorldPosition(CFrame_SearchFrame(a0->rootFrame, 0x1dc30e0), 0x1f068b0, frame + 0x60);
            setShotVector(0x1f068c0, 3.5f, asFloat(w.dunEyeYaw), asFloat(w.dunEyePitch));
            rubyEffectVec().destX = (asFloat(rubyEffectVec().destX) + asFloat(rubyEffectPos().x)).bits;
            rubyEffectVec().destY = (asFloat(rubyEffectVec().destY) + asFloat(rubyEffectPos().y)).bits;
            rubyEffectVec().destZ = (asFloat(rubyEffectVec().destZ) + asFloat(rubyEffectPos().z)).bits;
            if (CSHOT_EFFECT_Set(w.dunShotEffect, 0x1f068b0, 0x1f068c0, 3, element, 0, 0, 1) == -1)
                return;
            CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags));
            CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, w.nowWeaponHave + 28);
            CSHOT_EFFECT_SetDmg(w.dunShotEffect, fptosi2);
            return;
        }
        getFramePos(a0->rootFrame, 0x1dc30e0, 0x1f068b0);
        int eFFECT_Set;
        if (!w.dunTarget)
        {
            getCharacterVector(0x1f068c0, 0.0f);
            rubyEffectVec().destX = (asFloat(rubyEffectVec().destX) + asFloat(rubyEffectPos().x)).bits;
            rubyEffectVec().destY = (asFloat(rubyEffectVec().destY) + asFloat(rubyEffectPos().y)).bits;
            rubyEffectVec().destZ = (asFloat(rubyEffectVec().destZ) + asFloat(rubyEffectPos().z)).bits;
            eFFECT_Set = CSHOT_EFFECT_Set(w.dunShotEffect, 0x1f068b0, 0x1f068c0, 3, element, 0, 0, 1);
        }
        else
        {
            sceVu0CopyVector(0x1f068c0, 0x1dc4500);
            eFFECT_Set = CSHOT_EFFECT_Set(w.dunShotEffect, 0x1f068b0, 0x1f068c0, 3, element, 0, 0, 1);
        }
        if (eFFECT_Set == -1)
            return;
        CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags));
        CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, w.nowWeaponHave + 28);
        CSHOT_EFFECT_SetDmg(w.dunShotEffect, fptosi2);
    }

    // void BattleActionThlow(): the main character throws the active item (dunItemSlot) toward the target.
    DC_OVERLAY_FUNCTION(dun, 0x1dbbee0, "BattleActionThlow__Fv", void, BattleActionThlow, ())
    {
        Frame<0xe0> frame;
        World &w = world();
        Float angle = CCameraFollow_GetAngle(w.dunCamera);
        if (btActStatus().attackRunning == 2)
        {
            if (bombInfo().aiming)
            {
                if (CGamePad_On(0x1cbc540, 128))
                {
                    Float lXf = CGamePad_GetLXf(0x1cbc540);
                    Float lYf = CGamePad_GetLYf(0x1cbc540);
                    sceVu0CopyVector(frame + 0x40, 0x1ea1d30);
                    uint64_t cos2 = cos(fptodp(angle));
                    uint64_t dpmul2 = dpmul(fptodp(lXf), cos2);
                    uint64_t dpadd2 = dpadd(fptodp(asFloat(bombInfo().targetX)), dpmul2);
                    Pointer<FVector>(frame + 0x50)->x = dptofp(dpadd(dpadd2, fptodp(lYf * sinf(angle)))).bits;
                    uint64_t cos3 = cos(fptodp(angle));
                    uint64_t dpmul3 = dpmul(fptodp(lYf), cos3);
                    uint64_t dpadd3 = dpadd(fptodp(asFloat(bombInfo().targetZ)), dpmul3);
                    Float dptofp2 = dptofp(dpsub(dpadd3, fptodp(lXf * sinf(angle))));
                    int n = frame + 0x58;
                    Member(FVector, z, uint32_t(n)) = dptofp2.bits;
                    Member(FVector, y, frame + 0x54) = bombInfo().targetY;
                    Member(FVector, w, frame + 0x5c) = Float(1.0f).bits;
                    Float distVector2 = DistVector2(frame + 0x50, frame + 0x40);
                    if (distVector2 >= 30.0f && distVector2 <= 120.0f)
                        sceVu0CopyVector(0x1eb62f0, frame + 0x50);
                    Float atan2f2 = atan2f(asFloat(Pointer<FVector>(frame + 0x50)->x) - asFloat(Pointer<FVector>(frame + 0x40)->x), asFloat(Member(FVector, z, uint32_t(n))) - asFloat(Member(FVector, z, frame + 0x48)));
                    Float unitRotation2 = unitRotation(w.dunMainChara, atan2f2);
                    CFrame_SetRotation(w.dunMainChara, 0.0f, unitRotation2, 0.0f);
                    btActStatus().motion = 26;
                }
                else
                {
                    bombInfo().aiming = 0;
                    bombInfo().throwStep = 1;
                    btActStatus().motion = 27;
                }
            }
            if (bombInfo().throwStep == 1)
            {
                int n2 = frame + 0x60;
                uint64_t chara4And5 = throwReleaseFrame().chara4And5;
                *Pointer<Quad>(n2) = *Pointer<Quad>(0x1dc2860);
                *Pointer<uint64_t>(n2 + 16) = chara4And5;
                Float motionFrame = asFloat(charaMain().motionFrame);
                if (motionFrame >= asFloat(Pointer<BattleActionThlowFrame>(frame + 0)->releaseFrames[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)]) && motionFrame <= Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[27].endFrame)))
                {
                    SndSePlay(150, -1, 0);
                    int n3 = w.dunStatus + 17248;
                    int n4 = (w.dunItemSlot << 1) + n3;
                    int n5 = n4 + 6;
                    if (int16_t(Element(CDngStatusData, slotCounts, uint32_t(n4 + 6))) == 1)
                    {
                        Element(CDngStatusData, slotItems, uint32_t(n4)) = 65535;
                        Element(CDngStatusData, slotCounts, uint32_t((w.dunItemSlot << 1) + n3 + 6)) = 0;
                    }
                    else
                        Element(CDngStatusData, slotCounts, uint32_t(n5))--;
                    if (!w.dunTarget)
                    {
                        int modelHandle = activeItem().modelHandle;
                        if (modelHandle != -1)
                            CMainItemModel_DeleteModel(activeItem().modelMan, modelHandle);
                        activeItem().modelHandle = -1;
                        *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x1dc2880);
                        CFrame_GetWorldPosition(CFrame_SearchFrame(charaMain().rootFrame, 0x1dc3390), frame + 0x90, frame + 0xa0);
                        DistVector2(frame + 0x90, 0x1eb62f0);
                        ParabolicInitialVector(frame + 0x80, frame + 0x90, 0x1eb62f0, asFloat(*Pointer<uint32_t>(0x2a1d10)), 20.0f);
                        int n6 = frame + 0x80;
                        sceVu0ScaleVectorXYZ(n6, n6, asFloat(*Pointer<uint32_t>(0x2a1bcc)));
                        if (activeItem().modelHandle == 0xffffffff)
                            CMainItemModel_SetThrowModel(activeItem().modelMan, Element(ActiveItem, slotModels, uint32_t((activeItem().selectedSlot << 2) + 0x1ec7884)), frame + 0x90, frame + 0x80);
                        bombInfo().throwStep++;
                    }
                    else
                    {
                        int modelHandle2 = activeItem().modelHandle;
                        if (modelHandle2 != -1)
                            CMainItemModel_DeleteModel(activeItem().modelMan, modelHandle2);
                        activeItem().modelHandle = -1;
                        *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(0x1dc2890);
                        int frame2 = CFrame_SearchFrame(charaMain().rootFrame, 0x1dc3390);
                        if (frame2)
                            CFrame_GetWorldPosition(frame2, frame + 0xc0, frame + 0xd0);
                        Pointer<FVector>(frame + 0xb0)->x = (asFloat(btActStatus().tipX) - asFloat(Pointer<FVector>(frame + 0xc0)->x)).bits;
                        int n7 = frame + 0xb4;
                        Member(FVector, y, uint32_t(n7)) = (5.0f + (asFloat(btActStatus().tipY) - asFloat(Member(FVector, y, frame + 0xc4)))).bits;
                        int n8 = frame + 0xb8;
                        Member(FVector, z, uint32_t(n8)) = (asFloat(btActStatus().tipZ) - asFloat(Member(FVector, z, frame + 0xc8))).bits;
                        int n9 = frame + 0xb0;
                        sceVu0Normalize(n9, n9);
                        Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) * 4.5f).bits;
                        Member(FVector, y, uint32_t(n7)) = (asFloat(Member(FVector, y, uint32_t(n7))) * 4.5f).bits;
                        Member(FVector, z, uint32_t(n8)) = (asFloat(Member(FVector, z, uint32_t(n8))) * 4.5f).bits;
                        if (activeItem().modelHandle == 0xffffffff)
                            CMainItemModel_SetThrowModel(activeItem().modelMan, Element(ActiveItem, slotModels, uint32_t((activeItem().selectedSlot << 2) + 0x1ec7884)), frame + 0xc0, frame + 0xb0);
                        bombInfo().throwStep++;
                    }
                }
                btActStatus().motion = 27;
            }
            if (bombInfo().throwStep == 2)
            {
                btActStatus().motion = 27;
                Float f = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[27].endFrame));
                Float motionFrame2 = asFloat(charaMain().motionFrame);
                if (motionFrame2 >= f - 2.0f && motionFrame2 <= f)
                {
                    btActStatus().attackRunning = 0;
                    btActStatus().padOn = 1;
                    btActStatus().effectState = 0;
                    w.dunBattleTold = 1;
                    if (w.dunTarget)
                        btActStatus().motion = 18;
                    btActStatus().attackProtect = 0;
                    btActStatus().motion = 0;
                }
            }
        }
    }

    // void BattleActionPlay_Ruby(CCharacter *, int): Ruby's attack: her magic charged and shot (dunRubyShot).
    DC_OVERLAY_FUNCTION(dun, 0x1dbd350, "BattleActionPlay_Ruby__FP10CCharacteri", void, BattleActionPlay_Ruby, (Pointer<CCharacter> a0, int a1))
    {
        Frame<0x90> frame;
        World &w = world();
        Float motionFrame = asFloat(a0->motionFrame);
        int element = int8_t(Pointer<WeaponHave>(w.nowWeaponHave)->element);
        if (btActStatus().attackKind == 11)
        {
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 11;
            w.dunRubyShot = -1;
            if (!a1)
            {
                if (motionFrame >= 126.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cd4)) && !btActStatus().buttonReleased)
                {
                    btActStatus().motion = 14;
                    btActStatus().attackKind = 14;
                    btActStatus().attackScale = 0;
                    int frame2 = CFrame_SearchFrame(a0->rootFrame, 0x1dc3390);
                    w.dunRubyShot = CSHOT_EFFECT_Set(w.dunShotEffect, frame + 0x50, frame + 0x60, 3, element, 0, frame2, 0);
                    CSHOT_EFFECT_SetLoop(w.dunShotEffect, 1);
                }
                if (motionFrame >= 128.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cd8)))
                {
                    BattleActionShotRuby(a0, a1, 1.0f, 0);
                    btActStatus().sinceAttack = 0;
                    SwordDmgCheck1(asFloat(*Pointer<uint32_t>(0x2a1bcc)), 0);
                    SndSePlay(400, -1, 0);
                    SndSePlay(420, -1, 0);
                }
            }
            else
            {
                if (motionFrame >= 126.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cd4)) && !btActStatus().buttonReleased)
                {
                    btActStatus().motion = 14;
                    btActStatus().attackKind = 14;
                    btActStatus().attackScale = 0;
                    int frame3 = CFrame_SearchFrame(a0->rootFrame, 0x1dc3390);
                    w.dunRubyShot = CSHOT_EFFECT_Set(w.dunShotEffect, frame + 0x70, frame + 0x80, 3, element, 0, frame3, 0);
                    CSHOT_EFFECT_SetLoop(w.dunShotEffect, 1);
                }
                if (motionFrame >= 128.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cd8)))
                {
                    BattleActionShotRuby(a0, a1, 1.0f, 0);
                    btActStatus().sinceAttack = 0;
                    SwordDmgCheck1(asFloat(*Pointer<uint32_t>(0x2a1bcc)), 0);
                    SndSePlay(400, -1, 0);
                    SndSePlay(420, -1, 0);
                }
            }
            Float f = Float(int(Member(MotionInfo, endFrame, a0->keyData + 180)));
            if (motionFrame >= f - 1.0f && motionFrame <= f)
            {
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                if (w.dunTarget && !a1)
                    btActStatus().motion = 18;
            }
        }
        if (btActStatus().attackKind == 14)
        {
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 14;
            SndSeSeqPlayStop(403, 5, 0);
            Float f2 = asFloat(btActStatus().attackScale) + 1.0f;
            btActStatus().attackScale = f2.bits;
            if (f2 >= 60.0f)
                btActStatus().attackScale = Float(60.0f).bits;
            Float attackScale = asFloat(btActStatus().attackScale);
            if (attackScale >= 58.0f && attackScale < 58.5f)
                setUnitAmbientAnime(15.0f, 1.0f, 0.0f, 122.0f, 208.0f);
            if (btActStatus().buttonReleased)
            {
                btActStatus().attackKind = 16;
                btActStatus().gauge = 0;
            }
        }
        if (btActStatus().attackKind != 16)
            return;
        btActStatus().motion = 16;
        if (asFloat(btActStatus().attackScale) < 60.0f)
        {
            if (motionFrame >= asFloat(*Pointer<uint32_t>(0x2a1ce8)) && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cdc)))
            {
                int dunRubyShot = w.dunRubyShot;
                if (dunRubyShot != -1)
                {
                    CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot);
                    w.dunRubyShot = -1;
                }
            }
            if (motionFrame >= asFloat(*Pointer<uint32_t>(0x2a1ce8)) && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cec)))
            {
                BattleActionShotRuby(a0, a1, 1.5f, 0);
                btActStatus().sinceAttack = 0;
                SwordDmgCheck1(asFloat(*Pointer<uint32_t>(0x2a1af8)), 0);
                SndSePlay(400, -1, 0);
                SndSePlay(422, -1, 0);
            }
        }
        else
        {
            if (motionFrame >= 216.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cdc)))
            {
                int dunRubyShot2 = w.dunRubyShot;
                if (dunRubyShot2 != -1)
                {
                    CSHOT_EFFECT_OffEffect(w.dunShotEffect, dunRubyShot2);
                    w.dunRubyShot = -1;
                }
            }
            if (!a1)
            {
                if (motionFrame >= 216.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1ce0)))
                {
                    BattleActionShotRuby(a0, a1, asFloat(*Pointer<uint32_t>(0x2a1acc)), 0);
                    BattleActionShotRuby(a0, a1, asFloat(*Pointer<uint32_t>(0x2a1acc)), 1);
                    btActStatus().sinceAttack = 0;
                    SwordDmgCheck1(asFloat(*Pointer<uint32_t>(0x2a1c74)), 0);
                    SndSePlay(400, -1, 0);
                    SndSePlay(422, -1, 0);
                }
            }
            else if (motionFrame >= 216.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1ce4)))
            {
                BattleActionShotRuby(a0, a1, asFloat(*Pointer<uint32_t>(0x2a1acc)), 0);
                BattleActionShotRuby(a0, a1, asFloat(*Pointer<uint32_t>(0x2a1acc)), 1);
                btActStatus().sinceAttack = 0;
                SwordDmgCheck1(asFloat(*Pointer<uint32_t>(0x2a1c74)), 0);
                SndSePlay(400, -1, 0);
                SndSePlay(422, -1, 0);
            }
        }
        Float f3 = Float(int(Member(MotionInfo, endFrame, a0->keyData + 260)));
        if (motionFrame < f3 - 1.0f)
            return;
        if (motionFrame > f3)
            return;
        btActStatus().effectState = 0;
        btActStatus().motion = 0;
        btActStatus().attackRunning = 0;
        if (!w.dunTarget)
            return;
        if (a1)
            return;
        btActStatus().motion = 18;
    }

    // void LoadWeapon2(uint *, uint *, uint *, int, int): the dungeon's weapon model loaded.
    DC_OVERLAY_FUNCTION(dun, 0x1db9840, "LoadWeapon2__FPUiPUiPUiii", void, LoadWeapon2, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0x120> frame;
        World &w = world();
        int n = frame + 0x60;
        uint64_t dword10 = loadWeapon2Table().dword10;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x1dc27b0);
        *Pointer<uint64_t>(n + 16) = dword10;
        int n2 = frame + 0x80;
        uint64_t chara4And5 = dunCharaFirstWeapon().chara4And5;
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x1dc27d0);
        *Pointer<uint64_t>(n2 + 16) = chara4And5;
        int n3 = a3 << 2;
        if (a4)
        {
            CTextureManager_DeleteTextureBlock(0x1c75870, 29);
            CTextureManager_DeleteTextureBlock(0x1c75870, 16);
            CTextureManager_CleanUpBuffer(0x1c75870);
            CTextureManager_CleanUpTextureList(0x1c75870);
            weaponModelBuffer().used = 0;
            wEffectModelBuffer().used = 0;
        }
        BtGetWeaponNamePath2(frame + 0xa0, frame + 0xe0, a3, 0);
        CCharacter_Initialize(0x1ea63e0);
        CCharacter_LoadPackData3(0x1ea63e0, a0, frame + 0xe0, 0x1f06670, 29, 0x1f06670, 1, 0);
        BtGetWeaponNamePath2(frame + 0xa0, frame + 0xe0, a3, 1);
        CCharacter_Initialize(0x1ea5230);
        CCharacter_LoadPackData3(0x1ea5230, a1, frame + 0xe0, 0x1f06670, 29, 0x1f06670, 1, 0);
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        int chara = int8_t(dunStatus->chara);
        int weaponSlots = int8_t(Pointer<CDngStatusData>(chara + dunStatus.address)->weaponSlots[0]);
        BtGetWeaponNamePath2(frame + 0xa0, frame + 0xe0, a3, int16_t(Pointer<WeaponHave>((((weaponSlots << 5) - weaponSlots) << 3) + (chara * 2728 + dunStatus.address) + 17676)->weaponId) - Pointer<LoadWeapon2Frame>(n3 + (frame + 0))->firstWeapons[0]);
        CCharacter_Initialize(0x1ea4080);
        CCharacter_LoadPackData3(0x1ea4080, a2, frame + 0xe0, 0x1f06670, 29, 0x1f06670, 1, 0);
        EquipWeaponFrame(0x1ea4080, a3, w.dunWeaponFlag);
        int used = weaponModelBuffer().used;
        wEffectModelBuffer().base = weaponModelBuffer().base + (used << 4);
        wEffectModelBuffer().size = 210000 - charaModelBuffer().used - used;
        wEffectModelBuffer().used = 0;
        Pointer<CDngStatusData> dunStatus2(w.dunStatus);
        int chara2 = int8_t(dunStatus2->chara);
        int weaponSlots2 = int8_t(Pointer<CDngStatusData>(chara2 + dunStatus2.address)->weaponSlots[0]);
        MenuWeaponSpSet(w.dunPlayerChara, dunStatus2.address + chara2 * 2728 + (((weaponSlots2 << 5) - weaponSlots2) << 3) + 17676);
        btActStatus().gauge = Float(100.0f).bits;
        btActStatus().ozumondPending = 0;
    }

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
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[22] = f[12];
        r[16] = r[4];
        r[6].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[6].uw[0])));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[4].uw[0] + r[6].uw[0]) + 0x4340)));
        r[3].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx((r[6].uw[0] + r[2].uw[0]) + r[3].uw[0]);
        r[17].ud[0] = sx(r[2].uw[0] + 0x450c);
        f[20] = DC_MEMBER(WeaponHave, whp, call.ram, r[2].uw[0] + 0x451c);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, maxWhp, call.ram, r[2].uw[0] + 0x4518)));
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
            f[0] = DC_FIELD(WeaponHave, whp, call.ram, r[17].uw[0]);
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
            r[1].ud[0] = 0x1ea0000;
            dngMessMan(call.ram).messageId = 0xb8;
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
                f[12] = 0x3fc00000;
                r[2].ud[0] = 0x1ec0000;
                r[4].ud[0] = 0x1ebdae0;
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[6].ud[0] = sx(call.sp() + 0x40);
                r[7].ud[0] = 4;
                f[13] = gpWord(call, -0x7bec);
                f[14] = f[13];
                f[15] = gpWord(call, -0x7d70);
                r[8].ud[0] = 0x20;
                f[16] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x74);
                if (call.callGuest(8, 0x1b2e90, 0x1db9cfc)) // CHitMark::Set
                    return;
            }
        L1db9cfc:
            r[3].ud[0] = 1;
            if (r[16].ud[0] == r[3].ud[0])
            {
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, world().dunStatus)));
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = 0x1ea63e0;
                r[6].ud[0] = sx(w.dunWeaponFlag);
                if (call.callGuest(8, 0x1db9660, 0x1db9d24)) // EquipWeaponFrame
                    return;
            L1db9d24:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, world().dunStatus)));
                r[3].ud[0] = 5;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 56) >> 56);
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
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, world().dunStatus)));
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = 0x1ea5230;
                r[6].ud[0] = sx(w.dunWeaponFlag);
                if (call.callGuest(8, 0x1db9660, 0x1db9d90)) // EquipWeaponFrame
                    return;
            L1db9d90:
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, world().dunStatus)));
                r[3].ud[0] = 5;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0] << 56) >> 56);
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
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x80, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1db9b30, 0x1db9b94, 0x1db9ba4, 0x1db9bb0, 0x1db9bc4, 0x1db9c08, 0x1db9c3c, 0x1db9c4c,
                            0x1db9c90, 0x1db9ca8, 0x1db9cc4, 0x1db9cfc, 0x1db9d24, 0x1db9d90);

    // void BattleActionOn_Jinn(): the Jinn character's action started.
    DC_OVERLAY_FUNCTION(dun, 0x1dbc8a0, "BattleActionOn_Jinn__Fv", void, BattleActionOn_Jinn, ())
    {
        if (btActStatus().attackRunning)
            return;
        if (fptosi(asFloat(btActStatus().gauge)) != 100)
            return;
        btActStatus().buttonReleased = 0;
        btActStatus().attackScale = 0;
        btActStatus().attackKind = 11;
        btActStatus().attackRunning = 1;
        btActStatus().gauge = 0;
        world().dunBattleTold = 1;
        SndSePlay(400, -1, 0);
    }

    // void BattleActionOn_Ruby(): Ruby's action started.
    DC_OVERLAY_FUNCTION(dun, 0x1dbcf00, "BattleActionOn_Ruby__Fv", void, BattleActionOn_Ruby, ())
    {
        if (btActStatus().attackRunning)
            return;
        if (fptosi(asFloat(btActStatus().gauge)) != 100)
            return;
        btActStatus().buttonReleased = 0;
        btActStatus().attackKind = 11;
        btActStatus().attackRunning = 1;
        btActStatus().gauge = 0;
        btActStatus().attackScale = 0;
        world().dunBattleTold = 1;
    }

    // void EquipWeaponFrame(CCharacter *, int, int): the weapon put on the character's frame, its colour set.
    DC_OVERLAY_FUNCTION(dun, 0x1db9660, "EquipWeaponFrame__FP10CCharacterii", void, EquipWeaponFrame, (int a0, int a1, int a2))
    {
        World &w = world();
        w.dunPlayerChara = a0;
        int frame;
        if (a2 && a1 == 1)
            frame = CFrame_SearchFrame(charaHand().rootFrame, 0x1dc30d8);
        else
            frame = CFrame_SearchFrame(charaMain().rootFrame, 0x1dc30e0);
        if (!frame)
        {
            at_104698(0x1dc30f0);
            return;
        }
        Pointer<CCharacter> dunPlayerChara(w.dunPlayerChara);
        callAt<void>(Pointer<CCharacterVtbl>(dunPlayerChara->vtable)->setPositionXyz, int(dunPlayerChara.address), Float(0.0f), Float(0.0f), Float(0.0f));
        Pointer<CCharacter> dunPlayerChara2(w.dunPlayerChara);
        callAt<void>(Pointer<CCharacterVtbl>(dunPlayerChara2->vtable)->setRotationXyz, int(dunPlayerChara2.address), Float(0.0f), Float(0.0f), Float(0.0f));
        int n = frame;
        CFrame_SetReference(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, n);
        Pointer<CCharacter> dunPlayerChara3(w.dunPlayerChara);
        callAt<void>(Pointer<CCharacterVtbl>(dunPlayerChara3->vtable)->step, int(dunPlayerChara3.address), n);
        for (int i = 0; turn(i < 32); i++)
            Element(CWeaponFx, words490, uint32_t((i << 2) + 0x1e593d0)) = 0;
        weaponFx().colorR2 = 64;
        weaponFx().colorR = 64;
        weaponFx().colorG2 = 64;
        weaponFx().colorG = 64;
        weaponFx().colorB2 = 64;
        weaponFx().colorB = 64;
        weaponFx().glowR2 = 6;
        weaponFx().glowR = 6;
        weaponFx().glowG2 = 6;
        weaponFx().glowG = 6;
        weaponFx().glowB2 = 6;
        weaponFx().glowB = 6;
        weaponFx().word520 = 0;
        weaponFx().word524 = 0;
        CWeaponEffect_InitSet(0x1e58f40, Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x1dc2f98, 0x1dc2fa0);
        SetWeaponColor();
    }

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
        for (;;)
        {
        L1db936c:
            r[2].ud[0] = 0x1f00000;
            r[3].ud[0] = sx(0x1f066e0u + (r[6].uw[0] << 4));
            r[2].ud[0] = sx(r[4].uw[0] + (r[6].uw[0] << 2));
            DC_ELEMENT(CMonstorUnit, allocs, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1db938c:
            r[2].ud[0] = sd(r[6].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1db936c))
                return;
        }
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(CMonstorUnit, pendingEvent, call.ram, r[4].uw[0]) = r[2].uw[0];
        if (call.callGuest(8, 0x1df9f0, 0x1db93a8)) // CMonstorUnit::CleanViewMonstor
            return;
    L1db93a8:
        if (call.callGuest(8, 0x1e67a0, 0x1db93b0)) // BtSetEventExtendTable
            return;
    L1db93b0:
        r[16] = {};
        goto L1db93e8;
        for (;;)
        {
        L1db93bc:
            r[3].ud[0] = sx(((((r[16].uw[0] << 2) + r[16].uw[0]) << 1) + r[16].uw[0]) << 3);
            r[2].ud[0] = 0x1d90000;
            r[2].ud[0] = 0x1d88c80;
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            if (call.callGuest(8, 0x1670d0, 0x1db93e4)) // CTexAnimeData::Initialize
                return;
        L1db93e4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1db93e8:
            r[2].ud[0] = sd(r[16].ud[0]) < 320 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1db93bc))
                return;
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
        for (;;)
        {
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
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1db9488))
                return;
        }
        r[16] = {};
        if (r[17].ud[0] == 0)
        {
            r[3].ud[0] = sx(world().dunNumber << 2);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x2917b0u + r[3].uw[0]);
            r[17].ud[0] = sx(DC_ELEMENT(DunMonsterTables, tables, call.ram, r[2].uw[0]));
        }
        else
        {
            r[3].ud[0] = sx(world().dunNumber << 2);
            r[2].ud[0] = 0x290000;
            r[2].ud[0] = sx(0x2917d0u + r[3].uw[0]);
            r[17].ud[0] = sx(DC_ELEMENT(DunMonsterTables, tables2, call.ram, r[2].uw[0]));
        }
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, floor, call.ram, world().dunStatus)));
        r[2].ud[0] = sx(((r[3].uw[0] << 3) - r[3].uw[0]) << 4);
        r[17].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[18] = {};
        goto L1db955c;
    L1db9518:
        r[6].ud[0] = sx(word(call, ((((r[18].uw[0] << 1) + r[18].uw[0]) << 2) + r[17].uw[0]) + 0x4));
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
    DC_OVERLAY_FUNCTION(dun, 0x1dbfd10, "DrawTargetLife__Fv", void, DrawTargetLife, ())
    {
        Frame<0x60> frame;
        World &w = world();
        if (!enemyLifeGage().targetSet)
            return;
        if (!enemyLifeGage().barEnabled)
            return;
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        if (configData->targetLife)
            return;
        int n = enemyLifeGage().gaugeX - 32;
        enemyLifeGage().gaugeY = (int(enemyLifeGage().gaugeY) >> 1) << 1;
        int fptosi2 = fptosi(64.0f / Float(int(enemyLifeGage().lifeMax)) * Float(int(enemyLifeGage().lifeNow)));
        if (n >= 577)
            return;
        if (n < 0)
            return;
        int gaugeY = enemyLifeGage().gaugeY;
        if (gaugeY >= 481)
            return;
        if (gaugeY < 0)
            return;
        Pointer<IntRect>(frame + 0x30)->x = n - 1;
        Member(IntRect, y, frame + 0x34) = gaugeY - 1;
        Member(IntRect, w, frame + 0x38) = 66;
        Member(IntRect, h, frame + 0x3c) = 6;
        set2DSpriteC4(0, frame + 0x30, 0x2a2308, 0x2a230c, 0x2a2308, 0x2a230c);
        int gaugeY2 = enemyLifeGage().gaugeY;
        Pointer<IntRect>(frame + 0x40)->x = n;
        Member(IntRect, y, frame + 0x44) = gaugeY2;
        Member(IntRect, w, frame + 0x48) = 64;
        Member(IntRect, h, frame + 0x4c) = 4;
        set2DSpriteC4(0, frame + 0x40, 0x2a2310, 0x2a2310, 0x2a2310, 0x2a2310);
        int gaugeY3 = enemyLifeGage().gaugeY;
        Pointer<IntRect>(frame + 0x50)->x = n;
        Member(IntRect, y, frame + 0x54) = gaugeY3;
        Member(IntRect, w, frame + 0x58) = fptosi2;
        Member(IntRect, h, frame + 0x5c) = 4;
        set2DSpriteC4(0, frame + 0x50, 0x2a2300, 0x2a2304, 0x2a2300, 0x2a2304);
    }

    // EquipReAttach(CCharacter *, int): it calls CFrame::SearchFrame, CFrame::SetReference.
    DC_OVERLAY_FUNCTION(dun, 0x1db9590, "EquipReAttach__FP10CCharacteri", int, EquipReAttach, (Pointer<CCharacter> a0, int a1))
    {
        int frame;
        if (a1)
            frame = CFrame_SearchFrame(charaHand().rootFrame, 0x1dc30d8);
        else
            frame = CFrame_SearchFrame(charaMain().rootFrame, 0x1dc30e0);
        callAt<void>(Pointer<CCharacterVtbl>(a0->vtable)->setPositionXyz, int(a0.address), Float(0.0f), Float(0.0f), Float(0.0f));
        int n = callAt<int>(Pointer<CCharacterVtbl>(a0->vtable)->setRotationXyz, int(a0.address), Float(0.0f), Float(0.0f), Float(0.0f));
        CFrame_SetReference(a0->rootFrame, frame);
        return n;
    }
}
