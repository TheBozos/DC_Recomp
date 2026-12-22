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
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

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
            Pointer<CDngStatusData> dunStatus = w.dunStatus;
            int chara2 = dunStatus->chara;
            CUserStatus_AddDrink(dunStatus, chara2, 255, 255.0f);
            CUserStatus_AddNowLife(w.dunStatus, chara2, 255, 255.0f);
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
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        Pointer<CDngStatusData> dngStatusData((dunStatus->chara << 1) + dunStatus.address);
        if (dngStatusData->hp[0] == dngStatusData->hpMax[0])
            return;
        sceVu0CopyVector(frame + 0x20, 0x1ea1d30);
        CHealEffect_Set(g_HealEffect, frame + 0x20);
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
        w.btAlarmPhase = 0.0f;
        uint32_t n = 0;
        for (;;)
        {
            if (n >= 32)
                return;
            statusRGBColor_life[int(n)] = kColours[int(n)];
            n++;
        }
    }

    // void BtStatusAlarmAnime(): the phase on by gp - 0x7A58's (wrapped at gp - 0x7F50's, 2 pi); the alpha and the
    // table's byte 0x0F (gp - 0x6C49) 0xC0 - (int)(2 * 64 * sin(phase)).
    DC_FUNCTION(0x1b0320, "BtStatusAlarmAnime__Fv", void, BtStatusAlarmAnime, ())
    {
        World &w = world();
        Float f2 = w.btAlarmPhase + 0.10471976f;
        w.btAlarmPhase = f2;
        if (f2 >= 3.1415927f)
            w.btAlarmPhase -= 3.1415927f;
        w.btAlarmAlpha = 192 - fptosi(2.0f * (64.0f * sinf(w.btAlarmPhase)));
        *Pointer<uint8_t>(0x2a2ba7) = 192 - fptosi(2.0f * (64.0f * sinf(w.btAlarmPhase)));
    }

    // void BtStatusErrStep(): with the active character's status 0x10 (its word at battle + 0x42C8 + 4 * chara), every
    // 180 frames its life down by its max life (the half at + 6 + 2 * chara) times gp - 0x7F90's double 0.04 (litodp,
    // dpmul, dptoli; CUserStatus::AddNowLife with 10.0f), the damage shown (HitValueEntry over dunHitValues's with the
    // colours at 0x26B060 and the character's place among the five at 0x26B040, 0x1EA1DDC's frame). Then
    // BtStatusErrColorSet.
    DC_FUNCTION(0x1b1a50, "BtStatusErrStep__Fv", void, BtStatusErrStep, ())
    {
        Frame<0x70> frame;
        Pointer<BtStatusErrStepFrame> btStatusErrStepFrame(frame + 0x0);
        World &w = world();
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        w.btErrFrames++;
        if (dunStatus->statusErrors[dunStatus->chara] & 16 && w.btErrFrames >= 180)
        {
            int chara2 = dunStatus->chara;
            int dptoli2 = dptoli(dpmul(0x3fa47ae147ae147b, litodp(dunStatus->hpMax[chara2])));
            CUserStatus_AddNowLife(dunStatus, int8_t(chara2), int16_t(0 - dptoli2), 10.0f);
            *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x26b060);
            uint64_t n = *Pointer<uint64_t>(0x26b050);
            *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x26b040);
            *Pointer<uint64_t>(frame + 0x50 + 16) = n;
            *Pointer<uint32_t>(frame + 0x44) = btStatusErrStepFrame->hitHeights[w.dunStatus->chara].bits;
            HitValueEntry(w.dunHitValues, frame + 0x40, dptoli2, 2, charaMain().rootFrame);
        }
        if (w.btErrFrames >= 180)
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
            WaterWaveLing[i].life = 0;
            i++;
        }
    }

    // void StepWaterLing(): while the splashes are on, every 20 frames the first free one (life 0) starts at the
    // character (0x121830 from 0x1D564E0 into its place), its size 2, life 45; each live one grows by gp - 0x7AE4's
    // and ages.
    DC_FUNCTION(0x1afd60, "StepWaterLing__Fv", void, StepWaterLing, ())
    {
        World &w = world();
        if (checkWaterInfo().inWater)
        {
            w.waterSplashTimer++;
            if (w.waterSplashTimer >= 20)
            {
                w.waterSplashTimer = 0;
                for (int i = 0; turn(i < 6); i++)
                {
                    if (!WaterWaveLing[i].life)
                    {
                        sceVu0CopyVector((WaterWaveLing + i).address, 0x1d564e0);
                        WaterWaveLing[i].size = 2.0f;
                        WaterWaveLing[i].life = 45;
                        break;
                    }
                }
            }
        }
        for (int i = 0; turn(i < 6); i++)
        {
            if (WaterWaveLing[i].life > 0)
            {
                WaterWaveLing[i].size += 0.2f;
                WaterWaveLing[i].life--;
            }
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
        Pointer<FVector> vector(frame + 0x80);
        Pointer<FVector> vector2(frame + 0x90);
        World &w = world();
        Float f2 = 160.0f;
        sceVu0CopyVector(vector.address, 0x1ea1d30);
        int n = 0;
        Float x4 = 0;
        Float y4 = 0;
        Float z = 0;
        for (int i = 0; turn(i < 16); i++)
        {
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                Pointer<CDungeonParts> nowDngMap = w.nowDngMap.as<CDungeonParts>();
                int part = Pointer<DngCell>(((i2 + i * 20) << 4) + nowDngMap.address + 40016)->part;
                if (part != -1 && Member(CDungeonParts, waterSet, nowDngMap.address + part * 464 + 1312))
                {
                    vector2->x = 160.0f * Float(i2);
                    vector2->y = nowDngMap->waterCorners[part * 29 + 73].y;
                    vector2->z = 160.0f * Float(i);
                    Float distVector2 = DistVector2(vector, vector2);
                    if (distVector2 < f2)
                    {
                        n = nowDngMap.address + part * 464 + 1312;
                        f2 = distVector2;
                        x4 = vector2->x;
                        y4 = vector2->y;
                        z = vector2->z;
                    }
                }
            }
        }
        if (f2 < 160.0f)
        {
            Float x5 = vector->x;
            if (x5 >= x4 + Member(CDungeonParts, waterCorners[0].x, uint32_t(n + 16)) && x5 < x4 + Member(CDungeonParts, waterCorners[3].x, uint32_t(n + 64)))
            {
                Float z2 = vector->z;
                if (z2 >= z + Member(CDungeonParts, waterCorners[0].z, uint32_t(n + 24)) && z2 < z + Member(CDungeonParts, waterCorners[3].z, uint32_t(n + 72)) && vector->y < y4)
                {
                    vector->y = y4;
                    sceVu0CopyVector(0x1d564e0, vector.address);
                    btActStatus().inHealZone = 1;
                    if (!w.btWaterSplashed && !checkWaterInfo().inWater && checkWaterInfo().dryY - checkWaterInfo().waterY > 0.5f)
                    {
                        CCharacter_SetPosition(Water_Splash, AddressOf(g_CheckWaterInfo, gap008[8]));
                        waterSplash().motionNo = 0;
                        waterSplash().motionFlags = 6;
                        waterSplash().motionOverride = -1.0f;
                        SndSePlay(547, -1, 0);
                        w.btWaterSplashed = 1;
                    }
                    int n2 = 1;
                    checkWaterInfo().inWater = 1;
                    return n2;
                }
            }
        }
        sceVu0CopyVector(g_CheckWaterInfo.address, vector.address);
        checkWaterInfo().inWater = 0;
        return 0;
    }

    // float SetBattleStyle(int, int): the battle's music and ambience by the nearest monster's distance.
    DC_FUNCTION(0x1afe90, "SetBattleStyle__Fii", Float, SetBattleStyle, (int a0, int a1))
    {
        Frame<0x90> frame;
        Pointer<SetBattleStyleFrame> setBattleStyleFrame(frame + 0x0);
        World &w = world();
        Float f2 = Float(10000);
        sceVu0CopyVector(frame + 0x70, 0x1ea1d30);
        int mimicState = 0;
        for (int i = 0; turn(i < 16); i++)
        {
            int nowMonstorUnit = w.nowMonstorUnit.address;
            if (Pointer<MonsterSlot>(i * 400 + nowMonstorUnit + 0x1e3d0)->state != -1)
            {
                if (i >= 0 && i < 17)
                    mimicState = Member(MonsterSlot, mimicState, uint32_t(i * 400 + nowMonstorUnit + 0x1e4a4));
                if (mimicState)
                {
                    callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(nowMonstorUnit + i * 13584 + 0x1fd70))->getPositionPtr, int(nowMonstorUnit + i * 13584 + 0x1fcd0), int(frame + 0x60));
                    Float distVector2 = DistVector2(frame + 0x70, frame + 0x60);
                    if (distVector2 < f2)
                        f2 = distVector2;
                }
            }
        }
        if (a0 == 5)
            return f2;
        if (w.dunStatus->floor >= int(Element(DunStatusTables, floorCounts, (maxFloorTbl + a0 * 4).address) - 1))
            return f2;
        BtBattleMusic_Excg(f2, frame + 0x88, frame + 0x8c);
        if (setBattleStyleFrame->ambience > 0.0f)
            SndAmbientPlay(0);
        if (!a1)
            SndSetBgmVolf(setBattleStyleFrame->music);
        SndAmbientSetVolf(setBattleStyleFrame->ambience);
        return f2;
    }

    // int BtStatusErrColorSet(): the status error's colour by the active character's ailment.
    DC_FUNCTION(0x1b1960, "BtStatusErrColorSet__Fv", int, BtStatusErrColorSet, ())
    {
        World &w = world();
        int n = 0;
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int statusErrors = dunStatus->statusErrors[dunStatus->chara];
        if (statusErrors & 4)
        {
            w.statusColor.r = 127.5f;
            w.statusColor.g = 127.5f;
            w.statusColor.b = 127.5f;
            n = 1;
        }
        if (statusErrors & 64)
        {
            w.statusColor.r = 50.0f;
            w.statusColor.g = 75.0f;
            w.statusColor.b = 127.5f;
            n = 1;
        }
        if (statusErrors & 16)
        {
            w.statusColor.r = 47.0f;
            w.statusColor.g = 0.5f;
            w.statusColor.b = 63.75f;
            n = 1;
        }
        if (!(statusErrors & 8))
            return n;
        w.statusColor.r = 127.5f;
        w.statusColor.g = 80.0f;
        w.statusColor.b = 15.0f;
        return 1;
    }

    // int BtSetStatusErr(int): a status ailment set on the active character, its sound played.
    DC_FUNCTION(0x1b1bb0, "BtSetStatusErr__Fi", void, BtSetStatusErr, (int a0))
    {
        World &w = world();
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int chara2 = dunStatus->chara;
        if (a0 == 64)
        {
            if (dunStatus->statusErrors[chara2] & 28)
                return;
            dunStatus->statusErrors[chara2] |= a0;
            SndSePlay(107, -1, 0);
            return;
        }
        if (a0 == 32)
        {
            dunStatus->statusErrors[chara2] |= a0;
            SndSePlay(107, -1, 0);
            return;
        }
        if (a0 == 16)
        {
            if (dunStatus->statusErrors[chara2] & 12)
                return;
            dunStatus->statusErrors[chara2] |= a0;
            Pointer<CDngStatusData> dngStatusData(chara2 * 4 + w.dunStatus.address);
            dngStatusData->statusErrors[0] &= -65;
            SndSePlay(107, -1, 0);
            return;
        }
        if (a0 == 8)
        {
            if (dunStatus->statusErrors[chara2] & 4)
                return;
            dunStatus->statusErrors[chara2] |= a0;
            w.dunStatus->statusTimers[chara2] = 1800;
            return;
        }
        if (a0 != 4)
            return;
        dunStatus->statusErrors[chara2] |= a0;
        Pointer<CDngStatusData> dngStatusData(chara2 * 4 + w.dunStatus.address);
        dngStatusData->statusErrors[0] &= -89;
        w.dunStatus->statusTimers[chara2] = 300;
        SndSePlay(107, -1, 0);
    }

    // void BtStatusErrDraw(int): the status ailment's icon drawn.
    DC_FUNCTION(0x1b1d80, "BtStatusErrDraw__Fi", void, BtStatusErrDraw, (int a0))
    {
        Frame<0xc0> frame;
        Pointer<BtStatusErrDrawFrame> btStatusErrDrawFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xa0);
        Pointer<IntRect> intRect2(frame + 0xb0);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b550 /* "itempack" */, -1);
        Float bit4 = asFloat(statusErrBits().bit4);
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x26b070);
        btStatusErrDrawFrame->errBits[4] = bit4.bits;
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
        Pointer<CDngStatusData> dunStatus = world().dunStatus;
        int statusErrors = dunStatus->statusErrors[dunStatus->chara];
        for (int i4 = 4; turn(i4 >= 0); i4--)
        {
            if (statusErrors & btStatusErrDrawFrame->errBits[i4])
            {
                int y4 = btStatusErrDrawFrame->cells[i4].y;
                int x4 = btStatusErrDrawFrame->cells[i4].x;
                intRect2->x = x4 * 62 + 132;
                intRect2->y = y4 * 36 + 84;
                intRect2->w = 62;
                intRect2->h = 36;
                intRect->x = 430;
                intRect->y = a0 - 10;
                intRect->w = 62;
                intRect->h = 35;
                set2DSprite(0, texture2, intRect, intRect2);
            }
        }
    }

    // void topStatusInfo(int, int, int): the dungeon's status display: the characters' life and water bars, the
    // ailments, the alarm, the weapon, the map's marks (the status at dunStatus).
    DC_FUNCTION(0x1b04f0, "topStatusInfo__Fiii", void, topStatusInfo, (int a0, int a1, int a2))
    {
        Frame<0x520> frame;
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        Pointer<IntRect> intRect3(frame + 0xe0);
        Pointer<IntRect> intRect4(frame + 0xf0);
        Pointer<IntRect> intRect5(frame + 0x100);
        Pointer<IntRect> intRect6(frame + 0x110);
        Pointer<IntRect> intRect7(frame + 0x120);
        Pointer<IntRect> intRect8(frame + 0x130);
        Pointer<IntRect> intRect9(frame + 0x140);
        Pointer<IntRect> intRect10(frame + 0x150);
        Pointer<IntRect> intRect11(frame + 0x160);
        Pointer<IntRect> intRect12(frame + 0x170);
        Pointer<IntRect> intRect13(frame + 0x180);
        Pointer<IntRect> intRect14(frame + 0x190);
        Pointer<IntRect> intRect15(frame + 0x1a0);
        Pointer<IntRect> intRect16(frame + 0x1b0);
        Pointer<IntRect> intRect17(frame + 0x1c0);
        Pointer<IntRect> intRect18(frame + 0x1d0);
        Pointer<IntRect> intRect19(frame + 0x1e0);
        Pointer<IntRect> intRect20(frame + 0x1f0);
        Pointer<IntRect> intRect21(frame + 0x200);
        Pointer<IntRect> intRect22(frame + 0x210);
        Pointer<IntRect> intRect23(frame + 0x220);
        Pointer<IntRect> intRect24(frame + 0x230);
        Pointer<IntRect> intRect25(frame + 0x240);
        Pointer<IntRect> intRect26(frame + 0x250);
        Pointer<IntRect> intRect27(frame + 0x260);
        Pointer<IntRect> intRect28(frame + 0x270);
        Pointer<IntRect> intRect29(frame + 0x280);
        Pointer<IntRect> intRect30(frame + 0x290);
        Pointer<IntRect> intRect31(frame + 0x2a0);
        Pointer<IntRect> intRect32(frame + 0x2b0);
        Pointer<IntRect> intRect33(frame + 0x2c0);
        Pointer<IntRect> intRect34(frame + 0x2d0);
        Pointer<IntRect> intRect35(frame + 0x2e0);
        Pointer<IntRect> intRect36(frame + 0x2f0);
        Pointer<IntRect> intRect37(frame + 0x300);
        Pointer<IntRect> intRect38(frame + 0x310);
        Pointer<IntRect> intRect39(frame + 0x320);
        Pointer<IntRect> intRect40(frame + 0x330);
        Pointer<IntRect> intRect41(frame + 0x340);
        Pointer<IntRect> intRect42(frame + 0x350);
        Pointer<IntRect> intRect43(frame + 0x360);
        Pointer<IntRect> intRect44(frame + 0x370);
        Pointer<IntRect> intRect45(frame + 0x380);
        Pointer<IntRect> intRect46(frame + 0x390);
        Pointer<IntRect> intRect47(frame + 0x3a0);
        Pointer<IntRect> intRect48(frame + 0x3b0);
        Pointer<IntRect> intRect49(frame + 0x3c0);
        Pointer<IntRect> intRect50(frame + 0x3d0);
        Pointer<IntRect> intRect51(frame + 0x3e0);
        Pointer<IntRect> intRect52(frame + 0x3f0);
        Pointer<IntRect> intRect53(frame + 0x400);
        Pointer<IntRect> intRect54(frame + 0x410);
        Pointer<IntRect> intRect55(frame + 0x420);
        Pointer<IntRect> intRect56(frame + 0x430);
        Pointer<IntRect> intRect57(frame + 0x440);
        Pointer<IntRect> intRect58(frame + 0x450);
        Pointer<IntRect> intRect59(frame + 0x460);
        Pointer<IntRect> intRect60(frame + 0x470);
        Pointer<IntRect> intRect61(frame + 0x480);
        Pointer<IntRect> intRect62(frame + 0x490);
        Pointer<IntRect> intRect63(frame + 0x4a0);
        Pointer<IntRect> intRect64(frame + 0x4b0);
        Pointer<IntRect> intRect65(frame + 0x4c0);
        Pointer<IntRect> intRect66(frame + 0x4d0);
        Pointer<IntRect> intRect67(frame + 0x4e0);
        Pointer<IntRect> intRect68(frame + 0x4f0);
        Pointer<IntRect> intRect69(frame + 0x500);
        Pointer<IntRect> intRect70(frame + 0x510);
        World &w = world();
        uint32_t n = a2;
        int n2 = a0 - 10 + btActStatus().hurtShake;
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b550 /* "itempack" */, -1);
        int texture22 = CTextureManager_GetTexture2(TexManager, 0x29b540 /* "stayframe" */, -1);
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        Pointer<CDngStatusData> dngStatusData((dunStatus->chara << 1) + dunStatus.address);
        Float f2 = Float(dngStatusData->hp[0]);
        Float f3 = Float(dngStatusData->hpMax[0]);
        int fptosi2 = fptosi(0.74f * f3);
        if (fptosi2 < 2)
            fptosi2 = 2;
        int n3 = (fptosi2 >> 2) + 1;
        if (n3 < 2)
            n3 = 2;
        int btAlarmAlpha = 128;
        if (f2 <= 0.2f * f3)
            btAlarmAlpha = w.btAlarmAlpha;
        int btGetStatusPal = BtGetStatusPal(0, f3, f2);
        int btGetStatusPal2 = BtGetStatusPal2(0, f3, f2);
        intRect2->x = 104;
        intRect2->y = 112;
        intRect2->w = 4;
        intRect2->h = 16;
        intRect->x = 48;
        intRect->y = n2;
        intRect->w = 4;
        intRect->h = 16;
        set2DSprite3(0, texture2, intRect, intRect2, btAlarmAlpha & 255);
        for (int i = 0; turn(i < n3 - 2); i++)
        {
            intRect4->x = 108;
            intRect4->y = 112;
            intRect4->w = 4;
            intRect4->h = 16;
            intRect3->x = (i << 2) + 52;
            intRect3->y = n2;
            intRect3->w = 4;
            intRect3->h = 16;
            set2DSprite3(0, texture2, intRect3, intRect4, btAlarmAlpha & 255);
        }
        intRect6->x = 112;
        intRect6->y = 112;
        intRect6->w = 4;
        intRect6->h = 16;
        int n4 = (n3 - 1) << 2;
        intRect5->x = n4 + 48;
        intRect5->y = n2;
        intRect5->w = 4;
        intRect5->h = 16;
        set2DSprite3(0, texture2, intRect5, intRect6, btAlarmAlpha & 255);
        if (f2 > 0.0f)
        {
            int fptosi3 = fptosi(0.74f * f2);
            intRect7->x = 52;
            intRect7->y = n2 + 5;
            intRect7->w = fptosi3 - 2;
            intRect7->h = 6;
            set2DSpriteC4(0, intRect7, btGetStatusPal, btGetStatusPal2, btGetStatusPal, btGetStatusPal2);
        }
        int n5 = n4 + 56;
        int valuePrint = ValuePrint(n5, n2 + 7, fptosi(f2), 0, btAlarmAlpha & 255);
        int n6 = n5 + valuePrint * 10;
        intRect9->x = 120;
        intRect9->y = 176;
        intRect9->w = 12;
        intRect9->h = 12;
        intRect8->x = n6;
        intRect8->y = n2 + 7;
        intRect8->w = 12;
        intRect8->h = 12;
        set2DSprite3(0, texture22, intRect8, intRect9, btAlarmAlpha & 255);
        ValuePrint(n6 + 10, n2 + 7, fptosi(f3), 0, btAlarmAlpha & 255);
        intRect11->x = 64;
        intRect11->y = 160;
        intRect11->w = 16;
        intRect11->h = 16;
        intRect10->x = 32;
        intRect10->y = n2;
        intRect10->w = 16;
        intRect10->h = 16;
        set2DSprite3(0, texture2, intRect10, intRect11, btAlarmAlpha & 255);
        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
        int chara2 = dunStatus2->chara;
        int n7 = dunStatus2->weaponSlots[chara2];
        Float f4 = Float(dunStatus2->charaWeapons[chara2].weapons[n7].maxWhp);
        Float whp = dunStatus2->charaWeapons[chara2].weapons[n7].whp;
        Float f5 = 1.4949495f * f4;
        int fptosi3 = fptosi(f5);
        if (fptosi3 < 2)
            fptosi3 = 2;
        int n8 = (fptosi3 >> 2) + 2;
        if (n8 < 2)
            n8 = 2;
        int btAlarmAlpha2 = 128;
        if (whp <= 0.2f * f4)
            btAlarmAlpha2 = w.btAlarmAlpha;
        int btGetStatusPal3 = BtGetStatusPal(1, f4, whp);
        int btGetStatusPal22 = BtGetStatusPal2(1, f4, whp);
        intRect13->x = 104;
        intRect13->y = 112;
        intRect13->w = 4;
        intRect13->h = 16;
        intRect12->x = 48;
        intRect12->y = n2 + 17;
        intRect12->w = 4;
        intRect12->h = 16;
        set2DSprite3(0, texture2, intRect12, intRect13, btAlarmAlpha2 & 255);
        for (int i = 0; turn(i < n8 - 2); i++)
        {
            intRect15->x = 108;
            intRect15->y = 112;
            intRect15->w = 4;
            intRect15->h = 16;
            intRect14->x = (i << 2) + 52;
            intRect14->y = n2 + 17;
            intRect14->w = 4;
            intRect14->h = 16;
            set2DSprite3(0, texture2, intRect14, intRect15, btAlarmAlpha2 & 255);
        }
        intRect17->x = 112;
        intRect17->y = 112;
        intRect17->w = 4;
        intRect17->h = 16;
        int n9 = (n8 - 1) << 2;
        intRect16->x = n9 + 48;
        intRect16->y = n2 + 17;
        intRect16->w = 4;
        intRect16->h = 16;
        set2DSprite3(0, texture2, intRect16, intRect17, btAlarmAlpha2 & 255);
        if (whp > 0.0f)
        {
            int fptosi4 = fptosi(1.4949495f * whp);
            intRect18->x = 52;
            intRect18->y = n2 + 22;
            intRect18->w = fptosi4 - 2;
            intRect18->h = 6;
            set2DSpriteC4(0, intRect18, btGetStatusPal3, btGetStatusPal22, btGetStatusPal3, btGetStatusPal22);
        }
        Pointer<CDngStatusData> dunStatus3 = w.dunStatus;
        int chara3 = dunStatus3->chara;
        int weaponSlots = Pointer<CDngStatusData>(chara3 + dunStatus3.address)->weaponSlots[0];
        uint32_t weaponMaxExp = GetWeaponMaxExp(AddressOf(dunStatus3, charaWeapons[chara3].weapons[weaponSlots]));
        int fptosi4 = fptosi(f5);
        intRect19->x = 832;
        int n10 = ((n2 + 31) >> 1) << 4;
        intRect19->y = n10;
        intRect19->w = (fptosi4 - 1) << 4;
        intRect19->h = 16;
        MGFillBox(intRect19, 64, 64, 64, btAlarmAlpha2 & 255);
        int abs2 = dunStatus3->charaWeapons[chara3].weapons[weaponSlots].abs;
        if (abs2 > 0)
        {
            int fptosi5 = fptosi(Float(abs2) * (Float(fptosi4) / Float(int(weaponMaxExp))));
            intRect20->x = 832;
            intRect20->y = n10;
            intRect20->w = (fptosi5 - 1) << 4;
            intRect20->h = 16;
            MGFillBox(intRect20, 0, 162, 255, btAlarmAlpha2 & 255);
        }
        int n11 = n9 + 56;
        int fptosi5 = fptosi(whp);
        if (whp - Float(fptosi5) > 0.0f)
            fptosi5++;
        int valuePrint2 = ValuePrint(n11, n2 + 24, fptosi5, 0, btAlarmAlpha2 & 255);
        int n12 = n11 + valuePrint2 * 10;
        intRect22->x = 120;
        intRect22->y = 176;
        intRect22->w = 12;
        intRect22->h = 12;
        intRect21->x = n12;
        intRect21->y = n2 + 24;
        intRect21->w = 12;
        intRect21->h = 12;
        set2DSprite3(0, texture22, intRect21, intRect22, btAlarmAlpha2 & 255);
        ValuePrint(n12 + 10, n2 + 24, fptosi(f4), 0, btAlarmAlpha2 & 255);
        intRect24->x = 64;
        intRect24->y = 176;
        intRect24->w = 16;
        intRect24->h = 16;
        intRect23->x = 32;
        intRect23->y = n2 + 16;
        intRect23->w = 16;
        intRect23->h = 16;
        set2DSprite3(0, texture2, intRect23, intRect24, btAlarmAlpha2 & 255);
        Pointer<CDngStatusData> dunStatus4 = w.dunStatus;
        Pointer<CDngStatusData> dngStatusData2((dunStatus4->chara << 2) + dunStatus4.address);
        Float waterMax = dngStatusData2->waterMax[0];
        Float water = dngStatusData2->water[0];
        int btAlarmAlpha3 = 128;
        if (water < 0.15f * waterMax)
            btAlarmAlpha3 = w.btAlarmAlpha;
        intRect26->x = 100;
        intRect26->y = 132;
        intRect26->w = 18;
        intRect26->h = 20;
        intRect25->x = 32;
        intRect25->y = n2 + 34;
        intRect25->w = 18;
        intRect25->h = 20;
        set2DSprite3(0, texture2, intRect25, intRect26, btAlarmAlpha3 & 255);
        int n13 = fptosi(waterMax) / 10;
        for (int i = 0; turn(i < n13); i++)
        {
            intRect28->x = 100;
            intRect28->y = 152;
            intRect28->w = 18;
            intRect28->h = 20;
            intRect27->x = i * 18 + 50;
            intRect27->y = n2 + 34;
            intRect27->w = 18;
            intRect27->h = 20;
            set2DSprite3(0, texture2, intRect27, intRect28, btAlarmAlpha3 & 255);
        }
        if (fptosi(waterMax) % 10)
        {
            intRect30->x = 100;
            intRect30->y = 172;
            intRect30->w = 24;
            intRect30->h = 20;
            intRect29->x = n13 * 18 + 50;
            intRect29->y = n2 + 34;
            intRect29->w = 18;
            intRect29->h = 20;
            set2DSprite3(0, texture2, intRect29, intRect30, btAlarmAlpha3 & 255);
        }
        int n14 = fptosi(water) / 10;
        for (int i = 0; turn(i < n14); i++)
        {
            intRect32->x = 0;
            intRect32->y = 72;
            intRect32->w = 16;
            intRect32->h = 20;
            intRect31->x = i * 18 + 51;
            intRect31->y = n2 + 34;
            intRect31->w = 16;
            intRect31->h = 20;
            set2DSprite3(0, texture2, intRect31, intRect32, 80);
        }
        int n15 = fptosi(water) % 10;
        if (n15)
        {
            intRect34->x = (3 - fptosi(Float(n15) / 2.5f)) << 4;
            intRect34->y = 72;
            intRect34->w = 16;
            intRect34->h = 20;
            intRect33->x = n14 * 18 + 51;
            intRect33->y = n2 + 34;
            intRect33->w = 16;
            intRect33->h = 20;
            set2DSprite3(0, texture2, intRect33, intRect34, 80);
        }
        if (!w.statusPulseASet)
        {
            w.statusPulseA = -3.1415927f;
            w.statusPulseASet = 1;
        }
        Float f6 = w.statusPulseA + 0.20943952f;
        w.statusPulseA = f6;
        if (f6 >= 3.1415927f)
            w.statusPulseA -= 6.2831855f;
        if (!w.statusPulseBSet)
        {
            w.statusPulseB = -3.1415927f;
            w.statusPulseBSet = 1;
        }
        Float f7 = w.statusPulseB + 0.19634955f;
        w.statusPulseB = f7;
        if (f7 >= 0.0f)
            w.statusPulseB -= 3.1415927f;
        int n16 = int(AddressOf(w.dunStatus, packSize).address);
        for (int i = 0; turn(i < 3); i++)
        {
            int n17 = 0;
            if (w.dunPulseOn && Element(CDngStatusData, slotItems, uint32_t(i * 2 + n16 + 2)) == 156)
                n17 = fptosi(64.0f * sinf(w.statusPulseB)) + 63;
            intRect36->x = 36;
            intRect36->y = 92;
            intRect36->w = 36;
            intRect36->h = 36;
            int n18 = i * 40;
            intRect35->x = n18 + 294;
            intRect35->y = n2 + 2;
            intRect35->w = 36;
            intRect35->h = 36;
            set2DSprite3.from(0x1b11e0)(0, texture2, intRect35, intRect36, (n17 + 128) & 255);
            if (Element(CDngStatusData, slotItems, uint32_t(i * 2 + n16 + 2)) != -1)
            {
                intRect38->x = (i << 5) + 32;
                intRect38->y = 0;
                intRect38->w = 31;
                intRect38->h = 31;
                intRect37->x = n18 + 296;
                intRect37->y = n2 + 4;
                intRect37->w = 31;
                intRect37->h = 31;
                set2DSprite.from(0x1b1248)(0, texture2, intRect37, intRect38);
                int slotCounts = Element(CDngStatusData, slotCounts, uint32_t(i * 2 + n16 + 8));
                if (slotCounts >= 2)
                {
                    int n19 = slotCounts / 10;
                    if (n19 > 0)
                    {
                        intRect40->x = n19 * 12;
                        intRect40->y = 212;
                        intRect40->w = 12;
                        intRect40->h = 12;
                        intRect39->x = n18 + 303;
                        intRect39->y = n2 + 23;
                        intRect39->w = 12;
                        intRect39->h = 12;
                        set2DSprite.from(0x1b12d4)(0, texture22, intRect39, intRect40);
                    }
                    int n20 = Element(CDngStatusData, slotCounts, uint32_t(i * 2 + n16 + 8)) % 10;
                    intRect42->x = n20 * 12;
                    intRect42->y = 212;
                    intRect42->w = 12;
                    intRect42->h = 12;
                    intRect41->x = n18 + 315;
                    intRect41->y = n2 + 23;
                    intRect41->w = 12;
                    intRect41->h = 12;
                    set2DSprite.from(0x1b1340)(0, texture22, intRect41, intRect42);
                }
            }
        }
        intRect44->x = 154;
        intRect44->y = 1;
        intRect44->w = 102;
        intRect44->h = 41;
        intRect43->x = 508;
        intRect43->y = n2;
        intRect43->w = 102;
        intRect43->h = 41;
        set2DSprite.from(0x1b139c)(0, texture2, intRect43, intRect44);
        if (w.btUraDungeon)
        {
            intRect46->x = 218;
            intRect46->y = 43;
            intRect46->w = 38;
            intRect46->h = 41;
            intRect45->x = 572;
            intRect45->y = n2;
            intRect45->w = 38;
            intRect45->h = 41;
            set2DSprite.from(0x1b13f4)(0, texture2, intRect45, intRect46);
        }
        if (w.equipMasuisyou)
        {
            intRect48->x = 0;
            intRect48->y = 160;
            intRect48->w = 32;
            intRect48->h = 32;
            intRect47->x = 510;
            intRect47->y = n2 + 5;
            intRect47->w = 32;
            intRect47->h = 32;
            set2DSprite.from(0x1b1448)(0, texture2, intRect47, intRect48);
        }
        if (w.dunMapReady)
        {
            intRect50->x = 32;
            intRect50->y = 160;
            intRect50->w = 32;
            intRect50->h = 32;
            intRect49->x = 542;
            intRect49->y = n2 + 5;
            intRect49->w = 32;
            intRect49->h = 32;
            set2DSprite.from(0x1b149c)(0, texture2, intRect49, intRect50);
        }
        int n17 = n + 1;
        if (n17 == Element(DunStatusTables, floorCounts, (maxFloorTbl + w.dunStatus->dungeon * 4).address))
        {
            intRect52->x = 120;
            intRect52->y = 158;
            intRect52->w = 38;
            intRect52->h = 18;
            intRect51->x = 572;
            intRect51->y = n2 + 18;
            intRect51->w = 38;
            intRect51->h = 17;
            set2DSprite.from(0x1b151c)(0, texture22, intRect51, intRect52);
        }
        else
        {
            int n18;
            if (n17 >= 10)
                n18 = 581;
            else
                n18 = 575;
            int n19 = n + 1;
            if (n19 >= 10)
            {
                int n20 = n19 / 10;
                intRect54->x = n20 * 12;
                intRect54->y = 158;
                intRect54->w = 12;
                intRect54->h = 18;
                intRect53->x = n18 - 4;
                intRect53->y = n2 + 18;
                intRect53->w = 14;
                intRect53->h = 17;
                set2DSprite.from(0x1b15cc)(0, texture22, intRect53, intRect54);
            }
            int n20 = int(n + 1) % 10;
            intRect56->x = n20 * 12;
            intRect56->y = 158;
            intRect56->w = 12;
            intRect56->h = 18;
            intRect55->x = n18 + 9;
            intRect55->y = n2 + 18;
            intRect55->w = 14;
            intRect55->h = 17;
            set2DSprite.from(0x1b1648)(0, texture22, intRect55, intRect56);
        }
        int n18 = a1 * 40;
        intRect58->x = 74;
        intRect58->y = 72;
        intRect58->w = 16;
        intRect58->h = 16;
        intRect57->x = n18 + 252;
        intRect57->y = n2;
        intRect57->w = 16;
        intRect57->h = 16;
        set2DSprite.from(0x1b169c)(0, texture22, intRect57, intRect58);
        intRect60->x = 90;
        intRect60->y = 72;
        intRect60->w = 16;
        intRect60->h = 16;
        intRect59->x = n18 + 275;
        intRect59->y = n2;
        intRect59->w = 16;
        intRect59->h = 16;
        set2DSprite.from(0x1b16e4)(0, texture22, intRect59, intRect60);
        intRect62->x = 74;
        intRect62->y = 88;
        intRect62->w = 16;
        intRect62->h = 16;
        intRect61->x = n18 + 252;
        intRect61->y = n2 + 22;
        intRect61->w = 16;
        intRect61->h = 16;
        set2DSprite.from(0x1b1730)(0, texture22, intRect61, intRect62);
        intRect64->x = 90;
        intRect64->y = 88;
        intRect64->w = 16;
        intRect64->h = 16;
        intRect63->x = n18 + 275;
        intRect63->y = n2 + 22;
        intRect63->w = 16;
        intRect63->h = 16;
        set2DSprite.from(0x1b177c)(0, texture22, intRect63, intRect64);
        int n19 = n2 - btActStatus().hurtShake + 106;
        intRect66->x = 120;
        intRect66->y = 55;
        intRect66->w = 42;
        intRect66->h = 29;
        intRect65->x = 24;
        intRect65->y = 396;
        intRect65->w = 42;
        intRect65->h = 29;
        set2DSprite3.from(0x1b17e0)(0, texture2, intRect65, intRect66, n19 & 255);
        intRect68->x = 162;
        intRect68->y = 55;
        intRect68->w = 43;
        intRect68->h = 16;
        intRect67->x = 69;
        intRect67->y = 392;
        intRect67->w = 43;
        intRect67->h = 16;
        set2DSprite3.from(0x1b1834)(0, texture2, intRect67, intRect68, n19 & 255);
        Pointer<CDngStatusData> dunStatus5 = w.dunStatus;
        int chara4 = dunStatus5->chara;
        int n20 = 0;
        int n21 = 0;
        int weaponId = dunStatus5->charaWeapons[chara4].weapons[Pointer<CDngStatusData>(chara4 + dunStatus5.address)->weaponSlots[0]].weaponId;
        int charaWeapons = Element(DunStatusTables, charaWeapons, (defWeapon + chara4 * 4).address);
        if (weaponId == charaWeapons + 1)
            n21 = 32;
        if (weaponId == charaWeapons)
        {
            n20 = 32;
            n21 = 32;
        }
        intRect70->x = n20;
        intRect70->y = n21;
        intRect70->w = 32;
        intRect70->h = 32;
        intRect69->x = 29;
        intRect69->y = 388;
        intRect69->w = 32;
        intRect69->h = 32;
        set2DSprite3.from(0x1b18e8)(0, texture2, intRect69, intRect70, n19 & 255);
    }

    // int CheckHealZone(): whether the player stands in a heal zone of the floor map.
    DC_FUNCTION(0x1af6e0, "CheckHealZone__Fv", int, CheckHealZone, ())
    {
        Frame<0x90> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        Pointer<FVector> vector3(frame + 0x70);
        Pointer<FVector> vector4(frame + 0x80);
        sceVu0CopyVector(vector.address, 0x1ea1d30);
        btActStatus().inHealZone = 0;
        int fptosi2 = fptosi((80.0f + vector->x) / 160.0f);
        int fptosi3 = fptosi((80.0f + vector->z) / 160.0f);
        int nowDngMap = world().nowDngMap.address;
        int part = Pointer<DngCell>(((fptosi2 + fptosi3 * 20) << 4) + nowDngMap + 40016)->part;
        if (part == -1)
            return 0;
        if (!Member(CDungeonParts, hasHealZone, uint32_t(nowDngMap + part * 464 + 1592)))
            return 0;
        sceVu0CopyVector(vector2.address, nowDngMap + part * 464 + 1568);
        vector2->x += 160.0f * Float(fptosi2);
        vector2->z += 160.0f * Float(fptosi3);
        sceVu0CopyVector(vector3.address, vector2.address);
        sceVu0CopyVector(vector4.address, vector2.address);
        vector3->x -= Member(CDungeonParts, healZoneWidth, uint32_t(nowDngMap + part * 464 + 1584)) / 2.0f;
        vector3->z -= Member(CDungeonParts, healZoneDepth, uint32_t(nowDngMap + part * 464 + 1588)) / 2.0f;
        vector4->x += Member(CDungeonParts, healZoneWidth, uint32_t(nowDngMap + part * 464 + 1584)) / 2.0f;
        vector4->z += Member(CDungeonParts, healZoneDepth, uint32_t(nowDngMap + part * 464 + 1588)) / 2.0f;
        Float x4 = vector->x;
        if (x4 >= vector3->x && x4 <= vector4->x)
        {
            Float z = vector->z;
            if (z >= vector3->z && z < vector4->z && vector->y < vector2->y)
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
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<IntRect> intRect2(frame + 0xa0);
        Pointer<IntRect> intRect3(frame + 0xb0);
        Pointer<IntRect> intRect4(frame + 0xc0);
        Pointer<IntRect> intRect5(frame + 0xd0);
        Pointer<IntRect> intRect6(frame + 0xe0);
        int i = a0;
        int i2 = a2;
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b540 /* "stayframe" */, -1);
        int n = a3 * 12 + 176;
        int n2 = 0;
        int n3 = i2 / 100;
        if (n3 > 0)
        {
            intRect2->x = n3 * 12;
            intRect2->y = n;
            intRect2->w = 12;
            intRect2->h = 12;
            intRect->x = i;
            intRect->y = a1;
            intRect->w = 12;
            intRect->h = 12;
            set2DSprite3(0, texture2, intRect, intRect2, a4);
            int n4 = n3 * 5;
            i2 -= n4 * 20;
            i += 12;
            n2 = 1;
        }
        int n4 = i2 / 10;
        intRect4->x = n4 * 12;
        intRect4->y = n;
        intRect4->w = 12;
        intRect4->h = 12;
        intRect3->x = i;
        intRect3->y = a1;
        intRect3->w = 12;
        intRect3->h = 12;
        set2DSprite3(0, texture2, intRect3, intRect4, a4);
        int n5 = i2 % 10;
        intRect6->x = n5 * 12;
        intRect6->y = n;
        intRect6->w = 12;
        intRect6->h = 12;
        intRect5->x = i + 12;
        intRect5->y = a1;
        intRect5->w = 12;
        intRect5->h = 12;
        set2DSprite3(0, texture2, intRect5, intRect6, a4);
        return n2 + 2;
    }

    // CSHOT_FIREBAR::Draw(): it calls CTextureManager::ReloadTexture, fptosi, set3DCellModel.
    DC_FUNCTION(0x1af1e0, "Draw__13CSHOT_FIREBARFv", void, CSHOT_FIREBAR_Draw, (Pointer<CSHOT_FIREBAR> self))
    {
        int n = 0;
        int n2;
        int n3;
        for (int i = 0; turn(i < 24); i++)
        {
            if (self->state[i] != -1)
            {
                if (!n)
                {
                    CTextureManager_ReloadTexture(TexManager, 0, 70);
                    n = 1;
                }
                int kind = self->kind[i];
                if (kind != 4)
                {
                    if (kind != 3)
                    {
                        if (kind != 2)
                        {
                            n2 = 1;
                            if (kind != 1)
                                n3 = 0;
                            else
                                n3 = 1;
                        }
                        else
                        {
                            n3 = 1;
                            n2 = 0;
                        }
                    }
                    else
                    {
                        n3 = 0;
                        n2 = 0;
                    }
                }
                else
                {
                    n3 = 2;
                    n2 = 1;
                }
                int n4 = fptosi(self->fade[i]) & 255;
                set3DCellModel2(AddressOf(self, pos[i]), 0x29b530 /* "c05w_h" */, self->turn[i], n3 << 7, n2 << 7, 128, 128, n4);
            }
        }
    }

    // DrawWaterLing(): it calls CTextureManager::GetTexture, MGSetGsALPHA, MGSetGsZBUF, MGRotTransPers, fptoui,
    // set3DSprite.
    DC_FUNCTION(0x1afae0, "DrawWaterLing__Fv", void, DrawWaterLing, ())
    {
        Frame<0x100> frame;
        Pointer<DrawWaterLingFrame> drawWaterLingFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> vector4(frame + 0x90);
        Pointer<IntRect> intRect(frame + 0xe0);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0xf0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xf8);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b538 /* "d00e01" */, -1);
        Pointer<GsAlphaReg>(gsAlphaFields.address)->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        Pointer<GsZbufReg>(gsZbufFields.address)->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufFields);
        int i = 0;
        for (;;)
        {
            if (i >= 6)
            {
                MGSetGsALPHA(0);
                MGSetGsZBUF(0);
                return;
            }
            loopTurned();
            if (WaterWaveLing[i].life > 0)
            {
                Float size = WaterWaveLing[i].size;
                Float x4 = WaterWaveLing[i].pos.x;
                Float f2 = x4 - size;
                vector->x = f2;
                Float y4 = WaterWaveLing[i].pos.y;
                vector->y = y4;
                Float z = WaterWaveLing[i].pos.z;
                Float f3 = z - size;
                vector->z = f3;
                Float f4 = size + x4;
                vector2->x = f4;
                vector2->y = y4;
                vector2->z = f3;
                vector3->x = f2;
                vector3->y = y4;
                Float f5 = size + z;
                vector3->z = f5;
                vector4->x = f4;
                vector4->y = y4;
                vector4->z = f5;
                int n = 1;
                for (int i2 = 0; turn(i2 < 4); i2++)
                {
                    drawWaterLingFrame->corners[i2].w = 1.0f;
                    if (!MGRotTransPers(i2 * 16 + drawWaterLingFrame.address + 160, i2 * 16 + drawWaterLingFrame.address + 96, 0))
                        n = 0;
                }
                if (n)
                {
                    Float f6 = 2.8444445f * Float(WaterWaveLing[i].life);
                    intRect->x = 0;
                    intRect->y = 64;
                    intRect->w = 64;
                    intRect->h = 64;
                    set3DSprite2(0, texture2, intRect, frame + 0xa0, frame + 0xb0, frame + 0xc0, frame + 0xd0, fptoui(f6));
                }
            }
            i++;
        }
    }

    // BtGetStatusPal(int, float, float): a leaf (no calls).
    DC_FUNCTION(0x1b03f0, "BtGetStatusPal__Fiff", int, BtGetStatusPal, (int a0, Float a1, Float a2))
    {
        if (a2 <= 0.2f * a1)
        {
            if (a2 <= 0.3f * a1 && a2 > 0.15f * a1)
                return statusRGBColor_30.address;
            return statusRGBColor_15.address;
        }
        if (!a0)
            return statusRGBColor_life.address;
        return statusRGBColor_weapon.address;
    }

    // BtGetStatusPal2(int, float, float): a leaf (no calls).
    DC_FUNCTION(0x1b0470, "BtGetStatusPal2__Fiff", int, BtGetStatusPal2, (int a0, Float a1, Float a2))
    {
        if (a2 <= 0.2f * a1)
        {
            if (a2 <= 0.3f * a1 && a2 > 0.15f * a1)
                return statusRGBColor_30_2.address;
            return statusRGBColor_15_2.address;
        }
        if (!a0)
            return statusRGBColor_life_2.address;
        return statusRGBColor_weapon_2.address;
    }

    // setItemToReserved(char *, int, int, char *, int, int): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode,
    // sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode,
    // CTextureManager::GetTexture, MoveImageTest.
    DC_FUNCTION(0x1b1ef0, "setItemToReserved__FPciiPcii", void, setItemToReserved, (int a0, int a1, int a2, int a3, int a4, int a5))
    {
        Frame<0xa0> frame;
        Pointer<IntRect> intRect(frame + 0x90);
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, a0, -1));
        Pointer<CTexture> texture22(CTextureManager_GetTexture2(TexManager, a3, -1));
        int n = uint32_t(texture2->tex0) & 16383;
        int n2 = uint32_t(texture22->tex0) & 16383;
        int n3 = int(texture2->tex0 >> 14) & 63;
        int n4 = int(texture22->tex0 >> 14) & 63;
        intRect->x = a1;
        intRect->y = a2;
        intRect->w = 32;
        intRect->h = 32;
        MoveImageTest(0, n, n3, 19, intRect, n2, n4, 19, a4, a5, 0);
    }
}
