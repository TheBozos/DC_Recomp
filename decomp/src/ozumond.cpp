// The dungeon overlay's Ozumond actions (the boss's attacks start): BattleActionOn_Ozumond (its normal attack),
// _H (when its hit counter (0x1DC44C8, a float) reaches 100) and _F: unless an action runs (0x1DC4490) or (for the
// first and last) another is pending (0x1DC4524), the action's state set (0x1DC4490.. : kind 11 or 0, running,
// its frame 0, scale 1 or 30), the battle told (dunBattleTold), sound 0x1A4, and a 30-frame wait. That wait left
// guest RAM for the native world (world.h: ozumondWait); nothing else reads it. BattleActionPlay_Ozumond runs the
// normal attack's frames, BattleActionPlay_Ozumond_H the machine gun's and _F the flame's (their frame counters,
// function statics, native too: world.h: ozumondHTimer, ozumondF...; BattleActionOn_Ozumond_F clears the flame's).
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
        btActStatus().attackScale = 1.0f;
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
        if (fptosi(btActStatus().gauge) != 100)
            return;
        btActStatus().attackKind = 11;
        btActStatus().attackRunning = 1;
        btActStatus().buttonReleased = 0;
        btActStatus().effectStarted = 0;
        btActStatus().gauge = 0.0f;
        btActStatus().attackScale = 30.0f;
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
        Pointer<WeaponHave> nowWeaponHave = w.nowWeaponHave;
        int n = (nowWeaponHave->attack >> 1) + (nowWeaponHave->magic >> 1);
        if (StatusErrCheck(8))
            n = n << 1;
        Float f2 = 1.5f - 0.01f * Float(w.nowWeaponHave->speed);
        if (btActStatus().attackKind != 11)
            return;
        if (!CGamePad_On(GamePad, w.dunActionButton))
            btActStatus().buttonReleased = 1;
        SndSeSeqPlayStop(400, 5, 0);
        Float f3 = btActStatus().gauge - f2;
        btActStatus().gauge = f3;
        if (f3 <= 0.0f)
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
            setShotVector(frame + 0x50, 3.5f, w.dunEyeYaw, w.dunEyePitch);
            sceVu0CopyVector(frame + 0x40, 0x1ea1d30);
            *Pointer<uint32_t>(frame + 0x44) = (asFloat(*Pointer<uint32_t>(frame + 0x44)) + 10.0f).bits;
        }
        else
        {
            getFramePos(w.dunPlayerChara->rootFrame, 0x1dc2f98 /* "dcol0" */, frame + 0x40);
            getCharacterVector(frame + 0x50, 0.0f);
        }
        sceVu0CopyVector(frame + 0x60, frame + 0x50);
        Float f4 = asFloat(*Pointer<uint32_t>(frame + 0x40));
        *Pointer<uint32_t>(frame + 0x50) = (asFloat(*Pointer<uint32_t>(frame + 0x50)) + f4).bits;
        Float f5 = asFloat(*Pointer<uint32_t>(frame + 0x44));
        *Pointer<uint32_t>(frame + 0x54) = (asFloat(*Pointer<uint32_t>(frame + 0x54)) + f5).bits;
        Float f6 = asFloat(*Pointer<uint32_t>(frame + 0x48));
        *Pointer<uint32_t>(frame + 0x58) = (asFloat(*Pointer<uint32_t>(frame + 0x58)) + f6).bits;
        if (w.dunTarget)
        {
            *Pointer<uint32_t>(frame + 0x60) = (btActStatus().tipX - f4).bits;
            *Pointer<uint32_t>(frame + 0x64) = (btActStatus().tipY - f5).bits;
            *Pointer<uint32_t>(frame + 0x68) = (btActStatus().tipZ - f6).bits;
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
                int frame2 = CFrame_SearchFrame(w.dunPlayerChara->rootFrame, 0x1dc2f98 /* "dcol0" */);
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
            sceVu0Normalize(frame + 0x60, frame + 0x60);
            sceVu0ScaleVectorXYZ(frame + 0x60, frame + 0x60, 10.0f);
            CSHOT_MACHINGUN_Set(OzumondShot, frame + 0x40, frame + 0x60, n, 0);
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
        Pointer<WeaponHave> nowWeaponHave = w.nowWeaponHave;
        int element = nowWeaponHave->element;
        int attack = nowWeaponHave->attack;
        if (StatusErrCheck(8))
            attack = attack << 1;
        if (btActStatus().attackKind != 11)
            return;
        if (!CGamePad_On(GamePad, w.dunActionButton))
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
                setShotVector(frame + 0x50, 3.5f, w.dunEyeYaw, w.dunEyePitch);
                sceVu0CopyVector(frame + 0x40, 0x1ea1d30);
                *Pointer<uint32_t>(frame + 0x44) = (asFloat(*Pointer<uint32_t>(frame + 0x44)) + 10.0f).bits;
            }
            else
            {
                getFramePos(w.dunPlayerChara->rootFrame, 0x1dc2f98 /* "dcol0" */, frame + 0x40);
                getCharacterVector(frame + 0x50, 0.0f);
            }
            sceVu0CopyVector(frame + 0x60, frame + 0x50);
            *Pointer<uint32_t>(frame + 0x50) = (asFloat(*Pointer<uint32_t>(frame + 0x50)) + asFloat(*Pointer<uint32_t>(frame + 0x40))).bits;
            *Pointer<uint32_t>(frame + 0x54) = (asFloat(*Pointer<uint32_t>(frame + 0x54)) + asFloat(*Pointer<uint32_t>(frame + 0x44))).bits;
            *Pointer<uint32_t>(frame + 0x58) = (asFloat(*Pointer<uint32_t>(frame + 0x58)) + asFloat(*Pointer<uint32_t>(frame + 0x48))).bits;
            int dunShotEffect = w.dunShotEffect;
            int n;
            if (w.dunTarget)
                n = 0x1dc4500;
            else
                n = frame + 0x50;
            if (CSHOT_EFFECT_Set(dunShotEffect, frame + 0x40, n, 5, element, 0, 0, -1) != -1)
            {
                CSHOT_EFFECT_SetVsMonster(w.dunShotEffect, AddressOf(w.nowWeaponHave, vsValues[0]));
                CSHOT_EFFECT_SetWepStatus(w.dunShotEffect, w.nowWeaponHave->statusFlags);
                int weaponElementAttr = GetWeaponElementAttr(w.nowWeaponHave->element);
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
        GetWeaponElementAttr(w.nowWeaponHave->element);
        int attack = w.nowWeaponHave->attack;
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
                    setShotVector(frame + 0x40, 1.0f, w.dunEyeYaw, w.dunEyePitch);
                    sceVu0CopyVector(frame + 0x30, 0x1ea1d30);
                    *Pointer<uint32_t>(frame + 0x34) = (asFloat(*Pointer<uint32_t>(frame + 0x34)) + 10.0f).bits;
                }
                else
                {
                    getFramePos(w.dunPlayerChara->rootFrame, 0x1dc2f98 /* "dcol0" */, frame + 0x30);
                    getCharacterVector(frame + 0x40, 0.0f);
                }
                CSHOT_FIREBAR_Init(g_OzumondFire, frame + 0x30, frame + 0x40, 0, 0);
            }
            if (!CGamePad_On(GamePad, w.dunActionButton))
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
        Float f2 = btActStatus().gauge - 0.5f;
        btActStatus().gauge = f2;
        if (f2 <= 0.0f)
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
            setShotVector(frame + 0x60, 3.5f, w.dunEyeYaw, w.dunEyePitch);
            sceVu0CopyVector(frame + 0x50, 0x1ea1d30);
            *Pointer<uint32_t>(frame + 0x54) = (asFloat(*Pointer<uint32_t>(frame + 0x54)) + 10.0f).bits;
        }
        else
        {
            getFramePos(w.dunPlayerChara->rootFrame, 0x1dc2f98 /* "dcol0" */, frame + 0x50);
            getCharacterVector(frame + 0x60, 0.0f);
        }
        CSHOT_FIREBAR_Set(g_OzumondFire, frame + 0x50, frame + 0x60, attack, w.nowWeaponHave->element);
        w.ozumondFTimer++;
        if (w.ozumondFTimer >= 30)
        {
            w.ozumondFTimer = 0;
            SwordDmgCheck1(2.2f, 0);
            btActStatus().sinceAttack = 0;
        }
        if (CGamePad_On(GamePad, w.dunActionButton))
            return;
        btActStatus().effectState = 0;
        btActStatus().motion = 0;
        btActStatus().attackRunning = 0;
        if (w.dunTarget)
            btActStatus().motion = 18;
        CSHOT_FIREBAR_Rset(g_OzumondFire);
        w.ozumondFStatic = 10;
        w.ozumondFTimer = 0;
    }
}
