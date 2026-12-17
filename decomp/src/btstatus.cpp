// The battle's status effects on the active character: the healing water (HealingWater: in a heal zone or the
// water, every 11 frames its drink and life up (CUserStatus::AddDrink / AddNowLife, 255 each), and while life is
// not full the heal effect and sound once; out of it, the unit's ambient pulse ended), the alarm's colour pulse
// (BtStatusAlarmInit / BtStatusAlarmAnime), and a status error's damage (BtStatusErrStep: status 0x10 takes 4% of
// the max life every 180 frames). Their
// timers, and the water splashes' spawn timer (WaterSplash_Init, StepWaterLing), left guest RAM for the native
// world (world.h: healWater..., btAlarmPhase, btErrFrames, waterSplashTimer); the alarm's alpha
// and colour table (gp - 0x6C60, - 0x6C58..) stay in guest RAM (the status draw reads them).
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
        constexpr uint32_t kSinf = 0x11d8a0, kFptosi = 0x1110b0;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint64_t sbyte(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, a}));
        }
        uint64_t shalf(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int16_t>{call.ram, a}));
        }
        void load128(const Call &call, int n, uint32_t a)
        {
            for (uint32_t i = 0; i < 4; ++i)
                call.ctx->r[n].uw[i] = word(call, a + i * 4);
        }
        void store128(const Call &call, uint32_t a, int n)
        {
            for (uint32_t i = 0; i < 4; ++i)
                word(call, a + i * 4) = call.ctx->r[n].uw[i];
        }
    }

    // void HealingWater(): see above. The battle at gp - 0x6388 (its active character the byte at + 4; its life and max
    // life the halves at + 6 / + 0x12 + 2 * chara); 0x1EC5050 the effect's busy flag, CHealEffect at 0x1EC4B40 placed
    // at the character (0x121830 from 0x1EA1D30 into sp + 0x20), sound 0x1B8; setUnitAmbientAnime(60, 1, 0, 122, 208)
    // when it ends.
    DC_ROUTINE(0x1af980, "HealingWater__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1af994: goto zone;
        case 0x1af9a4: goto water;
        case 0x1af9d8: goto hp;
        case 0x1af9f4: goto wp;
        case 0x1afa50: goto placed;
        case 0x1afa64: goto set;
        case 0x1afa78: goto sounded;
        case 0x1afac0: goto pulsed;
        default: break;
        }
        call.open(0x30, saves);
        if (call.callGuest(8, 0x1af6e0, 0x1af994)) // CheckHealZone
            return;
    zone:
        if (r[2].ud[0] != 0)
            goto healing;
        if (call.callGuest(8, 0x1af3b0, 0x1af9a4)) // CheckHealingWater
            return;
    water:
        if (r[2].ud[0] == 0)
            goto out;
    healing:
        r[3].ud[0] = sx(w.healWaterTime);
        if (sd(r[3].ud[0]) > 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] - 1);
            w.healWaterTime = r[3].uw[0];
            goto effect;
        }
        r[4].ud[0] = sx(gpWord(call, -0x6388));
        r[16].ud[0] = sbyte(call, r[4].uw[0] + 4);
        r[2].ud[0] = 0x437f0000;
        f[12] = 0x437f0000; // 255.0f
        r[5] = r[16];
        r[6].ud[0] = 0xff;
        if (call.callGuest(8, 0x1be510, 0x1af9d8))
            return;
    hp:
        r[2].ud[0] = 0x437f0000;
        f[12] = 0x437f0000;
        r[4].ud[0] = sx(gpWord(call, -0x6388));
        r[5] = r[16];
        r[6].ud[0] = 0xff;
        if (call.callGuest(8, 0x1be710, 0x1af9f4))
            return;
    wp:
        r[3].ud[0] = 10;
        w.healWaterTime = 10;
    effect:
        r[1].ud[0] = 0x1ec0000;
        r[3].ud[0] = sx(word(call, 0x1ec5050));
        if (r[3].ud[0] != 0)
            goto busy;
        r[4].ud[0] = sx(gpWord(call, -0x6388));
        r[3].ud[0] = sbyte(call, r[4].uw[0] + 4);
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = shalf(call, r[3].uw[0] + 6);
        r[3].ud[0] = shalf(call, r[3].uw[0] + 0x12);
        if (r[3].ud[0] == r[4].ud[0])
            goto out;
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = sx(0x1ea1d30);
        if (call.callGuest(8, 0x121830, 0x1afa50))
            return;
    placed:
        r[2].ud[0] = 0x1ec0000;
        r[4].ud[0] = sx(0x1ec4b40);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1b2900, 0x1afa64)) // CHealEffect::Set
            return;
    set:
        r[4].ud[0] = 0x1b8;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x1afa78))
            return;
    sounded:
        r[3].ud[0] = 1;
        w.healWaterOn = 1;
        goto out;
    busy:
        r[3].ud[0] = sx(w.healWaterOn);
        if (r[3].ud[0] == 0)
            goto out;
        r[2].ud[0] = 0x42700000;
        f[12] = 0x42700000; // 60
        r[2].ud[0] = 0x3f800000;
        f[13] = 0x3f800000; // 1
        f[14] = 0;
        r[2].ud[0] = 0x42f40000;
        f[15] = 0x42f40000; // 122
        r[2].ud[0] = 0x43500000;
        f[16] = 0x43500000; // 208
        if (call.callGuest(8, 0x1dc1000, 0x1afac0)) // setUnitAmbientAnime
            return;
    pulsed:
        w.healWaterOn = 0;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1af980, 0x1af994, 0x1af9a4, 0x1af9d8, 0x1af9f4, 0x1afa50, 0x1afa64, 0x1afa78, 0x1afac0);

    // void BtStatusAlarmInit(): the alpha 0x80, the phase 0, the colour table's 32 bytes (gp - 0x6C58..).
    DC_ROUTINE(0x1b0260, "BtStatusAlarmInit__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        static constexpr uint8_t kColours[32] = {0x40, 0xc1, 0x82, 0x80, 0xff, 0x80, 0x00, 0x80, 0xff, 0x00, 0xc6,
                                                 0x80, 0xff, 0x00, 0x00, 0x80, 0x00, 0x81, 0xff, 0x80, 0xff, 0x20,
                                                 0x00, 0x80, 0x3f, 0x00, 0x31, 0x80, 0x3f, 0x00, 0x00, 0x80};
        r[5].ud[0] = 0x80;
        gpWord(call, -0x6c60) = 0x80;
        world().btAlarmPhase = 0;
        for (uint32_t i = 0; i < 32; ++i)
            *Ptr<uint8_t>{call.ram, call.gpRelative(-0x6c58) + i} = kColours[i];
        r[3].ud[0] = 0x31;
        r[4].ud[0] = 0x3f;
    }

    // void BtStatusAlarmAnime(): the phase on by gp - 0x7A58's (wrapped at gp - 0x7F50's, 2 pi); the alpha and the
    // table's byte 0x0F (gp - 0x6C49) 0xC0 - (int)(2 * 64 * sin(phase)).
    DC_ROUTINE(0x1b0320, "BtStatusAlarmAnime__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1b0364: goto sine1;
        case 0x1b038c: goto alpha;
        case 0x1b03a4: goto sine2;
        case 0x1b03cc: goto colour;
        default: break;
        }
        call.open(0x10, saves);
        f[1] = w.btAlarmPhase;
        f[0] = gpWord(call, -0x7a58);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        w.btAlarmPhase = f[0];
        f[1] = gpWord(call, -0x7f50);
        call.leaveCondition(bozo::ps2f::lt(f[0], f[1]));
        if (!bozo::ps2f::lt(f[0], f[1]))
        {
            f[0] = w.btAlarmPhase;
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            w.btAlarmPhase = f[0];
        }
        f[12] = w.btAlarmPhase;
        if (call.callGuest(8, kSinf, 0x1b0364))
            return;
    sine1:
        r[2].ud[0] = 0x42800000;
        f[1] = 0x42800000; // 64
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = 0x40000000; // 2
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, kFptosi, 0x1b038c))
            return;
    alpha:
        r[3].ud[0] = 0xc0;
        r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        gpWord(call, -0x6c60) = r[2].uw[0];
        f[12] = w.btAlarmPhase;
        if (call.callGuest(8, kSinf, 0x1b03a4))
            return;
    sine2:
        r[2].ud[0] = 0x42800000;
        f[1] = 0x42800000;
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = 0x40000000;
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, kFptosi, 0x1b03cc))
            return;
    colour:
        r[3].ud[0] = 0xc0;
        r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        *Ptr<uint8_t>{call.ram, call.gpRelative(-0x6c49)} = static_cast<uint8_t>(r[3].uw[0]);
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1b0320, 0x1b0364, 0x1b038c, 0x1b03a4, 0x1b03cc);

    // void BtStatusErrStep(): with the active character's status 0x10 (its word at battle + 0x42C8 + 4 * chara), every
    // 180 frames its life down by its max life (the half at + 6 + 2 * chara) times gp - 0x7F90's double 0.04 (litodp,
    // dpmul, dptoli; CUserStatus::AddNowLife with 10.0f), the damage shown (HitValueEntry over gp - 0x6220's with the
    // colours at 0x26B060 and the character's place among the five at 0x26B040, 0x1EA1DDC's frame). Then
    // BtStatusErrColorSet.
    DC_ROUTINE(0x1b1a50, "BtStatusErrStep__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b1ac0: goto converted;
        case 0x1b1ad0: goto multiplied;
        case 0x1b1adc: goto damage;
        case 0x1b1b08: goto hit;
        case 0x1b1b6c: goto tail;
        case 0x1b1b88: goto out;
        default: break;
        }
        call.open(0x70, saves);
        r[17].ud[0] = sx(gpWord(call, -0x6388));
        r[4].ud[0] = sx(r[17].uw[0] + 4);
        r[2].ud[0] = sbyte(call, r[17].uw[0] + 4);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x42c8));
        r[2].ud[0] = sx(w.btErrFrames + 1);
        w.btErrFrames = r[2].uw[0];
        r[2].ud[0] = r[3].ud[0] & 0x10;
        if (r[2].ud[0] == 0)
            goto tail;
        r[2].ud[0] = sx(w.btErrFrames);
        r[2].ud[0] = sd(r[2].ud[0]) < 180 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto tail;
        r[18].ud[0] = sbyte(call, r[4].uw[0]);
        r[2].ud[0] = sx(r[18].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[4].ud[0] = shalf(call, r[2].uw[0] + 6);
        r[16].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7f90)};
        if (call.callGuest(8, 0x1103f0, 0x1b1ac0)) // litodp
            return;
    converted:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x10fe78, 0x1b1ad0)) // dpmul
            return;
    multiplied:
        r[4] = r[2];
        if (call.callGuest(8, 0x1104a8, 0x1b1adc)) // dptoli
            return;
    damage:
        r[16] = r[2];
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(r[18].ud[0] << 56) >> 56);
        r[2].ud[0] = sx(0 - r[16].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(r[2].ud[0] << 48) >> 48);
        r[2].ud[0] = 0x41200000;
        f[12] = 0x41200000; // 10
        r[4] = r[17];
        if (call.callGuest(8, 0x1be710, 0x1b1b08))
            return;
    hit:
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = sx(0x26b060);
        r[5].ud[0] = sx(call.sp() + 0x40);
        load128(call, 2, r[2].uw[0]);
        store128(call, r[5].uw[0], 2);
        r[6].ud[0] = sx(gpWord(call, -0x6388));
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = sx(0x26b040);
        r[4].ud[0] = sx(call.sp() + 0x50);
        load128(call, 3, r[2].uw[0]);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x10};
        store128(call, r[4].uw[0], 3);
        *Ptr<uint64_t>{call.ram, r[4].uw[0] + 0x10} = r[2].ud[0];
        r[2].ud[0] = sbyte(call, r[6].uw[0] + 4);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        f[0] = word(call, r[2].uw[0] + 0x50);
        word(call, call.sp() + 0x44) = f[0];
        r[4].ud[0] = sx(gpWord(call, -0x6220));
        r[6] = r[16];
        r[7].ud[0] = 2;
        r[1].ud[0] = 0x1ea0000;
        r[8].ud[0] = sx(word(call, 0x1ea1ddc));
        if (call.callGuest(8, 0x1b6300, 0x1b1b6c)) // HitValueEntry
            return;
    tail:
        r[2].ud[0] = sx(w.btErrFrames);
        r[2].ud[0] = sd(r[2].ud[0]) < 180 ? 1 : 0;
        if (r[2].ud[0] == 0)
            w.btErrFrames = 0;
        if (call.callGuest(8, 0x1b1960, 0x1b1b88)) // BtStatusErrColorSet
            return;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1b1a50, 0x1b1ac0, 0x1b1ad0, 0x1b1adc, 0x1b1b08, 0x1b1b6c, 0x1b1b88);
    // void WaterSplash_Init(): the splashes off (btWaterSplashed, 0x1D564F0) and the six cleared (32 bytes each from
    // 0x1D56500: their life at + 0x14), the spawn timer 0.
    DC_ROUTINE(0x1af360, "WaterSplash_Init__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        if (call.from == 0x1af378)
            goto clear;
        world().btWaterSplashed = 0;
        r[1].ud[0] = 0x1d50000;
        word(call, 0x1d564f0) = 0;
        r[5] = {};
        goto test;
    clear:
        r[4].ud[0] = sx(r[5].uw[0] << 5);
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(0x1d56514);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 1);
    test:
        r[3].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1af378))
                return;
            goto clear;
        }
        world().waterSplashTimer = 0;
    }
    DC_RESUMES(0x1af360, 0x1af378);

    // void StepWaterLing(): while the splashes are on, every 20 frames the first free one (life 0) starts at the
    // character (0x121830 from 0x1D564E0 into its place), its size 2, life 45; each live one grows by gp - 0x7AE4's
    // and ages.
    DC_ROUTINE(0x1afd60, "StepWaterLing__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1afdac: goto spawn;
        case 0x1afde4: goto placed;
        case 0x1afe24: goto age;
        default: break;
        }
        call.open(0x30, saves);
        r[1].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(word(call, 0x1d564f0));
        if (r[3].ud[0] == 0)
            goto ages;
        r[3].ud[0] = sx(w.waterSplashTimer + 1);
        w.waterSplashTimer = r[3].uw[0];
        r[3].ud[0] = sx(w.waterSplashTimer);
        r[3].ud[0] = sd(r[3].ud[0]) < 20 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto ages;
        w.waterSplashTimer = 0;
        r[4] = {};
        goto spawnTest;
    spawn:
        r[16].ud[0] = sx(r[4].uw[0] << 5);
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(0x1d56514);
        r[17].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(word(call, r[17].uw[0]));
        if (r[3].ud[0] != 0)
            goto spawnNext;
        r[2].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(0x1d56500);
        r[4].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = sx(0x1d564e0);
        if (call.callGuest(8, 0x121830, 0x1afde4))
            return;
    placed:
        r[4].ud[0] = 0x40000000;
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(0x1d56510);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        word(call, r[3].uw[0]) = 0x40000000; // 2.0f
        r[3].ud[0] = 0x2d;
        word(call, r[17].uw[0]) = 0x2d;
        goto ages;
    spawnNext:
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    spawnTest:
        r[3].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1afdac))
                return;
            goto spawn;
        }
    ages:
        r[4] = {};
        goto ageTest;
    age:
        r[5].ud[0] = sx(r[4].uw[0] << 5);
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(0x1d56514);
        r[6].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        if (sd(r[3].ud[0]) <= 0)
            goto ageNext;
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(0x1d56510);
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        f[1] = word(call, r[3].uw[0]);
        f[0] = gpWord(call, -0x7ae4);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = sx(word(call, r[6].uw[0]));
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        word(call, r[6].uw[0]) = r[3].uw[0];
    ageNext:
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    ageTest:
        r[3].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1afe24))
                return;
            goto age;
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1afd60, 0x1afdac, 0x1afde4, 0x1afe24);

    // int CheckHealingWater(): the player's place (0x1EA1D30) against the floor's 16 x 16 cells (the map at
    // gp - 0x6338, each cell's part + 0x10000 - 0x63B0, -1 none; a part with water: + 0x520): the nearest water within
    // 160; inside its box (x and z between + 0x10 and + 0x40, + 0x18 and + 0x48, each from the cell's corner) and
    // under its height, the place kept at 0x1D564E0 with the height clamped, 0x1DC4514 set, and on entering (neither
    // btWaterSplashed nor 0x1D564F0 set, from more than 0.5 above) the splash: the character at 0x1EB0020 placed
    // there, its motion 6 from -1, sound 0x223, btWaterSplashed set; 0x1D564F0 set, 1. Else the place kept at
    // 0x1D564D0, 0x1D564F0 cleared, 0.
    DC_ROUTINE(0x1af3b0, "CheckHealingWater__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1af3fc: goto L1af3fc;
        case 0x1af4c4: goto L1af4c4;
        case 0x1af414: goto L1af414;
        case 0x1af408: goto L1af408;
        case 0x1af5c0: goto L1af5c0;
        case 0x1af630: goto L1af630;
        case 0x1af664: goto L1af664;
        case 0x1af694: goto L1af694;
        default: break;
        }
        call.open(0xa0, saves);
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[2].ud[0] = 0x43200000;
        f[20] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1af3fc)) // sceVu0CopyVector
            return;
    L1af3fc:
        r[17] = {};
        goto L1af500;
    L1af408:
        r[18] = {};
        goto L1af4f0;
    L1af414:
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[4].ud[0] = sx(gpWord(call, -0x6338));
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[2].ud[0])
            goto L1af4ec;
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[4].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + 0x490);
        r[19].ud[0] = sx(r[3].uw[0] + 0x90);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x520));
        if (r[2].ud[0] == 0)
            goto L1af4ec;
        r[2].ud[0] = 0x43200000;
        f[1] = r[2].uw[0];
        f[0] = r[18].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x90) = f[0];
        f[0] = word(call, r[19].uw[0] + 0x14);
        r[20].ud[0] = sx(call.sp() + 0x94);
        word(call, r[20].uw[0]) = f[0];
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        r[21].ud[0] = sx(call.sp() + 0x98);
        word(call, r[21].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x123590, 0x1af4c4)) // DistVector
            return;
    L1af4c4:
        {
            const bool c = bozo::ps2f::lt(f[0], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L1af4ec;
        }
        r[16] = r[19];
        f[20] = f[0];
        f[21] = word(call, call.sp() + 0x90);
        f[22] = word(call, r[20].uw[0]);
        f[23] = word(call, r[21].uw[0]);
    L1af4ec:
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L1af4f0:
        r[2].ud[0] = sd(r[18].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1af414))
                return;
            goto L1af414;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1af500:
        r[2].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1af408))
                return;
            goto L1af408;
        }
        r[2].ud[0] = 0x43200000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1af680;
        }
        f[0] = word(call, r[16].uw[0] + 0x10);
        f[0] = bozo::fadd(call.ctx, f[21], f[0]);
        f[1] = word(call, call.sp() + 0x80);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1af680;
        }
        f[0] = word(call, r[16].uw[0] + 0x40);
        f[0] = bozo::fadd(call.ctx, f[21], f[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1af680;
        }
        f[0] = word(call, r[16].uw[0] + 0x18);
        f[0] = bozo::fadd(call.ctx, f[23], f[0]);
        f[1] = word(call, call.sp() + 0x88);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1af680;
        }
        f[0] = word(call, r[16].uw[0] + 0x48);
        f[0] = bozo::fadd(call.ctx, f[23], f[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1af680;
        }
        r[2].ud[0] = sx(call.sp() + 0x84);
        f[0] = word(call, r[2].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[0], f[22]);
            call.leaveCondition(c);
            if (!c)
                goto L1af680;
        }
        word(call, r[2].uw[0]) = f[22];
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d564e0;
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121830, 0x1af5c0)) // sceVu0CopyVector
            return;
    L1af5c0:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        half(call, 0x1dc4514) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(w.btWaterSplashed);
        if (r[2].ud[0] != 0)
            goto L1af66c;
        r[1].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(word(call, 0x1d564f0));
        if (r[2].ud[0] != 0)
            goto L1af66c;
        r[1].ud[0] = 0x1d50000;
        f[1] = word(call, 0x1d564d4);
        r[1].ud[0] = 0x1d50000;
        f[0] = word(call, 0x1d564e4);
        f[1] = bozo::fsub(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x3f000000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1af66c;
        }
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = 0x1eb0020;
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = 0x1d564e0;
        if (call.callGuest(8, 0x1390e0, 0x1af630)) // CCharacter::SetPosition
            return;
    L1af630:
        r[1].ud[0] = 0x1eb0000;
        word(call, 0x1eb0c88) = 0;
        r[2].ud[0] = 6;
        r[1].ud[0] = 0x1eb0000;
        word(call, 0x1eb0c84) = r[2].uw[0];
        r[2].ud[0] = 0xffffffffbf800000ull;
        r[1].ud[0] = 0x1eb0000;
        word(call, 0x1eb0c80) = r[2].uw[0];
        r[4].ud[0] = 0x223;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x1af664)) // SndSePlay
            return;
    L1af664:
        r[2].ud[0] = 1;
        w.btWaterSplashed = r[2].uw[0];
    L1af66c:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d50000;
        word(call, 0x1d564f0) = r[2].uw[0];
        goto L1af6a0;
    L1af680:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d564d0;
        r[5].ud[0] = sx(call.sp() + 0x80);
        if (call.callGuest(8, 0x121830, 0x1af694)) // sceVu0CopyVector
            return;
    L1af694:
        r[1].ud[0] = 0x1d50000;
        word(call, 0x1d564f0) = 0;
        r[2] = {};
    L1af6a0:
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1af3b0, 0x1af3fc, 0x1af4c4, 0x1af414, 0x1af408, 0x1af5c0, 0x1af630, 0x1af664, 0x1af694);
}
