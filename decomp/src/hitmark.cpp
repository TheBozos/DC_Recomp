// The marks a hit leaves in the dungeon: CHitMark (the flash where a blow lands), CHitPointMark (its sprite) and
// CHitValue (the damage number that rises and fades), each stepped a frame and drawn as 3D sprites.
#include "dc/decomp/routine.h"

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
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x654));
        if (r[3].ud[0] == 0)
            goto L1b35b8;
        r[4] = {};
        goto L1b3598;
    L1b34c8:
        r[6].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
        r[7].ud[0] = sx(r[3].uw[0] + 0x5d4);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x5d4));
        if (r[3].ud[0] == 0)
            goto L1b3594;
        r[3].ud[0] = sx(r[4].uw[0] << 4);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        f[1] = word(call, r[3].uw[0] + 0x2b0);
        f[0] = word(call, r[3].uw[0] + 0xb0);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0xb0) = f[0];
        r[5].ud[0] = sx(r[3].uw[0] + 0x2b4);
        f[1] = word(call, r[3].uw[0] + 0x2b4);
        f[0] = word(call, r[3].uw[0] + 0xb4);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0xb4) = f[0];
        f[1] = word(call, r[3].uw[0] + 0x2b8);
        f[0] = word(call, r[3].uw[0] + 0xb8);
        f[0] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0xb8) = f[0];
        f[1] = word(call, r[16].uw[0] + 0x5c8);
        f[0] = word(call, r[3].uw[0] + 0x2b4);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0x2b4) = f[0];
        f[1] = word(call, call.sp() + 0x24);
        f[0] = word(call, r[3].uw[0] + 0xb4);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        f[0] = word(call, r[16].uw[0] + 0x65c);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1b355c;
        }
        f[1] = word(call, r[5].uw[0]);
        f[0] = gpWord(call, -0x7f04);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, r[5].uw[0]) = f[0];
    L1b355c:
        f[1] = word(call, r[16].uw[0] + 0x5c0);
        r[3].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
        f[0] = word(call, r[3].uw[0] + 0x4b0);
        f[1] = bozo::fsub(call.ctx, f[0], f[1]);
        word(call, r[3].uw[0] + 0x4b0) = f[1];
        f[0] = gpWord(call, -0x7f80);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1b3594;
        }
        word(call, r[7].uw[0]) = 0;
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x654));
        r[3].ud[0] = sx(r[3].uw[0] - 0x1);
        word(call, r[16].uw[0] + 0x654) = r[3].uw[0];
    L1b3594:
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1b3598:
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x654));
        r[3].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b34c8))
                return;
            goto L1b34c8;
        }
        f[1] = word(call, r[16].uw[0] + 0x5c4);
        f[0] = gpWord(call, -0x7f00);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[16].uw[0] + 0x5c4) = f[0];
    L1b35b8:
        goto out;
    out:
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
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x18));
        if (r[3].ud[0] == 0)
            goto L1b36f8;
        r[2].ud[0] = 0x40200000;
        f[13] = r[2].uw[0];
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
        if (r[2].ud[0] != r[4].ud[0])
            goto L1b36f8;
        r[3].ud[0] = sx(word(call, r[16].uw[0] + 0x14));
        if (r[3].ud[0] != r[4].ud[0])
            goto L1b36f8;
        r[2].ud[0] = sx(word(call, call.sp() + 0x50));
        word(call, call.sp() + 0x30) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x24));
        word(call, call.sp() + 0x34) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x28));
        word(call, call.sp() + 0x38) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x20));
        word(call, call.sp() + 0x40) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x54));
        word(call, call.sp() + 0x44) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x58));
        word(call, call.sp() + 0x48) = r[2].uw[0];
        word(call, call.sp() + 0x60) = 0;
        r[2].ud[0] = 0x20;
        word(call, call.sp() + 0x64) = r[2].uw[0];
        r[2].ud[0] = 0x30;
        word(call, call.sp() + 0x68) = r[2].uw[0];
        word(call, call.sp() + 0x6c) = r[2].uw[0];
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
    L1b36f8:
        goto out;
    out:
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
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x5c));
        if (r[3].ud[0] == 0)
            goto L1b69e0;
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 0x28));
        r[3].ud[0] = sx(0xfffffffe);
        if (r[5].ud[0] != r[3].ud[0])
            goto L1b68ac;
        f[1] = word(call, r[4].uw[0] + 0x14);
        f[0] = gpWord(call, -0x7a50);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[4].uw[0] + 0x14) = f[1];
        f[0] = gpWord(call, -0x7bbc);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1b6958;
        }
        word(call, r[4].uw[0] + 0x14) = f[0];
        f[1] = word(call, r[4].uw[0] + 0x40);
        f[0] = gpWord(call, -0x7a4c);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, r[4].uw[0] + 0x40) = f[0];
        goto L1b6958;
    L1b68ac:
        r[7] = {};
        goto L1b694c;
    L1b68b8:
        r[3].ud[0] = sx(r[7].uw[0] << 2);
        r[6].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[6].uw[0] + 0x28));
        r[5].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[5].ud[0])
            goto L1b6948;
        r[3].ud[0] = 0x40a00000;
        f[1] = r[3].uw[0];
        f[0] = r[7].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x41a00000;
        f[0] = r[3].uw[0];
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        f[0] = gpWord(call, -0x7bbc);
        f[1] = bozo::fdiv(call.ctx, f[0], f[1]);
        r[3].ud[0] = sx(r[6].uw[0] + 0x14);
        f[0] = word(call, r[6].uw[0] + 0x14);
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[6].uw[0] + 0x14) = f[1];
        f[0] = gpWord(call, -0x7bbc);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1b6948;
        }
        word(call, r[3].uw[0]) = f[0];
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x44));
        if (r[7].ud[0] != r[3].ud[0])
            goto L1b6948;
        f[1] = word(call, r[4].uw[0] + 0x40);
        f[0] = gpWord(call, -0x7a4c);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        word(call, r[4].uw[0] + 0x40) = f[0];
        word(call, r[4].uw[0] + 0x44) = r[5].uw[0];
    L1b6948:
        r[7].ud[0] = sx(r[7].uw[0] + 0x1);
    L1b694c:
        r[3].ud[0] = sd(r[7].ud[0]) < 5 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1b68b8))
                return;
            goto L1b68b8;
        }
    L1b6958:
        f[1] = word(call, r[4].uw[0] + 0x40);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1b69a0;
        }
        f[0] = word(call, r[4].uw[0] + 0x3c);
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        word(call, r[4].uw[0] + 0x3c) = f[1];
        r[3].ud[0] = 0x43000000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1b69a0;
        }
        word(call, r[4].uw[0] + 0x3c) = r[3].uw[0];
    L1b69a0:
        f[2] = word(call, r[4].uw[0] + 0x40);
        f[1] = 0;
        {
            const bool c = bozo::ps2f::lt(f[2], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1b69e0;
        }
        f[0] = word(call, r[4].uw[0] + 0x3c);
        f[0] = bozo::fadd(call.ctx, f[0], f[2]);
        word(call, r[4].uw[0] + 0x3c) = f[0];
        {
            const bool c = bozo::ps2f::le(f[0], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto L1b69e0;
        }
        word(call, r[4].uw[0] + 0x3c) = 0;
        word(call, r[4].uw[0] + 0x5c) = 0;
    L1b69e0:
        return;
    }
    DC_RESUMES(0x1b6850, 0x1b68b8);
}
