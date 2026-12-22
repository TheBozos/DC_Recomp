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
    DC_FUNCTION(0x1b0260, "BtStatusAlarmInit__Fv", void, BtStatusAlarmInit, ())
    {
        World &w = world();
        static constexpr uint8_t kColours[] = {64, 193, 130, 128, 255, 128, 0, 128, 255, 0, 198, 128, 255, 0, 0,
            128, 0, 129, 255, 128, 255, 32, 0, 128, 63, 0, 49, 128, 63, 0, 0, 128};
        w.btAlarmAlpha = 128;
        w.btAlarmPhase = 0;
        uint32_t n = 0;
        for (;;)
        {
            if (n >= 32)
                return;
            *Pointer<uint8_t>(n + 0x2a2b98) = kColours[int(n)];
            n++;
        }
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
    DC_FUNCTION(0x1b1a50, "BtStatusErrStep__Fv", void, BtStatusErrStep, ())
    {
        Frame<0x70> frame;
        World &w = world();
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        int n = dunStatus.address + 4;
        w.btErrFrames++;
        if (dunStatus->statusErrors[int8_t(dunStatus->chara)] & 16 && int(w.btErrFrames) >= 180)
        {
            int chara = int8_t(Member(CDngStatusData, chara, uint32_t(n)));
            int dptoli2 = dptoli(dpmul(*Pointer<uint64_t>(0x2a1860), litodp(int16_t(dunStatus->hpMax[chara]))));
            CUserStatus_AddNowLife(dunStatus, int8_t(chara), int16_t(0 - dptoli2), 10.0f);
            int n2 = frame + 0x40;
            *Pointer<Quad>(n2) = *Pointer<Quad>(0x26b060);
            int n3 = frame + 0x50;
            uint64_t n4 = *Pointer<uint64_t>(0x26b050);
            *Pointer<Quad>(n3) = *Pointer<Quad>(0x26b040);
            *Pointer<uint64_t>(n3 + 16) = n4;
            *Pointer<uint32_t>(frame + 0x44) = Pointer<BtStatusErrStepFrame>(frame + 0)->hitHeights[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)];
            HitValueEntry(w.dunHitValues, n2, dptoli2, 2, charaMain().rootFrame);
        }
        if (int(w.btErrFrames) >= 180)
            w.btErrFrames = 0;
        BtStatusErrColorSet();
    }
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
                part = Pointer<DngCell>(((i2 + i * 20) << 4) + nowDngMap + 40016)->part;
                if (part != -1)
                {
                    n = nowDngMap + part * 464;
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
            int n = i * 5;
            int n2 = n * 80 + nowMonstorUnit;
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
            w.statusColor.r = Float(127.5f).bits;
            w.statusColor.g = Float(127.5f).bits;
            w.statusColor.b = Float(127.5f).bits;
            n = 1;
        }
        if (statusErrors & 64)
        {
            w.statusColor.r = Float(50.0f).bits;
            w.statusColor.g = Float(75.0f).bits;
            w.statusColor.b = Float(127.5f).bits;
            n = 1;
        }
        if (statusErrors & 16)
        {
            w.statusColor.r = Float(47.0f).bits;
            w.statusColor.g = Float(0.5f).bits;
            w.statusColor.b = Float(63.75f).bits;
            n = 1;
        }
        if (!(statusErrors & 8))
            return n;
        w.statusColor.r = Float(127.5f).bits;
        w.statusColor.g = Float(80.0f).bits;
        w.statusColor.b = Float(15.0f).bits;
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
                Pointer<IntRect>(frame + 0xb0)->x = x * 62 + 132;
                Member(IntRect, y, frame + 0xb4) = y * 36 + 84;
                Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0x3e)).bits;
                Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0x24)).bits;
                Pointer<IntRect>(frame + 0xa0)->x = Float(Float::raw(0x1ae)).bits;
                Member(IntRect, y, frame + 0xa4) = a0 - 10;
                Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0x3e)).bits;
                Member(IntRect, h, frame + 0xac) = Float(Float::raw(0x23)).bits;
                set2DSprite(0, texture2, frame + 0xa0, frame + 0xb0);
            }
            i4--;
        }
    }

    // void topStatusInfo(int, int, int): the dungeon's status display: the characters' life and water bars, the
    // ailments, the alarm, the weapon, the map's marks (the status at dunStatus).
    DC_FUNCTION(0x1b04f0, "topStatusInfo__Fiii", void, topStatusInfo, (int a0, int a1, int a2))
    {
        Frame<0x520> frame;
        World &w = world();
        uint32_t n = a2;
        int n2 = a0 - 10 + int16_t(btActStatus().hurtShake);
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29b550, -1);
        int texture22 = CTextureManager_GetTexture2(0x1c75870, 0x29b540, -1);
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        Pointer<CDngStatusData> dngStatusData((int8_t(dunStatus->chara) << 1) + dunStatus.address);
        Float f = Float(int16_t(dngStatusData->hp[0]));
        Float f2 = Float(int16_t(dngStatusData->hpMax[0]));
        int fptosi2 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1e00)) * f2);
        if (fptosi2 < 2)
            fptosi2 = 2;
        int n3 = (fptosi2 >> 2) + 1;
        if (n3 < 2)
            n3 = 2;
        int btAlarmAlpha = 128;
        if (f <= asFloat(*Pointer<uint32_t>(0x2a1d0c)) * f2)
            btAlarmAlpha = w.btAlarmAlpha;
        int btGetStatusPal = BtGetStatusPal(0, f2, f);
        int btGetStatusPal2 = BtGetStatusPal2(0, f2, f);
        Pointer<IntRect>(frame + 0xd0)->x = Float(Float::raw(0x68)).bits;
        Member(IntRect, y, frame + 0xd4) = Float(Float::raw(0x70)).bits;
        Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x4)).bits;
        Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x10)).bits;
        Pointer<IntRect>(frame + 0xc0)->x = Float(Float::raw(0x30)).bits;
        Member(IntRect, y, frame + 0xc4) = n2;
        Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x4)).bits;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x10)).bits;
        set2DSprite3(0, texture2, frame + 0xc0, frame + 0xd0, btAlarmAlpha & 255);
        for (int i = 0; turn(i < n3 - 2); i++)
        {
            Pointer<IntRect>(frame + 0xf0)->x = Float(Float::raw(0x6c)).bits;
            Member(IntRect, y, frame + 0xf4) = Float(Float::raw(0x70)).bits;
            Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x4)).bits;
            Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x10)).bits;
            Pointer<IntRect>(frame + 0xe0)->x = (i << 2) + 52;
            Member(IntRect, y, frame + 0xe4) = n2;
            Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x4)).bits;
            Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x10)).bits;
            set2DSprite3(0, texture2, frame + 0xe0, frame + 0xf0, btAlarmAlpha & 255);
        }
        Pointer<IntRect>(frame + 0x110)->x = Float(Float::raw(0x70)).bits;
        Member(IntRect, y, frame + 0x114) = Float(Float::raw(0x70)).bits;
        Member(IntRect, w, frame + 0x118) = Float(Float::raw(0x4)).bits;
        Member(IntRect, h, frame + 0x11c) = Float(Float::raw(0x10)).bits;
        int n4 = (n3 - 1) << 2;
        Pointer<IntRect>(frame + 0x100)->x = n4 + 48;
        Member(IntRect, y, frame + 0x104) = n2;
        Member(IntRect, w, frame + 0x108) = Float(Float::raw(0x4)).bits;
        Member(IntRect, h, frame + 0x10c) = Float(Float::raw(0x10)).bits;
        set2DSprite3(0, texture2, frame + 0x100, frame + 0x110, btAlarmAlpha & 255);
        if (f > 0.0f)
        {
            int fptosi3 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1e00)) * f);
            Pointer<IntRect>(frame + 0x120)->x = Float(Float::raw(0x34)).bits;
            Member(IntRect, y, frame + 0x124) = n2 + 5;
            Member(IntRect, w, frame + 0x128) = fptosi3 - 2;
            Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x6)).bits;
            set2DSpriteC4(0, frame + 0x120, btGetStatusPal, btGetStatusPal2, btGetStatusPal, btGetStatusPal2);
        }
        int n5 = n4 + 56;
        int valuePrint = ValuePrint(n5, n2 + 7, fptosi(f), 0, btAlarmAlpha & 255);
        int n6 = n5 + valuePrint * 10;
        Pointer<IntRect>(frame + 0x140)->x = Float(Float::raw(0x78)).bits;
        Member(IntRect, y, frame + 0x144) = Float(Float::raw(0xb0)).bits;
        Member(IntRect, w, frame + 0x148) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0xc)).bits;
        Pointer<IntRect>(frame + 0x130)->x = n6;
        Member(IntRect, y, frame + 0x134) = n2 + 7;
        Member(IntRect, w, frame + 0x138) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0xc)).bits;
        set2DSprite3(0, texture22, frame + 0x130, frame + 0x140, btAlarmAlpha & 255);
        ValuePrint(n6 + 10, n2 + 7, fptosi(f2), 0, btAlarmAlpha & 255);
        Pointer<IntRect>(frame + 0x160)->x = Float(Float::raw(0x40)).bits;
        Member(IntRect, y, frame + 0x164) = Float(Float::raw(0xa0)).bits;
        Member(IntRect, w, frame + 0x168) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x16c) = Float(Float::raw(0x10)).bits;
        Pointer<IntRect>(frame + 0x150)->x = Float(Float::raw(0x20)).bits;
        Member(IntRect, y, frame + 0x154) = n2;
        Member(IntRect, w, frame + 0x158) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0x10)).bits;
        set2DSprite3(0, texture2, frame + 0x150, frame + 0x160, btAlarmAlpha & 255);
        Pointer<CDngStatusData> dunStatus2(w.dunStatus);
        int chara = int8_t(dunStatus2->chara);
        int n7 = int8_t(*Pointer<uint8_t>(dunStatus2.address + 17216 + chara));
        int n8 = n7 * 248;
        Float f3 = Float(int16_t(*Pointer<uint16_t>(dunStatus2.address + chara * 2728 + n8 + 17688)));
        Float whp = asFloat(Member(WeaponHave, whp, uint32_t(dunStatus2.address + chara * 2728 + n8 + 17692)));
        Float f4 = asFloat(*Pointer<uint32_t>(0x2a1e04)) * f3;
        int fptosi4 = fptosi(f4);
        if (fptosi4 < 2)
            fptosi4 = 2;
        int n9 = (fptosi4 >> 2) + 2;
        if (n9 < 2)
            n9 = 2;
        int btAlarmAlpha2 = 128;
        if (whp <= asFloat(*Pointer<uint32_t>(0x2a1d0c)) * f3)
            btAlarmAlpha2 = w.btAlarmAlpha;
        int btGetStatusPal3 = BtGetStatusPal(1, f3, whp);
        int btGetStatusPal22 = BtGetStatusPal2(1, f3, whp);
        Pointer<IntRect>(frame + 0x180)->x = Float(Float::raw(0x68)).bits;
        Member(IntRect, y, frame + 0x184) = Float(Float::raw(0x70)).bits;
        Member(IntRect, w, frame + 0x188) = Float(Float::raw(0x4)).bits;
        Member(IntRect, h, frame + 0x18c) = Float(Float::raw(0x10)).bits;
        Pointer<IntRect>(frame + 0x170)->x = Float(Float::raw(0x30)).bits;
        Member(IntRect, y, frame + 0x174) = n2 + 17;
        Member(IntRect, w, frame + 0x178) = Float(Float::raw(0x4)).bits;
        Member(IntRect, h, frame + 0x17c) = Float(Float::raw(0x10)).bits;
        set2DSprite3(0, texture2, frame + 0x170, frame + 0x180, btAlarmAlpha2 & 255);
        for (int i2 = 0; turn(i2 < n9 - 2); i2++)
        {
            Pointer<IntRect>(frame + 0x1a0)->x = Float(Float::raw(0x6c)).bits;
            Member(IntRect, y, frame + 0x1a4) = Float(Float::raw(0x70)).bits;
            Member(IntRect, w, frame + 0x1a8) = Float(Float::raw(0x4)).bits;
            Member(IntRect, h, frame + 0x1ac) = Float(Float::raw(0x10)).bits;
            Pointer<IntRect>(frame + 0x190)->x = (i2 << 2) + 52;
            Member(IntRect, y, frame + 0x194) = n2 + 17;
            Member(IntRect, w, frame + 0x198) = Float(Float::raw(0x4)).bits;
            Member(IntRect, h, frame + 0x19c) = Float(Float::raw(0x10)).bits;
            set2DSprite3(0, texture2, frame + 0x190, frame + 0x1a0, btAlarmAlpha2 & 255);
        }
        Pointer<IntRect>(frame + 0x1c0)->x = Float(Float::raw(0x70)).bits;
        Member(IntRect, y, frame + 0x1c4) = Float(Float::raw(0x70)).bits;
        Member(IntRect, w, frame + 0x1c8) = Float(Float::raw(0x4)).bits;
        Member(IntRect, h, frame + 0x1cc) = Float(Float::raw(0x10)).bits;
        int n10 = (n9 - 1) << 2;
        Pointer<IntRect>(frame + 0x1b0)->x = n10 + 48;
        Member(IntRect, y, frame + 0x1b4) = n2 + 17;
        Member(IntRect, w, frame + 0x1b8) = Float(Float::raw(0x4)).bits;
        Member(IntRect, h, frame + 0x1bc) = Float(Float::raw(0x10)).bits;
        set2DSprite3(0, texture2, frame + 0x1b0, frame + 0x1c0, btAlarmAlpha2 & 255);
        if (whp > 0.0f)
        {
            int fptosi5 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1e04)) * whp);
            Pointer<IntRect>(frame + 0x1d0)->x = Float(Float::raw(0x34)).bits;
            Member(IntRect, y, frame + 0x1d4) = n2 + 22;
            Member(IntRect, w, frame + 0x1d8) = fptosi5 - 2;
            Member(IntRect, h, frame + 0x1dc) = Float(Float::raw(0x6)).bits;
            set2DSpriteC4(0, frame + 0x1d0, btGetStatusPal3, btGetStatusPal22, btGetStatusPal3, btGetStatusPal22);
        }
        Pointer<CDngStatusData> dunStatus3(w.dunStatus);
        int chara2 = int8_t(dunStatus3->chara);
        int weaponSlots = int8_t(Pointer<CDngStatusData>(chara2 + dunStatus3.address)->weaponSlots[0]);
        Pointer<WeaponHave> weaponHave(dunStatus3.address + chara2 * 2728 + weaponSlots * 248 + 17676);
        uint32_t weaponMaxExp = GetWeaponMaxExp(weaponHave);
        int fptosi6 = fptosi(f4);
        Pointer<IntRect>(frame + 0x1e0)->x = Float(Float::raw(0x340)).bits;
        int n11 = ((n2 + 31) >> 1) << 4;
        Member(IntRect, y, frame + 0x1e4) = n11;
        Member(IntRect, w, frame + 0x1e8) = (fptosi6 - 1) << 4;
        Member(IntRect, h, frame + 0x1ec) = Float(Float::raw(0x10)).bits;
        MGFillBox(frame + 0x1e0, 64, 64, 64, btAlarmAlpha2 & 255);
        int abs2 = int16_t(weaponHave->abs);
        if (abs2 > 0)
        {
            int fptosi7 = fptosi(Float(abs2) * (Float(fptosi6) / Float(int(weaponMaxExp))));
            Pointer<IntRect>(frame + 0x1f0)->x = Float(Float::raw(0x340)).bits;
            Member(IntRect, y, frame + 0x1f4) = n11;
            Member(IntRect, w, frame + 0x1f8) = (fptosi7 - 1) << 4;
            Member(IntRect, h, frame + 0x1fc) = Float(Float::raw(0x10)).bits;
            MGFillBox(frame + 0x1f0, 0, 162, 255, btAlarmAlpha2 & 255);
        }
        int n12 = n10 + 56;
        int fptosi8 = fptosi(whp);
        if (whp - Float(fptosi8) > 0.0f)
            fptosi8++;
        int valuePrint2 = ValuePrint(n12, n2 + 24, fptosi8, 0, btAlarmAlpha2 & 255);
        int n13 = n12 + valuePrint2 * 10;
        Pointer<IntRect>(frame + 0x210)->x = Float(Float::raw(0x78)).bits;
        Member(IntRect, y, frame + 0x214) = Float(Float::raw(0xb0)).bits;
        Member(IntRect, w, frame + 0x218) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x21c) = Float(Float::raw(0xc)).bits;
        Pointer<IntRect>(frame + 0x200)->x = n13;
        Member(IntRect, y, frame + 0x204) = n2 + 24;
        Member(IntRect, w, frame + 0x208) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0x20c) = Float(Float::raw(0xc)).bits;
        set2DSprite3(0, texture22, frame + 0x200, frame + 0x210, btAlarmAlpha2 & 255);
        ValuePrint(n13 + 10, n2 + 24, fptosi(f3), 0, btAlarmAlpha2 & 255);
        Pointer<IntRect>(frame + 0x230)->x = Float(Float::raw(0x40)).bits;
        Member(IntRect, y, frame + 0x234) = Float(Float::raw(0xb0)).bits;
        Member(IntRect, w, frame + 0x238) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x23c) = Float(Float::raw(0x10)).bits;
        Pointer<IntRect>(frame + 0x220)->x = Float(Float::raw(0x20)).bits;
        Member(IntRect, y, frame + 0x224) = n2 + 16;
        Member(IntRect, w, frame + 0x228) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x22c) = Float(Float::raw(0x10)).bits;
        set2DSprite3(0, texture2, frame + 0x220, frame + 0x230, btAlarmAlpha2 & 255);
        Pointer<CDngStatusData> dunStatus4(w.dunStatus);
        Pointer<CDngStatusData> dngStatusData2((int8_t(dunStatus4->chara) << 2) + dunStatus4.address);
        Float waterMax = asFloat(dngStatusData2->waterMax[0]);
        Float water = asFloat(dngStatusData2->water[0]);
        int btAlarmAlpha3 = 128;
        if (water < asFloat(*Pointer<uint32_t>(0x2a1a38)) * waterMax)
            btAlarmAlpha3 = w.btAlarmAlpha;
        Pointer<IntRect>(frame + 0x250)->x = Float(Float::raw(0x64)).bits;
        Member(IntRect, y, frame + 0x254) = Float(Float::raw(0x84)).bits;
        Member(IntRect, w, frame + 0x258) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0x25c) = Float(Float::raw(0x14)).bits;
        Pointer<IntRect>(frame + 0x240)->x = Float(Float::raw(0x20)).bits;
        Member(IntRect, y, frame + 0x244) = n2 + 34;
        Member(IntRect, w, frame + 0x248) = Float(Float::raw(0x12)).bits;
        Member(IntRect, h, frame + 0x24c) = Float(Float::raw(0x14)).bits;
        set2DSprite3(0, texture2, frame + 0x240, frame + 0x250, btAlarmAlpha3 & 255);
        int n14 = fptosi(waterMax) / 10;
        for (int i3 = 0; turn(i3 < n14); i3++)
        {
            Pointer<IntRect>(frame + 0x270)->x = Float(Float::raw(0x64)).bits;
            Member(IntRect, y, frame + 0x274) = Float(Float::raw(0x98)).bits;
            Member(IntRect, w, frame + 0x278) = Float(Float::raw(0x12)).bits;
            Member(IntRect, h, frame + 0x27c) = Float(Float::raw(0x14)).bits;
            Pointer<IntRect>(frame + 0x260)->x = i3 * 18 + 50;
            Member(IntRect, y, frame + 0x264) = n2 + 34;
            Member(IntRect, w, frame + 0x268) = Float(Float::raw(0x12)).bits;
            Member(IntRect, h, frame + 0x26c) = Float(Float::raw(0x14)).bits;
            set2DSprite3(0, texture2, frame + 0x260, frame + 0x270, btAlarmAlpha3 & 255);
        }
        if (fptosi(waterMax) % 10)
        {
            Pointer<IntRect>(frame + 0x290)->x = Float(Float::raw(0x64)).bits;
            Member(IntRect, y, frame + 0x294) = Float(Float::raw(0xac)).bits;
            Member(IntRect, w, frame + 0x298) = Float(Float::raw(0x18)).bits;
            Member(IntRect, h, frame + 0x29c) = Float(Float::raw(0x14)).bits;
            Pointer<IntRect>(frame + 0x280)->x = n14 * 18 + 50;
            Member(IntRect, y, frame + 0x284) = n2 + 34;
            Member(IntRect, w, frame + 0x288) = Float(Float::raw(0x12)).bits;
            Member(IntRect, h, frame + 0x28c) = Float(Float::raw(0x14)).bits;
            set2DSprite3(0, texture2, frame + 0x280, frame + 0x290, btAlarmAlpha3 & 255);
        }
        int n15 = fptosi(water) / 10;
        for (int i4 = 0; turn(i4 < n15); i4++)
        {
            Pointer<IntRect>(frame + 0x2b0)->x = 0;
            Member(IntRect, y, frame + 0x2b4) = Float(Float::raw(0x48)).bits;
            Member(IntRect, w, frame + 0x2b8) = Float(Float::raw(0x10)).bits;
            Member(IntRect, h, frame + 0x2bc) = Float(Float::raw(0x14)).bits;
            Pointer<IntRect>(frame + 0x2a0)->x = i4 * 18 + 51;
            Member(IntRect, y, frame + 0x2a4) = n2 + 34;
            Member(IntRect, w, frame + 0x2a8) = Float(Float::raw(0x10)).bits;
            Member(IntRect, h, frame + 0x2ac) = Float(Float::raw(0x14)).bits;
            set2DSprite3(0, texture2, frame + 0x2a0, frame + 0x2b0, 80);
        }
        int n16 = fptosi(water) % 10;
        if (n16)
        {
            Pointer<IntRect>(frame + 0x2d0)->x = (3 - fptosi(Float(n16) / 2.5f)) << 4;
            Member(IntRect, y, frame + 0x2d4) = Float(Float::raw(0x48)).bits;
            Member(IntRect, w, frame + 0x2d8) = Float(Float::raw(0x10)).bits;
            Member(IntRect, h, frame + 0x2dc) = Float(Float::raw(0x14)).bits;
            Pointer<IntRect>(frame + 0x2c0)->x = n15 * 18 + 51;
            Member(IntRect, y, frame + 0x2c4) = n2 + 34;
            Member(IntRect, w, frame + 0x2c8) = Float(Float::raw(0x10)).bits;
            Member(IntRect, h, frame + 0x2cc) = Float(Float::raw(0x14)).bits;
            set2DSprite3(0, texture2, frame + 0x2c0, frame + 0x2d0, 80);
        }
        if (!w.statusPulseASet)
        {
            w.statusPulseA = *Pointer<uint32_t>(0x2a1e08);
            w.statusPulseASet = 1;
        }
        Float f5 = asFloat(w.statusPulseA) + asFloat(*Pointer<uint32_t>(0x2a19b0));
        w.statusPulseA = f5.bits;
        if (f5 >= asFloat(*Pointer<uint32_t>(0x2a18a0)))
            w.statusPulseA = (asFloat(w.statusPulseA) - asFloat(*Pointer<uint32_t>(0x2a1e0c))).bits;
        if (!w.statusPulseBSet)
        {
            w.statusPulseB = *Pointer<uint32_t>(0x2a1e10);
            w.statusPulseBSet = 1;
        }
        Float f6 = asFloat(w.statusPulseB) + asFloat(*Pointer<uint32_t>(0x2a1e14));
        w.statusPulseB = f6.bits;
        if (f6 >= 0.0f)
            w.statusPulseB = (asFloat(w.statusPulseB) - asFloat(*Pointer<uint32_t>(0x2a18a0))).bits;
        int n17 = w.dunStatus + 17248;
        for (int i5 = 0; turn(i5 < 3); i5++)
        {
            int n18 = 0;
            if (w.dunPulseOn && int16_t(Element(CDngStatusData, slotItems, uint32_t((i5 << 1) + n17 + 2))) == 156)
                n18 = fptosi(64.0f * sinf(asFloat(w.statusPulseB))) + 63;
            Pointer<IntRect>(frame + 0x2f0)->x = Float(Float::raw(0x24)).bits;
            Member(IntRect, y, frame + 0x2f4) = Float(Float::raw(0x5c)).bits;
            Member(IntRect, w, frame + 0x2f8) = Float(Float::raw(0x24)).bits;
            Member(IntRect, h, frame + 0x2fc) = Float(Float::raw(0x24)).bits;
            int n19 = i5 * 40;
            Pointer<IntRect>(frame + 0x2e0)->x = n19 + 294;
            Member(IntRect, y, frame + 0x2e4) = n2 + 2;
            Member(IntRect, w, frame + 0x2e8) = Float(Float::raw(0x24)).bits;
            Member(IntRect, h, frame + 0x2ec) = Float(Float::raw(0x24)).bits;
            set2DSprite3.from(0x1b11e0)(0, texture2, frame + 0x2e0, frame + 0x2f0, (n18 + 128) & 255);
            int n20 = i5 << 1;
            if (int16_t(Element(CDngStatusData, slotItems, uint32_t(n20 + n17 + 2))) != -1)
            {
                Pointer<IntRect>(frame + 0x310)->x = (i5 << 5) + 32;
                Member(IntRect, y, frame + 0x314) = 0;
                Member(IntRect, w, frame + 0x318) = Float(Float::raw(0x1f)).bits;
                Member(IntRect, h, frame + 0x31c) = Float(Float::raw(0x1f)).bits;
                Pointer<IntRect>(frame + 0x300)->x = n19 + 296;
                Member(IntRect, y, frame + 0x304) = n2 + 4;
                Member(IntRect, w, frame + 0x308) = Float(Float::raw(0x1f)).bits;
                Member(IntRect, h, frame + 0x30c) = Float(Float::raw(0x1f)).bits;
                set2DSprite.from(0x1b1248)(0, texture2, frame + 0x300, frame + 0x310);
                int n21 = n20 + n17;
                int n22 = n21 + 8;
                int slotCounts = int16_t(Element(CDngStatusData, slotCounts, uint32_t(n21 + 8)));
                if (slotCounts >= 2)
                {
                    int n23 = slotCounts / 10;
                    if (n23 > 0)
                    {
                        Pointer<IntRect>(frame + 0x330)->x = n23 * 12;
                        Member(IntRect, y, frame + 0x334) = Float(Float::raw(0xd4)).bits;
                        Member(IntRect, w, frame + 0x338) = Float(Float::raw(0xc)).bits;
                        Member(IntRect, h, frame + 0x33c) = Float(Float::raw(0xc)).bits;
                        Pointer<IntRect>(frame + 0x320)->x = n19 + 303;
                        Member(IntRect, y, frame + 0x324) = n2 + 23;
                        Member(IntRect, w, frame + 0x328) = Float(Float::raw(0xc)).bits;
                        Member(IntRect, h, frame + 0x32c) = Float(Float::raw(0xc)).bits;
                        set2DSprite.from(0x1b12d4)(0, texture22, frame + 0x320, frame + 0x330);
                    }
                    int n24 = int16_t(Element(CDngStatusData, slotCounts, uint32_t(n22))) % 10;
                    Pointer<IntRect>(frame + 0x350)->x = n24 * 12;
                    Member(IntRect, y, frame + 0x354) = Float(Float::raw(0xd4)).bits;
                    Member(IntRect, w, frame + 0x358) = Float(Float::raw(0xc)).bits;
                    Member(IntRect, h, frame + 0x35c) = Float(Float::raw(0xc)).bits;
                    Pointer<IntRect>(frame + 0x340)->x = n19 + 315;
                    Member(IntRect, y, frame + 0x344) = n2 + 23;
                    Member(IntRect, w, frame + 0x348) = Float(Float::raw(0xc)).bits;
                    Member(IntRect, h, frame + 0x34c) = Float(Float::raw(0xc)).bits;
                    set2DSprite.from(0x1b1340)(0, texture22, frame + 0x340, frame + 0x350);
                }
            }
        }
        Pointer<IntRect>(frame + 0x370)->x = Float(Float::raw(0x9a)).bits;
        Member(IntRect, y, frame + 0x374) = Float(Float::raw(0x1)).bits;
        Member(IntRect, w, frame + 0x378) = Float(Float::raw(0x66)).bits;
        Member(IntRect, h, frame + 0x37c) = Float(Float::raw(0x29)).bits;
        Pointer<IntRect>(frame + 0x360)->x = Float(Float::raw(0x1fc)).bits;
        Member(IntRect, y, frame + 0x364) = n2;
        Member(IntRect, w, frame + 0x368) = Float(Float::raw(0x66)).bits;
        Member(IntRect, h, frame + 0x36c) = Float(Float::raw(0x29)).bits;
        set2DSprite.from(0x1b139c)(0, texture2, frame + 0x360, frame + 0x370);
        if (w.btUraDungeon)
        {
            Pointer<IntRect>(frame + 0x390)->x = Float(Float::raw(0xda)).bits;
            Member(IntRect, y, frame + 0x394) = Float(Float::raw(0x2b)).bits;
            Member(IntRect, w, frame + 0x398) = Float(Float::raw(0x26)).bits;
            Member(IntRect, h, frame + 0x39c) = Float(Float::raw(0x29)).bits;
            Pointer<IntRect>(frame + 0x380)->x = Float(Float::raw(0x23c)).bits;
            Member(IntRect, y, frame + 0x384) = n2;
            Member(IntRect, w, frame + 0x388) = Float(Float::raw(0x26)).bits;
            Member(IntRect, h, frame + 0x38c) = Float(Float::raw(0x29)).bits;
            set2DSprite.from(0x1b13f4)(0, texture2, frame + 0x380, frame + 0x390);
        }
        if (w.equipMasuisyou)
        {
            Pointer<IntRect>(frame + 0x3b0)->x = 0;
            Member(IntRect, y, frame + 0x3b4) = Float(Float::raw(0xa0)).bits;
            Member(IntRect, w, frame + 0x3b8) = Float(Float::raw(0x20)).bits;
            Member(IntRect, h, frame + 0x3bc) = Float(Float::raw(0x20)).bits;
            Pointer<IntRect>(frame + 0x3a0)->x = Float(Float::raw(0x1fe)).bits;
            Member(IntRect, y, frame + 0x3a4) = n2 + 5;
            Member(IntRect, w, frame + 0x3a8) = Float(Float::raw(0x20)).bits;
            Member(IntRect, h, frame + 0x3ac) = Float(Float::raw(0x20)).bits;
            set2DSprite.from(0x1b1448)(0, texture2, frame + 0x3a0, frame + 0x3b0);
        }
        if (w.dunMapReady)
        {
            Pointer<IntRect>(frame + 0x3d0)->x = Float(Float::raw(0x20)).bits;
            Member(IntRect, y, frame + 0x3d4) = Float(Float::raw(0xa0)).bits;
            Member(IntRect, w, frame + 0x3d8) = Float(Float::raw(0x20)).bits;
            Member(IntRect, h, frame + 0x3dc) = Float(Float::raw(0x20)).bits;
            Pointer<IntRect>(frame + 0x3c0)->x = Float(Float::raw(0x21e)).bits;
            Member(IntRect, y, frame + 0x3c4) = n2 + 5;
            Member(IntRect, w, frame + 0x3c8) = Float(Float::raw(0x20)).bits;
            Member(IntRect, h, frame + 0x3cc) = Float(Float::raw(0x20)).bits;
            set2DSprite.from(0x1b149c)(0, texture2, frame + 0x3c0, frame + 0x3d0);
        }
        int n25 = n + 1;
        if (n25 == Element(DunStatusTables, floorCounts, uint32_t((int8_t(Pointer<CDngStatusData>(w.dunStatus)->dungeon) << 2) + 0x26b000)))
        {
            Pointer<IntRect>(frame + 0x3f0)->x = Float(Float::raw(0x78)).bits;
            Member(IntRect, y, frame + 0x3f4) = Float(Float::raw(0x9e)).bits;
            Member(IntRect, w, frame + 0x3f8) = Float(Float::raw(0x26)).bits;
            Member(IntRect, h, frame + 0x3fc) = Float(Float::raw(0x12)).bits;
            Pointer<IntRect>(frame + 0x3e0)->x = Float(Float::raw(0x23c)).bits;
            Member(IntRect, y, frame + 0x3e4) = n2 + 18;
            Member(IntRect, w, frame + 0x3e8) = Float(Float::raw(0x26)).bits;
            Member(IntRect, h, frame + 0x3ec) = Float(Float::raw(0x11)).bits;
            set2DSprite.from(0x1b151c)(0, texture22, frame + 0x3e0, frame + 0x3f0);
        }
        else
        {
            int n26;
            if (n25 >= 10)
                n26 = 581;
            else
                n26 = 575;
            int n27 = n + 1;
            if (n27 >= 10)
            {
                int n28 = n27 / 10;
                Pointer<IntRect>(frame + 0x410)->x = n28 * 12;
                Member(IntRect, y, frame + 0x414) = Float(Float::raw(0x9e)).bits;
                Member(IntRect, w, frame + 0x418) = Float(Float::raw(0xc)).bits;
                Member(IntRect, h, frame + 0x41c) = Float(Float::raw(0x12)).bits;
                Pointer<IntRect>(frame + 0x400)->x = n26 - 4;
                Member(IntRect, y, frame + 0x404) = n2 + 18;
                Member(IntRect, w, frame + 0x408) = Float(Float::raw(0xe)).bits;
                Member(IntRect, h, frame + 0x40c) = Float(Float::raw(0x11)).bits;
                set2DSprite.from(0x1b15cc)(0, texture22, frame + 0x400, frame + 0x410);
            }
            int n29 = int(n + 1) % 10;
            Pointer<IntRect>(frame + 0x430)->x = n29 * 12;
            Member(IntRect, y, frame + 0x434) = Float(Float::raw(0x9e)).bits;
            Member(IntRect, w, frame + 0x438) = Float(Float::raw(0xc)).bits;
            Member(IntRect, h, frame + 0x43c) = Float(Float::raw(0x12)).bits;
            Pointer<IntRect>(frame + 0x420)->x = n26 + 9;
            Member(IntRect, y, frame + 0x424) = n2 + 18;
            Member(IntRect, w, frame + 0x428) = Float(Float::raw(0xe)).bits;
            Member(IntRect, h, frame + 0x42c) = Float(Float::raw(0x11)).bits;
            set2DSprite.from(0x1b1648)(0, texture22, frame + 0x420, frame + 0x430);
        }
        int n30 = a1 * 40;
        Pointer<IntRect>(frame + 0x450)->x = Float(Float::raw(0x4a)).bits;
        Member(IntRect, y, frame + 0x454) = Float(Float::raw(0x48)).bits;
        Member(IntRect, w, frame + 0x458) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x45c) = Float(Float::raw(0x10)).bits;
        Pointer<IntRect>(frame + 0x440)->x = n30 + 252;
        Member(IntRect, y, frame + 0x444) = n2;
        Member(IntRect, w, frame + 0x448) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x44c) = Float(Float::raw(0x10)).bits;
        set2DSprite.from(0x1b169c)(0, texture22, frame + 0x440, frame + 0x450);
        Pointer<IntRect>(frame + 0x470)->x = Float(Float::raw(0x5a)).bits;
        Member(IntRect, y, frame + 0x474) = Float(Float::raw(0x48)).bits;
        Member(IntRect, w, frame + 0x478) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x47c) = Float(Float::raw(0x10)).bits;
        Pointer<IntRect>(frame + 0x460)->x = n30 + 275;
        Member(IntRect, y, frame + 0x464) = n2;
        Member(IntRect, w, frame + 0x468) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x46c) = Float(Float::raw(0x10)).bits;
        set2DSprite.from(0x1b16e4)(0, texture22, frame + 0x460, frame + 0x470);
        Pointer<IntRect>(frame + 0x490)->x = Float(Float::raw(0x4a)).bits;
        Member(IntRect, y, frame + 0x494) = Float(Float::raw(0x58)).bits;
        Member(IntRect, w, frame + 0x498) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x49c) = Float(Float::raw(0x10)).bits;
        Pointer<IntRect>(frame + 0x480)->x = n30 + 252;
        Member(IntRect, y, frame + 0x484) = n2 + 22;
        Member(IntRect, w, frame + 0x488) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x48c) = Float(Float::raw(0x10)).bits;
        set2DSprite.from(0x1b1730)(0, texture22, frame + 0x480, frame + 0x490);
        Pointer<IntRect>(frame + 0x4b0)->x = Float(Float::raw(0x5a)).bits;
        Member(IntRect, y, frame + 0x4b4) = Float(Float::raw(0x58)).bits;
        Member(IntRect, w, frame + 0x4b8) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x4bc) = Float(Float::raw(0x10)).bits;
        Pointer<IntRect>(frame + 0x4a0)->x = n30 + 275;
        Member(IntRect, y, frame + 0x4a4) = n2 + 22;
        Member(IntRect, w, frame + 0x4a8) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x4ac) = Float(Float::raw(0x10)).bits;
        set2DSprite.from(0x1b177c)(0, texture22, frame + 0x4a0, frame + 0x4b0);
        int n31 = n2 - int16_t(btActStatus().hurtShake) + 106;
        Pointer<IntRect>(frame + 0x4d0)->x = Float(Float::raw(0x78)).bits;
        Member(IntRect, y, frame + 0x4d4) = Float(Float::raw(0x37)).bits;
        Member(IntRect, w, frame + 0x4d8) = Float(Float::raw(0x2a)).bits;
        Member(IntRect, h, frame + 0x4dc) = Float(Float::raw(0x1d)).bits;
        Pointer<IntRect>(frame + 0x4c0)->x = Float(Float::raw(0x18)).bits;
        Member(IntRect, y, frame + 0x4c4) = Float(Float::raw(0x18c)).bits;
        Member(IntRect, w, frame + 0x4c8) = Float(Float::raw(0x2a)).bits;
        Member(IntRect, h, frame + 0x4cc) = Float(Float::raw(0x1d)).bits;
        set2DSprite3.from(0x1b17e0)(0, texture2, frame + 0x4c0, frame + 0x4d0, n31 & 255);
        Pointer<IntRect>(frame + 0x4f0)->x = Float(Float::raw(0xa2)).bits;
        Member(IntRect, y, frame + 0x4f4) = Float(Float::raw(0x37)).bits;
        Member(IntRect, w, frame + 0x4f8) = Float(Float::raw(0x2b)).bits;
        Member(IntRect, h, frame + 0x4fc) = Float(Float::raw(0x10)).bits;
        Pointer<IntRect>(frame + 0x4e0)->x = Float(Float::raw(0x45)).bits;
        Member(IntRect, y, frame + 0x4e4) = Float(Float::raw(0x188)).bits;
        Member(IntRect, w, frame + 0x4e8) = Float(Float::raw(0x2b)).bits;
        Member(IntRect, h, frame + 0x4ec) = Float(Float::raw(0x10)).bits;
        set2DSprite3.from(0x1b1834)(0, texture2, frame + 0x4e0, frame + 0x4f0, n31 & 255);
        Pointer<CDngStatusData> dunStatus5(w.dunStatus);
        int chara3 = int8_t(dunStatus5->chara);
        int n32 = 0;
        int n33 = 0;
        int weaponSlots2 = int8_t(Pointer<CDngStatusData>(chara3 + dunStatus5.address)->weaponSlots[0]);
        int weaponId = int16_t(Pointer<WeaponHave>(weaponSlots2 * 248 + (chara3 * 2728 + dunStatus5.address) + 17676)->weaponId);
        int charaWeapons = Element(DunStatusTables, charaWeapons, uint32_t((chara3 << 2) + 0x26b020));
        if (weaponId == charaWeapons + 1)
            n33 = 32;
        if (weaponId == charaWeapons)
        {
            n32 = 32;
            n33 = 32;
        }
        Pointer<IntRect>(frame + 0x510)->x = n32;
        Member(IntRect, y, frame + 0x514) = n33;
        Member(IntRect, w, frame + 0x518) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x51c) = Float(Float::raw(0x20)).bits;
        Pointer<IntRect>(frame + 0x500)->x = Float(Float::raw(0x1d)).bits;
        Member(IntRect, y, frame + 0x504) = Float(Float::raw(0x184)).bits;
        Member(IntRect, w, frame + 0x508) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x50c) = Float(Float::raw(0x20)).bits;
        set2DSprite3.from(0x1b18e8)(0, texture2, frame + 0x500, frame + 0x510, n31 & 255);
    }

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
        int part = Pointer<DngCell>(((fptosi2 + fptosi3 * 20) << 4) + nowDngMap + 40016)->part;
        if (part == -1)
            return 0;
        int n2 = nowDngMap + part * 464;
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
    DC_FUNCTION(0x1b0060, "ValuePrint__FiiiiUc", int, ValuePrint, (int a0, int a1, int a2, int a3, int a4))
    {
        Frame<0xf0> frame;
        int i = a0;
        int i2 = a2;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29b540, -1);
        int n = a3 * 12 + 176;
        int n2 = 0;
        int n3 = i2 / 100;
        if (n3 > 0)
        {
            Pointer<IntRect>(frame + 0xa0)->x = n3 * 12;
            Member(IntRect, y, frame + 0xa4) = n;
            Member(IntRect, w, frame + 0xa8) = Float(Float::raw(0xc)).bits;
            Member(IntRect, h, frame + 0xac) = Float(Float::raw(0xc)).bits;
            Pointer<IntRect>(frame + 0x90)->x = i;
            Member(IntRect, y, frame + 0x94) = a1;
            Member(IntRect, w, frame + 0x98) = Float(Float::raw(0xc)).bits;
            Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0xc)).bits;
            set2DSprite3(0, texture2, frame + 0x90, frame + 0xa0, a4);
            int n4 = n3 * 5;
            i2 -= n4 * 20;
            i += 12;
            n2 = 1;
        }
        int n5 = i2 / 10;
        Pointer<IntRect>(frame + 0xc0)->x = n5 * 12;
        Member(IntRect, y, frame + 0xc4) = n;
        Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0xc)).bits;
        Pointer<IntRect>(frame + 0xb0)->x = i;
        Member(IntRect, y, frame + 0xb4) = a1;
        Member(IntRect, w, frame + 0xb8) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0xbc) = Float(Float::raw(0xc)).bits;
        set2DSprite3(0, texture2, frame + 0xb0, frame + 0xc0, a4);
        int n6 = i2 % 10;
        Pointer<IntRect>(frame + 0xe0)->x = n6 * 12;
        Member(IntRect, y, frame + 0xe4) = n;
        Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0xec) = Float(Float::raw(0xc)).bits;
        Pointer<IntRect>(frame + 0xd0)->x = i + 12;
        Member(IntRect, y, frame + 0xd4) = a1;
        Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0xc)).bits;
        Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0xc)).bits;
        set2DSprite3(0, texture2, frame + 0xd0, frame + 0xe0, a4);
        return n2 + 2;
    }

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
    DC_FUNCTION(0x1afae0, "DrawWaterLing__Fv", void, DrawWaterLing, ())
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
                MGSetGsZBUF(0);
                return;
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
                    Member(IntRect, y, frame + 0xe4) = Float(Float::raw(0x40)).bits;
                    Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x40)).bits;
                    Member(IntRect, h, frame + 0xec) = Float(Float::raw(0x40)).bits;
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
    DC_FUNCTION(0x1b1ef0, "setItemToReserved__FPciiPcii", void, setItemToReserved, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xa0> frame;
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, a0, -1));
        Pointer<CTexture> texture22(CTextureManager_GetTexture2(0x1c75870, a3, -1));
        int n = uint32_t(texture2->tex0) & 16383;
        int n2 = uint32_t(texture22->tex0) & 16383;
        int n3 = int(texture2->tex0 >> 14) & 63;
        int n4 = int(texture22->tex0 >> 14) & 63;
        Pointer<IntRect>(frame + 0x90)->x = a1;
        Member(IntRect, y, frame + 0x94) = a2;
        Member(IntRect, w, frame + 0x98) = Float(Float::raw(0x20)).bits;
        Member(IntRect, h, frame + 0x9c) = Float(Float::raw(0x20)).bits;
        MoveImageTest(0, n, n3, 19, frame + 0x90, n2, n4, 19, a4, a5, 0);
    }
}
