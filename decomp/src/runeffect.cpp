// CRunEffect::Draw: the dust a running character kicks up, drawn as 3D sprites (set3DSprite, set3DSpriteFog,
// MGRotTransPers3DSprite; the port draws them natively).
#include "dc/decomp/ps2float.h"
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

    // void CRunEffect::Draw(): the run's dust drawn.
    DC_ROUTINE(0x163480, "Draw__10CRunEffectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1634c0: goto L1634c0;
        case 0x1634e0: goto L1634e0;
        case 0x16351c: goto L16351c;
        case 0x1635f0: goto L1635f0;
        case 0x163600: goto L163600;
        case 0x163610: goto L163610;
        case 0x16367c: goto L16367c;
        case 0x16368c: goto L16368c;
        case 0x1636a4: goto L1636a4;
        case 0x1636bc: goto L1636bc;
        case 0x1636c8: goto L1636c8;
        case 0x1636d4: goto L1636d4;
        case 0x163760: goto L163760;
        case 0x163808: goto L163808;
        case 0x16384c: goto L16384c;
        case 0x1636e0: goto L1636e0;
        case 0x16386c: goto L16386c;
        case 0x16387c: goto L16387c;
        case 0x163894: goto L163894;
        case 0x1638ac: goto L1638ac;
        case 0x1638b8: goto L1638b8;
        case 0x1638c4: goto L1638c4;
        default: break;
        }
        call.open(0x100, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a0f0;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1634c0)) // CTextureManager::GetTexture
            return;
    L1634c0:
        r[17] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a0f8;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1634e0)) // CTextureManager::GetTexture
            return;
    L1634e0:
        r[18] = r[2];
        if (r[17].ud[0] != 0)
        {
            if (r[18].ud[0] != 0)
                goto L1634fc;
        }
        goto L1638c4;
    L1634fc:
        r[2].ud[0] = 0x260000;
        r[2].ud[0] = 0x266910;
        r[5].ud[0] = sx(call.sp() + 0xc0);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[5].uw[0], &r[2]);
        r[4].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x12e990, 0x16351c)) // MGCalcColor
            return;
    L16351c:
        f[1] = word(call, call.sp() + 0xb0);
        r[2].ud[0] = 0x42a00000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0xb0) = f[0];
        r[19].ud[0] = sx(call.sp() + 0xb4);
        f[1] = word(call, r[19].uw[0]);
        r[2].ud[0] = 0x42700000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[19].uw[0]) = f[0];
        r[20].ud[0] = sx(call.sp() + 0xb8);
        f[1] = word(call, r[20].uw[0]);
        r[2].ud[0] = 0x42200000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[20].uw[0]) = f[0];
        f[1] = word(call, call.sp() + 0xb0);
        r[2].ud[0] = 0x437f0000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L163590;
        }
        word(call, call.sp() + 0xb0) = r[2].uw[0];
    L163590:
        f[1] = word(call, r[19].uw[0]);
        r[2].ud[0] = 0x437f0000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1635b4;
        }
        word(call, r[19].uw[0]) = r[2].uw[0];
    L1635b4:
        f[1] = word(call, r[20].uw[0]);
        r[2].ud[0] = 0x437f0000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1635d8;
        }
        word(call, r[20].uw[0]) = r[2].uw[0];
    L1635d8:
        r[2].ud[0] = sx(DC_FIELD(CRunEffect, lit, call.ram, r[16].uw[0]));
        if (r[2].ud[0] != 0)
        {
            f[12] = word(call, call.sp() + 0xb0);
            if (call.callGuest(8, 0x1110b0, 0x1635f0)) // fptosi
                return;
        L1635f0:
            byte(call, call.sp() + 0xfc) = static_cast<uint8_t>(r[2].uw[0]);
            f[12] = word(call, r[19].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x163600)) // fptosi
                return;
        L163600:
            byte(call, call.sp() + 0xfd) = static_cast<uint8_t>(r[2].uw[0]);
            f[12] = word(call, r[20].uw[0]);
            if (call.callGuest(8, 0x1110b0, 0x163610)) // fptosi
                return;
        L163610:
            byte(call, call.sp() + 0xfe) = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = 0x80;
            byte(call, call.sp() + 0xff) = static_cast<uint8_t>(r[2].uw[0]);
        }
        else
        {
            r[2].ud[0] = 0x80;
            byte(call, call.sp() + 0xfc) = static_cast<uint8_t>(r[2].uw[0]);
            byte(call, call.sp() + 0xfd) = static_cast<uint8_t>(r[2].uw[0]);
            byte(call, call.sp() + 0xfe) = static_cast<uint8_t>(r[2].uw[0]);
            byte(call, call.sp() + 0xff) = static_cast<uint8_t>(r[2].uw[0]);
        }
        r[2].ud[0] = sx(world().runDustSide);
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        world().runDustSide = r[2].uw[0];
        goto L1636d4;
        dword(call, r[3].uw[0]) = r[2].ud[0];
        r[4].ud[0] = byte(call, call.sp() + 0xf4);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0xf4) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[19] = r[4];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x16367c)) // sceVif1PkCnt
            return;
    L16367c:
        r[4] = r[19];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x16368c)) // sceVif1PkOpenDirectCode
            return;
    L16368c:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[19];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1636a4)) // sceVif1PkOpenGifTag
            return;
    L1636a4:
        r[2].ud[0] = sx(call.sp() + 0xf0);
        r[4] = r[19];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x1636bc)) // sceVif1PkAddGsAD
            return;
    L1636bc:
        r[4] = r[19];
        if (call.callGuest(8, 0x120ed8, 0x1636c8)) // sceVif1PkCloseGifTag
            return;
    L1636c8:
        r[4] = r[19];
        if (call.callGuest(8, 0x120e90, 0x1636d4)) // sceVif1PkCloseDirectCode
            return;
    L1636d4:
        r[20] = {};
        goto L163850;
    L1636e0:
        r[2].ud[0] = sx(r[20].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[21].ud[0] = sx(r[2].uw[0] + 0xb0);
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0xb0));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f000000;
            f[1] = r[2].uw[0];
            f[0] = r[3].uw[0];
            f[2] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fmul(call.ctx, f[1], f[2]);
            r[2].ud[0] = 0x41400000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fsub(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x3e800000;
            f[0] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[0], f[2]);
            r[2].ud[0] = 0x40b00000;
            f[0] = r[2].uw[0];
            f[13] = bozo::fsub(call.ctx, f[0], f[1]);
            r[2].ud[0] = sx(r[20].uw[0] << 4);
            r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5].ud[0] = sx(call.sp() + 0x80);
            r[6].ud[0] = sx(r[2].uw[0] + 0x10);
            r[7] = {};
            if (call.callGuest(8, 0x12e740, 0x163760)) // MGRotTransPers3DSprite
                return;
        L163760:
            r[3].ud[0] = 1;
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = sx(word(call, call.sp() + 0x80));
                word(call, call.sp() + 0x90) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0x74));
                word(call, call.sp() + 0x94) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0x78));
                word(call, call.sp() + 0x98) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0x7c));
                word(call, call.sp() + 0x9c) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0x70));
                word(call, call.sp() + 0xa0) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0x84));
                word(call, call.sp() + 0xa4) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0x88));
                word(call, call.sp() + 0xa8) = r[2].uw[0];
                r[2].ud[0] = sx(word(call, call.sp() + 0x8c));
                word(call, call.sp() + 0xac) = r[2].uw[0];
                r[3].ud[0] = byte(call, r[21].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                byte(call, call.sp() + 0xff) = static_cast<uint8_t>(r[2].uw[0]);
                r[2].ud[0] = sx(world().runDustSide);
                if (r[2].ud[0] != 0)
                {
                    word(call, call.sp() + 0xd0) = 0;
                    word(call, call.sp() + 0xd4) = 0;
                    r[2].ud[0] = 0x20;
                    word(call, call.sp() + 0xd8) = r[2].uw[0];
                    word(call, call.sp() + 0xdc) = r[2].uw[0];
                    r[4].ud[0] = 0;
                    r[5] = r[17];
                    r[6].ud[0] = sx(call.sp() + 0xd0);
                    r[7].ud[0] = sx(call.sp() + 0x70);
                    r[8].ud[0] = sx(call.sp() + 0x90);
                    r[9].ud[0] = sx(call.sp() + 0xa0);
                    r[10].ud[0] = sx(call.sp() + 0x80);
                    r[11].ud[0] = sx(call.sp() + 0xfc);
                    if (call.callGuest(8, 0x15d4b0, 0x163808)) // set3DSprite
                        return;
                L163808:
                    goto L16384c;
                }
                word(call, call.sp() + 0xe0) = 0;
                word(call, call.sp() + 0xe4) = 0;
                r[2].ud[0] = 0x20;
                word(call, call.sp() + 0xe8) = r[2].uw[0];
                word(call, call.sp() + 0xec) = r[2].uw[0];
                r[4].ud[0] = 0;
                r[5] = r[18];
                r[6].ud[0] = sx(call.sp() + 0xe0);
                r[7].ud[0] = sx(call.sp() + 0x70);
                r[8].ud[0] = sx(call.sp() + 0x90);
                r[9].ud[0] = sx(call.sp() + 0xa0);
                r[10].ud[0] = sx(call.sp() + 0x80);
                r[11].ud[0] = sx(call.sp() + 0xfc);
                if (call.callGuest(8, 0x15d4b0, 0x16384c)) // set3DSprite
                    return;
            }
        }
    L16384c:
        r[20].ud[0] = sx(r[20].uw[0] + 0x1);
    L163850:
        r[2].ud[0] = sd(r[20].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1636e0))
                return;
            goto L1636e0;
        }
        r[5] = {};
        goto L1638c4;
        if (call.callGuest(8, 0x120c80, 0x16386c)) // sceVif1PkCnt
            return;
    L16386c:
        r[4] = r[19];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x16387c)) // sceVif1PkOpenDirectCode
            return;
    L16387c:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[19];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x163894)) // sceVif1PkOpenGifTag
            return;
    L163894:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4] = r[19];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x1638ac)) // sceVif1PkAddGsAD
            return;
    L1638ac:
        r[4] = r[19];
        if (call.callGuest(8, 0x120ed8, 0x1638b8)) // sceVif1PkCloseGifTag
            return;
    L1638b8:
        r[4] = r[19];
        if (call.callGuest(8, 0x120e90, 0x1638c4)) // sceVif1PkCloseDirectCode
            return;
    L1638c4:
        goto out;
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x163480, 0x1634c0, 0x1634e0, 0x16351c, 0x1635f0, 0x163600, 0x163610, 0x16367c, 0x16368c, 0x1636a4,
               0x1636bc, 0x1636c8, 0x1636d4, 0x163760, 0x163808, 0x16384c, 0x1636e0, 0x16386c, 0x16387c, 0x163894,
               0x1638ac, 0x1638b8, 0x1638c4);

    // initBlendCnt(int, float): it calls sinf.
    DC_ROUTINE(0x162cc0, "initBlendCnt__Fif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x162d30: goto L162d30;
        case 0x162ce8: goto L162ce8;
        default: break;
        }
        call.open(0x40, saves);
        word(call, call.sp()) = f[20];
        r[17] = r[4];
        f[20] = f[12];
        r[16] = {};
        goto L162d4c;
    L162ce8:
        r[2].ud[0] = 0x43b40000;
        f[1] = r[2].uw[0];
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = gpWord(call, -0x7f50);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x43340000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x11d8a0, 0x162d30)) // sinf
            return;
    L162d30:
        f[0] = bozo::fmul(call.ctx, f[0], f[20]);
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = 0x1d20000;
        r[3].ud[0] = 0x1d18980;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = f[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L162d4c:
        r[3].ud[0] = sd(r[16].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x162ce8))
                return;
            goto L162ce8;
        }
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x162cc0, 0x162d30, 0x162ce8);

    // CRunEffect::Lighting(int): a leaf (no calls).
    DC_ROUTINE(0x163470, "Lighting__10CRunEffectFi", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CRunEffect, lit, call.ram, r[4].uw[0]) = r[5].uw[0];
        return;
    }

    // CRunEffect::Set(float *): a leaf (no calls).
    DC_ROUTINE(0x1638f0, "Set__10CRunEffectFPf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x163900: goto L163900;
        default: break;
        }
        r[7].ud[0] = sx(0xffffffff);
        r[6] = {};
        goto L16391c;
    L163900:
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0xb0));
        if (r[3].ud[0] == 0)
        {
            r[7] = r[6];
        }
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L16391c:
        r[3].ud[0] = sd(r[6].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x163900))
                return;
            goto L163900;
        }
        r[3].ud[0] = sx(0xffffffff);
        if (r[7].ud[0] != r[3].ud[0])
        {
            f[0] = word(call, r[5].uw[0]);
            r[3].ud[0] = sx(r[7].uw[0] << 4);
            r[6].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            word(call, r[6].uw[0] + 0x10) = f[0];
            f[0] = word(call, r[5].uw[0] + 0x4);
            word(call, r[6].uw[0] + 0x14) = f[0];
            f[0] = word(call, r[5].uw[0] + 0x8);
            word(call, r[6].uw[0] + 0x18) = f[0];
            r[3].ud[0] = 0x3f800000;
            word(call, r[6].uw[0] + 0x1c) = r[3].uw[0];
            f[0] = gpWord(call, -0x7f84);
            r[3].ud[0] = sx(r[7].uw[0] << 2);
            r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            word(call, r[4].uw[0] + 0x90) = f[0];
            r[3].ud[0] = 0x10;
            word(call, r[4].uw[0] + 0xb0) = r[3].uw[0];
        }
        return;
    }
    DC_RESUMES(0x1638f0, 0x163900);

    // CRunEffect::Step(): a leaf (no calls).
    DC_ROUTINE(0x163980, "Step__10CRunEffectFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x16398c: goto L16398c;
        default: break;
        }
        r[6] = {};
        goto L1639dc;
    L16398c:
        r[3].ud[0] = sx(r[6].uw[0] << 2);
        r[5].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[7].ud[0] = sx(r[5].uw[0] + 0xb0);
        r[3].ud[0] = sx(word(call, r[5].uw[0] + 0xb0));
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = sx(word(call, r[7].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] - 0x1);
            word(call, r[7].uw[0]) = r[3].uw[0];
            f[1] = word(call, r[5].uw[0] + 0x90);
            f[0] = gpWord(call, -0x7e10);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, r[5].uw[0] + 0x90) = f[0];
            r[3].ud[0] = sx(r[6].uw[0] << 4);
            r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            f[1] = word(call, r[3].uw[0] + 0x14);
            f[0] = word(call, r[5].uw[0] + 0x90);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[3].uw[0] + 0x14) = f[0];
        }
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L1639dc:
        r[3].ud[0] = sd(r[6].ud[0]) < 8 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x16398c))
                return;
            goto L16398c;
        }
        return;
    }
    DC_RESUMES(0x163980, 0x16398c);

    // CCandleEffect::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x163a30, "Initialize__13CCandleEffectFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = 1;
        DC_FIELD(CCandleEffect, active, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CCandleEffect, animFrame, call.ram, r[4].uw[0]) = 0;
        r[3].ud[0] = 0x3f800000;
        DC_FIELD(CCandleEffect, scaleY, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CCandleEffect, scaleX, call.ram, r[4].uw[0]) = r[3].uw[0];
        DC_FIELD(CCandleEffect, texture, call.ram, r[4].uw[0]) = 0;
        return;
    }

    // CCandleEffect::SetTexture(CTexture *): a leaf (no calls).
    DC_ROUTINE(0x163a90, "SetTexture__13CCandleEffectFP8CTexture", leaf, v0)
    {
        auto &r = call.ctx->r;
        DC_FIELD(CCandleEffect, texture, call.ram, r[4].uw[0]) = r[5].uw[0];
        return;
    }

    // CCandleEffect::SetScale(float, float): a leaf (no calls).
    DC_ROUTINE(0x163aa0, "SetScale__13CCandleEffectFff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        DC_FIELD(CCandleEffect, scaleX, call.ram, r[4].uw[0]) = f[12];
        DC_FIELD(CCandleEffect, scaleY, call.ram, r[4].uw[0]) = f[13];
        return;
    }

    // CCandleEffect::SetPosition(float *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x163ab0, "SetPosition__13CCandleEffectFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x163ac4: goto L163ac4;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (call.callGuest(8, 0x121830, 0x163ac4)) // sceVu0CopyVector
            return;
    L163ac4:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x163ab0, 0x163ac4);

    // CCandleEffect::Step(): a leaf (no calls).
    DC_ROUTINE(0x163ae0, "Step__13CCandleEffectFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[1] = DC_FIELD(CCandleEffect, animFrame, call.ram, r[4].uw[0]);
        f[0] = gpWord(call, -0x7d70);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        DC_FIELD(CCandleEffect, animFrame, call.ram, r[4].uw[0]) = f[1];
        r[3].ud[0] = 0x41000000;
        f[0] = r[3].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L163b10;
        }
        DC_FIELD(CCandleEffect, animFrame, call.ram, r[4].uw[0]) = 0;
    L163b10:
        return;
    }

    // C3DSprite::Draw(): it calls MGRotTransPers3DSprite, MGSetGsALPHA, MGSetGsZBUF, GetVif1Packet, set3DSprite.
    DC_ROUTINE(0x163d20, "Draw__9C3DSpriteFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x163d64: goto L163d64;
        case 0x163dec: goto L163dec;
        case 0x163e24: goto L163e24;
        case 0x163e2c: goto L163e2c;
        case 0x163e4c: goto L163e4c;
        case 0x163e64: goto L163e64;
        case 0x163e7c: goto L163e7c;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(C3DSprite, texture, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 0x3f800000;
            DC_FIELD(C3DSprite, posW, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[6] = r[16];
            f[12] = DC_FIELD(C3DSprite, width, call.ram, r[16].uw[0]);
            f[13] = DC_FIELD(C3DSprite, height, call.ram, r[16].uw[0]);
            r[7] = {};
            if (call.callGuest(8, 0x12e740, 0x163d64)) // MGRotTransPers3DSprite
                return;
        L163d64:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x40);
                r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
                DC_FIELD(GsAlphaReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
                r[2].ud[0] = sx(DC_FIELD(C3DSprite, alphaBlend, call.ram, r[16].uw[0]));
                if (sd(r[2].ud[0]) > 0)
                {
                    r[3].ud[0] = byte(call, call.sp() + 0x40);
                    r[6].ud[0] = 0 & 0x3;
                    r[2].ud[0] = sx(0xfffffffc);
                    r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                    r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
                    byte(call, call.sp() + 0x40) = static_cast<uint8_t>(r[2].uw[0]);
                    r[5].ud[0] = byte(call, call.sp() + 0x40);
                    r[3].ud[0] = 0 + 0x8;
                    r[2].ud[0] = sx(0xfffffff3);
                    r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                    r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                    byte(call, call.sp() + 0x40) = static_cast<uint8_t>(r[2].uw[0]);
                    r[5].ud[0] = byte(call, call.sp() + 0x40);
                    r[3].ud[0] = sx(r[6].uw[0] << 4);
                    r[2].ud[0] = sx(0xffffffcf);
                    r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                    r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                    byte(call, call.sp() + 0x40) = static_cast<uint8_t>(r[2].uw[0]);
                    r[5].ud[0] = byte(call, call.sp() + 0x40);
                    r[3].ud[0] = 0 + 0x40;
                    r[2].ud[0] = sx(0xffffff3f);
                    r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                    r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                    byte(call, call.sp() + 0x40) = static_cast<uint8_t>(r[2].uw[0]);
                    if (call.callGuest(8, 0x12ef90, 0x163dec)) // MGSetGsALPHA
                        return;
                }
            L163dec:
                r[2].ud[0] = sx(DC_FIELD(C3DSprite, zBuffer, call.ram, r[16].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0x48);
                    r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
                    DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
                    r[5].ud[0] = byte(call, call.sp() + 0x4c);
                    r[3].ud[0] = 0 + 0x1;
                    r[2].ud[0] = sx(0xfffffffe);
                    r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                    r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                    byte(call, call.sp() + 0x4c) = static_cast<uint8_t>(r[2].uw[0]);
                    if (call.callGuest(8, 0x12eec0, 0x163e24)) // MGSetGsZBUF
                        return;
                }
            L163e24:
                if (call.callGuest(8, 0x12e280, 0x163e2c)) // GetVif1Packet
                    return;
            L163e2c:
                r[4] = r[2];
                r[5].ud[0] = sx(DC_FIELD(C3DSprite, texture, call.ram, r[16].uw[0]));
                r[6].ud[0] = sx(r[16].uw[0] + 0x20);
                r[7].ud[0] = sx(call.sp() + 0x20);
                r[8].ud[0] = sx(call.sp() + 0x30);
                r[9].ud[0] = sx(r[16].uw[0] + 0x30);
                if (call.callGuest(8, 0x15d790, 0x163e4c)) // set3DSprite
                    return;
            L163e4c:
                r[3].ud[0] = sx(DC_FIELD(C3DSprite, alphaBlend, call.ram, r[16].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = sx(call.gpRelative(-0x7408));
                    if (call.callGuest(8, 0x12ef90, 0x163e64)) // MGSetGsALPHA
                        return;
                }
            L163e64:
                r[3].ud[0] = sx(DC_FIELD(C3DSprite, zBuffer, call.ram, r[16].uw[0]));
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = sx(call.gpRelative(-0x7410));
                    if (call.callGuest(8, 0x12eec0, 0x163e7c)) // MGSetGsZBUF
                        return;
                }
            }
        }
    L163e7c:
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x163d20, 0x163d64, 0x163dec, 0x163e24, 0x163e2c, 0x163e4c, 0x163e64, 0x163e7c);

    // C3DSprite::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x163e90, "Initialize__9C3DSpriteFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        call.open(0x10, saves);
        DC_FIELD(C3DSprite, texture, call.ram, r[4].uw[0]) = 0;
        word(call, call.sp()) = 0;
        word(call, call.sp() + 0x4) = 0;
        word(call, call.sp() + 0x8) = 0;
        word(call, call.sp() + 0xc) = 0;
        r[3].ud[0] = sx(call.sp() + 0x0);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, (r[4].uw[0] + 0x20), &r[3]);
        r[3].ud[0] = 0x80;
        DC_FIELD(C3DSprite, colorA, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        DC_FIELD(C3DSprite, colorG, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        DC_FIELD(C3DSprite, colorB, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        DC_FIELD(C3DSprite, colorR, call.ram, r[4].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
        DC_FIELD(C3DSprite, alphaBlend, call.ram, r[4].uw[0]) = 0;
        DC_FIELD(C3DSprite, zBuffer, call.ram, r[4].uw[0]) = 0;
        goto out;
    out:
        call.close(0x10, saves);
    }

    // CEffect::SetEffect(CEffectParam *): it calls sceVu0CopyVector.
    DC_ROUTINE(0x163ee0, "SetEffect__7CEffectFP12CEffectParam", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x163f44: goto L163f44;
        case 0x163f5c: goto L163f5c;
        case 0x163f6c: goto L163f6c;
        case 0x163f7c: goto L163f7c;
        case 0x163f8c: goto L163f8c;
        case 0x163f9c: goto L163f9c;
        case 0x163fac: goto L163fac;
        case 0x163fbc: goto L163fbc;
        case 0x163fcc: goto L163fcc;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = 1;
        DC_FIELD(CEffect, active, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        DC_FIELD(CEffect, frame, call.ram, r[4].uw[0]) = static_cast<uint16_t>(0);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_FIELD(CEffectParam, flat, call.ram, r[5].uw[0]))));
        DC_FIELD(CEffect, flat, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_FIELD(CEffectParam, life, call.ram, r[5].uw[0]))));
        DC_FIELD(CEffect, life, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(CEffectParam, swayFlags, call.ram, r[5].uw[0]));
        DC_FIELD(CEffect, posWaveFlags, call.ram, r[4].uw[0]) = r[2].uw[0];
        r[2].ud[0] = sx(DC_FIELD(CEffectParam, sizeSwayFlags, call.ram, r[5].uw[0]));
        DC_FIELD(CEffect, scaleWaveFlags, call.ram, r[4].uw[0]) = r[2].uw[0];
        f[0] = DC_FIELD(CEffectParam, width, call.ram, r[5].uw[0]);
        DC_FIELD(CEffect, width, call.ram, r[4].uw[0]) = f[0];
        f[0] = DC_FIELD(CEffectParam, height, call.ram, r[5].uw[0]);
        DC_FIELD(CEffect, height, call.ram, r[4].uw[0]) = f[0];
        r[4].ud[0] = sx(r[17].uw[0] + 0x20);
        r[5].ud[0] = sx(r[16].uw[0] + 0x20);
        if (call.callGuest(8, 0x121830, 0x163f44)) // sceVu0CopyVector
            return;
    L163f44:
        r[2].ud[0] = 0x3f800000;
        DC_FIELD(CEffect, posW, call.ram, r[17].uw[0]) = r[2].uw[0];
        r[4].ud[0] = sx(r[17].uw[0] + 0x30);
        r[5].ud[0] = sx(r[16].uw[0] + 0x30);
        if (call.callGuest(8, 0x121830, 0x163f5c)) // sceVu0CopyVector
            return;
    L163f5c:
        r[4].ud[0] = sx(r[17].uw[0] + 0x40);
        r[5].ud[0] = sx(r[16].uw[0] + 0x40);
        if (call.callGuest(8, 0x121830, 0x163f6c)) // sceVu0CopyVector
            return;
    L163f6c:
        r[4].ud[0] = sx(r[17].uw[0] + 0x50);
        r[5].ud[0] = sx(r[16].uw[0] + 0x50);
        if (call.callGuest(8, 0x121830, 0x163f7c)) // sceVu0CopyVector
            return;
    L163f7c:
        r[4].ud[0] = sx(r[17].uw[0] + 0x60);
        r[5].ud[0] = sx(r[16].uw[0] + 0x60);
        if (call.callGuest(8, 0x121830, 0x163f8c)) // sceVu0CopyVector
            return;
    L163f8c:
        r[4].ud[0] = sx(r[17].uw[0] + 0x80);
        r[5].ud[0] = sx(r[16].uw[0] + 0x70);
        if (call.callGuest(8, 0x121830, 0x163f9c)) // sceVu0CopyVector
            return;
    L163f9c:
        r[4].ud[0] = sx(r[17].uw[0] + 0x90);
        r[5].ud[0] = sx(r[16].uw[0] + 0x80);
        if (call.callGuest(8, 0x121830, 0x163fac)) // sceVu0CopyVector
            return;
    L163fac:
        r[4].ud[0] = sx(r[17].uw[0] + 0xa0);
        r[5].ud[0] = sx(r[16].uw[0] + 0x90);
        if (call.callGuest(8, 0x121830, 0x163fbc)) // sceVu0CopyVector
            return;
    L163fbc:
        r[4].ud[0] = sx(r[17].uw[0] + 0xb0);
        r[5].ud[0] = sx(r[16].uw[0] + 0xa0);
        if (call.callGuest(8, 0x121830, 0x163fcc)) // sceVu0CopyVector
            return;
    L163fcc:
        r[3].ud[0] = sx(DC_FIELD(CEffectParam, fadeMode, call.ram, r[16].uw[0]));
        DC_FIELD(CEffect, fadeMode, call.ram, r[17].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CEffectParam, blend, call.ram, r[16].uw[0]));
        DC_FIELD(CEffect, blendFlags, call.ram, r[17].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CEffectParam, texture, call.ram, r[16].uw[0]));
        DC_FIELD(CEffect, texture, call.ram, r[17].uw[0]) = r[3].uw[0];
        lq(call.ram, (r[16].uw[0] + 0xc0), &r[3]);
        sq(call.ram, (r[17].uw[0] + 0xe0), &r[3]);
        r[3].ud[0] = sx(DC_FIELD(CEffectParam, texAnime, call.ram, r[16].uw[0]));
        DC_FIELD(CEffect, animList, call.ram, r[17].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(DC_FIELD(CEffectParam, texAnimeLoop, call.ram, r[16].uw[0]));
        DC_FIELD(CEffect, animPeriod, call.ram, r[17].uw[0]) = r[3].uw[0];
        r[4].ud[0] = sx(DC_FIELD(CEffect, fadeMode, call.ram, r[17].uw[0]));
        r[3].ud[0] = 2;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 1;
            if (r[4].ud[0] != r[3].ud[0])
            {
                if (r[4].ud[0] != 0)
                {
                    goto L1640a0;
                }
                f[0] = DC_FIELD(CEffectParam, alpha, call.ram, r[16].uw[0]);
                DC_FIELD(CEffect, alpha, call.ram, r[17].uw[0]) = f[0];
                DC_FIELD(CEffect, alphaStep, call.ram, r[17].uw[0]) = 0;
                goto L1640a0;
            }
            f[0] = DC_FIELD(CEffectParam, alpha, call.ram, r[16].uw[0]);
            DC_FIELD(CEffect, alpha, call.ram, r[17].uw[0]) = f[0];
            f[1] = DC_FIELD(CEffectParam, alpha, call.ram, r[16].uw[0]);
            r[3].ud[0] = 0x3f800000;
            f[0] = r[3].uw[0];
            f[1] = bozo::fsub(call.ctx, f[0], f[1]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CEffect, life, call.ram, r[17].uw[0])));
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
            DC_FIELD(CEffect, alphaStep, call.ram, r[17].uw[0]) = f[0];
        }
        else
        {
            f[0] = DC_FIELD(CEffectParam, alpha, call.ram, r[16].uw[0]);
            DC_FIELD(CEffect, alpha, call.ram, r[17].uw[0]) = f[0];
            f[0] = DC_FIELD(CEffectParam, alpha, call.ram, r[16].uw[0]);
            f[1] = f[0] ^ 0x80000000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CEffect, life, call.ram, r[17].uw[0])));
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
            DC_FIELD(CEffect, alphaStep, call.ram, r[17].uw[0]) = f[0];
        }
    L1640a0:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x163ee0, 0x163f44, 0x163f5c, 0x163f6c, 0x163f7c, 0x163f8c, 0x163f9c, 0x163fac, 0x163fbc, 0x163fcc);

    // CCandleEffect::Draw(): it calls MGRotTransPers3DSprite, MGSetGsZBUF, fptosi, MGSetGsALPHA, GetVif1Packet,
    // set3DSprite.
    DC_ROUTINE(0x163b20, "Draw__13CCandleEffectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x163b98: goto L163b98;
        case 0x163c60: goto L163c60;
        case 0x163c6c: goto L163c6c;
        case 0x163ca4: goto L163ca4;
        case 0x163cc0: goto L163cc0;
        case 0x163ce0: goto L163ce0;
        case 0x163cec: goto L163cec;
        case 0x163cf8: goto L163cf8;
        default: break;
        }
        call.open(0xa0, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CCandleEffect, texture, call.ram, r[4].uw[0]));
        if (r[3].ud[0] == 0)
            goto L163b50;
        r[3].ud[0] = sx(DC_FIELD(CCandleEffect, active, call.ram, r[16].uw[0]));
        if (r[3].ud[0] == 0)
        {
        L163b50:
        }
        else
        {
            f[0] = DC_FIELD(CCandleEffect, posX, call.ram, r[16].uw[0]);
            word(call, call.sp() + 0x40) = f[0];
            f[0] = DC_FIELD(CCandleEffect, posY, call.ram, r[16].uw[0]);
            word(call, call.sp() + 0x44) = f[0];
            f[0] = DC_FIELD(CCandleEffect, posZ, call.ram, r[16].uw[0]);
            word(call, call.sp() + 0x48) = f[0];
            r[2].ud[0] = 0x3f800000;
            word(call, call.sp() + 0x4c) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6].ud[0] = sx(call.sp() + 0x40);
            f[12] = DC_FIELD(CCandleEffect, scaleX, call.ram, r[16].uw[0]);
            f[13] = DC_FIELD(CCandleEffect, scaleY, call.ram, r[16].uw[0]);
            r[7] = {};
            if (call.callGuest(8, 0x12e740, 0x163b98)) // MGRotTransPers3DSprite
                return;
        L163b98:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x64);
                r[3].ud[0] = sx(word(call, call.sp() + 0x54));
                r[2].ud[0] = sx(word(call, r[4].uw[0]));
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                word(call, r[4].uw[0]) = r[2].uw[0];
                r[2].ud[0] = sx(call.sp() + 0x9c);
                f[0] = gpWord(call, -0x78f4);
                word(call, r[2].uw[0]) = f[0];
                r[3].ud[0] = sx(call.sp() + 0x88);
                r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
                dword(call, r[3].uw[0]) = r[2].ud[0];
                r[3].ud[0] = byte(call, call.sp() + 0x88);
                r[5].ud[0] = 0 & 0x3;
                r[2].ud[0] = sx(0xfffffffc);
                r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                r[2].ud[0] = r[2].ud[0] | r[5].ud[0];
                byte(call, call.sp() + 0x88) = static_cast<uint8_t>(r[2].uw[0]);
                r[4].ud[0] = byte(call, call.sp() + 0x88);
                r[3].ud[0] = 0 + 0x8;
                r[2].ud[0] = sx(0xfffffff3);
                r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                byte(call, call.sp() + 0x88) = static_cast<uint8_t>(r[2].uw[0]);
                r[4].ud[0] = byte(call, call.sp() + 0x88);
                r[3].ud[0] = sx(r[5].uw[0] << 4);
                r[2].ud[0] = sx(0xffffffcf);
                r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                byte(call, call.sp() + 0x88) = static_cast<uint8_t>(r[2].uw[0]);
                r[4].ud[0] = byte(call, call.sp() + 0x88);
                r[3].ud[0] = 0 + 0x40;
                r[2].ud[0] = sx(0xffffff3f);
                r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                byte(call, call.sp() + 0x88) = static_cast<uint8_t>(r[2].uw[0]);
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
                DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
                r[5].ud[0] = byte(call, call.sp() + 0x94);
                r[3].ud[0] = 0 + 0x1;
                r[2].ud[0] = sx(0xfffffffe);
                r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                byte(call, call.sp() + 0x94) = static_cast<uint8_t>(r[2].uw[0]);
                if (call.callGuest(8, 0x12eec0, 0x163c60)) // MGSetGsZBUF
                    return;
            L163c60:
                f[12] = DC_FIELD(CCandleEffect, animFrame, call.ram, r[16].uw[0]);
                if (call.callGuest(8, 0x1110b0, 0x163c6c)) // fptosi
                    return;
            L163c6c:
                r[3].ud[0] = 7;
                r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                r[2].ud[0] = r[3].ud[0] & 0x3;
                if (sd(r[3].ud[0]) < 0)
                {
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x4);
                    }
                }
                r[17].ud[0] = sx(r[2].uw[0] << 5);
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 2));
                r[18].ud[0] = sx(r[2].uw[0] << 5);
                r[4].ud[0] = sx(call.sp() + 0x88);
                if (call.callGuest(8, 0x12ef90, 0x163ca4)) // MGSetGsALPHA
                    return;
            L163ca4:
                word(call, call.sp() + 0x70) = r[17].uw[0];
                word(call, call.sp() + 0x74) = r[18].uw[0];
                r[2].ud[0] = 0x20;
                word(call, call.sp() + 0x78) = r[2].uw[0];
                word(call, call.sp() + 0x7c) = r[2].uw[0];
                if (call.callGuest(8, 0x12e280, 0x163cc0)) // GetVif1Packet
                    return;
            L163cc0:
                r[4] = r[2];
                r[5].ud[0] = sx(DC_FIELD(CCandleEffect, texture, call.ram, r[16].uw[0]));
                r[6].ud[0] = sx(call.sp() + 0x70);
                r[7].ud[0] = sx(call.sp() + 0x50);
                r[8].ud[0] = sx(call.sp() + 0x60);
                r[9].ud[0] = sx(call.sp() + 0x9c);
                if (call.callGuest(8, 0x15d790, 0x163ce0)) // set3DSprite
                    return;
            L163ce0:
                r[4].ud[0] = sx(call.gpRelative(-0x7408));
                if (call.callGuest(8, 0x12ef90, 0x163cec)) // MGSetGsALPHA
                    return;
            L163cec:
                r[4].ud[0] = sx(call.gpRelative(-0x7410));
                if (call.callGuest(8, 0x12eec0, 0x163cf8)) // MGSetGsZBUF
                    return;
            }
        }
    L163cf8:
        goto out;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x163b20, 0x163b98, 0x163c60, 0x163c6c, 0x163ca4, 0x163cc0, 0x163ce0, 0x163cec, 0x163cf8);

    // CRunEffect::CRunEffect(): a leaf (no calls).
    DC_ROUTINE(0x1639f0, "__ct__10CRunEffectFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1639fc: goto L1639fc;
        default: break;
        }
        r[3] = {};
        goto L163a10;
    L1639fc:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        word(call, r[2].uw[0] + 0x90) = 0;
        word(call, r[2].uw[0] + 0xb0) = 0;
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L163a10:
        r[2].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1639fc))
                return;
            goto L1639fc;
        }
        word(call, r[4].uw[0]) = 0;
        r[2] = r[4];
        return;
    }
    DC_RESUMES(0x1639f0, 0x1639fc);

    // CCandleEffect::CCandleEffect(): it calls CCandleEffect::Initialize.
    DC_ROUTINE(0x163a60, "__ct__13CCandleEffectFv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x163a78: goto L163a78;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x163a30, 0x163a78)) // CCandleEffect::Initialize
            return;
    L163a78:
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x163a60, 0x163a78);

    // blendTextuerTest(sceVif1Packet *, int, int, int, const CRect<i> &, CTexture *, const CRect<i> &, const CRect<i>
    // &, float, float): it calls MGGetFBuffTex, sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag,
    // sceVif1PkAddGsAD, fptosi, rand, sceVif1PkCloseGifTag and others.
    DC_ROUTINE(0x162d80,
               "blendTextuerTest__FP13sceVif1PacketiiiRC8CRect<i>P8CTextureRC8CRect<i>RC8CRect<i>ff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x162df4: goto L162df4;
        case 0x162e18: goto L162e18;
        case 0x162e28: goto L162e28;
        case 0x162e40: goto L162e40;
        case 0x162e54: goto L162e54;
        case 0x162e6c: goto L162e6c;
        case 0x162e80: goto L162e80;
        case 0x162ebc: goto L162ebc;
        case 0x162f24: goto L162f24;
        case 0x162f5c: goto L162f5c;
        case 0x162f84: goto L162f84;
        case 0x162fcc: goto L162fcc;
        case 0x163020: goto L163020;
        case 0x163034: goto L163034;
        case 0x163060: goto L163060;
        case 0x163090: goto L163090;
        case 0x1630b8: goto L1630b8;
        case 0x1630e4: goto L1630e4;
        case 0x163124: goto L163124;
        case 0x163140: goto L163140;
        case 0x162f78: goto L162f78;
        case 0x16319c: goto L16319c;
        case 0x16321c: goto L16321c;
        case 0x163230: goto L163230;
        case 0x16325c: goto L16325c;
        case 0x163274: goto L163274;
        case 0x16329c: goto L16329c;
        case 0x1632dc: goto L1632dc;
        case 0x163314: goto L163314;
        case 0x163364: goto L163364;
        case 0x1633b0: goto L1633b0;
        case 0x1633c8: goto L1633c8;
        case 0x1633e0: goto L1633e0;
        case 0x1633f8: goto L1633f8;
        case 0x16340c: goto L16340c;
        case 0x163418: goto L163418;
        case 0x163424: goto L163424;
        default: break;
        }
        call.open(0xe0, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        r[22] = r[7];
        r[20] = r[8];
        word(call, call.sp() + 0xb4) = r[9].uw[0];
        r[19] = r[10];
        r[18] = r[11];
        f[21] = f[12];
        f[20] = f[13];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0xdc) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0xb8);
        if (call.callGuest(8, 0x12f130, 0x162df4)) // MGGetFBuffTex
            return;
    L162df4:
        r[2].ud[0] = 0x2710;
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[21] = bozo::fdiv(call.ctx, f[21], f[0]);
        r[4] = r[21];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x162e18)) // sceVif1PkCnt
            return;
    L162e18:
        r[4] = r[21];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x162e28)) // sceVif1PkOpenDirectCode
            return;
    L162e28:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[21];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x162e40)) // sceVif1PkOpenGifTag
            return;
    L162e40:
        r[4] = r[21];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x162e54)) // sceVif1PkAddGsAD
            return;
    L162e54:
        r[2].ud[0] = sx(call.sp() + 0xb8);
        r[4] = r[21];
        r[5].ud[0] = 6;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162e6c)) // sceVif1PkAddGsAD
            return;
    L162e6c:
        r[4] = r[21];
        r[5].ud[0] = 0x14;
        r[6].ud[0] = 0x61;
        if (call.callGuest(8, 0x121028, 0x162e80)) // sceVif1PkAddGsAD
            return;
    L162e80:
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 5));
        r[3].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = r[16].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = r[22].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x162ebc)) // sceVif1PkAddGsAD
            return;
    L162ebc:
        r[6].ud[0] = sx(call.sp() + 0xc0);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7418));
        dword(call, r[6].uw[0]) = r[2].ud[0];
        r[2].ud[0] = byte(call, call.sp() + 0xc0);
        r[3].ud[0] = 0 & 0x1;
        r[4].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[2].ud[0] & r[4].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0xc0) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0xc2);
        r[2].ud[0] = byte(call, r[5].uw[0]);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = r[2].ud[0] & r[4].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4].ud[0] = byte(call, r[5].uw[0]);
        r[3].ud[0] = 0 + 0x2;
        r[2].ud[0] = sx(0xfffffff9);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, r[5].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = r[21];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[6].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162f24)) // sceVif1PkAddGsAD
            return;
    L162f24:
        r[6].ud[0] = sx(call.sp() + 0xc8);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        dword(call, r[6].uw[0]) = r[2].ud[0];
        r[4].ud[0] = byte(call, call.sp() + 0xcc);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0xcc) = static_cast<uint8_t>(r[2].uw[0]);
        r[4] = r[21];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[6].uw[0]);
        if (call.callGuest(8, 0x121028, 0x162f5c)) // sceVif1PkAddGsAD
            return;
    L162f5c:
        word(call, call.sp() + 0xb0) = 0;
        r[22] = {};
        r[17] = {};
        f[22] = 0;
        r[16] = {};
        goto L163178;
    L162f78:
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x162f84)) // fptosi
            return;
    L162f84:
        r[3].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[3].ud[0] = sx(r[3].uw[0] - 0x8);
        }
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = 0x1d20000;
        r[2].ud[0] = 0x1d18980;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        f[0] = word(call, r[2].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[22], f[0]);
        f[1] = bozo::fmul(call.ctx, f[21], f[0]);
        r[2].ud[0] = 0x41800000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x162fcc)) // fptosi
            return;
    L162fcc:
        r[22].ud[0] = sx(r[22].uw[0] + 0x2);
        r[4].ud[0] = sx(word(call, r[20].uw[0]));
        r[3].ud[0] = sx(r[4].uw[0] << 4);
        r[30].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        if (sd(r[30].ud[0]) < 0)
        {
            r[30] = {};
        }
        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[23].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = sd(r[23].ud[0]) < 10225 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[23].ud[0] = 0x27f0;
        }
        r[2].ud[0] = sx(call.sp() + 0xb8);
        r[4] = r[21];
        r[5].ud[0] = 6;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x163020)) // sceVif1PkAddGsAD
            return;
    L163020:
        r[4] = r[21];
        r[5] = {};
        r[6].ud[0] = 0x116;
        if (call.callGuest(8, 0x121028, 0x163034)) // sceVif1PkAddGsAD
            return;
    L163034:
        r[2].ud[0] = sx(call.sp() + 0xdc);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[3].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = 0x8080;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = r[2].ud[0] | 0x8080;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x163060)) // sceVif1PkAddGsAD
            return;
    L163060:
        r[3].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = r[30].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x163090)) // sceVif1PkAddGsAD
            return;
    L163090:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[2].ud[0] | 0x6c00;
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x1630b8)) // sceVif1PkAddGsAD
            return;
    L1630b8:
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = r[23].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x1630e4)) // sceVif1PkAddGsAD
            return;
    L1630e4:
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0x8));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
        r[3].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = sx(r[16].uw[0] + 0x2);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x163124)) // sceVif1PkAddGsAD
            return;
    L163124:
        word(call, call.sp() + 0xb0) = r[22].uw[0];
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        r[2].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x1046f8, 0x163140)) // rand
                return;
        L163140:
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = gpWord(call, -0x7a48);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[22] = bozo::fdiv(call.ctx, f[1], f[0]);
        }
        r[2].ud[0] = sd(r[17].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[17] = {};
        }
        r[16].ud[0] = sx(r[16].uw[0] + 0x2);
    L163178:
        r[2].ud[0] = sx(word(call, r[20].uw[0] + 0xc));
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x162f78))
                return;
            goto L162f78;
        }
        r[4] = r[21];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x16319c)) // sceVif1PkAddGsAD
            return;
    L16319c:
        r[2].ud[0] = sx(call.sp() + 0xd0);
        r[3].ud[0] = dword(call, call.gpRelative(-0x7408));
        dword(call, r[2].uw[0]) = r[3].ud[0];
        r[5].ud[0] = byte(call, call.sp() + 0xd0);
        r[4].ud[0] = 0 + 0x2;
        r[3].ud[0] = sx(0xfffffffc);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, call.sp() + 0xd0) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0xd0);
        r[4].ud[0] = 0 + 0x8;
        r[3].ud[0] = sx(0xfffffff3);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, call.sp() + 0xd0) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0xd0);
        r[4].ud[0] = 0 + 0x20;
        r[3].ud[0] = sx(0xffffffcf);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, call.sp() + 0xd0) = static_cast<uint8_t>(r[3].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0xd0);
        r[4].ud[0] = 0 + 0x40;
        r[3].ud[0] = sx(0xffffff3f);
        r[3].ud[0] = r[5].ud[0] & r[3].ud[0];
        r[3].ud[0] = r[3].ud[0] | r[4].ud[0];
        byte(call, call.sp() + 0xd0) = static_cast<uint8_t>(r[3].uw[0]);
        r[4] = r[21];
        r[5].ud[0] = 0x42;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x16321c)) // sceVif1PkAddGsAD
            return;
    L16321c:
        r[4] = r[21];
        r[5] = {};
        r[6].ud[0] = 0x156;
        if (call.callGuest(8, 0x121028, 0x163230)) // sceVif1PkAddGsAD
            return;
    L163230:
        r[2].ud[0] = sx(call.sp() + 0xdc);
        r[2].ud[0] = word(call, r[2].uw[0]);
        r[3].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = 0x8080;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = r[2].ud[0] | 0x8080;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x121028, 0x16325c)) // sceVif1PkAddGsAD
            return;
    L16325c:
        r[4] = r[21];
        r[5].ud[0] = 6;
        r[2].ud[0] = sx(word(call, call.sp() + 0xb4));
        r[6].ud[0] = dword(call, r[2].uw[0] + 0x28);
        if (call.callGuest(8, 0x121028, 0x163274)) // sceVif1PkAddGsAD
            return;
    L163274:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x16329c)) // sceVif1PkAddGsAD
            return;
    L16329c:
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[19].uw[0]));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x1632dc)) // sceVif1PkAddGsAD
            return;
    L1632dc:
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[18].uw[0]));
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 3;
        if (call.callGuest(8, 0x121028, 0x163314)) // sceVif1PkAddGsAD
            return;
    L163314:
        r[3].ud[0] = sx(word(call, r[19].uw[0] + 0x4));
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0xc));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x7900);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[4].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = sx(word(call, r[19].uw[0]));
        r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x8));
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + 0x6c00);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[6].ud[0] = r[2].ud[0] | r[4].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x121028, 0x163364)) // sceVif1PkAddGsAD
            return;
    L163364:
        r[2].ud[0] = half(call, call.sp() + 0xb8);
        r[2].ud[0] = r[2].ud[0] & 0x3fff;
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 5));
        r[3].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = dword(call, call.sp() + 0xb8);
        r[2].ud[0] = r[2].ud[0] << 44;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = half(call, call.sp() + 0xba);
        r[2].ud[0] = r[2].ud[0] << 54;
        r[2].ud[0] = r[2].ud[0] >> 58;
        r[2].ud[0] = r[2].ud[0] << 24;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[21];
        r[5].ud[0] = 0x4c;
        if (call.callGuest(8, 0x121028, 0x1633b0)) // sceVif1PkAddGsAD
            return;
    L1633b0:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4] = r[21];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x1633c8)) // sceVif1PkAddGsAD
            return;
    L1633c8:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4] = r[21];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x1633e0)) // sceVif1PkAddGsAD
            return;
    L1633e0:
        r[2].ud[0] = sx(call.gpRelative(-0x7408));
        r[4] = r[21];
        r[5].ud[0] = 0x42;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x1633f8)) // sceVif1PkAddGsAD
            return;
    L1633f8:
        r[4] = r[21];
        r[5].ud[0] = 0x3f;
        r[6] = {};
        if (call.callGuest(8, 0x121028, 0x16340c)) // sceVif1PkAddGsAD
            return;
    L16340c:
        r[4] = r[21];
        if (call.callGuest(8, 0x120ed8, 0x163418)) // sceVif1PkCloseGifTag
            return;
    L163418:
        r[4] = r[21];
        if (call.callGuest(8, 0x120e90, 0x163424)) // sceVif1PkCloseDirectCode
            return;
    L163424:
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0xe0, saves);
    }
    DC_RESUMES(0x162d80, 0x162df4, 0x162e18, 0x162e28, 0x162e40, 0x162e54, 0x162e6c, 0x162e80, 0x162ebc, 0x162f24,
               0x162f5c, 0x162f84, 0x162fcc, 0x163020, 0x163034, 0x163060, 0x163090, 0x1630b8, 0x1630e4, 0x163124,
               0x163140, 0x162f78, 0x16319c, 0x16321c, 0x163230, 0x16325c, 0x163274, 0x16329c, 0x1632dc, 0x163314,
               0x163364, 0x1633b0, 0x1633c8, 0x1633e0, 0x1633f8, 0x16340c, 0x163418, 0x163424);
    DC_REPLACED(0x162d80);
}
