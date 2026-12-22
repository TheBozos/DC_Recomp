// A weapon's damage panel in the menus (DrawWepDamageDraw): its frame, the exp bar (its gradation, the width the
// exp's share of 99), the attack number, the exp numbers ("now / max", their slashes) at the menu's texture. When
// the weapon's whp is at most a tenth of its max, or its exp is full, a frame counter runs twice as fast through a
// sine whose result the original throws away (abs of sin(n / 18) * 60, unused), wrapping past 1,000,000. That counter
// (a function static with its started byte) left guest RAM for the native world (world.h: wepDamageFrame). The
// weapon select dialog (DrawWeaponSelectDialog) too, its two pulses' counters native (world.h: weaponSelect...).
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

    namespace
    {
   // 0.1f (0x2A1870, .sdata)
        constexpr uint32_t kNumberRect = 0x293020;
    }

    // void DrawWepDamageDraw(RECT rect, WEAPON_HAVE *weapon, int alpha): rect by pointer in a0. s5 the weapon, s4
    // the alpha, s0/s3 x and y, s6 the whp then sp + 0xD4, s7 &rect.y, s8 the display attack, s1 the max exp,
    // s2 the exp (at most the max, at least 0).
    DC_FUNCTION(0x1f8d30, "DrawWepDamageDraw__F4RECTP11WEAPON_HAVEi", void, DrawWepDamageDraw, (Pointer<ScreenRect> rect, Pointer<WeaponHave> weapon, int alpha))
    {
        Frame<0x180> frame;
        World &w = world();
        Float y4 = asFloat(rect->y);
        Float width = asFloat(rect->width);
        Float height = asFloat(rect->height);
        *Pointer<uint32_t>(frame + 0xb0) = rect->x;
        *Pointer<uint32_t>(frame + 0xb0 + 4) = y4.bits;
        *Pointer<uint32_t>(frame + 0xb0 + 8) = width.bits;
        *Pointer<uint32_t>(frame + 0xb0 + 12) = height.bits;
        int n = *Pointer<uint32_t>(frame + 0xb0);
        int n2 = *Pointer<uint32_t>(frame + 0xb4);
        int maxWhp = weapon->maxWhp;
        int dispVolumeForFloat = GetDispVolumeForFloat(weapon->whp);
        int weaponMaxExp = GetWeaponMaxExp(weapon);
        int abs2 = weapon->abs;
        if (weaponMaxExp < abs2)
            abs2 = weaponMaxExp;
        if (abs2 < 0)
            abs2 = 0;
        if (weaponMaxExp <= 0)
            weaponMaxExp = 99;
        int n3 = abs2 * 33;
        uint32_t n4 = n3 * 3 / weaponMaxExp;
        *Pointer<uint32_t>(frame + 0xf0) = 256;
        *Pointer<uint32_t>(frame + 0xf4) = 112;
        *Pointer<uint32_t>(frame + 0xf8) = 8;
        *Pointer<uint32_t>(frame + 0xfc) = 8;
        *Pointer<uint32_t>(frame + 0xe0) = *Pointer<uint32_t>(frame + 0xb0);
        *Pointer<uint32_t>(frame + 0xe4) = n2;
        *Pointer<uint32_t>(frame + 0xe8) = maxWhp;
        *Pointer<uint32_t>(frame + 0xec) = 8;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0xe0, frame + 0xf0, alpha);
        if (!w.wepDamageStarted)
        {
            w.wepDamageFrame = 0;
            w.wepDamageStarted = 1;
        }
        w.wepDamageFrame++;
        if (weapon->whp <= 0.1f * Float(weapon->maxWhp) || weaponMaxExp == abs2)
        {
            abs(fptosi(60.0f * sinf(Float(w.wepDamageFrame) / 18.0f)));
            w.wepDamageFrame++;
            if (w.wepDamageFrame >= 0xf4241)
                w.wepDamageFrame = 0;
        }
        *Pointer<uint32_t>(frame + 0x100) = *Pointer<uint32_t>(frame + 0xb0) << 4;
        *Pointer<uint32_t>(frame + 0x104) = ((n2 - 1) >> 1) << 4;
        *Pointer<uint32_t>(frame + 0x108) = (maxWhp + 1) << 4;
        *Pointer<uint32_t>(frame + 0x10c) = 80;
        MGFillBox(frame + 0x100, 79, 79, 79, alpha & 255);
        memcpy(frame + 0xc0, GetGradationColorInfo2(25), 16);
        *Pointer<uint8_t>(frame + 0xcf) = alpha;
        *Pointer<uint8_t>(frame + 0xcb) = alpha;
        *Pointer<uint8_t>(frame + 0xc7) = alpha;
        *Pointer<uint8_t>(frame + 0xc3) = alpha;
        *Pointer<uint32_t>(frame + 0x110) = *Pointer<uint32_t>(frame + 0xb0);
        *Pointer<uint32_t>(frame + 0x114) = n2;
        *Pointer<uint32_t>(frame + 0x118) = dispVolumeForFloat;
        *Pointer<uint32_t>(frame + 0x11c) = 8;
        DrawMenuColorGradation(frame + 0x110, frame + 0xc0, frame + 0xc4, frame + 0xc8, frame + 0xcc);
        int n5 = n2 + *Pointer<uint32_t>(frame + 0xbc);
        *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(kNumberRect);
        int n6 = n + *Pointer<uint32_t>(frame + 0xb8);
        DrawMenuNumber(maxWhp, n6, n5, w.wepStatusTexture, frame + 0xd0, 1, alpha);
        *Pointer<uint32_t>(frame + 0x130) = *Pointer<uint32_t>(frame + 0xd0) + 120;
        *Pointer<uint32_t>(frame + 0x134) = *Pointer<uint32_t>(frame + 0xd4);
        *Pointer<uint32_t>(frame + 0x138) = 12;
        *Pointer<uint32_t>(frame + 0x13c) = 12;
        *Pointer<uint32_t>(frame + 0x120) = n6 - 32;
        *Pointer<uint32_t>(frame + 0x124) = n5;
        *Pointer<uint32_t>(frame + 0x128) = 12;
        *Pointer<uint32_t>(frame + 0x12c) = 11;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x120, frame + 0x130, alpha);
        DrawMenuNumber(dispVolumeForFloat, n6 - 32, n5, w.wepStatusTexture, frame + 0xd0, 1, alpha);
        *Pointer<uint32_t>(frame + 0xb4) += 20;
        int n7 = *Pointer<uint32_t>(frame + 0xb4);
        *Pointer<uint32_t>(frame + 0x150) = 256;
        *Pointer<uint32_t>(frame + 0x154) = 120;
        *Pointer<uint32_t>(frame + 0x158) = 8;
        *Pointer<uint32_t>(frame + 0x15c) = 8;
        *Pointer<uint32_t>(frame + 0x140) = *Pointer<uint32_t>(frame + 0xb0);
        *Pointer<uint32_t>(frame + 0x144) = n7;
        *Pointer<uint32_t>(frame + 0x148) = n4;
        *Pointer<uint32_t>(frame + 0x14c) = 8;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x140, frame + 0x150, alpha);
        int numberKeta = GetNumberKeta(weaponMaxExp);
        int n8 = n7 + *Pointer<uint32_t>(frame + 0xbc);
        int n9 = *Pointer<uint32_t>(frame + 0xb0) + numberKeta * 24;
        DrawMenuNumber(weaponMaxExp, n9, n8, w.wepStatusTexture, frame + 0xd0, 1, alpha);
        int n10 = n9 - (numberKeta << 4);
        *Pointer<uint32_t>(frame + 0x170) = *Pointer<uint32_t>(frame + 0xd0) + 120;
        *Pointer<uint32_t>(frame + 0x174) = *Pointer<uint32_t>(frame + 0xd4);
        *Pointer<uint32_t>(frame + 0x178) = 12;
        *Pointer<uint32_t>(frame + 0x17c) = 12;
        *Pointer<uint32_t>(frame + 0x160) = n10;
        *Pointer<uint32_t>(frame + 0x164) = n8;
        *Pointer<uint32_t>(frame + 0x168) = 12;
        *Pointer<uint32_t>(frame + 0x16c) = 11;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x160, frame + 0x170, alpha);
        DrawMenuNumber(abs2, n10, n8, w.wepStatusTexture, frame + 0xd0, 1, alpha);
    }

    // void DrawWeaponSelectDialog(int x, int y, int alpha): the weapon picked's panel at (x, y) (shaken by 2 while
    // menuLanguage is above 0): its title (the menu's texture, its row by the menu's mode 0x1D9EA7C), the weapon's
    // line, its name line (moved 40 right on screen 2), the repair line (dimmed without repair powder, item 0xB1, or
    // at full whp; pulsing by a sine when the whp is at most a tenth or it is the character's default weapon), and
    // the status lines whose bits NowWeaponStatusValue set (the third pulsing while it can build up without
    // attachments); on modes 12 and 13 a mark (btStatus2Texture). The two pulses' frame counters (function
    // statics with their started bytes, 0 past 1,000,000) left guest RAM for the native world (world.h:
    // weaponSelectRepairFrame, weaponSelectBuildFrame).
    DC_FUNCTION(0x1fc220, "DrawWeaponSelectDialog__Fiii", void, DrawWeaponSelectDialog, (int x4, int y4, int alpha))
    {
        Frame<0x160> frame;
        World &w = world();
        int n = 0;
        if (w.menuLanguage > 0)
            n = 2;
        int n2 = int8_t(n);
        int i = x4 + n2;
        int n3 = y4 + n2;
        Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
        int nowItemNum = GetNowItemNum(177, w.menuItems);
        uint32_t nowWeaponStatusValue = NowWeaponStatusValue(nowSelectWeapon);
        int n4 = 104;
        if (wepMenu().step == 5)
            n4 = 264;
        *Pointer<uint32_t>(frame + 0xe0) = 288;
        *Pointer<uint32_t>(frame + 0xe4) = n4;
        *Pointer<uint32_t>(frame + 0xe8) = 96;
        *Pointer<uint32_t>(frame + 0xec) = 32;
        *Pointer<uint32_t>(frame + 0xd0) = i;
        *Pointer<uint32_t>(frame + 0xd4) = n3 + 1;
        *Pointer<uint32_t>(frame + 0xd8) = 96;
        *Pointer<uint32_t>(frame + 0xdc) = 31;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0xd0, frame + 0xe0, alpha);
        *Pointer<uint32_t>(frame + 0xb0) = 288;
        *Pointer<uint32_t>(frame + 0xb4) = 136;
        *Pointer<uint32_t>(frame + 0xb8) = 96;
        *Pointer<uint32_t>(frame + 0xbc) = 32;
        *Pointer<uint32_t>(frame + 0xf0) = i;
        *Pointer<uint32_t>(frame + 0xf4) = n3 + 27;
        *Pointer<uint32_t>(frame + 0xf8) = 96;
        *Pointer<uint32_t>(frame + 0xfc) = 31;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0xf0, frame + 0xb0, alpha);
        *Pointer<uint32_t>(frame + 0xb4) += 32;
        int n5 = i;
        if (wepMenu().screen == 2)
            n5 = i + 40;
        *Pointer<uint32_t>(frame + 0x110) = 288;
        *Pointer<uint32_t>(frame + 0x114) = 328;
        *Pointer<uint32_t>(frame + 0x118) = 96;
        *Pointer<uint32_t>(frame + 0x11c) = 32;
        *Pointer<uint32_t>(frame + 0x100) = n5;
        *Pointer<uint32_t>(frame + 0x104) = n3 + 53;
        *Pointer<uint32_t>(frame + 0x108) = 96;
        *Pointer<uint32_t>(frame + 0x10c) = 31;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x100, frame + 0x110, alpha);
        int n6 = 128;
        if (nowItemNum <= 0 || nowSelectWeapon->whp == Float(nowSelectWeapon->maxWhp))
            n6 = 64;
        if (!w.weaponSelectRepairStarted)
        {
            w.weaponSelectRepairFrame = 0;
            w.weaponSelectRepairStarted = 1;
        }
        int defaultWeaponNo = GetDefaultWeaponNo(g_WepMenu->character);
        if ((nowSelectWeapon->whp <= 0.1f * Float(nowSelectWeapon->maxWhp) || nowSelectWeapon->weaponId == defaultWeaponNo) && nowItemNum > 0)
        {
            n6 = abs(fptosi(50.0f * sinf(Float(w.weaponSelectRepairFrame) / 12.0f))) + 120;
            w.weaponSelectRepairFrame++;
            if (w.weaponSelectRepairFrame >= 0xf4241)
                w.weaponSelectRepairFrame = 0;
        }
        *Pointer<uint32_t>(frame + 0x120) = i;
        *Pointer<uint32_t>(frame + 0x124) = n3 + 79;
        *Pointer<uint32_t>(frame + 0x128) = 96;
        *Pointer<uint32_t>(frame + 0x12c) = 31;
        int n7 = n6 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, frame + 0x120, frame + 0xb0, n7, n7, n7, alpha);
        *Pointer<uint32_t>(frame + 0xb4) += 32;
        if (!w.weaponSelectBuildStarted)
        {
            w.weaponSelectBuildFrame = 0;
            w.weaponSelectBuildStarted = 1;
        }
        int i2 = 128;
        w.weaponSelectBuildFrame++;
        if (w.weaponSelectBuildFrame >= 0xf4241)
            w.weaponSelectBuildFrame = 0;
        int n8 = n3 + 105;
        n3 = frame + 0xc4;
        *Pointer<uint32_t>(frame + 0xc0) = i;
        *Pointer<uint32_t>(frame + 0xc4) = n8;
        *Pointer<uint32_t>(frame + 0xc8) = 96;
        *Pointer<uint32_t>(frame + 0xcc) = 31;
        for (i = 1; turn(i < 4); i++)
        {
            if (nowWeaponStatusValue & (1 << (i & 31)))
            {
                int n9 = i2 & 255;
                DrawMenu2DSprite2(w.wepStatusTexture, frame + 0xc0, frame + 0xb0, n9, n9, n9, alpha);
                *Pointer<uint32_t>(n3) += 26;
            }
            *Pointer<uint32_t>(frame + 0xb4) += 32;
            if (i == 2)
            {
                *Pointer<uint32_t>(frame + 0xb4) += 32;
                *Pointer<uint32_t>(frame + 0x15c) = 0;
                WeaponStatusBuildUp(nowSelectWeapon, frame + 0x15c);
                int nowWeaponAttachNum = GetNowWeaponAttachNum(nowSelectWeapon);
                if (int(*Pointer<uint32_t>(frame + 0x15c)) > 0 && !nowWeaponAttachNum)
                    i2 += abs(fptosi(40.0f * sinf(Float(w.weaponSelectBuildFrame) / 12.0f)));
            }
        }
        int step2 = wepMenu().step;
        if (step2 != 13 && step2 != 12)
            return;
        *Pointer<uint32_t>(frame + 0x140) = 0;
        *Pointer<uint32_t>(frame + 0x144) = 128;
        *Pointer<uint32_t>(frame + 0x148) = 96;
        *Pointer<uint32_t>(frame + 0x14c) = 32;
        *Pointer<uint32_t>(frame + 0x130) = x4 + 100;
        *Pointer<uint32_t>(frame + 0x134) = y4 + 51;
        *Pointer<uint32_t>(frame + 0x138) = 96;
        *Pointer<uint32_t>(frame + 0x13c) = 31;
        DrawMenu2DSprite(w.btStatus2Texture, frame + 0x130, frame + 0x140, 128);
    }

    // int BattleSubWeaponDmg(float, int): a sub weapon's use in battle: its active item spent, its attachments, the
    // message and sound.
    DC_FUNCTION(0x1b5d90, "BattleSubWeaponDmg__Ffi", int, BattleSubWeaponDmg, (Float a0, int a1))
    {
        Frame<0x90> frame;
        Pointer<BattleSubWeaponDmgFrame> battleSubWeaponDmgFrame(frame + 0x0);
        World &w = world();
        Float f2 = a0;
        uint64_t noDamageItem45 = subWeaponCharaItems().noDamageItem45;
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x26b1d0);
        *Pointer<uint64_t>(frame + 0x70 + 16) = noDamageItem45;
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int chara2 = dunStatus->chara;
        int weaponSlots = Pointer<CDngStatusData>(chara2 + dunStatus.address)->weaponSlots[0];
        if (dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId == 268 && !CSaveData_GetGameFlag(w.saveDataPtr, 48))
            return 0;
        int statusFlags = dunStatus->charaWeapons[chara2].weapons[weaponSlots].statusFlags;
        if (statusFlags & 512)
            f2 *= 0.5f;
        if (statusFlags & 256)
            f2 *= 2.0f;
        int charaItems = battleSubWeaponDmgFrame->charaItems[chara2];
        int dunStatus2 = w.dunStatus.address;
        if (charaItems == Pointer<WeaponHave>(Pointer<CDngStatusData>(chara2 + dunStatus2)->weaponSlots[0] * 248 + (chara2 * 2728 + dunStatus2) + 17676)->weaponId)
            return 0;
        Float whp = dunStatus->charaWeapons[chara2].weapons[weaponSlots].whp;
        Float f3 = whp - ((1.5f - 0.01f * Float(w.nowWeaponHave->endurance)) * f2 + 0.1f * Float(a1));
        dunStatus->charaWeapons[chara2].weapons[weaponSlots].whp = f3;
        if (f3 <= 0.0f)
        {
            int actItemSlot = CDngStatusData_CheckActItemSlot(w.dunStatus, 183);
            if (actItemSlot != -1)
            {
                DelActiveItem(actItemSlot + 1);
                dunStatus->charaWeapons[chara2].weapons[weaponSlots].whp = Float(dunStatus->charaWeapons[chara2].weapons[weaponSlots].maxWhp);
                dngMessMan().messageId = 188;
                dngMessMan().framesLeft = 240;
                dngMessMan().altWindow = 0;
                SndSePlay(24, -1, 0);
            }
        }
        if (dunStatus->charaWeapons[chara2].weapons[weaponSlots].whp <= 0.0f)
        {
            dunStatus->charaWeapons[chara2].weapons[weaponSlots].whp = 0.0f;
            SndSePlay(224, -1, 0);
            int dunStatus3 = w.dunStatus.address;
            int weaponId = Pointer<WeaponHave>(Pointer<CDngStatusData>(chara2 + dunStatus3)->weaponSlots[0] * 248 + (chara2 * 2728 + dunStatus3) + 17676)->weaponId;
            int n = charaItems + 1;
            if (n == weaponId)
            {
                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId);
                dngMessMan().itemValue1 = dunStatus->charaWeapons[chara2].weapons[weaponSlots].level;
                dngMessMan().messageId = 161;
                dngMessMan().framesLeft = 480;
                dngMessMan().altWindow = 0;
                WepDataListToHaveCopy(charaItems, AddressOf(dunStatus, charaWeapons[chara2].weapons[weaponSlots]));
                SetWeaponAttachStatus(w.nowWeaponHave);
                w.nowWeaponHave->whp = 0.0f;
                dunStatus->charaWeapons[chara2].weapons[weaponSlots].whp = 0.0f;
                return 1;
            }
            if (n != int16_t(weaponId))
            {
                int i = chara2 * 2728 + dunStatus3 + 17676;
                for (int i2 = 0; turn(i2 < 10); i2++)
                {
                    int n2 = int16_t(*Pointer<uint16_t>(i));
                    if (n2 == charaItems)
                    {
                        *Pointer<uint8_t>(chara2 + dunStatus3 + 17216) = i2;
                        SetWeaponAttachStatus(w.nowWeaponHave);
                        dngMessMan().itemName1 = GetCommonItemDataSystemMsg(dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId);
                        dngMessMan().itemValue1 = dunStatus->charaWeapons[chara2].weapons[weaponSlots].level;
                        dngMessMan().itemName2 = GetCommonItemDataSystemMsg(int16_t(*Pointer<uint16_t>(i)));
                        dngMessMan().itemValue2 = int16_t(*Pointer<uint16_t>(i + 2));
                        dngMessMan().messageId = 160;
                        dngMessMan().framesLeft = 480;
                        dngMessMan().altWindow = 0;
                        dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId = -1;
                        return 1;
                    }
                    if (n2 == charaItems + 1)
                    {
                        *Pointer<uint8_t>(chara2 + dunStatus3 + 17216) = i2;
                        SetWeaponAttachStatus(w.nowWeaponHave);
                        dngMessMan().itemName1 = GetCommonItemDataSystemMsg(dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId);
                        dngMessMan().itemValue1 = dunStatus->charaWeapons[chara2].weapons[weaponSlots].level;
                        dngMessMan().itemName2 = GetCommonItemDataSystemMsg(int16_t(*Pointer<uint16_t>(i)));
                        dngMessMan().itemValue2 = int16_t(*Pointer<uint16_t>(i + 2));
                        dngMessMan().messageId = 160;
                        dngMessMan().framesLeft = 480;
                        dngMessMan().altWindow = 0;
                        if (chara2 == 3)
                            *Pointer<uint8_t>(i + 22) = 0;
                        dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId = -1;
                        return 2;
                    }
                    i += 248;
                }
            }
        }
        Float f4 = 0.1f * Float(dunStatus->charaWeapons[chara2].weapons[weaponSlots].maxWhp);
        if (f4 <= whp && f4 > dunStatus->charaWeapons[chara2].weapons[weaponSlots].whp)
        {
            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId);
            dngMessMan().itemValue1 = dunStatus->charaWeapons[chara2].weapons[weaponSlots].level;
            dngMessMan().messageId = 151;
            dngMessMan().framesLeft = 240;
            dngMessMan().altWindow = 0;
        }
        Float f5 = 0.05f * Float(dunStatus->charaWeapons[chara2].weapons[weaponSlots].maxWhp);
        if (f5 <= whp && f5 > dunStatus->charaWeapons[chara2].weapons[weaponSlots].whp)
        {
            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId);
            dngMessMan().itemValue1 = dunStatus->charaWeapons[chara2].weapons[weaponSlots].level;
            dngMessMan().messageId = 152;
            dngMessMan().framesLeft = 240;
            dngMessMan().altWindow = 0;
        }
        return 0;
    }

    // WeaponMenuCheckEnableSetElem(WEAPON_HAVE *, WEAPON_HAVE *, int): it calls EnableWeaponElemNone, printf.
    DC_FUNCTION(0x1fc110, "WeaponMenuCheckEnableSetElem__FP11WEAPON_HAVEP11WEAPON_HAVEi", int, WeaponMenuCheckEnableSetElem, (Pointer<WeaponHave> a0, int a1, int a2))
    {
        int n = 0;
        if (a0->element == a2)
        {
            if (EnableWeaponElemNone(a0->weaponId))
            {
                wepMenu().step = 11;
                wepMenu().stepMessage = 9;
                n = 1;
            }
            else
                a0->element = 5;
        }
        else if (int8_t(*Pointer<uint8_t>(a2 + a1 + 23)) > 0)
            a0->element = a2;
        else
        {
            wepMenu().step = 11;
            wepMenu().stepMessage = 0;
            n = 1;
        }
        if (!a0)
            return n;
        printf(int(0x29d8c8 /* "now elem = %d\n" */), int(a0->element), a2);
        int element = a0->element;
        if (element == 5)
            return n;
        printf(int(0x29d8e0 /* "now elem vol = %d\n" */), int(int8_t(*Pointer<uint8_t>(element + a1 + 23))));
        return n;
    }

    // CDngMessageMan::SetSteevMes(int): a leaf (no calls).
    DC_FUNCTION(0x1b5d40, "SetSteevMes__14CDngMessageManFi", void, CDngMessageMan_SetSteevMes, (Pointer<CDngMessageMan> self, int a1))
    {
        if (self->framesLeft > 0)
            return;
        self->messageId = a1 + self->steevMesIndex;
        self->framesLeft = 240;
        self->altWindow = 1;
        self->steevMesIndex++;
        if (self->steevMesIndex < 10)
            return;
        self->steevMesIndex = 0;
    }
}
