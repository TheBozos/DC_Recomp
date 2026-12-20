// The dungeon overlay's Ozumond actions (the boss's attacks start): BattleActionOn_Ozumond (its normal attack),
// _H (when its hit counter (0x1DC44C8, a float) reaches 100) and _F: unless an action runs (0x1DC4490) or (for the
// first and last) another is pending (0x1DC4524), the action's state set (0x1DC4490.. : kind 11 or 0, running,
// its frame 0, scale 1 or 30), the battle told (dunBattleTold), sound 0x1A4, and a 30-frame wait. That wait left
// guest RAM for the native world (world.h: ozumondWait); nothing else reads it. BattleActionPlay_Ozumond runs the
// normal attack's frames, BattleActionPlay_Ozumond_H the machine gun's and _F the flame's (their frame counters,
// function statics, native too: world.h: ozumondHTimer, ozumondF...; BattleActionOn_Ozumond_F clears the flame's).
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
    DC_OVERLAY_ROUTINE(dun, 0x1dbdb40, "BattleActionOn_Ozumond__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x1dbdbb4)
            goto sounded;
        call.open(0x10, saves);
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
        if (r[3].ud[0] != 0)
            goto out;
        r[3].ud[0] = sx(btActStatus(call.ram).ozumondPending);
        if (r[3].ud[0] != 0)
            goto out;
        r[2].ud[0] = 0xb;
        btActStatus(call.ram).attackKind = 0xb;
        r[3].ud[0] = 1;
        btActStatus(call.ram).attackRunning = 1;
        btActStatus(call.ram).buttonReleased = 0;
        btActStatus(call.ram).effectStarted = 0;
        r[2].ud[0] = 0x3f800000;
        btActStatus(call.ram).attackScale = 0x3f800000;
        world().dunBattleTold = 1;
        if (sound(call, 0x1dbdbb4))
            return;
    sounded:
        waited(call);
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbdb40, 0x1dbdbb4);

    // void BattleActionOn_Ozumond_H(): when (int)hits is 100: kind 11, the hits 0, scale 30.
    DC_OVERLAY_ROUTINE(dun, 0x1dbdbd0, "BattleActionOn_Ozumond_H__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1dbdbf8: goto counted;
        case 0x1dbdc58: goto sounded;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
        if (r[3].ud[0] != 0)
            goto out;
        f[12] = btActStatus(call.ram).gauge;
        if (call.callGuest(8, 0x1110b0, 0x1dbdbf8)) // fptosi
            return;
    counted:
        r[3].ud[0] = 0x64;
        if (r[2].ud[0] != 0x64)
            goto out;
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).attackKind = 0xb;
        r[3].ud[0] = 1;
        btActStatus(call.ram).attackRunning = 1;
        btActStatus(call.ram).buttonReleased = 0;
        btActStatus(call.ram).effectStarted = 0;
        btActStatus(call.ram).gauge = 0;
        r[2].ud[0] = 0x41f00000;
        btActStatus(call.ram).attackScale = 0x41f00000; // 30.0f
        world().dunBattleTold = 1;
        if (sound(call, 0x1dbdc58))
            return;
    sounded:
        waited(call);
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbdbd0, 0x1dbdbf8, 0x1dbdc58);

    // void BattleActionOn_Ozumond_F(): kind 0; gp - 0x6150 0.
    DC_OVERLAY_ROUTINE(dun, 0x1dbdc70, "BattleActionOn_Ozumond_F__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x1dbdcd8)
            goto sounded;
        call.open(0x10, saves);
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = sx(btActStatus(call.ram).attackRunning);
        if (r[3].ud[0] != 0)
            goto out;
        r[3].ud[0] = sx(btActStatus(call.ram).ozumondPending);
        if (r[3].ud[0] != 0)
            goto out;
        btActStatus(call.ram).attackKind = 0;
        r[2].ud[0] = 1;
        btActStatus(call.ram).attackRunning = 1;
        btActStatus(call.ram).buttonReleased = 0;
        btActStatus(call.ram).effectStarted = 0;
        world().dunBattleTold = 1;
        world().ozumondFTimer = 0; // the flame's frame counter (BattleActionPlay_Ozumond_F)
        if (sound(call, 0x1dbdcd8))
            return;
    sounded:
        waited(call);
    out:
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbdc70, 0x1dbdcd8);

    // void BattleActionPlay_Ozumond(int still): its normal attack's frames, while the kind is 11: the shot's aim
    // (its damage, (w + h) / 2 of the status record at nowWeaponHave, doubled when StatusErrCheck(8)), the hits counter
    // less 1.5 - its speed x the factor at gp - 0x7BEC (the action ends at 0: the record's flags cleared, pending,
    // kind 18 or 11), the muzzle (the frame "0x1DC2F98"'s position, or the shot vector out of the character with the
    // 0x1EA1D30 offset, 10 higher), every 10 frames the effect at the muzzle and the machine gun's shot (a 10-long
    // vector toward the target), SwordDmgCheck1(0.5, 0); the end of the action (frame 1) clears it and the effect.
    // Its two 10-frame counters (function statics, each with its started byte) left guest RAM for the native world
    // (world.h: ozumondEffectTimer, ozumondShotTimer).
    DC_OVERLAY_ROUTINE(dun, 0x1dbdcf0, "BattleActionPlay_Ozumond__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        switch (call.from)
        {
        case 0x1dbdd2c: goto damaged;
        case 0x1dbdd8c: goto pressed;
        case 0x1dbddb4: goto stopped;
        case 0x1dbde4c: goto framePos;
        case 0x1dbde5c: goto muzzle;
        case 0x1dbde80: goto shotVector;
        case 0x1dbde94: goto offset;
        case 0x1dbdebc: goto copied;
        case 0x1dbdf80: goto searched;
        case 0x1dbdfa8: goto effect;
        case 0x1dbdff0: goto normalized;
        case 0x1dbe008: goto scaled;
        case 0x1dbe028: goto shot;
        case 0x1dbe044: goto checked;
        case 0x1dbe098: goto out;
        default: break;
        }
        call.open(0x70, saves);
        local(0) = f[20];
        r[17] = r[4];
        r[4].ud[0] = sx(world().nowWeaponHave);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[4].uw[0] + 4)));
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, half0A, call.ram, r[4].uw[0])));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
        r[16].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = 8;
        if (call.callGuest(8, 0x1b1930, 0x1dbdd2c)) // StatusErrCheck
            return;
    damaged:
        if (r[2].ud[0] != 0)
            r[16].ud[0] = sx(r[16].uw[0] << 1);
        r[3].ud[0] = sx(world().nowWeaponHave);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 8)));
        f[0] = r[3].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7bec);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[3].ud[0] = 0x3fc00000;
        f[0] = 0x3fc00000; // 1.5f
        f[20] = bozo::fsub(call.ctx, f[0], f[1]);
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xb;
        if (r[4].ud[0] != 0xb)
            goto out;
        r[4].ud[0] = sx(0x1cbc540);
        r[5].ud[0] = sx(world().dunActionButton);
        if (call.callGuest(8, 0x12b810, 0x1dbdd8c)) // CGamePad::On
            return;
    pressed:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).buttonReleased = 1;
        }
        r[4].ud[0] = 0x190;
        r[5].ud[0] = 5;
        r[6] = {};
        if (call.callGuest(8, 0x15af20, 0x1dbddb4)) // SndSeSeqPlayStop
            return;
    stopped:
    {
        r[1].ud[0] = 0x1dc0000;
        f[0] = btActStatus(call.ram).gauge;
        f[1] = bozo::fsub(call.ctx, f[0], f[20]);
        btActStatus(call.ram).gauge = f[1];
        f[0] = 0;
        const bool le = bozo::ps2f::le(f[1], f[0]);
        call.leaveCondition(le);
        if (le)
        {
            btActStatus(call.ram).effectState = 0;
            btActStatus(call.ram).motion = 0;
            btActStatus(call.ram).attackRunning = 0;
            r[2].ud[0] = 1;
            btActStatus(call.ram).ozumondPending = 1;
            r[2].ud[0] = sx(world().dunTarget);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x12;
                btActStatus(call.ram).motion = 0x12;
            }
        }
    }
        r[2].ud[0] = 0xb;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).motion = 0xb;
        if (r[17].ud[0] != 0)
            goto aimed;
        r[2].ud[0] = sx(world().dunPlayerChara);
        r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = sx(0x1dc2f98);
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1b6f30, 0x1dbde4c)) // getFramePos
            return;
    framePos:
        f[12] = 0;
        r[4].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1d41a0, 0x1dbde5c)) // getCharacterVector
            return;
    muzzle:
        goto summed;
    aimed:
        r[2].ud[0] = 0x40600000;
        f[12] = 0x40600000; // 3.5f
        r[4].ud[0] = sx(call.sp() + 0x50);
        f[13] = world().dunEyeYaw;
        f[14] = world().dunEyePitch;
        if (call.callGuest(8, 0x1d4100, 0x1dbde80)) // setShotVector
            return;
    shotVector:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = sx(0x1ea1d30);
        if (call.callGuest(8, 0x121830, 0x1dbde94)) // sceVu0CopyVector
            return;
    offset:
        f[1] = local(0x44);
        r[2].ud[0] = 0x41200000;
        f[0] = 0x41200000; // 10.0f
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        local(0x44) = f[0];
    summed:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x121830, 0x1dbdebc))
            return;
    copied:
        f[0] = local(0x50);
        f[1] = local(0x40);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        local(0x50) = f[0];
        f[0] = local(0x54);
        f[2] = local(0x44);
        f[0] = bozo::fadd(call.ctx, f[0], f[2]);
        local(0x54) = f[0];
        f[0] = local(0x58);
        f[3] = local(0x48);
        f[0] = bozo::fadd(call.ctx, f[0], f[3]);
        local(0x58) = f[0];
        r[3].ud[0] = sx(world().dunTarget);
        if (r[3].ud[0] != 0)
        {
            r[1].ud[0] = 0x1dc0000;
            f[0] = bozo::fsub(call.ctx, btActStatus(call.ram).tipX, f[1]);
            local(0x60) = f[0];
            f[0] = bozo::fsub(call.ctx, btActStatus(call.ram).tipY, f[2]);
            local(0x64) = f[0];
            f[0] = bozo::fsub(call.ctx, btActStatus(call.ram).tipZ, f[3]);
            local(0x68) = f[0];
        }
        r[3].ud[0] = sx(w.ozumondEffectStarted);
        if (r[3].ud[0] == 0)
        {
            w.ozumondEffectTimer = 0;
            r[3].ud[0] = 1;
            w.ozumondEffectStarted = 1;
        }
        w.ozumondEffectTimer += 1;
        r[3].ud[0] = sx(static_cast<uint32_t>(w.ozumondEffectTimer));
        r[3].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            w.ozumondEffectTimer = 0;
            if (r[17].ud[0] == 0)
            {
                r[2].ud[0] = sx(world().dunPlayerChara);
                r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
                r[2].ud[0] = 0x1dc0000;
                r[5].ud[0] = sx(0x1dc2f98);
                if (call.callGuest(8, 0x128700, 0x1dbdf80)) // CFrame::SearchFrame
                    return;
            searched:
                r[4].ud[0] = sx(world().dunShotEffect);
                r[5].ud[0] = sx(call.sp() + 0x40);
                r[6].ud[0] = sx(call.sp() + 0x50);
                r[7].ud[0] = sx(0xffffffffu);
                r[8] = r[7];
                r[9] = {};
                r[10] = r[2];
                r[11] = r[7];
                if (call.callGuest(8, 0x1add60, 0x1dbdfa8)) // CSHOT_EFFECT::Set
                    return;
            }
        }
    effect:
        r[3].ud[0] = sx(w.ozumondShotStarted);
        if (r[3].ud[0] == 0)
        {
            w.ozumondShotTimer = 0;
            r[3].ud[0] = 1;
            w.ozumondShotStarted = 1;
        }
        w.ozumondShotTimer += 1;
        r[3].ud[0] = sx(static_cast<uint32_t>(w.ozumondShotTimer));
        r[3].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto checked;
        w.ozumondShotTimer = 0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dbdff0)) // sceVu0Normalize
            return;
    normalized:
        r[2].ud[0] = 0x41200000;
        f[12] = 0x41200000; // 10.0f
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x122118, 0x1dbe008)) // sceVu0ScaleVectorXYZ
            return;
    scaled:
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = sx(0x1efb030);
        r[5].ud[0] = sx(call.sp() + 0x40);
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7] = r[16];
        r[8] = {};
        if (call.callGuest(8, 0x1ae660, 0x1dbe028)) // CSHOT_MACHINGUN::Set
            return;
    shot:
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).sinceAttack = 0;
        r[2].ud[0] = 0x3f000000;
        f[12] = 0x3f000000; // 0.5f
        r[4] = {};
        if (call.callGuest(8, 0x1db9b30, 0x1dbe044)) // SwordDmgCheck1
            return;
    checked:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).buttonReleased);
        r[3].ud[0] = 1;
        if (r[4].ud[0] != 1)
            goto out;
        btActStatus(call.ram).effectState = 0;
        btActStatus(call.ram).motion = 0;
        btActStatus(call.ram).attackRunning = 0;
        r[2].ud[0] = sx(world().dunTarget);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x12;
            btActStatus(call.ram).motion = 0x12;
        }
        r[4].ud[0] = sx(world().dunShotEffect);
        r[5].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, 0x1acc10, 0x1dbe098)) // CSHOT_EFFECT::OffEffect
            return;
    out:
        f[20] = local(0);
        call.close(0x70, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbdcf0, 0x1dbdd2c, 0x1dbdd8c, 0x1dbddb4, 0x1dbde4c, 0x1dbde5c, 0x1dbde80, 0x1dbde94,
                       0x1dbdebc, 0x1dbdf80, 0x1dbdfa8, 0x1dbdff0, 0x1dbe008, 0x1dbe028, 0x1dbe044, 0x1dbe098);

    // The machine gun's and flame's shared pieces.
    namespace
    {
        constexpr uint32_t kPad = 0x1cbc540,
                           kCopyVector = 0x121830, kDmgCheck = 0x1db9b30, kFlame = 0x1efb2f0;

        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint64_t sbyte(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, a}));
        }
        uint64_t shalf(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(half(call, a))));
        }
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
    DC_OVERLAY_ROUTINE(dun, 0x1dbe0c0, "BattleActionPlay_Ozumond_H__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        auto shot = [&](bool atTarget, uint32_t ret) {
            r[4].ud[0] = sx(world().dunShotEffect);
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (atTarget)
            {
                r[2].ud[0] = 0x1dc0000;
                r[6].ud[0] = sx(0x1dc4500);
            }
            else
                r[6].ud[0] = sx(call.sp() + 0x50);
            r[7].ud[0] = 5;
            r[8] = r[16];
            r[9] = {};
            r[10] = {};
            r[11].ud[0] = sx(0xffffffff);
            return call.callGuest(8, 0x1add60, ret); // CSHOT_EFFECT::Set
        };
        switch (call.from)
        {
        case 0x1dbe0f0: goto status;
        case 0x1dbe124: goto pressed;
        case 0x1dbe180: goto sounded;
        case 0x1dbe1a4: goto framePos;
        case 0x1dbe1b4: goto muzzle;
        case 0x1dbe1d8: goto shotVector;
        case 0x1dbe1ec: goto offset;
        case 0x1dbe214: goto copied;
        case 0x1dbe27c: goto set;
        case 0x1dbe2ac: goto set;
        case 0x1dbe2cc: goto vs;
        case 0x1dbe2e0: goto status2;
        case 0x1dbe2f0: goto element;
        case 0x1dbe300: goto attribute;
        case 0x1dbe310: goto shotDone;
        case 0x1dbe338: goto checked;
        default: break;
        }
        call.open(0x70, saves);
        r[18] = r[4];
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0]))));
        r[17].ud[0] = shalf(call, r[2].uw[0] + 4);
        r[4].ud[0] = 8;
        if (call.callGuest(8, 0x1b1930, 0x1dbe0f0)) // StatusErrCheck
            return;
    status:
        if (r[2].ud[0] != 0)
            r[17].ud[0] = sx(r[17].uw[0] << 1);
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 0xb;
        if (r[4].ud[0] != r[3].ud[0])
            goto out;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = kPad;
        r[5].ud[0] = sx(world().dunActionButton);
        if (call.callGuest(8, 0x12b810, 0x1dbe124)) // CGamePad::On
            return;
    pressed:
        if (r[2].ud[0] == 0)
        {
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).buttonReleased = 1;
            r[3].ud[0] = 0xa;
            w.ozumondHTimer = 0xa;
        }
        r[3].ud[0] = 0xb;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).motion = 0xb;
        r[3].ud[0] = sx(static_cast<uint32_t>(w.ozumondHTimer) + 1);
        w.ozumondHTimer = static_cast<int32_t>(r[3].uw[0]);
        r[3].ud[0] = sd(sx(static_cast<uint32_t>(w.ozumondHTimer))) < 10 ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto checked;
        w.ozumondHTimer = 0;
        r[4].ud[0] = 0x199;
        r[5].ud[0] = 5;
        r[6] = {};
        if (call.callGuest(8, 0x15af20, 0x1dbe180)) // SndSeSeqPlayStop
            return;
    sounded:
        if (r[18].ud[0] != 0)
            goto aimed;
        r[2].ud[0] = sx(world().dunPlayerChara);
        r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
        r[2].ud[0] = 0x1dc0000;
        r[5].ud[0] = sx(0x1dc2f98);
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1b6f30, 0x1dbe1a4)) // getFramePos
            return;
    framePos:
        f[12] = 0;
        r[4].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1d41a0, 0x1dbe1b4)) // getCharacterVector
            return;
        goto muzzle;
    aimed:
        r[2].ud[0] = 0x40600000;
        f[12] = 0x40600000; // 3.5f
        r[4].ud[0] = sx(call.sp() + 0x50);
        f[13] = world().dunEyeYaw;
        f[14] = world().dunEyePitch;
        if (call.callGuest(8, 0x1d4100, 0x1dbe1d8)) // setShotVector
            return;
    shotVector:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = sx(0x1ea1d30);
        if (call.callGuest(8, kCopyVector, 0x1dbe1ec))
            return;
    offset:
        f[1] = local(0x44);
        r[2].ud[0] = 0x41200000;
        f[0] = 0x41200000; // 10.0f
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        local(0x44) = f[0];
    muzzle:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, kCopyVector, 0x1dbe214))
            return;
    copied:
        for (const uint32_t k : {0u, 4u, 8u})
        {
            f[1] = local(0x50 + k);
            f[0] = local(0x40 + k);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            local(0x50 + k) = f[0];
        }
        r[2].ud[0] = sx(world().dunTarget);
        if (shot(r[2].ud[0] != 0, r[2].ud[0] != 0 ? 0x1dbe27c : 0x1dbe2ac))
            return;
    set:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[2].ud[0] = sx(world().nowWeaponHave);
            r[4].ud[0] = sx(world().dunShotEffect);
            r[5].ud[0] = sx(r[2].uw[0] + 0x1c);
            if (call.callGuest(8, 0x1ae3c0, 0x1dbe2cc)) // CSHOT_EFFECT::SetVsMonster
                return;
        vs:
            r[2].ud[0] = sx(world().nowWeaponHave);
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, statusFlags, call.ram, r[2].uw[0]))));
            r[4].ud[0] = sx(world().dunShotEffect);
            if (call.callGuest(8, 0x1ae380, 0x1dbe2e0)) // CSHOT_EFFECT::SetWepStatus
                return;
        status2:
            r[2].ud[0] = sx(world().nowWeaponHave);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0]))));
            if (call.callGuest(8, 0x1b69f0, 0x1dbe2f0)) // GetWeaponElementAttr
                return;
        element:
            r[4].ud[0] = sx(world().dunShotEffect);
            r[5] = r[2];
            if (call.callGuest(8, 0x1ae350, 0x1dbe300)) // CSHOT_EFFECT::SetAttribute
                return;
        attribute:
            r[4].ud[0] = sx(world().dunShotEffect);
            r[5] = r[17];
            if (call.callGuest(8, 0x1ae310, 0x1dbe310)) // CSHOT_EFFECT::SetDmg
                return;
        }
    shotDone:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).buttonReleased = 1;
        btActStatus(call.ram).sinceAttack = 0;
        r[2].ud[0] = 0x40000000;
        f[12] = 0x40000000; // 2.0f
        r[4] = {};
        if (call.callGuest(8, kDmgCheck, 0x1dbe338))
            return;
    checked:
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).buttonReleased);
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
            goto out;
        over(call, 3);
    out:
        call.close(0x70, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbe0c0, 0x1dbe0f0, 0x1dbe124, 0x1dbe180, 0x1dbe1a4, 0x1dbe1b4, 0x1dbe1d8, 0x1dbe1ec,
                       0x1dbe214, 0x1dbe27c, 0x1dbe2ac, 0x1dbe2cc, 0x1dbe2e0, 0x1dbe2f0, 0x1dbe300, 0x1dbe310,
                       0x1dbe338);

    // void BattleActionPlay_Ozumond_F(int aimed): the flame. Its start (kind 0): every 8 frames SwordDmgCheck1(1.5,
    // 0), the action on (kind 1), the flame lit at the muzzle (0x1AEB20 on 0x1EFB2F0; speed 1 when aimed); the
    // button let go ends it. Running (kind 1): the sound 0x194, the hit counter down by 0.5 (at 0 the action over and
    // pending), the flame moved to the muzzle (0x1AED40, the record's element and damage, doubled under status
    // error 8), SwordDmgCheck1 every 30 frames; the button let go ends it and puts the flame out (0x1AEF60). Its
    // frame counter and a static it sets (10 at the end, 0 at first: read nowhere), with its started byte, left
    // guest RAM for the native world (world.h: ozumondF...).
    DC_OVERLAY_ROUTINE(dun, 0x1dbe3a0, "BattleActionPlay_Ozumond_F__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        auto framePos = [&](uint32_t at, uint32_t ret) {
            r[2].ud[0] = sx(world().dunPlayerChara);
            r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[2].uw[0]));
            r[2].ud[0] = 0x1dc0000;
            r[5].ud[0] = sx(0x1dc2f98);
            r[6].ud[0] = sx(call.sp() + at);
            return call.callGuest(8, 0x1b6f30, ret); // getFramePos
        };
        auto vector = [&](uint32_t at, uint32_t ret) {
            f[12] = 0;
            r[4].ud[0] = sx(call.sp() + at);
            return call.callGuest(8, 0x1d41a0, ret); // getCharacterVector
        };
        auto shotVector = [&](uint32_t speed, uint32_t at, uint32_t ret) {
            r[2].ud[0] = speed;
            f[12] = speed;
            r[4].ud[0] = sx(call.sp() + at);
            f[13] = world().dunEyeYaw;
            f[14] = world().dunEyePitch;
            return call.callGuest(8, 0x1d4100, ret); // setShotVector
        };
        auto offset = [&](uint32_t at, uint32_t ret) {
            r[4].ud[0] = sx(call.sp() + at);
            r[2].ud[0] = 0x1ea0000;
            r[5].ud[0] = sx(0x1ea1d30);
            return call.callGuest(8, kCopyVector, ret);
        };
        auto raise = [&](uint32_t at) {
            f[1] = local(at);
            r[2].ud[0] = 0x41200000;
            f[0] = 0x41200000; // 10.0f
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            local(at) = f[0];
        };
        switch (call.from)
        {
        case 0x1dbe3dc: goto element;
        case 0x1dbe3f0: goto status;
        case 0x1dbe44c: goto lit;
        case 0x1dbe484: goto startPos;
        case 0x1dbe494: goto startMuzzle;
        case 0x1dbe4b8: goto startShot;
        case 0x1dbe4cc: goto startOffset;
        case 0x1dbe504: goto startLit;
        case 0x1dbe518: goto startButton;
        case 0x1dbe58c: goto sounded;
        case 0x1dbe624: goto runPos;
        case 0x1dbe634: goto runMuzzle;
        case 0x1dbe658: goto runShot;
        case 0x1dbe66c: goto runOffset;
        case 0x1dbe6a8: goto moved;
        case 0x1dbe6d8: goto damaged;
        case 0x1dbe6f4: goto runButton;
        case 0x1dbe73c: goto putOut;
        default: break;
        }
        call.open(0x70, saves);
        r[17] = r[4];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.ozumondFStarted)));
        if (r[2].ud[0] == 0)
        {
            w.ozumondFStatic = 0;
            r[2].ud[0] = 1;
            w.ozumondFStarted = 1;
        }
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0]))));
        if (call.callGuest(8, 0x1b69f0, 0x1dbe3dc)) // GetWeaponElementAttr
            return;
    element:
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[16].ud[0] = shalf(call, r[2].uw[0] + 4);
        r[4].ud[0] = 8;
        if (call.callGuest(8, 0x1b1930, 0x1dbe3f0)) // StatusErrCheck
            return;
    status:
        if (r[2].ud[0] != 0)
            r[16].ud[0] = sx(r[16].uw[0] << 1);
        r[1].ud[0] = 0x1dc0000;
        r[3].ud[0] = sx(btActStatus(call.ram).attackKind);
        if (r[3].ud[0] == 0)
        {
            r[2].ud[0] = 0xb;
            btActStatus(call.ram).motion = 0xb;
            r[2].ud[0] = sx(static_cast<uint32_t>(w.ozumondFTimer) + 1);
            w.ozumondFTimer = static_cast<int32_t>(r[2].uw[0]);
            r[2].ud[0] = sd(sx(static_cast<uint32_t>(w.ozumondFTimer))) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                w.ozumondFTimer = 0;
                r[2].ud[0] = 0x3fc00000;
                f[12] = 0x3fc00000; // 1.5f
                r[4] = {};
                if (call.callGuest(8, kDmgCheck, 0x1dbe44c))
                    return;
            lit:
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1dc0000;
                btActStatus(call.ram).attackKind = 1;
                btActStatus(call.ram).sinceAttack = 0;
                if (r[17].ud[0] != 0)
                {
                    if (shotVector(0x3f800000, 0x40, 0x1dbe4b8))
                        return;
                }
                else
                {
                    if (framePos(0x30, 0x1dbe484))
                        return;
                startPos:
                    if (vector(0x40, 0x1dbe494))
                        return;
                    goto startMuzzle;
                }
            startShot:
                if (offset(0x30, 0x1dbe4cc))
                    return;
            startOffset:
                raise(0x34);
            startMuzzle:
                r[2].ud[0] = 0x1f00000;
                r[4].ud[0] = sx(kFlame);
                r[5].ud[0] = sx(call.sp() + 0x30);
                r[6].ud[0] = sx(call.sp() + 0x40);
                r[7] = {};
                r[8] = {};
                if (call.callGuest(8, 0x1aeb20, 0x1dbe504))
                    return;
            }
        startLit:
            if (buttonOn(call, 0x1dbe518))
                return;
        startButton:
            if (r[2].ud[0] == 0)
            {
                over(call, 3);
                r[3].ud[0] = 0xa;
                w.ozumondFStatic = 0xa;
            }
        }
        r[1].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(btActStatus(call.ram).attackKind);
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
            goto out;
        r[2].ud[0] = 0xb;
        btActStatus(call.ram).motion = 0xb;
        r[4].ud[0] = 0x194;
        r[5].ud[0] = 5;
        r[6] = {};
        if (call.callGuest(8, 0x15af20, 0x1dbe58c)) // SndSeSeqPlayStop
            return;
    sounded:
        {
            r[1].ud[0] = 0x1dc0000;
            f[1] = btActStatus(call.ram).gauge;
            r[2].ud[0] = 0x3f000000;
            f[0] = 0x3f000000; // 0.5f
            f[1] = bozo::fsub(call.ctx, f[1], f[0]);
            btActStatus(call.ram).gauge = f[1];
            f[0] = 0;
            const bool spent = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(spent);
            if (spent)
            {
                btActStatus(call.ram).effectState = 0;
                btActStatus(call.ram).motion = 0;
                btActStatus(call.ram).attackRunning = 0;
                r[2].ud[0] = 1;
                btActStatus(call.ram).ozumondPending = 1;
                r[2].ud[0] = sx(world().dunTarget);
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = 0x12;
                    btActStatus(call.ram).motion = 0x12;
                }
            }
        }
        if (r[17].ud[0] != 0)
        {
            if (shotVector(0x40600000, 0x60, 0x1dbe658))
                return;
        }
        else
        {
            if (framePos(0x50, 0x1dbe624))
                return;
        runPos:
            if (vector(0x60, 0x1dbe634))
                return;
            goto runMuzzle;
        }
    runShot:
        if (offset(0x50, 0x1dbe66c))
            return;
    runOffset:
        raise(0x54);
    runMuzzle:
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0]))));
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = sx(kFlame);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(call.sp() + 0x60);
        r[7] = r[16];
        if (call.callGuest(8, 0x1aed40, 0x1dbe6a8))
            return;
    moved:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.ozumondFTimer) + 1);
        w.ozumondFTimer = static_cast<int32_t>(r[2].uw[0]);
        r[2].ud[0] = sd(sx(static_cast<uint32_t>(w.ozumondFTimer))) < 30 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            w.ozumondFTimer = 0;
            f[12] = gpWord(call, -0x7d24);
            r[4] = {};
            if (call.callGuest(8, kDmgCheck, 0x1dbe6d8))
                return;
        damaged:
            r[1].ud[0] = 0x1dc0000;
            btActStatus(call.ram).sinceAttack = 0;
        }
        if (buttonOn(call, 0x1dbe6f4))
            return;
    runButton:
        if (r[2].ud[0] != 0)
            goto out;
        over(call, 2);
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = sx(kFlame);
        if (call.callGuest(8, 0x1aef60, 0x1dbe73c))
            return;
    putOut:
        r[3].ud[0] = 0xa;
        w.ozumondFStatic = 0xa;
        w.ozumondFTimer = 0;
    out:
        call.close(0x70, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbe3a0, 0x1dbe3dc, 0x1dbe3f0, 0x1dbe44c, 0x1dbe484, 0x1dbe494, 0x1dbe4b8, 0x1dbe4cc,
                       0x1dbe504, 0x1dbe518, 0x1dbe58c, 0x1dbe624, 0x1dbe634, 0x1dbe658, 0x1dbe66c, 0x1dbe6a8,
                       0x1dbe6d8, 0x1dbe6f4, 0x1dbe73c);
}
