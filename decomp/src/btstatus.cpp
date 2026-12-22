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
        int chara2 = dunStatus->chara;
        if (dunStatus->hp[chara2] == dunStatus->hpMax[chara2])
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
        Float btAlarmPhase = w.btAlarmPhase + 0.10471976f;
        w.btAlarmPhase = btAlarmPhase;
        if (btAlarmPhase >= 3.1415927f)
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
        Float f = 160.0f;
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        int n = 0;
        Float x = 0;
        Float y = 0;
        Float z = 0;
        for (int i = 0; turn(i < 16); i++)
        {
            for (int i2 = 0; turn(i2 < 16); i2++)
            {
                Pointer<DngMap> nowDngMap = w.nowDngMap;
                int part = nowDngMap->cells[i2 + i * 20].part;
                if (part != -1 && nowDngMap->parts[part].waterSet)
                {
                    vector2->x = 160.0f * Float(i2);
                    vector2->y = nowDngMap->parts[part].waterCorners[0].y;
                    vector2->z = 160.0f * Float(i);
                    Float distVector = DistVector2(vector, vector2);
                    if (distVector < f)
                    {
                        n = int(AddressOf(nowDngMap, parts[part].waterSet).address);
                        f = distVector;
                        x = vector2->x;
                        y = vector2->y;
                        z = vector2->z;
                    }
                }
            }
        }
        if (f < 160.0f)
        {
            Float x2 = vector->x;
            if (x2 >= x + Member(CDungeonParts, waterCorners[0].x, uint32_t(n + 16)) && x2 < x + Member(CDungeonParts, waterCorners[3].x, uint32_t(n + 64)))
            {
                Float z2 = vector->z;
                if (z2 >= z + Member(CDungeonParts, waterCorners[0].z, uint32_t(n + 24)) && z2 < z + Member(CDungeonParts, waterCorners[3].z, uint32_t(n + 72)) && vector->y < y)
                {
                    vector->y = y;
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
    DC_FUNCTION(0x1afe90, "SetBattleStyle__Fii", Float, SetBattleStyle, (int dunNumber, int a1))
    {
        Frame<0x90> frame;
        Pointer<SetBattleStyleFrame> setBattleStyleFrame(frame + 0x0);
        Pointer<FVector> out(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        World &w = world();
        Float nearest = Float(10000);
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        int mimicState = 0;
        for (int slot = 0; turn(slot < 16); slot++)
        {
            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
            if (nowMonstorUnit->slots[slot].state != -1)
            {
                if (slot >= 0 && slot < 17)
                    mimicState = nowMonstorUnit->slots[slot].mimicState;
                if (mimicState)
                {
                    nowMonstorUnit->units[slot].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[slot]), out);
                    Float distVector = DistVector2(vector, out);
                    if (distVector < nearest)
                        nearest = distVector;
                }
            }
        }
        if (dunNumber == 5)
            return nearest;
        if (w.dunStatus->floor >= int(maxFloorTbl[dunNumber] - 1))
            return nearest;
        BtBattleMusic_Excg(nearest, AddressOf(setBattleStyleFrame, music), AddressOf(setBattleStyleFrame, ambience));
        if (setBattleStyleFrame->ambience > 0.0f)
            SndAmbientPlay(0);
        if (!a1)
            SndSetBgmVolf(setBattleStyleFrame->music);
        SndAmbientSetVolf(setBattleStyleFrame->ambience);
        return nearest;
    }

    // int BtStatusErrColorSet(): the status error's colour by the active character's ailment.
    DC_FUNCTION(0x1b1960, "BtStatusErrColorSet__Fv", int, BtStatusErrColorSet, ())
    {
        World &w = world();
        int flag = 0;
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int statusErrors = dunStatus->statusErrors[dunStatus->chara];
        if (statusErrors & 4)
        {
            w.statusColor.r = 127.5f;
            w.statusColor.g = 127.5f;
            w.statusColor.b = 127.5f;
            flag = 1;
        }
        if (statusErrors & 64)
        {
            w.statusColor.r = 50.0f;
            w.statusColor.g = 75.0f;
            w.statusColor.b = 127.5f;
            flag = 1;
        }
        if (statusErrors & 16)
        {
            w.statusColor.r = 47.0f;
            w.statusColor.g = 0.5f;
            w.statusColor.b = 63.75f;
            flag = 1;
        }
        if (!(statusErrors & 8))
            return flag;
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
        switch (a0)
        {
        case 8:
            if (dunStatus->statusErrors[chara2] & 4)
                return;
            dunStatus->statusErrors[chara2] |= a0;
            w.dunStatus->statusTimers[chara2] = 1800;
            return;
        case 16:
        {
            if (dunStatus->statusErrors[chara2] & 12)
                return;
            dunStatus->statusErrors[chara2] |= a0;
            Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
            dunStatus2->statusErrors[chara2] &= -65;
            SndSePlay(107, -1, 0);
            return;
        }
        case 32:
            dunStatus->statusErrors[chara2] |= a0;
            SndSePlay(107, -1, 0);
            return;
        case 64:
            if (dunStatus->statusErrors[chara2] & 28)
                return;
            dunStatus->statusErrors[chara2] |= a0;
            SndSePlay(107, -1, 0);
            return;
        }
        if (a0 != 4)
            return;
        dunStatus->statusErrors[chara2] |= a0;
        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
        dunStatus2->statusErrors[chara2] &= -89;
        w.dunStatus->statusTimers[chara2] = 300;
        SndSePlay(107, -1, 0);
    }

    // void BtStatusErrDraw(int): the status ailment's icon drawn.
    DC_FUNCTION(0x1b1d80, "BtStatusErrDraw__Fi", void, BtStatusErrDraw, (int dunFloorTitleStep))
    {
        Frame<0xc0> frame;
        Pointer<BtStatusErrDrawFrame> btStatusErrDrawFrame(frame + 0x0);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29b550 /* "itempack" */, -1);
        Float bit4 = asFloat(statusErrBits().bit4);
        copyBytes(AddressOf(btStatusErrDrawFrame, errBits[0]), 0x26b070, 16);
        btStatusErrDrawFrame->errBits[4] = bit4.bits;
        copyBlock(AddressOf(btStatusErrDrawFrame, cells[0]), 0x26b090, 40, 16);
        Pointer<CDngStatusData> dunStatus = world().dunStatus;
        int statusErrors = dunStatus->statusErrors[dunStatus->chara];
        for (int cell = 4; turn(cell >= 0); cell--)
        {
            if (statusErrors & btStatusErrDrawFrame->errBits[cell])
            {
                int y = btStatusErrDrawFrame->cells[cell].y;
                int x = btStatusErrDrawFrame->cells[cell].x;
                set2DSprite(0, texture, Rect(430, dunFloorTitleStep - 10, 62, 35), Rect(x * 62 + 132, y * 36 + 84, 62, 36));
            }
        }
    }

    // void topStatusInfo(int, int, int): the dungeon's status display: the characters' life and water bars, the
    // ailments, the alarm, the weapon, the map's marks (the status at dunStatus).
    DC_FUNCTION(0x1b04f0, "topStatusInfo__Fiii", void, topStatusInfo, (int dunFloorTitleStep, int dunItemSlot, int floor2))
    {
        Frame<0x520> frame;
        Pointer<IntRect> intRect(frame + 0x110);
        Pointer<IntRect> intRect2(frame + 0x1c0);
        Pointer<IntRect> intRect3(frame + 0x1e0);
        Pointer<IntRect> intRect4(frame + 0x2f0);
        World &w = world();
        uint32_t n = floor2;
        int y = dunFloorTitleStep - 10 + btActStatus().hurtShake;
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29b550 /* "itempack" */, -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, 0x29b540 /* "stayframe" */, -1);
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int chara2 = dunStatus->chara;
        Float hp = Float(dunStatus->hp[chara2]);
        Float hpMax = Float(dunStatus->hpMax[chara2]);
        int n2 = fptosi(0.74f * hpMax);
        if (n2 < 2)
            n2 = 2;
        int n3 = (n2 >> 2) + 1;
        if (n3 < 2)
            n3 = 2;
        int btAlarmAlpha = 128;
        if (hp <= 0.2f * hpMax)
            btAlarmAlpha = w.btAlarmAlpha;
        Pointer<SpriteRgba> btGetStatusPal(BtGetStatusPal(0, hpMax, hp));
        Pointer<SpriteRgba> btGetStatusPal2(BtGetStatusPal2(0, hpMax, hp));
        set2DSprite3(0, texture, Rect(48, y, 4, 16), Rect(104, 112, 4, 16), btAlarmAlpha & 255);
        for (int i = 0; turn(i < n3 - 2); i++)
        {
            set2DSprite3(0, texture, Rect((i << 2) + 52, y, 4, 16), Rect(108, 112, 4, 16), btAlarmAlpha & 255);
        }
        *intRect = {112, 112, 4, 16};
        int n4 = (n3 - 1) << 2;
        set2DSprite3(0, texture, Rect(n4 + 48, y, 4, 16), intRect, btAlarmAlpha & 255);
        if (hp > 0.0f)
        {
            int n5 = fptosi(0.74f * hp);
            set2DSpriteC4(0, Rect(52, y + 5, n5 - 2, 6), btGetStatusPal, btGetStatusPal2, btGetStatusPal, btGetStatusPal2);
        }
        int n5 = n4 + 56;
        int valuePrint = ValuePrint(n5, y + 7, fptosi(hp), 0, btAlarmAlpha & 255);
        int x = n5 + valuePrint * 10;
        set2DSprite3(0, texture2, Rect(x, y + 7, 12, 12), Rect(120, 176, 12, 12), btAlarmAlpha & 255);
        ValuePrint(x + 10, y + 7, fptosi(hpMax), 0, btAlarmAlpha & 255);
        set2DSprite3(0, texture, Rect(32, y, 16, 16), Rect(64, 160, 16, 16), btAlarmAlpha & 255);
        Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
        int chara3 = dunStatus2->chara;
        int weaponSlot = dunStatus2->weaponSlots[chara3];
        Float hpMax2 = Float(dunStatus2->charaWeapons[chara3].weapons[weaponSlot].maxWhp);
        Float whp = dunStatus2->charaWeapons[chara3].weapons[weaponSlot].whp;
        Float f = 1.4949495f * hpMax2;
        int n6 = fptosi(f);
        if (n6 < 2)
            n6 = 2;
        int n7 = (n6 >> 2) + 2;
        if (n7 < 2)
            n7 = 2;
        int btAlarmAlpha2 = 128;
        if (whp <= 0.2f * hpMax2)
            btAlarmAlpha2 = w.btAlarmAlpha;
        Pointer<SpriteRgba> btGetStatusPal3(BtGetStatusPal(1, hpMax2, whp));
        Pointer<SpriteRgba> btGetStatusPal4(BtGetStatusPal2(1, hpMax2, whp));
        set2DSprite3(0, texture, Rect(48, y + 17, 4, 16), Rect(104, 112, 4, 16), btAlarmAlpha2 & 255);
        for (int i = 0; turn(i < n7 - 2); i++)
        {
            set2DSprite3(0, texture, Rect((i << 2) + 52, y + 17, 4, 16), Rect(108, 112, 4, 16), btAlarmAlpha2 & 255);
        }
        *intRect2 = {112, 112, 4, 16};
        int n8 = (n7 - 1) << 2;
        set2DSprite3(0, texture, Rect(n8 + 48, y + 17, 4, 16), intRect2, btAlarmAlpha2 & 255);
        if (whp > 0.0f)
        {
            int n9 = fptosi(1.4949495f * whp);
            set2DSpriteC4(0, Rect(52, y + 22, n9 - 2, 6), btGetStatusPal3, btGetStatusPal4, btGetStatusPal3, btGetStatusPal4);
        }
        Pointer<CDngStatusData> dunStatus3 = w.dunStatus;
        int chara4 = dunStatus3->chara;
        int weaponSlots = dunStatus3->weaponSlots[chara4];
        uint32_t weaponMaxExp = GetWeaponMaxExp(AddressOf(dunStatus3, charaWeapons[chara4].weapons[weaponSlots]));
        int n9 = fptosi(f);
        intRect3->x = 832;
        int y2 = ((y + 31) >> 1) << 4;
        intRect3->y = y2;
        intRect3->w = (n9 - 1) << 4;
        intRect3->h = 16;
        MGFillBox(intRect3, 64, 64, 64, btAlarmAlpha2 & 255);
        int abs2 = dunStatus3->charaWeapons[chara4].weapons[weaponSlots].abs;
        if (abs2 > 0)
        {
            int n10 = fptosi(Float(abs2) * (Float(n9) / Float(int(weaponMaxExp))));
            MGFillBox(Rect(832, y2, (n10 - 1) << 4, 16), 0, 162, 255, btAlarmAlpha2 & 255);
        }
        int n10 = n8 + 56;
        int i = fptosi(whp);
        if (whp - Float(i) > 0.0f)
            i++;
        int valuePrint2 = ValuePrint(n10, y + 24, i, 0, btAlarmAlpha2 & 255);
        int x2 = n10 + valuePrint2 * 10;
        set2DSprite3(0, texture2, Rect(x2, y + 24, 12, 12), Rect(120, 176, 12, 12), btAlarmAlpha2 & 255);
        ValuePrint(x2 + 10, y + 24, fptosi(hpMax2), 0, btAlarmAlpha2 & 255);
        set2DSprite3(0, texture, Rect(32, y + 16, 16, 16), Rect(64, 176, 16, 16), btAlarmAlpha2 & 255);
        Pointer<CDngStatusData> dunStatus4 = w.dunStatus;
        int chara5 = dunStatus4->chara;
        Float waterMax = dunStatus4->waterMax[chara5];
        Float water = dunStatus4->water[chara5];
        int btAlarmAlpha3 = 128;
        if (water < 0.15f * waterMax)
            btAlarmAlpha3 = w.btAlarmAlpha;
        set2DSprite3(0, texture, Rect(32, y + 34, 18, 20), Rect(100, 132, 18, 20), btAlarmAlpha3 & 255);
        int n11 = fptosi(waterMax) / 10;
        for (int i2 = 0; turn(i2 < n11); i2++)
        {
            set2DSprite3(0, texture, Rect(i2 * 18 + 50, y + 34, 18, 20), Rect(100, 152, 18, 20), btAlarmAlpha3 & 255);
        }
        if (fptosi(waterMax) % 10)
        {
            set2DSprite3(0, texture, Rect(n11 * 18 + 50, y + 34, 18, 20), Rect(100, 172, 24, 20), btAlarmAlpha3 & 255);
        }
        int n12 = fptosi(water) / 10;
        for (int i2 = 0; turn(i2 < n12); i2++)
        {
            set2DSprite3(0, texture, Rect(i2 * 18 + 51, y + 34, 16, 20), Rect(0, 72, 16, 20), 80);
        }
        int n13 = fptosi(water) % 10;
        if (n13)
        {
            set2DSprite3(0, texture, Rect(n12 * 18 + 51, y + 34, 16, 20), Rect((3 - fptosi(Float(n13) / 2.5f)) << 4, 72, 16, 20), 80);
        }
        if (!w.statusPulseASet)
        {
            w.statusPulseA = -3.1415927f;
            w.statusPulseASet = 1;
        }
        Float statusPulseA = w.statusPulseA + 0.20943952f;
        w.statusPulseA = statusPulseA;
        if (statusPulseA >= 3.1415927f)
            w.statusPulseA -= 6.2831855f;
        if (!w.statusPulseBSet)
        {
            w.statusPulseB = -3.1415927f;
            w.statusPulseBSet = 1;
        }
        Float statusPulseB = w.statusPulseB + 0.19634955f;
        w.statusPulseB = statusPulseB;
        if (statusPulseB >= 0.0f)
            w.statusPulseB -= 3.1415927f;
        Pointer<CDngStatusData> dunStatus5 = w.dunStatus;
        for (int slotCount = 0; turn(slotCount < 3); slotCount++)
        {
            int n14 = 0;
            if (w.dunPulseOn && dunStatus5->slotItems[slotCount] == 156)
                n14 = fptosi(64.0f * sinf(w.statusPulseB)) + 63;
            *intRect4 = {36, 92, 36, 36};
            int n15 = slotCount * 40;
            set2DSprite3.from(0x1b11e0)(0, texture, Rect(n15 + 294, y + 2, 36, 36), intRect4, (n14 + 128) & 255);
            if (dunStatus5->slotItems[slotCount] != -1)
            {
                set2DSprite.from(0x1b1248)(0, texture, Rect(n15 + 296, y + 4, 31, 31), Rect((slotCount << 5) + 32, 0, 31, 31));
                int slotCounts = dunStatus5->slotCounts[slotCount];
                if (slotCounts >= 2)
                {
                    int n16 = slotCounts / 10;
                    if (n16 > 0)
                    {
                        set2DSprite.from(0x1b12d4)(0, texture2, Rect(n15 + 303, y + 23, 12, 12), Rect(n16 * 12, 212, 12, 12));
                    }
                    int slotCounts2 = dunStatus5->slotCounts[slotCount] % 10;
                    set2DSprite.from(0x1b1340)(0, texture2, Rect(n15 + 315, y + 23, 12, 12), Rect(slotCounts2 * 12, 212, 12, 12));
                }
            }
        }
        set2DSprite.from(0x1b139c)(0, texture, Rect(508, y, 102, 41), Rect(154, 1, 102, 41));
        if (w.btUraDungeon)
        {
            set2DSprite.from(0x1b13f4)(0, texture, Rect(572, y, 38, 41), Rect(218, 43, 38, 41));
        }
        if (w.equipMasuisyou)
        {
            set2DSprite.from(0x1b1448)(0, texture, Rect(510, y + 5, 32, 32), Rect(0, 160, 32, 32));
        }
        if (w.dunMapReady)
        {
            set2DSprite.from(0x1b149c)(0, texture, Rect(542, y + 5, 32, 32), Rect(32, 160, 32, 32));
        }
        int floorCounts = n + 1;
        if (floorCounts == maxFloorTbl[w.dunStatus->dungeon])
        {
            set2DSprite.from(0x1b151c)(0, texture2, Rect(572, y + 18, 38, 17), Rect(120, 158, 38, 18));
        }
        else
        {
            int n14;
            if (floorCounts >= 10)
                n14 = 581;
            else
                n14 = 575;
            int n15 = n + 1;
            if (n15 >= 10)
            {
                int n16 = n15 / 10;
                set2DSprite.from(0x1b15cc)(0, texture2, Rect(n14 - 4, y + 18, 14, 17), Rect(n16 * 12, 158, 12, 18));
            }
            int n16 = int(n + 1) % 10;
            set2DSprite.from(0x1b1648)(0, texture2, Rect(n14 + 9, y + 18, 14, 17), Rect(n16 * 12, 158, 12, 18));
        }
        int n14 = dunItemSlot * 40;
        set2DSprite.from(0x1b169c)(0, texture2, Rect(n14 + 252, y, 16, 16), Rect(74, 72, 16, 16));
        set2DSprite.from(0x1b16e4)(0, texture2, Rect(n14 + 275, y, 16, 16), Rect(90, 72, 16, 16));
        set2DSprite.from(0x1b1730)(0, texture2, Rect(n14 + 252, y + 22, 16, 16), Rect(74, 88, 16, 16));
        set2DSprite.from(0x1b177c)(0, texture2, Rect(n14 + 275, y + 22, 16, 16), Rect(90, 88, 16, 16));
        int hurtShake = y - btActStatus().hurtShake + 106;
        set2DSprite3.from(0x1b17e0)(0, texture, Rect(24, 396, 42, 29), Rect(120, 55, 42, 29), hurtShake & 255);
        set2DSprite3.from(0x1b1834)(0, texture, Rect(69, 392, 43, 16), Rect(162, 55, 43, 16), hurtShake & 255);
        Pointer<CDngStatusData> dunStatus6 = w.dunStatus;
        int chara6 = dunStatus6->chara;
        int x3 = 0;
        int y3 = 0;
        int weaponId = dunStatus6->charaWeapons[chara6].weapons[dunStatus6->weaponSlots[chara6]].weaponId;
        int charaWeapons = defWeapon[chara6];
        if (weaponId == charaWeapons + 1)
            y3 = 32;
        if (weaponId == charaWeapons)
        {
            x3 = 32;
            y3 = 32;
        }
        set2DSprite3.from(0x1b18e8)(0, texture, Rect(29, 388, 32, 32), Rect(x3, y3, 32, 32), hurtShake & 255);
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
        int x = fptosi((80.0f + vector->x) / 160.0f);
        int z = fptosi((80.0f + vector->z) / 160.0f);
        Pointer<DngMap> nowDngMap = world().nowDngMap;
        int part = nowDngMap->cells[x + z * 20].part;
        if (part == -1)
            return 0;
        if (!nowDngMap->parts[part].hasHealZone)
            return 0;
        sceVu0CopyVector(vector2, AddressOf(nowDngMap, parts[part].healZonePos));
        vector2->x += 160.0f * Float(x);
        vector2->z += 160.0f * Float(z);
        sceVu0CopyVector(vector3, vector2);
        sceVu0CopyVector(vector4, vector2);
        vector3->x -= nowDngMap->parts[part].healZoneWidth / 2.0f;
        vector3->z -= nowDngMap->parts[part].healZoneDepth / 2.0f;
        vector4->x += nowDngMap->parts[part].healZoneWidth / 2.0f;
        vector4->z += nowDngMap->parts[part].healZoneDepth / 2.0f;
        Float x2 = vector->x;
        if (x2 >= vector3->x && x2 <= vector4->x)
        {
            Float z2 = vector->z;
            if (z2 >= vector3->z && z2 < vector4->z && vector->y < vector2->y)
            {
                btActStatus().inHealZone = 1;
                return 1;
            }
        }
        return 0;
    }

    // void ValuePrint(int, int, int, int, unsigned char): a number drawn with the status font, digit by digit.
    DC_FUNCTION(0x1b0060, "ValuePrint__FiiiiUc", int, ValuePrint, (int a0, int y, int a2, int a3, int alpha))
    {
        int x = a0;
        int i = a2;
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29b540 /* "stayframe" */, -1);
        int y2 = a3 * 12 + 176;
        int flag = 0;
        int n = i / 100;
        if (n > 0)
        {
            set2DSprite3(0, texture, Rect(x, y, 12, 12), Rect(n * 12, y2, 12, 12), alpha);
            int n2 = n * 5;
            i -= n2 * 20;
            x += 12;
            flag = 1;
        }
        int n2 = i / 10;
        set2DSprite3(0, texture, Rect(x, y, 12, 12), Rect(n2 * 12, y2, 12, 12), alpha);
        int n3 = i % 10;
        set2DSprite3(0, texture, Rect(x + 12, y, 12, 12), Rect(n3 * 12, y2, 12, 12), alpha);
        return flag + 2;
    }

    // CSHOT_FIREBAR::Draw(): it calls CTextureManager::ReloadTexture, fptosi, set3DCellModel.
    DC_FUNCTION(0x1af1e0, "Draw__13CSHOT_FIREBARFv", void, CSHOT_FIREBAR_Draw, (Pointer<CSHOT_FIREBAR> self))
    {
        int flag = 0;
        int n;
        int flag2;
        for (int i = 0; turn(i < 24); i++)
        {
            if (self->state[i] != -1)
            {
                if (!flag)
                {
                    CTextureManager_ReloadTexture(TexManager, 0, 70);
                    flag = 1;
                }
                int kind = self->kind[i];
                switch (kind)
                {
                case 2:
                    n = 1;
                    flag2 = 0;
                    break;
                case 3:
                    n = 0;
                    flag2 = 0;
                    break;
                case 4:
                    n = 2;
                    flag2 = 1;
                    break;
                default:
                    flag2 = 1;
                    if (kind != 1)
                        n = 0;
                    else
                        n = 1;
                    break;
                }
                int alpha = fptosi(self->fade[i]) & 255;
                set3DCellModel2(AddressOf(self, pos[i]), 0x29b530 /* "c05w_h" */, self->turn[i], n << 7, flag2 << 7, 128, 128, alpha);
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
        Pointer<GsAlphaFields> gsAlphaFields(frame + 0xf0);
        Pointer<GsZbufFields> gsZbufFields(frame + 0xf8);
        Pointer<uint8_t> gsZbufReg(frame + 0xf8);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29b538 /* "d00e01" */, -1);
        gsAlphaFields.as<GsAlphaReg>()->value = *mgAlpha;
        gsAlphaFields->blend &= -4;
        gsAlphaFields->blend = (gsAlphaFields->blend & -13) | 8;
        gsAlphaFields->blend &= -49;
        gsAlphaFields->blend = (gsAlphaFields->blend & -193) | 64;
        MGSetGsALPHA(gsAlphaFields);
        gsZbufFields.as<GsZbufReg>()->value = *mgZBuffer;
        gsZbufFields->mask = (gsZbufFields->mask & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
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
                Float x = WaterWaveLing[i].pos.x;
                Float x2 = x - size;
                vector->x = x2;
                Float y = WaterWaveLing[i].pos.y;
                vector->y = y;
                Float z = WaterWaveLing[i].pos.z;
                Float z2 = z - size;
                vector->z = z2;
                Float x3 = size + x;
                vector2->x = x3;
                vector2->y = y;
                vector2->z = z2;
                vector3->x = x2;
                vector3->y = y;
                Float z3 = size + z;
                vector3->z = z3;
                vector4->x = x3;
                vector4->y = y;
                vector4->z = z3;
                int flag = 1;
                for (int corner = 0; turn(corner < 4); corner++)
                {
                    drawWaterLingFrame->corners[corner].w = 1.0f;
                    if (!MGRotTransPers(AddressOf(drawWaterLingFrame, screenCorners[corner]), vector + corner, 0))
                        flag = 0;
                }
                if (flag)
                {
                    Float life = 2.8444445f * Float(WaterWaveLing[i].life);
                    set3DSprite2(0, texture, Rect(0, 64, 64, 64), AddressOf(drawWaterLingFrame, screenCorners[0]), AddressOf(drawWaterLingFrame, screenCorners[1]), AddressOf(drawWaterLingFrame, screenCorners[2]), AddressOf(drawWaterLingFrame, screenCorners[3]), fptoui(life));
                }
            }
            i++;
        }
    }

    // BtGetStatusPal(int, float, float): a leaf (no calls).
    DC_FUNCTION(0x1b03f0, "BtGetStatusPal__Fiff", int, BtGetStatusPal, (int a0, Float hpMax, Float hp))
    {
        if (hp <= 0.2f * hpMax)
        {
            if (hp <= 0.3f * hpMax && hp > 0.15f * hpMax)
                return statusRGBColor_30.address;
            return statusRGBColor_15.address;
        }
        if (!a0)
            return statusRGBColor_life.address;
        return statusRGBColor_weapon.address;
    }

    // BtGetStatusPal2(int, float, float): a leaf (no calls).
    DC_FUNCTION(0x1b0470, "BtGetStatusPal2__Fiff", int, BtGetStatusPal2, (int a0, Float hpMax, Float hp))
    {
        if (hp <= 0.2f * hpMax)
        {
            if (hp <= 0.3f * hpMax && hp > 0.15f * hpMax)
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
    DC_FUNCTION(0x1b1ef0, "setItemToReserved__FPciiPcii", void, setItemToReserved, (Pointer<char> name, int x, int y, Pointer<char> name2, int slotPos, int slotPos2))
    {
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, name, -1);
        Pointer<CTexture> texture2 = CTextureManager_GetTexture2(TexManager, name2, -1);
        int tex = uint32_t(texture->tex0) & 16383;
        int tex2 = uint32_t(texture2->tex0) & 16383;
        int tex3 = int(texture->tex0 >> 14) & 63;
        int tex4 = int(texture2->tex0 >> 14) & 63;
        MoveImageTest(0, tex, tex3, 19, Rect(x, y, 32, 32), tex2, tex4, 19, slotPos, slotPos2, 0);
    }
}
