// The marks a hit leaves in the dungeon: CHitMark (the flash where a blow lands), CHitPointMark (its sprite) and
// CHitValue (the damage number that rises and fades), each stepped a frame and drawn as 3D sprites.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // int CHitMark::Step(): the hit flash's frame (its size and fade).
    DC_ROUTINE(0x1b3490, "Step__8CHitMarkFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b34b0: goto L1b34b0;
        case 0x1b34c8: goto L1b34c8;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = sx(r[16].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x1b34b0)) // sceVu0CopyVector
            return;
    L1b34b0:
        r[3].ud[0] = sx(DC_FIELD(CHitMark, sparkCount, call.ram, r[16].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4] = {};
            goto L1b3598;
            for (;;)
            {
            L1b34c8:
                r[6].ud[0] = sx(r[4].uw[0] << 2);
                r[3].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
                r[7].ud[0] = sx(r[3].uw[0] + 0x5d4);
                r[3].ud[0] = sx(DC_ELEMENT(CHitMark, sparkOn, call.ram, r[3].uw[0] + 0x5d4));
                if (r[3].ud[0] != 0)
                {
                    r[3].ud[0] = sx((r[4].uw[0] << 4) + r[16].uw[0]);
                    DC_MEMBER(FVector, x, call.ram, r[3].uw[0] + 0xb0) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, r[3].uw[0] + 0xb0), DC_MEMBER(FVector, x, call.ram, r[3].uw[0] + 0x2b0));
                    r[5].ud[0] = sx(r[3].uw[0] + 0x2b4);
                    DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0xb4) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0xb4), DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0x2b4));
                    DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0xb8) = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0xb8), DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x2b8));
                    f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0x2b4), DC_FIELD(CHitMark, fallAccel, call.ram, r[16].uw[0]));
                    DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0x2b4) = f[0];
                    f[1] = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24), DC_MEMBER(FVector, y, call.ram, r[3].uw[0] + 0xb4));
                    f[0] = DC_FIELD(CHitMark, floorY, call.ram, r[16].uw[0]);
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1b355c;
                    }
                    f[1] = DC_MEMBER(FVector, y, call.ram, r[5].uw[0]);
                    f[0] = bozo::fmul(call.ctx, f[1], gpWord(call, -0x7f04));
                    DC_MEMBER(FVector, y, call.ram, r[5].uw[0]) = f[0];
                L1b355c:
                    r[3].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
                    f[1] = bozo::fsub(call.ctx, DC_ELEMENT(CHitMark, sparkLife, call.ram, r[3].uw[0] + 0x4b0), DC_FIELD(CHitMark, fadeStep, call.ram, r[16].uw[0]));
                    DC_ELEMENT(CHitMark, sparkLife, call.ram, r[3].uw[0] + 0x4b0) = f[1];
                    f[0] = gpWord(call, -0x7f80);
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1b3594;
                    }
                    DC_ELEMENT(CHitMark, sparkOn, call.ram, r[7].uw[0]) = 0;
                    r[3].ud[0] = sx(DC_FIELD(CHitMark, sparkCount, call.ram, r[16].uw[0]) - 0x1);
                    DC_FIELD(CHitMark, sparkCount, call.ram, r[16].uw[0]) = r[3].uw[0];
                }
            L1b3594:
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1b3598:
                r[3].ud[0] = sd(r[4].ud[0]) < sd(sx(DC_FIELD(CHitMark, sparkCount, call.ram, r[16].uw[0]))) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1b34c8))
                    return;
            }
            f[1] = DC_FIELD(CHitMark, spread, call.ram, r[16].uw[0]);
            f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7f00));
            DC_FIELD(CHitMark, spread, call.ram, r[16].uw[0]) = f[0];
        }
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1b3490, 0x1b34b0, 0x1b34c8);

    // void CHitPointMark::Draw(): the hit point's sprite drawn (set3DSprite, MGRotTransPers3DSprite).
    DC_ROUTINE(0x1b3610, "Draw__13CHitPointMarkFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b3654: goto L1b3654;
        case 0x1b36d0: goto L1b36d0;
        case 0x1b36f8: goto L1b36f8;
        default: break;
        }
        call.open(0x70, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CHitPointMark, shown, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            f[13] = 0x40200000;
            r[2].ud[0] = 0x40a00000;
            f[12] = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[6] = r[16];
            r[7] = {};
            if (call.callGuest(8, 0x12e740, 0x1b3654)) // MGRotTransPers3DSprite
                return;
        L1b3654:
            r[4].ud[0] = 1;
            if (r[2].ud[0] == r[4].ud[0])
            {
                r[3].ud[0] = sx(DC_FIELD(CHitPointMark, blink, call.ram, r[16].uw[0]));
                if (r[3].ud[0] == r[4].ud[0])
                {
                    DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x30) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x50);
                    DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x34) = DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x24);
                    DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x38) = DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x28);
                    DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x40) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x20);
                    DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x44) = DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x54);
                    DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x48) = DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x58);
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = 0;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = 0x20;
                    r[2].ud[0] = 0x30;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[2].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[2].uw[0];
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29b6f8;
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1312d0, 0x1b36d0)) // CTextureManager::GetTexture
                        return;
                L1b36d0:
                    r[4].ud[0] = 0;
                    r[5] = r[2];
                    r[6].ud[0] = sx(call.sp() + 0x60);
                    r[7].ud[0] = sx(call.sp() + 0x20);
                    r[8].ud[0] = sx(call.sp() + 0x30);
                    r[9].ud[0] = sx(call.sp() + 0x40);
                    r[10].ud[0] = sx(call.sp() + 0x50);
                    r[11].ud[0] = 0x80;
                    if (call.callGuest(8, 0x15d470, 0x1b36f8)) // set3DSprite
                        return;
                }
            }
        }
    L1b36f8:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1b3610, 0x1b3654, 0x1b36d0, 0x1b36f8);

    // int CHitValue::Step(): the damage number's frame (its rise, its fade).
    DC_ROUTINE(0x1b6850, "Step__9CHitValueFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x1b68b8: goto L1b68b8;
        default: break;
        }
        r[3].ud[0] = sx(DC_FIELD(CHitValue, active, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[5].ud[0] = sx(DC_FIELD(CHitValue, digit0, call.ram, r[4].uw[0]));
            r[3].ud[0] = sx(0xfffffffe);
            if (r[5].ud[0] == r[3].ud[0])
            {
                f[1] = bozo::fadd(call.ctx, DC_FIELD(CHitValue, digitRise0, call.ram, r[4].uw[0]), gpWord(call, -0x7a50));
                DC_FIELD(CHitValue, digitRise0, call.ram, r[4].uw[0]) = f[1];
                f[0] = gpWord(call, -0x7bbc);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1b6958;
                }
                DC_FIELD(CHitValue, digitRise0, call.ram, r[4].uw[0]) = f[0];
                f[1] = DC_FIELD(CHitValue, alphaStep, call.ram, r[4].uw[0]);
                f[0] = bozo::fmul(call.ctx, f[1], gpWord(call, -0x7a4c));
                DC_FIELD(CHitValue, alphaStep, call.ram, r[4].uw[0]) = f[0];
            }
            else
            {
                r[7] = {};
                goto L1b694c;
                for (;;)
                {
                L1b68b8:
                    r[6].ud[0] = sx((r[7].uw[0] << 2) + r[4].uw[0]);
                    r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x28));
                    r[5].ud[0] = sx(0xffffffff);
                    if (r[3].ud[0] != r[5].ud[0])
                    {
                        f[1] = bozo::fadd(call.ctx, 0x41a00000u, bozo::fmul(call.ctx, 0x40a00000u, bozo::ps2f::fromInt(r[7].uw[0])));
                        r[3].ud[0] = sx(r[6].uw[0] + 0x14);
                        f[1] = bozo::fadd(call.ctx, word(call, r[6].uw[0] + 0x14), bozo::fdiv(call.ctx, gpWord(call, -0x7bbc), f[1]));
                        word(call, r[6].uw[0] + 0x14) = f[1];
                        f[0] = gpWord(call, -0x7bbc);
                        {
                            const bool c = bozo::ps2f::lt(f[1], f[0]);
                            call.leaveCondition(c);
                            if (c)
                                goto L1b6948;
                        }
                        word(call, r[3].uw[0]) = f[0];
                        r[3].ud[0] = sx(DC_FIELD(CHitValue, fadeDigit, call.ram, r[4].uw[0]));
                        if (r[7].ud[0] == r[3].ud[0])
                        {
                            f[1] = DC_FIELD(CHitValue, alphaStep, call.ram, r[4].uw[0]);
                            f[0] = bozo::fmul(call.ctx, f[1], gpWord(call, -0x7a4c));
                            DC_FIELD(CHitValue, alphaStep, call.ram, r[4].uw[0]) = f[0];
                            DC_FIELD(CHitValue, fadeDigit, call.ram, r[4].uw[0]) = r[5].uw[0];
                        }
                    }
                L1b6948:
                    r[7].ud[0] = sx(r[7].uw[0] + 0x1);
                L1b694c:
                    r[3].ud[0] = sd(r[7].ud[0]) < 5 ? 1 : 0;
                    if (r[3].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1b68b8))
                        return;
                }
            }
        L1b6958:
            f[1] = DC_FIELD(CHitValue, alphaStep, call.ram, r[4].uw[0]);
            f[0] = 0;
            {
                const bool c = bozo::ps2f::le(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1b69a0;
            }
            f[1] = bozo::fadd(call.ctx, DC_FIELD(CHitValue, alpha, call.ram, r[4].uw[0]), f[1]);
            DC_FIELD(CHitValue, alpha, call.ram, r[4].uw[0]) = f[1];
            r[3].ud[0] = 0x43000000;
            f[0] = r[3].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1b69a0;
            }
            DC_FIELD(CHitValue, alpha, call.ram, r[4].uw[0]) = r[3].uw[0];
        L1b69a0:
            f[2] = DC_FIELD(CHitValue, alphaStep, call.ram, r[4].uw[0]);
            f[1] = 0;
            {
                const bool c = bozo::ps2f::lt(f[2], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1b69e0;
            }
            f[0] = bozo::fadd(call.ctx, DC_FIELD(CHitValue, alpha, call.ram, r[4].uw[0]), f[2]);
            DC_FIELD(CHitValue, alpha, call.ram, r[4].uw[0]) = f[0];
            {
                const bool c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                    goto L1b69e0;
            }
            DC_FIELD(CHitValue, alpha, call.ram, r[4].uw[0]) = 0;
            DC_FIELD(CHitValue, active, call.ram, r[4].uw[0]) = 0;
        }
    L1b69e0:
        return;
    }
    DC_RESUMES(0x1b6850, 0x1b68b8);

    // CHealEffect::Step(): it calls sinf, rand, sceVu0UnitMatrix, sceVu0RotMatrixY, sceVu0ApplyMatrix,
    // sceVu0CopyVector, printf.
    DC_ROUTINE(0x1b2b00, "Step__11CHealEffectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1b2b84: goto L1b2b84;
        case 0x1b2c4c: goto L1b2c4c;
        case 0x1b2ca0: goto L1b2ca0;
        case 0x1b2cb4: goto L1b2cb4;
        case 0x1b2cc8: goto L1b2cc8;
        case 0x1b2cdc: goto L1b2cdc;
        case 0x1b2d08: goto L1b2d08;
        case 0x1b2b58: goto L1b2b58;
        default: break;
        }
        call.open(0x110, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CHealEffect, active, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = 0x270000;
            r[3].ud[0] = 0x26b0c0;
            r[4].ud[0] = sx(call.sp() + 0x80);
            lq(call.ram, r[3].uw[0], &r[3]);
            sq(call.ram, r[4].uw[0], &r[3]);
            r[16] = {};
            r[17] = {};
            goto L1b2d0c;
            for (;;)
            {
            L1b2b58:
                r[18].ud[0] = sx(r[17].uw[0] << 2);
                r[3].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                r[19].ud[0] = sx(r[3].uw[0] + 0x410);
                f[12] = DC_ELEMENT(CHealEffect, phases, call.ram, r[3].uw[0] + 0x410);
                f[0] = gpWord(call, -0x7f50);
                {
                    const bool c = bozo::ps2f::lt(f[12], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1b2ce4;
                }
                if (call.callGuest(8, 0x11d8a0, 0x1b2b84)) // sinf
                    return;
            L1b2b84:
                f[20] = f[0];
                DC_ELEMENT(CHealEffect, phases, call.ram, r[19].uw[0]) = bozo::fadd(call.ctx, DC_ELEMENT(CHealEffect, phases, call.ram, r[19].uw[0]), gpWord(call, -0x7a64));
                f[1] = bozo::fsub(call.ctx, bozo::fmul(call.ctx, 0x43000000u, f[20]), 0x42000000u);
                r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] + 0x390);
                DC_ELEMENT(CHealEffect, alphas, call.ram, r[2].uw[0] + 0x390) = f[1];
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1b2be0;
                }
                DC_ELEMENT(CHealEffect, alphas, call.ram, r[3].uw[0]) = 0;
            L1b2be0:
                r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                r[19].ud[0] = sx(r[2].uw[0] + 0x210);
                f[1] = bozo::fadd(call.ctx, DC_ELEMENT(CHealEffect, angles, call.ram, r[2].uw[0] + 0x210), DC_ELEMENT(CHealEffect, spins, call.ram, r[2].uw[0] + 0x290));
                DC_ELEMENT(CHealEffect, angles, call.ram, r[2].uw[0] + 0x210) = f[1];
                f[0] = gpWord(call, -0x7f50);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1b2c1c;
                }
                f[1] = DC_ELEMENT(CHealEffect, angles, call.ram, r[19].uw[0]);
                f[0] = bozo::fsub(call.ctx, f[1], gpWord(call, -0x7a80));
                DC_ELEMENT(CHealEffect, angles, call.ram, r[19].uw[0]) = f[0];
            L1b2c1c:
                f[1] = DC_ELEMENT(CHealEffect, angles, call.ram, r[19].uw[0]);
                f[0] = gpWord(call, -0x7a38);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1b2c40;
                }
                f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7a34));
                DC_ELEMENT(CHealEffect, angles, call.ram, r[19].uw[0]) = f[0];
            L1b2c40:
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80) = 0;
                if (call.callGuest(8, 0x1046f8, 0x1b2c4c)) // rand
                    return;
            L1b2c4c:
                f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7d70), bozo::ps2f::fromInt(r[2].uw[0]));
                f[1] = bozo::fdiv(call.ctx, f[1], 0x4f000000u);
                r[20].ud[0] = sx(r[17].uw[0] << 4);
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, (r[20].uw[0] + r[21].uw[0]) + 0x14), f[1]);
                r[2].ud[0] = sx(r[18].uw[0] + r[21].uw[0]);
                f[0] = bozo::fmul(call.ctx, f[20], DC_ELEMENT(CHealEffect, radii, call.ram, r[2].uw[0] + 0x310));
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x88) = f[0];
                r[4].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x1218a8, 0x1b2ca0)) // sceVu0UnitMatrix
                    return;
            L1b2ca0:
                r[4].ud[0] = sx(call.sp() + 0xd0);
                r[5].ud[0] = sx(call.sp() + 0x90);
                f[12] = DC_ELEMENT(CHealEffect, angles, call.ram, r[19].uw[0]);
                if (call.callGuest(8, 0x121a98, 0x1b2cb4)) // sceVu0RotMatrixY
                    return;
            L1b2cb4:
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5].ud[0] = sx(call.sp() + 0xd0);
                r[6] = r[4];
                if (call.callGuest(8, 0x121588, 0x1b2cc8)) // sceVu0ApplyMatrix
                    return;
            L1b2cc8:
                r[2].ud[0] = sx(r[21].uw[0] + r[20].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x10);
                r[5].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x121830, 0x1b2cdc)) // sceVu0CopyVector
                    return;
            L1b2cdc:
                goto L1b2d08;
            L1b2ce4:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                r[3].ud[0] = 0x20;
                if (r[16].ud[0] == r[3].ud[0])
                {
                    DC_FIELD(CHealEffect, active, call.ram, r[21].uw[0]) = 0;
                    r[2].ud[0] = 0x2a0000;
                    r[4].ud[0] = 0x29b6f0;
                    if (call.callGuest(8, 0x104698, 0x1b2d08)) // printf
                        return;
                }
            L1b2d08:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1b2d0c:
                r[3].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1b2b58))
                    return;
            }
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x110, saves);
    }
    DC_RESUMES(0x1b2b00, 0x1b2b84, 0x1b2c4c, 0x1b2ca0, 0x1b2cb4, 0x1b2cc8, 0x1b2cdc, 0x1b2d08, 0x1b2b58);

    // CHealEffect::Draw(): it calls CTextureManager::GetTexture, sceVu0CopyVector, fptosi, BtSet3DCellModel.
    DC_ROUTINE(0x1b2d50, "Draw__11CHealEffectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1b2da8: goto L1b2da8;
        case 0x1b2dc0: goto L1b2dc0;
        case 0x1b2e30: goto L1b2e30;
        case 0x1b2e5c: goto L1b2e5c;
        case 0x1b2dcc: goto L1b2dcc;
        default: break;
        }
        call.open(0x70, saves);
        r[19] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CHealEffect, active, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x26b0d0;
            r[3].ud[0] = sx(call.sp() + 0x60);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b6f8;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1b2da8)) // CTextureManager::GetTexture
                return;
        L1b2da8:
            r[16] = r[2];
            r[4] = r[19];
            r[2].ud[0] = 0x1ea0000;
            r[5].ud[0] = 0x1ea1d30;
            if (call.callGuest(8, 0x121830, 0x1b2dc0)) // sceVu0CopyVector
                return;
        L1b2dc0:
            r[17] = {};
            goto L1b2e60;
            for (;;)
            {
            L1b2dcc:
                r[18].ud[0] = sx(r[17].uw[0] << 2);
                r[3].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
                f[1] = DC_ELEMENT(CHealEffect, phases, call.ram, r[3].uw[0] + 0x410);
                f[0] = gpWord(call, -0x7f50);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L1b2e5c;
                }
                r[2].ud[0] = sx((r[17].uw[0] << 4) + r[19].uw[0]);
                f[0] = bozo::fadd(call.ctx, DC_FIELD(CHealEffect, posX, call.ram, r[19].uw[0]), DC_MEMBER(FVector, x, call.ram, r[2].uw[0] + 0x10));
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50) = f[0];
                f[0] = bozo::fadd(call.ctx, DC_FIELD(CHealEffect, posY, call.ram, r[19].uw[0]), DC_MEMBER(FVector, y, call.ram, r[2].uw[0] + 0x14));
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x54) = f[0];
                f[1] = DC_FIELD(CHealEffect, posZ, call.ram, r[19].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, r[2].uw[0] + 0x18));
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x58) = f[0];
                f[12] = DC_ELEMENT(CHealEffect, alphas, call.ram, r[3].uw[0] + 0x390);
                if (call.callGuest(8, 0x1110b0, 0x1b2e30)) // fptosi
                    return;
            L1b2e30:
                r[3].ud[0] = sx(r[18].uw[0] + r[19].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x50);
                r[5] = r[16];
                f[12] = DC_ELEMENT(CHealEffect, sizes, call.ram, r[3].uw[0] + 0x490);
                r[6].ud[0] = 0x10;
                r[7] = {};
                r[8].ud[0] = 0x20;
                r[9] = r[8];
                r[10] = r[2];
                if (call.callGuest(8, 0x1b27f0, 0x1b2e5c)) // BtSet3DCellModel
                    return;
            L1b2e5c:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1b2e60:
                r[3].ud[0] = sd(r[17].ud[0]) < 32 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1b2dcc))
                    return;
            }
        }
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1b2d50, 0x1b2da8, 0x1b2dc0, 0x1b2e30, 0x1b2e5c, 0x1b2dcc);

    // CHitMark::Set(float *, float *, int, float, float, float, float, int, float): it calls sceVu0Normalize, rand.
    DC_ROUTINE(0x1b2e90, "Set__8CHitMarkFPfPfiffffif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {20, 0x60}, {19, 0x50}, {18, 0x40},
                                                                    {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x1b2ef4: goto L1b2ef4;
        case 0x1b2f1c: goto L1b2f1c;
        case 0x1b2f60: goto L1b2f60;
        case 0x1b2fa0: goto L1b2fa0;
        case 0x1b2fdc: goto L1b2fdc;
        case 0x1b3024: goto L1b3024;
        case 0x1b3074: goto L1b3074;
        case 0x1b30c4: goto L1b30c4;
        case 0x1b3110: goto L1b3110;
        case 0x1b2f58: goto L1b2f58;
        default: break;
        }
        call.open(0x80, saves);
        DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10) = f[24];
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[20] = r[4];
        r[19] = r[6];
        r[16] = r[7];
        f[24] = f[12];
        f[23] = f[13];
        f[22] = f[14];
        f[21] = f[15];
        r[18] = r[8];
        f[20] = f[16];
        r[25].ud[0] = sx(word(call, DC_FIELD(CHitMark, vtable, call.ram, r[20].uw[0]) + 0x14));
        if (call.callGuest(8, r[25].uw[0], 0x1b2ef4))
            return;
    L1b2ef4:
        DC_FIELD(CHitMark, kind, call.ram, r[20].uw[0]) = r[16].uw[0];
        DC_FIELD(CHitMark, spread, call.ram, r[20].uw[0]) = f[24];
        DC_FIELD(CHitMark, fadeStep, call.ram, r[20].uw[0]) = f[23];
        DC_FIELD(CHitMark, fallAccel, call.ram, r[20].uw[0]) = f[22];
        DC_FIELD(CHitMark, speed, call.ram, r[20].uw[0]) = f[21];
        DC_FIELD(CHitMark, floorY, call.ram, r[20].uw[0]) = f[20];
        r[4] = r[19];
        r[5] = r[19];
        if (call.callGuest(8, 0x121648, 0x1b2f1c)) // sceVu0Normalize
            return;
    L1b2f1c:
        DC_FIELD(FVector, x, call.ram, r[19].uw[0]) = bozo::fmul(call.ctx, DC_FIELD(FVector, x, call.ram, r[19].uw[0]), DC_FIELD(CHitMark, speed, call.ram, r[20].uw[0]));
        f[0] = bozo::fmul(call.ctx, DC_FIELD(FVector, y, call.ram, r[19].uw[0]), DC_FIELD(CHitMark, speed, call.ram, r[20].uw[0]));
        DC_FIELD(FVector, y, call.ram, r[19].uw[0]) = f[0];
        f[1] = DC_FIELD(FVector, z, call.ram, r[19].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], DC_FIELD(CHitMark, speed, call.ram, r[20].uw[0]));
        DC_FIELD(FVector, z, call.ram, r[19].uw[0]) = f[0];
        r[16] = {};
        goto L1b3154;
        for (;;)
        {
        L1b2f58:
            if (call.callGuest(8, 0x1046f8, 0x1b2f60)) // rand
                return;
        L1b2f60:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fdiv(call.ctx, f[1], 0x4f000000u);
            f[0] = bozo::fsub(call.ctx, f[1], 0x3f000000u);
            r[17].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
            DC_MEMBER(FVector, x, call.ram, r[2].uw[0] + 0xb0) = f[0];
            if (call.callGuest(8, 0x1046f8, 0x1b2fa0)) // rand
                return;
        L1b2fa0:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fdiv(call.ctx, f[1], 0x4f000000u);
            f[0] = bozo::fsub(call.ctx, f[1], 0x3f000000u);
            r[2].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0] + 0xb4) = f[0];
            if (call.callGuest(8, 0x1046f8, 0x1b2fdc)) // rand
                return;
        L1b2fdc:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fdiv(call.ctx, f[1], 0x4f000000u);
            f[0] = bozo::fsub(call.ctx, f[1], 0x3f000000u);
            r[3].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
            DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0xb8) = f[0];
            r[2].ud[0] = 0x3f800000;
            DC_MEMBER(FVector, w, call.ram, r[3].uw[0] + 0xbc) = r[2].uw[0];
            f[20] = DC_FIELD(CHitMark, spread, call.ram, r[20].uw[0]);
            if (call.callGuest(8, 0x1046f8, 0x1b3024)) // rand
                return;
        L1b3024:
            f[1] = bozo::fmul(call.ctx, f[20], bozo::ps2f::fromInt(r[2].uw[0]));
            f[1] = bozo::fadd(call.ctx, DC_FIELD(FVector, x, call.ram, r[19].uw[0]), bozo::fdiv(call.ctx, f[1], 0x4f000000u));
            f[0] = bozo::fsub(call.ctx, f[1], bozo::fdiv(call.ctx, f[20], 0x40000000u));
            r[2].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
            DC_MEMBER(FVector, x, call.ram, r[2].uw[0] + 0x2b0) = f[0];
            f[20] = DC_FIELD(CHitMark, spread, call.ram, r[20].uw[0]);
            if (call.callGuest(8, 0x1046f8, 0x1b3074)) // rand
                return;
        L1b3074:
            f[1] = bozo::fmul(call.ctx, f[20], bozo::ps2f::fromInt(r[2].uw[0]));
            f[1] = bozo::fadd(call.ctx, DC_FIELD(FVector, x, call.ram, r[19].uw[0]), bozo::fdiv(call.ctx, f[1], 0x4f000000u));
            f[0] = bozo::fsub(call.ctx, f[1], bozo::fdiv(call.ctx, f[20], 0x40000000u));
            r[2].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0] + 0x2b4) = f[0];
            f[20] = DC_FIELD(CHitMark, spread, call.ram, r[20].uw[0]);
            if (call.callGuest(8, 0x1046f8, 0x1b30c4)) // rand
                return;
        L1b30c4:
            f[1] = bozo::fmul(call.ctx, f[20], bozo::ps2f::fromInt(r[2].uw[0]));
            f[1] = bozo::fadd(call.ctx, DC_FIELD(FVector, x, call.ram, r[19].uw[0]), bozo::fdiv(call.ctx, f[1], 0x4f000000u));
            f[0] = bozo::fsub(call.ctx, f[1], bozo::fdiv(call.ctx, f[20], 0x40000000u));
            r[2].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
            DC_MEMBER(FVector, z, call.ram, r[2].uw[0] + 0x2b8) = f[0];
            if (call.callGuest(8, 0x1046f8, 0x1b3110)) // rand
                return;
        L1b3110:
            f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, gpWord(call, -0x7cf8), bozo::ps2f::fromInt(r[2].uw[0])), 0x4f000000u);
            f[0] = bozo::fadd(call.ctx, gpWord(call, -0x7f80), f[1]);
            r[4].ud[0] = sx((r[16].uw[0] << 2) + r[20].uw[0]);
            DC_ELEMENT(CHitMark, sparkLife, call.ram, r[4].uw[0] + 0x4b0) = f[0];
            r[3].ud[0] = 1;
            DC_ELEMENT(CHitMark, sparkOn, call.ram, r[4].uw[0] + 0x5d4) = r[3].uw[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1b3154:
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b2f58))
                return;
        }
        r[3].ud[0] = 0x20;
        DC_FIELD(CHitMark, sparkCount, call.ram, r[20].uw[0]) = r[3].uw[0];
        f[24] = DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10);
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1b2e90, 0x1b2ef4, 0x1b2f1c, 0x1b2f60, 0x1b2fa0, 0x1b2fdc, 0x1b3024, 0x1b3074, 0x1b30c4, 0x1b3110,
               0x1b2f58);

    // CHitMark::Draw(): it calls sceVu0CopyVector, CTextureManager::GetTexture, MGRotTransPers3DSprite, set3DSprite.
    DC_ROUTINE(0x1b31a0, "Draw__8CHitMarkFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b31d4: goto L1b31d4;
        case 0x1b31f0: goto L1b31f0;
        case 0x1b3280: goto L1b3280;
        case 0x1b3338: goto L1b3338;
        case 0x1b3380: goto L1b3380;
        case 0x1b33c8: goto L1b33c8;
        case 0x1b3410: goto L1b3410;
        case 0x1b345c: goto L1b345c;
        case 0x1b3200: goto L1b3200;
        default: break;
        }
        call.open(0xf0, saves);
        r[18] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CHitMark, sparkCount, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[5].ud[0] = sx(r[18].uw[0] + 0x10);
            if (call.callGuest(8, 0x121830, 0x1b31d4)) // sceVu0CopyVector
                return;
        L1b31d4:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29b6f8;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x1b31f0)) // CTextureManager::GetTexture
                return;
        L1b31f0:
            r[16] = r[2];
            r[17] = {};
            goto L1b3460;
            for (;;)
            {
            L1b3200:
                r[4].ud[0] = sx((r[17].uw[0] << 2) + r[18].uw[0]);
                r[3].ud[0] = sx(DC_ELEMENT(CHitMark, sparkOn, call.ram, r[4].uw[0] + 0x5d4));
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = sx((r[17].uw[0] << 4) + r[18].uw[0]);
                    DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80), DC_MEMBER(FVector, x, call.ram, r[2].uw[0] + 0xb0));
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84), DC_MEMBER(FVector, y, call.ram, r[2].uw[0] + 0xb4));
                    f[1] = DC_MEMBER(FVector, z, call.ram, r[2].uw[0] + 0xb8);
                    DC_MEMBER(FVector, z, call.ram, call.sp() + 0x98) = bozo::fadd(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0x88), f[1]);
                    DC_MEMBER(FVector, w, call.ram, call.sp() + 0x9c) = 0x3f800000;
                    f[12] = DC_ELEMENT(CHitMark, sparkLife, call.ram, r[4].uw[0] + 0x4b0);
                    r[2].ud[0] = 0x40000000;
                    f[0] = r[2].uw[0];
                    f[13] = bozo::fdiv(call.ctx, f[12], f[0]);
                    r[4].ud[0] = sx(call.sp() + 0x40);
                    r[5].ud[0] = sx(call.sp() + 0x70);
                    r[6].ud[0] = sx(call.sp() + 0x90);
                    r[7] = {};
                    if (call.callGuest(8, 0x12e740, 0x1b3280)) // MGRotTransPers3DSprite
                        return;
                L1b3280:
                    r[5].ud[0] = 1;
                    if (r[2].ud[0] == r[5].ud[0])
                    {
                        DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x50) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x70);
                        DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x54) = DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x44);
                        DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x58) = DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x48);
                        DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x60) = DC_MEMBER(IntVector, x, call.ram, call.sp() + 0x40);
                        DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x64) = DC_MEMBER(IntVector, y, call.ram, call.sp() + 0x74);
                        DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x68) = DC_MEMBER(IntVector, z, call.ram, call.sp() + 0x78);
                        r[4].ud[0] = sx(DC_FIELD(CHitMark, kind, call.ram, r[18].uw[0]));
                        r[3].ud[0] = 4;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 3;
                            if (r[4].ud[0] != r[3].ud[0])
                            {
                                r[3].ud[0] = 2;
                                if (r[4].ud[0] != r[3].ud[0])
                                {
                                    if (r[4].ud[0] != r[5].ud[0])
                                    {
                                        if (r[4].ud[0] != 0)
                                        {
                                            goto L1b345c;
                                        }
                                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = 0;
                                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = 0;
                                        r[2].ud[0] = 0x10;
                                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
                                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[2].uw[0];
                                        r[4].ud[0] = 0;
                                        r[5] = r[16];
                                        r[6].ud[0] = sx(call.sp() + 0xa0);
                                        r[7].ud[0] = sx(call.sp() + 0x40);
                                        r[8].ud[0] = sx(call.sp() + 0x50);
                                        r[9].ud[0] = sx(call.sp() + 0x60);
                                        r[10].ud[0] = sx(call.sp() + 0x70);
                                        r[11].ud[0] = 0x80;
                                        if (call.callGuest(8, 0x15d470, 0x1b3338)) // set3DSprite
                                            return;
                                    L1b3338:
                                        goto L1b345c;
                                    }
                                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = 0x30;
                                    r[2].ud[0] = 0x10;
                                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[2].uw[0];
                                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[2].uw[0];
                                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[2].uw[0];
                                    r[4].ud[0] = 0;
                                    r[5] = r[16];
                                    r[6].ud[0] = sx(call.sp() + 0xb0);
                                    r[7].ud[0] = sx(call.sp() + 0x40);
                                    r[8].ud[0] = sx(call.sp() + 0x50);
                                    r[9].ud[0] = sx(call.sp() + 0x60);
                                    r[10].ud[0] = sx(call.sp() + 0x70);
                                    r[11].ud[0] = 0x80;
                                    if (call.callGuest(8, 0x15d470, 0x1b3380)) // set3DSprite
                                        return;
                                L1b3380:
                                    goto L1b345c;
                                }
                                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0x40;
                                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = 0;
                                r[2].ud[0] = 0x10;
                                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[2].uw[0];
                                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
                                r[4].ud[0] = 0;
                                r[5] = r[16];
                                r[6].ud[0] = sx(call.sp() + 0xc0);
                                r[7].ud[0] = sx(call.sp() + 0x40);
                                r[8].ud[0] = sx(call.sp() + 0x50);
                                r[9].ud[0] = sx(call.sp() + 0x60);
                                r[10].ud[0] = sx(call.sp() + 0x70);
                                r[11].ud[0] = 0x80;
                                if (call.callGuest(8, 0x15d470, 0x1b33c8)) // set3DSprite
                                    return;
                            L1b33c8:
                                goto L1b345c;
                            }
                            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = 0x10;
                            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = 0;
                            r[2].ud[0] = 0x20;
                            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[2].uw[0];
                            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[2].uw[0];
                            r[4].ud[0] = 0;
                            r[5] = r[16];
                            r[6].ud[0] = sx(call.sp() + 0xd0);
                            r[7].ud[0] = sx(call.sp() + 0x40);
                            r[8].ud[0] = sx(call.sp() + 0x50);
                            r[9].ud[0] = sx(call.sp() + 0x60);
                            r[10].ud[0] = sx(call.sp() + 0x70);
                            r[11].ud[0] = 0x40;
                            if (call.callGuest(8, 0x15d470, 0x1b3410)) // set3DSprite
                                return;
                        L1b3410:
                            goto L1b345c;
                        }
                        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = 0x68;
                        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = 0x20;
                        r[2].ud[0] = 0x18;
                        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[2].uw[0];
                        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[2].uw[0];
                        r[4].ud[0] = 0;
                        r[5] = r[16];
                        r[6].ud[0] = sx(call.sp() + 0xe0);
                        r[7].ud[0] = sx(call.sp() + 0x40);
                        r[8].ud[0] = sx(call.sp() + 0x50);
                        r[9].ud[0] = sx(call.sp() + 0x60);
                        r[10].ud[0] = sx(call.sp() + 0x70);
                        r[11].ud[0] = 0x80;
                        if (call.callGuest(8, 0x15d470, 0x1b345c)) // set3DSprite
                            return;
                    }
                }
            L1b345c:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1b3460:
                r[3].ud[0] = sd(r[17].ud[0]) < sd(sx(DC_FIELD(CHitMark, sparkCount, call.ram, r[18].uw[0]))) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1b3200))
                    return;
            }
        }
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x1b31a0, 0x1b31d4, 0x1b31f0, 0x1b3280, 0x1b3338, 0x1b3380, 0x1b33c8, 0x1b3410, 0x1b345c, 0x1b3200);

    // CHitMark::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x1b35d0, "Initialize__8CHitMarkFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1b35dc: goto L1b35dc;
        default: break;
        }
        r[5] = {};
        goto L1b35ec;
        for (;;)
        {
        L1b35dc:
            r[3].ud[0] = sx((r[5].uw[0] << 2) + r[4].uw[0]);
            DC_ELEMENT(CHitMark, sparkOn, call.ram, r[3].uw[0] + 0x5d4) = 0;
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L1b35ec:
            r[3].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1b35dc))
                return;
        }
        r[3].ud[0] = 0x20;
        DC_FIELD(CHitMark, word5D0, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CHitMark, sparkCount, call.ram, r[4].uw[0]) = 0;
        return;
    }
    DC_RESUMES(0x1b35d0, 0x1b35dc);

    // GetWeaponElementAttr(int): a leaf (no calls).
    DC_ROUTINE(0x1b69f0, "GetWeaponElementAttr__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (sd(r[4].ud[0]) < 0)
            goto L1b6a04;
        r[1].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L1b6a04:
            r[4].ud[0] = 5;
        }
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = sx(0x26b1b0u + r[3].uw[0]);
        r[2].ud[0] = sx(DC_ELEMENT(WeaponElementAttrs, attrs, call.ram, r[2].uw[0]));
        return;
    }

    // CMotionModel::Step(): it calls SetMotionEX.
    DC_ROUTINE(0x1b6cd0, "Step__12CMotionModelFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1b6d28: goto L1b6d28;
        default: break;
        }
        call.open(0x10, saves);
        r[8] = r[4];
        DC_FIELD(CMotionModel, motionNow, call.ram, r[4].uw[0]) = DC_FIELD(CMotionModel, motionRequest, call.ram, r[4].uw[0]);
        r[3].ud[0] = sx(DC_FIELD(CMotionModel, motionNow, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(CMotionModel, motionLast, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[3].ud[0] = sx(DC_FIELD(CMotionModel, motionRequest, call.ram, r[8].uw[0]) << 4);
            r[2].ud[0] = sx(word(call, DC_FIELD(CMotionModel, motionInfo, call.ram, r[8].uw[0]) + r[3].uw[0]));
            DC_FIELD(CMotionModel, nextKey, call.ram, r[8].uw[0]) = r[2].uw[0];
        }
        r[4].ud[0] = sx(DC_FIELD(CMotionModel, frame, call.ram, r[8].uw[0]));
        r[5].ud[0] = sx(r[8].uw[0] + 0x10);
        r[6].ud[0] = sx(DC_FIELD(CMotionModel, motionInfo, call.ram, r[8].uw[0]));
        r[7].ud[0] = sx(r[8].uw[0] + 0x20);
        r[8].ud[0] = sx(DC_FIELD(CMotionModel, frameInfo, call.ram, r[8].uw[0]));
        if (call.callGuest(8, 0x148d00, 0x1b6d28)) // SetMotionEX
            return;
    L1b6d28:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1b6cd0, 0x1b6d28);

    // CMotionModel::Draw(): it calls MGDraw.
    DC_ROUTINE(0x1b6d40, "Draw__12CMotionModelFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1b6d5c: goto L1b6d5c;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(DC_FIELD(CMotionModel, frame, call.ram, r[4].uw[0]));
        if (r[4].ud[0] != 0)
        {
            if (call.callGuest(8, 0x12ed80, 0x1b6d5c)) // MGDraw
                return;
        }
    L1b6d5c:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1b6d40, 0x1b6d5c);

    // CMotionModel::LoadPack(unsigned int *, char *, CDataAlloc2<1> *, CDataAlloc2<1> *, MOTION_INFO *, int): it calls
    // strcpy, strcat, GetPackFile, printf, exit, LoadMDSFile, CreateAnimeDataEX, AnimeDataInit.
    DC_ROUTINE(0x1b6a30, "LoadPack__12CMotionModelFPUiPcP14CDataAlloc2<1>P14CDataAlloc2<1>P11MOTION_INFOi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b6a88: goto L1b6a88;
        case 0x1b6a98: goto L1b6a98;
        case 0x1b6aa8: goto L1b6aa8;
        case 0x1b6ab8: goto L1b6ab8;
        case 0x1b6acc: goto L1b6acc;
        case 0x1b6ae0: goto L1b6ae0;
        case 0x1b6af4: goto L1b6af4;
        case 0x1b6b08: goto L1b6b08;
        case 0x1b6b2c: goto L1b6b2c;
        case 0x1b6b4c: goto L1b6b4c;
        case 0x1b6b58: goto L1b6b58;
        case 0x1b6b74: goto L1b6b74;
        case 0x1b6b8c: goto L1b6b8c;
        case 0x1b6bd4: goto L1b6bd4;
        case 0x1b6bec: goto L1b6bec;
        case 0x1b6c04: goto L1b6c04;
        case 0x1b6c54: goto L1b6c54;
        case 0x1b6c74: goto L1b6c74;
        default: break;
        }
        call.open(0x1e0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[16] = r[6];
        r[20] = r[7];
        r[30] = r[8];
        r[19] = r[9];
        r[18] = r[10];
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5] = r[16];
        if (call.callGuest(8, 0x105568, 0x1b6a88)) // strcpy
            return;
    L1b6a88:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5] = r[16];
        if (call.callGuest(8, 0x105568, 0x1b6a98)) // strcpy
            return;
    L1b6a98:
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[5] = r[16];
        if (call.callGuest(8, 0x105568, 0x1b6aa8)) // strcpy
            return;
    L1b6aa8:
        r[4].ud[0] = sx(call.sp() + 0x190);
        r[5] = r[16];
        if (call.callGuest(8, 0x105568, 0x1b6ab8)) // strcpy
            return;
    L1b6ab8:
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29bb38;
        if (call.callGuest(8, 0x1052f0, 0x1b6acc)) // strcat
            return;
    L1b6acc:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29bb40;
        if (call.callGuest(8, 0x1052f0, 0x1b6ae0)) // strcat
            return;
    L1b6ae0:
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29bb48;
        if (call.callGuest(8, 0x1052f0, 0x1b6af4)) // strcat
            return;
    L1b6af4:
        r[4].ud[0] = sx(call.sp() + 0x190);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29bb50;
        if (call.callGuest(8, 0x1052f0, 0x1b6b08)) // strcat
            return;
    L1b6b08:
        r[17] = {};
        if (r[18].ud[0] != 0)
        {
            r[17].ud[0] = 6;
        }
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0x1dc);
        if (call.callGuest(8, 0x13f720, 0x1b6b2c)) // GetPackFile
            return;
    L1b6b2c:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29bb60;
            r[5].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x104698, 0x1b6b4c)) // printf
                return;
        L1b6b4c:
            r[4].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x101770, 0x1b6b58)) // exit
                return;
        }
    L1b6b58:
        r[4] = r[16];
        r[5] = r[20];
        r[6] = r[17];
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1b6b74)) // LoadMDSFile
            return;
    L1b6b74:
        DC_FIELD(CMotionModel, frame, call.ram, r[22].uw[0]) = r[2].uw[0];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29bb78;
        r[5].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x104698, 0x1b6b8c)) // printf
            return;
    L1b6b8c:
        DC_MEMBER(MotionFileInfo, motName, call.ram, call.sp() + 0xac) = call.sp() + 0x150;
        r[5].ud[0] = sx(call.sp() + 0x110);
        DC_MEMBER(MotionFileInfo, bbpName, call.ram, call.sp() + 0xa0) = r[5].uw[0];
        r[3].ud[0] = sx(call.sp() + 0x190);
        r[2].ud[0] = sx(call.sp() + 0xb8);
        DC_MEMBER(MotionFileInfo, wgtName, call.ram, r[2].uw[0]) = r[3].uw[0];
        r[23].ud[0] = sx(call.sp() + 0xa8);
        DC_MEMBER(MotionFileInfo, bbpSize, call.ram, r[23].uw[0]) = 0;
        r[16].ud[0] = sx(call.sp() + 0xb4);
        word(call, r[16].uw[0]) = 0;
        r[17].ud[0] = sx(call.sp() + 0xc0);
        word(call, r[17].uw[0]) = 0;
        r[4] = r[21];
        r[6] = r[23];
        if (call.callGuest(8, 0x13f720, 0x1b6bd4)) // GetPackFile
            return;
    L1b6bd4:
        DC_MEMBER(MotionFileInfo, bbpData, call.ram, call.sp() + 0xa4) = r[2].uw[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0x150);
        r[6] = r[16];
        if (call.callGuest(8, 0x13f720, 0x1b6bec)) // GetPackFile
            return;
    L1b6bec:
        DC_MEMBER(MotionFileInfo, motData, call.ram, call.sp() + 0xb0) = r[2].uw[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0x190);
        r[6] = r[17];
        if (call.callGuest(8, 0x13f720, 0x1b6c04)) // GetPackFile
            return;
    L1b6c04:
        DC_MEMBER(MotionFileInfo, wgtData, call.ram, call.sp() + 0xbc) = r[2].uw[0];
        r[2].ud[0] = sx(DC_MEMBER(MotionFileInfo, bbpSize, call.ram, r[23].uw[0]));
        if (r[2].ud[0] == 0)
        {
            DC_MEMBER(MotionFileInfo, bbpName, call.ram, call.sp() + 0xa0) = 0;
        }
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(call.sp() + 0xac);
            DC_MEMBER(MotionFileInfo, motName, call.ram, r[2].uw[0]) = 0;
        }
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(call.sp() + 0xb8);
            DC_MEMBER(MotionFileInfo, wgtName, call.ram, r[2].uw[0]) = 0;
        }
        r[4].ud[0] = sx(r[22].uw[0] + 0x10);
        r[5] = r[30];
        r[6].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x149090, 0x1b6c54)) // CreateAnimeDataEX
            return;
    L1b6c54:
        if (r[18].ud[0] != 0)
        {
            r[4].ud[0] = sx(DC_FIELD(CMotionModel, frame, call.ram, r[22].uw[0]));
            r[5].ud[0] = sx(r[22].uw[0] + 0x10);
            r[6] = r[20];
            r[7].ud[0] = sx(r[22].uw[0] + 0x70);
            if (call.callGuest(8, 0x149300, 0x1b6c74)) // AnimeDataInit
                return;
        }
    L1b6c74:
        DC_FIELD(CMotionModel, motionInfo, call.ram, r[22].uw[0]) = r[19].uw[0];
        f[0] = bozo::ps2f::fromInt(DC_FIELD(MotionInfo, startFrame, call.ram, r[19].uw[0]));
        DC_FIELD(CMotionModel, motionTime, call.ram, r[22].uw[0]) = f[0];
        r[3].ud[0] = 0x3f800000;
        DC_FIELD(CMotionModel, blendStep, call.ram, r[22].uw[0]) = r[3].uw[0];
        DC_FIELD(CMotionModel, motionNow, call.ram, r[22].uw[0]) = 0;
        DC_FIELD(CMotionModel, motionLast, call.ram, r[22].uw[0]) = 0;
        DC_FIELD(CMotionModel, blending, call.ram, r[22].uw[0]) = 0;
        DC_FIELD(CMotionModel, motionRequest, call.ram, r[22].uw[0]) = 0;
        call.close(0x1e0, saves);
    }
    DC_RESUMES(0x1b6a30, 0x1b6a88, 0x1b6a98, 0x1b6aa8, 0x1b6ab8, 0x1b6acc, 0x1b6ae0, 0x1b6af4, 0x1b6b08, 0x1b6b2c,
               0x1b6b4c, 0x1b6b58, 0x1b6b74, 0x1b6b8c, 0x1b6bd4, 0x1b6bec, 0x1b6c04, 0x1b6c54, 0x1b6c74);

    // LoadMDSFilePack(unsigned int *, char *, CDataAlloc2<1> *): it calls GetPackFile, printf, exit, LoadMDSFile.
    DC_ROUTINE(0x1b6d70, "LoadMDSFilePack__FPUiPcP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b6d98: goto L1b6d98;
        case 0x1b6db8: goto L1b6db8;
        case 0x1b6dc4: goto L1b6dc4;
        case 0x1b6de0: goto L1b6de0;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[17] = r[6];
        r[6].ud[0] = sx(call.sp() + 0x4c);
        if (call.callGuest(8, 0x13f720, 0x1b6d98)) // GetPackFile
            return;
    L1b6d98:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29bb90;
            r[5] = r[18];
            if (call.callGuest(8, 0x104698, 0x1b6db8)) // printf
                return;
        L1b6db8:
            r[4].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x101770, 0x1b6dc4)) // exit
                return;
        }
    L1b6dc4:
        r[4] = r[16];
        r[5] = r[17];
        r[6] = {};
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1b6de0)) // LoadMDSFile
            return;
    L1b6de0:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1b6d70, 0x1b6d98, 0x1b6db8, 0x1b6dc4, 0x1b6de0);
}
