// The characters' attacks by the keys (UngagaKey_Play): their state left guest RAM for the native world (world.h).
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
    }

    // void UngagaKey_Play(): Ungaga's attack by the keys: its charge, swing and effects (ungagaState, its first-call
    // byte).
    DC_FUNCTION(0x243260, "UngagaKey_Play__Fv", void, UngagaKey_Play, ())
    {
        Frame<0xf0> frame;
        World &w = world();
        Float motionFrame = asFloat(charaMain().motionFrame);
        getFramePos(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x29fd80, frame + 0x30);
        getFramePos(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x29fd78, frame + 0x40);
        sceVu0CopyVector(frame + 0x50, 0x1ea1d30);
        int attack = int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->attack);
        if (StatusErrCheck(8))
            attack = attack << 1;
        if (motionFrame >= Float(674) && motionFrame <= Float(677))
        {
            CCollisionData_Set(w.dunCollision, frame + 0x30, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 4);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x50, asFloat(*Pointer<uint32_t>(0x2a1af8)), asFloat(*Pointer<uint32_t>(0x2a1870)), 2);
            CCollisionData_Set(w.dunCollision, frame + 0x40, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 4);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x50, asFloat(*Pointer<uint32_t>(0x2a1af8)), asFloat(*Pointer<uint32_t>(0x2a1870)), 2);
        }
        if (motionFrame >= Float(686) && motionFrame <= 692.0f)
        {
            CCollisionData_Set(w.dunCollision, frame + 0x30, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 4);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x50, 1.5f, asFloat(*Pointer<uint32_t>(0x2a1870)), 2);
            CCollisionData_Set(w.dunCollision, frame + 0x40, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 4);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x50, 1.5f, asFloat(*Pointer<uint32_t>(0x2a1870)), 2);
        }
        if (motionFrame >= 700.0f && motionFrame <= 704.0f)
        {
            CCollisionData_Set(w.dunCollision, frame + 0x30, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 4);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x50, 2.0f, asFloat(*Pointer<uint32_t>(0x2a1870)), 2);
            CCollisionData_Set(w.dunCollision, frame + 0x40, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 4);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x50, 2.0f, asFloat(*Pointer<uint32_t>(0x2a1870)), 2);
        }
        int n = frame + 0xe0;
        Float key2 = asFloat(ungagaKeyTable().key2);
        *Pointer<uint64_t>(n) = *Pointer<uint64_t>(0x2965f0);
        Member(UngagaKeyPlayFrame, keys[2], uint32_t(n + 8)) = key2.bits;
        for (int i = 0; turn(i < 3); i++)
        {
            int n2 = charaMain().keyData + (Pointer<UngagaKeyPlayFrame>(frame + 0)->keys[i] << 4);
            if (Float(int(*Pointer<uint32_t>(n2))) < motionFrame && Float(int(*Pointer<uint32_t>(n2 + 4))) > motionFrame)
                btActStatus().gaugeGainBlock = 1;
        }
        if (motionFrame >= Float(674) && motionFrame <= asFloat(*Pointer<uint32_t>(0x2a1cf0)))
            CWeaponEffect_Set(0x1e58f40, 16, 16.0f, 64.0f);
        if (motionFrame >= Float(686) && motionFrame <= asFloat(*Pointer<uint32_t>(0x2a1cf4)))
            CWeaponEffect_Set(0x1e58f40, 16, 16.0f, 64.0f);
        if (motionFrame >= Float(699) && motionFrame <= asFloat(*Pointer<uint32_t>(0x2a1cf8)))
            CWeaponEffect_Set(0x1e58f40, 16, 16.0f, 64.0f);
        sound_play(Float(675), asFloat(*Pointer<uint32_t>(0x2a1cfc)), motionFrame, 420);
        sound_play(Float(687), asFloat(*Pointer<uint32_t>(0x2a1d00)), motionFrame, 421);
        sound_play(700.0f, asFloat(*Pointer<uint32_t>(0x2a1d04)), motionFrame, 421);
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x296600);
        CFrame_GetRotation(charaMain().rootFrame, frame + 0x70);
        sceVu0UnitMatrix(frame + 0x80);
        int n3 = frame + 0x80;
        sceVu0RotMatrixY(n3, n3, asFloat(*Pointer<uint32_t>(frame + 0x74)));
        sceVu0ApplyMatrix(0x1dc4580, frame + 0x80, frame + 0x60);
        if (btActStatus().attackKind == 37)
        {
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 37;
            Float f = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[37].endFrame));
            btActStatus().comboWindow = 1;
            if (motionFrame >= f - 1.0f && motionFrame <= f)
            {
                if (btActStatus().comboQueued == 1)
                {
                    Float f2 = asFloat(btActStatus().gauge) - 20.0f;
                    btActStatus().gauge = f2.bits;
                    if (f2 <= 0.0f)
                        btActStatus().gauge = 0;
                    btActStatus().attackKind = 38;
                    btActStatus().motion = 38;
                    w.dunBattleTold = 1;
                    btActStatus().sinceAttack = 0;
                    btActStatus().comboWindow = 0;
                    btActStatus().comboQueued = 0;
                    btActStatus().attackFacing = atan2f(asFloat(btActStatus().moveX), asFloat(btActStatus().moveZ)).bits;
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
                    btActStatus().lungeSpeed = 0;
                    btActStatus().lungeDecay = 0;
                    btActStatus().attackCooldown = 20;
                }
            }
        }
        if (btActStatus().attackKind == 38)
        {
            if (motionFrame >= Float(679) && motionFrame <= asFloat(*Pointer<uint32_t>(0x2a1d08)))
            {
                btActStatus().lungeSpeed = Float(0.25f).bits;
                btActStatus().lungeDecay = 0;
            }
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 38;
            Float f3 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[38].endFrame));
            btActStatus().comboWindow = 1;
            if (motionFrame >= f3 - 0.5f && motionFrame <= f3)
            {
                if (btActStatus().comboQueued == 1)
                {
                    Float f4 = asFloat(btActStatus().gauge) - 20.0f;
                    btActStatus().gauge = f4.bits;
                    if (f4 <= 0.0f)
                        btActStatus().gauge = 0;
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
                    btActStatus().lungeSpeed = 0;
                    btActStatus().lungeDecay = 0;
                }
            }
        }
        if (btActStatus().attackKind == 39)
        {
            if (motionFrame >= Float(699) && motionFrame <= asFloat(*Pointer<uint32_t>(0x2a1cf8)))
            {
                btActStatus().lungeSpeed = 0;
                btActStatus().lungeDecay = 0;
            }
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 39;
            Float f5 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[39].endFrame));
            btActStatus().comboWindow = 1;
            if (motionFrame >= f5 - 1.0f && motionFrame <= f5)
            {
                if (w.dunTarget)
                    btActStatus().motion = 18;
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                btActStatus().lungeSpeed = 0;
                btActStatus().lungeDecay = 0;
            }
        }
        if (btActStatus().attackKind == 13)
        {
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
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
            Float f6 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[13].endFrame));
            if (motionFrame >= f6 - 2.0f && motionFrame <= f6)
            {
                btActStatus().motion = 14;
                btActStatus().attackKind = 14;
                SndSePlay(422, -1, 0);
            }
        }
        if (btActStatus().attackKind == 14)
        {
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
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
                getFramePos(charaMain().rootFrame, 0x29fd88, frame + 0xc0);
                getCharacterVector(frame + 0xd0, 0.0f);
                Pointer<FVector>(frame + 0xd0)->x = (asFloat(Pointer<FVector>(frame + 0xd0)->x) + asFloat(Pointer<FVector>(frame + 0xc0)->x)).bits;
                Member(FVector, y, frame + 0xd4) = (asFloat(Member(FVector, y, frame + 0xd4)) + asFloat(Member(FVector, y, frame + 0xc4))).bits;
                Member(FVector, z, frame + 0xd8) = (asFloat(Member(FVector, z, frame + 0xd8)) + asFloat(Member(FVector, z, frame + 0xc8))).bits;
                CSHOT_EFFECT_Set(w.dunShotEffect, frame + 0xc0, frame + 0xd0, 4, 2, 0, 0, -1);
                CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, w.nowWeaponHave + 28);
                CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags));
                int weaponElementAttr = GetWeaponElementAttr(int8_t(Pointer<WeaponHave>(w.nowWeaponHave)->element));
                CSHOT_EFFECT_SetAttribute(w.dunShotEffect, weaponElementAttr);
                int fptosi2 = fptosi(1.5f * Float(attack));
                CSHOT_EFFECT_SetDmg(w.dunShotEffect, fptosi2);
                CSHOT_EFFECT_SetWait(w.dunShotEffect, 45);
                SwordDmgCheck1(asFloat(*Pointer<uint32_t>(0x2a1bcc)), 0);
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
        Float f7 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[15].endFrame));
        if (motionFrame < f7 - 2.0f)
            return;
        if (motionFrame > f7)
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
        if (int16_t(btActStatus().attackCooldown) > 0)
            return;
        if (!btActStatus().attackRunning)
        {
            btActStatus().comboTimer = 0;
            btActStatus().attackKind = 36;
            btActStatus().attackRunning = 1;
            btActStatus().buttonReleased = 0;
            btActStatus().attackScale = Float(1.0f).bits;
            btActStatus().effectStarted = 0;
            world().dunBattleTold = 1;
            charaMain().motionFrame = Float(136.0f).bits;
            btActStatus().comboWindow = 0;
            btActStatus().comboQueued = 0;
            btActStatus().sinceAttack = 0;
            CObject_GetRotation2(0x1ea1d20, frame + 0x10);
            btActStatus().attackFacing = *Pointer<uint32_t>(frame + 0x14);
            return;
        }
        if (btActStatus().attackKind == 36 && btActStatus().comboWindow && asFloat(btActStatus().gauge) >= 20.0f)
        {
            btActStatus().comboQueued = 1;
            btActStatus().comboTimer = 0;
        }
        if (btActStatus().attackKind == 37 && btActStatus().comboWindow && asFloat(btActStatus().gauge) >= 20.0f)
        {
            btActStatus().comboQueued = 1;
            btActStatus().comboTimer = 0;
        }
        if (btActStatus().attackKind == 38 && btActStatus().comboWindow && asFloat(btActStatus().gauge) >= 20.0f)
        {
            btActStatus().comboQueued = 1;
            btActStatus().comboTimer = 0;
        }
        if (btActStatus().attackKind != 39)
            return;
        if (!btActStatus().comboWindow)
            return;
        if (asFloat(btActStatus().gauge) < 20.0f)
            return;
        btActStatus().comboQueued = 1;
        btActStatus().comboTimer = 0;
    }

    // void ToanKey_Play(): Toan's attack by the keys: its combo, swings, shots and effects.
    DC_FUNCTION(0x241690, "ToanKey_Play__Fv", void, ToanKey_Play, ())
    {
        Frame<0x110> frame;
        World &w = world();
        Float motionFrame = asFloat(charaMain().motionFrame);
        int attack = int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->attack);
        if (StatusErrCheck(8))
            attack = attack << 1;
        getFramePos(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x29fd78, frame + 0x40);
        sceVu0CopyVector(frame + 0x50, 0x1ea1d30);
        if (motionFrame >= Float(825) && motionFrame <= 828.0f)
        {
            CCollisionData_Set(w.dunCollision, frame + 0x40, attack, 1, asFloat(*Pointer<uint32_t>(0x2a1c68)), 0.0f, 2, 2, 0, 0);
            basic_damage(0, 0);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x50, asFloat(*Pointer<uint32_t>(0x2a1af8)), asFloat(*Pointer<uint32_t>(0x2a1c50)), 2);
        }
        if (motionFrame >= Float(833) && motionFrame <= Float(835))
        {
            CCollisionData_Set(w.dunCollision, frame + 0x40, attack, 1, asFloat(*Pointer<uint32_t>(0x2a1c6c)), 0.0f, 2, 2, 0, 0);
            basic_damage(0, 0);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x50, asFloat(*Pointer<uint32_t>(0x2a1af8)), asFloat(*Pointer<uint32_t>(0x2a1c50)), 2);
        }
        if (motionFrame >= Float(842) && motionFrame <= 844.0f)
        {
            CCollisionData_Set(w.dunCollision, frame + 0x40, attack, 1, asFloat(*Pointer<uint32_t>(0x2a1c70)), 0.0f, 2, 2, 0, 0);
            basic_damage(0, 0);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x50, 1.5f, asFloat(*Pointer<uint32_t>(0x2a1a80)), 2);
        }
        if (motionFrame >= Float(851) && motionFrame <= Float(854))
        {
            CCollisionData_Set(w.dunCollision, frame + 0x40, attack, 1, asFloat(*Pointer<uint32_t>(0x2a1c70)), 0.0f, 2, 2, 0, 0);
            basic_damage(0, 0);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x50, 2.0f, asFloat(*Pointer<uint32_t>(0x2a1b5c)), 2);
        }
        if (motionFrame >= Float(862) && motionFrame <= Float(866))
        {
            attack = fptosi(Float(attack) * asFloat(*Pointer<uint32_t>(0x2a1c74)));
            CCollisionData_Set(w.dunCollision, frame + 0x40, attack, 1, asFloat(*Pointer<uint32_t>(0x2a1c70)), 0.0f, 2, 2, 0, 0);
            basic_damage(0, 0);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x50, 3.0f, asFloat(*Pointer<uint32_t>(0x2a1a80)), 2);
        }
        if (motionFrame >= 193.0f && motionFrame <= 196.0f)
        {
            attack = dptoli(dpmul(litodp(attack), 0x3ff8000000000000));
            CCollisionData_Set(w.dunCollision, frame + 0x40, attack, 1, 6.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(2, 0);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x50, 3.0f, asFloat(*Pointer<uint32_t>(0x2a1a80)), 2);
        }
        if (motionFrame >= 720.0f && motionFrame <= Float(722))
        {
            attack = dptoli(dpmul(litodp(attack), 0x3ff8000000000000));
            CCollisionData_Set(w.dunCollision, frame + 0x40, attack, 1, 12.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(3, 0);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x50, 3.0f, asFloat(*Pointer<uint32_t>(0x2a1a80)), 2);
        }
        *Pointer<Quad>(frame + 0x60) = *Pointer<Quad>(0x2965c0);
        for (int i = 0; turn(i < 4); i++)
        {
            int n = charaMain().keyData + (Pointer<ToanKeyPlayFrame>(frame + 0)->keys[i] << 4);
            if (Float(int(*Pointer<uint32_t>(n))) < motionFrame && Float(int(*Pointer<uint32_t>(n + 4))) > motionFrame)
                btActStatus().gaugeGainBlock = 1;
        }
        sound_play(Float(825), asFloat(*Pointer<uint32_t>(0x2a1c78)), motionFrame, 400);
        sound_play(Float(833), asFloat(*Pointer<uint32_t>(0x2a1c7c)), motionFrame, 401);
        sound_play(Float(842), asFloat(*Pointer<uint32_t>(0x2a1c80)), motionFrame, 400);
        sound_play(852.0f, asFloat(*Pointer<uint32_t>(0x2a1c84)), motionFrame, 400);
        sound_play(864.0f, asFloat(*Pointer<uint32_t>(0x2a1c88)), motionFrame, 401);
        sound_play(193.0f, asFloat(*Pointer<uint32_t>(0x2a1c8c)), motionFrame, 401);
        sound_play(Float(717), asFloat(*Pointer<uint32_t>(0x2a1c90)), motionFrame, 401);
        sound_play(Float(825), asFloat(*Pointer<uint32_t>(0x2a1c78)), motionFrame, 420);
        sound_play(Float(833), asFloat(*Pointer<uint32_t>(0x2a1c7c)), motionFrame, 421);
        sound_play(Float(842), asFloat(*Pointer<uint32_t>(0x2a1c80)), motionFrame, 421);
        sound_play(852.0f, asFloat(*Pointer<uint32_t>(0x2a1c84)), motionFrame, 420);
        sound_play(864.0f, asFloat(*Pointer<uint32_t>(0x2a1c88)), motionFrame, 422);
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x2965d0);
        CFrame_GetRotation(charaMain().rootFrame, frame + 0x80);
        sceVu0UnitMatrix(frame + 0x90);
        int n2 = frame + 0x90;
        sceVu0RotMatrixY(n2, n2, asFloat(*Pointer<uint32_t>(frame + 0x84)));
        sceVu0ApplyMatrix(0x1dc4580, frame + 0x90, frame + 0x70);
        if (btActStatus().attackKind == 36)
        {
            if (motionFrame >= 820.0f && motionFrame <= asFloat(*Pointer<uint32_t>(0x2a1c94)))
            {
                btActStatus().lungeSpeed = *Pointer<uint32_t>(0x2a1c98);
                btActStatus().lungeDecay = 0;
            }
            btActStatus().motion = 36;
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            Float f = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[36].endFrame));
            if (motionFrame >= 824.0f && motionFrame <= Float(825))
                CWeaponEffect_Set(0x1e58f40, 8, 32.0f, 64.0f);
            btActStatus().comboWindow = 1;
            if (motionFrame >= f - 1.0f && motionFrame <= f)
            {
                if (!btActStatus().buttonReleased)
                {
                    btActStatus().attackKind = 14;
                    btActStatus().motion = 14;
                    btActStatus().gauge = 0;
                    btActStatus().lungeSpeed = 0;
                }
                else if (btActStatus().comboQueued == 1)
                {
                    Float f2 = asFloat(btActStatus().gauge) - 25.0f;
                    btActStatus().gauge = f2.bits;
                    if (f2 <= 0.0f)
                        btActStatus().gauge = 0;
                    btActStatus().attackKind = 37;
                    btActStatus().motion = 37;
                    w.dunBattleTold = 1;
                    CFrame_SearchFrame(charaMain().rootFrame, 0x29fd78);
                    btActStatus().sinceAttack = 0;
                    btActStatus().attackFacing = atan2f(asFloat(btActStatus().moveX), asFloat(btActStatus().moveZ)).bits;
                }
                else
                {
                    if (w.dunTarget)
                        btActStatus().motion = 18;
                    btActStatus().effectState = 0;
                    btActStatus().motion = 0;
                    btActStatus().attackRunning = 0;
                    btActStatus().lungeSpeed = 0;
                    btActStatus().lungeDecay = 0;
                    btActStatus().attackCooldown = 15;
                }
                btActStatus().comboWindow = 0;
                btActStatus().comboQueued = 0;
            }
        }
        if (btActStatus().attackKind == 37)
        {
            if (asFloat(btActStatus().moveDist) > 0.0f)
            {
                Float unitRotation2 = unitRotation(charaMain().rootFrame, asFloat(btActStatus().attackFacing));
                CFrame_SetRotation(charaMain().rootFrame, 0.0f, unitRotation2, 0.0f);
            }
            btActStatus().motion = 37;
            Float f3 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[37].endFrame));
            if (motionFrame >= 832.0f && motionFrame <= Float(833))
                CWeaponEffect_Set(0x1e58f40, 10, 32.0f, 32.0f);
            btActStatus().comboWindow = 1;
            if (motionFrame >= f3 - 1.0f && motionFrame <= f3)
            {
                if (btActStatus().comboQueued == 1)
                {
                    Float f4 = asFloat(btActStatus().gauge) - 25.0f;
                    btActStatus().gauge = f4.bits;
                    if (f4 <= 0.0f)
                        btActStatus().gauge = 0;
                    btActStatus().attackKind = 38;
                    btActStatus().motion = 38;
                    w.dunBattleTold = 1;
                    CFrame_SearchFrame(charaMain().rootFrame, 0x29fd78);
                    btActStatus().sinceAttack = 0;
                    btActStatus().attackFacing = atan2f(asFloat(btActStatus().moveX), asFloat(btActStatus().moveZ)).bits;
                }
                else
                {
                    if (w.dunTarget)
                        btActStatus().motion = 18;
                    btActStatus().effectState = 0;
                    btActStatus().motion = 0;
                    btActStatus().attackRunning = 0;
                    btActStatus().lungeSpeed = 0;
                    btActStatus().lungeDecay = 0;
                }
                btActStatus().comboWindow = 0;
                btActStatus().comboQueued = 0;
            }
        }
        if (btActStatus().attackKind == 38)
        {
            if (asFloat(btActStatus().moveDist) > 0.0f)
            {
                Float unitRotation3 = unitRotation(charaMain().rootFrame, asFloat(btActStatus().attackFacing));
                CFrame_SetRotation(charaMain().rootFrame, 0.0f, unitRotation3, 0.0f);
            }
            btActStatus().motion = 38;
            Float f5 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[38].endFrame));
            if (motionFrame >= Float(841) && motionFrame <= asFloat(*Pointer<uint32_t>(0x2a1c9c)))
                CWeaponEffect_Set(0x1e58f40, 8, 32.0f, 64.0f);
            btActStatus().comboWindow = 1;
            if (motionFrame >= f5 - 1.0f && motionFrame <= f5)
            {
                if (btActStatus().comboQueued == 1)
                {
                    Float f6 = asFloat(btActStatus().gauge) - 25.0f;
                    btActStatus().gauge = f6.bits;
                    if (f6 <= 0.0f)
                        btActStatus().gauge = 0;
                    btActStatus().attackKind = 39;
                    btActStatus().motion = 39;
                    w.dunBattleTold = 1;
                    CFrame_SearchFrame(charaMain().rootFrame, 0x29fd78);
                    btActStatus().sinceAttack = 0;
                    btActStatus().attackFacing = atan2f(asFloat(btActStatus().moveX), asFloat(btActStatus().moveZ)).bits;
                }
                else
                {
                    if (w.dunTarget)
                        btActStatus().motion = 18;
                    btActStatus().effectState = 0;
                    btActStatus().motion = 0;
                    btActStatus().attackRunning = 0;
                    btActStatus().lungeSpeed = 0;
                    btActStatus().lungeDecay = 0;
                }
                btActStatus().comboWindow = 0;
                btActStatus().comboQueued = 0;
            }
        }
        if (btActStatus().attackKind == 39)
        {
            if (asFloat(btActStatus().moveDist) > 0.0f)
            {
                Float unitRotation4 = unitRotation(charaMain().rootFrame, asFloat(btActStatus().attackFacing));
                CFrame_SetRotation(charaMain().rootFrame, 0.0f, unitRotation4, 0.0f);
            }
            btActStatus().motion = 39;
            Float f7 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[39].endFrame));
            if (motionFrame >= Float(849) && motionFrame <= asFloat(*Pointer<uint32_t>(0x2a1ca0)))
                CWeaponEffect_Set(0x1e58f40, 10, 32.0f, 32.0f);
            btActStatus().comboWindow = 1;
            if (motionFrame >= f7 - 1.0f && motionFrame <= f7)
            {
                if (btActStatus().comboQueued == 1)
                {
                    Float f8 = asFloat(btActStatus().gauge) - 25.0f;
                    btActStatus().gauge = f8.bits;
                    if (f8 <= 0.0f)
                        btActStatus().gauge = 0;
                    btActStatus().attackKind = 40;
                    btActStatus().motion = 40;
                    w.dunBattleTold = 1;
                    CFrame_SearchFrame(charaMain().rootFrame, 0x29fd78);
                    btActStatus().sinceAttack = 0;
                }
                else
                {
                    if (w.dunTarget)
                        btActStatus().motion = 18;
                    btActStatus().effectState = 0;
                    btActStatus().motion = 0;
                    btActStatus().attackRunning = 0;
                    btActStatus().lungeSpeed = 0;
                    btActStatus().lungeDecay = 0;
                }
                btActStatus().comboWindow = 0;
                btActStatus().comboQueued = 0;
            }
        }
        if (btActStatus().attackKind == 40)
        {
            if (motionFrame >= asFloat(*Pointer<uint32_t>(0x2a1ca4)) && motionFrame <= 868.0f)
            {
                btActStatus().lungeSpeed = 0;
                btActStatus().lungeDecay = 0;
            }
            btActStatus().motion = 40;
            if (motionFrame >= Float(861) && motionFrame <= asFloat(*Pointer<uint32_t>(0x2a1ca8)))
                CWeaponEffect_Set(0x1e58f40, 14, 24.0f, 32.0f);
            Float f9 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[40].endFrame));
            if (motionFrame >= f9 - 1.0f && motionFrame <= f9)
            {
                if (w.dunTarget)
                    btActStatus().motion = 18;
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                btActStatus().lungeSpeed = 0;
                btActStatus().lungeDecay = 0;
                btActStatus().comboWindow = 0;
                btActStatus().comboQueued = 0;
            }
        }
        if (btActStatus().attackKind == 14)
        {
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            btActStatus().motion = 14;
            Float f10 = asFloat(btActStatus().attackScale) + asFloat(*Pointer<uint32_t>(0x2a1cac));
            btActStatus().attackScale = f10.bits;
            if (f10 >= 1.5f && !btActStatus().effectStarted)
            {
                btActStatus().effectStarted = 1;
                setUnitAmbientAnime(15.0f, 1.0f, 0.0f, 122.0f, 208.0f);
            }
            if (Pointer<CDngStatusData>(w.dunStatus)->specialSkills[0] && asFloat(btActStatus().attackScale) >= 2.5f && btActStatus().effectStarted == 1)
            {
                btActStatus().effectStarted = 2;
                setUnitAmbientAnime(15.0f, 1.0f, 0.0f, 122.0f, 208.0f);
            }
            if (btActStatus().buttonReleased == 1)
            {
                Float attackScale = asFloat(btActStatus().attackScale);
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
                    int n3 = 0;
                    if (Pointer<CDngStatusData>(w.dunStatus)->specialSkills[0] && attackScale >= 2.5f)
                        n3 = 1;
                    if (attackScale >= 3.0f)
                        btActStatus().attackScale = Float(3.0f).bits;
                    if (!n3)
                    {
                        btActStatus().attackKind = 15;
                        btActStatus().motion = 15;
                        w.dunBattleTold = 1;
                        SwordDmgCheck1(2.0f, 0);
                    }
                    if (n3)
                    {
                        *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x2965e0);
                        sceVu0CopyVector(frame + 0xd0, 0x1ea1d30);
                        CSHOT_EFFECT_Set(w.dunShotEffect, frame + 0xd0, frame + 0xe0, 0, -1, 0, 0, -1);
                        CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, w.nowWeaponHave + 28);
                        CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags));
                        int fptosi2 = fptosi(1.5f * Float(attack));
                        CSHOT_EFFECT_SetDmg(w.dunShotEffect, fptosi2);
                        CSHOT_EFFECT_SetWait(w.dunShotEffect, 45);
                        int weaponElementAttr = GetWeaponElementAttr(int8_t(Pointer<WeaponHave>(w.nowWeaponHave)->element));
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
            if (motionFrame >= 720.0f && motionFrame <= asFloat(*Pointer<uint32_t>(0x2a1cb4)))
                CWeaponEffect_Set(0x1e58f40, 30, 28.0f, 16.0f);
            btActStatus().attackGuard = 6000;
            btActStatus().attackProtect = 1;
            btActStatus().padOn = 0;
            btActStatus().motion = 24;
            Float f11 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[24].endFrame));
            if (motionFrame >= f11 - 1.0f && motionFrame <= f11)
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
                sceVu0CopyVector(frame + 0xf0, 0x1ea1d30);
                getCharacterVector(frame + 0x100, 0.0f);
                int n4 = frame + 0x100;
                sceVu0ScaleVectorXYZ(n4, n4, 16.0f);
                Pointer<FVector>(frame + 0x100)->x = (asFloat(Pointer<FVector>(frame + 0x100)->x) + asFloat(Pointer<FVector>(frame + 0xf0)->x)).bits;
                Member(FVector, y, frame + 0x104) = Member(FVector, y, frame + 0xf4);
                Member(FVector, z, frame + 0x108) = (asFloat(Member(FVector, z, frame + 0x108)) + asFloat(Member(FVector, z, frame + 0xf8))).bits;
                btActStatus().jumping = 1;
                ParabolicInitialVector(0x1dc44b0, frame + 0xf0, frame + 0x100, asFloat(*Pointer<uint32_t>(0x2a1870)), 40.0f);
                btActStatus().jumpVelZ = 0;
                btActStatus().jumpVelX = 0;
            }
            int keyData = charaMain().keyData;
            Float f12 = Float(int(Member(MotionInfo, endFrame, uint32_t(keyData + 244))));
            if (motionFrame >= f12 - 1.0f && motionFrame <= f12)
            {
                btActStatus().attackKind = 16;
                btActStatus().motion = 16;
                w.dunBattleTold = 1;
                charaMain().motionFrame = Float(int(*Pointer<uint32_t>(keyData + 256))).bits;
            }
        }
        if (btActStatus().attackKind == 16)
        {
            btActStatus().motion = 16;
            if (asFloat(btActStatus().jumpVelY) <= asFloat(*Pointer<uint32_t>(0x2a1cb8)))
            {
                btActStatus().attackKind = 3;
                w.dunBattleTold = 1;
                CWeaponEffect_Set(0x1e58f40, 20, 16.0f, 64.0f);
                charaMain().motionFrame = Float(int(Pointer<MotionInfo>(charaMain().keyData + 48)->startFrame)).bits;
                SndSePlay(422, -1, 0);
            }
        }
        if (btActStatus().attackKind == 3)
        {
            btActStatus().motion = 3;
            int keyData2 = charaMain().keyData;
            Float f13 = Float(int(Member(MotionInfo, endFrame, uint32_t(keyData2 + 52))));
            if (motionFrame >= f13 - 1.0f && motionFrame <= f13)
            {
                btActStatus().attackKind = 25;
                w.dunBattleTold = 1;
                charaMain().motionFrame = Float(int(*Pointer<uint32_t>(keyData2 + 400))).bits;
            }
        }
        if (btActStatus().attackKind == 25)
        {
            btActStatus().motion = 25;
            if (asFloat(btActStatus().groundGap) < 2.0f)
            {
                btActStatus().attackKind = 17;
                btActStatus().jumping = 0;
                w.dunBattleTold = 1;
                charaMain().motionFrame = Float(int(Pointer<MotionInfo>(charaMain().keyData + 272)->startFrame)).bits;
            }
        }
        if (btActStatus().attackKind != 17)
            return;
        btActStatus().motion = 17;
        Float f14 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[17].endFrame));
        if (motionFrame < f14 - 1.0f)
            return;
        if (motionFrame > f14)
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
        World &w = world();
        if (int16_t(btActStatus().attackCooldown) > 0)
            return;
        Pointer<CDngStatusData>(w.dunStatus)->specialSkills[4] = 1;
        if (btActStatus().attackRunning)
        {
            if (btActStatus().attackKind == 37 && btActStatus().comboWindow && asFloat(btActStatus().gauge) >= 40.0f)
            {
                btActStatus().comboQueued = 1;
                btActStatus().comboTimer = 0;
            }
            if (btActStatus().attackKind != 38)
                return;
            if (!btActStatus().comboWindow)
                return;
            if (asFloat(btActStatus().gauge) < 40.0f)
                return;
            btActStatus().comboQueued = 1;
            btActStatus().comboTimer = 0;
            return;
        }
        btActStatus().comboTimer = 0;
        btActStatus().attackKind = 37;
        btActStatus().attackRunning = 1;
        btActStatus().buttonReleased = 0;
        btActStatus().attackScale = Float(1.0f).bits;
        btActStatus().effectStarted = 0;
        w.dunBattleTold = 1;
        charaMain().motionFrame = Float(136.0f).bits;
        btActStatus().comboWindow = 0;
        btActStatus().comboQueued = 0;
        btActStatus().sinceAttack = 0;
        CObject_GetRotation2(0x1ea1d20, frame + 0x10);
        btActStatus().attackFacing = *Pointer<uint32_t>(frame + 0x14);
    }

    // void GoroKey_On(): Goro's attack started by the keys.
    DC_FUNCTION(0x244050, "GoroKey_On__Fv", void, GoroKey_On, ())
    {
        Frame<0x20> frame;
        if (btActStatus().attackRunning)
            return;
        if (asFloat(btActStatus().gauge) < 100.0f)
            return;
        btActStatus().attackKind = 36;
        btActStatus().attackRunning = 1;
        btActStatus().buttonReleased = 0;
        btActStatus().attackScale = Float(1.0f).bits;
        btActStatus().gauge = 0;
        btActStatus().effectStarted = 0;
        world().dunBattleTold = 1;
        charaMain().motionFrame = Float(136.0f).bits;
        btActStatus().comboWindow = 0;
        btActStatus().comboQueued = 0;
        btActStatus().sinceAttack = 0;
        CObject_GetRotation2(0x1ea1d20, frame + 0x10);
        btActStatus().attackFacing = *Pointer<uint32_t>(frame + 0x14);
    }

    // void GoroKey_Play(): Goro's attack by the keys: its charge, swing and effects.
    DC_FUNCTION(0x244130, "GoroKey_Play__Fv", void, GoroKey_Play, ())
    {
        Frame<0xe0> frame;
        World &w = world();
        Float motionFrame = asFloat(charaMain().motionFrame);
        int attack = int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->attack);
        if (StatusErrCheck(8))
            attack = attack << 1;
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x296610);
        getFramePos(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x29fd80, frame + 0x50);
        sceVu0CopyVector(frame + 0x60, 0x1ea1d30);
        if (motionFrame >= 99.0f && motionFrame <= 102.0f)
        {
            CCollisionData_Set(w.dunCollision, frame + 0x50, attack, 1, 5.0f, 0.0f, 2, 2, 0, 0);
            basic_damage(0, 2);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x60, 2.5f, asFloat(*Pointer<uint32_t>(0x2a1870)), 2);
        }
        if (motionFrame >= 462.0f && motionFrame <= 482.0f)
        {
            attack = dptoli(dpmul(litodp(attack), 0x3ff8000000000000));
            CCollisionData_Set(w.dunCollision, frame + 0x50, attack, 1, 5.0f, 0.0f, 2, 2, 0, 0);
            Pointer<CCollisionData> dunCollision(w.dunCollision);
            int lastSet = dunCollision->lastSet;
            Pointer<CollisionEntry>((((lastSet << 2) + lastSet) << 5) + dunCollision.address)->word64 = w.nowWeaponHave + 28;
            Pointer<CCollisionData> dunCollision2(w.dunCollision);
            int lastSet2 = dunCollision2->lastSet;
            Pointer<CollisionEntry>((((lastSet2 << 2) + lastSet2) << 5) + dunCollision2.address)->word6C = int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags);
            Pointer<CCollisionData> dunCollision3(w.dunCollision);
            int weaponElementAttr = GetWeaponElementAttr(int8_t(Pointer<WeaponHave>(w.nowWeaponHave)->element));
            int lastSet3 = dunCollision3->lastSet;
            Pointer<CollisionEntry>((((lastSet3 << 2) + lastSet3) << 5) + dunCollision3.address)->attribute = weaponElementAttr;
            Pointer<CCollisionData> dunCollision4(w.dunCollision);
            int lastSet4 = dunCollision4->lastSet;
            Pointer<CollisionEntry>((((lastSet4 << 2) + lastSet4) << 5) + dunCollision4.address)->tagKind = 2;
            int lastSet5 = dunCollision4->lastSet;
            Pointer<CollisionEntry>((((lastSet5 << 2) + lastSet5) << 5) + dunCollision4.address)->tagId = 1;
        }
        if (motionFrame >= 482.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cbc)))
        {
            CSHOT_EFFECT_Set(w.dunShotEffect, frame + 0x50, frame + 0x40, 2, -1, 0, 0, -1);
            CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags));
            CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, w.nowWeaponHave + 28);
            int fptosi2 = fptosi(asFloat(*Pointer<uint32_t>(0x2a1af8)) * Float(attack));
            CSHOT_EFFECT_SetDmg(w.dunShotEffect, fptosi2);
            CSHOT_EFFECT_SetWait(w.dunShotEffect, 45);
            int weaponElementAttr2 = GetWeaponElementAttr(int8_t(Pointer<WeaponHave>(w.nowWeaponHave)->element));
            CSHOT_EFFECT_SetAttribute(w.dunShotEffect, weaponElementAttr2);
            CCollisionData_SetKickBack(w.dunCollision, frame + 0x60, 2.5f, asFloat(*Pointer<uint32_t>(0x2a1870)), 2);
            btActStatus().shakeAmount = Float(8.0f).bits;
            btActStatus().shakeDecay = *Pointer<uint32_t>(0x2a1870);
            btActStatus().shakeFrames = 30;
        }
        if (motionFrame >= 103.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cc0)))
        {
            btActStatus().shakeAmount = Float(2.0f).bits;
            btActStatus().shakeDecay = *Pointer<uint32_t>(0x2a1c04);
            btActStatus().shakeFrames = 20;
        }
        if (motionFrame >= 98.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cc4)))
            SndSePlay(420, -1, 0);
        if (motionFrame >= Float(471) && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cc8)))
            SndSePlay(421, -1, 0);
        if (motionFrame >= Float(471) && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cc8)))
            SndSePlay(402, -1, 0);
        if (motionFrame >= 478.0f && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1ccc)))
            SndSePlay(402, -1, 0);
        if (motionFrame >= Float(481) && motionFrame < asFloat(*Pointer<uint32_t>(0x2a1cd0)))
            SndSePlay(403, -1, 0);
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x296620);
        CFrame_GetRotation(charaMain().rootFrame, frame + 0x80);
        sceVu0UnitMatrix(frame + 0x90);
        int n = frame + 0x90;
        sceVu0RotMatrixY(n, n, asFloat(*Pointer<uint32_t>(frame + 0x84)));
        sceVu0ApplyMatrix(0x1dc4580, frame + 0x90, frame + 0x70);
        if (btActStatus().attackKind == 36)
        {
            if (motionFrame >= 94.5f && motionFrame <= 95.0f)
            {
                btActStatus().lungeSpeed = Float(0.25f).bits;
                btActStatus().lungeDecay = *Pointer<uint32_t>(0x2a1c04);
            }
            btActStatus().motion = 36;
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
                btActStatus().buttonReleased = 1;
            Float f = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[36].endFrame));
            btActStatus().comboWindow = 1;
            if (motionFrame >= 95.0f && motionFrame <= 95.5f && !btActStatus().buttonReleased)
            {
                btActStatus().buttonReleased = 0;
                btActStatus().motion = 13;
                btActStatus().attackKind = 13;
                btActStatus().lungeSpeed = 0;
                btActStatus().lungeDecay = 0;
                return;
            }
            if (motionFrame >= f - 1.0f && motionFrame <= f)
            {
                if (w.dunTarget)
                    btActStatus().motion = 18;
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                btActStatus().lungeSpeed = 0;
                btActStatus().lungeDecay = 0;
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
            if (!CGamePad_On(0x1cbc540, w.dunActionButton))
            {
                if (int(btActStatus().buttonReleased) < 45)
                {
                    btActStatus().attackRunning = 1;
                    btActStatus().buttonReleased = 0;
                    btActStatus().attackScale = Float(1.0f).bits;
                    btActStatus().gauge = (asFloat(btActStatus().gauge) - 15.0f).bits;
                    btActStatus().effectStarted = 0;
                    btActStatus().comboWindow = 0;
                    btActStatus().comboQueued = 0;
                    btActStatus().sinceAttack = 0;
                    CObject_GetRotation2(0x1ea1d20, frame + 0xd0);
                    btActStatus().attackFacing = *Pointer<uint32_t>(frame + 0xd4);
                    btActStatus().attackKind = 36;
                }
                else
                {
                    btActStatus().attackKind = 14;
                    btActStatus().gauge = 0;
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
        Float f2 = Float(int(Pointer<MotionTable>(charaMain().keyData)->motions[14].endFrame));
        if (motionFrame < f2 - 1.0f)
            return;
        if (motionFrame > f2)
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
    DC_FUNCTION(0x241370, "basic_damage__Fii", void, basic_damage, (int a0, int a1))
    {
        World &w = world();
        Pointer<CCollisionData> dunCollision(w.dunCollision);
        int lastSet = dunCollision->lastSet;
        Pointer<CollisionEntry>((((lastSet << 2) + lastSet) << 5) + dunCollision.address)->word64 = w.nowWeaponHave + 28;
        Pointer<CCollisionData> dunCollision2(w.dunCollision);
        int lastSet2 = dunCollision2->lastSet;
        Pointer<CollisionEntry>((((lastSet2 << 2) + lastSet2) << 5) + dunCollision2.address)->word6C = int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags);
        Pointer<CCollisionData> dunCollision3(w.dunCollision);
        int weaponElementAttr = GetWeaponElementAttr(int8_t(Pointer<WeaponHave>(w.nowWeaponHave)->element));
        int lastSet3 = dunCollision3->lastSet;
        Pointer<CollisionEntry>((((lastSet3 << 2) + lastSet3) << 5) + dunCollision3.address)->attribute = weaponElementAttr;
        Pointer<CCollisionData> dunCollision4(w.dunCollision);
        int lastSet4 = dunCollision4->lastSet;
        Pointer<CollisionEntry>((((lastSet4 << 2) + lastSet4) << 5) + dunCollision4.address)->tagKind = a1;
        int lastSet5 = dunCollision4->lastSet;
        Pointer<CollisionEntry>((((lastSet5 << 2) + lastSet5) << 5) + dunCollision4.address)->tagId = a0;
    }

    // GetFishFileName(int): a leaf (no calls).
    DC_FUNCTION(0x2412e0, "GetFishFileName__Fi", int, GetFishFileName, (int a0))
    {
        if (a0 >= 0 && a0 < 18)
            return *Pointer<uint32_t>((a0 << 2) + 0x296570);
        return 0;
    }

    // sound_play(float, float, float, int): it calls SndSePlay.
    DC_FUNCTION(0x241320, "sound_play__Ffffi", void, sound_play, (Float a0, Float a1, Float a2, int a3))
    {
        if (a2 < a0)
            return;
        if (a2 > a1)
            return;
        SndSePlay(a3, -1, 0);
    }
}
