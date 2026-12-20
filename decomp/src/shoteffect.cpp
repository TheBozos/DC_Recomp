// CSHOT_EFFECT::Draw: a weapon shot's effect drawn in the dungeon (its sprites, set3DSprite, and the GS alpha and Z
// registers set in the draw packet: GS packets the original writes in RAM).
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
    }

    // void CSHOT_EFFECT::Draw(): the shot's sprites drawn.
    DC_ROUTINE(0x1abf20, "Draw__12CSHOT_EFFECTFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20},
                                                                    {16, 0x10}};
        switch (call.from)
        {
        case 0x1abf6c: goto L1abf6c;
        case 0x1abfb8: goto L1abfb8;
        case 0x1abffc: goto L1abffc;
        case 0x1ac008: goto L1ac008;
        case 0x1ac054: goto L1ac054;
        case 0x1ac0a0: goto L1ac0a0;
        case 0x1ac100: goto L1ac100;
        case 0x1ac114: goto L1ac114;
        case 0x1ac148: goto L1ac148;
        case 0x1abf78: goto L1abf78;
        default: break;
        }
        call.open(0x80, saves);
        word(call, call.sp()) = f[20];
        r[19] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CShotEffect, shotData, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0;
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[19].uw[0] + r[1].uw[0]);
            r[6].ud[0] = sx(word(call, r[1].uw[0] - 0x5eac));
            if (call.callGuest(8, 0x133070, 0x1abf6c)) // CTextureManager::ReloadTexture
                return;
        L1abf6c:
            r[16] = {};
            goto L1ac14c;
        L1abf78:
            r[3].ud[0] = sx(r[16].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[1].uw[0] - 0x6000)));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 0x11b0;
                r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
                r[2].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                r[17].ud[0] = sx(r[2].uw[0] + 0x11c0);
                r[4] = r[17];
                r[25].ud[0] = sx(word(call, r[2].uw[0] + 0x1260));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
                if (call.callGuest(8, r[25].uw[0], 0x1abfb8))
                    return;
            L1abfb8:
                r[2].ud[0] = sx(r[16].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                r[18].ud[0] = sx(r[2].uw[0] + 0x20d8);
                r[18].ud[0] = sx(r[18].uw[0] + 0x7ff8);
                f[1] = word(call, r[18].uw[0]);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1ac100;
                }
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x1abffc))
                    return;
            L1abffc:
                f[20] = word(call, r[18].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1ac008)) // rand
                    return;
            L1ac008:
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[20], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = word(call, call.sp() + 0x60);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                f[0] = bozo::fsub(call.ctx, f[0], f[20]);
                word(call, call.sp() + 0x70) = f[0];
                f[20] = word(call, r[18].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1ac054)) // rand
                    return;
            L1ac054:
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[20], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = word(call, call.sp() + 0x64);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                f[0] = bozo::fsub(call.ctx, f[0], f[20]);
                word(call, call.sp() + 0x74) = f[0];
                f[20] = word(call, r[18].uw[0]);
                if (call.callGuest(8, 0x1046f8, 0x1ac0a0)) // rand
                    return;
            L1ac0a0:
                f[0] = r[2].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[20], f[0]);
                r[2].ud[0] = 0x40000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fmul(call.ctx, f[0], f[1]);
                r[2].ud[0] = 0x4f000000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
                f[0] = word(call, call.sp() + 0x68);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                f[0] = bozo::fsub(call.ctx, f[0], f[20]);
                word(call, call.sp() + 0x78) = f[0];
                r[2].ud[0] = 0x3f800000;
                word(call, call.sp() + 0x7c) = r[2].uw[0];
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x70);
                r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x1ac100))
                    return;
            L1ac100:
                r[4] = r[17];
                r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xac));
                if (call.callGuest(8, r[25].uw[0], 0x1ac114))
                    return;
            L1ac114:
                f[1] = word(call, r[18].uw[0]);
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1ac148;
                }
                r[4] = r[17];
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[25].ud[0] = sx(word(call, r[17].uw[0] + 0xa0));
                r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x1ac148))
                    return;
            }
        L1ac148:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1ac14c:
            r[3].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1abf78))
                    return;
                goto L1abf78;
            }
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1abf20, 0x1abf6c, 0x1abfb8, 0x1abffc, 0x1ac008, 0x1ac054, 0x1ac0a0, 0x1ac100, 0x1ac114, 0x1ac148,
               0x1abf78);
}
