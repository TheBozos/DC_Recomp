// The dungeon overlay's Ozumond actions (the boss's attacks start): BattleActionOn_Ozumond (its normal attack),
// _H (when its hit counter (0x1DC44C8, a float) reaches 100) and _F: unless an action runs (0x1DC4490) or (for the
// first and last) another is pending (0x1DC4524), the action's state set (0x1DC4490.. : kind 11 or 0, running,
// its frame 0, scale 1 or 30), the battle told (dunBattleTold), sound 0x1A4, and a 30-frame wait. That wait left
// guest RAM for the native world (world.h: ozumondWait); nothing else reads it. BattleActionPlay_Ozumond runs the
// normal attack's frames, BattleActionPlay_Ozumond_H the machine gun's and _F the flame's (their frame counters,
// function statics, native too: world.h: ozumondHTimer, ozumondF...; BattleActionOn_Ozumond_F clears the flame's).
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
        constexpr uint32_t kSound = 0x15a6b0;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }

        // The sound and the wait, after the state is set (all three end the same way).
        bool sound(const Call &call, uint32_t site)
        {
            auto &r = call.ctx->r;
            r[4].ud[0] = 0x1a4;
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            return call.callGuest(8, kSound, site);
        }
        void waited(const Call &call)
        {
            call.ctx->r[3].ud[0] = 0x1e;
            world().ozumondWait = 0x1e;
        }
    }

    // void BattleActionOn_Ozumond(): kind 11, scale 1.
    DC_OVERLAY_FUNCTION(dun, 0x1dbdb40, "BattleActionOn_Ozumond__Fv", void, BattleActionOn_Ozumond, ())
    {
        World &w = world();
        if (btActStatus().attackRunning)
            return;
        if (btActStatus().ozumondPending)
            return;
        btActStatus().attackKind = 11;
        btActStatus().attackRunning = 1;
        btActStatus().buttonReleased = 0;
        btActStatus().effectStarted = 0;
        btActStatus().attackScale = Float(1.0f).bits;
        w.dunBattleTold = 1;
        SndSePlay(420, -1, 0);
        w.ozumondWait = 30;
    }

    // void BattleActionOn_Ozumond_H(): when (int)hits is 100: kind 11, the hits 0, scale 30.
    DC_OVERLAY_FUNCTION(dun, 0x1dbdbd0, "BattleActionOn_Ozumond_H__Fv", void, BattleActionOn_Ozumond_H, ())
    {
        World &w = world();
        if (btActStatus().attackRunning)
            return;
        if (fptosi(asFloat(btActStatus().gauge)) != 100)
            return;
        btActStatus().attackKind = 11;
        btActStatus().attackRunning = 1;
        btActStatus().buttonReleased = 0;
        btActStatus().effectStarted = 0;
        btActStatus().gauge = 0;
        btActStatus().attackScale = Float(30.0f).bits;
        w.dunBattleTold = 1;
        SndSePlay(420, -1, 0);
        w.ozumondWait = 30;
    }

    // void BattleActionOn_Ozumond_F(): kind 0; gp - 0x6150 0.
    DC_OVERLAY_FUNCTION(dun, 0x1dbdc70, "BattleActionOn_Ozumond_F__Fv", void, BattleActionOn_Ozumond_F, ())
    {
        World &w = world();
        if (btActStatus().attackRunning)
            return;
        if (btActStatus().ozumondPending)
            return;
        btActStatus().attackKind = 0;
        btActStatus().attackRunning = 1;
        btActStatus().buttonReleased = 0;
        btActStatus().effectStarted = 0;
        w.dunBattleTold = 1;
        w.ozumondFTimer = 0;
        SndSePlay(420, -1, 0);
        w.ozumondWait = 30;
    }

    // void BattleActionPlay_Ozumond(int still): its normal attack's frames, while the kind is 11: the shot's aim
    // (its damage, (w + h) / 2 of the status record at nowWeaponHave, doubled when StatusErrCheck(8)), the hits counter
    // less 1.5 - its speed x the factor at gp - 0x7BEC (the action ends at 0: the record's flags cleared, pending,
    // kind 18 or 11), the muzzle (the frame "0x1DC2F98"'s position, or the shot vector out of the character with the
    // 0x1EA1D30 offset, 10 higher), every 10 frames the effect at the muzzle and the machine gun's shot (a 10-long
    // vector toward the target), SwordDmgCheck1(0.5, 0); the end of the action (frame 1) clears it and the effect.
    // Its two 10-frame counters (function statics, each with its started byte) left guest RAM for the native world
    // (world.h: ozumondEffectTimer, ozumondShotTimer).
    DC_OVERLAY_FUNCTION(dun, 0x1dbdcf0, "BattleActionPlay_Ozumond__Fi", void, BattleActionPlay_Ozumond, (int still))
    {
        Frame<0x70> frame;
        World &w = world();
        Pointer<WeaponHave> nowWeaponHave(w.nowWeaponHave);
        int n = (int16_t(nowWeaponHave->attack) >> 1) + (int16_t(nowWeaponHave->magic) >> 1);
        if (StatusErrCheck(8))
            n = n << 1;
        Float f = 1.5f - asFloat(*Pointer<uint32_t>(0x2a1c04)) * Float(int16_t(*Pointer<uint16_t>(w.nowWeaponHave + 8)));
        if (btActStatus().attackKind != 11)
            return;
        if (!CGamePad_On(0x1cbc540, w.dunActionButton))
            btActStatus().buttonReleased = 1;
        SndSeSeqPlayStop(400, 5, 0);
        Float f2 = asFloat(btActStatus().gauge) - f;
        btActStatus().gauge = f2.bits;
        if (f2 <= 0.0f)
        {
            btActStatus().effectState = 0;
            btActStatus().motion = 0;
            btActStatus().attackRunning = 0;
            btActStatus().ozumondPending = 1;
            if (w.dunTarget)
                btActStatus().motion = 18;
        }
        btActStatus().motion = 11;
        if (still)
        {
            setShotVector(frame + 0x50, 3.5f, asFloat(w.dunEyeYaw), asFloat(w.dunEyePitch));
            sceVu0CopyVector(frame + 0x40, 0x1ea1d30);
            *Pointer<uint32_t>(frame + 0x44) = (asFloat(*Pointer<uint32_t>(frame + 0x44)) + 10.0f).bits;
        }
        else
        {
            getFramePos(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x1dc2f98, frame + 0x40);
            getCharacterVector(frame + 0x50, 0.0f);
        }
        sceVu0CopyVector(frame + 0x60, frame + 0x50);
        Float f3 = asFloat(*Pointer<uint32_t>(frame + 0x40));
        *Pointer<uint32_t>(frame + 0x50) = (asFloat(*Pointer<uint32_t>(frame + 0x50)) + f3).bits;
        Float f4 = asFloat(*Pointer<uint32_t>(frame + 0x44));
        *Pointer<uint32_t>(frame + 0x54) = (asFloat(*Pointer<uint32_t>(frame + 0x54)) + f4).bits;
        Float f5 = asFloat(*Pointer<uint32_t>(frame + 0x48));
        *Pointer<uint32_t>(frame + 0x58) = (asFloat(*Pointer<uint32_t>(frame + 0x58)) + f5).bits;
        if (w.dunTarget)
        {
            *Pointer<uint32_t>(frame + 0x60) = (asFloat(btActStatus().tipX) - f3).bits;
            *Pointer<uint32_t>(frame + 0x64) = (asFloat(btActStatus().tipY) - f4).bits;
            *Pointer<uint32_t>(frame + 0x68) = (asFloat(btActStatus().tipZ) - f5).bits;
        }
        if (!w.ozumondEffectStarted)
        {
            w.ozumondEffectTimer = 0;
            w.ozumondEffectStarted = 1;
        }
        w.ozumondEffectTimer++;
        if (w.ozumondEffectTimer >= 10)
        {
            w.ozumondEffectTimer = 0;
            if (!still)
            {
                int frame2 = CFrame_SearchFrame(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x1dc2f98);
                CSHOT_EFFECT_Set(w.dunShotEffect, frame + 0x40, frame + 0x50, -1, -1, 0, frame2, -1);
            }
        }
        if (!w.ozumondShotStarted)
        {
            w.ozumondShotTimer = 0;
            w.ozumondShotStarted = 1;
        }
        w.ozumondShotTimer++;
        if (w.ozumondShotTimer >= 10)
        {
            w.ozumondShotTimer = 0;
            int n2 = frame + 0x60;
            sceVu0Normalize(n2, n2);
            int n3 = frame + 0x60;
            sceVu0ScaleVectorXYZ(n3, n3, 10.0f);
            CSHOT_MACHINGUN_Set(0x1efb030, frame + 0x40, frame + 0x60, n, 0);
            btActStatus().sinceAttack = 0;
            SwordDmgCheck1(0.5f, 0);
        }
        if (btActStatus().buttonReleased != 1)
            return;
        btActStatus().effectState = 0;
        btActStatus().motion = 0;
        btActStatus().attackRunning = 0;
        if (w.dunTarget)
            btActStatus().motion = 18;
        CSHOT_EFFECT_OffEffect(w.dunShotEffect, -1);
    }

    // The machine gun's and flame's shared pieces.
    namespace
    {
        constexpr uint32_t kPad = 0x1cbc540,
                           kCopyVector = 0x121830, kDmgCheck = 0x1db9b30, kFlame = 0x1efb2f0;

        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        // The action over: its effect, action and running cleared, the action 18 against a monster.
        void over(const Call &call, int reg)
        {
            auto &r = call.ctx->r;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).effectState = 0;
            btActStatus(call.ram).motion = 0;
            btActStatus(call.ram).attackRunning = 0;
            r[reg].ud[0] = sx(world().dunTarget);
            if (r[reg].ud[0] != 0)
            {
                r[reg].ud[0] = 0x12;
                btActStatus(call.ram).motion = 0x12;
            }
        }
        // Whether the attack button is up: CGamePad::On on the button.
        bool buttonOn(const Call &call, uint32_t site)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = kPad;
            r[5].ud[0] = sx(world().dunActionButton);
            return call.callGuest(8, 0x12b810, site);
        }
        // The muzzle into sp + at, the shot's vector into sp + at + 0x10: the frame 0x1DC2F98's position and the
        // character's vector (own), or the shot vector (speed, aim) and the 0x1EA1D30 offset 10 higher.
        struct Muzzle
        {
            uint32_t framePos, vector, shot, offset, raised;
        };
    }

    // void BattleActionPlay_Ozumond_H(int aimed): the machine gun held (kind 11): the button let go starts the end
    // (frame 1, the counter at 10); every 10 frames of it the sound 0x199, the muzzle (as BattleActionPlay_Ozumond,
    // speed 3.5 when aimed) and a shot (CSHOT_EFFECT::Set, 5, at the target when fighting a monster, else 0..5 along
    // the vector; then its target, weapon status, element and damage (the record's, doubled under status error 8)),
    // the end and SwordDmgCheck1(2, 0); the end clears the action. Its 10-frame counter (a function static) left
    // guest RAM for the native world (world.h: ozumondHTimer).
    DC_OVERLAY_FUNCTION(dun, 0x1dbe0c0, "BattleActionPlay_Ozumond_H__Fi", void, BattleActionPlay_Ozumond_H, (int aimed))
    {
        Frame<0x70> frame;
        World &w = world();
        Pointer<WeaponHave> nowWeaponHave(w.nowWeaponHave);
        int element = int8_t(nowWeaponHave->element);
        int attack = int16_t(nowWeaponHave->attack);
        if (StatusErrCheck(8))
            attack = attack << 1;
        if (btActStatus().attackKind != 11)
            return;
        if (!CGamePad_On(kPad, w.dunActionButton))
        {
            btActStatus().buttonReleased = 1;
            w.ozumondHTimer = 10;
        }
        btActStatus().motion = 11;
        w.ozumondHTimer++;
        if (w.ozumondHTimer >= 10)
        {
            w.ozumondHTimer = 0;
            SndSeSeqPlayStop(409, 5, 0);
            if (aimed)
            {
                setShotVector(frame + 0x50, 3.5f, asFloat(w.dunEyeYaw), asFloat(w.dunEyePitch));
                sceVu0CopyVector(frame + 0x40, 0x1ea1d30);
                *Pointer<uint32_t>(frame + 0x44) = (asFloat(*Pointer<uint32_t>(frame + 0x44)) + 10.0f).bits;
            }
            else
            {
                getFramePos(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x1dc2f98, frame + 0x40);
                getCharacterVector(frame + 0x50, 0.0f);
            }
            sceVu0CopyVector(frame + 0x60, frame + 0x50);
            *Pointer<uint32_t>(frame + 0x50) = (asFloat(*Pointer<uint32_t>(frame + 0x50)) + asFloat(*Pointer<uint32_t>(frame + 0x40))).bits;
            *Pointer<uint32_t>(frame + 0x54) = (asFloat(*Pointer<uint32_t>(frame + 0x54)) + asFloat(*Pointer<uint32_t>(frame + 0x44))).bits;
            *Pointer<uint32_t>(frame + 0x58) = (asFloat(*Pointer<uint32_t>(frame + 0x58)) + asFloat(*Pointer<uint32_t>(frame + 0x48))).bits;
            int dunShotEffect = w.dunShotEffect;
            int n = frame + 0x40;
            int n2;
            if (w.dunTarget)
                n2 = 0x1dc4500;
            else
                n2 = frame + 0x50;
            if (CSHOT_EFFECT_Set(dunShotEffect, n, n2, 5, element, 0, 0, -1) != -1)
            {
                CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, w.nowWeaponHave + 28);
                CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->statusFlags));
                int weaponElementAttr = GetWeaponElementAttr(int8_t(Pointer<WeaponHave>(w.nowWeaponHave)->element));
                CSHOT_EFFECT_SetAttribute(w.dunShotEffect, weaponElementAttr);
                CSHOT_EFFECT_SetDmg(w.dunShotEffect, attack);
            }
            btActStatus().buttonReleased = 1;
            btActStatus().sinceAttack = 0;
            SwordDmgCheck1(2.0f, 0);
        }
        if (btActStatus().buttonReleased != 1)
            return;
        btActStatus().effectState = 0;
        btActStatus().motion = 0;
        btActStatus().attackRunning = 0;
        if (!w.dunTarget)
            return;
        btActStatus().motion = 18;
    }

    // void BattleActionPlay_Ozumond_F(int aimed): the flame. Its start (kind 0): every 8 frames SwordDmgCheck1(1.5,
    // 0), the action on (kind 1), the flame lit at the muzzle (0x1AEB20 on 0x1EFB2F0; speed 1 when aimed); the
    // button let go ends it. Running (kind 1): the sound 0x194, the hit counter down by 0.5 (at 0 the action over and
    // pending), the flame moved to the muzzle (0x1AED40, the record's element and damage, doubled under status
    // error 8), SwordDmgCheck1 every 30 frames; the button let go ends it and puts the flame out (0x1AEF60). Its
    // frame counter and a static it sets (10 at the end, 0 at first: read nowhere), with its started byte, left
    // guest RAM for the native world (world.h: ozumondF...).
    DC_OVERLAY_FUNCTION(dun, 0x1dbe3a0, "BattleActionPlay_Ozumond_F__Fi", void, BattleActionPlay_Ozumond_F, (int aimed))
    {
        Frame<0x70> frame;
        World &w = world();
        if (!w.ozumondFStarted)
        {
            w.ozumondFStatic = 0;
            w.ozumondFStarted = 1;
        }
        GetWeaponElementAttr(int8_t(Pointer<WeaponHave>(w.nowWeaponHave)->element));
        int attack = int16_t(Pointer<WeaponHave>(w.nowWeaponHave)->attack);
        if (StatusErrCheck(8))
            attack = attack << 1;
        if (!btActStatus().attackKind)
        {
            btActStatus().motion = 11;
            w.ozumondFTimer++;
            if (w.ozumondFTimer >= 8)
            {
                w.ozumondFTimer = 0;
                SwordDmgCheck1(1.5f, 0);
                btActStatus().attackKind = 1;
                btActStatus().sinceAttack = 0;
                if (aimed)
                {
                    setShotVector(frame + 0x40, 1.0f, asFloat(w.dunEyeYaw), asFloat(w.dunEyePitch));
                    sceVu0CopyVector(frame + 0x30, 0x1ea1d30);
                    *Pointer<uint32_t>(frame + 0x34) = (asFloat(*Pointer<uint32_t>(frame + 0x34)) + 10.0f).bits;
                }
                else
                {
                    getFramePos(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x1dc2f98, frame + 0x30);
                    getCharacterVector(frame + 0x40, 0.0f);
                }
                CSHOT_FIREBAR_Init(kFlame, frame + 0x30, frame + 0x40, 0, 0);
            }
            if (!CGamePad_On(kPad, w.dunActionButton))
            {
                btActStatus().effectState = 0;
                btActStatus().motion = 0;
                btActStatus().attackRunning = 0;
                if (w.dunTarget)
                    btActStatus().motion = 18;
                w.ozumondFStatic = 10;
            }
        }
        if (btActStatus().attackKind != 1)
            return;
        btActStatus().motion = 11;
        SndSeSeqPlayStop(404, 5, 0);
        Float f = asFloat(btActStatus().gauge) - 0.5f;
        btActStatus().gauge = f.bits;
        if (f <= 0.0f)
        {
            btActStatus().effectState = 0;
            btActStatus().motion = 0;
            btActStatus().attackRunning = 0;
            btActStatus().ozumondPending = 1;
            if (w.dunTarget)
                btActStatus().motion = 18;
        }
        if (aimed)
        {
            setShotVector(frame + 0x60, 3.5f, asFloat(w.dunEyeYaw), asFloat(w.dunEyePitch));
            sceVu0CopyVector(frame + 0x50, 0x1ea1d30);
            *Pointer<uint32_t>(frame + 0x54) = (asFloat(*Pointer<uint32_t>(frame + 0x54)) + 10.0f).bits;
        }
        else
        {
            getFramePos(Pointer<CCharacter>(w.dunPlayerChara)->rootFrame, 0x1dc2f98, frame + 0x50);
            getCharacterVector(frame + 0x60, 0.0f);
        }
        CSHOT_FIREBAR_Set(kFlame, frame + 0x50, frame + 0x60, attack, int8_t(Pointer<WeaponHave>(w.nowWeaponHave)->element));
        w.ozumondFTimer++;
        if (w.ozumondFTimer >= 30)
        {
            w.ozumondFTimer = 0;
            SwordDmgCheck1(asFloat(*Pointer<uint32_t>(0x2a1acc)), 0);
            btActStatus().sinceAttack = 0;
        }
        if (CGamePad_On(kPad, w.dunActionButton))
            return;
        btActStatus().effectState = 0;
        btActStatus().motion = 0;
        btActStatus().attackRunning = 0;
        if (w.dunTarget)
            btActStatus().motion = 18;
        CSHOT_FIREBAR_Rset(kFlame);
        w.ozumondFStatic = 10;
        w.ozumondFTimer = 0;
    }
}
