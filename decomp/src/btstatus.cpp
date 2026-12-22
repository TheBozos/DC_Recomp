// The battle's status effects on the active character: the healing water (HealingWater: in a heal zone or the
// water, every 11 frames its drink and life up (CUserStatus::AddDrink / AddNowLife, 255 each), and while life is
// not full the heal effect and sound once; out of it, the unit's ambient pulse ended), the alarm's colour pulse
// (BtStatusAlarmInit / BtStatusAlarmAnime), and a status error's damage (BtStatusErrStep: status 0x10 takes 4% of
// the max life every 180 frames). Their
// timers, and the water splashes' spawn timer (WaterSplash_Init, StepWaterLing), left guest RAM for the native
// world (world.h: healWater..., btAlarmPhase, btErrFrames, waterSplashTimer); the alarm's alpha
// is native too (btAlarmAlpha); its colour table (gp - 0x6C58..) stays in guest RAM (the status draw reads it).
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
        constexpr uint32_t kSinf = 0x11d8a0, kFptosi = 0x1110b0;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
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

    // void HealingWater(): see above. The battle at dunStatus (its active character the byte at + 4; its life and max
    // life the halves at + 6 / + 0x12 + 2 * chara); 0x1EC5050 the effect's busy flag, CHealEffect at 0x1EC4B40 placed
    // at the character (0x121830 from 0x1EA1D30 into sp + 0x20), sound 0x1B8; setUnitAmbientAnime(60, 1, 0, 122, 208)
    // when it ends.
    DC_FUNCTION(0x1af980, "HealingWater__Fv", void, HealingWater, ())
    {
        Frame<0x30> frame;
        World &w = world();
        if (!CheckHealZone() && !CheckHealingWater())
            return;
        int healWaterTime = w.healWaterTime;
        if (healWaterTime > 0)
            w.healWaterTime = healWaterTime - 1;
        else
        {
            Pointer<CDngStatusData> dunStatus(w.dunStatus);
            int chara = int8_t(dunStatus->chara);
            CUserStatus_AddDrink(dunStatus, chara, 255, 255.0f);
            CUserStatus_AddNowLife(w.dunStatus, chara, 255, 255.0f);
            w.healWaterTime = 10;
        }
        if (healEffect().busy)
        {
            if (!w.healWaterOn)
                return;
            setUnitAmbientAnime(60.0f, 1.0f, 0.0f, 122.0f, 208.0f);
            w.healWaterOn = 0;
            return;
        }
        Pointer<CDngStatusData> dunStatus2(w.dunStatus);
        Pointer<CDngStatusData> dngStatusData((int8_t(dunStatus2->chara) << 1) + dunStatus2.address);
        if (int16_t(dngStatusData->hp[0]) == int16_t(dngStatusData->hpMax[0]))
            return;
        sceVu0CopyVector(frame + 0x20, 0x1ea1d30);
        CHealEffect_Set(0x1ec4b40, frame + 0x20);
        SndSePlay(440, -1, 0);
        w.healWaterOn = 1;
    }

    // void BtStatusAlarmInit(): the alpha 0x80, the phase 0, the colour table's 32 bytes (gp - 0x6C58..).
    DC_ROUTINE(0x1b0260, "BtStatusAlarmInit__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        static constexpr uint8_t kColours[32] = {0x40, 0xc1, 0x82, 0x80, 0xff, 0x80, 0x00, 0x80, 0xff, 0x00, 0xc6,
                                                 0x80, 0xff, 0x00, 0x00, 0x80, 0x00, 0x81, 0xff, 0x80, 0xff, 0x20,
                                                 0x00, 0x80, 0x3f, 0x00, 0x31, 0x80, 0x3f, 0x00, 0x00, 0x80};
        r[5].ud[0] = 0x80;
        world().btAlarmAlpha = 0x80;
        world().btAlarmPhase = 0;
        for (uint32_t i = 0; i < 32; ++i)
            *Ptr<uint8_t>{call.ram, call.gpRelative(-0x6c58) + i} = kColours[i];
        r[3].ud[0] = 0x31;
        r[4].ud[0] = 0x3f;
    }

    // void BtStatusAlarmAnime(): the phase on by gp - 0x7A58's (wrapped at gp - 0x7F50's, 2 pi); the alpha and the
    // table's byte 0x0F (gp - 0x6C49) 0xC0 - (int)(2 * 64 * sin(phase)).
    DC_FUNCTION(0x1b0320, "BtStatusAlarmAnime__Fv", void, BtStatusAlarmAnime, ())
    {
        World &w = world();
        Float f = asFloat(w.btAlarmPhase) + asFloat(*Pointer<uint32_t>(0x2a1d98));
        w.btAlarmPhase = f.bits;
        Float f2 = asFloat(*Pointer<uint32_t>(0x2a18a0));
        if (f >= f2)
            w.btAlarmPhase = (asFloat(w.btAlarmPhase) - f2).bits;
        w.btAlarmAlpha = 192 - fptosi(2.0f * (64.0f * sinf(asFloat(w.btAlarmPhase))));
        *Pointer<uint8_t>(0x2a2ba7) = 192 - fptosi(2.0f * (64.0f * sinf(asFloat(w.btAlarmPhase))));
    }

    // void BtStatusErrStep(): with the active character's status 0x10 (its word at battle + 0x42C8 + 4 * chara), every
    // 180 frames its life down by its max life (the half at + 6 + 2 * chara) times gp - 0x7F90's double 0.04 (litodp,
    // dpmul, dptoli; CUserStatus::AddNowLife with 10.0f), the damage shown (HitValueEntry over dunHitValues's with the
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
        r[17].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = sx(r[17].uw[0] + 4);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[17].uw[0]))));
        r[3].ud[0] = sx(DC_ELEMENT(CDngStatusData, statusErrors, call.ram, ((r[2].uw[0] << 2) + r[17].uw[0]) + 0x42c8));
        w.btErrFrames = w.btErrFrames + 1;
        r[2].ud[0] = r[3].ud[0] & 0x10;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sd(sx(w.btErrFrames)) < 180 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[18].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_MEMBER(CDngStatusData, chara, call.ram, r[4].uw[0]))));
                r[2].ud[0] = sx((r[18].uw[0] << 1) + r[17].uw[0]);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hpMax, call.ram, r[2].uw[0] + 0x6))));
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
                r[6].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(sx(0 - r[16].uw[0]) << 48) >> 48);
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
                r[6].ud[0] = sx(world().dunStatus);
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = sx(0x26b040);
                r[4].ud[0] = sx(call.sp() + 0x50);
                load128(call, 3, r[2].uw[0]);
                r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x10};
                store128(call, r[4].uw[0], 3);
                *Ptr<uint64_t>{call.ram, r[4].uw[0] + 0x10} = r[2].ud[0];
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[6].uw[0]))));
                r[2].ud[0] = sx((r[2].uw[0] << 2) + call.sp());
                f[0] = DC_ELEMENT(BtStatusErrStepFrame, hitHeights, call.ram, r[2].uw[0] + 0x50);
                word(call, call.sp() + 0x44) = f[0];
                r[4].ud[0] = sx(world().dunHitValues);
                r[6] = r[16];
                r[7].ud[0] = 2;
                r[1].ud[0] = 0x1ea0000;
                r[8].ud[0] = sx(charaMain(call.ram).rootFrame);
                if (call.callGuest(8, 0x1b6300, 0x1b1b6c)) // HitValueEntry
                    return;
            }
        }
    tail:
        r[2].ud[0] = sd(sx(w.btErrFrames)) < 180 ? 1 : 0;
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
    DC_FUNCTION(0x1af360, "WaterSplash_Init__Fv", void, WaterSplash_Init, ())
    {
        World &w = world();
        w.btWaterSplashed = 0;
        checkWaterInfo().inWater = 0;
        int i = 0;
        for (;;)
        {
            if (i >= 6)
            {
                w.waterSplashTimer = 0;
                return;
            }
            loopTurned();
            Member(WaterLing, life, uint32_t((i << 5) + 0x1d56514)) = 0;
            i++;
        }
    }

    // void StepWaterLing(): while the splashes are on, every 20 frames the first free one (life 0) starts at the
    // character (0x121830 from 0x1D564E0 into its place), its size 2, life 45; each live one grows by gp - 0x7AE4's
    // and ages.
    DC_FUNCTION(0x1afd60, "StepWaterLing__Fv", void, StepWaterLing, ())
    {
        World &w = world();
        int i, n, n2, i2, n3, n4, n5;
        if (checkWaterInfo().inWater)
        {
            w.waterSplashTimer++;
            if (int(w.waterSplashTimer) >= 20)
            {
                w.waterSplashTimer = 0;
                i = 0;
                for (;;)
                {
                    if (i >= 6)
                        goto L1;
                    loopTurned();
                    n = i << 5;
                    n2 = n + 0x1d56514;
                    if (!Member(WaterLing, life, uint32_t(n2)))
                        break;
                    i++;
                }
                sceVu0CopyVector(n + 0x1d56500, 0x1d564e0);
                Member(WaterLing, size, uint32_t(n + 0x1d56510)) = Float(2.0f).bits;
                Member(WaterLing, life, uint32_t(n2)) = 45;
            }
        }
    L1:
        i2 = 0;
        for (;;)
        {
            if (i2 >= 6)
                return;
            loopTurned();
            n3 = i2 << 5;
            n4 = n3 + 0x1d56514;
            if (int(Member(WaterLing, life, uint32_t(n4))) > 0)
            {
                n5 = n3 + 0x1d56510;
                Member(WaterLing, size, uint32_t(n5)) = (asFloat(Member(WaterLing, size, uint32_t(n5))) + asFloat(*Pointer<uint32_t>(0x2a1d0c))).bits;
                Member(WaterLing, life, uint32_t(n4))--;
            }
            i2++;
        }
    }

    // int CheckHealingWater(): the player's place (0x1EA1D30) against the floor's 16 x 16 cells (the map at
    // nowDngMap, each cell's part + 0x10000 - 0x63B0, -1 none; a part with water: + 0x520): the nearest water within
    // 160; inside its box (x and z between + 0x10 and + 0x40, + 0x18 and + 0x48, each from the cell's corner) and
    // under its height, the place kept at 0x1D564E0 with the height clamped, 0x1DC4514 set, and on entering (neither
    // btWaterSplashed nor 0x1D564F0 set, from more than 0.5 above) the splash: the character at 0x1EB0020 placed
    // there, its motion 6 from -1, sound 0x223, btWaterSplashed set; 0x1D564F0 set, 1. Else the place kept at
    // 0x1D564D0, 0x1D564F0 cleared, 0.
    DC_FUNCTION(0x1af3b0, "CheckHealingWater__Fv", int, CheckHealingWater, ())
    {
        Frame<0xa0> frame;
        World &w = world();
        Float f, distVector2, x = 0, y = 0, z = 0, x2, z2;
        int i, i2, nowDngMap, part, n, n2, n3, n4, n5 = 0, n6;
        int n7;
        f = 160.0f;
        sceVu0CopyVector(frame + 0x80, 0x1ea1d30);
        for (i = 0; turn(i < 16); i++)
        {
            for (i2 = 0; turn(i2 < 16); i2++)
            {
                nowDngMap = w.nowDngMap;
                part = Pointer<DngCell>(((i2 + (((i << 2) + i) << 2)) << 4) + nowDngMap + 40016)->part;
                if (part != -1)
                {
                    n = nowDngMap + (((((part << 3) - part) << 2) + part) << 4);
                    n2 = n + 1312;
                    if (Member(CDungeonParts, waterSet, uint32_t(n + 1312)))
                    {
                        Pointer<FVector>(frame + 0x90)->x = (160.0f * Float(i2)).bits;
                        n3 = frame + 0x94;
                        Member(FVector, y, uint32_t(n3)) = Member(CDungeonParts, waterCorners[0].y, uint32_t(n2 + 20));
                        n4 = frame + 0x98;
                        Member(FVector, z, uint32_t(n4)) = (160.0f * Float(i)).bits;
                        distVector2 = DistVector2(frame + 0x80, frame + 0x90);
                        if (distVector2 < f)
                        {
                            n5 = n2;
                            f = distVector2;
                            x = asFloat(Pointer<FVector>(frame + 0x90)->x);
                            y = asFloat(Member(FVector, y, uint32_t(n3)));
                            z = asFloat(Member(FVector, z, uint32_t(n4)));
                        }
                    }
                }
            }
        }
        if (f < 160.0f)
        {
            x2 = asFloat(Pointer<FVector>(frame + 0x80)->x);
            if (x2 >= x + asFloat(Member(CDungeonParts, waterCorners[0].x, uint32_t(n5 + 16))) && x2 < x + asFloat(Member(CDungeonParts, waterCorners[3].x, uint32_t(n5 + 64))))
            {
                z2 = asFloat(Member(FVector, z, frame + 0x88));
                if (z2 >= z + asFloat(Member(CDungeonParts, waterCorners[0].z, uint32_t(n5 + 24))) && z2 < z + asFloat(Member(CDungeonParts, waterCorners[3].z, uint32_t(n5 + 72))))
                {
                    n6 = frame + 0x84;
                    if (asFloat(Member(FVector, y, uint32_t(n6))) < y)
                    {
                        Member(FVector, y, uint32_t(n6)) = y.bits;
                        sceVu0CopyVector(0x1d564e0, frame + 0x80);
                        btActStatus().inHealZone = 1;
                        if (!w.btWaterSplashed && !checkWaterInfo().inWater && asFloat(checkWaterInfo().dryY) - asFloat(checkWaterInfo().waterY) > 0.5f)
                        {
                            CCharacter_SetPosition(0x1eb0020, 0x1d564e0);
                            waterSplash().motionNo = 0;
                            waterSplash().motionFlags = 6;
                            waterSplash().motionOverride = Float(-1.0f).bits;
                            SndSePlay(547, -1, 0);
                            w.btWaterSplashed = 1;
                        }
                        n7 = 1;
                        checkWaterInfo().inWater = 1;
                        goto L1;
                    }
                }
            }
        }
        sceVu0CopyVector(0x1d564d0, frame + 0x80);
        checkWaterInfo().inWater = 0;
        n7 = 0;
    L1:
        return n7;
    }

    // float SetBattleStyle(int, int): the battle's music and ambience by the nearest monster's distance.
    DC_FUNCTION(0x1afe90, "SetBattleStyle__Fii", Float, SetBattleStyle, (int a0, int a1))
    {
        Frame<0x90> frame;
        World &w = world();
        Float f = Float(10000);
        sceVu0CopyVector(frame + 0x70, 0x1ea1d30);
        int mimicState = 0;
        for (int i = 0; turn(i < 16); i++)
        {
            int nowMonstorUnit = w.nowMonstorUnit;
            int n = (i << 2) + i;
            int n2 = ((n + (n << 2)) << 4) + nowMonstorUnit;
            if (Pointer<MonsterSlot>(n2 + 0x1e3d0)->state != 0xffffffff)
            {
                if (i >= 0 && i < 17)
                    mimicState = int16_t(Member(MonsterSlot, mimicState, uint32_t(n2 + 0x1e4a4)));
                if (mimicState)
                {
                    Pointer<MonsterModel> monsterModel(nowMonstorUnit + i * 13584 + 0x1fcd0);
                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x60));
                    Float distVector2 = DistVector2(frame + 0x70, frame + 0x60);
                    if (distVector2 < f)
                        f = distVector2;
                }
            }
        }
        if (a0 == 5)
            return f;
        if (int8_t(Pointer<CDngStatusData>(w.dunStatus)->floor) >= int(Element(DunStatusTables, floorCounts, uint32_t((a0 << 2) + 0x26b000)) - 1))
            return f;
        BtBattleMusic_Excg(f, frame + 0x88, frame + 0x8c);
        if (asFloat(Member(SetBattleStyleFrame, ambience, frame + 0x8c)) > 0.0f)
            SndAmbientPlay(0);
        if (!a1)
            SndSetBgmVolf(asFloat(Member(SetBattleStyleFrame, music, frame + 0x88)));
        SndAmbientSetVolf(asFloat(Member(SetBattleStyleFrame, ambience, frame + 0x8c)));
        return f;
    }

    // int BtStatusErrColorSet(): the status error's colour by the active character's ailment.
    DC_FUNCTION(0x1b1960, "BtStatusErrColorSet__Fv", int, BtStatusErrColorSet, ())
    {
        World &w = world();
        int n = 0;
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        int statusErrors = dunStatus->statusErrors[int8_t(dunStatus->chara)];
        if (statusErrors & 4)
        {
            w.statusColor.r = 0x42ff0000;
            w.statusColor.g = 0x42ff0000;
            w.statusColor.b = 0x42ff0000;
            n = 1;
        }
        if (statusErrors & 64)
        {
            w.statusColor.r = 0x42480000;
            w.statusColor.g = 0x42960000;
            w.statusColor.b = 0x42ff0000;
            n = 1;
        }
        if (statusErrors & 16)
        {
            w.statusColor.r = 0x423c0000;
            w.statusColor.g = 0x3f000000;
            w.statusColor.b = 0x427f0000;
            n = 1;
        }
        if (!(statusErrors & 8))
            return n;
        w.statusColor.r = 0x42ff0000;
        w.statusColor.g = 0x42a00000;
        w.statusColor.b = 0x41700000;
        return 1;
    }

    // int BtSetStatusErr(int): a status ailment set on the active character, its sound played.
    DC_FUNCTION(0x1b1bb0, "BtSetStatusErr__Fi", void, BtSetStatusErr, (int a0))
    {
        World &w = world();
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        int chara = int8_t(dunStatus->chara);
        if (a0 == 64)
        {
            Pointer<CDngStatusData> dngStatusData((chara << 2) + dunStatus.address);
            int n = dngStatusData.address + 17096;
            if (dngStatusData->statusErrors[0] & 28)
                return;
            Element(CDngStatusData, statusErrors, uint32_t(n)) |= a0;
            SndSePlay(107, -1, 0);
            return;
        }
        if (a0 == 32)
        {
            Pointer<CDngStatusData> dngStatusData2((chara << 2) + dunStatus.address);
            dngStatusData2->statusErrors[0] |= a0;
            SndSePlay(107, -1, 0);
            return;
        }
        if (a0 == 16)
        {
            int n2 = chara << 2;
            Pointer<CDngStatusData> dngStatusData3(n2 + dunStatus.address);
            int n3 = dngStatusData3.address + 17096;
            if (dngStatusData3->statusErrors[0] & 12)
                return;
            Element(CDngStatusData, statusErrors, uint32_t(n3)) |= a0;
            Pointer<CDngStatusData> dngStatusData4(n2 + w.dunStatus);
            dngStatusData4->statusErrors[0] &= -65;
            SndSePlay(107, -1, 0);
            return;
        }
        if (a0 == 8)
        {
            Pointer<CDngStatusData> dngStatusData5((chara << 2) + dunStatus.address);
            int n4 = dngStatusData5.address + 17096;
            if (dngStatusData5->statusErrors[0] & 4)
                return;
            Element(CDngStatusData, statusErrors, uint32_t(n4)) |= a0;
            Pointer<CDngStatusData>(w.dunStatus)->statusTimers[chara] = 1800;
            return;
        }
        if (a0 != 4)
            return;
        int n5 = chara << 2;
        Pointer<CDngStatusData> dngStatusData6(n5 + dunStatus.address);
        dngStatusData6->statusErrors[0] |= a0;
        Pointer<CDngStatusData> dngStatusData7(n5 + w.dunStatus);
        dngStatusData7->statusErrors[0] &= -89;
        Pointer<CDngStatusData>(w.dunStatus)->statusTimers[chara] = 300;
        SndSePlay(107, -1, 0);
    }

    // void BtStatusErrDraw(int): the status ailment's icon drawn.
    DC_FUNCTION(0x1b1d80, "BtStatusErrDraw__Fi", void, BtStatusErrDraw, (int a0))
    {
        Frame<0xc0> frame;
        World &w = world();
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29b550, -1);
        int n = frame + 0x50;
        Float bit4 = asFloat(statusErrBits().bit4);
        *Pointer<Quad>(n) = *Pointer<Quad>(0x26b070);
        Member(BtStatusErrDrawFrame, errBits[4], uint32_t(n + 16)) = bit4.bits;
        int i = 0x26b090;
        int i2 = frame + 0x70;
        int i3 = 2;
        do
        {
            Quad quad = *Pointer<Quad>(i);
            i += 16;
            i3--;
            *Pointer<Quad>(i2) = quad;
            i2 += 16;
        } while (turn(i3 > 0));
        *Pointer<uint64_t>(i2) = *Pointer<uint64_t>(i);
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        int statusErrors = dunStatus->statusErrors[int8_t(dunStatus->chara)];
        int i4 = 4;
        for (;;)
        {
            if (i4 < 0)
                return;
            loopTurned();
            if (statusErrors & Pointer<BtStatusErrDrawFrame>(frame + 0)->errBits[i4])
            {
                Pointer<BtStatusErrDrawFrame> btStatusErrDrawFrame((i4 << 3) + (frame + 0));
                int y = btStatusErrDrawFrame->cells[0].y;
                int x = btStatusErrDrawFrame->cells[0].x;
                Pointer<IntRect>(frame + 0xb0)->x = (((x << 5) - x) << 1) + 132;
                Member(IntRect, y, frame + 0xb4) = (((y << 3) + y) << 2) + 84;
                Member(IntRect, w, frame + 0xb8) = 62;
                Member(IntRect, h, frame + 0xbc) = 36;
                Pointer<IntRect>(frame + 0xa0)->x = 430;
                Member(IntRect, y, frame + 0xa4) = a0 - 10;
                Member(IntRect, w, frame + 0xa8) = 62;
                Member(IntRect, h, frame + 0xac) = 35;
                set2DSprite(0, texture2, frame + 0xa0, frame + 0xb0);
            }
            i4--;
        }
    }

    // void topStatusInfo(int, int, int): the dungeon's status display: the characters' life and water bars, the
    // ailments, the alarm, the weapon, the map's marks (the status at dunStatus).
    DC_ROUTINE(0x1b04f0, "topStatusInfo__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1b0560: goto L1b0560;
        case 0x1b0580: goto L1b0580;
        case 0x1b05c4: goto L1b05c4;
        case 0x1b0624: goto L1b0624;
        case 0x1b063c: goto L1b063c;
        case 0x1b0690: goto L1b0690;
        case 0x1b06f0: goto L1b06f0;
        case 0x1b069c: goto L1b069c;
        case 0x1b0758: goto L1b0758;
        case 0x1b0780: goto L1b0780;
        case 0x1b07c0: goto L1b07c0;
        case 0x1b07d0: goto L1b07d0;
        case 0x1b07ec: goto L1b07ec;
        case 0x1b0848: goto L1b0848;
        case 0x1b0854: goto L1b0854;
        case 0x1b0870: goto L1b0870;
        case 0x1b08bc: goto L1b08bc;
        case 0x1b0920: goto L1b0920;
        case 0x1b0980: goto L1b0980;
        case 0x1b0998: goto L1b0998;
        case 0x1b09f0: goto L1b09f0;
        case 0x1b0a54: goto L1b0a54;
        case 0x1b09fc: goto L1b09fc;
        case 0x1b0ac0: goto L1b0ac0;
        case 0x1b0ae8: goto L1b0ae8;
        case 0x1b0b28: goto L1b0b28;
        case 0x1b0b64: goto L1b0b64;
        case 0x1b0b74: goto L1b0b74;
        case 0x1b0bc0: goto L1b0bc0;
        case 0x1b0c04: goto L1b0c04;
        case 0x1b0c40: goto L1b0c40;
        case 0x1b0c50: goto L1b0c50;
        case 0x1b0c98: goto L1b0c98;
        case 0x1b0cf4: goto L1b0cf4;
        case 0x1b0d00: goto L1b0d00;
        case 0x1b0d1c: goto L1b0d1c;
        case 0x1b0d6c: goto L1b0d6c;
        case 0x1b0dfc: goto L1b0dfc;
        case 0x1b0e08: goto L1b0e08;
        case 0x1b0e8c: goto L1b0e8c;
        case 0x1b0e2c: goto L1b0e2c;
        case 0x1b0ea8: goto L1b0ea8;
        case 0x1b0f28: goto L1b0f28;
        case 0x1b0f34: goto L1b0f34;
        case 0x1b0fb4: goto L1b0fb4;
        case 0x1b0f58: goto L1b0f58;
        case 0x1b0fd0: goto L1b0fd0;
        case 0x1b1010: goto L1b1010;
        case 0x1b1078: goto L1b1078;
        case 0x1b1168: goto L1b1168;
        case 0x1b1180: goto L1b1180;
        case 0x1b11e0: goto L1b11e0;
        case 0x1b1248: goto L1b1248;
        case 0x1b12d4: goto L1b12d4;
        case 0x1b1340: goto L1b1340;
        case 0x1b1130: goto L1b1130;
        case 0x1b139c: goto L1b139c;
        case 0x1b13f4: goto L1b13f4;
        case 0x1b1448: goto L1b1448;
        case 0x1b149c: goto L1b149c;
        case 0x1b151c: goto L1b151c;
        case 0x1b15cc: goto L1b15cc;
        case 0x1b1648: goto L1b1648;
        case 0x1b169c: goto L1b169c;
        case 0x1b16e4: goto L1b16e4;
        case 0x1b1730: goto L1b1730;
        case 0x1b177c: goto L1b177c;
        case 0x1b17e0: goto L1b17e0;
        case 0x1b1834: goto L1b1834;
        case 0x1b18e8: goto L1b18e8;
        default: break;
        }
        call.open(0x520, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        DC_MEMBER(ArgSpills, r6, call.ram, call.sp() + 0xbc) = r[6].uw[0];
        r[1].ud[0] = 0x1dc0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).hurtShake));
        r[21].ud[0] = sx((r[21].uw[0] - 0xa) + r[2].uw[0]);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b550;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1b0560)) // CTextureManager::GetTexture
            return;
    L1b0560:
        r[17] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b540;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1b0580)) // CTextureManager::GetTexture
            return;
    L1b0580:
        r[18] = r[2];
        r[3].ud[0] = sx(w.dunStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
        r[3].ud[0] = sx((r[2].uw[0] << 1) + r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hp, call.ram, r[3].uw[0] + 0x12)));
        f[20] = bozo::ps2f::fromInt(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, hpMax, call.ram, r[3].uw[0] + 0x6)));
        f[21] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[0] = gpWord(call, -0x79f0);
        f[12] = bozo::fmul(call.ctx, f[0], f[21]);
        if (call.callGuest(8, 0x1110b0, 0x1b05c4)) // fptosi
            return;
    L1b05c4:
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 2;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
        r[19].ud[0] = sx(r[2].uw[0] + 0x1);
        r[1].ud[0] = sd(r[19].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[19].ud[0] = 2;
        }
        r[16].ud[0] = 0x80;
        f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7ae4), f[21]);
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1b0610;
        }
        r[16].ud[0] = sx(w.btAlarmAlpha);
    L1b0610:
        r[4] = {};
        f[12] = f[21];
        f[13] = f[20];
        if (call.callGuest(8, 0x1b03f0, 0x1b0624)) // BtGetStatusPal
            return;
    L1b0624:
        r[23] = r[2];
        r[4] = {};
        f[12] = f[21];
        f[13] = f[20];
        if (call.callGuest(8, 0x1b0470, 0x1b063c)) // BtGetStatusPal2
            return;
    L1b063c:
        r[22] = r[2];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0x68;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = 0x70;
        r[4].ud[0] = 4;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[4].uw[0];
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[3].uw[0];
        r[2].ud[0] = 0x30;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[21].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0xc0);
        r[7].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x15c310, 0x1b0690)) // set2DSprite
            return;
    L1b0690:
        r[30] = {};
        goto L1b06f4;
        for (;;)
        {
        L1b069c:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = 0x6c;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = 0x70;
            r[4].ud[0] = 4;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[4].uw[0];
            r[3].ud[0] = 0x10;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[3].uw[0];
            r[2].ud[0] = sx((r[30].uw[0] << 2) + 0x34);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[2].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[21].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[3].uw[0];
            r[8].ud[0] = r[16].ud[0] & 0xff;
            r[4].ud[0] = 0;
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0xe0);
            r[7].ud[0] = sx(call.sp() + 0xf0);
            if (call.callGuest(8, 0x15c310, 0x1b06f0)) // set2DSprite
                return;
        L1b06f0:
            r[30].ud[0] = sx(r[30].uw[0] + 0x1);
        L1b06f4:
            r[2].ud[0] = sd(r[30].ud[0]) < sd(sx(r[19].uw[0] - 0x2)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b069c))
                return;
        }
        r[2].ud[0] = 0x70;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = r[2].uw[0];
        r[4].ud[0] = 4;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[4].uw[0];
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[3].uw[0];
        r[19].ud[0] = sx((r[19].uw[0] - 0x1) << 2);
        r[2].ud[0] = sx(r[19].uw[0] + 0x30);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = r[21].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x100);
        r[7].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x15c310, 0x1b0758)) // set2DSprite
            return;
    L1b0758:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1b07c0;
        }
        f[0] = gpWord(call, -0x79f0);
        f[12] = bozo::fmul(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x1b0780)) // fptosi
            return;
    L1b0780:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = 0x34;
        r[3].ud[0] = sx(r[21].uw[0] + 0x5);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[3].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[2].uw[0] - 0x2;
        r[2].ud[0] = 6;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[2].uw[0];
        r[4].ud[0] = 0;
        r[5].ud[0] = sx(call.sp() + 0x120);
        r[6] = r[23];
        r[7] = r[22];
        r[8] = r[23];
        r[9] = r[22];
        if (call.callGuest(8, 0x15e120, 0x1b07c0)) // set2DSpriteC4
            return;
    L1b07c0:
        r[19].ud[0] = sx(r[19].uw[0] + 0x38);
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1b07d0)) // fptosi
            return;
    L1b07d0:
        r[5].ud[0] = sx(r[21].uw[0] + 0x7);
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4] = r[19];
        r[6] = r[2];
        r[7] = {};
        if (call.callGuest(8, 0x1b0060, 0x1b07ec)) // ValuePrint
            return;
    L1b07ec:
        r[19].ud[0] = sx(r[19].uw[0] + (((r[2].uw[0] << 2) + r[2].uw[0]) << 1));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = 0x78;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = 0xb0;
        r[3].ud[0] = 0xc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[19].uw[0];
        r[2].ud[0] = sx(r[21].uw[0] + 0x7);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0x130);
        r[7].ud[0] = sx(call.sp() + 0x140);
        if (call.callGuest(8, 0x15c310, 0x1b0848)) // set2DSprite
            return;
    L1b0848:
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x1b0854)) // fptosi
            return;
    L1b0854:
        r[4].ud[0] = sx(r[19].uw[0] + 0xa);
        r[5].ud[0] = sx(r[21].uw[0] + 0x7);
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[6] = r[2];
        r[7] = {};
        if (call.callGuest(8, 0x1b0060, 0x1b0870)) // ValuePrint
            return;
    L1b0870:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x160) = 0x40;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x164) = 0xa0;
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x168) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x16c) = r[3].uw[0];
        r[2].ud[0] = 0x20;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = r[21].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x150);
        r[7].ud[0] = sx(call.sp() + 0x160);
        if (call.callGuest(8, 0x15c310, 0x1b08bc)) // set2DSprite
            return;
    L1b08bc:
        r[8].ud[0] = sx(w.dunStatus);
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[8].uw[0])));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[8].uw[0] + 0x4340) + r[7].uw[0])));
        r[2].ud[0] = sx((r[3].uw[0] << 5) - r[3].uw[0]);
        r[6].ud[0] = sx(r[2].uw[0] << 3);
        r[3].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[3].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, ((r[8].uw[0] + r[2].uw[0]) + r[6].uw[0]) + 0x4518)));
        f[0] = r[2].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[7].uw[0], r[3].uw[0]);
        r[2].ud[0] = sx((r[8].uw[0] + r[2].uw[0]) + r[6].uw[0]);
        f[21] = DC_MEMBER(WeaponHave, whp, call.ram, r[2].uw[0] + 0x451c);
        f[0] = gpWord(call, -0x79ec);
        f[22] = bozo::fmul(call.ctx, f[0], f[20]);
        f[12] = f[22];
        if (call.callGuest(8, 0x1110b0, 0x1b0920)) // fptosi
            return;
    L1b0920:
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 2;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
        r[19].ud[0] = sx(r[2].uw[0] + 0x2);
        r[1].ud[0] = sd(r[19].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[19].ud[0] = 2;
        }
        r[16].ud[0] = 0x80;
        f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7ae4), f[20]);
        {
            const bool c = bozo::ps2f::le(f[21], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1b096c;
        }
        r[16].ud[0] = sx(w.btAlarmAlpha);
    L1b096c:
        r[4].ud[0] = 1;
        f[12] = f[20];
        f[13] = f[21];
        if (call.callGuest(8, 0x1b03f0, 0x1b0980)) // BtGetStatusPal
            return;
    L1b0980:
        r[23] = r[2];
        r[4].ud[0] = 1;
        f[12] = f[20];
        f[13] = f[21];
        if (call.callGuest(8, 0x1b0470, 0x1b0998)) // BtGetStatusPal2
            return;
    L1b0998:
        r[22] = r[2];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = 0x68;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = 0x70;
        r[4].ud[0] = 4;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = r[4].uw[0];
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x170) = 0x30;
        r[2].ud[0] = sx(r[21].uw[0] + 0x11);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x174) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x178) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x17c) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x170);
        r[7].ud[0] = sx(call.sp() + 0x180);
        if (call.callGuest(8, 0x15c310, 0x1b09f0)) // set2DSprite
            return;
    L1b09f0:
        r[30] = {};
        goto L1b0a58;
        for (;;)
        {
        L1b09fc:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1a0) = 0x6c;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1a4) = 0x70;
            r[4].ud[0] = 4;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1a8) = r[4].uw[0];
            r[3].ud[0] = 0x10;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ac) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x190) = (r[30].uw[0] << 2) + 0x34;
            r[2].ud[0] = sx(r[21].uw[0] + 0x11);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x194) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x198) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x19c) = r[3].uw[0];
            r[8].ud[0] = r[16].ud[0] & 0xff;
            r[4].ud[0] = 0;
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0x190);
            r[7].ud[0] = sx(call.sp() + 0x1a0);
            if (call.callGuest(8, 0x15c310, 0x1b0a54)) // set2DSprite
                return;
        L1b0a54:
            r[30].ud[0] = sx(r[30].uw[0] + 0x1);
        L1b0a58:
            r[2].ud[0] = sd(r[30].ud[0]) < sd(sx(r[19].uw[0] - 0x2)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b09fc))
                return;
        }
        r[2].ud[0] = 0x70;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1c0) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1c4) = r[2].uw[0];
        r[4].ud[0] = 4;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1c8) = r[4].uw[0];
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1cc) = r[3].uw[0];
        r[30].ud[0] = sx((r[19].uw[0] - 0x1) << 2);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1b0) = r[30].uw[0] + 0x30;
        r[2].ud[0] = sx(r[21].uw[0] + 0x11);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1b4) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1b8) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1bc) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x1b0);
        r[7].ud[0] = sx(call.sp() + 0x1c0);
        if (call.callGuest(8, 0x15c310, 0x1b0ac0)) // set2DSprite
            return;
    L1b0ac0:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[21], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1b0b28;
        }
        f[0] = gpWord(call, -0x79ec);
        f[12] = bozo::fmul(call.ctx, f[0], f[21]);
        if (call.callGuest(8, 0x1110b0, 0x1b0ae8)) // fptosi
            return;
    L1b0ae8:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1d0) = 0x34;
        r[3].ud[0] = sx(r[21].uw[0] + 0x16);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1d4) = r[3].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1d8) = r[2].uw[0] - 0x2;
        r[2].ud[0] = 6;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1dc) = r[2].uw[0];
        r[4].ud[0] = 0;
        r[5].ud[0] = sx(call.sp() + 0x1d0);
        r[6] = r[23];
        r[7] = r[22];
        r[8] = r[23];
        r[9] = r[22];
        if (call.callGuest(8, 0x15e120, 0x1b0b28)) // set2DSpriteC4
            return;
    L1b0b28:
        r[5].ud[0] = sx(w.dunStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[5].uw[0])));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[4].uw[0] + r[5].uw[0]) + 0x4340)));
        r[3].ud[0] = sx(((r[3].uw[0] << 5) - r[3].uw[0]) << 3);
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[4].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx((r[5].uw[0] + r[2].uw[0]) + r[3].uw[0]);
        r[22].ud[0] = sx(r[2].uw[0] + 0x450c);
        r[4] = r[22];
        if (call.callGuest(8, 0x232080, 0x1b0b64)) // GetWeaponMaxExp
            return;
    L1b0b64:
        word(call, call.sp() + 0xb8) = r[2].uw[0];
        f[12] = f[22];
        if (call.callGuest(8, 0x1110b0, 0x1b0b74)) // fptosi
            return;
    L1b0b74:
        r[23] = r[2];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1e0) = 0x340;
        r[19].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[21].uw[0] + 0x1f) >> 1) << 4);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1e4) = r[19].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1e8) = (r[23].uw[0] - 0x1) << 4;
        r[2].ud[0] = 0x10;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ec) = r[2].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = sx(call.sp() + 0x1e0);
        r[5].ud[0] = 0x40;
        r[6] = r[5];
        r[7] = r[5];
        if (call.callGuest(8, 0x12fa70, 0x1b0bc0)) // MGFillBox
            return;
    L1b0bc0:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, abs, call.ram, r[22].uw[0])));
        if (sd(r[3].ud[0]) > 0)
        {
            r[2].ud[0] = sx(word(call, call.sp() + 0xb8));
            f[1] = bozo::fdiv(call.ctx, bozo::ps2f::fromInt(r[23].uw[0]), bozo::ps2f::fromInt(r[2].uw[0]));
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[12] = bozo::fmul(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x1110b0, 0x1b0c04)) // fptosi
                return;
        L1b0c04:
            r[3].ud[0] = 0x340;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1f0) = r[3].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1f4) = r[19].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1f8) = (r[2].uw[0] - 0x1) << 4;
            r[2].ud[0] = 0x10;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1fc) = r[2].uw[0];
            r[8].ud[0] = r[16].ud[0] & 0xff;
            r[4].ud[0] = sx(call.sp() + 0x1f0);
            r[5] = {};
            r[6].ud[0] = 0xa2;
            r[7].ud[0] = 0xff;
            if (call.callGuest(8, 0x12fa70, 0x1b0c40)) // MGFillBox
                return;
        }
    L1b0c40:
        r[19].ud[0] = sx(r[30].uw[0] + 0x38);
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x1b0c50)) // fptosi
            return;
    L1b0c50:
        f[1] = bozo::fsub(call.ctx, f[21], bozo::ps2f::fromInt(r[2].uw[0]));
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1b0c7c;
        }
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
    L1b0c7c:
        r[5].ud[0] = sx(r[21].uw[0] + 0x18);
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4] = r[19];
        r[6] = r[2];
        r[7] = {};
        if (call.callGuest(8, 0x1b0060, 0x1b0c98)) // ValuePrint
            return;
    L1b0c98:
        r[19].ud[0] = sx(r[19].uw[0] + (((r[2].uw[0] << 2) + r[2].uw[0]) << 1));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x210) = 0x78;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x214) = 0xb0;
        r[3].ud[0] = 0xc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x218) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x21c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x200) = r[19].uw[0];
        r[2].ud[0] = sx(r[21].uw[0] + 0x18);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x204) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x208) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x20c) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0x200);
        r[7].ud[0] = sx(call.sp() + 0x210);
        if (call.callGuest(8, 0x15c310, 0x1b0cf4)) // set2DSprite
            return;
    L1b0cf4:
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1b0d00)) // fptosi
            return;
    L1b0d00:
        r[4].ud[0] = sx(r[19].uw[0] + 0xa);
        r[5].ud[0] = sx(r[21].uw[0] + 0x18);
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[6] = r[2];
        r[7] = {};
        if (call.callGuest(8, 0x1b0060, 0x1b0d1c)) // ValuePrint
            return;
    L1b0d1c:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x230) = 0x40;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x234) = 0xb0;
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x238) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x23c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x220) = 0x20;
        r[2].ud[0] = sx(r[21].uw[0] + 0x10);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x224) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x228) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x22c) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x220);
        r[7].ud[0] = sx(call.sp() + 0x230);
        if (call.callGuest(8, 0x15c310, 0x1b0d6c)) // set2DSprite
            return;
    L1b0d6c:
        r[3].ud[0] = sx(w.dunStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
        r[2].ud[0] = sx((r[2].uw[0] << 2) + r[3].uw[0]);
        f[20] = DC_ELEMENT(CDngStatusData, waterMax, call.ram, r[2].uw[0] + 0x42ec);
        f[21] = DC_ELEMENT(CDngStatusData, water, call.ram, r[2].uw[0] + 0x4304);
        r[16].ud[0] = 0x80;
        f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7db8), f[20]);
        {
            const bool c = bozo::ps2f::lt(f[21], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1b0da8;
        }
        r[16].ud[0] = sx(w.btAlarmAlpha);
    L1b0da8:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x250) = 0x64;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x254) = 0x84;
        r[4].ud[0] = 0x12;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x258) = r[4].uw[0];
        r[3].ud[0] = 0x14;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x25c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x240) = 0x20;
        r[2].ud[0] = sx(r[21].uw[0] + 0x22);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x244) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x248) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x24c) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x240);
        r[7].ud[0] = sx(call.sp() + 0x250);
        if (call.callGuest(8, 0x15c310, 0x1b0dfc)) // set2DSprite
            return;
    L1b0dfc:
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1b0e08)) // fptosi
            return;
    L1b0e08:
        r[3].ud[0] = 0xa;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        if (r[3].ud[0] == 0)
        {
            call.ctx->pc = 0x1b0e18; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[22].ud[0] = call.ctx->lo;
        r[19] = {};
        goto L1b0e90;
        for (;;)
        {
        L1b0e2c:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x270) = 0x64;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x274) = 0x98;
            r[4].ud[0] = 0x12;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x278) = r[4].uw[0];
            r[3].ud[0] = 0x14;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x27c) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x260) = (((r[19].uw[0] << 3) + r[19].uw[0]) << 1) + 0x32;
            r[2].ud[0] = sx(r[21].uw[0] + 0x22);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x264) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x268) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x26c) = r[3].uw[0];
            r[8].ud[0] = r[16].ud[0] & 0xff;
            r[4].ud[0] = 0;
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0x260);
            r[7].ud[0] = sx(call.sp() + 0x270);
            if (call.callGuest(8, 0x15c310, 0x1b0e8c)) // set2DSprite
                return;
        L1b0e8c:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1b0e90:
            r[2].ud[0] = sd(r[19].ud[0]) < sd(r[22].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b0e2c))
                return;
        }
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x1b0ea8)) // fptosi
            return;
    L1b0ea8:
        r[3].ud[0] = 0xa;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        if (r[2].ud[0] != 0)
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x290) = 0x64;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x294) = 0xac;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x298) = 0x18;
            r[3].ud[0] = 0x14;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x29c) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x280) = (((r[22].uw[0] << 3) + r[22].uw[0]) << 1) + 0x32;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x284) = r[21].uw[0] + 0x22;
            r[2].ud[0] = 0x12;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x288) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x28c) = r[3].uw[0];
            r[8].ud[0] = r[16].ud[0] & 0xff;
            r[4].ud[0] = 0;
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0x280);
            r[7].ud[0] = sx(call.sp() + 0x290);
            if (call.callGuest(8, 0x15c310, 0x1b0f28)) // set2DSprite
                return;
        }
    L1b0f28:
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x1b0f34)) // fptosi
            return;
    L1b0f34:
        r[3].ud[0] = 0xa;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        if (r[3].ud[0] == 0)
        {
            call.ctx->pc = 0x1b0f44; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[16].ud[0] = call.ctx->lo;
        r[19] = {};
        goto L1b0fb8;
        for (;;)
        {
        L1b0f58:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2b0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2b4) = 0x48;
            r[4].ud[0] = 0x10;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2b8) = r[4].uw[0];
            r[3].ud[0] = 0x14;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2bc) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2a0) = (((r[19].uw[0] << 3) + r[19].uw[0]) << 1) + 0x33;
            r[2].ud[0] = sx(r[21].uw[0] + 0x22);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2a4) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2a8) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2ac) = r[3].uw[0];
            r[4].ud[0] = 0;
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0x2a0);
            r[7].ud[0] = sx(call.sp() + 0x2b0);
            r[8].ud[0] = 0x50;
            if (call.callGuest(8, 0x15c310, 0x1b0fb4)) // set2DSprite
                return;
        L1b0fb4:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1b0fb8:
            r[2].ud[0] = sd(r[19].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b0f58))
                return;
        }
        f[12] = f[21];
        if (call.callGuest(8, 0x1110b0, 0x1b0fd0)) // fptosi
            return;
    L1b0fd0:
        r[3].ud[0] = 0xa;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        if (r[2].ud[0] != 0)
        {
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            r[2].ud[0] = 0x40200000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1b1010)) // fptosi
                return;
        L1b1010:
            r[2].ud[0] = sx(3u - r[2].uw[0]);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2d0) = r[2].uw[0] << 4;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2d4) = 0x48;
            r[4].ud[0] = 0x10;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2d8) = r[4].uw[0];
            r[3].ud[0] = 0x14;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2dc) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2c0) = (((r[16].uw[0] << 3) + r[16].uw[0]) << 1) + 0x33;
            r[2].ud[0] = sx(r[21].uw[0] + 0x22);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2c4) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2c8) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2cc) = r[3].uw[0];
            r[4].ud[0] = 0;
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0x2c0);
            r[7].ud[0] = sx(call.sp() + 0x2d0);
            r[8].ud[0] = 0x50;
            if (call.callGuest(8, 0x15c310, 0x1b1078)) // set2DSprite
                return;
        }
    L1b1078:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.statusPulseASet));
        if (r[2].ud[0] == 0)
        {
            f[0] = gpWord(call, -0x79e8);
            w.statusPulseA = f[0];
            r[2].ud[0] = 1;
            w.statusPulseASet = static_cast<uint8_t>(r[2].uw[0]);
        }
        f[1] = bozo::fadd(call.ctx, w.statusPulseA, gpWord(call, -0x7e40));
        w.statusPulseA = f[1];
        f[0] = gpWord(call, -0x7f50);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1b10c8;
        }
        f[1] = w.statusPulseA;
        f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x79e4));
        w.statusPulseA = f[0];
    L1b10c8:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(w.statusPulseBSet));
        if (r[2].ud[0] == 0)
        {
            f[0] = gpWord(call, -0x79e0);
            w.statusPulseB = f[0];
            r[2].ud[0] = 1;
            w.statusPulseBSet = static_cast<uint8_t>(r[2].uw[0]);
        }
        f[1] = bozo::fadd(call.ctx, w.statusPulseB, gpWord(call, -0x79dc));
        w.statusPulseB = f[1];
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1b111c;
        }
        f[1] = w.statusPulseB;
        f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7f50));
        w.statusPulseB = f[0];
    L1b111c:
        r[2].ud[0] = sx(w.dunStatus);
        r[22].ud[0] = sx(r[2].uw[0] + 0x4360);
        r[16] = {};
        goto L1b1344;
        for (;;)
        {
        L1b1130:
            r[30] = {};
            r[4] = {};
            r[2].ud[0] = sx(w.dunPulseOn);
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotItems, call.ram, ((r[16].uw[0] << 1) + r[22].uw[0]) + 0x2)));
                r[2].ud[0] = 0x9c;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    f[12] = w.statusPulseB;
                    if (call.callGuest(8, 0x11d8a0, 0x1b1168)) // sinf
                        return;
                L1b1168:
                    r[2].ud[0] = 0x42800000;
                    f[1] = r[2].uw[0];
                    f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1b1180)) // fptosi
                        return;
                L1b1180:
                    r[4].ud[0] = sx(r[2].uw[0] + 0x3f);
                }
            }
            r[3].ud[0] = 0x24;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2f0) = r[3].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2f4) = 0x5c;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2f8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2fc) = r[3].uw[0];
            r[19].ud[0] = sx(((r[16].uw[0] << 2) + r[16].uw[0]) << 3);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x2e0) = r[19].uw[0] + 0x126;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x2e4) = r[21].uw[0] + 0x2;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x2e8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2ec) = r[3].uw[0];
            r[2].ud[0] = sx(r[4].uw[0] + 0x80);
            r[8].ud[0] = r[2].ud[0] & 0xff;
            r[4].ud[0] = 0;
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0x2e0);
            r[7].ud[0] = sx(call.sp() + 0x2f0);
            if (call.callGuest(8, 0x15c310, 0x1b11e0)) // set2DSprite
                return;
        L1b11e0:
            r[23].ud[0] = sx(r[16].uw[0] << 1);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotItems, call.ram, (r[23].uw[0] + r[22].uw[0]) + 0x2)));
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] != r[2].ud[0])
            {
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x310) = (r[16].uw[0] << 5) + 0x20;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x314) = 0;
                r[3].ud[0] = 0x1f;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x318) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x31c) = r[3].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x300) = r[19].uw[0] + 0x128;
                r[2].ud[0] = sx((r[21].uw[0] + 0x4) + r[30].uw[0]);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x304) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x308) = r[3].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x30c) = r[3].uw[0];
                r[4].ud[0] = 0;
                r[5] = r[17];
                r[6].ud[0] = sx(call.sp() + 0x300);
                r[7].ud[0] = sx(call.sp() + 0x310);
                if (call.callGuest(8, 0x15c000, 0x1b1248)) // set2DSprite
                    return;
            L1b1248:
                r[2].ud[0] = sx(r[23].uw[0] + r[22].uw[0]);
                r[23].ud[0] = sx(r[2].uw[0] + 0x8);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotCounts, call.ram, r[2].uw[0] + 0x8)));
                r[1].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = 0xa;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    if (r[2].ud[0] == 0)
                    {
                        call.ctx->pc = 0x1b1270; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                    }
                    r[3].ud[0] = call.ctx->lo;
                    if (sd(r[3].ud[0]) > 0)
                    {
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x330) = ((r[3].uw[0] << 1) + r[3].uw[0]) << 2;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x334) = 0xd4;
                        r[3].ud[0] = 0xc;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x338) = r[3].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x33c) = r[3].uw[0];
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x320) = r[19].uw[0] + 0x12f;
                        r[2].ud[0] = sx(r[21].uw[0] + 0x17);
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x324) = r[2].uw[0];
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x328) = r[3].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x32c) = r[3].uw[0];
                        r[4].ud[0] = 0;
                        r[5] = r[18];
                        r[6].ud[0] = sx(call.sp() + 0x320);
                        r[7].ud[0] = sx(call.sp() + 0x330);
                        if (call.callGuest(8, 0x15c000, 0x1b12d4)) // set2DSprite
                            return;
                    }
                L1b12d4:
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(CDngStatusData, slotCounts, call.ram, r[23].uw[0])));
                    r[2].ud[0] = 0xa;
                    bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                    r[3].ud[0] = call.ctx->hi;
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x350) = ((r[3].uw[0] << 1) + r[3].uw[0]) << 2;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x354) = 0xd4;
                    r[3].ud[0] = 0xc;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x358) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x35c) = r[3].uw[0];
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x340) = r[19].uw[0] + 0x13b;
                    r[2].ud[0] = sx(r[21].uw[0] + 0x17);
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x344) = r[2].uw[0];
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x348) = r[3].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x34c) = r[3].uw[0];
                    r[4].ud[0] = 0;
                    r[5] = r[18];
                    r[6].ud[0] = sx(call.sp() + 0x340);
                    r[7].ud[0] = sx(call.sp() + 0x350);
                    if (call.callGuest(8, 0x15c000, 0x1b1340)) // set2DSprite
                        return;
                }
            }
        L1b1340:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1b1344:
            r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b1130))
                return;
        }
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x370) = 0x9a;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x374) = 1;
        r[4].ud[0] = 0x66;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x378) = r[4].uw[0];
        r[3].ud[0] = 0x29;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x37c) = r[3].uw[0];
        r[2].ud[0] = 0x1fc;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x360) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x364) = r[21].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x368) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x36c) = r[3].uw[0];
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x360);
        r[7].ud[0] = sx(call.sp() + 0x370);
        if (call.callGuest(8, 0x15c000, 0x1b139c)) // set2DSprite
            return;
    L1b139c:
        r[2].ud[0] = sx(world().btUraDungeon);
        if (r[2].ud[0] != 0)
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x390) = 0xda;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x394) = 0x2b;
            r[4].ud[0] = 0x26;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x398) = r[4].uw[0];
            r[3].ud[0] = 0x29;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x39c) = r[3].uw[0];
            r[2].ud[0] = 0x23c;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x380) = r[2].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x384) = r[21].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x388) = r[4].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x38c) = r[3].uw[0];
            r[4].ud[0] = 0;
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0x380);
            r[7].ud[0] = sx(call.sp() + 0x390);
            if (call.callGuest(8, 0x15c000, 0x1b13f4)) // set2DSprite
                return;
        }
    L1b13f4:
        r[2].ud[0] = sx(world().equipMasuisyou);
        if (r[2].ud[0] != 0)
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3b0) = 0;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3b4) = 0xa0;
            r[3].ud[0] = 0x20;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3b8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3bc) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3a0) = 0x1fe;
            r[2].ud[0] = sx(r[21].uw[0] + 0x5);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3a4) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3a8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3ac) = r[3].uw[0];
            r[4].ud[0] = 0;
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0x3a0);
            r[7].ud[0] = sx(call.sp() + 0x3b0);
            if (call.callGuest(8, 0x15c000, 0x1b1448)) // set2DSprite
                return;
        }
    L1b1448:
        r[2].ud[0] = sx(w.dunMapReady);
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 0x20;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3d0) = r[3].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3d4) = 0xa0;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3d8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3dc) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3c0) = 0x21e;
            r[2].ud[0] = sx(r[21].uw[0] + 0x5);
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3c4) = r[2].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3c8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3cc) = r[3].uw[0];
            r[4].ud[0] = 0;
            r[5] = r[17];
            r[6].ud[0] = sx(call.sp() + 0x3c0);
            r[7].ud[0] = sx(call.sp() + 0x3d0);
            if (call.callGuest(8, 0x15c000, 0x1b149c)) // set2DSprite
                return;
        }
    L1b149c:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, dungeon, call.ram, w.dunStatus)));
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = sx(0x26b000u + r[3].uw[0]);
        r[3].ud[0] = sx(DC_ELEMENT(DunStatusTables, floorCounts, call.ram, r[2].uw[0]));
        r[2].ud[0] = sx(DC_MEMBER(ArgSpills, r6, call.ram, call.sp() + 0xbc) + 0x1);
        if (r[2].ud[0] == r[3].ud[0])
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3f0) = 0x78;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3f4) = 0x9e;
            r[3].ud[0] = 0x26;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3f8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3fc) = 0x12;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x3e0) = 0x23c;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x3e4) = r[21].uw[0] + 0x12;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x3e8) = r[3].uw[0];
            r[2].ud[0] = 0x11;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x3ec) = r[2].uw[0];
            r[4].ud[0] = 0;
            r[5] = r[18];
            r[6].ud[0] = sx(call.sp() + 0x3e0);
            r[7].ud[0] = sx(call.sp() + 0x3f0);
            if (call.callGuest(8, 0x15c000, 0x1b151c)) // set2DSprite
                return;
        L1b151c:
        }
        else
        {
            r[2].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[16].ud[0] = 0x245;
            }
            else
            {
                r[16].ud[0] = 0x23f;
            }
            r[3].ud[0] = sx(DC_MEMBER(ArgSpills, r6, call.ram, call.sp() + 0xbc) + 0x1);
            r[2].ud[0] = sd(r[3].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = 0xa;
                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                if (r[2].ud[0] == 0)
                {
                    call.ctx->pc = 0x1b1564; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[3].ud[0] = call.ctx->lo;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x410) = ((r[3].uw[0] << 1) + r[3].uw[0]) << 2;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x414) = 0x9e;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x418) = 0xc;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x41c) = 0x12;
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x400) = r[16].uw[0] - 0x4;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x404) = r[21].uw[0] + 0x12;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x408) = 0xe;
                r[2].ud[0] = 0x11;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x40c) = r[2].uw[0];
                r[4].ud[0] = 0;
                r[5] = r[18];
                r[6].ud[0] = sx(call.sp() + 0x400);
                r[7].ud[0] = sx(call.sp() + 0x410);
                if (call.callGuest(8, 0x15c000, 0x1b15cc)) // set2DSprite
                    return;
            }
        L1b15cc:
            r[3].ud[0] = sx(DC_MEMBER(ArgSpills, r6, call.ram, call.sp() + 0xbc) + 0x1);
            r[2].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x430) = ((r[3].uw[0] << 1) + r[3].uw[0]) << 2;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x434) = 0x9e;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x438) = 0xc;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x43c) = 0x12;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x420) = r[16].uw[0] + 0x9;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x424) = r[21].uw[0] + 0x12;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x428) = 0xe;
            r[2].ud[0] = 0x11;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x42c) = r[2].uw[0];
            r[4].ud[0] = 0;
            r[5] = r[18];
            r[6].ud[0] = sx(call.sp() + 0x420);
            r[7].ud[0] = sx(call.sp() + 0x430);
            if (call.callGuest(8, 0x15c000, 0x1b1648)) // set2DSprite
                return;
        }
    L1b1648:
        r[20].ud[0] = sx(((r[20].uw[0] << 2) + r[20].uw[0]) << 3);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x450) = 0x4a;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x454) = 0x48;
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x458) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x45c) = r[3].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0xfc);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x440) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x444) = r[21].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x448) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x44c) = r[3].uw[0];
        r[4].ud[0] = 0;
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0x440);
        r[7].ud[0] = sx(call.sp() + 0x450);
        if (call.callGuest(8, 0x15c000, 0x1b169c)) // set2DSprite
            return;
    L1b169c:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x470) = 0x5a;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x474) = 0x48;
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x478) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x47c) = r[3].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0x113);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x460) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x464) = r[21].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x468) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x46c) = r[3].uw[0];
        r[4].ud[0] = 0;
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0x460);
        r[7].ud[0] = sx(call.sp() + 0x470);
        if (call.callGuest(8, 0x15c000, 0x1b16e4)) // set2DSprite
            return;
    L1b16e4:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x490) = 0x4a;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x494) = 0x58;
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x498) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x49c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x480) = r[20].uw[0] + 0xfc;
        r[2].ud[0] = sx(r[21].uw[0] + 0x16);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x484) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x488) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x48c) = r[3].uw[0];
        r[4].ud[0] = 0;
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0x480);
        r[7].ud[0] = sx(call.sp() + 0x490);
        if (call.callGuest(8, 0x15c000, 0x1b1730)) // set2DSprite
            return;
    L1b1730:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x4b0) = 0x5a;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x4b4) = 0x58;
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x4b8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4bc) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x4a0) = r[20].uw[0] + 0x113;
        r[2].ud[0] = sx(r[21].uw[0] + 0x16);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x4a4) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x4a8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4ac) = r[3].uw[0];
        r[4].ud[0] = 0;
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0x4a0);
        r[7].ud[0] = sx(call.sp() + 0x4b0);
        if (call.callGuest(8, 0x15c000, 0x1b177c)) // set2DSprite
            return;
    L1b177c:
        r[1].ud[0] = 0x1dc0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(btActStatus(call.ram).hurtShake));
        r[21].ud[0] = sx(r[21].uw[0] - r[2].uw[0]);
        r[16].ud[0] = sx(r[21].uw[0] + 0x6a);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x4d0) = 0x78;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x4d4) = 0x37;
        r[4].ud[0] = 0x2a;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x4d8) = r[4].uw[0];
        r[3].ud[0] = 0x1d;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4dc) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x4c0) = 0x18;
        r[2].ud[0] = 0x18c;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x4c4) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x4c8) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4cc) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x4c0);
        r[7].ud[0] = sx(call.sp() + 0x4d0);
        if (call.callGuest(8, 0x15c310, 0x1b17e0)) // set2DSprite
            return;
    L1b17e0:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x4f0) = 0xa2;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x4f4) = 0x37;
        r[4].ud[0] = 0x2b;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x4f8) = r[4].uw[0];
        r[3].ud[0] = 0x10;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4fc) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x4e0) = 0x45;
        r[2].ud[0] = 0x188;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x4e4) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x4e8) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x4ec) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x4e0);
        r[7].ud[0] = sx(call.sp() + 0x4f0);
        if (call.callGuest(8, 0x15c310, 0x1b1834)) // set2DSprite
            return;
    L1b1834:
        r[3].ud[0] = sx(w.dunStatus);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
        r[6] = {};
        r[7] = {};
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[5].uw[0], r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(CDngStatusData, weaponSlots, call.ram, (r[5].uw[0] + r[3].uw[0]) + 0x4340)));
        r[2].ud[0] = sx((((r[3].uw[0] << 5) - r[3].uw[0]) << 3) + r[4].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(WeaponHave, weaponId, call.ram, r[2].uw[0] + 0x450c)));
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = sx(0x26b020u + (r[5].uw[0] << 2));
        r[3].ud[0] = sx(DC_ELEMENT(DunStatusTables, charaWeapons, call.ram, r[2].uw[0]));
        r[2].ud[0] = sx(r[3].uw[0] + 0x1);
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[7].ud[0] = 0x20;
        }
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[6].ud[0] = 0x20;
            r[7] = r[6];
        }
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x510) = r[6].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x514) = r[7].uw[0];
        r[3].ud[0] = 0x20;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x518) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x51c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x500) = 0x1d;
        r[2].ud[0] = 0x184;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x504) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x508) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x50c) = r[3].uw[0];
        r[8].ud[0] = r[16].ud[0] & 0xff;
        r[4].ud[0] = 0;
        r[5] = r[17];
        r[6].ud[0] = sx(call.sp() + 0x500);
        r[7].ud[0] = sx(call.sp() + 0x510);
        if (call.callGuest(8, 0x15c310, 0x1b18e8)) // set2DSprite
            return;
    L1b18e8:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x520, saves);
    }
    DC_RESUMES(0x1b04f0, 0x1b0560, 0x1b0580, 0x1b05c4, 0x1b0624, 0x1b063c, 0x1b0690, 0x1b06f0, 0x1b069c, 0x1b0758,
               0x1b0780, 0x1b07c0, 0x1b07d0, 0x1b07ec, 0x1b0848, 0x1b0854, 0x1b0870, 0x1b08bc, 0x1b0920, 0x1b0980,
               0x1b0998, 0x1b09f0, 0x1b0a54, 0x1b09fc, 0x1b0ac0, 0x1b0ae8, 0x1b0b28, 0x1b0b64, 0x1b0b74, 0x1b0bc0,
               0x1b0c04, 0x1b0c40, 0x1b0c50, 0x1b0c98, 0x1b0cf4, 0x1b0d00, 0x1b0d1c, 0x1b0d6c, 0x1b0dfc, 0x1b0e08,
               0x1b0e8c, 0x1b0e2c, 0x1b0ea8, 0x1b0f28, 0x1b0f34, 0x1b0fb4, 0x1b0f58, 0x1b0fd0, 0x1b1010, 0x1b1078,
               0x1b1168, 0x1b1180, 0x1b11e0, 0x1b1248, 0x1b12d4, 0x1b1340, 0x1b1130, 0x1b139c, 0x1b13f4, 0x1b1448,
               0x1b149c, 0x1b151c, 0x1b15cc, 0x1b1648, 0x1b169c, 0x1b16e4, 0x1b1730, 0x1b177c, 0x1b17e0, 0x1b1834,
               0x1b18e8);

    // int CheckHealZone(): whether the player stands in a heal zone of the floor map.
    DC_FUNCTION(0x1af6e0, "CheckHealZone__Fv", int, CheckHealZone, ())
    {
        Frame<0x90> frame;
        sceVu0CopyVector(frame + 0x50, 0x1ea1d30);
        btActStatus().inHealZone = 0;
        int fptosi2 = fptosi((80.0f + asFloat(Pointer<FVector>(frame + 0x50)->x)) / 160.0f);
        int n = frame + 0x58;
        int fptosi3 = fptosi((80.0f + asFloat(Member(FVector, z, uint32_t(n)))) / 160.0f);
        int nowDngMap = world().nowDngMap;
        int part = Pointer<DngCell>(((fptosi2 + (((fptosi3 << 2) + fptosi3) << 2)) << 4) + nowDngMap + 40016)->part;
        if (part == -1)
            return 0;
        int n2 = nowDngMap + (((((part << 3) - part) << 2) + part) << 4);
        int n3 = n2 + 1568;
        if (!Member(CDungeonParts, hasHealZone, uint32_t(n2 + 1592)))
            return 0;
        sceVu0CopyVector(frame + 0x60, n3);
        Pointer<FVector>(frame + 0x60)->x = (asFloat(Pointer<FVector>(frame + 0x60)->x) + 160.0f * Float(fptosi2)).bits;
        Member(FVector, z, frame + 0x68) = (asFloat(Member(FVector, z, frame + 0x68)) + 160.0f * Float(fptosi3)).bits;
        sceVu0CopyVector(frame + 0x70, frame + 0x60);
        sceVu0CopyVector(frame + 0x80, frame + 0x60);
        Pointer<FVector>(frame + 0x70)->x = (asFloat(Pointer<FVector>(frame + 0x70)->x) - asFloat(Member(CDungeonParts, healZoneWidth, uint32_t(n3 + 16))) / 2.0f).bits;
        int n4 = frame + 0x78;
        Member(FVector, z, uint32_t(n4)) = (asFloat(Member(FVector, z, uint32_t(n4))) - asFloat(Member(CDungeonParts, healZoneDepth, uint32_t(n3 + 20))) / 2.0f).bits;
        Pointer<FVector>(frame + 0x80)->x = (asFloat(Pointer<FVector>(frame + 0x80)->x) + asFloat(Member(CDungeonParts, healZoneWidth, uint32_t(n3 + 16))) / 2.0f).bits;
        int n5 = frame + 0x88;
        Member(FVector, z, uint32_t(n5)) = (asFloat(Member(FVector, z, uint32_t(n5))) + asFloat(Member(CDungeonParts, healZoneDepth, uint32_t(n3 + 20))) / 2.0f).bits;
        Float x = asFloat(Pointer<FVector>(frame + 0x50)->x);
        if (x >= asFloat(Pointer<FVector>(frame + 0x70)->x) && x <= asFloat(Pointer<FVector>(frame + 0x80)->x))
        {
            Float z = asFloat(Member(FVector, z, uint32_t(n)));
            if (z >= asFloat(Member(FVector, z, uint32_t(n4))) && z < asFloat(Member(FVector, z, uint32_t(n5))) && asFloat(Member(FVector, y, frame + 0x54)) < asFloat(Member(FVector, y, frame + 0x64)))
            {
                btActStatus().inHealZone = 1;
                return 1;
            }
        }
        return 0;
    }

    // void ValuePrint(int, int, int, int, unsigned char): a number drawn with the status font, digit by digit.
    DC_ROUTINE(0x1b0060, "ValuePrint__FiiiiUc", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1b00b8: goto L1b00b8;
        case 0x1b013c: goto L1b013c;
        case 0x1b01c0: goto L1b01c0;
        case 0x1b0224: goto L1b0224;
        default: break;
        }
        call.open(0xf0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[16] = r[7];
        r[18] = r[8];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29b540;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1b00b8)) // CTextureManager::GetTexture
            return;
    L1b00b8:
        r[23] = r[2];
        r[2].ud[0] = sx(((r[16].uw[0] << 1) + r[16].uw[0]) << 2);
        r[22].ud[0] = sx(r[2].uw[0] + 0xb0);
        r[16] = {};
        r[2].ud[0] = 0x64;
        bozo::div(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x1b00e0; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[17].ud[0] = call.ctx->lo;
        if (sd(r[17].ud[0]) > 0)
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = ((r[17].uw[0] << 1) + r[17].uw[0]) << 2;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[22].uw[0];
            r[2].ud[0] = 0xc;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[2].uw[0];
            r[4].ud[0] = 0;
            r[5] = r[23];
            r[6].ud[0] = sx(call.sp() + 0x90);
            r[7].ud[0] = sx(call.sp() + 0xa0);
            r[8] = r[18];
            if (call.callGuest(8, 0x15c310, 0x1b013c)) // set2DSprite
                return;
        L1b013c:
            r[3].ud[0] = sx((r[17].uw[0] << 2) + r[17].uw[0]);
            r[2].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 2);
            r[19].ud[0] = sx(r[19].uw[0] - r[2].uw[0]);
            r[21].ud[0] = sx(r[21].uw[0] + 0xc);
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        }
        r[2].ud[0] = 0xa;
        bozo::div(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x1b016c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[17].ud[0] = call.ctx->lo;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = ((r[17].uw[0] << 1) + r[17].uw[0]) << 2;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[22].uw[0];
        r[2].ud[0] = 0xc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[21].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[20].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[2].uw[0];
        r[4].ud[0] = 0;
        r[5] = r[23];
        r[6].ud[0] = sx(call.sp() + 0xb0);
        r[7].ud[0] = sx(call.sp() + 0xc0);
        r[8] = r[18];
        if (call.callGuest(8, 0x15c310, 0x1b01c0)) // set2DSprite
            return;
    L1b01c0:
        r[2].ud[0] = 0xa;
        bozo::div(call.ctx->hi, call.ctx->lo, r[19].uw[0], r[2].uw[0]);
        r[17].ud[0] = call.ctx->hi;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = ((r[17].uw[0] << 1) + r[17].uw[0]) << 2;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[22].uw[0];
        r[3].ud[0] = 0xc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[3].uw[0];
        r[2].ud[0] = sx(r[21].uw[0] + 0xc);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[20].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[3].uw[0];
        r[4].ud[0] = 0;
        r[5] = r[23];
        r[6].ud[0] = sx(call.sp() + 0xd0);
        r[7].ud[0] = sx(call.sp() + 0xe0);
        r[8] = r[18];
        if (call.callGuest(8, 0x15c310, 0x1b0224)) // set2DSprite
            return;
    L1b0224:
        r[2].ud[0] = sx(r[16].uw[0] + 0x2);
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x1b0060, 0x1b00b8, 0x1b013c, 0x1b01c0, 0x1b0224);

    // CSHOT_FIREBAR::Draw(): it calls CTextureManager::ReloadTexture, fptosi, set3DCellModel.
    DC_FUNCTION(0x1af1e0, "Draw__13CSHOT_FIREBARFv", void, CSHOT_FIREBAR_Draw, (int self))
    {
        int n = 0;
        int i = 0;
        int n3;
        int n4;
        for (;;)
        {
            if (i >= 24)
                return;
            loopTurned();
            int n2 = i << 2;
            if (Pointer<CSHOT_FIREBAR>(n2 + self)->state[0] != 0xffffffff)
            {
                if (!n)
                {
                    CTextureManager_ReloadTexture(0x1c75870, 0, 70);
                    n = 1;
                }
                int kind = Pointer<CSHOT_FIREBAR>(n2 + self)->kind[0];
                if (kind != 4)
                {
                    if (kind != 3)
                    {
                        if (kind != 2)
                        {
                            n3 = 1;
                            if (kind != 1)
                                n4 = 0;
                            else
                                n4 = 1;
                        }
                        else
                        {
                            n4 = 1;
                            n3 = 0;
                        }
                    }
                    else
                    {
                        n4 = 0;
                        n3 = 0;
                    }
                }
                else
                {
                    n4 = 2;
                    n3 = 1;
                }
                int n5 = fptosi(asFloat(Pointer<CSHOT_FIREBAR>(n2 + self)->fade[0])) & 255;
                set3DCellModel2(self + (i << 4), 0x29b530, asFloat(Pointer<CSHOT_FIREBAR>(n2 + self)->turn[0]), n4 << 7, n3 << 7, 128, 128, n5);
            }
            i++;
        }
    }

    // DrawWaterLing(): it calls CTextureManager::GetTexture, MGSetGsALPHA, MGSetGsZBUF, MGRotTransPers, fptoui,
    // set3DSprite.
    DC_FUNCTION(0x1afae0, "DrawWaterLing__Fv", int, DrawWaterLing, ())
    {
        Frame<0x100> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29b538, -1);
        Pointer<GsAlphaReg> gsAlphaReg(frame + 0xf0);
        gsAlphaReg->value = *Pointer<uint64_t>(0x2a23e8);
        Pointer<GsAlphaFields>(frame + 0xf0)->blend &= -4;
        Pointer<GsAlphaFields>(frame + 0xf0)->blend = (Pointer<GsAlphaFields>(frame + 0xf0)->blend & -13) | 8;
        Pointer<GsAlphaFields>(frame + 0xf0)->blend &= -49;
        Pointer<GsAlphaFields>(frame + 0xf0)->blend = (Pointer<GsAlphaFields>(frame + 0xf0)->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaReg);
        Pointer<GsZbufReg> gsZbufReg(frame + 0xf8);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0xfc) = (Member(GsZbufFields, mask, frame + 0xfc) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        int i = 0;
        Pointer<DrawWaterLingFrame> drawWaterLingFrame;
        for (;;)
        {
            if (i >= 6)
            {
                MGSetGsALPHA(0);
                return MGSetGsZBUF(0);
            }
            loopTurned();
            int n = i << 5;
            int n2 = n + 0x1d56514;
            if (int(Member(WaterLing, life, uint32_t(n2))) > 0)
            {
                Float size = asFloat(Member(WaterLing, size, uint32_t(n + 0x1d56510)));
                Float x = asFloat(Pointer<WaterLing>(n + 0x1d56500)->pos.x);
                Float f = x - size;
                Pointer<FVector>(frame + 0x60)->x = f.bits;
                Float y = asFloat(Member(WaterLing, pos.y, uint32_t(n + 0x1d56504)));
                Member(FVector, y, frame + 0x64) = y.bits;
                Float z = asFloat(Member(WaterLing, pos.z, uint32_t(n + 0x1d56508)));
                Float f2 = z - size;
                Member(FVector, z, frame + 0x68) = f2.bits;
                Float f3 = size + x;
                Pointer<FVector>(frame + 0x70)->x = f3.bits;
                Member(FVector, y, frame + 0x74) = y.bits;
                Member(FVector, z, frame + 0x78) = f2.bits;
                Pointer<FVector>(frame + 0x80)->x = f.bits;
                Member(FVector, y, frame + 0x84) = y.bits;
                Float f4 = size + z;
                Member(FVector, z, frame + 0x88) = f4.bits;
                Pointer<FVector>(frame + 0x90)->x = f3.bits;
                Member(FVector, y, frame + 0x94) = y.bits;
                Member(FVector, z, frame + 0x98) = f4.bits;
                int n3 = 1;
                for (int i2 = 0; turn(i2 < 4); i2++)
                {
                    drawWaterLingFrame = Pointer<DrawWaterLingFrame>((i2 << 4) + (frame + 0));
                    drawWaterLingFrame->corners[0].w = Float(1.0f).bits;
                    if (!MGRotTransPers(drawWaterLingFrame.address + 160, drawWaterLingFrame.address + 96, 0))
                        n3 = 0;
                }
                if (n3)
                {
                    Float f5 = asFloat(*Pointer<uint32_t>(0x2a1dd4)) * Float(int(Member(WaterLing, life, uint32_t(n2))));
                    Pointer<IntRect>(frame + 0xe0)->x = 0;
                    Member(IntRect, y, frame + 0xe4) = 64;
                    Member(IntRect, w, frame + 0xe8) = 64;
                    Member(IntRect, h, frame + 0xec) = 64;
                    set3DSprite2(0, texture2, frame + 0xe0, frame + 0xa0, frame + 0xb0, frame + 0xc0, frame + 0xd0, fptoui(f5));
                }
            }
            i++;
        }
    }

    // BtGetStatusPal(int, float, float): a leaf (no calls).
    DC_FUNCTION(0x1b03f0, "BtGetStatusPal__Fiff", int, BtGetStatusPal, (int a0, Float a1, Float a2))
    {
        if (a2 <= asFloat(*Pointer<uint32_t>(0x2a1d0c)) * a1)
        {
            if (a2 <= asFloat(*Pointer<uint32_t>(0x2a1a80)) * a1 && a2 > asFloat(*Pointer<uint32_t>(0x2a1a38)) * a1)
                return 0x2a2ba0;
            return 0x2a2ba4;
        }
        if (!a0)
            return 0x2a2b98;
        return 0x2a2b9c;
    }

    // BtGetStatusPal2(int, float, float): a leaf (no calls).
    DC_FUNCTION(0x1b0470, "BtGetStatusPal2__Fiff", int, BtGetStatusPal2, (int a0, Float a1, Float a2))
    {
        if (a2 <= asFloat(*Pointer<uint32_t>(0x2a1d0c)) * a1)
        {
            if (a2 <= asFloat(*Pointer<uint32_t>(0x2a1a80)) * a1 && a2 > asFloat(*Pointer<uint32_t>(0x2a1a38)) * a1)
                return 0x2a2bb0;
            return 0x2a2bb4;
        }
        if (!a0)
            return 0x2a2ba8;
        return 0x2a2bac;
    }

    // setItemToReserved(char *, int, int, char *, int, int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode,
    // CTextureManager::GetTexture, MoveImageTest.
    DC_ROUTINE(0x1b1ef0, "setItemToReserved__FPciiPcii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {21, 0x70}, {20, 0x60}, {19, 0x50},
                                                                    {18, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x1b1f38: goto L1b1f38;
        case 0x1b1f48: goto L1b1f48;
        case 0x1b1f60: goto L1b1f60;
        case 0x1b1f74: goto L1b1f74;
        case 0x1b1f80: goto L1b1f80;
        case 0x1b1f8c: goto L1b1f8c;
        case 0x1b1fa4: goto L1b1fa4;
        case 0x1b1fc0: goto L1b1fc0;
        case 0x1b2030: goto L1b2030;
        case 0x1b2040: goto L1b2040;
        case 0x1b2050: goto L1b2050;
        case 0x1b2068: goto L1b2068;
        case 0x1b207c: goto L1b207c;
        case 0x1b2088: goto L1b2088;
        case 0x1b2094: goto L1b2094;
        default: break;
        }
        call.open(0xa0, saves);
        r[16] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[5] = {};
        goto L1b1f8c;
        if (call.callGuest(8, 0x120c80, 0x1b1f38)) // sceVif1PkCnt
            return;
    L1b1f38:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x1b1f48)) // sceVif1PkOpenDirectCode
            return;
    L1b1f48:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1b1f60)) // sceVif1PkOpenGifTag
            return;
    L1b1f60:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x1b1f74)) // sceVif1PkAddGsAD
            return;
    L1b1f74:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120ed8, 0x1b1f80)) // sceVif1PkCloseGifTag
            return;
    L1b1f80:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120e90, 0x1b1f8c)) // sceVif1PkCloseDirectCode
            return;
    L1b1f8c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[16];
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1b1fa4)) // CTextureManager::GetTexture
            return;
    L1b1fa4:
        r[16] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[19];
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1b1fc0)) // CTextureManager::GetTexture
            return;
    L1b1fc0:
        r[5].ud[0] = sx(static_cast<uint32_t>(DC_FIELD(CTexture, tex0, call.ram, r[16].uw[0]))) & 0x3fff;
        r[9].ud[0] = sx(static_cast<uint32_t>(DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]))) & 0x3fff;
        r[3].ud[0] = (DC_FIELD(CTexture, tex0, call.ram, r[16].uw[0]) >> 14) & 0x3f;
        r[6].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0] << 32) >> 32);
        r[10].ud[0] = static_cast<uint64_t>(sd(((DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]) >> 14) & 0x3f) << 32) >> 32);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[21].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[20].uw[0];
        r[2].ud[0] = 0x20;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[2].uw[0];
        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[18].ud[0];
        DC_MEMBER(StackArgs, arg10, call.ram, call.sp() + 0x8) = r[17].ud[0];
        DC_MEMBER(StackArgs, arg11, call.ram, call.sp() + 0x10) = 0;
        r[4].ud[0] = 0;
        r[7].ud[0] = 0x13;
        r[8].ud[0] = sx(call.sp() + 0x90);
        r[11] = r[7];
        if (call.callGuest(8, 0x140660, 0x1b2030)) // MoveImageTest
            return;
    L1b2030:
        r[5] = {};
        goto L1b2094;
        if (call.callGuest(8, 0x120c80, 0x1b2040)) // sceVif1PkCnt
            return;
    L1b2040:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x1b2050)) // sceVif1PkOpenDirectCode
            return;
    L1b2050:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1b2068)) // sceVif1PkOpenGifTag
            return;
    L1b2068:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x1b207c)) // sceVif1PkAddGsAD
            return;
    L1b207c:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120ed8, 0x1b2088)) // sceVif1PkCloseGifTag
            return;
    L1b2088:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120e90, 0x1b2094)) // sceVif1PkCloseDirectCode
            return;
    L1b2094:
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1b1ef0, 0x1b1f38, 0x1b1f48, 0x1b1f60, 0x1b1f74, 0x1b1f80, 0x1b1f8c, 0x1b1fa4, 0x1b1fc0, 0x1b2030,
               0x1b2040, 0x1b2050, 0x1b2068, 0x1b207c, 0x1b2088, 0x1b2094);
}
