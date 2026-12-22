// The dungeon overlay's (DUN.BIN, module "dun") unit effects: the target cursor drawn over the targeted monster
// (DrawtargetCursor), a unit's damage flash colour (setUnitDamageColor) and its ambient light's pulse
// (setUnitAmbientAnime, RsetUnitAmbientAnime, unitAmbientAnime). What they keep in globals (the cursor's size and its
// first-call byte, the flash's colour, phase and switch with their first-call bytes, the pulse's period, phase, count
// and switch) left guest RAM for the native world (world.h: targetCursor..., damage..., ambient...); these are its
// only readers and writers. Bound as overlay routines: while the title overlay is resident there, its own code runs.
#include "dc/decomp/functions.h"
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
    {
        constexpr uint32_t kFptosi = 0x1110b0, kSinf = 0x11d8a0, kSetBilinear = 0x15bc10, kSet2DSprite = 0x15c310;
        constexpr uint32_t kAmbientColour = 0x1f068d0; // the pulse's three amplitudes (floats; guest, the overlay's)

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t sbyte(uint8_t v) { return sx(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(v)))); }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
    }

    // void DrawtargetCursor(float *pos, float x, float y, float size): the cursor's texture (0x1DC33C8's name) at the
    // point projected from pos (MGRotTransPers3DSprite into sp + 0x50 and sp + 0x60, its corners moved from the GS's
    // offset (-0x6C08, -0x7908 in 1/16 and 1/8 pixel) to screen pixels), drawn as four 16 x 16 sprites (set2DSprite,
    // without bilinear filtering) with the size (16 * size, the first time) as their alpha's byte; then the target's
    // life. s0 the texture, s1 and s2 the corners' y words; f20..f22 the arguments.
    DC_OVERLAY_FUNCTION(dun, 0x1dbfed0, "DrawtargetCursor__FPffff", void, DrawtargetCursor, (int pos, Float x, Float y, Float size))
    {
        Frame<0xf0> frame;
        World &w = world();
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x1dc33c8, -1);
        setbilinear(0);
        *Pointer<uint32_t>(pos + 12) = 0x3f800000;
        if (MGRotTransPers3DSprite(frame + 0x50, frame + 0x60, pos, x, y, 0))
        {
            int n = frame + 0x54;
            int n2 = frame + 0x64;
            *Pointer<uint32_t>(frame + 0x50) -= 27656;
            uint32_t n3 = n;
            *Pointer<uint32_t>(n3) -= 30984;
            *Pointer<uint32_t>(frame + 0x60) -= 27656;
            uint32_t n4 = n2;
            *Pointer<uint32_t>(n4) -= 30984;
            *Pointer<uint32_t>(frame + 0x50) = int(*Pointer<uint32_t>(frame + 0x50)) >> 4;
            uint32_t n5 = n;
            *Pointer<uint32_t>(n5) = int(*Pointer<uint32_t>(n5)) >> 3;
            *Pointer<uint32_t>(frame + 0x60) = int(*Pointer<uint32_t>(frame + 0x60)) >> 4;
            uint32_t n6 = n2;
            *Pointer<uint32_t>(n6) = int(*Pointer<uint32_t>(n6)) >> 3;
            if (!w.targetCursorStarted)
            {
                w.targetCursorSize = fptosi(16.0f * size);
                w.targetCursorStarted = 1;
            }
            *Pointer<uint32_t>(frame + 0x80) = 0;
            *Pointer<uint32_t>(frame + 0x84) = 32;
            *Pointer<uint32_t>(frame + 0x88) = 16;
            *Pointer<uint32_t>(frame + 0x8c) = 16;
            int n7 = *Pointer<uint32_t>(n);
            *Pointer<uint32_t>(frame + 0x70) = *Pointer<uint32_t>(frame + 0x50);
            *Pointer<uint32_t>(frame + 0x74) = n7;
            *Pointer<uint32_t>(frame + 0x78) = 16;
            *Pointer<uint32_t>(frame + 0x7c) = 16;
            set2DSprite3(0, texture2, frame + 0x70, frame + 0x80, w.targetCursorSize & 255);
            *Pointer<uint32_t>(frame + 0xa0) = 0;
            *Pointer<uint32_t>(frame + 0xa4) = 0;
            *Pointer<uint32_t>(frame + 0xa8) = 16;
            *Pointer<uint32_t>(frame + 0xac) = 16;
            int n8 = *Pointer<uint32_t>(n);
            *Pointer<uint32_t>(frame + 0x90) = *Pointer<uint32_t>(frame + 0x60);
            *Pointer<uint32_t>(frame + 0x94) = n8;
            *Pointer<uint32_t>(frame + 0x98) = 16;
            *Pointer<uint32_t>(frame + 0x9c) = 16;
            set2DSprite3(0, texture2, frame + 0x90, frame + 0xa0, w.targetCursorSize & 255);
            *Pointer<uint32_t>(frame + 0xc0) = 0;
            *Pointer<uint32_t>(frame + 0xc4) = 48;
            *Pointer<uint32_t>(frame + 0xc8) = 16;
            *Pointer<uint32_t>(frame + 0xcc) = 16;
            int n9 = *Pointer<uint32_t>(n2);
            *Pointer<uint32_t>(frame + 0xb0) = *Pointer<uint32_t>(frame + 0x50);
            *Pointer<uint32_t>(frame + 0xb4) = n9;
            *Pointer<uint32_t>(frame + 0xb8) = 16;
            *Pointer<uint32_t>(frame + 0xbc) = 16;
            set2DSprite3(0, texture2, frame + 0xb0, frame + 0xc0, w.targetCursorSize & 255);
            *Pointer<uint32_t>(frame + 0xe0) = 0;
            *Pointer<uint32_t>(frame + 0xe4) = 16;
            *Pointer<uint32_t>(frame + 0xe8) = 16;
            *Pointer<uint32_t>(frame + 0xec) = 16;
            int n10 = *Pointer<uint32_t>(n2);
            *Pointer<uint32_t>(frame + 0xd0) = *Pointer<uint32_t>(frame + 0x60);
            *Pointer<uint32_t>(frame + 0xd4) = n10;
            *Pointer<uint32_t>(frame + 0xd8) = 16;
            *Pointer<uint32_t>(frame + 0xdc) = 16;
            set2DSprite3(0, texture2, frame + 0xd0, frame + 0xe0, w.targetCursorSize & 255);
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
            w.damageColor = Float(128.0f).bits;
            w.damageColorStarted = 1;
        }
        if (!w.damagePhaseStarted)
        {
            w.damagePhase = 0;
            w.damagePhaseStarted = 1;
        }
        if (start)
        {
            w.damageOn = 1;
            w.damagePhase = 0;
        }
        if (!w.damageOn)
            return asFloat(w.damageColor);
        Float f = asFloat(w.damagePhase) + asFloat(*Pointer<uint32_t>(0x2a1dc4));
        w.damagePhase = f.bits;
        w.damageColor = (128.0f + 80.0f * sinf(f)).bits;
        if (asFloat(w.damagePhase) < asFloat(*Pointer<uint32_t>(0x2a1dc8)))
            return asFloat(w.damageColor);
        w.damageOn = 0;
        w.damageColor = Float(128.0f).bits;
        return asFloat(w.damageColor);
    }

    // void RsetUnitAmbientAnime(): the pulse off.
    DC_OVERLAY_FUNCTION(dun, 0x1dc0ff0, "RsetUnitAmbientAnime__Fv", void, RsetUnitAmbientAnime, ())
    {
        world().ambientOn = 0;
    }

    // void setUnitAmbientAnime(float period, float count, float r, float g, float b): the pulse on, from phase 0,
    // for count (an int) turns of 2 pi / period each frame, with these amplitudes.
    DC_OVERLAY_FUNCTION(dun, 0x1dc1000, "setUnitAmbientAnime__Ffffff", void, setUnitAmbientAnime, (Float period, Float count, Float r, Float g, Float b))
    {
        World &w = world();
        unitAmbientPulse().x = r.bits;
        unitAmbientPulse().y = g.bits;
        unitAmbientPulse().z = b.bits;
        w.ambientPhase = 0;
        w.ambientPeriod = period.bits;
        w.ambientCount = fptosi(count);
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
        Float sinf2 = sinf(asFloat(w.ambientPhase));
        *Pointer<uint32_t>(colour) = (64.0f + asFloat(*Pointer<uint32_t>(0x1f068d0)) * sinf2).bits;
        Float sinf3 = sinf(asFloat(w.ambientPhase));
        *Pointer<uint32_t>(colour + 4) = (64.0f + asFloat(*Pointer<uint32_t>(0x1f068d4)) * sinf3).bits;
        Float sinf4 = sinf(asFloat(w.ambientPhase));
        *Pointer<uint32_t>(colour + 8) = (64.0f + asFloat(*Pointer<uint32_t>(0x1f068d8)) * sinf4).bits;
        *Pointer<uint32_t>(colour + 12) = 0x43000000;
        Float f = asFloat(*Pointer<uint32_t>(0x2a18a0));
        Float f2 = asFloat(w.ambientPhase) + f / asFloat(w.ambientPeriod);
        w.ambientPhase = f2.bits;
        if (f2 > f)
        {
            w.ambientCount--;
            int ambientCount = w.ambientCount;
            if (ambientCount > 0)
            {
                w.ambientPhase = (asFloat(w.ambientPhase) - f).bits;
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
        World &w = world();
        int i = a0;
        int n = frame + 0x340;
        uint64_t reachScale45 = lockOnReachTable().reachScale45;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x1dc1b20);
        *Pointer<uint64_t>(n + 16) = reachScale45;
        Float reach = asFloat(Pointer<SetNearLockOnTargetFrame>(frame + 0)->reach[int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara)]);
        CFrame_GetRotation(w.dunMainChara, frame + 0xc0);
        *Pointer<Quad>(frame + 0x260) = *Pointer<Quad>(0x1dc28f0);
        sceVu0UnitMatrix(frame + 0x270);
        int n2 = frame + 0xc4;
        sceVu0RotMatrixY(frame + 0x2b0, frame + 0x270, asFloat(Member(FVector, y, uint32_t(n2))));
        int n3 = frame + 0x260;
        sceVu0ApplyMatrix(n3, frame + 0x2b0, n3);
        int n4 = frame + 0x260;
        sceVu0Normalize(n4, n4);
        int i2 = 0;
        sceVu0CopyVector(frame + 0xc0, w.dunMainChara + 544);
        for (int i3 = 0; turn(i3 < 16); i3++)
            Pointer<SetNearLockOnTargetFrame>(frame + 0)->candidates[i3] = -1;
        for (int i4 = 0; turn(i4 < 16); i4++)
        {
            int n5 = i4 << 2;
            int n6 = n5 + 0x1ec78b0;
            *Pointer<uint32_t>(n6) = 0;
            int nowMonstorUnit = w.nowMonstorUnit;
            int n7 = n5 + i4;
            int n8 = n7 * 80;
            int n9 = n8 + nowMonstorUnit;
            if (Pointer<MonsterSlot>(n9 + 0x1e3d0)->state == 2 && int(Member(MonsterSlot, life, uint32_t(n9 + 0x1e3f4))) > 0)
            {
                if (i4 >= 0 && i4 < 17)
                    Member(SetNearLockOnTargetFrame, mimicState, frame + 0xb0) = int16_t(Member(MonsterSlot, mimicState, uint32_t(n9 + 0x1e4a4)));
                if (Member(SetNearLockOnTargetFrame, mimicState, frame + 0xb0) && Member(MonsterSlot, lockOnSw, uint32_t(n8 + nowMonstorUnit + 0x1e4ec)))
                {
                    int n10 = i4 << 4;
                    Pointer<FVector> fVector(n10 + (frame + 0) + 224);
                    Pointer<MonsterModel> monsterModel(nowMonstorUnit + i4 * 13584 + 0x1fcd0);
                    callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(fVector.address));
                    Float distVector2 = DistVector2(frame + 0xc0, fVector);
                    if (distVector2 < asFloat(Member(MonsterSlot, lockOnDist, uint32_t(n8 + w.nowMonstorUnit + 0x1e4e8))) * reach)
                    {
                        Pointer<FVector>(frame + 0xd0)->x = (asFloat(fVector->x) - asFloat(Pointer<FVector>(frame + 0xc0)->x)).bits;
                        Member(FVector, z, frame + 0xd8) = (asFloat(Pointer<SetNearLockOnTargetFrame>(n10 + (frame + 0))->monsterPos[0].z) - asFloat(Member(FVector, z, frame + 0xc8))).bits;
                        Member(FVector, y, frame + 0xd4) = 0;
                        Member(FVector, w, frame + 0xdc) = Float(1.0f).bits;
                        int n11 = frame + 0xd0;
                        sceVu0Normalize(n11, n11);
                        Float sceVu0InnerProduct2 = sceVu0InnerProduct(frame + 0x260, frame + 0xd0);
                        *Pointer<uint32_t>(n6) = sceVu0InnerProduct2.bits;
                        if (sceVu0InnerProduct2 >= 0.25f)
                        {
                            Pointer<SetNearLockOnTargetFrame> setNearLockOnTargetFrame((i2 << 2) + (frame + 0));
                            setNearLockOnTargetFrame->candidates[0] = i4;
                            setNearLockOnTargetFrame->candidateDist[0] = distVector2.bits;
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
        int i5 = 0;
        for (int i6 = 0; turn(i6 < 16); i6++)
            Pointer<SetNearLockOnTargetFrame>(frame + 0)->sorted[i6] = -1;
        Pointer<SetNearLockOnTargetFrame> setNearLockOnTargetFrame2;
        Pointer<SetNearLockOnTargetFrame> setNearLockOnTargetFrame3;
        Float candidateDist2;
        while (turn(i5 < i2))
        {
            int i7 = 0;
            for (;;)
            {
                setNearLockOnTargetFrame2 = Pointer<SetNearLockOnTargetFrame>((i7 << 2) + (frame + 0));
                if (setNearLockOnTargetFrame2->candidates[0] != 0xffffffff)
                    break;
                loopTurned();
                i7++;
            }
            Float candidateDist = asFloat(setNearLockOnTargetFrame2->candidateDist[0]);
            for (int i8 = 0; turn(i8 < i2); i8++)
            {
                if (i8 != i5)
                {
                    setNearLockOnTargetFrame3 = Pointer<SetNearLockOnTargetFrame>((i8 << 2) + (frame + 0));
                    if (setNearLockOnTargetFrame3->candidates[0] != 0xffffffff)
                    {
                        candidateDist2 = asFloat(setNearLockOnTargetFrame3->candidateDist[0]);
                        if (candidateDist2 < candidateDist)
                        {
                            candidateDist = candidateDist2;
                            i7 = i8;
                        }
                    }
                }
            }
            int n12 = (i7 << 2) + (frame + 0) + 544;
            Pointer<SetNearLockOnTargetFrame>(frame + 0)->sorted[i5] = Element(SetNearLockOnTargetFrame, candidates, uint32_t(n12));
            Element(SetNearLockOnTargetFrame, candidates, uint32_t(n12)) = -1;
            i5++;
        }
        int sorted;
        if (!a1)
        {
            if (i2 == 1)
                sorted = Member(SetNearLockOnTargetFrame, sorted[0], frame + 0x2f0);
            else
            {
                if (i >= i2)
                    i = 0;
                if (w.dunLockOnIndex == Pointer<SetNearLockOnTargetFrame>(frame + 0)->sorted[i])
                    i++;
                if (i >= i2)
                    i = 0;
                sorted = Pointer<SetNearLockOnTargetFrame>(frame + 0)->sorted[i];
            }
        }
        else
            sorted = Member(SetNearLockOnTargetFrame, sorted[0], frame + 0x2f0);
        if (sorted == -1)
        {
            LockOffTargte();
            return 0;
        }
        if (w.dunLockOnIndex == sorted && !a1)
            return i2;
        if (sorted != -1)
        {
            int n13 = sorted * 13584;
            Pointer<MonsterModel> monsterModel2(w.nowMonstorUnit + n13 + 0x1fcd0);
            callAt<void>(Pointer<CCharacterVtbl>(monsterModel2->charas[0].vtable)->getPositionPtr, int(monsterModel2.address), int(frame + 0xc0));
            Member(FVector, y, uint32_t(n2)) = (asFloat(Member(FVector, y, uint32_t(n2))) + asFloat(Member(MonsterModel, charas[0].shopTalkScale, uint32_t(n13 + w.nowMonstorUnit + 0x1fd84)))).bits;
            CFrame_SetPosition(w.dunLockOnFrame, frame + 0xc0);
            w.dunLockOnSet = 1;
            w.dunCursorScale = Float(8.0f).bits;
            Member(FVector, w, frame + 0xcc) = Float(1.0f).bits;
            if (MGRotTransPers(frame + 0x330, frame + 0xc0, 0))
            {
                SetMonsterNameDrawFlag(1);
                int n14 = frame + 0x334;
                MonsterNamePosSet(int(Member(SetNearLockOnTargetFrame, screen[0], frame + 0x330) - 27648) >> 4, int(Member(SetNearLockOnTargetFrame, screen[1], uint32_t(n14)) - 30976) >> 4);
                enemyLifeGage().gaugeX = int(Member(SetNearLockOnTargetFrame, screen[0], frame + 0x330) - 27648) >> 4;
                enemyLifeGage().gaugeY = (int(Member(SetNearLockOnTargetFrame, screen[1], uint32_t(n14)) - 30976) >> 4) + 42;
            }
            else
            {
                SetMonsterNameDrawFlag(0);
                enemyLifeGage().targetSet = 0;
            }
            if (w.dunLockOnIndex != sorted)
            {
                dngMes2().mesId = -1;
                int n15 = sorted * 5;
                MonsterNameMake(int16_t(Member(MonsterSlot, half042, uint32_t(n15 * 80 + w.nowMonstorUnit + 0x1e412))));
            }
        }
        w.dunLockOnIndex = sorted;
        return i2;
    }

    // void setTargetCursor(int): the target cursor over the locked or targeted monster, its grow and step.
    DC_OVERLAY_FUNCTION(dun, 0x1dc07a0, "setTargetCursor__Fi", void, setTargetCursor, (int a0))
    {
        Frame<0xc0> frame;
        World &w = world();
        int n = frame + 0xa0;
        uint64_t reachScale45 = lockOnReachTable().reachScale45;
        *Pointer<Quad>(n) = *Pointer<Quad>(0x1dc1b20);
        *Pointer<uint64_t>(n + 16) = reachScale45;
        Float f = asFloat(*Pointer<uint32_t>((int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara) << 2) + (frame + 0) + 160));
        if (!a0)
        {
            w.dunCursorStep = SetNearLockOnTarget(0, 1);
            return;
        }
        int n2 = 1;
        int nowMonstorUnit = w.nowMonstorUnit;
        int dunLockOnIndex = w.dunLockOnIndex;
        int n3 = dunLockOnIndex * 5;
        int n4 = n3 * 80;
        int n5 = n4 + nowMonstorUnit;
        if (Pointer<MonsterSlot>(n5 + 0x1e3d0)->state != 2 || int(Member(MonsterSlot, life, uint32_t(n5 + 0x1e3f4))) <= 0)
            n2 = 0;
        if (!Member(MonsterSlot, lockOnSw, uint32_t(n4 + nowMonstorUnit + 0x1e4ec)))
            n2 = 0;
        sceVu0CopyVector(frame + 0x60, w.dunMainChara + 544);
        Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + w.dunLockOnIndex * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x50));
        Float distVector2 = DistVector2(frame + 0x60, frame + 0x50);
        int nowMonstorUnit2 = w.nowMonstorUnit;
        int dunLockOnIndex2 = w.dunLockOnIndex;
        int n6 = dunLockOnIndex2 * 5;
        int n7 = n6 * 80;
        if (distVector2 >= asFloat(Member(MonsterSlot, lockOnDist, uint32_t(n7 + nowMonstorUnit2 + 0x1e4e8))) * f)
            n2 = 0;
        if (int16_t(Member(MonsterSlot, half040, uint32_t(n7 + nowMonstorUnit2 + 0x1e410))) != 2)
        {
            sceVu0CopyVector(frame + 0x70, frame + 0x60);
            sceVu0CopyVector(frame + 0x80, frame + 0x50);
            Member(FVector, y, frame + 0x84) = 0;
            Member(FVector, y, frame + 0x74) = 0;
            Float distVector22 = DistVector2(frame + 0x70, frame + 0x80);
            int dunLockOnIndex3 = w.dunLockOnIndex;
            int n8 = dunLockOnIndex3 * 5;
            if (distVector22 <= 8.0f + asFloat(Member(MonsterSlot, radius, uint32_t(n8 * 80 + w.nowMonstorUnit + 0x1e414))) && asFloat(Member(FVector, y, frame + 0x64)) > 10.0f + asFloat(Member(FVector, y, frame + 0x54)))
                n2 = 0;
            Float f2 = asFloat(Member(FVector, y, frame + 0x64)) - asFloat(Member(FVector, y, frame + 0x54));
            if (f2 < 0.0f)
                f2 = -f2;
            if (f2 >= 80.0f)
                n2 = 0;
        }
        int n9 = frame + 0x54;
        Member(FVector, y, uint32_t(n9)) = (asFloat(Member(FVector, y, uint32_t(n9))) + 8.0f).bits;
        int n10 = frame + 0x5c;
        Member(FVector, w, uint32_t(n10)) = Float(1.0f).bits;
        int dunLockOnIndex4 = w.dunLockOnIndex;
        int n11 = dunLockOnIndex4 * 5;
        int n12 = n11 * 80 + w.nowMonstorUnit;
        if (Member(MonsterSlot, lockOnTrg, uint32_t(n12 + 0x1e4cc)))
            sceVu0CopyVector(frame + 0x50, n12 + 0x1e4d0);
        sceVu0CopyVector(0x1dc4500, frame + 0x50);
        int dunLockOnIndex5 = w.dunLockOnIndex;
        int n13 = dunLockOnIndex5 * 5;
        int n14 = n13 * 80 + w.nowMonstorUnit;
        Float dunCursorScale = asFloat(w.dunCursorScale);
        Float f3 = (12.0f + dunCursorScale) * asFloat(Member(MonsterSlot, lockOnWidth, uint32_t(n14 + 0x1e4e0)));
        Float f4 = (6.0f + dunCursorScale / 2.0f) * asFloat(Member(MonsterSlot, lockOnHeight, uint32_t(n14 + 0x1e4e4)));
        if (int16_t(Member(MonsterSlot, half042, uint32_t(n14 + 0x1e412))) > 0 && int16_t(Member(MonsterSlot, half040, uint32_t(n14 + 0x1e410))) != 2)
        {
            enemyLifeGage().lifeMax = Member(MonsterSlot, maxLife, uint32_t(n14 + 0x1e3f0));
            enemyLifeGage().lifeNow = Member(MonsterSlot, life, uint32_t(n14 + 0x1e3f4));
            enemyLifeGage().targetSet = 1;
            enemyLifeGage().gaugeX = 640;
            enemyLifeGage().gaugeY = 0;
        }
        Member(FVector, y, uint32_t(n9)) = (asFloat(Member(FVector, y, uint32_t(n9))) + 10.0f).bits;
        Member(FVector, w, uint32_t(n10)) = Float(1.0f).bits;
        if (MGRotTransPers(frame + 0x90, frame + 0x50, 0))
        {
            int dunLockOnIndex6 = w.dunLockOnIndex;
            int n15 = dunLockOnIndex6 * 5;
            MonsterNameMake(int16_t(Member(MonsterSlot, half042, uint32_t(n15 * 80 + w.nowMonstorUnit + 0x1e412))));
            int n16 = frame + 0x94;
            MonsterNamePosSet(int(*Pointer<uint32_t>(frame + 0x90) - 27648) >> 4, int(*Pointer<uint32_t>(n16) - 30976) >> 4);
            enemyLifeGage().gaugeX = int(*Pointer<uint32_t>(frame + 0x90) - 27648) >> 4;
            enemyLifeGage().gaugeY = (int(*Pointer<uint32_t>(n16) - 30976) >> 4) + 42;
            SetMonsterNameDrawFlag(1);
        }
        else
        {
            SetMonsterNameDrawFlag(0);
            enemyLifeGage().targetSet = 0;
        }
        DrawtargetCursor(0x1dc4500, f3, f4, asFloat(w.dunCursorScale));
        int weaponId = int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->weaponId);
        if ((weaponId == 303 || weaponId == 312) && w.dunTarget)
        {
            int dunLockOnIndex7 = w.dunLockOnIndex;
            int n17 = dunLockOnIndex7 * 5;
            if (int16_t(Member(MonsterSlot, half042, uint32_t(n17 * 80 + w.nowMonstorUnit + 0x1e412))) > 0 && fptosi(100.0f * Float(rand()) / 2.1474836e+09f) < 3)
            {
                int dunLockOnIndex8 = w.dunLockOnIndex;
                int n18 = dunLockOnIndex8 * 5;
                int half042 = int16_t(Member(MonsterSlot, half042, uint32_t(n18 * 80 + w.nowMonstorUnit + 0x1e412)));
                CDngMessageMan_SetSteevMes(0x1ea7690, half042 * 10 + 4000);
            }
        }
        if (n2)
        {
            Float dunCursorScale2 = asFloat(w.dunCursorScale);
            if (dunCursorScale2 <= 0.0f)
            {
                w.dunCursorScale = 0;
                return;
            }
            w.dunCursorScale = (dunCursorScale2 - 0.5f).bits;
            return;
        }
        Float dunCursorScale3 = asFloat(w.dunCursorScale);
        if (dunCursorScale3 < 8.0f)
        {
            w.dunCursorScale = (dunCursorScale3 + 0.25f).bits;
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
        World &w = world();
        CFrame_GetRotation(w.dunMainChara, frame + 0x20);
        Float atan2f2 = atan2f(asFloat(a0->x), asFloat(a0->z));
        int n = frame + 0x24;
        Member(FVector, y, uint32_t(n)) = atan2f2.bits;
        Float f = atan2f2 - asFloat(*Pointer<uint32_t>(0x2a18a0));
        Member(FVector, y, uint32_t(n)) = f.bits;
        if (f <= asFloat(*Pointer<uint32_t>(0x2a1d1c)))
            Member(FVector, y, uint32_t(n)) = (asFloat(Member(FVector, y, uint32_t(n))) + asFloat(*Pointer<uint32_t>(0x2a1d20))).bits;
        CFrame_SetRotation(w.dunMainChara, asFloat(Pointer<FVector>(frame + 0x20)->x), asFloat(Member(FVector, y, uint32_t(n))), asFloat(Member(FVector, z, frame + 0x28)));
    }

    // void DelActiveItem(int): an active item's model removed.
    DC_OVERLAY_FUNCTION(dun, 0x1dbf9d0, "DelActiveItem__Fi", void, DelActiveItem, (int a0))
    {
        int n = (a0 << 1) + (world().dunStatus + 17248);
        int n2 = n + 6;
        if (int16_t(Element(CDngStatusData, slotCounts, uint32_t(n + 6))) != 1)
        {
            Element(CDngStatusData, slotCounts, uint32_t(n2))--;
            return;
        }
        Element(CDngStatusData, slotItems, uint32_t(n)) = 65535;
        Element(CDngStatusData, slotCounts, uint32_t(n2)) = 0;
        int n3 = (a0 << 2) + 0x1ec7884;
        int slotModels = Element(ActiveItem, slotModels, uint32_t(n3));
        if (slotModels == -1)
            return;
        CMainItemModel_DeleteModel(activeItem().modelMan, slotModels);
        Element(ActiveItem, slotModels, uint32_t(n3)) = -1;
    }

    // int Run_TrapCircle(MAP_TRAP_CIRCLE *): a trap circle's effect on the player (ailments, the weapon).
    DC_OVERLAY_FUNCTION(dun, 0x1dbfa70, "Run_TrapCircle__FP15MAP_TRAP_CIRCLE", int, Run_TrapCircle, (Pointer<TrapCircle> a0))
    {
        World &w = world();
        if (!a0)
            return 0;
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        int n = dunStatus.address + 17222;
        int money = dunStatus->money;
        int chara = int8_t(dunStatus->chara);
        int n2 = int8_t(*Pointer<uint8_t>(dunStatus.address + 17216 + chara));
        int n3 = n2 * 248;
        int n4 = dunStatus.address + chara * 2728 + n3 + 17676;
        int n5 = -1;
        int n6 = 0;
        int effect = a0->effect;
        int n7 = int16_t(*Pointer<uint16_t>(n3 + (chara * 2728 + dunStatus.address) + 17676));
        int n8 = *Pointer<uint32_t>((chara << 2) + 0x1dc1b00);
        if (n7 == n8 || n7 == n8 + 1)
            effect = 0;
        if (uint32_t(effect) < 10)
        {
            jumpTable();
            switch (effect)
            {
            case 0:
                BtSetStatusErr(8);
                n6 = 225;
                break;
            case 1:
            {
                int n9 = fptosi(Float(money) * asFloat(*Pointer<uint32_t>(0x2a1af8))) + 10;
                if (money + n9 >= 65535)
                    dunStatus->money = 65535;
                else
                    dunStatus->money += n9;
                n6 = 225;
                break;
            }
            case 2:
                n5 = 0;
                n6 = 225;
                break;
            case 3:
                n5 = 2;
                n6 = 225;
                break;
            case 4:
                n5 = 4;
                n6 = 225;
                break;
            case 5:
                CMonstorUnit_AllBin2(w.nowMonstorUnit);
                n6 = 226;
                break;
            case 6:
            {
                Float f = Float(money);
                int fptosi2 = fptosi(f - asFloat(*Pointer<uint32_t>(0x2a1c50)) * f);
                if (fptosi2 <= 0)
                    fptosi2 = 0;
                Member(CDngStatusData, money, uint32_t(n)) = fptosi2;
                n6 = 226;
                break;
            }
            case 7:
                n5 = 1;
                n6 = 226;
                break;
            case 8:
                n5 = 3;
                n6 = 226;
                break;
            default:
                n5 = 5;
                n6 = 226;
                break;
            }
        }
        if (n5 != -1)
        {
            WeaponDataChangeByRGate(n4, n5);
            SetWeaponAttachStatus(w.nowWeaponHave);
        }
        SndSePlay(n6, -1, 0);
        return effect;
    }
}
