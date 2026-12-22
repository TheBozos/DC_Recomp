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

    // void DrawWepDamageDraw(RECT rect, WEAPON_HAVE *weapon, int alpha): rect by pointer in a0. s5 the weapon, s4
    // the alpha, s0/s3 x and y, s6 the whp then sp + 0xD4, s7 &rect.y, s8 the display attack, s1 the max exp,
    // s2 the exp (at most the max, at least 0).
    DC_FUNCTION(0x1f8d30, "DrawWepDamageDraw__F4RECTP11WEAPON_HAVEi", void, DrawWepDamageDraw, (Pointer<ScreenRect> rect, Pointer<WeaponHave> weapon, int alpha))
    {
        Frame<0x180> frame;
        Pointer<uint32_t> values(frame + 0xb0);
        Pointer<SpriteRgba> spriteRgba(frame + 0xc0);
        Pointer<SpriteRgba> spriteRgba2(frame + 0xc4);
        Pointer<SpriteRgba> spriteRgba3(frame + 0xc8);
        Pointer<SpriteRgba> spriteRgba4(frame + 0xcc);
        Pointer<ScreenRect> screenRect(frame + 0xd0);
        World &w = world();
        Float y4 = asFloat(rect->y);
        Float width = asFloat(rect->width);
        Float height = asFloat(rect->height);
        values[0] = rect->x;
        values[1] = y4.bits;
        values[2] = width.bits;
        values[3] = height.bits;
        int n = values[0];
        int n2 = values[1];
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
        DrawMenu2DSprite(w.wepStatusTexture, Rect(values[0], n2, maxWhp, 8), Rect(256, 112, 8, 8), alpha);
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
        MGFillBox(Rect(values[0] << 4, ((n2 - 1) >> 1) << 4, (maxWhp + 1) << 4, 80), 79, 79, 79, alpha & 255);
        memcpy(spriteRgba, GetGradationColorInfo2(25), 16);
        spriteRgba4->alpha = alpha;
        spriteRgba3->alpha = alpha;
        spriteRgba2->alpha = alpha;
        spriteRgba->alpha = alpha;
        DrawMenuColorGradation(Rect(values[0], n2, dispVolumeForFloat, 8), spriteRgba, spriteRgba2, spriteRgba3, spriteRgba4);
        int n5 = n2 + values[3];
        copyBytes(screenRect, 0x293020, 16);
        int n6 = n + values[2];
        DrawMenuNumber(maxWhp, n6, n5, w.wepStatusTexture, screenRect, 1, alpha);
        DrawMenu2DSprite(w.wepStatusTexture, Rect(n6 - 32, n5, 12, 11), Rect(screenRect->x + 120, screenRect->y, 12, 12), alpha);
        DrawMenuNumber(dispVolumeForFloat, n6 - 32, n5, w.wepStatusTexture, screenRect, 1, alpha);
        values[1] += 20;
        int n7 = values[1];
        DrawMenu2DSprite(w.wepStatusTexture, Rect(values[0], n7, n4, 8), Rect(256, 120, 8, 8), alpha);
        int numberKeta = GetNumberKeta(weaponMaxExp);
        int n8 = n7 + values[3];
        int n9 = values[0] + numberKeta * 24;
        DrawMenuNumber(weaponMaxExp, n9, n8, w.wepStatusTexture, screenRect, 1, alpha);
        int n10 = n9 - (numberKeta << 4);
        DrawMenu2DSprite(w.wepStatusTexture, Rect(n10, n8, 12, 11), Rect(screenRect->x + 120, screenRect->y, 12, 12), alpha);
        DrawMenuNumber(abs2, n10, n8, w.wepStatusTexture, screenRect, 1, alpha);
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
        Pointer<IntRect> intRect(frame + 0xb0);
        Pointer<IntRect> intRect2(frame + 0xc0);
        Pointer<IntRect> intRect3(frame + 0x120);
        Pointer<int> value(frame + 0x15c);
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
        DrawMenu2DSprite(w.wepStatusTexture, Rect(i, n3 + 1, 96, 31), Rect(288, n4, 96, 32), alpha);
        *intRect = {288, 136, 96, 32};
        DrawMenu2DSprite(w.wepStatusTexture, Rect(i, n3 + 27, 96, 31), intRect, alpha);
        intRect->y += 32;
        int n5 = i;
        if (wepMenu().screen == 2)
            n5 = i + 40;
        DrawMenu2DSprite(w.wepStatusTexture, Rect(n5, n3 + 53, 96, 31), Rect(288, 328, 96, 32), alpha);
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
        *intRect3 = {i, n3 + 79, 96, 31};
        int n7 = n6 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, intRect3, intRect, n7, n7, n7, alpha);
        intRect->y += 32;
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
        *intRect2 = {i, n8, 96, 31};
        for (i = 1; turn(i < 4); i++)
        {
            if (nowWeaponStatusValue & (1 << (i & 31)))
            {
                int n9 = i2 & 255;
                DrawMenu2DSprite2(w.wepStatusTexture, intRect2, intRect, n9, n9, n9, alpha);
                *Pointer<uint32_t>(n3) += 26;
            }
            intRect->y += 32;
            if (i == 2)
            {
                intRect->y += 32;
                *value = 0;
                WeaponStatusBuildUp(nowSelectWeapon, value);
                int nowWeaponAttachNum = GetNowWeaponAttachNum(nowSelectWeapon);
                if (*value > 0 && !nowWeaponAttachNum)
                    i2 += abs(fptosi(40.0f * sinf(Float(w.weaponSelectBuildFrame) / 12.0f)));
            }
        }
        int step2 = wepMenu().step;
        if (step2 != 13 && step2 != 12)
            return;
        DrawMenu2DSprite(w.btStatus2Texture, Rect(x4 + 100, y4 + 51, 96, 31), Rect(0, 128, 96, 32), 128);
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
        copyBytes(AddressOf(battleSubWeaponDmgFrame, charaItems[0]), 0x26b1d0, 16);
        *Pointer<uint64_t>(int(AddressOf(battleSubWeaponDmgFrame, charaItems[4]).address)) = noDamageItem45;
        Pointer<WeaponHave> dunStatus = w.dunStatus.as<WeaponHave>();
        int chara2 = Pointer<CDngStatusData>(dunStatus.address)->chara;
        int weaponSlots = Pointer<CDngStatusData>(chara2 + dunStatus.address)->weaponSlots[0];
        if (Pointer<WeaponHave>(dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17676)->weaponId == 268 && !CSaveData_GetGameFlag(w.saveDataPtr, 48))
            return 0;
        int statusFlags = Member(WeaponHave, statusFlags, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17914);
        if (statusFlags & 512)
            f2 *= 0.5f;
        if (statusFlags & 256)
            f2 *= 2.0f;
        int charaItems = battleSubWeaponDmgFrame->charaItems[chara2];
        int dunStatus2 = w.dunStatus.address;
        if (charaItems == Pointer<WeaponHave>(Pointer<CDngStatusData>(chara2 + dunStatus2)->weaponSlots[0] * 248 + (chara2 * 2728 + dunStatus2) + 17676)->weaponId)
            return 0;
        Float whp = Member(WeaponHave, whp, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17692);
        Float f3 = whp - ((1.5f - 0.01f * Float(w.nowWeaponHave->endurance)) * f2 + 0.1f * Float(a1));
        Member(WeaponHave, whp, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17692) = f3;
        if (f3 <= 0.0f)
        {
            int actItemSlot = CDngStatusData_CheckActItemSlot(w.dunStatus, 183);
            if (actItemSlot != -1)
            {
                DelActiveItem(actItemSlot + 1);
                Member(WeaponHave, whp, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17692) = Float(Member(WeaponHave, maxWhp, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17688));
                dngMessMan().messageId = 188;
                dngMessMan().framesLeft = 240;
                dngMessMan().altWindow = 0;
                SndSePlay(24, -1, 0);
            }
        }
        if (Member(WeaponHave, whp, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17692) <= 0.0f)
        {
            Member(WeaponHave, whp, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17692) = 0.0f;
            SndSePlay(224, -1, 0);
            int dunStatus3 = w.dunStatus.address;
            int weaponId = Pointer<WeaponHave>(Pointer<CDngStatusData>(chara2 + dunStatus3)->weaponSlots[0] * 248 + (chara2 * 2728 + dunStatus3) + 17676)->weaponId;
            int n = charaItems + 1;
            if (n == weaponId)
            {
                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(Pointer<WeaponHave>(dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17676)->weaponId);
                dngMessMan().itemValue1 = Member(WeaponHave, level, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17678);
                dngMessMan().messageId = 161;
                dngMessMan().framesLeft = 480;
                dngMessMan().altWindow = 0;
                WepDataListToHaveCopy(charaItems, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17676);
                SetWeaponAttachStatus(w.nowWeaponHave);
                w.nowWeaponHave->whp = 0.0f;
                Member(WeaponHave, whp, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17692) = 0.0f;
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
                        dngMessMan().itemName1 = GetCommonItemDataSystemMsg(Pointer<WeaponHave>(dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17676)->weaponId);
                        dngMessMan().itemValue1 = Member(WeaponHave, level, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17678);
                        dngMessMan().itemName2 = GetCommonItemDataSystemMsg(int16_t(*Pointer<uint16_t>(i)));
                        dngMessMan().itemValue2 = int16_t(*Pointer<uint16_t>(i + 2));
                        dngMessMan().messageId = 160;
                        dngMessMan().framesLeft = 480;
                        dngMessMan().altWindow = 0;
                        Pointer<WeaponHave>(dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17676)->weaponId = -1;
                        return 1;
                    }
                    if (n2 == charaItems + 1)
                    {
                        *Pointer<uint8_t>(chara2 + dunStatus3 + 17216) = i2;
                        SetWeaponAttachStatus(w.nowWeaponHave);
                        dngMessMan().itemName1 = GetCommonItemDataSystemMsg(Pointer<WeaponHave>(dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17676)->weaponId);
                        dngMessMan().itemValue1 = Member(WeaponHave, level, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17678);
                        dngMessMan().itemName2 = GetCommonItemDataSystemMsg(int16_t(*Pointer<uint16_t>(i)));
                        dngMessMan().itemValue2 = int16_t(*Pointer<uint16_t>(i + 2));
                        dngMessMan().messageId = 160;
                        dngMessMan().framesLeft = 480;
                        dngMessMan().altWindow = 0;
                        if (chara2 == 3)
                            *Pointer<uint8_t>(i + 22) = 0;
                        Pointer<WeaponHave>(dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17676)->weaponId = -1;
                        return 2;
                    }
                    i += 248;
                }
            }
        }
        Float f4 = 0.1f * Float(Member(WeaponHave, maxWhp, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17688));
        if (f4 <= whp && f4 > Member(WeaponHave, whp, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17692))
        {
            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(Pointer<WeaponHave>(dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17676)->weaponId);
            dngMessMan().itemValue1 = Member(WeaponHave, level, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17678);
            dngMessMan().messageId = 151;
            dngMessMan().framesLeft = 240;
            dngMessMan().altWindow = 0;
        }
        Float f5 = 0.05f * Float(Member(WeaponHave, maxWhp, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17688));
        if (f5 <= whp && f5 > Member(WeaponHave, whp, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17692))
        {
            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(Pointer<WeaponHave>(dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17676)->weaponId);
            dngMessMan().itemValue1 = Member(WeaponHave, level, dunStatus.address + chara2 * 2728 + weaponSlots * 248 + 17678);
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
        printf(0x29d8c8 /* "now elem = %d\n" */, a0->element, a2);
        int element = a0->element;
        if (element == 5)
            return n;
        printf(0x29d8e0 /* "now elem vol = %d\n" */, int8_t(*Pointer<uint8_t>(element + a1 + 23)));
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
