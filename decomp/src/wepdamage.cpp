// A weapon's damage panel in the menus (DrawWepDamageDraw): its frame, the exp bar (its gradation, the width the
// exp's share of 99), the attack number, the exp numbers ("now / max", their slashes) at the menu's texture. When
// the weapon's whp is at most a tenth of its max, or its exp is full, a frame counter runs twice as fast through a
// sine whose result the original throws away (abs of sin(n / 18) * 60, unused), wrapping past 1,000,000. That counter
// (a function static with its started byte) left guest RAM for the native world (world.h: wepDamageFrame). The
// weapon select dialog (DrawWeaponSelectDialog) too, its two pulses' counters native (world.h: weaponSelect...).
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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

        constexpr int16_t kTenth = -0x7f80;   // 0.1f (0x2A1870, .sdata)
        constexpr uint32_t kNumberRect = 0x293020;
    }

    // void DrawWepDamageDraw(RECT rect, WEAPON_HAVE *weapon, int alpha): rect by pointer in a0. s5 the weapon, s4
    // the alpha, s0/s3 x and y, s6 the whp then sp + 0xD4, s7 &rect.y, s8 the display attack, s1 the max exp,
    // s2 the exp (at most the max, at least 0).
    DC_FUNCTION(0x1f8d30, "DrawWepDamageDraw__F4RECTP11WEAPON_HAVEi", void, DrawWepDamageDraw, (Pointer<ScreenRect> rect, Pointer<WeaponHave> weapon, int alpha))
    {
        Frame<0x180> frame;
        World &w = world();
        int n = frame + 0xb0;
        Float y = asFloat(rect->y);
        Float width = asFloat(rect->width);
        Float height = asFloat(rect->height);
        *Pointer<uint32_t>(n) = rect->x;
        *Pointer<uint32_t>(n + 4) = y.bits;
        *Pointer<uint32_t>(n + 8) = width.bits;
        *Pointer<uint32_t>(n + 12) = height.bits;
        int n2 = *Pointer<uint32_t>(frame + 0xb0);
        int n3 = frame + 0xb4;
        int n4 = *Pointer<uint32_t>(n3);
        int maxWhp = int16_t(weapon->maxWhp);
        int dispVolumeForFloat = GetDispVolumeForFloat(asFloat(weapon->whp));
        int weaponMaxExp = GetWeaponMaxExp(weapon);
        int abs2 = int16_t(weapon->abs);
        if (weaponMaxExp < abs2)
            abs2 = weaponMaxExp;
        if (abs2 < 0)
            abs2 = 0;
        if (weaponMaxExp <= 0)
            weaponMaxExp = 99;
        int n5 = abs2 * 33;
        uint32_t n6 = n5 * 3 / weaponMaxExp;
        *Pointer<uint32_t>(frame + 0xf0) = 256;
        *Pointer<uint32_t>(frame + 0xf4) = 112;
        *Pointer<uint32_t>(frame + 0xf8) = 8;
        *Pointer<uint32_t>(frame + 0xfc) = 8;
        *Pointer<uint32_t>(frame + 0xe0) = *Pointer<uint32_t>(frame + 0xb0);
        *Pointer<uint32_t>(frame + 0xe4) = n4;
        *Pointer<uint32_t>(frame + 0xe8) = maxWhp;
        *Pointer<uint32_t>(frame + 0xec) = 8;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0xe0, frame + 0xf0, alpha);
        if (!w.wepDamageStarted)
        {
            w.wepDamageFrame = 0;
            w.wepDamageStarted = 1;
        }
        w.wepDamageFrame++;
        if (asFloat(weapon->whp) <= asFloat(*Pointer<uint32_t>(0x2a1870)) * Float(int16_t(weapon->maxWhp)) || weaponMaxExp == abs2)
        {
            abs(fptosi(60.0f * sinf(Float(w.wepDamageFrame) / 18.0f)));
            w.wepDamageFrame++;
            if (w.wepDamageFrame >= 0xf4241)
                w.wepDamageFrame = 0;
        }
        *Pointer<uint32_t>(frame + 0x100) = *Pointer<uint32_t>(frame + 0xb0) << 4;
        *Pointer<uint32_t>(frame + 0x104) = ((n4 - 1) >> 1) << 4;
        *Pointer<uint32_t>(frame + 0x108) = (maxWhp + 1) << 4;
        *Pointer<uint32_t>(frame + 0x10c) = 80;
        MGFillBox(frame + 0x100, 79, 79, 79, alpha & 255);
        memcpy(frame + 0xc0, GetGradationColorInfo2(25), 16);
        *Pointer<uint8_t>(frame + 0xcf) = alpha;
        *Pointer<uint8_t>(frame + 0xcb) = alpha;
        *Pointer<uint8_t>(frame + 0xc7) = alpha;
        *Pointer<uint8_t>(frame + 0xc3) = alpha;
        *Pointer<uint32_t>(frame + 0x110) = *Pointer<uint32_t>(frame + 0xb0);
        *Pointer<uint32_t>(frame + 0x114) = n4;
        *Pointer<uint32_t>(frame + 0x118) = dispVolumeForFloat;
        *Pointer<uint32_t>(frame + 0x11c) = 8;
        DrawMenuColorGradation(frame + 0x110, frame + 0xc0, frame + 0xc4, frame + 0xc8, frame + 0xcc);
        int n7 = n4 + *Pointer<uint32_t>(frame + 0xbc);
        *Pointer<Quad>(frame + 0xd0) = *Pointer<Quad>(kNumberRect);
        int n8 = n2 + *Pointer<uint32_t>(frame + 0xb8);
        DrawMenuNumber(maxWhp, n8, n7, w.wepStatusTexture, frame + 0xd0, 1, alpha);
        int n9 = frame + 0xd4;
        int n10 = *Pointer<uint32_t>(n9);
        *Pointer<uint32_t>(frame + 0x130) = *Pointer<uint32_t>(frame + 0xd0) + 120;
        *Pointer<uint32_t>(frame + 0x134) = n10;
        *Pointer<uint32_t>(frame + 0x138) = 12;
        *Pointer<uint32_t>(frame + 0x13c) = 12;
        *Pointer<uint32_t>(frame + 0x120) = n8 - 32;
        *Pointer<uint32_t>(frame + 0x124) = n7;
        *Pointer<uint32_t>(frame + 0x128) = 12;
        *Pointer<uint32_t>(frame + 0x12c) = 11;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x120, frame + 0x130, alpha);
        DrawMenuNumber(dispVolumeForFloat, n8 - 32, n7, w.wepStatusTexture, frame + 0xd0, 1, alpha);
        *Pointer<uint32_t>(n3) += 20;
        int n11 = *Pointer<uint32_t>(n3);
        *Pointer<uint32_t>(frame + 0x150) = 256;
        *Pointer<uint32_t>(frame + 0x154) = 120;
        *Pointer<uint32_t>(frame + 0x158) = 8;
        *Pointer<uint32_t>(frame + 0x15c) = 8;
        *Pointer<uint32_t>(frame + 0x140) = *Pointer<uint32_t>(frame + 0xb0);
        *Pointer<uint32_t>(frame + 0x144) = n11;
        *Pointer<uint32_t>(frame + 0x148) = n6;
        *Pointer<uint32_t>(frame + 0x14c) = 8;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x140, frame + 0x150, alpha);
        int numberKeta = GetNumberKeta(weaponMaxExp);
        int n12 = n11 + *Pointer<uint32_t>(frame + 0xbc);
        int n13 = *Pointer<uint32_t>(frame + 0xb0) + numberKeta * 24;
        DrawMenuNumber(weaponMaxExp, n13, n12, w.wepStatusTexture, frame + 0xd0, 1, alpha);
        int n14 = n13 - (numberKeta << 4);
        int n15 = *Pointer<uint32_t>(n9);
        *Pointer<uint32_t>(frame + 0x170) = *Pointer<uint32_t>(frame + 0xd0) + 120;
        *Pointer<uint32_t>(frame + 0x174) = n15;
        *Pointer<uint32_t>(frame + 0x178) = 12;
        *Pointer<uint32_t>(frame + 0x17c) = 12;
        *Pointer<uint32_t>(frame + 0x160) = n14;
        *Pointer<uint32_t>(frame + 0x164) = n12;
        *Pointer<uint32_t>(frame + 0x168) = 12;
        *Pointer<uint32_t>(frame + 0x16c) = 11;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x160, frame + 0x170, alpha);
        DrawMenuNumber(abs2, n14, n12, w.wepStatusTexture, frame + 0xd0, 1, alpha);
    }

    // void DrawWeaponSelectDialog(int x, int y, int alpha): the weapon picked's panel at (x, y) (shaken by 2 while
    // menuLanguage is above 0): its title (the menu's texture, its row by the menu's mode 0x1D9EA7C), the weapon's
    // line, its name line (moved 40 right on screen 2), the repair line (dimmed without repair powder, item 0xB1, or
    // at full whp; pulsing by a sine when the whp is at most a tenth or it is the character's default weapon), and
    // the status lines whose bits NowWeaponStatusValue set (the third pulsing while it can build up without
    // attachments); on modes 12 and 13 a mark (btStatus2Texture). The two pulses' frame counters (function
    // statics with their started bytes, 0 past 1,000,000) left guest RAM for the native world (world.h:
    // weaponSelectRepairFrame, weaponSelectBuildFrame).
    DC_FUNCTION(0x1fc220, "DrawWeaponSelectDialog__Fiii", void, DrawWeaponSelectDialog, (int x, int y, int alpha))
    {
        Frame<0x160> frame;
        World &w = world();
        int n = 0;
        if (w.menuLanguage > 0)
            n = 2;
        int n2 = int8_t(n);
        int i = x + n2;
        int n3 = y + n2;
        Pointer<WeaponHave> nowSelectWeapon(GetNowSelectWeapon());
        int nowItemNum = GetNowItemNum(177, w.menuItems);
        uint32_t nowWeaponStatusValue = NowWeaponStatusValue(nowSelectWeapon);
        int n4 = 104;
        if (int16_t(wepMenu().step) == 5)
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
        int n5 = frame + 0xb4;
        *Pointer<uint32_t>(frame + 0xb0) = 288;
        *Pointer<uint32_t>(frame + 0xb4) = 136;
        *Pointer<uint32_t>(frame + 0xb8) = 96;
        *Pointer<uint32_t>(frame + 0xbc) = 32;
        *Pointer<uint32_t>(frame + 0xf0) = i;
        *Pointer<uint32_t>(frame + 0xf4) = n3 + 27;
        *Pointer<uint32_t>(frame + 0xf8) = 96;
        *Pointer<uint32_t>(frame + 0xfc) = 31;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0xf0, frame + 0xb0, alpha);
        *Pointer<uint32_t>(n5) += 32;
        int n6 = i;
        if (int16_t(wepMenu().screen) == 2)
            n6 = i + 40;
        *Pointer<uint32_t>(frame + 0x110) = 288;
        *Pointer<uint32_t>(frame + 0x114) = 328;
        *Pointer<uint32_t>(frame + 0x118) = 96;
        *Pointer<uint32_t>(frame + 0x11c) = 32;
        *Pointer<uint32_t>(frame + 0x100) = n6;
        *Pointer<uint32_t>(frame + 0x104) = n3 + 53;
        *Pointer<uint32_t>(frame + 0x108) = 96;
        *Pointer<uint32_t>(frame + 0x10c) = 31;
        DrawMenu2DSprite(w.wepStatusTexture, frame + 0x100, frame + 0x110, alpha);
        int n7 = 128;
        if (nowItemNum <= 0 || asFloat(nowSelectWeapon->whp) == Float(int16_t(nowSelectWeapon->maxWhp)))
            n7 = 64;
        if (!w.weaponSelectRepairStarted)
        {
            w.weaponSelectRepairFrame = 0;
            w.weaponSelectRepairStarted = 1;
        }
        int defaultWeaponNo = GetDefaultWeaponNo(int8_t(*Pointer<uint8_t>(0x1d9ea75)));
        if ((asFloat(nowSelectWeapon->whp) <= asFloat(*Pointer<uint32_t>(0x2a1870)) * Float(int16_t(nowSelectWeapon->maxWhp)) || int16_t(nowSelectWeapon->weaponId) == defaultWeaponNo) && nowItemNum > 0)
        {
            n7 = abs(fptosi(50.0f * sinf(Float(w.weaponSelectRepairFrame) / 12.0f))) + 120;
            w.weaponSelectRepairFrame++;
            if (w.weaponSelectRepairFrame >= 0xf4241)
                w.weaponSelectRepairFrame = 0;
        }
        *Pointer<uint32_t>(frame + 0x120) = i;
        *Pointer<uint32_t>(frame + 0x124) = n3 + 79;
        *Pointer<uint32_t>(frame + 0x128) = 96;
        *Pointer<uint32_t>(frame + 0x12c) = 31;
        int n8 = n7 & 255;
        DrawMenu2DSprite2(w.wepStatusTexture, frame + 0x120, frame + 0xb0, n8, n8, n8, alpha);
        *Pointer<uint32_t>(n5) += 32;
        if (!w.weaponSelectBuildStarted)
        {
            w.weaponSelectBuildFrame = 0;
            w.weaponSelectBuildStarted = 1;
        }
        int i2 = 128;
        w.weaponSelectBuildFrame++;
        if (w.weaponSelectBuildFrame >= 0xf4241)
            w.weaponSelectBuildFrame = 0;
        int n9 = n3 + 105;
        n3 = frame + 0xc4;
        *Pointer<uint32_t>(frame + 0xc0) = i;
        *Pointer<uint32_t>(frame + 0xc4) = n9;
        *Pointer<uint32_t>(frame + 0xc8) = 96;
        *Pointer<uint32_t>(frame + 0xcc) = 31;
        for (i = 1; turn(i < 4); i++)
        {
            if (nowWeaponStatusValue & (1 << (i & 31)))
            {
                int n10 = i2 & 255;
                DrawMenu2DSprite2(w.wepStatusTexture, frame + 0xc0, frame + 0xb0, n10, n10, n10, alpha);
                *Pointer<uint32_t>(n3) += 26;
            }
            *Pointer<uint32_t>(n5) += 32;
            if (i == 2)
            {
                *Pointer<uint32_t>(n5) += 32;
                *Pointer<uint32_t>(frame + 0x15c) = 0;
                WeaponStatusBuildUp(nowSelectWeapon, frame + 0x15c);
                int nowWeaponAttachNum = GetNowWeaponAttachNum(nowSelectWeapon);
                if (int(*Pointer<uint32_t>(frame + 0x15c)) > 0 && !nowWeaponAttachNum)
                    i2 += abs(fptosi(40.0f * sinf(Float(w.weaponSelectBuildFrame) / 12.0f)));
            }
        }
        int step = int16_t(wepMenu().step);
        if (step != 13 && step != 12)
            return;
        *Pointer<uint32_t>(frame + 0x140) = 0;
        *Pointer<uint32_t>(frame + 0x144) = 128;
        *Pointer<uint32_t>(frame + 0x148) = 96;
        *Pointer<uint32_t>(frame + 0x14c) = 32;
        *Pointer<uint32_t>(frame + 0x130) = x + 100;
        *Pointer<uint32_t>(frame + 0x134) = y + 51;
        *Pointer<uint32_t>(frame + 0x138) = 96;
        *Pointer<uint32_t>(frame + 0x13c) = 31;
        DrawMenu2DSprite(w.btStatus2Texture, frame + 0x130, frame + 0x140, 128);
    }

    // int BattleSubWeaponDmg(float, int): a sub weapon's use in battle: its active item spent, its attachments, the
    // message and sound.
    DC_FUNCTION(0x1b5d90, "BattleSubWeaponDmg__Ffi", int, BattleSubWeaponDmg, (Float a0, int a1))
    {
        Frame<0x90> frame;
        World &w = world();
        Float f, whp, f2, f3, f4;
        int n, chara, weaponSlots, n2, n3, statusFlags, charaItems, dunStatus2, weaponSlots2, actItemSlot;
        int dunStatus3, n4, weaponSlots3, n5, weaponId, n6, i, i2, n7;
        uint64_t noDamageItem45;
        Pointer<CDngStatusData> dunStatus, dngStatusData;
        Pointer<WeaponHave> weaponHave;
        f = a0;
        n = frame + 0x70;
        noDamageItem45 = subWeaponCharaItems().noDamageItem45;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x26b1d0);
        *Pointer<uint64_t>(n + 16) = noDamageItem45;
        dunStatus = Pointer<CDngStatusData>(w.dunStatus);
        chara = int8_t(dunStatus->chara);
        weaponSlots = int8_t(Pointer<CDngStatusData>(chara + dunStatus.address)->weaponSlots[0]);
        n2 = chara * 2728;
        n3 = dunStatus.address + n2 + weaponSlots * 248;
        weaponHave = Pointer<WeaponHave>(n3 + 17676);
        if (int16_t(Pointer<WeaponHave>(n3 + 17676)->weaponId) == 268 && !CSaveData_GetGameFlag(w.saveDataPtr, 48))
            return 0;
        statusFlags = int16_t(weaponHave->statusFlags);
        if (statusFlags & 512)
            f *= 0.5f;
        if (statusFlags & 256)
            f *= 2.0f;
        charaItems = Pointer<BattleSubWeaponDmgFrame>(frame + 0)->charaItems[chara];
        dunStatus2 = w.dunStatus;
        weaponSlots2 = int8_t(Pointer<CDngStatusData>(chara + dunStatus2)->weaponSlots[0]);
        if (charaItems == int16_t(Pointer<WeaponHave>(weaponSlots2 * 248 + (n2 + dunStatus2) + 17676)->weaponId))
            return 0;
        whp = asFloat(weaponHave->whp);
        f2 = whp - ((1.5f - asFloat(*Pointer<uint32_t>(0x2a1c04)) * Float(int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->endurance))) * f + asFloat(*Pointer<uint32_t>(0x2a1870)) * Float(a1));
        weaponHave->whp = f2.bits;
        if (f2 <= 0.0f)
        {
            actItemSlot = CDngStatusData_CheckActItemSlot(w.dunStatus, 183);
            if (actItemSlot != -1)
            {
                DelActiveItem(actItemSlot + 1);
                weaponHave->whp = Float(int16_t(weaponHave->maxWhp)).bits;
                dngMessMan().messageId = 188;
                dngMessMan().framesLeft = 240;
                dngMessMan().altWindow = 0;
                SndSePlay(24, -1, 0);
            }
        }
        if (asFloat(weaponHave->whp) <= 0.0f)
        {
            weaponHave->whp = 0;
            SndSePlay(224, -1, 0);
            dunStatus3 = w.dunStatus;
            dngStatusData = Pointer<CDngStatusData>(chara + dunStatus3);
            n4 = dngStatusData.address + 17216;
            weaponSlots3 = int8_t(dngStatusData->weaponSlots[0]);
            n5 = n2 + dunStatus3;
            weaponId = int16_t(Pointer<WeaponHave>(weaponSlots3 * 248 + n5 + 17676)->weaponId);
            n6 = charaItems + 1;
            if (n6 == weaponId)
            {
                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(int16_t(weaponHave->weaponId));
                dngMessMan().itemValue1 = int16_t(weaponHave->level);
                dngMessMan().messageId = 161;
                dngMessMan().framesLeft = 480;
                dngMessMan().altWindow = 0;
                WepDataListToHaveCopy(charaItems, weaponHave);
                SetWeaponAttachStatus(w.nowWeaponHave);
                Pointer<WeaponHave>(w.nowWeaponHave)->whp = 0;
                weaponHave->whp = 0;
                return 1;
            }
            if (n6 != int16_t(weaponId))
            {
                i = n5 + 17676;
                i2 = 0;
                for (;;)
                {
                    if (i2 >= 10)
                        goto L1;
                    loopTurned();
                    n7 = int16_t(*Pointer<uint16_t>(i));
                    if (n7 == charaItems)
                        goto L2;
                    if (n7 == charaItems + 1)
                        break;
                    i += 248;
                    i2++;
                }
                *Pointer<uint8_t>(n4) = i2;
                SetWeaponAttachStatus(w.nowWeaponHave);
                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(int16_t(weaponHave->weaponId));
                dngMessMan().itemValue1 = int16_t(weaponHave->level);
                dngMessMan().itemName2 = GetCommonItemDataSystemMsg(int16_t(*Pointer<uint16_t>(i)));
                dngMessMan().itemValue2 = int16_t(*Pointer<uint16_t>(i + 2));
                dngMessMan().messageId = 160;
                dngMessMan().framesLeft = 480;
                dngMessMan().altWindow = 0;
                if (chara == 3)
                    *Pointer<uint8_t>(i + 22) = 0;
                weaponHave->weaponId = 65535;
                return 2;
            L2:
                *Pointer<uint8_t>(n4) = i2;
                SetWeaponAttachStatus(w.nowWeaponHave);
                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(int16_t(weaponHave->weaponId));
                dngMessMan().itemValue1 = int16_t(weaponHave->level);
                dngMessMan().itemName2 = GetCommonItemDataSystemMsg(int16_t(*Pointer<uint16_t>(i)));
                dngMessMan().itemValue2 = int16_t(*Pointer<uint16_t>(i + 2));
                dngMessMan().messageId = 160;
                dngMessMan().framesLeft = 480;
                dngMessMan().altWindow = 0;
                weaponHave->weaponId = 65535;
                return 1;
            }
        }
    L1:
        f3 = asFloat(*Pointer<uint32_t>(0x2a1870)) * Float(int16_t(weaponHave->maxWhp));
        if (f3 <= whp && f3 > asFloat(weaponHave->whp))
        {
            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(int16_t(weaponHave->weaponId));
            dngMessMan().itemValue1 = int16_t(weaponHave->level);
            dngMessMan().messageId = 151;
            dngMessMan().framesLeft = 240;
            dngMessMan().altWindow = 0;
        }
        f4 = asFloat(*Pointer<uint32_t>(0x2a1cb0)) * Float(int16_t(weaponHave->maxWhp));
        if (f4 <= whp && f4 > asFloat(weaponHave->whp))
        {
            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(int16_t(weaponHave->weaponId));
            dngMessMan().itemValue1 = int16_t(weaponHave->level);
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
        if (int8_t(a0->element) == a2)
        {
            if (EnableWeaponElemNone(int16_t(a0->weaponId)))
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
        printf(int(0x29d8c8), int(int8_t(a0->element)), a2);
        int element = int8_t(a0->element);
        if (element == 5)
            return n;
        printf(int(0x29d8e0), int(int8_t(*Pointer<uint8_t>(element + a1 + 23))));
        return n;
    }

    // CDngMessageMan::SetSteevMes(int): a leaf (no calls).
    DC_FUNCTION(0x1b5d40, "SetSteevMes__14CDngMessageManFi", void, CDngMessageMan_SetSteevMes, (Pointer<CDngMessageMan> self, int a1))
    {
        if (int(self->framesLeft) > 0)
            return;
        self->messageId = a1 + self->steevMesIndex;
        self->framesLeft = 240;
        self->altWindow = 1;
        self->steevMesIndex++;
        if (int(self->steevMesIndex) < 10)
            return;
        self->steevMesIndex = 0;
    }
}
