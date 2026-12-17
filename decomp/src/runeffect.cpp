// CRunEffect::Draw: the dust a running character kicks up, drawn as 3D sprites (set3DSprite, set3DSpriteFog,
// MGRotTransPers3DSprite; the port draws them natively).
#include "dc/decomp/routine.h"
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
        if (r[17].ud[0] == 0)
            goto L1634f4;
        if (r[18].ud[0] != 0)
            goto L1634fc;
    L1634f4:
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
        r[2].ud[0] = sx(word(call, r[16].uw[0]));
        if (r[2].ud[0] == 0)
            goto L163624;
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
        goto L163638;
    L163624:
        r[2].ud[0] = 0x80;
        byte(call, call.sp() + 0xfc) = static_cast<uint8_t>(r[2].uw[0]);
        byte(call, call.sp() + 0xfd) = static_cast<uint8_t>(r[2].uw[0]);
        byte(call, call.sp() + 0xfe) = static_cast<uint8_t>(r[2].uw[0]);
        byte(call, call.sp() + 0xff) = static_cast<uint8_t>(r[2].uw[0]);
    L163638:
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
        if (r[3].ud[0] == 0)
            goto L16384c;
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
        if (r[2].ud[0] != r[3].ud[0])
            goto L16384c;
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
        if (r[2].ud[0] == 0)
            goto L163810;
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
    L163810:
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
}
