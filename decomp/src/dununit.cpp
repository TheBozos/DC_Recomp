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
    DC_OVERLAY_FUNCTION(dun, 0x1dbfed0, "DrawtargetCursor__FPffff", void, DrawtargetCursor, (int pos3, Float x4, Float y4, Float size))
    {
        Frame<0xf0> frame;
        Pointer<int> values(frame + 0x50);
        Pointer<int> values2(frame + 0x60);
        World &w = world();
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x1dc33c8 /* "d01e04" */, -1);
        setbilinear(0);
        *Pointer<uint32_t>(pos3 + 12) = 0x3f800000;
        if (MGRotTransPers3DSprite(values, values2, pos3, x4, y4, 0))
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
            set2DSprite3(0, texture2, Rect(values[0], values[1], 16, 16), Rect(0, 32, 16, 16), w.targetCursorSize & 255);
            set2DSprite3(0, texture2, Rect(values2[0], values[1], 16, 16), Rect(0, 0, 16, 16), w.targetCursorSize & 255);
            set2DSprite3(0, texture2, Rect(values[0], values2[1], 16, 16), Rect(0, 48, 16, 16), w.targetCursorSize & 255);
            set2DSprite3(0, texture2, Rect(values2[0], values2[1], 16, 16), Rect(0, 16, 16, 16), w.targetCursorSize & 255);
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
        Float f2 = w.damagePhase + 0.3926991f;
        w.damagePhase = f2;
        w.damageColor = 128.0f + 80.0f * sinf(f2);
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
    DC_OVERLAY_FUNCTION(dun, 0x1dc1050, "unitAmbientAnime__FPf", void, unitAmbientAnime, (int colour))
    {
        World &w = world();
        if (!w.ambientOn)
            return;
        Float sinf2 = sinf(w.ambientPhase);
        *Pointer<uint32_t>(colour) = (64.0f + asFloat(*unitAmbientAnime_rgb.as<uint32_t>()) * sinf2).bits;
        Float sinf3 = sinf(w.ambientPhase);
        *Pointer<uint32_t>(colour + 4) = (64.0f + asFloat(*(unitAmbientAnime_rgb + 4).as<uint32_t>()) * sinf3).bits;
        Float sinf4 = sinf(w.ambientPhase);
        *Pointer<uint32_t>(colour + 8) = (64.0f + asFloat(*(unitAmbientAnime_rgb + 8).as<uint32_t>()) * sinf4).bits;
        *Pointer<uint32_t>(colour + 12) = 0x43000000;
        Float f2 = w.ambientPhase + 3.1415927f / w.ambientPeriod;
        w.ambientPhase = f2;
        if (f2 > 3.1415927f)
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
    DC_OVERLAY_FUNCTION(dun, 0x1dc0160, "SetNearLockOnTarget__Fii", int, SetNearLockOnTarget, (int a0, int a1))
    {
        Frame<0x360> frame;
        Pointer<SetNearLockOnTargetFrame> setNearLockOnTargetFrame(frame + 0x0);
        Pointer<FVector> vector(frame + 0xc0);
        Pointer<FVector> vector2(frame + 0xd0);
        Pointer<FVector> vector3(frame + 0x260);
        Pointer<FMatrix> matrix(frame + 0x270);
        Pointer<FMatrix> matrix2(frame + 0x2b0);
        World &w = world();
        int i = a0;
        uint64_t reachScale45 = lockOnReachTable().reachScale45;
        *Pointer<Quad>(frame + 0x340) = *Pointer<Quad>(0x1dc1b20);
        *Pointer<uint64_t>(int(AddressOf(setNearLockOnTargetFrame, reach[4]).address)) = reachScale45;
        Float reach = setNearLockOnTargetFrame->reach[w.dunStatus->chara];
        CFrame_GetRotation(w.dunMainChara, vector);
        *vector3 = *Pointer<FVector>(0x1dc28f0);
        sceVu0UnitMatrix(matrix);
        sceVu0RotMatrixY(matrix2, matrix, vector->y);
        sceVu0ApplyMatrix(vector3, matrix2, vector3);
        sceVu0Normalize(vector3, vector3);
        int i2 = 0;
        sceVu0CopyVector(vector, w.dunMainChara + 544);
        for (int i3 = 0; turn(i3 < 16); i3++)
            setNearLockOnTargetFrame->candidates[i3] = -1;
        for (int i3 = 0; turn(i3 < 16); i3++)
        {
            MonstorPicupInner[i3] = 0;
            int nowMonstorUnit = w.nowMonstorUnit.address;
            if (Pointer<MonsterSlot>(i3 * 400 + nowMonstorUnit + 0x1e3d0)->state == 2 && Member(MonsterSlot, life, uint32_t(i3 * 400 + nowMonstorUnit + 0x1e3f4)) > 0)
            {
                if (i3 >= 0 && i3 < 17)
                    setNearLockOnTargetFrame->mimicState = Member(MonsterSlot, mimicState, uint32_t(i3 * 400 + nowMonstorUnit + 0x1e4a4));
                if (setNearLockOnTargetFrame->mimicState && Member(MonsterSlot, lockOnSw, uint32_t(i3 * 400 + nowMonstorUnit + 0x1e4ec)))
                {
                    callAt<void>(Member(MonsterModel, charas[0].vtable, uint32_t(nowMonstorUnit + i3 * 13584 + 0x1fd70))->getPositionPtr, nowMonstorUnit + i3 * 13584 + 0x1fcd0, AddressOf(setNearLockOnTargetFrame, monsterPos[i3]));
                    Float distVector2 = DistVector2(vector, AddressOf(setNearLockOnTargetFrame, monsterPos[i3]));
                    if (distVector2 < w.nowMonstorUnit->slots[i3].lockOnDist * reach)
                    {
                        vector2->x = Pointer<FVector>(int(AddressOf(setNearLockOnTargetFrame, monsterPos[i3]).address))->x - vector->x;
                        vector2->z = setNearLockOnTargetFrame->monsterPos[i3].z - vector->z;
                        vector2->y = 0.0f;
                        vector2->w = 1.0f;
                        sceVu0Normalize(vector2, vector2);
                        Float sceVu0InnerProduct2 = sceVu0InnerProduct(vector3, vector2);
                        MonstorPicupInner[i3] = sceVu0InnerProduct2.bits;
                        if (sceVu0InnerProduct2 >= 0.25f)
                        {
                            setNearLockOnTargetFrame->candidates[i2] = i3;
                            setNearLockOnTargetFrame->candidateDist[i2] = distVector2;
                            i2++;
                        }
                    }
                }
            }
        }
        if (!i2)
        {
            LockOffTargte();
            return 0;
        }
        int i3 = 0;
        for (int i4 = 0; turn(i4 < 16); i4++)
            setNearLockOnTargetFrame->sorted[i4] = -1;
        while (turn(i3 < i2))
        {
            int i4;
            for (i4 = 0; turn(setNearLockOnTargetFrame->candidates[i4] == -1); i4++)
            {
            }
            Float candidateDist = setNearLockOnTargetFrame->candidateDist[i4];
            for (int i5 = 0; turn(i5 < i2); i5++)
            {
                if (i5 != i3 && setNearLockOnTargetFrame->candidates[i5] != -1)
                {
                    Float candidateDist2 = setNearLockOnTargetFrame->candidateDist[i5];
                    if (candidateDist2 < candidateDist)
                    {
                        candidateDist = candidateDist2;
                        i4 = i5;
                    }
                }
            }
            setNearLockOnTargetFrame->sorted[i3] = setNearLockOnTargetFrame->candidates[i4];
            setNearLockOnTargetFrame->candidates[i4] = -1;
            i3++;
        }
        int sorted;
        if (!a1)
        {
            if (i2 == 1)
                sorted = setNearLockOnTargetFrame->sorted[0];
            else
            {
                if (i >= i2)
                    i = 0;
                if (w.dunLockOnIndex == setNearLockOnTargetFrame->sorted[i])
                    i++;
                if (i >= i2)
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
            return i2;
        if (sorted != -1)
        {
            Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[sorted]);
            callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector);
            vector->y += w.nowMonstorUnit->units[sorted].charas[0].shopTalkScale;
            CFrame_SetPosition(w.dunLockOnFrame, vector);
            w.dunLockOnSet = 1;
            w.dunCursorScale = 8.0f;
            vector->w = 1.0f;
            if (MGRotTransPers(AddressOf(setNearLockOnTargetFrame, screen[0]), vector, 0))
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
        return i2;
    }

    // void setTargetCursor(int): the target cursor over the locked or targeted monster, its grow and step.
    DC_OVERLAY_FUNCTION(dun, 0x1dc07a0, "setTargetCursor__Fi", void, setTargetCursor, (int a0))
    {
        Frame<0xc0> frame;
        Pointer<FVector> vector(frame + 0x50);
        Pointer<FVector> vector2(frame + 0x60);
        Pointer<FVector> vector3(frame + 0x70);
        Pointer<FVector> vector4(frame + 0x80);
        Pointer<int> values(frame + 0x90);
        Pointer<uint32_t> values2(frame + 0xa0);
        World &w = world();
        uint64_t reachScale45 = lockOnReachTable().reachScale45;
        *Pointer<Quad>(values2.address) = *Pointer<Quad>(0x1dc1b20);
        *Pointer<uint64_t>(values2.address + 16) = reachScale45;
        Float f2 = asFloat(values2[w.dunStatus->chara]);
        if (!a0)
        {
            w.dunCursorStep = SetNearLockOnTarget(0, 1);
            return;
        }
        int n = 1;
        int nowMonstorUnit = w.nowMonstorUnit.address;
        int dunLockOnIndex = w.dunLockOnIndex;
        if (Pointer<MonsterSlot>(dunLockOnIndex * 400 + nowMonstorUnit + 0x1e3d0)->state != 2 || Member(MonsterSlot, life, uint32_t(dunLockOnIndex * 400 + nowMonstorUnit + 0x1e3f4)) <= 0)
            n = 0;
        if (!Member(MonsterSlot, lockOnSw, uint32_t(dunLockOnIndex * 400 + nowMonstorUnit + 0x1e4ec)))
            n = 0;
        sceVu0CopyVector(vector2, w.dunMainChara + 544);
        Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[w.dunLockOnIndex]);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, monsterModel, vector);
        Float distVector2 = DistVector2(vector2, vector);
        int nowMonstorUnit2 = w.nowMonstorUnit.address;
        int dunLockOnIndex2 = w.dunLockOnIndex;
        if (distVector2 >= Member(MonsterSlot, lockOnDist, uint32_t(dunLockOnIndex2 * 400 + nowMonstorUnit2 + 0x1e4e8)) * f2)
            n = 0;
        if (Member(MonsterSlot, half040, uint32_t(dunLockOnIndex2 * 400 + nowMonstorUnit2 + 0x1e410)) != 2)
        {
            sceVu0CopyVector(vector3, vector2);
            sceVu0CopyVector(vector4, vector);
            vector4->y = 0.0f;
            vector3->y = 0.0f;
            Float distVector22 = DistVector2(vector3, vector4);
            if (distVector22 <= 8.0f + w.nowMonstorUnit->slots[w.dunLockOnIndex].radius && vector2->y > 10.0f + vector->y)
                n = 0;
            Float f3 = vector2->y - vector->y;
            if (f3 < 0.0f)
                f3 = -f3;
            if (f3 >= 80.0f)
                n = 0;
        }
        vector->y += 8.0f;
        vector->w = 1.0f;
        int dunLockOnIndex3 = w.dunLockOnIndex;
        int n2 = dunLockOnIndex3 * 5;
        int n3 = n2 * 80 + w.nowMonstorUnit.address;
        if (Member(MonsterSlot, lockOnTrg, uint32_t(n3 + 0x1e4cc)))
            sceVu0CopyVector(vector, n3 + 0x1e4d0);
        sceVu0CopyVector(AddressOf(g_BtActStatus, tipX), vector);
        int dunLockOnIndex4 = w.dunLockOnIndex;
        int n4 = dunLockOnIndex4 * 5;
        int n5 = n4 * 80 + w.nowMonstorUnit.address;
        Float dunCursorScale = w.dunCursorScale;
        Float f3 = (12.0f + dunCursorScale) * Member(MonsterSlot, lockOnWidth, uint32_t(n5 + 0x1e4e0));
        Float f4 = (6.0f + dunCursorScale / 2.0f) * Member(MonsterSlot, lockOnHeight, uint32_t(n5 + 0x1e4e4));
        if (Member(MonsterSlot, half042, uint32_t(n5 + 0x1e412)) > 0 && Member(MonsterSlot, half040, uint32_t(n5 + 0x1e410)) != 2)
        {
            enemyLifeGage().lifeMax = Member(MonsterSlot, maxLife, uint32_t(n5 + 0x1e3f0));
            enemyLifeGage().lifeNow = Member(MonsterSlot, life, uint32_t(n5 + 0x1e3f4));
            enemyLifeGage().targetSet = 1;
            enemyLifeGage().gaugeX = 640;
            enemyLifeGage().gaugeY = 0;
        }
        vector->y += 10.0f;
        vector->w = 1.0f;
        if (MGRotTransPers(values, vector, 0))
        {
            MonsterNameMake(w.nowMonstorUnit->slots[w.dunLockOnIndex].half042);
            MonsterNamePosSet(values[0] - 27648 >> 4, values[1] - 30976 >> 4);
            enemyLifeGage().gaugeX = values[0] - 27648 >> 4;
            enemyLifeGage().gaugeY = (values[1] - 30976 >> 4) + 42;
            SetMonsterNameDrawFlag(1);
        }
        else
        {
            SetMonsterNameDrawFlag(0);
            enemyLifeGage().targetSet = 0;
        }
        DrawtargetCursor(AddressOf(g_BtActStatus, tipX), f3, f4, w.dunCursorScale);
        int weaponId = w.nowWeaponHave->weaponId;
        if ((weaponId == 303 || weaponId == 312) && w.dunTarget && w.nowMonstorUnit->slots[w.dunLockOnIndex].half042 > 0 && fptosi(100.0f * Float(rand()) / 2.1474836e+09f) < 3)
        {
            int half042 = w.nowMonstorUnit->slots[w.dunLockOnIndex].half042;
            CDngMessageMan_SetSteevMes(g_DngMessMan, half042 * 10 + 4000);
        }
        if (n)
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
    DC_OVERLAY_FUNCTION(dun, 0x1dc0e80, "unitBlowActionRot__FPf", void, unitBlowActionRot, (Pointer<FVector> a0))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x20);
        World &w = world();
        CFrame_GetRotation(w.dunMainChara, vector);
        Float atan2f2 = atan2f(a0->x, a0->z);
        vector->y = atan2f2;
        Float f2 = atan2f2 - 3.1415927f;
        vector->y = f2;
        if (f2 <= -3.1415927f)
            vector->y += 6.2831855f;
        CFrame_SetRotation(w.dunMainChara, vector->x, vector->y, vector->z);
    }

    // void DelActiveItem(int): an active item's model removed.
    DC_OVERLAY_FUNCTION(dun, 0x1dbf9d0, "DelActiveItem__Fi", void, DelActiveItem, (int a0))
    {
        int n = (a0 << 1) + (world().dunStatus.address + 17248);
        if (Element(CDngStatusData, slotCounts, uint32_t(n + 6)) != 1)
        {
            Element(CDngStatusData, slotCounts, uint32_t(n + 6))--;
            return;
        }
        Element(CDngStatusData, slotItems, uint32_t(n)) = -1;
        Element(CDngStatusData, slotCounts, uint32_t(n + 6)) = 0;
        int slotModels = g_activeItem->slotModels[a0];
        if (slotModels == -1)
            return;
        CMainItemModel_DeleteModel(activeItem().modelMan, slotModels);
        g_activeItem->slotModels[a0] = -1;
    }

    // int Run_TrapCircle(MAP_TRAP_CIRCLE *): a trap circle's effect on the player (ailments, the weapon).
    DC_OVERLAY_FUNCTION(dun, 0x1dbfa70, "Run_TrapCircle__FP15MAP_TRAP_CIRCLE", int, Run_TrapCircle, (Pointer<TrapCircle> a0))
    {
        World &w = world();
        if (!a0)
            return 0;
        Pointer<CDngStatusData> dunStatus = w.dunStatus;
        int money = dunStatus->money;
        int chara2 = dunStatus->chara;
        int weaponSlots = dunStatus->weaponSlots[chara2];
        int n = int(AddressOf(dunStatus, charaWeapons[chara2].weapons[weaponSlots]).address);
        int n2 = -1;
        int n3 = 0;
        int effect = a0->effect;
        int weaponId = dunStatus->charaWeapons[chara2].weapons[weaponSlots].weaponId;
        int n4 = defWeapon_6[chara2];
        if (weaponId == n4 || weaponId == n4 + 1)
            effect = 0;
        if (uint32_t(effect) < 10)
        {
            jumpTable();
            switch (effect)
            {
            case 0:
                BtSetStatusErr(8);
                n3 = 225;
                break;
            case 1:
            {
                int n5 = fptosi(Float(money) * 1.2f) + 10;
                if (money + n5 >= 65535)
                    dunStatus->money = 65535;
                else
                    dunStatus->money += n5;
                n3 = 225;
                break;
            }
            case 2:
                n2 = 0;
                n3 = 225;
                break;
            case 3:
                n2 = 2;
                n3 = 225;
                break;
            case 4:
                n2 = 4;
                n3 = 225;
                break;
            case 5:
                CMonstorUnit_AllBin2(w.nowMonstorUnit);
                n3 = 226;
                break;
            case 6:
            {
                Float f2 = Float(money);
                int fptosi2 = fptosi(f2 - 0.2f * f2);
                if (fptosi2 <= 0)
                    fptosi2 = 0;
                dunStatus->money = fptosi2;
                n3 = 226;
                break;
            }
            case 7:
                n2 = 1;
                n3 = 226;
                break;
            case 8:
                n2 = 3;
                n3 = 226;
                break;
            default:
                n2 = 5;
                n3 = 226;
                break;
            }
        }
        if (n2 != -1)
        {
            WeaponDataChangeByRGate(n, n2);
            SetWeaponAttachStatus(w.nowWeaponHave);
        }
        SndSePlay(n3, -1, 0);
        return effect;
    }
}
