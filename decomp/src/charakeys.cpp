// The characters' attacks by the keys (UngagaKey_Play): their state left guest RAM for the native world (world.h).
#include "dc/decomp/actions.h"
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

    // void UngagaKey_Play(): Ungaga's attack by the keys: its charge, swing and effects (ungagaState, its first-call
    // byte).
    DC_FUNCTION(0x243260, "UngagaKey_Play__Fv", void, UngagaKey_Play, ())
    {
        Frame<0xf0> frame;
        Pointer<UngagaKeyPlayFrame> ungagaKeyPlayFrame(frame + 0x0);
        Pointer<FVector> pos(frame + 0x30);
        Pointer<FVector> pos2(frame + 0x40);
        Pointer<FVector> position(frame + 0x50);
        Pointer<FVector> vector(frame + 0x60);
        Pointer<FVector> rotation(frame + 0x70);
        Pointer<FMatrix> rotation2(frame + 0x80);
        Pointer<FVector> framePos(frame + 0xc0);
        Pointer<FVector> out(frame + 0xd0);
        World &w = world();
        Float motionFrame = charaMain().motion.state.time;
        getFramePos(w.dunPlayerChara->rootFrame, "dcol0", pos);
        getFramePos(w.dunPlayerChara->rootFrame, "dcol1", pos2);
        sceVu0CopyVector(position, AddressOf(CharaMain, position));
        int attack = w.nowWeaponHave->attack;
        if (StatusErrCheck(8))
            attack = attack << 1;
        if (motionFrame >= Float(674) && motionFrame <= Float(677))
        {
            CCollisionData_Set(w.dunCollision, pos, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 4);
            CCollisionData_SetKickBack(w.dunCollision, position, 1.2f, 0.1f, 2);
            CCollisionData_Set(w.dunCollision, pos2, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 4);
            CCollisionData_SetKickBack(w.dunCollision, position, 1.2f, 0.1f, 2);
        }
        if (motionFrame >= Float(686) && motionFrame <= 692.0f)
        {
            CCollisionData_Set(w.dunCollision, pos, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 4);
            CCollisionData_SetKickBack(w.dunCollision, position, 1.5f, 0.1f, 2);
            CCollisionData_Set(w.dunCollision, pos2, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 4);
            CCollisionData_SetKickBack(w.dunCollision, position, 1.5f, 0.1f, 2);
        }
        if (motionFrame >= 700.0f && motionFrame <= 704.0f)
        {
            CCollisionData_Set(w.dunCollision, pos, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 4);
            CCollisionData_SetKickBack(w.dunCollision, position, 2.0f, 0.1f, 2);
            CCollisionData_Set(w.dunCollision, pos2, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 4);
            CCollisionData_SetKickBack(w.dunCollision, position, 2.0f, 0.1f, 2);
        }
        uint32_t key = ungagaKeyTable().key2;
        copyBytes(AddressOf(ungagaKeyPlayFrame, keys[0]), "%", 8);
        ungagaKeyPlayFrame->keys[2] = key;
        for (int key2 = 0; turn(key2 < 3); key2++)
        {
            Pointer<MotionInfo> keyData = charaMain().motion.motionInfo;
            if (Float(keyData[ungagaKeyPlayFrame->keys[key2]].startFrame) < motionFrame && Float(keyData[ungagaKeyPlayFrame->keys[key2]].endFrame) > motionFrame)
                btActStatus().gaugeGainBlock = 1;
        }
        if (motionFrame >= Float(674) && motionFrame <= 674.5f)
            CWeaponEffect_Set(g_CWeaponFx, 16, 16.0f, 64.0f);
        if (motionFrame >= Float(686) && motionFrame <= 686.5f)
            CWeaponEffect_Set(g_CWeaponFx, 16, 16.0f, 64.0f);
        if (motionFrame >= Float(699) && motionFrame <= 699.5f)
            CWeaponEffect_Set(g_CWeaponFx, 16, 16.0f, 64.0f);
        sound_play(Float(675), 675.3f, motionFrame, 420);
        sound_play(Float(687), 687.3f, motionFrame, 421);
        sound_play(700.0f, 700.3f, motionFrame, 421);
        *vector = {0.0f, 0.0f, 1.0f, 1.0f};
        CFrame_GetRotation(charaMain().rootFrame, rotation);
        sceVu0UnitMatrix(rotation2);
        sceVu0RotMatrixY(rotation2, rotation2, rotation->y);
        sceVu0ApplyMatrix(AddressOf(g_BtActStatus, lungeX), rotation2, vector);
        if (btActStatus().attackKind == 37)
        {
            if (!CGamePad_On(GamePad, actionButtons(actions::Attack)))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 37;
            Float endFrame = Float(charaMain().motion.motionInfo[37].endFrame);
            btActStatus().comboWindow = 1;
            if (motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
            {
                if (btActStatus().comboQueued == 1)
                {
                    Float gauge = btActStatus().gauge - 20.0f;
                    btActStatus().gauge = gauge;
                    if (gauge <= 0.0f)
                        btActStatus().gauge = 0.0f;
                    btActStatus().attackKind = 38;
                    btActStatus().motion = 38;
                    w.dunBattleTold = 1;
                    btActStatus().sinceAttack = 0;
                    btActStatus().comboWindow = 0;
                    btActStatus().comboQueued = 0;
                    btActStatus().attackFacing = atan2f(btActStatus().moveX, btActStatus().moveZ);
                }
                else
                {
                    if (!btActStatus().buttonReleased)
                    {
                        btActStatus().motion = 13;
                        btActStatus().attackKind = 13;
                        w.dunBattleTold = 1;
                        return;
                    }
                    if (w.dunTarget)
                        btActStatus().motion = 18;
                    btActStatus().effectState = 0;
                    btActStatus().motion = 0;
                    btActStatus().attackRunning = 0;
                    btActStatus().lungeSpeed = 0.0f;
                    btActStatus().lungeDecay = 0.0f;
                    btActStatus().attackCooldown = 20;
                }
            }
        }
        if (btActStatus().attackKind == 38)
        {
            if (motionFrame >= Float(679) && motionFrame <= 679.5f)
            {
                btActStatus().lungeSpeed = 0.25f;
                btActStatus().lungeDecay = 0.0f;
            }
            if (!CGamePad_On(GamePad, actionButtons(actions::Attack)))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 38;
            Float endFrame = Float(charaMain().motion.motionInfo[38].endFrame);
            btActStatus().comboWindow = 1;
            if (motionFrame >= endFrame - 0.5f && motionFrame <= endFrame)
            {
                if (btActStatus().comboQueued == 1)
                {
                    Float gauge = btActStatus().gauge - 20.0f;
                    btActStatus().gauge = gauge;
                    if (gauge <= 0.0f)
                        btActStatus().gauge = 0.0f;
                    btActStatus().attackKind = 39;
                    btActStatus().motion = 39;
                    w.dunBattleTold = 1;
                    btActStatus().sinceAttack = 0;
                    btActStatus().comboWindow = 0;
                    btActStatus().comboQueued = 0;
                }
                else
                {
                    if (w.dunTarget)
                        btActStatus().motion = 18;
                    btActStatus().effectState = 0;
                    btActStatus().motion = 0;
                    btActStatus().attackRunning = 0;
                    btActStatus().lungeSpeed = 0.0f;
                    btActStatus().lungeDecay = 0.0f;
                }
            }
        }
        if (btActStatus().attackKind == 39)
        {
            if (motionFrame >= Float(699) && motionFrame <= 699.5f)
            {
                btActStatus().lungeSpeed = 0.0f;
                btActStatus().lungeDecay = 0.0f;
            }
            if (!CGamePad_On(GamePad, actionButtons(actions::Attack)))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 39;
            Float endFrame = Float(charaMain().motion.motionInfo[39].endFrame);
            btActStatus().comboWindow = 1;
            if (motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
            {
                if (w.dunTarget)
                    btActStatus().motion = 18;
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                btActStatus().lungeSpeed = 0.0f;
                btActStatus().lungeDecay = 0.0f;
            }
        }
        if (btActStatus().attackKind == 13)
        {
            if (!CGamePad_On(GamePad, actionButtons(actions::Attack)))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 13;
            if (btActStatus().buttonReleased)
            {
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                if (w.dunTarget)
                    btActStatus().motion = 18;
            }
            Float endFrame = Float(charaMain().motion.motionInfo[13].endFrame);
            if (motionFrame >= endFrame - 2.0f && motionFrame <= endFrame)
            {
                btActStatus().motion = 14;
                btActStatus().attackKind = 14;
                SndSePlay(422, -1, 0);
            }
        }
        if (btActStatus().attackKind == 14)
        {
            if (!CGamePad_On(GamePad, actionButtons(actions::Attack)))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 14;
            if (!w.ungagaStateSet)
            {
                w.ungagaState = 0;
                w.ungagaStateSet = 1;
            }
            w.ungagaState++;
            if (w.ungagaState >= 30)
            {
                SndSeSeqPlayStop(402, 30, 1);
                w.ungagaState = 0;
                getFramePos(charaMain().rootFrame, "weapon", framePos);
                getCharacterVector(out, 0.0f);
                out->x += framePos->x;
                out->y += framePos->y;
                out->z += framePos->z;
                CSHOT_EFFECT_Set(w.dunShotEffect, framePos, out, 4, 2, 0, 0, -1);
                CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, AddressOf(w.nowWeaponHave, vsValues[0]));
                CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, w.nowWeaponHave->statusFlags);
                int weaponElementAttr = GetWeaponElementAttr(w.nowWeaponHave->element);
                CSHOT_EFFECT_SetAttribute(w.dunShotEffect, weaponElementAttr);
                int damages = fptosi(1.5f * Float(attack));
                CSHOT_EFFECT_SetDmg(w.dunShotEffect, damages);
                CSHOT_EFFECT_SetWait(w.dunShotEffect, 45);
                SwordDmgCheck1(0.8f, 0);
            }
            if (btActStatus().buttonReleased)
            {
                btActStatus().motion = 15;
                btActStatus().attackKind = 15;
            }
        }
        if (btActStatus().attackKind != 15)
            return;
        btActStatus().motion = 15;
        Float endFrame = Float(charaMain().motion.motionInfo[15].endFrame);
        if (motionFrame < endFrame - 2.0f)
            return;
        if (motionFrame > endFrame)
            return;
        btActStatus().effectState = 0;
        btActStatus().motion = 0;
        btActStatus().attackRunning = 0;
        if (w.dunTarget)
            btActStatus().motion = 18;
        CSHOT_EFFECT_EndEffect(w.dunShotEffect);
    }

    // void ToanKey_On(): Toan's attack started by the keys (the battle told: dunBattleTold).
    DC_FUNCTION(0x241450, "ToanKey_On__Fv", void, ToanKey_On, ())
    {
        Frame<0x20> frame;
        Pointer<FVector> rotation(frame + 0x10);
        if (btActStatus().attackCooldown > 0)
            return;
        if (!btActStatus().attackRunning)
        {
            btActStatus().comboTimer = 0;
            btActStatus().attackKind = 36;
            btActStatus().attackRunning = 1;
            btActStatus().buttonReleased = 0;
            btActStatus().attackScale = 1.0f;
            btActStatus().effectStarted = 0;
            world().dunBattleTold = 1;
            charaMain().motion.state.time = 136.0f;
            btActStatus().comboWindow = 0;
            btActStatus().comboQueued = 0;
            btActStatus().sinceAttack = 0;
            CObject_GetRotation2(CharaMain, rotation);
            btActStatus().attackFacing = rotation->y;
            return;
        }
        if (btActStatus().attackKind == 36 && btActStatus().comboWindow && btActStatus().gauge >= 20.0f)
        {
            btActStatus().comboQueued = 1;
            btActStatus().comboTimer = 0;
        }
        if (btActStatus().attackKind == 37 && btActStatus().comboWindow && btActStatus().gauge >= 20.0f)
        {
            btActStatus().comboQueued = 1;
            btActStatus().comboTimer = 0;
        }
        if (btActStatus().attackKind == 38 && btActStatus().comboWindow && btActStatus().gauge >= 20.0f)
        {
            btActStatus().comboQueued = 1;
            btActStatus().comboTimer = 0;
        }
        if (btActStatus().attackKind != 39)
            return;
        if (!btActStatus().comboWindow)
            return;
        if (btActStatus().gauge < 20.0f)
            return;
        btActStatus().comboQueued = 1;
        btActStatus().comboTimer = 0;
    }

    // void ToanKey_Play(): Toan's attack by the keys: its combo, swings, shots and effects.
    DC_FUNCTION(0x241690, "ToanKey_Play__Fv", void, ToanKey_Play, ())
    {
        Frame<0x110> frame;
        Pointer<ToanKeyPlayFrame> toanKeyPlayFrame(frame + 0x0);
        Pointer<FVector> pos(frame + 0x40);
        Pointer<FVector> position(frame + 0x50);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> rotation(frame + 0x80);
        Pointer<FMatrix> rotation2(frame + 0x90);
        Pointer<FVector> position2(frame + 0xd0);
        Pointer<FVector> out(frame + 0xe0);
        Pointer<FVector> vector2(frame + 0xf0);
        Pointer<FVector> vector3(frame + 0x100);
        World &w = world();
        Float motionFrame = charaMain().motion.state.time;
        int attack = w.nowWeaponHave->attack;
        if (StatusErrCheck(8))
            attack = attack << 1;
        getFramePos(w.dunPlayerChara->rootFrame, "dcol1", pos);
        sceVu0CopyVector(position, AddressOf(CharaMain, position));
        if (motionFrame >= Float(825) && motionFrame <= 828.0f)
        {
            CCollisionData_Set(w.dunCollision, pos, attack, 1, 2.8f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 0);
            CCollisionData_SetKickBack(w.dunCollision, position, 1.2f, 0.2f, 2);
        }
        if (motionFrame >= Float(833) && motionFrame <= Float(835))
        {
            CCollisionData_Set(w.dunCollision, pos, attack, 1, 5.3f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 0);
            CCollisionData_SetKickBack(w.dunCollision, position, 1.2f, 0.2f, 2);
        }
        if (motionFrame >= Float(842) && motionFrame <= 844.0f)
        {
            CCollisionData_Set(w.dunCollision, pos, attack, 1, 6.2f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 0);
            CCollisionData_SetKickBack(w.dunCollision, position, 1.5f, 0.3f, 2);
        }
        if (motionFrame >= Float(851) && motionFrame <= Float(854))
        {
            CCollisionData_Set(w.dunCollision, pos, attack, 1, 6.2f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 0);
            CCollisionData_SetKickBack(w.dunCollision, position, 2.0f, 0.4f, 2);
        }
        if (motionFrame >= Float(862) && motionFrame <= Float(866))
        {
            attack = fptosi(Float(attack) * 1.8f);
            CCollisionData_Set(w.dunCollision, pos, attack, 1, 6.2f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 0);
            CCollisionData_SetKickBack(w.dunCollision, position, 3.0f, 0.3f, 2);
        }
        if (motionFrame >= 193.0f && motionFrame <= 196.0f)
        {
            attack = int(Double(attack) * 1.5);
            CCollisionData_Set(w.dunCollision, pos, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(2, 0);
            CCollisionData_SetKickBack(w.dunCollision, position, 3.0f, 0.3f, 2);
        }
        if (motionFrame >= 720.0f && motionFrame <= Float(722))
        {
            attack = int(Double(attack) * 1.5);
            CCollisionData_Set(w.dunCollision, pos, attack, 1, 12.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(3, 0);
            CCollisionData_SetKickBack(w.dunCollision, position, 3.0f, 0.3f, 2);
        }
        copyBytes(AddressOf(toanKeyPlayFrame, keys[0]), 0x2965c0 /* "%" */, 16);
        for (int key = 0; turn(key < 4); key++)
        {
            Pointer<MotionInfo> keyData = charaMain().motion.motionInfo;
            if (Float(keyData[toanKeyPlayFrame->keys[key]].startFrame) < motionFrame && Float(keyData[toanKeyPlayFrame->keys[key]].endFrame) > motionFrame)
                btActStatus().gaugeGainBlock = 1;
        }
        sound_play(Float(825), 825.3f, motionFrame, 400);
        sound_play(Float(833), 833.3f, motionFrame, 401);
        sound_play(Float(842), 842.3f, motionFrame, 400);
        sound_play(852.0f, 852.3f, motionFrame, 400);
        sound_play(864.0f, 864.3f, motionFrame, 401);
        sound_play(193.0f, 193.3f, motionFrame, 401);
        sound_play(Float(717), 717.3f, motionFrame, 401);
        sound_play(Float(825), 825.3f, motionFrame, 420);
        sound_play(Float(833), 833.3f, motionFrame, 421);
        sound_play(Float(842), 842.3f, motionFrame, 421);
        sound_play(852.0f, 852.3f, motionFrame, 420);
        sound_play(864.0f, 864.3f, motionFrame, 422);
        *vector = {0.0f, 0.0f, 1.0f, 1.0f};
        CFrame_GetRotation(charaMain().rootFrame, rotation);
        sceVu0UnitMatrix(rotation2);
        sceVu0RotMatrixY(rotation2, rotation2, rotation->y);
        sceVu0ApplyMatrix(AddressOf(g_BtActStatus, lungeX), rotation2, vector);
        if (btActStatus().attackKind == 36)
        {
            if (motionFrame >= 820.0f && motionFrame <= 820.5f)
            {
                btActStatus().lungeSpeed = 0.17f;
                btActStatus().lungeDecay = 0.0f;
            }
            btActStatus().motion = 36;
            if (!CGamePad_On(GamePad, actionButtons(actions::Attack)))
                btActStatus().buttonReleased = 1;
            Float endFrame = Float(charaMain().motion.motionInfo[36].endFrame);
            if (motionFrame >= 824.0f && motionFrame <= Float(825))
                CWeaponEffect_Set(g_CWeaponFx, 8, 32.0f, 64.0f);
            btActStatus().comboWindow = 1;
            if (motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
            {
                if (!btActStatus().buttonReleased)
                {
                    btActStatus().attackKind = 14;
                    btActStatus().motion = 14;
                    btActStatus().gauge = 0.0f;
                    btActStatus().lungeSpeed = 0.0f;
                }
                else if (btActStatus().comboQueued == 1)
                {
                    Float gauge = btActStatus().gauge - 25.0f;
                    btActStatus().gauge = gauge;
                    if (gauge <= 0.0f)
                        btActStatus().gauge = 0.0f;
                    btActStatus().attackKind = 37;
                    btActStatus().motion = 37;
                    w.dunBattleTold = 1;
                    CFrame_SearchFrame(charaMain().rootFrame, "dcol1");
                    btActStatus().sinceAttack = 0;
                    btActStatus().attackFacing = atan2f(btActStatus().moveX, btActStatus().moveZ);
                }
                else
                {
                    if (w.dunTarget)
                        btActStatus().motion = 18;
                    btActStatus().effectState = 0;
                    btActStatus().motion = 0;
                    btActStatus().attackRunning = 0;
                    btActStatus().lungeSpeed = 0.0f;
                    btActStatus().lungeDecay = 0.0f;
                    btActStatus().attackCooldown = 15;
                }
                btActStatus().comboWindow = 0;
                btActStatus().comboQueued = 0;
            }
        }
        if (btActStatus().attackKind == 37)
        {
            if (btActStatus().moveDist > 0.0f)
            {
                Float facing = unitRotation(charaMain().rootFrame, btActStatus().attackFacing);
                CFrame_SetRotation(charaMain().rootFrame, 0.0f, facing, 0.0f);
            }
            btActStatus().motion = 37;
            Float endFrame = Float(charaMain().motion.motionInfo[37].endFrame);
            if (motionFrame >= 832.0f && motionFrame <= Float(833))
                CWeaponEffect_Set(g_CWeaponFx, 10, 32.0f, 32.0f);
            btActStatus().comboWindow = 1;
            if (motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
            {
                if (btActStatus().comboQueued == 1)
                {
                    Float gauge = btActStatus().gauge - 25.0f;
                    btActStatus().gauge = gauge;
                    if (gauge <= 0.0f)
                        btActStatus().gauge = 0.0f;
                    btActStatus().attackKind = 38;
                    btActStatus().motion = 38;
                    w.dunBattleTold = 1;
                    CFrame_SearchFrame(charaMain().rootFrame, "dcol1");
                    btActStatus().sinceAttack = 0;
                    btActStatus().attackFacing = atan2f(btActStatus().moveX, btActStatus().moveZ);
                }
                else
                {
                    if (w.dunTarget)
                        btActStatus().motion = 18;
                    btActStatus().effectState = 0;
                    btActStatus().motion = 0;
                    btActStatus().attackRunning = 0;
                    btActStatus().lungeSpeed = 0.0f;
                    btActStatus().lungeDecay = 0.0f;
                }
                btActStatus().comboWindow = 0;
                btActStatus().comboQueued = 0;
            }
        }
        if (btActStatus().attackKind == 38)
        {
            if (btActStatus().moveDist > 0.0f)
            {
                Float facing = unitRotation(charaMain().rootFrame, btActStatus().attackFacing);
                CFrame_SetRotation(charaMain().rootFrame, 0.0f, facing, 0.0f);
            }
            btActStatus().motion = 38;
            Float endFrame = Float(charaMain().motion.motionInfo[38].endFrame);
            if (motionFrame >= Float(841) && motionFrame <= 841.5f)
                CWeaponEffect_Set(g_CWeaponFx, 8, 32.0f, 64.0f);
            btActStatus().comboWindow = 1;
            if (motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
            {
                if (btActStatus().comboQueued == 1)
                {
                    Float gauge = btActStatus().gauge - 25.0f;
                    btActStatus().gauge = gauge;
                    if (gauge <= 0.0f)
                        btActStatus().gauge = 0.0f;
                    btActStatus().attackKind = 39;
                    btActStatus().motion = 39;
                    w.dunBattleTold = 1;
                    CFrame_SearchFrame(charaMain().rootFrame, "dcol1");
                    btActStatus().sinceAttack = 0;
                    btActStatus().attackFacing = atan2f(btActStatus().moveX, btActStatus().moveZ);
                }
                else
                {
                    if (w.dunTarget)
                        btActStatus().motion = 18;
                    btActStatus().effectState = 0;
                    btActStatus().motion = 0;
                    btActStatus().attackRunning = 0;
                    btActStatus().lungeSpeed = 0.0f;
                    btActStatus().lungeDecay = 0.0f;
                }
                btActStatus().comboWindow = 0;
                btActStatus().comboQueued = 0;
            }
        }
        if (btActStatus().attackKind == 39)
        {
            if (btActStatus().moveDist > 0.0f)
            {
                Float facing = unitRotation(charaMain().rootFrame, btActStatus().attackFacing);
                CFrame_SetRotation(charaMain().rootFrame, 0.0f, facing, 0.0f);
            }
            btActStatus().motion = 39;
            Float endFrame = Float(charaMain().motion.motionInfo[39].endFrame);
            if (motionFrame >= Float(849) && motionFrame <= 849.5f)
                CWeaponEffect_Set(g_CWeaponFx, 10, 32.0f, 32.0f);
            btActStatus().comboWindow = 1;
            if (motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
            {
                if (btActStatus().comboQueued == 1)
                {
                    Float gauge = btActStatus().gauge - 25.0f;
                    btActStatus().gauge = gauge;
                    if (gauge <= 0.0f)
                        btActStatus().gauge = 0.0f;
                    btActStatus().attackKind = 40;
                    btActStatus().motion = 40;
                    w.dunBattleTold = 1;
                    CFrame_SearchFrame(charaMain().rootFrame, "dcol1");
                    btActStatus().sinceAttack = 0;
                }
                else
                {
                    if (w.dunTarget)
                        btActStatus().motion = 18;
                    btActStatus().effectState = 0;
                    btActStatus().motion = 0;
                    btActStatus().attackRunning = 0;
                    btActStatus().lungeSpeed = 0.0f;
                    btActStatus().lungeDecay = 0.0f;
                }
                btActStatus().comboWindow = 0;
                btActStatus().comboQueued = 0;
            }
        }
        if (btActStatus().attackKind == 40)
        {
            if (motionFrame >= 867.5f && motionFrame <= 868.0f)
            {
                btActStatus().lungeSpeed = 0.0f;
                btActStatus().lungeDecay = 0.0f;
            }
            btActStatus().motion = 40;
            if (motionFrame >= Float(861) && motionFrame <= 861.5f)
                CWeaponEffect_Set(g_CWeaponFx, 14, 24.0f, 32.0f);
            Float endFrame = Float(charaMain().motion.motionInfo[40].endFrame);
            if (motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
            {
                if (w.dunTarget)
                    btActStatus().motion = 18;
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                btActStatus().lungeSpeed = 0.0f;
                btActStatus().lungeDecay = 0.0f;
                btActStatus().comboWindow = 0;
                btActStatus().comboQueued = 0;
            }
        }
        if (btActStatus().attackKind == 14)
        {
            if (!CGamePad_On(GamePad, actionButtons(actions::Attack)))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 14;
            Float attackScale = btActStatus().attackScale + 0.016666668f;
            btActStatus().attackScale = attackScale;
            if (attackScale >= 1.5f && !btActStatus().effectStarted)
            {
                btActStatus().effectStarted = 1;
                setUnitAmbientAnime(15.0f, 1.0f, 0.0f, 122.0f, 208.0f);
            }
            if (w.dunStatus->specialSkills[0] && btActStatus().attackScale >= 2.5f && btActStatus().effectStarted == 1)
            {
                btActStatus().effectStarted = 2;
                setUnitAmbientAnime(15.0f, 1.0f, 0.0f, 122.0f, 208.0f);
            }
            if (btActStatus().buttonReleased == 1)
            {
                attackScale = btActStatus().attackScale;
                if (attackScale < 1.5f)
                {
                    if (w.dunTarget)
                        btActStatus().motion = 18;
                    btActStatus().effectState = 0;
                    btActStatus().motion = 0;
                    btActStatus().attackRunning = 0;
                }
                else
                {
                    int flag = 0;
                    if (w.dunStatus->specialSkills[0] && attackScale >= 2.5f)
                        flag = 1;
                    if (attackScale >= 3.0f)
                        btActStatus().attackScale = 3.0f;
                    if (!flag)
                    {
                        btActStatus().attackKind = 15;
                        btActStatus().motion = 15;
                        w.dunBattleTold = 1;
                        SwordDmgCheck1(2.0f, 0);
                    }
                    if (flag)
                    {
                        *out = {0.0001f, 0.9998f, 0.0001f, 1.0f};
                        sceVu0CopyVector(position2, AddressOf(CharaMain, position));
                        CSHOT_EFFECT_Set(w.dunShotEffect, position2, out, 0, -1, 0, 0, -1);
                        CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, AddressOf(w.nowWeaponHave, vsValues[0]));
                        CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, w.nowWeaponHave->statusFlags);
                        int damages = fptosi(1.5f * Float(attack));
                        CSHOT_EFFECT_SetDmg(w.dunShotEffect, damages);
                        CSHOT_EFFECT_SetWait(w.dunShotEffect, 45);
                        int weaponElementAttr = GetWeaponElementAttr(w.nowWeaponHave->element);
                        CSHOT_EFFECT_SetAttribute(w.dunShotEffect, weaponElementAttr);
                        SwordDmgCheck1(3.0f, 0);
                        btActStatus().attackKind = 24;
                        btActStatus().motion = 24;
                        w.dunBattleTold = 1;
                        SndSePlay(423, -1, 0);
                    }
                }
            }
        }
        if (btActStatus().attackKind == 24)
        {
            if (motionFrame >= 720.0f && motionFrame <= 720.5f)
                CWeaponEffect_Set(g_CWeaponFx, 30, 28.0f, 16.0f);
            btActStatus().attackGuard = 6000;
            btActStatus().attackProtect = 1;
            btActStatus().padOn = 0;
            btActStatus().motion = 24;
            Float endFrame = Float(charaMain().motion.motionInfo[24].endFrame);
            if (motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
            {
                if (w.dunTarget)
                    btActStatus().motion = 18;
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                btActStatus().attackGuard = 0;
                btActStatus().attackProtect = 0;
                btActStatus().padOn = 1;
            }
        }
        if (btActStatus().attackKind == 15)
        {
            btActStatus().motion = 15;
            btActStatus().attackGuard = 6000;
            btActStatus().attackProtect = 1;
            btActStatus().padOn = 0;
            if (motionFrame >= 187.0f && motionFrame < 188.0f)
            {
                sceVu0CopyVector(vector2, AddressOf(CharaMain, position));
                getCharacterVector(vector3, 0.0f);
                sceVu0ScaleVectorXYZ(vector3, vector3, 16.0f);
                vector3->x += vector2->x;
                vector3->y = vector2->y;
                vector3->z += vector2->z;
                btActStatus().jumping = 1;
                ParabolicInitialVector(AddressOf(g_BtActStatus, jumpVelX), vector2, vector3, 0.1f, 40.0f);
                btActStatus().jumpVelZ = 0.0f;
                btActStatus().jumpVelX = 0.0f;
            }
            Pointer<MotionInfo> keyData = charaMain().motion.motionInfo;
            Float endFrame = Float(keyData[15].endFrame);
            if (motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
            {
                btActStatus().attackKind = 16;
                btActStatus().motion = 16;
                w.dunBattleTold = 1;
                charaMain().motion.state.time = Float(keyData[16].startFrame);
            }
        }
        if (btActStatus().attackKind == 16)
        {
            btActStatus().motion = 16;
            if (btActStatus().jumpVelY <= -0.4f)
            {
                btActStatus().attackKind = 3;
                w.dunBattleTold = 1;
                CWeaponEffect_Set(g_CWeaponFx, 20, 16.0f, 64.0f);
                charaMain().motion.state.time = Float(charaMain().motion.motionInfo[3].startFrame);
                SndSePlay(422, -1, 0);
            }
        }
        if (btActStatus().attackKind == 3)
        {
            btActStatus().motion = 3;
            Pointer<MotionInfo> keyData = charaMain().motion.motionInfo;
            Float endFrame = Float(keyData[3].endFrame);
            if (motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
            {
                btActStatus().attackKind = 25;
                w.dunBattleTold = 1;
                charaMain().motion.state.time = Float(keyData[25].startFrame);
            }
        }
        if (btActStatus().attackKind == 25)
        {
            btActStatus().motion = 25;
            if (btActStatus().groundGap < 2.0f)
            {
                btActStatus().attackKind = 17;
                btActStatus().jumping = 0;
                w.dunBattleTold = 1;
                charaMain().motion.state.time = Float(charaMain().motion.motionInfo[17].startFrame);
            }
        }
        if (btActStatus().attackKind != 17)
            return;
        btActStatus().motion = 17;
        Float endFrame = Float(charaMain().motion.motionInfo[17].endFrame);
        if (motionFrame < endFrame - 1.0f)
            return;
        if (motionFrame > endFrame)
            return;
        if (w.dunTarget)
            btActStatus().motion = 18;
        btActStatus().effectState = 0;
        btActStatus().motion = 0;
        btActStatus().attackRunning = 0;
        btActStatus().attackGuard = 0;
        btActStatus().attackProtect = 0;
        btActStatus().padOn = 1;
    }

    // void UngagaKey_On(): Ungaga's attack started by the keys.
    DC_FUNCTION(0x2430e0, "UngagaKey_On__Fv", void, UngagaKey_On, ())
    {
        Frame<0x20> frame;
        Pointer<FVector> rotation(frame + 0x10);
        World &w = world();
        if (btActStatus().attackCooldown > 0)
            return;
        w.dunStatus->specialSkills[4] = 1;
        if (btActStatus().attackRunning)
        {
            if (btActStatus().attackKind == 37 && btActStatus().comboWindow && btActStatus().gauge >= 40.0f)
            {
                btActStatus().comboQueued = 1;
                btActStatus().comboTimer = 0;
            }
            if (btActStatus().attackKind != 38)
                return;
            if (!btActStatus().comboWindow)
                return;
            if (btActStatus().gauge < 40.0f)
                return;
            btActStatus().comboQueued = 1;
            btActStatus().comboTimer = 0;
            return;
        }
        btActStatus().comboTimer = 0;
        btActStatus().attackKind = 37;
        btActStatus().attackRunning = 1;
        btActStatus().buttonReleased = 0;
        btActStatus().attackScale = 1.0f;
        btActStatus().effectStarted = 0;
        w.dunBattleTold = 1;
        charaMain().motion.state.time = 136.0f;
        btActStatus().comboWindow = 0;
        btActStatus().comboQueued = 0;
        btActStatus().sinceAttack = 0;
        CObject_GetRotation2(CharaMain, rotation);
        btActStatus().attackFacing = rotation->y;
    }

    // void GoroKey_On(): Goro's attack started by the keys.
    DC_FUNCTION(0x244050, "GoroKey_On__Fv", void, GoroKey_On, ())
    {
        Frame<0x20> frame;
        Pointer<FVector> rotation(frame + 0x10);
        if (btActStatus().attackRunning)
            return;
        if (btActStatus().gauge < 100.0f)
            return;
        btActStatus().attackKind = 36;
        btActStatus().attackRunning = 1;
        btActStatus().buttonReleased = 0;
        btActStatus().attackScale = 1.0f;
        btActStatus().gauge = 0.0f;
        btActStatus().effectStarted = 0;
        world().dunBattleTold = 1;
        charaMain().motion.state.time = 136.0f;
        btActStatus().comboWindow = 0;
        btActStatus().comboQueued = 0;
        btActStatus().sinceAttack = 0;
        CObject_GetRotation2(CharaMain, rotation);
        btActStatus().attackFacing = rotation->y;
    }

    // void GoroKey_Play(): Goro's attack by the keys: its charge, swing and effects.
    DC_FUNCTION(0x244130, "GoroKey_Play__Fv", void, GoroKey_Play, ())
    {
        Frame<0xe0> frame;
        Pointer<FVector> out(frame + 0x40);
        Pointer<FVector> position(frame + 0x50);
        Pointer<FVector> position2(frame + 0x60);
        Pointer<FVector> vector(frame + 0x70);
        Pointer<FVector> rotation(frame + 0x80);
        Pointer<FMatrix> rotation2(frame + 0x90);
        Pointer<FVector> rotation3(frame + 0xd0);
        World &w = world();
        Float motionFrame = charaMain().motion.state.time;
        int attack = w.nowWeaponHave->attack;
        if (StatusErrCheck(8))
            attack = attack << 1;
        *out = {0.001f, 1.0f, 0.001f, 1.0f};
        getFramePos(w.dunPlayerChara->rootFrame, "dcol0", position);
        sceVu0CopyVector(position2, AddressOf(CharaMain, position));
        if (motionFrame >= 99.0f && motionFrame <= 102.0f)
        {
            CCollisionData_Set(w.dunCollision, position, attack, 1, 5.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 2);
            CCollisionData_SetKickBack(w.dunCollision, position2, 2.5f, 0.1f, 2);
        }
        if (motionFrame >= 462.0f && motionFrame <= 482.0f)
        {
            attack = int(Double(attack) * 1.5);
            CCollisionData_Set(w.dunCollision, position, attack, 1, 5.0f, 0.0f, 2, 2, 0, 0);
            w.dunCollision->entries[w.dunCollision->lastSet].weapon = AddressOf(w.nowWeaponHave, vsValues[0]).address;
            w.dunCollision->entries[w.dunCollision->lastSet].weaponStatus = w.nowWeaponHave->statusFlags;
            Pointer<CCollisionData> dunCollision = w.dunCollision;
            int weaponElementAttr = GetWeaponElementAttr(w.nowWeaponHave->element);
            dunCollision->entries[dunCollision->lastSet].attribute = weaponElementAttr;
            dunCollision = w.dunCollision;
            dunCollision->entries[dunCollision->lastSet].tagKind = 2;
            dunCollision->entries[dunCollision->lastSet].tagId = 1;
        }
        if (motionFrame >= 482.0f && motionFrame < 482.4f)
        {
            CSHOT_EFFECT_Set(w.dunShotEffect, position, out, 2, -1, 0, 0, -1);
            CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, w.nowWeaponHave->statusFlags);
            CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, AddressOf(w.nowWeaponHave, vsValues[0]));
            int damages = fptosi(1.2f * Float(attack));
            CSHOT_EFFECT_SetDmg(w.dunShotEffect, damages);
            CSHOT_EFFECT_SetWait(w.dunShotEffect, 45);
            int weaponElementAttr = GetWeaponElementAttr(w.nowWeaponHave->element);
            CSHOT_EFFECT_SetAttribute(w.dunShotEffect, weaponElementAttr);
            CCollisionData_SetKickBack(w.dunCollision, position2, 2.5f, 0.1f, 2);
            btActStatus().shakeAmount = 8.0f;
            btActStatus().shakeDecay = 0.1f;
            btActStatus().shakeFrames = 30;
        }
        if (motionFrame >= 103.0f && motionFrame < 103.4f)
        {
            btActStatus().shakeAmount = 2.0f;
            btActStatus().shakeDecay = 0.01f;
            btActStatus().shakeFrames = 20;
        }
        if (motionFrame >= 98.0f && motionFrame < 98.3f)
            SndSePlay(420, -1, 0);
        if (motionFrame >= Float(471) && motionFrame < 471.4f)
            SndSePlay(421, -1, 0);
        if (motionFrame >= Float(471) && motionFrame < 471.4f)
            SndSePlay(402, -1, 0);
        if (motionFrame >= 478.0f && motionFrame < 478.4f)
            SndSePlay(402, -1, 0);
        if (motionFrame >= Float(481) && motionFrame < 481.4f)
            SndSePlay(403, -1, 0);
        *vector = {0.0f, 0.0f, 1.0f, 1.0f};
        CFrame_GetRotation(charaMain().rootFrame, rotation);
        sceVu0UnitMatrix(rotation2);
        sceVu0RotMatrixY(rotation2, rotation2, rotation->y);
        sceVu0ApplyMatrix(AddressOf(g_BtActStatus, lungeX), rotation2, vector);
        if (btActStatus().attackKind == 36)
        {
            if (motionFrame >= 94.5f && motionFrame <= 95.0f)
            {
                btActStatus().lungeSpeed = 0.25f;
                btActStatus().lungeDecay = 0.01f;
            }
            btActStatus().motion = 36;
            if (!CGamePad_On(GamePad, actionButtons(actions::Attack)))
                btActStatus().buttonReleased = 1;
            Float endFrame = Float(charaMain().motion.motionInfo[36].endFrame);
            btActStatus().comboWindow = 1;
            if (motionFrame >= 95.0f && motionFrame <= 95.5f && !btActStatus().buttonReleased)
            {
                btActStatus().buttonReleased = 0;
                btActStatus().motion = 13;
                btActStatus().attackKind = 13;
                btActStatus().lungeSpeed = 0.0f;
                btActStatus().lungeDecay = 0.0f;
                return;
            }
            if (motionFrame >= endFrame - 1.0f && motionFrame <= endFrame)
            {
                if (w.dunTarget)
                    btActStatus().motion = 18;
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                btActStatus().lungeSpeed = 0.0f;
                btActStatus().lungeDecay = 0.0f;
                btActStatus().comboWindow = 0;
                btActStatus().comboQueued = 0;
            }
        }
        if (btActStatus().attackKind == 13)
        {
            btActStatus().buttonReleased++;
            int buttonReleased = btActStatus().buttonReleased;
            if (buttonReleased >= 45)
            {
                if (buttonReleased == 45)
                    setUnitAmbientAnime(15.0f, 1.0f, 0.0f, 122.0f, 208.0f);
                btActStatus().buttonReleased = 46;
            }
            btActStatus().motion = 13;
            if (!CGamePad_On(GamePad, actionButtons(actions::Attack)))
            {
                if (btActStatus().buttonReleased < 45)
                {
                    btActStatus().attackRunning = 1;
                    btActStatus().buttonReleased = 0;
                    btActStatus().attackScale = 1.0f;
                    btActStatus().gauge -= 15.0f;
                    btActStatus().effectStarted = 0;
                    btActStatus().comboWindow = 0;
                    btActStatus().comboQueued = 0;
                    btActStatus().sinceAttack = 0;
                    CObject_GetRotation2(CharaMain, rotation3);
                    btActStatus().attackFacing = rotation3->y;
                    btActStatus().attackKind = 36;
                }
                else
                {
                    btActStatus().attackKind = 14;
                    btActStatus().gauge = 0.0f;
                    btActStatus().attackGuard = 1;
                    btActStatus().attackProtect = 1;
                    btActStatus().padOn = 0;
                    btActStatus().attackGuard = 999;
                    SwordDmgCheck1(2.0f, 0);
                    SndSePlay(264, -1, 0);
                }
            }
        }
        if (btActStatus().attackKind != 14)
            return;
        btActStatus().motion = 14;
        Float endFrame = Float(charaMain().motion.motionInfo[14].endFrame);
        if (motionFrame < endFrame - 1.0f)
            return;
        if (motionFrame > endFrame)
            return;
        btActStatus().effectState = 0;
        btActStatus().motion = 0;
        btActStatus().attackRunning = 0;
        btActStatus().attackGuard = 0;
        btActStatus().attackProtect = 0;
        btActStatus().attackGuard = 0;
        btActStatus().padOn = 1;
        if (!w.dunTarget)
            return;
        btActStatus().motion = 18;
    }

    // void basic_damage(int, int): a hit's basic damage set.
    DC_FUNCTION(0x241370, "basic_damage__Fii", void, basic_damage, (int tagId, int tagKind))
    {
        World &w = world();
        w.dunCollision->entries[w.dunCollision->lastSet].weapon = AddressOf(w.nowWeaponHave, vsValues[0]).address;
        w.dunCollision->entries[w.dunCollision->lastSet].weaponStatus = w.nowWeaponHave->statusFlags;
        Pointer<CCollisionData> dunCollision = w.dunCollision;
        int weaponElementAttr = GetWeaponElementAttr(w.nowWeaponHave->element);
        dunCollision->entries[dunCollision->lastSet].attribute = weaponElementAttr;
        dunCollision = w.dunCollision;
        dunCollision->entries[dunCollision->lastSet].tagKind = tagKind;
        dunCollision->entries[dunCollision->lastSet].tagId = tagId;
    }

    // GetFishFileName(int): a leaf (no calls).
    DC_FUNCTION(0x2412e0, "GetFishFileName__Fi", int, GetFishFileName, (int fishNo))
    {
        if (fishNo >= 0 && fishNo < 18)
            return name[fishNo];
        return 0;
    }

    // sound_play(float, float, float, int): it calls SndSePlay.
    DC_FUNCTION(0x241320, "sound_play__Ffffi", void, sound_play, (Float fromFrame, Float toFrame, Float motionFrame, int se))
    {
        if (motionFrame < fromFrame)
            return;
        if (motionFrame > toFrame)
            return;
        SndSePlay(se, -1, 0);
    }
}
