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
        Pointer<SpriteRgba> spriteRgba(frame + 0xc0);
        Pointer<SpriteRgba> spriteRgba2(frame + 0xc4);
        Pointer<SpriteRgba> spriteRgba3(frame + 0xc8);
        Pointer<SpriteRgba> spriteRgba4(frame + 0xcc);
        Pointer<ScreenRect> screenRect(frame + 0xd0);
        int x = rect->x;
        int y = rect->y;
        int width = rect->width;
        int height = rect->height;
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
        uint32_t w = abs2 * 99 / weaponMaxExp;
        DrawMenu2DSprite(world().wepStatusTexture, Rect(x, y, maxWhp, 8), Rect(256, 112, 8, 8), alpha);
        if (!world().wepDamageStarted)
        {
            world().wepDamageFrame = 0;
            world().wepDamageStarted = 1;
        }
        world().wepDamageFrame++;
        if (weapon->whp <= 0.1f * Float(weapon->maxWhp) || weaponMaxExp == abs2)
        {
            abs(fptosi(60.0f * sinf(Float(world().wepDamageFrame) / 18.0f)));
            world().wepDamageFrame++;
            if (world().wepDamageFrame >= 0xf4241)
                world().wepDamageFrame = 0;
        }
        MGFillBox(Rect(x << 4, ((y - 1) >> 1) << 4, (maxWhp + 1) << 4, 80), 79, 79, 79, alpha & 255);
        memcpy(spriteRgba, GetGradationColorInfo2(25), 16);
        spriteRgba4->alpha = alpha;
        spriteRgba3->alpha = alpha;
        spriteRgba2->alpha = alpha;
        spriteRgba->alpha = alpha;
        DrawMenuColorGradation(Rect(x, y, dispVolumeForFloat, 8), spriteRgba, spriteRgba2, spriteRgba3, spriteRgba4);
        int y2 = y + height;
        *screenRect = {212, 500, 12, 13};
        int penX = x + width;
        DrawMenuNumber(maxWhp, penX, y2, world().wepStatusTexture, screenRect, 1, alpha);
        DrawMenu2DSprite(world().wepStatusTexture, Rect(penX - 32, y2, 12, 11), Rect(screenRect->x + 120, screenRect->y, 12, 12), alpha);
        DrawMenuNumber(dispVolumeForFloat, penX - 32, y2, world().wepStatusTexture, screenRect, 1, alpha);
        y += 20;
        DrawMenu2DSprite(world().wepStatusTexture, Rect(x, y, w, 8), Rect(256, 120, 8, 8), alpha);
        int numberKeta = GetNumberKeta(weaponMaxExp);
        y += height;
        penX = x + numberKeta * 24;
        DrawMenuNumber(weaponMaxExp, penX, y, world().wepStatusTexture, screenRect, 1, alpha);
        int slashX = penX - (numberKeta << 4);
        DrawMenu2DSprite(world().wepStatusTexture, Rect(slashX, y, 12, 11), Rect(screenRect->x + 120, screenRect->y, 12, 12), alpha);
        DrawMenuNumber(abs2, slashX, y, world().wepStatusTexture, screenRect, 1, alpha);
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
        Pointer<IntRect> source(frame + 0xb0);
        Pointer<IntRect> dest(frame + 0xc0);
        Pointer<IntRect> dest2(frame + 0x120);
        Pointer<int> buildUps(frame + 0x15c);
        World &w = world();
        int shade = 0;
        if (w.menuLanguage > 0)
            shade = 2;
        int x2 = x + int8_t(shade);
        Pointer<int> words(y + int8_t(shade));
        Pointer<WeaponHave> nowSelectWeapon = GetNowSelectWeapon();
        int nowItemNum = GetNowItemNum(177, w.menuItems);
        uint32_t statusValue = NowWeaponStatusValue(nowSelectWeapon);
        int y2 = 104;
        if (wepMenu().step == 5)
            y2 = 264;
        DrawMenu2DSprite(w.wepStatusTexture, Rect(x2, words.address + 1, 96, 31), Rect(288, y2, 96, 32), alpha);
        *source = {288, 136, 96, 32};
        DrawMenu2DSprite(w.wepStatusTexture, Rect(x2, words.address + 27, 96, 31), source, alpha);
        source->y += 32;
        int x3 = x2;
        if (wepMenu().screen == 2)
            x3 = x2 + 40;
        DrawMenu2DSprite(w.wepStatusTexture, Rect(x3, words.address + 53, 96, 31), Rect(288, 328, 96, 32), alpha);
        shade = 128;
        if (nowItemNum <= 0 || nowSelectWeapon->whp == Float(nowSelectWeapon->maxWhp))
            shade = 64;
        if (!w.weaponSelectRepairStarted)
        {
            w.weaponSelectRepairFrame = 0;
            w.weaponSelectRepairStarted = 1;
        }
        int defaultWeaponNo = GetDefaultWeaponNo(g_WepMenu->character);
        if ((nowSelectWeapon->whp <= 0.1f * Float(nowSelectWeapon->maxWhp) || nowSelectWeapon->weaponId == defaultWeaponNo) && nowItemNum > 0)
        {
            shade = abs(fptosi(50.0f * sinf(Float(w.weaponSelectRepairFrame) / 12.0f))) + 120;
            w.weaponSelectRepairFrame++;
            if (w.weaponSelectRepairFrame >= 0xf4241)
                w.weaponSelectRepairFrame = 0;
        }
        *dest2 = {x2, words.address + 79, 96, 31};
        shade &= 255;
        DrawMenu2DSprite2(w.wepStatusTexture, dest2, source, shade, shade, shade, alpha);
        source->y += 32;
        if (!w.weaponSelectBuildStarted)
        {
            w.weaponSelectBuildFrame = 0;
            w.weaponSelectBuildStarted = 1;
        }
        int i = 128;
        w.weaponSelectBuildFrame++;
        if (w.weaponSelectBuildFrame >= 0xf4241)
            w.weaponSelectBuildFrame = 0;
        y2 = words.address + 105;
        words = AddressOf(dest, y);
        *dest = {x2, y2, 96, 31};
        for (x2 = 1; turn(x2 < 4); x2++)
        {
            if (statusValue & (1 << (x2 & 31)))
            {
                shade = i & 255;
                DrawMenu2DSprite2(w.wepStatusTexture, dest, source, shade, shade, shade, alpha);
                *words += 26;
            }
            source->y += 32;
            if (x2 == 2)
            {
                source->y += 32;
                *buildUps = 0;
                WeaponStatusBuildUp(nowSelectWeapon, buildUps);
                int nowWeaponAttachNum = GetNowWeaponAttachNum(nowSelectWeapon);
                if (*buildUps > 0 && !nowWeaponAttachNum)
                    i += abs(fptosi(40.0f * sinf(Float(w.weaponSelectBuildFrame) / 12.0f)));
            }
        }
        int step = wepMenu().step;
        if (step != 13 && step != 12)
            return;
        DrawMenu2DSprite(w.btStatus2Texture, Rect(x + 100, y + 51, 96, 31), Rect(0, 128, 96, 32), 128);
    }

    // int BattleSubWeaponDmg(float, int): a sub weapon's use in battle: its active item spent, its attachments, the
    // message and sound.
    DC_FUNCTION(0x1b5d90, "BattleSubWeaponDmg__Ffi", int, BattleSubWeaponDmg, (Float rate, int bonus))
    {
        Frame<0x90> frame;
        Pointer<BattleSubWeaponDmgFrame> battleSubWeaponDmgFrame(frame + 0x0);
        World &w = world();
        Float damageRate = rate;
        uint64_t noDamageItem = subWeaponCharaItems().noDamageItem45;
        copyBytes(AddressOf(battleSubWeaponDmgFrame, charaItems[0]), 0x26b1d0, 16);
        *AddressOf(battleSubWeaponDmgFrame, charaItems[4]).as<uint64_t>() = noDamageItem;
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int chara = dunStatus->chara;
        int weaponSlots = dunStatus->weaponSlots[chara];
        if (dunStatus->charaWeapons[chara].weapons[weaponSlots].weaponId == 268 && !CSaveData_GetGameFlag(w.saveDataPtr, 48))
            return 0;
        int statusFlags = dunStatus->charaWeapons[chara].weapons[weaponSlots].statusFlags;
        if (statusFlags & 512)
            damageRate *= 0.5f;
        if (statusFlags & 256)
            damageRate *= 2.0f;
        int charaItems = battleSubWeaponDmgFrame->charaItems[chara];
        if (charaItems == w.dunStatus->charaWeapons[chara].weapons[w.dunStatus->weaponSlots[chara]].weaponId)
            return 0;
        Float whp = dunStatus->charaWeapons[chara].weapons[weaponSlots].whp;
        Float whp2 = whp - ((1.5f - 0.01f * Float(w.nowWeaponHave->endurance)) * damageRate + 0.1f * Float(bonus));
        dunStatus->charaWeapons[chara].weapons[weaponSlots].whp = whp2;
        if (whp2 <= 0.0f)
        {
            int actItemSlot = CDngStatusData_CheckActItemSlot(w.dunStatus, 183);
            if (actItemSlot != -1)
            {
                DelActiveItem(actItemSlot + 1);
                dunStatus->charaWeapons[chara].weapons[weaponSlots].whp = Float(dunStatus->charaWeapons[chara].weapons[weaponSlots].maxWhp);
                dngMessMan().messageId = 188;
                dngMessMan().framesLeft = 240;
                dngMessMan().altWindow = 0;
                SndSePlay(24, -1, 0);
            }
        }
        if (dunStatus->charaWeapons[chara].weapons[weaponSlots].whp <= 0.0f)
        {
            dunStatus->charaWeapons[chara].weapons[weaponSlots].whp = 0.0f;
            SndSePlay(224, -1, 0);
            Pointer<CDngStatusData> dunStatus2 = w.dunStatus;
            int weaponId = dunStatus2->charaWeapons[chara].weapons[dunStatus2->weaponSlots[chara]].weaponId;
            int weaponNo = charaItems + 1;
            if (weaponNo == weaponId)
            {
                dngMessMan().itemName1 = GetCommonItemDataSystemMsg(dunStatus->charaWeapons[chara].weapons[weaponSlots].weaponId);
                dngMessMan().itemValue1 = dunStatus->charaWeapons[chara].weapons[weaponSlots].level;
                dngMessMan().messageId = 161;
                dngMessMan().framesLeft = 480;
                dngMessMan().altWindow = 0;
                WepDataListToHaveCopy(charaItems, AddressOf(dunStatus, charaWeapons[chara].weapons[weaponSlots]));
                SetWeaponAttachStatus(w.nowWeaponHave);
                w.nowWeaponHave->whp = 0.0f;
                dunStatus->charaWeapons[chara].weapons[weaponSlots].whp = 0.0f;
                return 1;
            }
            if (weaponNo != int16_t(weaponId))
            {
                Pointer<CharaWeapons> charaWeapons = AddressOf(dunStatus2, charaWeapons[chara]);
                for (int weaponSlots2 = 0; turn(weaponSlots2 < 10); weaponSlots2++)
                {
                    weaponNo = charaWeapons->weapons[0].weaponId;
                    if (weaponNo == charaItems)
                    {
                        dunStatus2->weaponSlots[chara] = weaponSlots2;
                        SetWeaponAttachStatus(w.nowWeaponHave);
                        dngMessMan().itemName1 = GetCommonItemDataSystemMsg(dunStatus->charaWeapons[chara].weapons[weaponSlots].weaponId);
                        dngMessMan().itemValue1 = dunStatus->charaWeapons[chara].weapons[weaponSlots].level;
                        dngMessMan().itemName2 = GetCommonItemDataSystemMsg(charaWeapons->weapons[0].weaponId);
                        dngMessMan().itemValue2 = charaWeapons->weapons[0].level;
                        dngMessMan().messageId = 160;
                        dngMessMan().framesLeft = 480;
                        dngMessMan().altWindow = 0;
                        dunStatus->charaWeapons[chara].weapons[weaponSlots].weaponId = -1;
                        return 1;
                    }
                    if (weaponNo == charaItems + 1)
                    {
                        dunStatus2->weaponSlots[chara] = weaponSlots2;
                        SetWeaponAttachStatus(w.nowWeaponHave);
                        dngMessMan().itemName1 = GetCommonItemDataSystemMsg(dunStatus->charaWeapons[chara].weapons[weaponSlots].weaponId);
                        dngMessMan().itemValue1 = dunStatus->charaWeapons[chara].weapons[weaponSlots].level;
                        dngMessMan().itemName2 = GetCommonItemDataSystemMsg(charaWeapons->weapons[0].weaponId);
                        dngMessMan().itemValue2 = charaWeapons->weapons[0].level;
                        dngMessMan().messageId = 160;
                        dngMessMan().framesLeft = 480;
                        dngMessMan().altWindow = 0;
                        if (chara == 3)
                            charaWeapons->weapons[0].element = 0;
                        dunStatus->charaWeapons[chara].weapons[weaponSlots].weaponId = -1;
                        return 2;
                    }
                    charaWeapons = AddressOf(charaWeapons, weapons[1]).as<CharaWeapons>();
                }
            }
        }
        Float maxWhp = 0.1f * Float(dunStatus->charaWeapons[chara].weapons[weaponSlots].maxWhp);
        if (maxWhp <= whp && maxWhp > dunStatus->charaWeapons[chara].weapons[weaponSlots].whp)
        {
            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(dunStatus->charaWeapons[chara].weapons[weaponSlots].weaponId);
            dngMessMan().itemValue1 = dunStatus->charaWeapons[chara].weapons[weaponSlots].level;
            dngMessMan().messageId = 151;
            dngMessMan().framesLeft = 240;
            dngMessMan().altWindow = 0;
        }
        maxWhp = 0.05f * Float(dunStatus->charaWeapons[chara].weapons[weaponSlots].maxWhp);
        if (maxWhp <= whp && maxWhp > dunStatus->charaWeapons[chara].weapons[weaponSlots].whp)
        {
            dngMessMan().itemName1 = GetCommonItemDataSystemMsg(dunStatus->charaWeapons[chara].weapons[weaponSlots].weaponId);
            dngMessMan().itemValue1 = dunStatus->charaWeapons[chara].weapons[weaponSlots].level;
            dngMessMan().messageId = 152;
            dngMessMan().framesLeft = 240;
            dngMessMan().altWindow = 0;
        }
        return 0;
    }

    // WeaponMenuCheckEnableSetElem(WEAPON_HAVE *, WEAPON_HAVE *, int): it calls EnableWeaponElemNone, printf.
    DC_FUNCTION(0x1fc110, "WeaponMenuCheckEnableSetElem__FP11WEAPON_HAVEP11WEAPON_HAVEi", int, WeaponMenuCheckEnableSetElem, (Pointer<WeaponHave> weaponHave, Pointer<WeaponHave> weaponHave2, int element))
    {
        int flag = 0;
        if (weaponHave->element == element)
        {
            if (EnableWeaponElemNone(weaponHave->weaponId))
            {
                wepMenu().step = 11;
                wepMenu().stepMessage = 9;
                flag = 1;
            }
            else
                weaponHave->element = 5;
        }
        else if (weaponHave2->elementValues[element] > 0)
            weaponHave->element = element;
        else
        {
            wepMenu().step = 11;
            wepMenu().stepMessage = 0;
            flag = 1;
        }
        if (!weaponHave)
            return flag;
        printf("now elem = %d\n", weaponHave->element, element);
        int element2 = weaponHave->element;
        if (element2 == 5)
            return flag;
        printf("now elem vol = %d\n", weaponHave2->elementValues[element2]);
        return flag;
    }

    // CDngMessageMan::SetSteevMes(int): a leaf (no calls).
    DC_FUNCTION(0x1b5d40, "SetSteevMes__14CDngMessageManFi", void, CDngMessageMan_SetSteevMes, (Pointer<CDngMessageMan> self, int mesNo))
    {
        if (self->framesLeft > 0)
            return;
        self->messageId = mesNo + self->steevMesIndex;
        self->framesLeft = 240;
        self->altWindow = 1;
        self->steevMesIndex++;
        if (self->steevMesIndex < 10)
            return;
        self->steevMesIndex = 0;
    }
}
