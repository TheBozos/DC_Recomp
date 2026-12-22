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
    DC_OVERLAY_ROUTINE(dun, 0x1dbfed0, "DrawtargetCursor__FPffff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        // A sprite: its texture rectangle (u, v, 16, 16) at sp + tex, its screen one (x, y word, 16, 16) at sp + at.
        const auto sprite = [&](uint32_t at, uint32_t tex, uint32_t u, uint32_t v, uint32_t x, uint32_t yWord) {
            word(call, call.sp() + tex) = u;
            word(call, call.sp() + tex + 4) = v;
            r[3].ud[0] = 0x10;
            word(call, call.sp() + tex + 8) = 0x10;
            word(call, call.sp() + tex + 12) = 0x10;
            r[4].ud[0] = sx(word(call, yWord));
            r[2].ud[0] = sx(word(call, call.sp() + x));
            word(call, call.sp() + at) = r[2].uw[0];
            word(call, call.sp() + at + 4) = r[4].uw[0];
            word(call, call.sp() + at + 8) = 0x10;
            word(call, call.sp() + at + 12) = 0x10;
            r[8].ud[0] = w.targetCursorSize & 0xff;
            r[4].ud[0] = 0;
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + at);
            r[7].ud[0] = sx(call.sp() + tex);
        };
        switch (call.from)
        {
        case 0x1dbff1c: goto textured;
        case 0x1dbff2c: goto unfiltered;
        case 0x1dbff54: goto projected;
        case 0x1dbffe8: goto sized;
        case 0x1dc0040: goto sprite1;
        case 0x1dc0088: goto sprite2;
        case 0x1dc00d4: goto sprite3;
        case 0x1dc011c: goto drawn;
        case 0x1dc0128: goto filtered;
        case 0x1dc0130: goto out;
        default: break;
        }
        call.open(0xf0, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(0x1c75870); // the CTextureManager
        r[5].ud[0] = sx(0x1dc33c8);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dbff1c)) // CTextureManager::GetTexture(name, -1)
            return;
    textured:
        r[16] = r[2];
        r[4] = r[0];
        if (call.callGuest(8, kSetBilinear, 0x1dbff2c))
            return;
    unfiltered:
        r[2].ud[0] = 0x3f800000;
        word(call, r[17].uw[0] + 0xc) = 0x3f800000;
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6] = r[17];
        f[12] = f[22];
        f[13] = f[21];
        r[7] = r[0];
        if (call.callGuest(8, 0x12e740, 0x1dbff54)) // MGRotTransPers3DSprite
            return;
    projected:
        if (r[2].ud[0] != 0)
        {
            r[17].ud[0] = sx(call.sp() + 0x54);
            r[18].ud[0] = sx(call.sp() + 0x64);
            for (const auto [at, offset] : {std::pair{call.sp() + 0x50, 0xffff93f8u}, std::pair{r[17].uw[0], 0xffff86f8u},
                                            std::pair{call.sp() + 0x60, 0xffff93f8u}, std::pair{r[18].uw[0], 0xffff86f8u}})
            {
                r[2].ud[0] = sx(word(call, at) + offset);
                word(call, at) = r[2].uw[0];
            }
            for (const auto [at, shift] : {std::pair{call.sp() + 0x50, 4}, std::pair{r[17].uw[0], 3},
                                           std::pair{call.sp() + 0x60, 4}, std::pair{r[18].uw[0], 3}})
            {
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(word(call, at)) >> shift));
                word(call, at) = r[2].uw[0];
            }
            r[2].ud[0] = sbyte(w.targetCursorStarted);
            if (r[2].ud[0] != 0)
                goto counted;
            r[2].ud[0] = 0x41800000; // 16.0f
            f[0] = 0x41800000;
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, kFptosi, 0x1dbffe8))
                return;
        sized:
            w.targetCursorSize = r[2].uw[0];
            r[2].ud[0] = 1;
            w.targetCursorStarted = 1;
        counted:
            sprite(0x70, 0x80, 0, 0x20, 0x50, r[17].uw[0]);
            if (call.callGuest(8, kSet2DSprite, 0x1dc0040))
                return;
        sprite1:
            sprite(0x90, 0xa0, 0, 0, 0x60, r[17].uw[0]);
            if (call.callGuest(8, kSet2DSprite, 0x1dc0088))
                return;
        sprite2:
            sprite(0xb0, 0xc0, 0, 0x30, 0x50, r[18].uw[0]);
            if (call.callGuest(8, kSet2DSprite, 0x1dc00d4))
                return;
        sprite3:
            sprite(0xd0, 0xe0, 0, 0x10, 0x60, r[18].uw[0]);
            if (call.callGuest(8, kSet2DSprite, 0x1dc011c))
                return;
        }
    drawn:
        r[4].ud[0] = 1;
        if (call.callGuest(8, kSetBilinear, 0x1dc0128))
            return;
    filtered:
        if (call.callGuest(8, 0x1dbfd10, 0x1dc0130)) // DrawTargetLife
            return;
    out:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xf0, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbfed0, 0x1dbff1c, 0x1dbff2c, 0x1dbff54, 0x1dbffe8, 0x1dc0040, 0x1dc0088, 0x1dc00d4,
                       0x1dc011c, 0x1dc0128, 0x1dc0130);

    // float setUnitDamageColor(int start): a unit's damage flash, its colour 128 + 80 sin(phase) while it runs
    // (started by start, the phase stepping by 0x2A1DC4's float to 0x2A1DC8's), back to 128 after.
    DC_OVERLAY_FUNCTION(dun, 0x1dc0f20, "setUnitDamageColor__Fi", void, setUnitDamageColor, (int start))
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
            return;
        Float f = asFloat(w.damagePhase) + asFloat(*Pointer<uint32_t>(0x2a1dc4));
        w.damagePhase = f.bits;
        w.damageColor = (128.0f + 80.0f * sinf(f)).bits;
        if (asFloat(w.damagePhase) < asFloat(*Pointer<uint32_t>(0x2a1dc8)))
            return;
        w.damageOn = 0;
        w.damageColor = Float(128.0f).bits;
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
            int n8 = (n7 + (n7 << 2)) << 4;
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
                int n15 = (sorted << 2) + sorted;
                MonsterNameMake(int16_t(Member(MonsterSlot, half042, uint32_t(((n15 + (n15 << 2)) << 4) + w.nowMonstorUnit + 0x1e412))));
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
        int n3 = (dunLockOnIndex << 2) + dunLockOnIndex;
        int n4 = (n3 + (n3 << 2)) << 4;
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
        int n6 = (dunLockOnIndex2 << 2) + dunLockOnIndex2;
        int n7 = (n6 + (n6 << 2)) << 4;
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
            int n8 = (dunLockOnIndex3 << 2) + dunLockOnIndex3;
            if (distVector22 <= 8.0f + asFloat(Member(MonsterSlot, radius, uint32_t(((n8 + (n8 << 2)) << 4) + w.nowMonstorUnit + 0x1e414))) && asFloat(Member(FVector, y, frame + 0x64)) > 10.0f + asFloat(Member(FVector, y, frame + 0x54)))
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
        int n11 = (dunLockOnIndex4 << 2) + dunLockOnIndex4;
        int n12 = ((n11 + (n11 << 2)) << 4) + w.nowMonstorUnit;
        if (Member(MonsterSlot, lockOnTrg, uint32_t(n12 + 0x1e4cc)))
            sceVu0CopyVector(frame + 0x50, n12 + 0x1e4d0);
        sceVu0CopyVector(0x1dc4500, frame + 0x50);
        int dunLockOnIndex5 = w.dunLockOnIndex;
        int n13 = (dunLockOnIndex5 << 2) + dunLockOnIndex5;
        int n14 = ((n13 + (n13 << 2)) << 4) + w.nowMonstorUnit;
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
            int n15 = (dunLockOnIndex6 << 2) + dunLockOnIndex6;
            MonsterNameMake(int16_t(Member(MonsterSlot, half042, uint32_t(((n15 + (n15 << 2)) << 4) + w.nowMonstorUnit + 0x1e412))));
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
            int n17 = (dunLockOnIndex7 << 2) + dunLockOnIndex7;
            if (int16_t(Member(MonsterSlot, half042, uint32_t(((n17 + (n17 << 2)) << 4) + w.nowMonstorUnit + 0x1e412))) > 0 && fptosi(100.0f * Float(at_1046f8()) / 2.1474836e+09f) < 3)
            {
                int dunLockOnIndex8 = w.dunLockOnIndex;
                int n18 = (dunLockOnIndex8 << 2) + dunLockOnIndex8;
                int half042 = int16_t(Member(MonsterSlot, half042, uint32_t(((n18 + (n18 << 2)) << 4) + w.nowMonstorUnit + 0x1e412)));
                CDngMessageMan_SetSteevMes(0x1ea7690, (((half042 << 2) + half042) << 1) + 4000);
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
    DC_OVERLAY_ROUTINE(dun, 0x1dbfa70, "Run_TrapCircle__FP15MAP_TRAP_CIRCLE", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dbfb4c: goto L1dbfb4c;
        case 0x1dbfb64: goto L1dbfb64;
        case 0x1dbfbbc: goto L1dbfbbc;
        case 0x1dbfbcc: goto L1dbfbcc;
        case 0x1dbfbdc: goto L1dbfbdc;
        case 0x1dbfbec: goto L1dbfbec;
        case 0x1dbfc04: goto L1dbfc04;
        case 0x1dbfc40: goto L1dbfc40;
        case 0x1dbfc50: goto L1dbfc50;
        case 0x1dbfc60: goto L1dbfc60;
        case 0x1dbfb58: goto L1dbfb58;
        case 0x1dbfb80: goto L1dbfb80;
        case 0x1dbfbf8: goto L1dbfbf8;
        case 0x1dbfc24: goto L1dbfc24;
        case 0x1dbfc84: goto L1dbfc84;
        case 0x1dbfc90: goto L1dbfc90;
        case 0x1dbfca4: goto L1dbfca4;
        default: break;
        }
        call.open(0x80, saves);
        if (r[4].ud[0] != 0)
        {
            r[20].ud[0] = sx(world().dunStatus);
            r[22].ud[0] = sx(r[20].uw[0] + 0x4346);
            r[21].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[20].uw[0]);
            r[2] = r[21];
            r[8].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[20].uw[0])));
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[20].uw[0] + 0x4340) + r[8].uw[0])));
            r[3].ud[0] = sx((r[6].uw[0] << 5) - r[6].uw[0]);
            r[7].ud[0] = sx(r[3].uw[0] << 3);
            r[6].ud[0] = 0xaa8;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[6].uw[0]);
            r[3].ud[0] = sx((r[20].uw[0] + r[3].uw[0]) + r[7].uw[0]);
            r[19].ud[0] = sx(r[3].uw[0] + 0x450c);
            r[16].ud[0] = sx(0xffffffff);
            r[17] = {};
            r[18].ud[0] = sx(DC_FIELD(TrapCircle, effect, call.ram, r[4].uw[0]));
            r[3].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[8].uw[0], r[6].uw[0]);
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, (r[7].uw[0] + (r[3].uw[0] + r[20].uw[0])) + 0x450c)));
            r[6].ud[0] = sx(r[8].uw[0] << 2);
            r[3].ud[0] = 0x1dc0000;
            r[3].ud[0] = sx(0x1dc1b00u + r[6].uw[0]);
            r[3].ud[0] = sx(word(call, r[3].uw[0]));
            if (r[7].ud[0] == r[3].ud[0])
                goto L1dbfb20;
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            if (r[7].ud[0] == r[3].ud[0])
            {
            L1dbfb20:
                r[18] = {};
            }
            r[1].ud[0] = r[18].ud[0] < 0xa ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = 0x1dc0000;
                r[6].ud[0] = 0x1dc33a0;
                r[3].ud[0] = sx(word(call, (r[18].uw[0] << 2) + r[6].uw[0]));
                {
                    const uint32_t target = r[3].uw[0];
                    if (call.checkpoint(8, target))
                        return;
                    if (call.jump(target))
                        return;
                    switch (target)
                    {
                    case 0x1dbfb4c: goto L1dbfb4c;
                    case 0x1dbfb64: goto L1dbfb64;
                    case 0x1dbfbbc: goto L1dbfbbc;
                    case 0x1dbfbcc: goto L1dbfbcc;
                    case 0x1dbfbdc: goto L1dbfbdc;
                    case 0x1dbfbec: goto L1dbfbec;
                    case 0x1dbfc04: goto L1dbfc04;
                    case 0x1dbfc40: goto L1dbfc40;
                    case 0x1dbfc50: goto L1dbfc50;
                    case 0x1dbfc60: goto L1dbfc60;
                    default: break;
                    }
                    call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
                    return;
                }
            L1dbfb4c:
                r[4].ud[0] = 8;
                if (call.callGuest(8, 0x1b1bb0, 0x1dbfb58)) // BtSetStatusErr
                    return;
            L1dbfb58:
                r[17].ud[0] = 0xe1;
                goto L1dbfc68;
            L1dbfb64:
                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                f[0] = gpWord(call, -0x7cf8);
                f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1dbfb80)) // fptosi
                    return;
            L1dbfb80:
                r[4].ud[0] = sx(r[2].uw[0] + 0xa);
                r[3].ud[0] = 0xffff;
                r[2].ud[0] = sd(sx(r[21].uw[0] + r[4].uw[0])) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    DC_FIELD(CDngStatusData, money, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                }
                else
                {
                    r[2].ud[0] = DC_FIELD(CDngStatusData, money, call.ram, r[20].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                    DC_FIELD(CDngStatusData, money, call.ram, r[20].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                }
                r[17].ud[0] = 0xe1;
                goto L1dbfc68;
            L1dbfbbc:
                r[16] = {};
                r[17].ud[0] = 0xe1;
                goto L1dbfc68;
            L1dbfbcc:
                r[16].ud[0] = 2;
                r[17].ud[0] = 0xe1;
                goto L1dbfc68;
            L1dbfbdc:
                r[16].ud[0] = 4;
                r[17].ud[0] = 0xe1;
                goto L1dbfc68;
            L1dbfbec:
                r[4].ud[0] = sx(world().nowMonstorUnit);
                if (call.callGuest(8, 0x1d8360, 0x1dbfbf8)) // CMonstorUnit::AllBin2
                    return;
            L1dbfbf8:
                r[17].ud[0] = 0xe2;
                goto L1dbfc68;
            L1dbfc04:
                f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
                f[0] = bozo::fmul(call.ctx, gpWord(call, -0x7ba0), f[1]);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1dbfc24)) // fptosi
                    return;
            L1dbfc24:
                if (sd(r[2].ud[0]) <= 0)
                {
                    r[2] = {};
                }
                DC_MEMBER(CDngStatusData, money, call.ram, r[22].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                r[17].ud[0] = 0xe2;
                goto L1dbfc68;
            L1dbfc40:
                r[16].ud[0] = 1;
                r[17].ud[0] = 0xe2;
                goto L1dbfc68;
            L1dbfc50:
                r[16].ud[0] = 3;
                r[17].ud[0] = 0xe2;
                goto L1dbfc68;
            L1dbfc60:
                r[16].ud[0] = 5;
                r[17].ud[0] = 0xe2;
            }
        L1dbfc68:
            r[2].ud[0] = sx(0xffffffff);
            if (r[16].ud[0] != r[2].ud[0])
            {
                r[4] = r[19];
                r[5] = r[16];
                if (call.callGuest(8, 0x20fce0, 0x1dbfc84)) // WeaponDataChangeByRGate
                    return;
            L1dbfc84:
                r[4].ud[0] = sx(world().nowWeaponHave);
                if (call.callGuest(8, 0x225aa0, 0x1dbfc90)) // SetWeaponAttachStatus
                    return;
            }
        L1dbfc90:
            r[4] = r[17];
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1dbfca4)) // SndSePlay
                return;
        L1dbfca4:
            r[2] = r[18];
        }
        call.close(0x80, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbfa70, 0x1dbfb4c, 0x1dbfb64, 0x1dbfbbc, 0x1dbfbcc, 0x1dbfbdc, 0x1dbfbec, 0x1dbfc04,
                            0x1dbfc40, 0x1dbfc50, 0x1dbfc60, 0x1dbfb58, 0x1dbfb80, 0x1dbfbf8, 0x1dbfc24, 0x1dbfc84,
                            0x1dbfc90, 0x1dbfca4);
}
