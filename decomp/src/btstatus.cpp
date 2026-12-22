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
        Pointer<FVector> vector(frame + 0x20);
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
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        CHealEffect_Set(g_HealEffect, vector);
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
        Pointer<FVector> vector(frame + 0x40);
        World &w = world();
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        w.btErrFrames++;
        if (dunStatus->statusErrors[dunStatus->chara] & 16 && w.btErrFrames >= 180)
        {
            int chara2 = dunStatus->chara;
            int dptoli2 = dptoli(dpmul(0x3fa47ae147ae147b, litodp(dunStatus->hpMax[chara2])));
            CUserStatus_AddNowLife(dunStatus, int8_t(chara2), int16_t(0 - dptoli2), 10.0f);
            copyBytes(vector, 0x26b060, 16);
            copyBytes(AddressOf(btStatusErrStepFrame, hitHeights[0]), 0x26b040, 24);
            vector->y = btStatusErrStepFrame->hitHeights[w.dunStatus->chara];
            HitValueEntry(w.dunHitValues, vector, dptoli2, 2, charaMain().rootFrame);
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
                        sceVu0CopyVector(WaterWaveLing + i, AddressOf(g_CheckWaterInfo, gap008[8]));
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
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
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
                    sceVu0CopyVector(AddressOf(g_CheckWaterInfo, gap008[8]), vector);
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
        sceVu0CopyVector(g_CheckWaterInfo, vector);
        checkWaterInfo().inWater = 0;
        return 0;
    }

    // float SetBattleStyle(int, int): the battle's music and ambience by the nearest monster's distance.
    DC_FUNCTION(0x1afe90, "SetBattleStyle__Fii", Float, SetBattleStyle, (int a0, int a1))
    {
        Frame<0x90> frame;
        Pointer<SetBattleStyleFrame> setBattleStyleFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        World &w = world();
        Float f2 = Float(10000);
        sceVu0CopyVector(vector2, AddressOf(CharaMain, posX));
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
                    callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(nowMonstorUnit + i * 13584 + 0x1fd70))->getPositionPtr, nowMonstorUnit + i * 13584 + 0x1fcd0, vector);
                    Float distVector2 = DistVector2(vector2, vector);
                    if (distVector2 < f2)
                        f2 = distVector2;
                }
            }
        }
        if (a0 == 5)
            return f2;
        if (w.dunStatus->floor >= int(Element(DunStatusTables, floorCounts, (maxFloorTbl + a0 * 4).address) - 1))
            return f2;
        BtBattleMusic_Excg(f2, AddressOf(setBattleStyleFrame, music), AddressOf(setBattleStyleFrame, ambience));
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
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b550 /* "itempack" */, -1);
        Float bit4 = asFloat(statusErrBits().bit4);
        copyBytes(AddressOf(btStatusErrDrawFrame, errBits[0]), 0x26b070, 16);
        btStatusErrDrawFrame->errBits[4] = bit4.bits;
        copyBlock(AddressOf(btStatusErrDrawFrame, cells[0]), 0x26b090, 40, 16);
        Pointer<CDngStatusData> dunStatus = world().dunStatus;
        int statusErrors = dunStatus->statusErrors[dunStatus->chara];
        for (int i = 4; turn(i >= 0); i--)
        {
            if (statusErrors & btStatusErrDrawFrame->errBits[i])
            {
                int y4 = btStatusErrDrawFrame->cells[i].y;
                int x4 = btStatusErrDrawFrame->cells[i].x;
                set2DSprite(0, texture2, Rect(430, a0 - 10, 62, 35), Rect(x4 * 62 + 132, y4 * 36 + 84, 62, 36));
            }
        }
    }

    // void topStatusInfo(int, int, int): the dungeon's status display: the characters' life and water bars, the
    // ailments, the alarm, the weapon, the map's marks (the status at dunStatus).
    DC_FUNCTION(0x1b04f0, "topStatusInfo__Fiii", void, topStatusInfo, (int a0, int a1, int a2))
    {
        Frame<0x520> frame;
        Pointer<IntRect> intRect(frame + 0x110);
        Pointer<IntRect> intRect2(frame + 0x1c0);
        Pointer<IntRect> intRect3(frame + 0x1e0);
        Pointer<IntRect> intRect4(frame + 0x2f0);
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
        set2DSprite3(0, texture2, Rect(48, n2, 4, 16), Rect(104, 112, 4, 16), btAlarmAlpha & 255);
        for (int i = 0; turn(i < n3 - 2); i++)
        {
            set2DSprite3(0, texture2, Rect((i << 2) + 52, n2, 4, 16), Rect(108, 112, 4, 16), btAlarmAlpha & 255);
        }
        *intRect = {112, 112, 4, 16};
        int n4 = (n3 - 1) << 2;
        set2DSprite3(0, texture2, Rect(n4 + 48, n2, 4, 16), intRect, btAlarmAlpha & 255);
        if (f2 > 0.0f)
        {
            int fptosi3 = fptosi(0.74f * f2);
            set2DSpriteC4(0, Rect(52, n2 + 5, fptosi3 - 2, 6), btGetStatusPal, btGetStatusPal2, btGetStatusPal, btGetStatusPal2);
        }
        int n5 = n4 + 56;
        int valuePrint = ValuePrint(n5, n2 + 7, fptosi(f2), 0, btAlarmAlpha & 255);
        int n6 = n5 + valuePrint * 10;
        set2DSprite3(0, texture22, Rect(n6, n2 + 7, 12, 12), Rect(120, 176, 12, 12), btAlarmAlpha & 255);
        ValuePrint(n6 + 10, n2 + 7, fptosi(f3), 0, btAlarmAlpha & 255);
        set2DSprite3(0, texture2, Rect(32, n2, 16, 16), Rect(64, 160, 16, 16), btAlarmAlpha & 255);
        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
        int chara2 = dunStatus2->chara;
        int weaponSlots = dunStatus2->weaponSlots[chara2];
        Float f4 = Float(dunStatus2->charaWeapons[chara2].weapons[weaponSlots].maxWhp);
        Float whp = dunStatus2->charaWeapons[chara2].weapons[weaponSlots].whp;
        Float f5 = 1.4949495f * f4;
        int fptosi3 = fptosi(f5);
        if (fptosi3 < 2)
            fptosi3 = 2;
        int n7 = (fptosi3 >> 2) + 2;
        if (n7 < 2)
            n7 = 2;
        int btAlarmAlpha2 = 128;
        if (whp <= 0.2f * f4)
            btAlarmAlpha2 = w.btAlarmAlpha;
        int btGetStatusPal3 = BtGetStatusPal(1, f4, whp);
        int btGetStatusPal22 = BtGetStatusPal2(1, f4, whp);
        set2DSprite3(0, texture2, Rect(48, n2 + 17, 4, 16), Rect(104, 112, 4, 16), btAlarmAlpha2 & 255);
        for (int i = 0; turn(i < n7 - 2); i++)
        {
            set2DSprite3(0, texture2, Rect((i << 2) + 52, n2 + 17, 4, 16), Rect(108, 112, 4, 16), btAlarmAlpha2 & 255);
        }
        *intRect2 = {112, 112, 4, 16};
        int n8 = (n7 - 1) << 2;
        set2DSprite3(0, texture2, Rect(n8 + 48, n2 + 17, 4, 16), intRect2, btAlarmAlpha2 & 255);
        if (whp > 0.0f)
        {
            int fptosi4 = fptosi(1.4949495f * whp);
            set2DSpriteC4(0, Rect(52, n2 + 22, fptosi4 - 2, 6), btGetStatusPal3, btGetStatusPal22, btGetStatusPal3, btGetStatusPal22);
        }
        Pointer<CDngStatusData> dunStatus3 = w.dunStatus;
        int chara3 = dunStatus3->chara;
        int weaponSlots2 = Pointer<CDngStatusData>(chara3 + dunStatus3.address)->weaponSlots[0];
        uint32_t weaponMaxExp = GetWeaponMaxExp(AddressOf(dunStatus3, charaWeapons[chara3].weapons[weaponSlots2]));
        int fptosi4 = fptosi(f5);
        intRect3->x = 832;
        int n9 = ((n2 + 31) >> 1) << 4;
        intRect3->y = n9;
        intRect3->w = (fptosi4 - 1) << 4;
        intRect3->h = 16;
        MGFillBox(intRect3, 64, 64, 64, btAlarmAlpha2 & 255);
        int abs2 = dunStatus3->charaWeapons[chara3].weapons[weaponSlots2].abs;
        if (abs2 > 0)
        {
            int fptosi5 = fptosi(Float(abs2) * (Float(fptosi4) / Float(int(weaponMaxExp))));
            MGFillBox(Rect(832, n9, (fptosi5 - 1) << 4, 16), 0, 162, 255, btAlarmAlpha2 & 255);
        }
        int n10 = n8 + 56;
        int fptosi5 = fptosi(whp);
        if (whp - Float(fptosi5) > 0.0f)
            fptosi5++;
        int valuePrint2 = ValuePrint(n10, n2 + 24, fptosi5, 0, btAlarmAlpha2 & 255);
        int n11 = n10 + valuePrint2 * 10;
        set2DSprite3(0, texture22, Rect(n11, n2 + 24, 12, 12), Rect(120, 176, 12, 12), btAlarmAlpha2 & 255);
        ValuePrint(n11 + 10, n2 + 24, fptosi(f4), 0, btAlarmAlpha2 & 255);
        set2DSprite3(0, texture2, Rect(32, n2 + 16, 16, 16), Rect(64, 176, 16, 16), btAlarmAlpha2 & 255);
        Pointer<CDngStatusData> dunStatus4 = w.dunStatus;
        Pointer<CDngStatusData> dngStatusData2((dunStatus4->chara << 2) + dunStatus4.address);
        Float waterMax = dngStatusData2->waterMax[0];
        Float water = dngStatusData2->water[0];
        int btAlarmAlpha3 = 128;
        if (water < 0.15f * waterMax)
            btAlarmAlpha3 = w.btAlarmAlpha;
        set2DSprite3(0, texture2, Rect(32, n2 + 34, 18, 20), Rect(100, 132, 18, 20), btAlarmAlpha3 & 255);
        int n12 = fptosi(waterMax) / 10;
        for (int i = 0; turn(i < n12); i++)
        {
            set2DSprite3(0, texture2, Rect(i * 18 + 50, n2 + 34, 18, 20), Rect(100, 152, 18, 20), btAlarmAlpha3 & 255);
        }
        if (fptosi(waterMax) % 10)
        {
            set2DSprite3(0, texture2, Rect(n12 * 18 + 50, n2 + 34, 18, 20), Rect(100, 172, 24, 20), btAlarmAlpha3 & 255);
        }
        int n13 = fptosi(water) / 10;
        for (int i = 0; turn(i < n13); i++)
        {
            set2DSprite3(0, texture2, Rect(i * 18 + 51, n2 + 34, 16, 20), Rect(0, 72, 16, 20), 80);
        }
        int n14 = fptosi(water) % 10;
        if (n14)
        {
            set2DSprite3(0, texture2, Rect(n13 * 18 + 51, n2 + 34, 16, 20), Rect((3 - fptosi(Float(n14) / 2.5f)) << 4, 72, 16, 20), 80);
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
        int n15 = int(AddressOf(w.dunStatus, packSize).address);
        for (int i = 0; turn(i < 3); i++)
        {
            int n16 = 0;
            if (w.dunPulseOn && Element(CDngStatusData, slotItems, uint32_t(i * 2 + n15 + 2)) == 156)
                n16 = fptosi(64.0f * sinf(w.statusPulseB)) + 63;
            *intRect4 = {36, 92, 36, 36};
            int n17 = i * 40;
            set2DSprite3.from(0x1b11e0)(0, texture2, Rect(n17 + 294, n2 + 2, 36, 36), intRect4, (n16 + 128) & 255);
            if (Element(CDngStatusData, slotItems, uint32_t(i * 2 + n15 + 2)) != -1)
            {
                set2DSprite.from(0x1b1248)(0, texture2, Rect(n17 + 296, n2 + 4, 31, 31), Rect((i << 5) + 32, 0, 31, 31));
                int slotCounts = Element(CDngStatusData, slotCounts, uint32_t(i * 2 + n15 + 8));
                if (slotCounts >= 2)
                {
                    int n18 = slotCounts / 10;
                    if (n18 > 0)
                    {
                        set2DSprite.from(0x1b12d4)(0, texture22, Rect(n17 + 303, n2 + 23, 12, 12), Rect(n18 * 12, 212, 12, 12));
                    }
                    int n19 = Element(CDngStatusData, slotCounts, uint32_t(i * 2 + n15 + 8)) % 10;
                    set2DSprite.from(0x1b1340)(0, texture22, Rect(n17 + 315, n2 + 23, 12, 12), Rect(n19 * 12, 212, 12, 12));
                }
            }
        }
        set2DSprite.from(0x1b139c)(0, texture2, Rect(508, n2, 102, 41), Rect(154, 1, 102, 41));
        if (w.btUraDungeon)
        {
            set2DSprite.from(0x1b13f4)(0, texture2, Rect(572, n2, 38, 41), Rect(218, 43, 38, 41));
        }
        if (w.equipMasuisyou)
        {
            set2DSprite.from(0x1b1448)(0, texture2, Rect(510, n2 + 5, 32, 32), Rect(0, 160, 32, 32));
        }
        if (w.dunMapReady)
        {
            set2DSprite.from(0x1b149c)(0, texture2, Rect(542, n2 + 5, 32, 32), Rect(32, 160, 32, 32));
        }
        int n16 = n + 1;
        if (n16 == Element(DunStatusTables, floorCounts, (maxFloorTbl + w.dunStatus->dungeon * 4).address))
        {
            set2DSprite.from(0x1b151c)(0, texture22, Rect(572, n2 + 18, 38, 17), Rect(120, 158, 38, 18));
        }
        else
        {
            int n17;
            if (n16 >= 10)
                n17 = 581;
            else
                n17 = 575;
            int n18 = n + 1;
            if (n18 >= 10)
            {
                int n19 = n18 / 10;
                set2DSprite.from(0x1b15cc)(0, texture22, Rect(n17 - 4, n2 + 18, 14, 17), Rect(n19 * 12, 158, 12, 18));
            }
            int n19 = int(n + 1) % 10;
            set2DSprite.from(0x1b1648)(0, texture22, Rect(n17 + 9, n2 + 18, 14, 17), Rect(n19 * 12, 158, 12, 18));
        }
        int n17 = a1 * 40;
        set2DSprite.from(0x1b169c)(0, texture22, Rect(n17 + 252, n2, 16, 16), Rect(74, 72, 16, 16));
        set2DSprite.from(0x1b16e4)(0, texture22, Rect(n17 + 275, n2, 16, 16), Rect(90, 72, 16, 16));
        set2DSprite.from(0x1b1730)(0, texture22, Rect(n17 + 252, n2 + 22, 16, 16), Rect(74, 88, 16, 16));
        set2DSprite.from(0x1b177c)(0, texture22, Rect(n17 + 275, n2 + 22, 16, 16), Rect(90, 88, 16, 16));
        int n18 = n2 - btActStatus().hurtShake + 106;
        set2DSprite3.from(0x1b17e0)(0, texture2, Rect(24, 396, 42, 29), Rect(120, 55, 42, 29), n18 & 255);
        set2DSprite3.from(0x1b1834)(0, texture2, Rect(69, 392, 43, 16), Rect(162, 55, 43, 16), n18 & 255);
        Pointer<CDngStatusData> dunStatus5 = w.dunStatus;
        int chara4 = dunStatus5->chara;
        int n19 = 0;
        int n20 = 0;
        int weaponId = dunStatus5->charaWeapons[chara4].weapons[Pointer<CDngStatusData>(chara4 + dunStatus5.address)->weaponSlots[0]].weaponId;
        int charaWeapons = Element(DunStatusTables, charaWeapons, (defWeapon + chara4 * 4).address);
        if (weaponId == charaWeapons + 1)
            n20 = 32;
        if (weaponId == charaWeapons)
        {
            n19 = 32;
            n20 = 32;
        }
        set2DSprite3.from(0x1b18e8)(0, texture2, Rect(29, 388, 32, 32), Rect(n19, n20, 32, 32), n18 & 255);
    }

    // int CheckHealZone(): whether the player stands in a heal zone of the floor map.
    DC_FUNCTION(0x1af6e0, "CheckHealZone__Fv", int, CheckHealZone, ())
    {
        Frame<0x90> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        Pointer<FVector> vector3(frame + 0x70);
        Pointer<FVector> vector4(frame + 0x80);
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        btActStatus().inHealZone = 0;
        int fptosi2 = fptosi((80.0f + vector->x) / 160.0f);
        int fptosi3 = fptosi((80.0f + vector->z) / 160.0f);
        int nowDngMap = world().nowDngMap.address;
        int part = Pointer<DngCell>(((fptosi2 + fptosi3 * 20) << 4) + nowDngMap + 40016)->part;
        if (part == -1)
            return 0;
        if (!Member(CDungeonParts, hasHealZone, uint32_t(nowDngMap + part * 464 + 1592)))
            return 0;
        sceVu0CopyVector(vector2, nowDngMap + part * 464 + 1568);
        vector2->x += 160.0f * Float(fptosi2);
        vector2->z += 160.0f * Float(fptosi3);
        sceVu0CopyVector(vector3, vector2);
        sceVu0CopyVector(vector4, vector2);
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
        int i = a0;
        int i2 = a2;
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b540 /* "stayframe" */, -1);
        int n = a3 * 12 + 176;
        int n2 = 0;
        int n3 = i2 / 100;
        if (n3 > 0)
        {
            set2DSprite3(0, texture2, Rect(i, a1, 12, 12), Rect(n3 * 12, n, 12, 12), a4);
            int n4 = n3 * 5;
            i2 -= n4 * 20;
            i += 12;
            n2 = 1;
        }
        int n4 = i2 / 10;
        set2DSprite3(0, texture2, Rect(i, a1, 12, 12), Rect(n4 * 12, n, 12, 12), a4);
        int n5 = i2 % 10;
        set2DSprite3(0, texture2, Rect(i + 12, a1, 12, 12), Rect(n5 * 12, n, 12, 12), a4);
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
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<FVector> vector4(frame + 0x90);
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0xf0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xf8);
        Pointer<uint8_t> bytes2(frame + 0xf8);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29b538 /* "d00e01" */, -1);
        gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(bytes2);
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
                    if (!MGRotTransPers(AddressOf(drawWaterLingFrame, screenCorners[i2]), i2 * 16 + bytes.address + 96, 0))
                        n = 0;
                }
                if (n)
                {
                    Float f6 = 2.8444445f * Float(WaterWaveLing[i].life);
                    set3DSprite2(0, texture2, Rect(0, 64, 64, 64), AddressOf(drawWaterLingFrame, screenCorners[0]), AddressOf(drawWaterLingFrame, screenCorners[1]), AddressOf(drawWaterLingFrame, screenCorners[2]), AddressOf(drawWaterLingFrame, screenCorners[3]), fptoui(f6));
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
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(TexManager, a0, -1));
        Pointer<CTexture> texture22(CTextureManager_GetTexture2(TexManager, a3, -1));
        int n = uint32_t(texture2->tex0) & 16383;
        int n2 = uint32_t(texture22->tex0) & 16383;
        int n3 = int(texture2->tex0 >> 14) & 63;
        int n4 = int(texture22->tex0 >> 14) & 63;
        MoveImageTest(0, n, n3, 19, Rect(a1, a2, 32, 32), n2, n4, 19, a4, a5, 0);
    }
}
