// The dungeon overlay's (DUN.BIN, module "dun") unit effects: the target cursor drawn over the targeted monster
// (DrawtargetCursor), a unit's damage flash colour (setUnitDamageColor) and its ambient light's pulse
// (setUnitAmbientAnime, RsetUnitAmbientAnime, unitAmbientAnime). What they keep in globals (the cursor's size and its
// first-call byte, the flash's colour, phase and switch with their first-call bytes, the pulse's period, phase, count
// and switch) left guest RAM for the native world (world.h: targetCursor..., damage..., ambient...); these are its
// only readers and writers. Bound as overlay routines: while the title overlay is resident there, its own code runs.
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
        word(call, call.sp() + 8) = f[22];
        word(call, call.sp() + 4) = f[21];
        word(call, call.sp()) = f[20];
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
                r[2].ud[0] = sx(word(call, at));
                r[2].ud[0] = sx(r[2].uw[0] + offset);
                word(call, at) = r[2].uw[0];
            }
            for (const auto [at, shift] : {std::pair{call.sp() + 0x50, 4}, std::pair{r[17].uw[0], 3},
                                           std::pair{call.sp() + 0x60, 4}, std::pair{r[18].uw[0], 3}})
            {
                r[2].ud[0] = sx(word(call, at));
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> shift));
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
        f[22] = word(call, call.sp() + 8);
        f[21] = word(call, call.sp() + 4);
        f[20] = word(call, call.sp());
        call.close(0xf0, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbfed0, 0x1dbff1c, 0x1dbff2c, 0x1dbff54, 0x1dbffe8, 0x1dc0040, 0x1dc0088, 0x1dc00d4,
                       0x1dc011c, 0x1dc0128, 0x1dc0130);

    // float setUnitDamageColor(int start): a unit's damage flash, its colour 128 + 80 sin(phase) while it runs
    // (started by start, the phase stepping by 0x2A1DC4's float to 0x2A1DC8's), back to 128 after.
    DC_OVERLAY_ROUTINE(dun, 0x1dc0f20, "setUnitDamageColor__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x1dc0f94)
            goto sine;
        call.open(0x10, saves);
        r[2].ud[0] = sbyte(w.damageColorStarted);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x43000000;
            w.damageColor = 0x43000000; // 128.0f
            r[2].ud[0] = 1;
            w.damageColorStarted = 1;
        }
        r[2].ud[0] = sbyte(w.damagePhaseStarted);
        if (r[2].ud[0] == 0)
        {
            w.damagePhase = 0;
            r[2].ud[0] = 1;
            w.damagePhaseStarted = 1;
        }
        if (r[4].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            w.damageOn = 1;
            w.damagePhase = 0;
        }
        r[2].ud[0] = sx(static_cast<uint32_t>(w.damageOn));
        if (r[2].ud[0] != 0)
        {
            f[1] = w.damagePhase;
            f[0] = gpWord(call, -0x7a2c);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            w.damagePhase = f[12];
            if (call.callGuest(8, kSinf, 0x1dc0f94))
                return;
        sine:
            r[2].ud[0] = 0x42a00000; // 80.0f
            f[1] = 0x42a00000;
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x43000000;
            f[0] = 0x43000000;
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            w.damageColor = f[0];
            f[1] = w.damagePhase;
            f[0] = gpWord(call, -0x7a28);
            call.leaveCondition(bozo::ps2f::lt(f[1], f[0]));
            if (!(bozo::ps2f::lt(f[1], f[0])))
            {
                w.damageOn = 0;
                w.damageColor = r[2].uw[0];
            }
        }
        f[0] = w.damageColor;
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dc0f20, 0x1dc0f94);

    // void RsetUnitAmbientAnime(): the pulse off.
    DC_OVERLAY_ROUTINE(dun, 0x1dc0ff0, "RsetUnitAmbientAnime__Fv", leaf, none) { world().ambientOn = 0; }

    // void setUnitAmbientAnime(float period, float count, float r, float g, float b): the pulse on, from phase 0,
    // for count (an int) turns of 2 pi / period each frame, with these amplitudes.
    DC_OVERLAY_ROUTINE(dun, 0x1dc1000, "setUnitAmbientAnime__Ffffff", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x1dc1034)
            goto counted;
        call.open(0x10, saves);
        r[1].ud[0] = 0x1f00000;
        word(call, kAmbientColour) = f[14];
        word(call, kAmbientColour + 4) = f[15];
        word(call, kAmbientColour + 8) = f[16];
        w.ambientPhase = 0;
        w.ambientPeriod = f[12];
        f[12] = f[13];
        if (call.callGuest(8, kFptosi, 0x1dc1034))
            return;
    counted:
        w.ambientCount = static_cast<int32_t>(r[2].uw[0]);
        r[3].ud[0] = 1;
        w.ambientOn = 1;
        call.close(0x10, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dc1000, 0x1dc1034);

    // int unitAmbientAnime(float *colour): while the pulse is on, colour = 64 + amplitude * sin(phase) for r, g, b and
    // 128 for a; the phase steps by 2 pi / period, wrapping (2 pi, 0x2A18A0's float) as a turn is counted down (twice
    // when one is left over, as the original does); the pulse ends when none is left. 1 while on, else 0.
    DC_OVERLAY_ROUTINE(dun, 0x1dc1050, "unitAmbientAnime__FPf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        // One channel: 64 + amplitude * the sine in f0 (the phase reloaded for the next one's sine).
        const auto channel = [&](uint32_t i) {
            r[1].ud[0] = 0x1f00000;
            f[1] = word(call, kAmbientColour + 4 * i);
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x42800000; // 64.0f
            f[0] = 0x42800000;
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, r[16].uw[0] + 4 * i) = f[0];
            if (i < 2)
                f[12] = w.ambientPhase;
        };
        switch (call.from)
        {
        case 0x1dc1084: goto red;
        case 0x1dc10b0: goto green;
        case 0x1dc10dc: goto blue;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[2].ud[0] = sx(static_cast<uint32_t>(w.ambientOn));
        if (r[2].ud[0] == 0)
        {
            r[2] = r[0];
            goto out;
        }
        f[12] = w.ambientPhase;
        if (call.callGuest(8, kSinf, 0x1dc1084))
            return;
    red:
        channel(0);
        if (call.callGuest(8, kSinf, 0x1dc10b0))
            return;
    green:
        channel(1);
        if (call.callGuest(8, kSinf, 0x1dc10dc))
            return;
    blue:
        channel(2);
        r[2].ud[0] = 0x43000000;
        word(call, r[16].uw[0] + 0xc) = 0x43000000; // 128.0f
        f[2] = gpWord(call, -0x7f50);
        f[0] = w.ambientPeriod;
        f[1] = bozo::fdiv(call.ctx, f[2], f[0]);
        f[0] = w.ambientPhase;
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        w.ambientPhase = f[0];
        call.leaveCondition(bozo::ps2f::le(f[0], f[2]));
        if (!bozo::ps2f::le(f[0], f[2]))
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(w.ambientCount));
            r[2].ud[0] = sx(r[2].uw[0] - 1);
            w.ambientCount = static_cast<int32_t>(r[2].uw[0]);
            r[2].ud[0] = sx(static_cast<uint32_t>(w.ambientCount));
            if (sd(r[2].ud[0]) > 0)
            {
                f[0] = w.ambientPhase;
                f[0] = bozo::fsub(call.ctx, f[0], f[2]);
                w.ambientPhase = f[0];
                r[2].ud[0] = sx(r[2].uw[0] - 1);
                w.ambientCount = static_cast<int32_t>(r[2].uw[0]);
            }
            else
                w.ambientOn = 0;
        }
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dc1050, 0x1dc1084, 0x1dc10b0, 0x1dc10dc);

    // void LockOffTargte(): the lock-on off: none locked, the cursor's target -1, 0x1E58F30 0.
    DC_OVERLAY_ROUTINE(dun, 0x1dbfce0, "LockOffTargte__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        w.dunLockOnSet = 0;
        r[3].ud[0] = sx(0xffffffff);
        w.dunLockOnIndex = r[3].uw[0];
        world().dunTarget = 0;
        w.dunCursorTarget = r[3].uw[0];
        w.dunCursorStep = 0;
        r[1].ud[0] = 0x1e60000;
        enemyLifeGage(call.ram).targetSet = 0;
        return;
    }

    // void SetNearLockOnTarget(int, int): the nearest monster in front locked on (dunLockOnSet, dunLockOnIndex), its
    // lock-on cursor (dunLockOnFrame) placed on it, grown (dunCursorScale 8.0f).
    DC_OVERLAY_ROUTINE(dun, 0x1dc0160, "SetNearLockOnTarget__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dc01dc: goto L1dc01dc;
        case 0x1dc01fc: goto L1dc01fc;
        case 0x1dc0214: goto L1dc0214;
        case 0x1dc0228: goto L1dc0228;
        case 0x1dc0238: goto L1dc0238;
        case 0x1dc0250: goto L1dc0250;
        case 0x1dc025c: goto L1dc025c;
        case 0x1dc0360: goto L1dc0360;
        case 0x1dc0370: goto L1dc0370;
        case 0x1dc03dc: goto L1dc03dc;
        case 0x1dc03ec: goto L1dc03ec;
        case 0x1dc0288: goto L1dc0288;
        case 0x1dc0440: goto L1dc0440;
        case 0x1dc045c: goto L1dc045c;
        case 0x1dc0490: goto L1dc0490;
        case 0x1dc04bc: goto L1dc04bc;
        case 0x1dc0484: goto L1dc0484;
        case 0x1dc05c8: goto L1dc05c8;
        case 0x1dc0630: goto L1dc0630;
        case 0x1dc0660: goto L1dc0660;
        case 0x1dc068c: goto L1dc068c;
        case 0x1dc06a0: goto L1dc06a0;
        case 0x1dc06c4: goto L1dc06c4;
        case 0x1dc0704: goto L1dc0704;
        case 0x1dc0754: goto L1dc0754;
        default: break;
        }
        call.open(0x360, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[5].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc1b20;
        r[4].ud[0] = sx(call.sp() + 0x340);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = lockOnReachTable(call.ram).reachScale45;
        sq(call.ram, r[4].uw[0], &r[3]);
        dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[5].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        f[21] = word(call, r[2].uw[0] + 0x340);
        r[4].ud[0] = sx(world().dunMainChara);
        r[5].ud[0] = sx(call.sp() + 0xc0);
        if (call.callGuest(8, 0x128e30, 0x1dc01dc)) // CFrame::GetRotation
            return;
    L1dc01dc:
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc28f0;
        r[3].ud[0] = sx(call.sp() + 0x260);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[4].ud[0] = sx(call.sp() + 0x270);
        if (call.callGuest(8, 0x1218a8, 0x1dc01fc)) // sceVu0UnitMatrix
            return;
    L1dc01fc:
        r[30].ud[0] = sx(call.sp() + 0xc4);
        r[4].ud[0] = sx(call.sp() + 0x2b0);
        r[5].ud[0] = sx(call.sp() + 0x270);
        f[12] = word(call, r[30].uw[0]);
        if (call.callGuest(8, 0x121a98, 0x1dc0214)) // sceVu0RotMatrixY
            return;
    L1dc0214:
        r[4].ud[0] = sx(call.sp() + 0x260);
        r[5].ud[0] = sx(call.sp() + 0x2b0);
        r[6] = r[4];
        if (call.callGuest(8, 0x121588, 0x1dc0228)) // sceVu0ApplyMatrix
            return;
    L1dc0228:
        r[4].ud[0] = sx(call.sp() + 0x260);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dc0238)) // sceVu0Normalize
            return;
    L1dc0238:
        r[17] = {};
        r[2].ud[0] = sx(world().dunMainChara);
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1dc0250)) // sceVu0CopyVector
            return;
    L1dc0250:
        r[16] = {};
        goto L1dc0270;
    L1dc025c:
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x220) = r[3].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc0270:
        r[2].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc025c))
                return;
            goto L1dc025c;
        }
        r[16] = {};
        goto L1dc0424;
    L1dc0288:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ec78b0;
        r[22].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[22].uw[0]) = 0;
        r[5].ud[0] = sx(world().nowMonstorUnit);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 4);
        r[4].ud[0] = sx(r[18].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x20000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c0c));
            if (sd(r[2].ud[0]) > 0)
            {
                if (sd(r[16].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[16].ud[0]) < 17 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b5c)));
                        word(call, call.sp() + 0xb0) = r[2].uw[0];
                    }
                }
                r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[18].uw[0] + r[5].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b14)));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x3510;
                        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                        r[3].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                        r[23].ud[0] = sx(r[16].uw[0] << 4);
                        r[2].ud[0] = sx(r[23].uw[0] + call.sp());
                        r[19].ud[0] = sx(r[2].uw[0] + 0xe0);
                        r[1].ud[0] = 0x10000;
                        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                        r[4].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                        r[5] = r[19];
                        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                        if (call.callGuest(8, r[25].uw[0], 0x1dc0360))
                            return;
                    L1dc0360:
                        r[4].ud[0] = sx(call.sp() + 0xc0);
                        r[5] = r[19];
                        if (call.callGuest(8, 0x123590, 0x1dc0370)) // DistVector
                            return;
                    L1dc0370:
                        f[20] = f[0];
                        r[2].ud[0] = sx(world().nowMonstorUnit);
                        r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        f[0] = word(call, r[1].uw[0] - 0x1b18);
                        f[0] = bozo::fmul(call.ctx, f[0], f[21]);
                        {
                            const bool c = bozo::ps2f::lt(f[20], f[0]);
                            call.leaveCondition(c);
                            if (!c)
                                goto L1dc0420;
                        }
                        f[1] = word(call, r[19].uw[0]);
                        f[0] = word(call, call.sp() + 0xc0);
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        word(call, call.sp() + 0xd0) = f[0];
                        r[2].ud[0] = sx(r[23].uw[0] + call.sp());
                        f[1] = word(call, r[2].uw[0] + 0xe8);
                        f[0] = word(call, call.sp() + 0xc8);
                        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                        word(call, call.sp() + 0xd8) = f[0];
                        word(call, call.sp() + 0xd4) = 0;
                        r[2].ud[0] = 0x3f800000;
                        word(call, call.sp() + 0xdc) = r[2].uw[0];
                        r[4].ud[0] = sx(call.sp() + 0xd0);
                        r[5] = r[4];
                        if (call.callGuest(8, 0x121648, 0x1dc03dc)) // sceVu0Normalize
                            return;
                    L1dc03dc:
                        r[4].ud[0] = sx(call.sp() + 0x260);
                        r[5].ud[0] = sx(call.sp() + 0xd0);
                        if (call.callGuest(8, 0x121620, 0x1dc03ec)) // sceVu0InnerProduct
                            return;
                    L1dc03ec:
                        word(call, r[22].uw[0]) = f[0];
                        r[2].ud[0] = 0x3e800000;
                        f[1] = r[2].uw[0];
                        {
                            const bool c = bozo::ps2f::lt(f[0], f[1]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1dc0420;
                        }
                        r[2].ud[0] = sx(r[17].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                        word(call, r[2].uw[0] + 0x220) = r[16].uw[0];
                        word(call, r[2].uw[0] + 0x1e0) = f[20];
                        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                    }
                }
            }
        }
    L1dc0420:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1dc0424:
        r[2].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1dc0288))
                return;
            goto L1dc0288;
        }
        if (r[17].ud[0] == 0)
        {
            if (call.callGuest(8, 0x1dbfce0, 0x1dc0440)) // LockOffTargte
                return;
        L1dc0440:
            r[2] = {};
        }
        else
        {
            r[5] = {};
            r[4] = {};
            goto L1dc0470;
        L1dc045c:
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            word(call, r[2].uw[0] + 0x2f0) = r[3].uw[0];
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1dc0470:
            r[2].ud[0] = sd(r[4].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1dc045c))
                    return;
                goto L1dc045c;
            }
            goto L1dc0530;
        L1dc0484:
            r[6] = {};
            goto L1dc0494;
        L1dc0490:
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1dc0494:
            r[2].ud[0] = sx(r[6].uw[0] << 2);
            r[4].ud[0] = sx(r[2].uw[0] + call.sp());
            r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x220));
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (call.checkpoint(32, 0x1dc0490))
                    return;
                goto L1dc0490;
            }
            f[0] = word(call, r[4].uw[0] + 0x1e0);
            r[7] = {};
            goto L1dc04fc;
        L1dc04bc:
            if (r[7].ud[0] != r[5].ud[0])
            {
                r[2].ud[0] = sx(r[7].uw[0] << 2);
                r[4].ud[0] = sx(r[2].uw[0] + call.sp());
                r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x220));
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] != r[2].ud[0])
                {
                    f[1] = word(call, r[4].uw[0] + 0x1e0);
                    {
                        const bool c = bozo::ps2f::lt(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1dc04f8;
                    }
                    f[0] = f[1];
                    r[6] = r[7];
                }
            }
        L1dc04f8:
            r[7].ud[0] = sx(r[7].uw[0] + 0x1);
        L1dc04fc:
            r[2].ud[0] = sd(r[7].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1dc04bc))
                    return;
                goto L1dc04bc;
            }
            r[2].ud[0] = sx(r[6].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[4].ud[0] = sx(r[2].uw[0] + 0x220);
            r[3].ud[0] = sx(word(call, r[4].uw[0]));
            r[2].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            word(call, r[2].uw[0] + 0x2f0) = r[3].uw[0];
            r[2].ud[0] = sx(0xffffffff);
            word(call, r[4].uw[0]) = r[2].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1dc0530:
            r[2].ud[0] = sd(r[5].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1dc0484))
                    return;
                goto L1dc0484;
            }
            if (r[20].ud[0] == 0)
            {
                r[2].ud[0] = 1;
                if (r[17].ud[0] == r[2].ud[0])
                {
                    r[16].ud[0] = sx(word(call, call.sp() + 0x2f0));
                    goto L1dc05b4;
                }
                r[2].ud[0] = sd(r[21].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[21] = {};
                }
                r[3].ud[0] = sx(w.dunLockOnIndex);
                r[2].ud[0] = sx(r[21].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2f0));
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[21].ud[0] = sx(r[21].uw[0] + 0x1);
                }
                r[2].ud[0] = sd(r[21].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[21] = {};
                }
                r[2].ud[0] = sx(r[21].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                r[16].ud[0] = sx(word(call, r[2].uw[0] + 0x2f0));
            }
            else
            {
                r[16].ud[0] = sx(word(call, call.sp() + 0x2f0));
            }
        L1dc05b4:
            r[2].ud[0] = sx(0xffffffff);
            if (r[16].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x1dbfce0, 0x1dc05c8)) // LockOffTargte
                    return;
            L1dc05c8:
                r[2] = {};
                goto L1dc075c;
            }
            r[2].ud[0] = sx(w.dunLockOnIndex);
            if (r[2].ud[0] == r[16].ud[0])
            {
                if (r[20].ud[0] == 0)
                {
                    r[2] = r[17];
                    goto L1dc075c;
                }
            }
            r[2].ud[0] = sx(0xffffffff);
            if (r[16].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x3510;
                r[18].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(world().nowMonstorUnit);
                r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xfcd0;
                r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x1dc0630))
                    return;
            L1dc0630:
                r[2].ud[0] = sx(world().nowMonstorUnit);
                r[2].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                f[1] = word(call, r[1].uw[0] - 0x27c);
                f[0] = word(call, r[30].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, r[30].uw[0]) = f[0];
                r[4].ud[0] = sx(w.dunLockOnFrame);
                r[5].ud[0] = sx(call.sp() + 0xc0);
                if (call.callGuest(8, 0x127ee0, 0x1dc0660)) // CFrame::SetPosition
                    return;
            L1dc0660:
                r[2].ud[0] = 1;
                w.dunLockOnSet = r[2].uw[0];
                r[2].ud[0] = 0x41000000;
                w.dunCursorScale = r[2].uw[0];
                r[2].ud[0] = 0x3f800000;
                word(call, call.sp() + 0xcc) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x330);
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[6] = {};
                if (call.callGuest(8, 0x12e290, 0x1dc068c)) // MGRotTransPers
                    return;
            L1dc068c:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 1;
                    if (call.callGuest(8, 0x20eb60, 0x1dc06a0)) // SetMonsterNameDrawFlag
                        return;
                L1dc06a0:
                    r[2].ud[0] = sx(word(call, call.sp() + 0x330));
                    r[2].ud[0] = sx(r[2].uw[0] - 0x6c00);
                    r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                    r[18].ud[0] = sx(call.sp() + 0x334);
                    r[2].ud[0] = sx(word(call, r[18].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] - 0x7900);
                    r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                    if (call.callGuest(8, 0x20ee10, 0x1dc06c4)) // MonsterNamePosSet
                        return;
                L1dc06c4:
                    r[2].ud[0] = sx(word(call, call.sp() + 0x330));
                    r[2].ud[0] = sx(r[2].uw[0] - 0x6c00);
                    r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                    r[1].ud[0] = 0x1e60000;
                    enemyLifeGage(call.ram).gaugeX = r[2].uw[0];
                    r[2].ud[0] = sx(word(call, r[18].uw[0]));
                    r[2].ud[0] = sx(r[2].uw[0] - 0x7900);
                    r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x2a);
                    r[1].ud[0] = 0x1e60000;
                    enemyLifeGage(call.ram).gaugeY = r[2].uw[0];
                }
                else
                {
                    r[4] = {};
                    if (call.callGuest(8, 0x20eb60, 0x1dc0704)) // SetMonsterNameDrawFlag
                        return;
                L1dc0704:
                    r[1].ud[0] = 0x1e60000;
                    enemyLifeGage(call.ram).targetSet = 0;
                }
                r[2].ud[0] = sx(w.dunLockOnIndex);
                if (r[2].ud[0] != r[16].ud[0])
                {
                    r[2].ud[0] = sx(0xffffffff);
                    r[1].ud[0] = 0x1ec0000;
                    dngMes2(call.ram).mesId = r[2].uw[0];
                    r[4].ud[0] = sx(world().nowMonstorUnit);
                    r[2].ud[0] = sx(r[16].uw[0] << 2);
                    r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] << 4);
                    r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1bee)));
                    if (call.callGuest(8, 0x20ed90, 0x1dc0754)) // MonsterNameMake
                        return;
                }
            }
        L1dc0754:
            w.dunLockOnIndex = r[16].uw[0];
            r[2] = r[17];
        }
    L1dc075c:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x360, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dc0160, 0x1dc01dc, 0x1dc01fc, 0x1dc0214, 0x1dc0228, 0x1dc0238, 0x1dc0250, 0x1dc025c,
                            0x1dc0360, 0x1dc0370, 0x1dc03dc, 0x1dc03ec, 0x1dc0288, 0x1dc0440, 0x1dc045c, 0x1dc0490,
                            0x1dc04bc, 0x1dc0484, 0x1dc05c8, 0x1dc0630, 0x1dc0660, 0x1dc068c, 0x1dc06a0, 0x1dc06c4,
                            0x1dc0704, 0x1dc0754);

    // void setTargetCursor(int): the target cursor over the locked or targeted monster, its grow and step.
    DC_OVERLAY_ROUTINE(dun, 0x1dc07a0, "setTargetCursor__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dc0878: goto L1dc0878;
        case 0x1dc08ac: goto L1dc08ac;
        case 0x1dc08bc: goto L1dc08bc;
        case 0x1dc092c: goto L1dc092c;
        case 0x1dc093c: goto L1dc093c;
        case 0x1dc0954: goto L1dc0954;
        case 0x1dc0a8c: goto L1dc0a8c;
        case 0x1dc0aa0: goto L1dc0aa0;
        case 0x1dc0bb8: goto L1dc0bb8;
        case 0x1dc0bf4: goto L1dc0bf4;
        case 0x1dc0c18: goto L1dc0c18;
        case 0x1dc0c50: goto L1dc0c50;
        case 0x1dc0c64: goto L1dc0c64;
        case 0x1dc0c88: goto L1dc0c88;
        case 0x1dc0cf0: goto L1dc0cf0;
        case 0x1dc0d24: goto L1dc0d24;
        case 0x1dc0d7c: goto L1dc0d7c;
        case 0x1dc0e18: goto L1dc0e18;
        case 0x1dc0e54: goto L1dc0e54;
        default: break;
        }
        call.open(0xc0, saves);
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[6].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc1b20;
        r[5].ud[0] = sx(call.sp() + 0xa0);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = lockOnReachTable(call.ram).reachScale45;
        sq(call.ram, r[5].uw[0], &r[3]);
        dword(call, r[5].uw[0] + 0x10) = r[2].ud[0];
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[6].uw[0])));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        f[20] = word(call, r[2].uw[0] + 0xa0);
        if (r[4].ud[0] != 0)
        {
            r[16].ud[0] = 1;
            r[6].ud[0] = sx(world().nowMonstorUnit);
            r[3].ud[0] = sx(w.dunLockOnIndex);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[5].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x1c30));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
                goto L1dc0844;
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c0c));
            if (sd(r[2].ud[0]) <= 0)
            {
            L1dc0844:
                r[16] = {};
            }
            r[2].ud[0] = sx(r[5].uw[0] + r[6].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1b14)));
            if (r[2].ud[0] == 0)
            {
                r[16] = {};
            }
            r[2].ud[0] = sx(world().dunMainChara);
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(r[2].uw[0] + 0x220);
            if (call.callGuest(8, 0x121830, 0x1dc0878)) // sceVu0CopyVector
                return;
        L1dc0878:
            r[3].ud[0] = sx(w.dunLockOnIndex);
            r[2].ud[0] = 0x3510;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = sx(world().nowMonstorUnit);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0xfcd0;
            r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
            r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x1dc08ac))
                return;
        L1dc08ac:
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x123590, 0x1dc08bc)) // DistVector
                return;
        L1dc08bc:
            r[4].ud[0] = sx(world().nowMonstorUnit);
            r[3].ud[0] = sx(w.dunLockOnIndex);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            f[1] = word(call, r[1].uw[0] - 0x1b18);
            f[1] = bozo::fmul(call.ctx, f[1], f[20]);
            {
                const bool c = bozo::ps2f::lt(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L1dc0900;
            }
            r[16] = {};
        L1dc0900:
            r[2].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1bf0)));
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[4].ud[0] = sx(call.sp() + 0x70);
                r[5].ud[0] = sx(call.sp() + 0x60);
                if (call.callGuest(8, 0x121830, 0x1dc092c)) // sceVu0CopyVector
                    return;
            L1dc092c:
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5].ud[0] = sx(call.sp() + 0x50);
                if (call.callGuest(8, 0x121830, 0x1dc093c)) // sceVu0CopyVector
                    return;
            L1dc093c:
                word(call, call.sp() + 0x84) = 0;
                word(call, call.sp() + 0x74) = 0;
                r[4].ud[0] = sx(call.sp() + 0x70);
                r[5].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x123590, 0x1dc0954)) // DistVector
                    return;
            L1dc0954:
                r[4].ud[0] = sx(world().nowMonstorUnit);
                r[3].ud[0] = sx(w.dunLockOnIndex);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                f[2] = word(call, r[1].uw[0] - 0x1bec);
                r[2].ud[0] = 0x41000000;
                f[1] = r[2].uw[0];
                f[1] = bozo::fadd(call.ctx, f[1], f[2]);
                {
                    const bool c = bozo::ps2f::le(f[0], f[1]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dc09c8;
                }
                f[2] = word(call, call.sp() + 0x64);
                r[2].ud[0] = 0x41200000;
                f[1] = r[2].uw[0];
                f[0] = word(call, call.sp() + 0x54);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                {
                    const bool c = bozo::ps2f::le(f[2], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dc09c8;
                }
                r[16] = {};
            L1dc09c8:
                f[1] = word(call, call.sp() + 0x64);
                f[0] = word(call, call.sp() + 0x54);
                f[1] = bozo::fsub(call.ctx, f[1], f[0]);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dc09f8;
                }
                f[1] = f[1] ^ 0x80000000;
                goto L1dc09f8;
            L1dc09f8:
                r[2].ud[0] = 0x42a00000;
                f[0] = r[2].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dc0a18;
                }
                r[16] = {};
            }
        L1dc0a18:
            r[17].ud[0] = sx(call.sp() + 0x54);
            f[1] = word(call, r[17].uw[0]);
            r[2].ud[0] = 0x41000000;
            f[0] = r[2].uw[0];
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[17].uw[0]) = f[0];
            r[2].ud[0] = 0x3f800000;
            r[18].ud[0] = sx(call.sp() + 0x5c);
            word(call, r[18].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(world().nowMonstorUnit);
            r[3].ud[0] = sx(w.dunLockOnIndex);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1b34));
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x50);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0xe4d0;
                r[5].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                if (call.callGuest(8, 0x121830, 0x1dc0a8c)) // sceVu0CopyVector
                    return;
            }
        L1dc0a8c:
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = 0x1dc4500;
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x121830, 0x1dc0aa0)) // sceVu0CopyVector
                return;
        L1dc0aa0:
            r[4].ud[0] = sx(world().nowMonstorUnit);
            r[3].ud[0] = sx(w.dunLockOnIndex);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[4].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = 0x41400000;
            f[0] = r[2].uw[0];
            f[2] = w.dunCursorScale;
            f[1] = bozo::fadd(call.ctx, f[0], f[2]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1b20);
            f[20] = bozo::fmul(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x40000000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fdiv(call.ctx, f[2], f[0]);
            r[2].ud[0] = 0x40c00000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fadd(call.ctx, f[0], f[1]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            f[0] = word(call, r[1].uw[0] - 0x1b1c);
            f[21] = bozo::fmul(call.ctx, f[1], f[0]);
            r[1].ud[0] = 0x20000;
            r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1bee)));
            if (sd(r[2].ud[0]) > 0)
            {
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1bf0)));
                r[2].ud[0] = 2;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c10));
                    r[1].ud[0] = 0x1e60000;
                    enemyLifeGage(call.ram).lifeMax = r[2].uw[0];
                    r[1].ud[0] = 0x20000;
                    r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
                    r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x1c0c));
                    r[1].ud[0] = 0x1e60000;
                    enemyLifeGage(call.ram).lifeNow = r[2].uw[0];
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x1e60000;
                    enemyLifeGage(call.ram).targetSet = r[2].uw[0];
                    r[2].ud[0] = 0x280;
                    r[1].ud[0] = 0x1e60000;
                    enemyLifeGage(call.ram).gaugeX = r[2].uw[0];
                    r[1].ud[0] = 0x1e60000;
                    enemyLifeGage(call.ram).gaugeY = 0;
                }
            }
            f[1] = word(call, r[17].uw[0]);
            r[2].ud[0] = 0x41200000;
            f[0] = r[2].uw[0];
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[17].uw[0]) = f[0];
            r[2].ud[0] = 0x3f800000;
            word(call, r[18].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[6] = {};
            if (call.callGuest(8, 0x12e290, 0x1dc0bb8)) // MGRotTransPers
                return;
        L1dc0bb8:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(world().nowMonstorUnit);
                r[3].ud[0] = sx(w.dunLockOnIndex);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1bee)));
                if (call.callGuest(8, 0x20ed90, 0x1dc0bf4)) // MonsterNameMake
                    return;
            L1dc0bf4:
                r[2].ud[0] = sx(word(call, call.sp() + 0x90));
                r[2].ud[0] = sx(r[2].uw[0] - 0x6c00);
                r[4].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                r[17].ud[0] = sx(call.sp() + 0x94);
                r[2].ud[0] = sx(word(call, r[17].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] - 0x7900);
                r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                if (call.callGuest(8, 0x20ee10, 0x1dc0c18)) // MonsterNamePosSet
                    return;
            L1dc0c18:
                r[2].ud[0] = sx(word(call, call.sp() + 0x90));
                r[2].ud[0] = sx(r[2].uw[0] - 0x6c00);
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                r[1].ud[0] = 0x1e60000;
                enemyLifeGage(call.ram).gaugeX = r[2].uw[0];
                r[2].ud[0] = sx(word(call, r[17].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] - 0x7900);
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
                r[2].ud[0] = sx(r[2].uw[0] + 0x2a);
                r[1].ud[0] = 0x1e60000;
                enemyLifeGage(call.ram).gaugeY = r[2].uw[0];
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x20eb60, 0x1dc0c50)) // SetMonsterNameDrawFlag
                    return;
            L1dc0c50:
            }
            else
            {
                r[4] = {};
                if (call.callGuest(8, 0x20eb60, 0x1dc0c64)) // SetMonsterNameDrawFlag
                    return;
            L1dc0c64:
                r[1].ud[0] = 0x1e60000;
                enemyLifeGage(call.ram).targetSet = 0;
            }
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = 0x1dc4500;
            f[12] = f[20];
            f[13] = f[21];
            f[14] = w.dunCursorScale;
            if (call.callGuest(8, 0x1dbfed0, 0x1dc0c88)) // DrawtargetCursor
                return;
        L1dc0c88:
            r[3].ud[0] = sx(world().nowWeaponHave);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(WeaponHave, weaponId, call.ram, r[3].uw[0])));
            r[3].ud[0] = 0x12f;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 0x138;
                if (r[4].ud[0] != r[3].ud[0])
                    goto L1dc0d7c;
            }
            r[3].ud[0] = sx(world().dunTarget);
            if (r[3].ud[0] != 0)
            {
                r[5].ud[0] = sx(world().nowMonstorUnit);
                r[4].ud[0] = sx(w.dunLockOnIndex);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 4);
                r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
                r[1].ud[0] = 0x20000;
                r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1bee)));
                if (sd(r[3].ud[0]) > 0)
                {
                    if (call.callGuest(8, 0x1046f8, 0x1dc0cf0)) // rand
                        return;
                L1dc0cf0:
                    f[0] = r[2].uw[0];
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    r[2].ud[0] = 0x42c80000;
                    f[0] = r[2].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x4f000000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x1dc0d24)) // fptosi
                        return;
                L1dc0d24:
                    r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(world().nowMonstorUnit);
                        r[3].ud[0] = sx(w.dunLockOnIndex);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 4);
                        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                        r[1].ud[0] = 0x20000;
                        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x1bee)));
                        r[2].ud[0] = sx(r[3].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[2].ud[0] = sx(r[2].uw[0] << 1);
                        r[5].ud[0] = sx(r[2].uw[0] + 0xfa0);
                        r[2].ud[0] = 0x1ea0000;
                        r[4].ud[0] = 0x1ea7690;
                        if (call.callGuest(8, 0x1b5d40, 0x1dc0d7c)) // CDngMessageMan::SetSteevMes
                            return;
                    }
                }
            }
        L1dc0d7c:
            if (r[16].ud[0] != 0)
            {
                f[1] = w.dunCursorScale;
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1dc0dbc;
                }
                r[3].ud[0] = 0x3f000000;
                f[0] = r[3].uw[0];
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                w.dunCursorScale = f[0];
                goto L1dc0e3c;
            L1dc0dbc:
                w.dunCursorScale = 0;
            }
            else
            {
                f[1] = w.dunCursorScale;
                r[3].ud[0] = 0x41000000;
                f[0] = r[3].uw[0];
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1dc0e04;
                }
                r[3].ud[0] = 0x3e800000;
                f[0] = r[3].uw[0];
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                w.dunCursorScale = f[0];
                goto L1dc0e3c;
            L1dc0e04:
                r[4].ud[0] = 2;
                r[5].ud[0] = sx(0xffffffff);
                r[6] = {};
                if (call.callGuest(8, 0x15a6b0, 0x1dc0e18)) // SndSePlay
                    return;
            L1dc0e18:
                w.dunCursorTarget = 0;
                w.dunCursorStep = 0;
                world().dunTarget = 0;
                r[3].ud[0] = sx(0xffffffff);
                w.dunLockOnIndex = r[3].uw[0];
                r[1].ud[0] = 0x1e60000;
                enemyLifeGage(call.ram).targetSet = 0;
                goto L1dc0e58;
            }
        L1dc0e3c:
        }
        else
        {
            r[4] = {};
            r[5].ud[0] = 1;
            if (call.callGuest(8, 0x1dc0160, 0x1dc0e54)) // SetNearLockOnTarget
                return;
        L1dc0e54:
            w.dunCursorStep = r[2].uw[0];
        }
    L1dc0e58:
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0xc0, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dc07a0, 0x1dc0878, 0x1dc08ac, 0x1dc08bc, 0x1dc092c, 0x1dc093c, 0x1dc0954, 0x1dc0a8c,
                            0x1dc0aa0, 0x1dc0bb8, 0x1dc0bf4, 0x1dc0c18, 0x1dc0c50, 0x1dc0c64, 0x1dc0c88, 0x1dc0cf0,
                            0x1dc0d24, 0x1dc0d7c, 0x1dc0e18, 0x1dc0e54);

    // void unitBlowActionRot(float *): the main character turned toward a blow's direction.
    DC_OVERLAY_ROUTINE(dun, 0x1dc0e80, "unitBlowActionRot__FPf", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dc0ea0: goto L1dc0ea0;
        case 0x1dc0eb0: goto L1dc0eb0;
        case 0x1dc0f00: goto L1dc0f00;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(w.dunMainChara);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x128e30, 0x1dc0ea0)) // CFrame::GetRotation
            return;
    L1dc0ea0:
        f[12] = word(call, r[16].uw[0]);
        f[13] = word(call, r[16].uw[0] + 0x8);
        if (call.callGuest(8, 0x11dd40, 0x1dc0eb0)) // atan2f
            return;
    L1dc0eb0:
        r[2].ud[0] = sx(call.sp() + 0x24);
        word(call, r[2].uw[0]) = f[0];
        f[1] = gpWord(call, -0x7f50);
        f[1] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, r[2].uw[0]) = f[1];
        f[0] = gpWord(call, -0x7ad4);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1dc0ee8;
        }
        f[1] = word(call, r[2].uw[0]);
        f[0] = gpWord(call, -0x7ad0);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[2].uw[0]) = f[0];
    L1dc0ee8:
        r[4].ud[0] = sx(w.dunMainChara);
        f[12] = word(call, call.sp() + 0x20);
        f[13] = word(call, r[2].uw[0]);
        f[14] = word(call, call.sp() + 0x28);
        if (call.callGuest(8, 0x128dc0, 0x1dc0f00)) // CFrame::SetRotation
            return;
    L1dc0f00:
        call.close(0x30, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dc0e80, 0x1dc0ea0, 0x1dc0eb0, 0x1dc0f00);

    // void DelActiveItem(int): an active item's model removed.
    DC_OVERLAY_ROUTINE(dun, 0x1dbf9d0, "DelActiveItem__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dbfa38: goto L1dbfa38;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = sx(world().dunStatus);
        r[3].ud[0] = sx(r[3].uw[0] + 0x4360);
        r[5].ud[0] = sx(r[4].uw[0] << 1);
        r[7].ud[0] = sx(r[5].uw[0] + r[3].uw[0]);
        r[8].ud[0] = sx(r[7].uw[0] + 0x6);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[7].uw[0] + 0x6)));
        r[3].ud[0] = 1;
        if (r[5].ud[0] != r[3].ud[0])
            goto L1dbfa48;
        r[6].ud[0] = sx(0xffffffff);
        half(call, r[7].uw[0]) = static_cast<uint16_t>(r[6].uw[0]);
        half(call, r[8].uw[0]) = static_cast<uint16_t>(0);
        r[4].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = 0x1ec0000;
        r[3].ud[0] = 0x1ec7884;
        r[16].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(word(call, r[16].uw[0]));
        if (r[5].ud[0] != r[6].ud[0])
        {
            r[1].ud[0] = 0x1ec0000;
            r[4].ud[0] = sx(activeItem(call.ram).modelMan);
            if (call.callGuest(8, 0x1d4770, 0x1dbfa38)) // CMainItemModel::DeleteModel
                return;
        L1dbfa38:
            r[3].ud[0] = sx(0xffffffff);
            word(call, r[16].uw[0]) = r[3].uw[0];
            goto L1dbfa54;
        L1dbfa48:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[8].uw[0])));
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            half(call, r[8].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
    L1dbfa54:
        call.close(0x20, saves);
    }
    DC_OVERLAY_RESUMES(dun, 0x1dbf9d0, 0x1dbfa38);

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
            r[3].ud[0] = sx(r[20].uw[0] + 0x4340);
            r[3].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
            r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0])));
            r[3].ud[0] = sx(r[6].uw[0] << 5);
            r[3].ud[0] = sx(r[3].uw[0] - r[6].uw[0]);
            r[7].ud[0] = sx(r[3].uw[0] << 3);
            r[6].ud[0] = 0xaa8;
            r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[8].uw[0], r[6].uw[0]);
            r[3].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] + r[7].uw[0]);
            r[19].ud[0] = sx(r[3].uw[0] + 0x450c);
            r[16].ud[0] = sx(0xffffffff);
            r[17] = {};
            r[18].ud[0] = sx(DC_FIELD(TrapCircle, effect, call.ram, r[4].uw[0]));
            r[3].ud[0] = bozo::mult(call.ctx->hi1, call.ctx->lo1, r[8].uw[0], r[6].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] + r[20].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] + r[3].uw[0]);
            r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x450c)));
            r[6].ud[0] = sx(r[8].uw[0] << 2);
            r[3].ud[0] = 0x1dc0000;
            r[3].ud[0] = 0x1dc1b00;
            r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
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
                r[3].ud[0] = sx(r[18].uw[0] << 2);
                r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
                r[3].ud[0] = sx(word(call, r[3].uw[0]));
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
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpWord(call, -0x7cf8);
                f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1dbfb80)) // fptosi
                    return;
            L1dbfb80:
                r[4].ud[0] = sx(r[2].uw[0] + 0xa);
                r[2].ud[0] = sx(r[21].uw[0] + r[4].uw[0]);
                r[3].ud[0] = 0xffff;
                r[2].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    half(call, r[20].uw[0] + 0x4346) = static_cast<uint16_t>(r[3].uw[0]);
                }
                else
                {
                    r[2].ud[0] = half(call, r[20].uw[0] + 0x4346);
                    r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                    half(call, r[20].uw[0] + 0x4346) = static_cast<uint16_t>(r[2].uw[0]);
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
                f[0] = r[2].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpWord(call, -0x7ba0);
                f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1dbfc24)) // fptosi
                    return;
            L1dbfc24:
                if (sd(r[2].ud[0]) <= 0)
                {
                    r[2] = {};
                }
                half(call, r[22].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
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
