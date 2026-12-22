// The dungeon overlay's (DUN.BIN, module "dun") unit effects: the target cursor drawn over the targeted monster
// (DrawtargetCursor), a unit's damage flash colour (setUnitDamageColor) and its ambient light's pulse
// (setUnitAmbientAnime, RsetUnitAmbientAnime, unitAmbientAnime). What they keep in globals (the cursor's size and its
// first-call byte, the flash's colour, phase and switch with their first-call bytes, the pulse's period, phase, count
// and switch) left guest RAM for the native world (world.h: targetCursor..., damage..., ambient...); these are its
// only readers and writers. Bound as overlay routines: while the title overlay is resident there, its own code runs.
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    namespace
    { // the pulse's three amplitudes (floats; guest, the overlay's)

    }

    // void DrawtargetCursor(float *pos, float x, float y, float size): the cursor's texture (0x1DC33C8's name) at the
    // point projected from pos (MGRotTransPers3DSprite into sp + 0x50 and sp + 0x60, its corners moved from the GS's
    // offset (-0x6C08, -0x7908 in 1/16 and 1/8 pixel) to screen pixels), drawn as four 16 x 16 sprites (set2DSprite,
    // without bilinear filtering) with the size (16 * size, the first time) as their alpha's byte; then the target's
    // life. s0 the texture, s1 and s2 the corners' y words; f20..f22 the arguments.
    DC_OVERLAY_FUNCTION(dun, 0x1dbfed0, "DrawtargetCursor__FPffff", void, DrawtargetCursor, (Pointer<Float> pos, Float x, Float y, Float size))
    {
        Frame<0xf0> frame;
        Pointer<int> values(frame + 0x50);
        Pointer<int> values2(frame + 0x60);
        World &w = world();
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x1dc33c8 /* "d01e04" */, -1);
        setbilinear(0);
        pos[3] = 1.0f;
        if (MGRotTransPers3DSprite(values, values2, pos, x, y, 0))
        {
            values[0] -= 27656;
            values[1] -= 30984;
            values2[0] -= 27656;
            values2[1] -= 30984;
            values[0] = values[0] >> 4;
            values[1] = values[1] >> 3;
            values2[0] = values2[0] >> 4;
            values2[1] = values2[1] >> 3;
            if (!w.targetCursorStarted)
            {
                w.targetCursorSize = fptosi(16.0f * size);
                w.targetCursorStarted = 1;
            }
            set2DSprite3(0, texture, Rect(values[0], values[1], 16, 16), Rect(0, 32, 16, 16), w.targetCursorSize & 255);
            set2DSprite3(0, texture, Rect(values2[0], values[1], 16, 16), Rect(0, 0, 16, 16), w.targetCursorSize & 255);
            set2DSprite3(0, texture, Rect(values[0], values2[1], 16, 16), Rect(0, 48, 16, 16), w.targetCursorSize & 255);
            set2DSprite3(0, texture, Rect(values2[0], values2[1], 16, 16), Rect(0, 16, 16, 16), w.targetCursorSize & 255);
        }
        setbilinear(1);
        DrawTargetLife();
    }

    // float setUnitDamageColor(int start): a unit's damage flash, its colour 128 + 80 sin(phase) while it runs
    // (started by start, the phase stepping by 0x2A1DC4's float to 0x2A1DC8's), back to 128 after.
    DC_OVERLAY_FUNCTION(dun, 0x1dc0f20, "setUnitDamageColor__Fi", Float, setUnitDamageColor, (int start))
    {
        World &w = world();
        if (!w.damageColorStarted)
        {
            w.damageColor = 128.0f;
            w.damageColorStarted = 1;
        }
        if (!w.damagePhaseStarted)
        {
            w.damagePhase = 0.0f;
            w.damagePhaseStarted = 1;
        }
        if (start)
        {
            w.damageOn = 1;
            w.damagePhase = 0.0f;
        }
        if (!w.damageOn)
            return w.damageColor;
        Float damagePhase = w.damagePhase + 0.3926991f;
        w.damagePhase = damagePhase;
        w.damageColor = 128.0f + 80.0f * sinf(damagePhase);
        if (w.damagePhase < 9.424778f)
            return w.damageColor;
        w.damageOn = 0;
        w.damageColor = 128.0f;
        return w.damageColor;
    }

    // void RsetUnitAmbientAnime(): the pulse off.
    DC_OVERLAY_FUNCTION(dun, 0x1dc0ff0, "RsetUnitAmbientAnime__Fv", void, RsetUnitAmbientAnime, ())
    {
        world().ambientOn = 0;
    }

    // void setUnitAmbientAnime(float period, float count, float r, float g, float b): the pulse on, from phase 0,
    // for count (an int) turns of 2 pi / period each frame, with these amplitudes.
    DC_OVERLAY_FUNCTION(dun, 0x1dc1000, "setUnitAmbientAnime__Ffffff", void, setUnitAmbientAnime, (Float period, Float count2, Float r, Float g, Float b))
    {
        World &w = world();
        unitAmbientPulse().x = r;
        unitAmbientPulse().y = g;
        unitAmbientPulse().z = b;
        w.ambientPhase = 0.0f;
        w.ambientPeriod = period;
        w.ambientCount = fptosi(count2);
        w.ambientOn = 1;
    }

    // int unitAmbientAnime(float *colour): while the pulse is on, colour = 64 + amplitude * sin(phase) for r, g, b and
    // 128 for a; the phase steps by 2 pi / period, wrapping (2 pi, 0x2A18A0's float) as a turn is counted down (twice
    // when one is left over, as the original does); the pulse ends when none is left. 1 while on, else 0.
    DC_OVERLAY_FUNCTION(dun, 0x1dc1050, "unitAmbientAnime__FPf", void, unitAmbientAnime, (Pointer<Float> colour))
    {
        World &w = world();
        if (!w.ambientOn)
            return;
        Float sinf2 = sinf(w.ambientPhase);
        *colour = 64.0f + asFloat(*unitAmbientAnime_rgb) * sinf2;
        Float sinf3 = sinf(w.ambientPhase);
        colour[1] = 64.0f + asFloat(unitAmbientAnime_rgb[1]) * sinf3;
        Float sinf4 = sinf(w.ambientPhase);
        colour[2] = 64.0f + asFloat(unitAmbientAnime_rgb[2]) * sinf4;
        colour[3] = 128.0f;
        Float ambientPhase = w.ambientPhase + 3.1415927f / w.ambientPeriod;
        w.ambientPhase = ambientPhase;
        if (ambientPhase > 3.1415927f)
        {
            w.ambientCount--;
            int ambientCount = w.ambientCount;
            if (ambientCount > 0)
            {
                w.ambientPhase -= 3.1415927f;
                w.ambientCount = ambientCount - 1;
            }
            else
                w.ambientOn = 0;
        }
    }

    // void LockOffTargte(): the lock-on off: none locked, the cursor's target -1, 0x1E58F30 0.
    DC_OVERLAY_FUNCTION(dun, 0x1dbfce0, "LockOffTargte__Fv", void, LockOffTargte, ())
    {
        World &w = world();
        w.dunLockOnSet = 0;
        w.dunLockOnIndex = -1;
        w.dunTarget = 0;
        w.dunCursorTarget = -1;
        w.dunCursorStep = 0;
        enemyLifeGage().targetSet = 0;
    }

    // void SetNearLockOnTarget(int, int): the nearest monster in front locked on (dunLockOnSet, dunLockOnIndex), its
    // lock-on cursor (dunLockOnFrame) placed on it, grown (dunCursorScale 8.0f).
    DC_OVERLAY_FUNCTION(dun, 0x1dc0160, "SetNearLockOnTarget__Fii", int, SetNearLockOnTarget, (int dunCursorTarget, int a1))
    {
        Frame<0x360> frame;
        Pointer<SetNearLockOnTargetFrame> setNearLockOnTargetFrame(frame + 0x0);
        Pointer<FVector> out(frame + 0xc0);
        Pointer<FVector> direction(frame + 0xd0);
        Pointer<FVector> vector(frame + 0xe0);
        Pointer<FVector> direction2(frame + 0x260);
        Pointer<FMatrix> matrix(frame + 0x270);
        Pointer<FMatrix> matrix2(frame + 0x2b0);
        World &w = world();
        int i = dunCursorTarget;
        uint64_t reachScale45 = lockOnReachTable().reachScale45;
        *Pointer<Quad>(frame + 0x340) = *Pointer<Quad>(0x1dc1b20);
        *AddressOf(setNearLockOnTargetFrame, reach[4]).as<uint64_t>() = reachScale45;
        Float reach = setNearLockOnTargetFrame->reach[w.dunStatus->chara];
        CFrame_GetRotation(w.dunMainChara, out);
        *direction2 = *Pointer<FVector>(0x1dc28f0);
        sceVu0UnitMatrix(matrix);
        sceVu0RotMatrixY(matrix2, matrix, out->y);
        sceVu0ApplyMatrix(direction2, matrix2, direction2);
        sceVu0Normalize(direction2, direction2);
        int candidate = 0;
        sceVu0CopyVector(out, w.dunMainChara + 544);
        for (int candidate2 = 0; turn(candidate2 < 16); candidate2++)
            setNearLockOnTargetFrame->candidates[candidate2] = -1;
        for (int slot = 0; turn(slot < 16); slot++)
        {
            MonstorPicupInner[slot] = 0;
            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
            if (nowMonstorUnit->slots[slot].state == 2 && nowMonstorUnit->slots[slot].life > 0)
            {
                if (slot >= 0 && slot < 17)
                    setNearLockOnTargetFrame->mimicState = nowMonstorUnit->slots[slot].mimicState;
                if (setNearLockOnTargetFrame->mimicState && nowMonstorUnit->slots[slot].lockOnSw)
                {
                    nowMonstorUnit->units[slot].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[slot]), vector + slot);
                    Float distVector = DistVector2(out, vector + slot);
                    if (distVector < w.nowMonstorUnit->slots[slot].lockOnDist * reach)
                    {
                        direction->x = vector[slot].x - out->x;
                        direction->z = setNearLockOnTargetFrame->monsterPos[slot].z - out->z;
                        direction->y = 0.0f;
                        direction->w = 1.0f;
                        sceVu0Normalize(direction, direction);
                        Float sceVu0InnerProduct2 = sceVu0InnerProduct(direction2, direction);
                        MonstorPicupInner[slot] = sceVu0InnerProduct2.bits;
                        if (sceVu0InnerProduct2 >= 0.25f)
                        {
                            setNearLockOnTargetFrame->candidates[candidate] = slot;
                            setNearLockOnTargetFrame->candidateDist[candidate] = distVector;
                            candidate++;
                        }
                    }
                }
            }
        }
        if (!candidate)
        {
            LockOffTargte();
            return 0;
        }
        int i2 = 0;
        for (int i3 = 0; turn(i3 < 16); i3++)
            setNearLockOnTargetFrame->sorted[i3] = -1;
        while (turn(i2 < candidate))
        {
            int candidate2;
            for (candidate2 = 0; turn(setNearLockOnTargetFrame->candidates[candidate2] == -1); candidate2++)
            {
            }
            Float candidateDist = setNearLockOnTargetFrame->candidateDist[candidate2];
            for (int candidate3 = 0; turn(candidate3 < candidate); candidate3++)
            {
                if (candidate3 != i2 && setNearLockOnTargetFrame->candidates[candidate3] != -1)
                {
                    Float candidateDist2 = setNearLockOnTargetFrame->candidateDist[candidate3];
                    if (candidateDist2 < candidateDist)
                    {
                        candidateDist = candidateDist2;
                        candidate2 = candidate3;
                    }
                }
            }
            setNearLockOnTargetFrame->sorted[i2] = setNearLockOnTargetFrame->candidates[candidate2];
            setNearLockOnTargetFrame->candidates[candidate2] = -1;
            i2++;
        }
        int sorted;
        if (!a1)
        {
            if (candidate == 1)
                sorted = setNearLockOnTargetFrame->sorted[0];
            else
            {
                if (i >= candidate)
                    i = 0;
                if (w.dunLockOnIndex == setNearLockOnTargetFrame->sorted[i])
                    i++;
                if (i >= candidate)
                    i = 0;
                sorted = setNearLockOnTargetFrame->sorted[i];
            }
        }
        else
            sorted = setNearLockOnTargetFrame->sorted[0];
        if (sorted == -1)
        {
            LockOffTargte();
            return 0;
        }
        if (w.dunLockOnIndex == sorted && !a1)
            return candidate;
        if (sorted != -1)
        {
            Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
            nowMonstorUnit->units[sorted].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[sorted]), out);
            out->y += w.nowMonstorUnit->units[sorted].charas[0].shopTalkScale;
            CFrame_SetPosition(w.dunLockOnFrame, out);
            w.dunLockOnSet = 1;
            w.dunCursorScale = 8.0f;
            out->w = 1.0f;
            if (MGRotTransPers(AddressOf(setNearLockOnTargetFrame, screen[0]), out, 0))
            {
                SetMonsterNameDrawFlag(1);
                MonsterNamePosSet(int(setNearLockOnTargetFrame->screen[0] - 27648) >> 4, int(setNearLockOnTargetFrame->screen[1] - 30976) >> 4);
                enemyLifeGage().gaugeX = int(setNearLockOnTargetFrame->screen[0] - 27648) >> 4;
                enemyLifeGage().gaugeY = (int(setNearLockOnTargetFrame->screen[1] - 30976) >> 4) + 42;
            }
            else
            {
                SetMonsterNameDrawFlag(0);
                enemyLifeGage().targetSet = 0;
            }
            if (w.dunLockOnIndex != sorted)
            {
                dngMes2().mesId = -1;
                MonsterNameMake(w.nowMonstorUnit->slots[sorted].half042);
            }
        }
        w.dunLockOnIndex = sorted;
        return candidate;
    }

    // void setTargetCursor(int): the target cursor over the locked or targeted monster, its grow and step.
    DC_OVERLAY_FUNCTION(dun, 0x1dc07a0, "setTargetCursor__Fi", void, setTargetCursor, (int dunTarget))
    {
        Frame<0xc0> frame;
        Pointer<FVector> out(frame + 0x50);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> vector2(frame + 0x70);
        Pointer<FVector> vector3(frame + 0x80);
        Pointer<int> out2(frame + 0x90);
        Pointer<uint32_t> values(frame + 0xa0);
        World &w = world();
        uint64_t reachScale45 = lockOnReachTable().reachScale45;
        *values.as<Quad>() = *Pointer<Quad>(0x1dc1b20);
        *Pointer<uint64_t>(values.address + 16) = reachScale45;
        Float f = asFloat(values[w.dunStatus->chara]);
        if (!dunTarget)
        {
            w.dunCursorStep = SetNearLockOnTarget(0, 1);
            return;
        }
        int flag = 1;
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        int dunLockOnIndex = w.dunLockOnIndex;
        if (nowMonstorUnit->slots[dunLockOnIndex].state != 2 || nowMonstorUnit->slots[dunLockOnIndex].life <= 0)
            flag = 0;
        if (!nowMonstorUnit->slots[dunLockOnIndex].lockOnSw)
            flag = 0;
        sceVu0CopyVector(vector, w.dunMainChara + 544);
        Pointer<CMonstorUnit> nowMonstorUnit2 = w.nowMonstorUnit;
        int dunLockOnIndex2 = w.dunLockOnIndex;
        nowMonstorUnit2->units[dunLockOnIndex2].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit2, units[dunLockOnIndex2]), out);
        Float distVector = DistVector2(vector, out);
        Pointer<CMonstorUnit> nowMonstorUnit3 = w.nowMonstorUnit;
        int dunLockOnIndex3 = w.dunLockOnIndex;
        if (distVector >= nowMonstorUnit3->slots[dunLockOnIndex3].lockOnDist * f)
            flag = 0;
        if (nowMonstorUnit3->slots[dunLockOnIndex3].half040 != 2)
        {
            sceVu0CopyVector(vector2, vector);
            sceVu0CopyVector(vector3, out);
            vector3->y = 0.0f;
            vector2->y = 0.0f;
            Float distVector2 = DistVector2(vector2, vector3);
            if (distVector2 <= 8.0f + w.nowMonstorUnit->slots[w.dunLockOnIndex].radius && vector->y > 10.0f + out->y)
                flag = 0;
            Float y = vector->y - out->y;
            if (y < 0.0f)
                y = -y;
            if (y >= 80.0f)
                flag = 0;
        }
        out->y += 8.0f;
        out->w = 1.0f;
        int dunLockOnIndex4 = w.dunLockOnIndex;
        Pointer<CMonstorUnit> nowMonstorUnit4 = w.nowMonstorUnit;
        if (nowMonstorUnit4->slots[dunLockOnIndex4].lockOnTrg)
            sceVu0CopyVector(out, AddressOf(nowMonstorUnit4, slots[dunLockOnIndex4].gap100[0]));
        sceVu0CopyVector(AddressOf(g_BtActStatus, tipX), out);
        int dunLockOnIndex5 = w.dunLockOnIndex;
        Pointer<CMonstorUnit> nowMonstorUnit5 = w.nowMonstorUnit;
        Float dunCursorScale = w.dunCursorScale;
        Float x = (12.0f + dunCursorScale) * nowMonstorUnit5->slots[dunLockOnIndex5].lockOnWidth;
        Float y = (6.0f + dunCursorScale / 2.0f) * nowMonstorUnit5->slots[dunLockOnIndex5].lockOnHeight;
        if (nowMonstorUnit5->slots[dunLockOnIndex5].half042 > 0 && nowMonstorUnit5->slots[dunLockOnIndex5].half040 != 2)
        {
            enemyLifeGage().lifeMax = nowMonstorUnit5->slots[dunLockOnIndex5].maxLife;
            enemyLifeGage().lifeNow = nowMonstorUnit5->slots[dunLockOnIndex5].life;
            enemyLifeGage().targetSet = 1;
            enemyLifeGage().gaugeX = 640;
            enemyLifeGage().gaugeY = 0;
        }
        out->y += 10.0f;
        out->w = 1.0f;
        if (MGRotTransPers(out2, out, 0))
        {
            MonsterNameMake(w.nowMonstorUnit->slots[w.dunLockOnIndex].half042);
            MonsterNamePosSet(out2[0] - 27648 >> 4, out2[1] - 30976 >> 4);
            enemyLifeGage().gaugeX = out2[0] - 27648 >> 4;
            enemyLifeGage().gaugeY = (out2[1] - 30976 >> 4) + 42;
            SetMonsterNameDrawFlag(1);
        }
        else
        {
            SetMonsterNameDrawFlag(0);
            enemyLifeGage().targetSet = 0;
        }
        DrawtargetCursor(AddressOf(g_BtActStatus, tipX), x, y, w.dunCursorScale);
        int weaponId = w.nowWeaponHave->weaponId;
        if ((weaponId == 303 || weaponId == 312) && w.dunTarget && w.nowMonstorUnit->slots[w.dunLockOnIndex].half042 > 0 && fptosi(100.0f * Float(rand()) / 2.1474836e+09f) < 3)
        {
            int half042 = w.nowMonstorUnit->slots[w.dunLockOnIndex].half042;
            CDngMessageMan_SetSteevMes(g_DngMessMan, half042 * 10 + 4000);
        }
        if (flag)
        {
            Float dunCursorScale2 = w.dunCursorScale;
            if (dunCursorScale2 <= 0.0f)
            {
                w.dunCursorScale = 0.0f;
                return;
            }
            w.dunCursorScale = dunCursorScale2 - 0.5f;
            return;
        }
        Float dunCursorScale2 = w.dunCursorScale;
        if (dunCursorScale2 < 8.0f)
        {
            w.dunCursorScale = dunCursorScale2 + 0.25f;
            return;
        }
        SndSePlay(2, -1, 0);
        w.dunCursorTarget = 0;
        w.dunCursorStep = 0;
        w.dunTarget = 0;
        w.dunLockOnIndex = -1;
        enemyLifeGage().targetSet = 0;
    }

    // void unitBlowActionRot(float *): the main character turned toward a blow's direction.
    DC_OVERLAY_FUNCTION(dun, 0x1dc0e80, "unitBlowActionRot__FPf", void, unitBlowActionRot, (Pointer<FVector> vector))
    {
        Frame<0x30> frame;
        Pointer<FVector> out(frame + 0x20);
        World &w = world();
        CFrame_GetRotation(w.dunMainChara, out);
        Float atan2f2 = atan2f(vector->x, vector->z);
        out->y = atan2f2;
        Float y = atan2f2 - 3.1415927f;
        out->y = y;
        if (y <= -3.1415927f)
            out->y += 6.2831855f;
        CFrame_SetRotation(w.dunMainChara, out->x, out->y, out->z);
    }

    // void DelActiveItem(int): an active item's model removed.
    DC_OVERLAY_FUNCTION(dun, 0x1dbf9d0, "DelActiveItem__Fi", void, DelActiveItem, (int slotModel))
    {
        Pointer<CDngStatusData> dunStatus = world().dunStatus;
        if (dunStatus->slotCounts[slotModel - 1] != 1)
        {
            dunStatus->slotCounts[slotModel - 1]--;
            return;
        }
        dunStatus->slotItems[slotModel - 1] = -1;
        dunStatus->slotCounts[slotModel - 1] = 0;
        int slotModels = g_activeItem->slotModels[slotModel];
        if (slotModels == -1)
            return;
        CMainItemModel_DeleteModel(activeItem().modelMan, slotModels);
        g_activeItem->slotModels[slotModel] = -1;
    }

    // int Run_TrapCircle(MAP_TRAP_CIRCLE *): a trap circle's effect on the player (ailments, the weapon).
    DC_OVERLAY_FUNCTION(dun, 0x1dbfa70, "Run_TrapCircle__FP15MAP_TRAP_CIRCLE", int, Run_TrapCircle, (Pointer<TrapCircle> trapCircle2))
    {
        World &w = world();
        if (!trapCircle2)
            return 0;
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int money = dunStatus->money;
        int chara2 = dunStatus->chara;
        int weaponSlot = dunStatus->weaponSlots[chara2];
        Pointer<WeaponHave> weaponHave = AddressOf(dunStatus, charaWeapons[chara2].weapons[weaponSlot]);
        int n = -1;
        int se = 0;
        int effect = trapCircle2->effect;
        int weaponId = dunStatus->charaWeapons[chara2].weapons[weaponSlot].weaponId;
        int n2 = defWeapon_6[chara2];
        if (weaponId == n2 || weaponId == n2 + 1)
            effect = 0;
        if (uint32_t(effect) < 10)
        {
            jumpTable();
            switch (effect)
            {
            case 0:
                BtSetStatusErr(8);
                se = 225;
                break;
            case 1:
            {
                int n3 = fptosi(Float(money) * 1.2f) + 10;
                if (money + n3 >= 65535)
                    dunStatus->money = 65535;
                else
                    dunStatus->money += n3;
                se = 225;
                break;
            }
            case 2:
                n = 0;
                se = 225;
                break;
            case 3:
                n = 2;
                se = 225;
                break;
            case 4:
                n = 4;
                se = 225;
                break;
            case 5:
                CMonstorUnit_AllBin2(w.nowMonstorUnit);
                se = 226;
                break;
            case 6:
            {
                Float f = Float(money);
                int money2 = fptosi(f - 0.2f * f);
                if (money2 <= 0)
                    money2 = 0;
                dunStatus->money = money2;
                se = 226;
                break;
            }
            case 7:
                n = 1;
                se = 226;
                break;
            case 8:
                n = 3;
                se = 226;
                break;
            default:
                n = 5;
                se = 226;
                break;
            }
        }
        if (n != -1)
        {
            WeaponDataChangeByRGate(weaponHave, n);
            SetWeaponAttachStatus(w.nowWeaponHave);
        }
        SndSePlay(se, -1, 0);
        return effect;
    }
}
