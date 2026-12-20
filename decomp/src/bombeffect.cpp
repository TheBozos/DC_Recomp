// The items' bombs: SetBombEffect sets one of the three bomb effects off, its blast's collision and, for a big one,
// its light. The effects' and the light's pointers (set by the dungeon's GameInit) left guest RAM for the native
// world (world.h: dunBombEffects, dunBombLight).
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
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // int SetBombEffect(float *pos, int a, int b, float scale): the first of the three bomb effects free
    // (dunBombEffects, 0xC0 bytes each: CItemBombEffect::CheckBomb) set off at pos (SetBomb with the scale), sound
    // 0x6C, the blast's collision set in the floor's collision data (dunCollision: CCollisionData::Set(pos, b, 45 *
    // scale, a, 3), radius 20 * scale; its entry's + 0x70 and + 0x74 10); above scale 1 the light (dunBombLight) at
    // pos, its + 0xC 1.0, range 30 * scale twice, 15 * scale, on. The collision's index, -1 with none free or none set.
    DC_ROUTINE(0x1d5940, "SetBombEffect__FPfiif", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40},
                                                                    {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1d59a0: goto L1d59a0;
        case 0x1d59c0: goto L1d59c0;
        case 0x1d59d4: goto L1d59d4;
        case 0x1d59ec: goto L1d59ec;
        case 0x1d5a28: goto L1d5a28;
        case 0x1d5aa0: goto L1d5aa0;
        case 0x1d5984: goto L1d5984;
        default: break;
        }
        call.open(0x80, saves);
        word(call, call.sp()) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        f[20] = f[12];
        r[16].ud[0] = sx(0xffffffff);
        r[17] = {};
        goto L1d5af4;
    L1d5984:
        r[2].ud[0] = sx(r[17].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(w.dunBombEffects);
        r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
        if (call.callGuest(8, 0x1d6160, 0x1d59a0)) // CItemBombEffect::CheckBomb
            return;
    L1d59a0:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(w.dunBombEffects);
            r[4].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
            r[5] = r[21];
            f[12] = f[20];
            if (call.callGuest(8, 0x1d60a0, 0x1d59c0)) // CItemBombEffect::SetBomb
                return;
        L1d59c0:
            r[4].ud[0] = 0x6c;
            r[5].ud[0] = sx(0xffffffff);
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x1d59d4)) // SndSePlay
                return;
        L1d59d4:
            r[2].ud[0] = 0x42340000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x1d59ec)) // fptosi
                return;
        L1d59ec:
            f[13] = 0;
            r[3].ud[0] = 0x41a00000;
            f[0] = r[3].uw[0];
            f[12] = bozo::fmul(call.ctx, f[0], f[20]);
            r[4].ud[0] = sx(world().dunCollision);
            r[5] = r[21];
            r[6] = r[19];
            r[7] = r[2];
            r[8] = r[20];
            r[9].ud[0] = 3;
            r[10] = {};
            r[11] = {};
            if (call.callGuest(8, 0x1b57a0, 0x1d5a28)) // CCollisionData::Set
                return;
        L1d5a28:
            r[16] = r[2];
            r[2].ud[0] = sx(0xffffffff);
            if (r[16].ud[0] != r[2].ud[0])
            {
                r[5].ud[0] = sx(world().dunCollision);
                r[4].ud[0] = 0xa;
                r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[5].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 5);
                r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                word(call, r[2].uw[0] + 0x70) = r[4].uw[0];
                r[3].ud[0] = sx(DC_FIELD(CCollisionData, lastSet, call.ram, r[5].uw[0]));
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 5);
                r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                word(call, r[2].uw[0] + 0x74) = r[4].uw[0];
            }
            r[2].ud[0] = 0x3f800000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (c)
                    goto L1d5b00;
            }
            r[4].ud[0] = sx(w.dunBombLight);
            r[17] = r[4];
            r[5] = r[21];
            if (call.callGuest(8, 0x121830, 0x1d5aa0)) // sceVu0CopyVector
                return;
        L1d5aa0:
            r[2].ud[0] = 0x3f800000;
            word(call, r[17].uw[0] + 0xc) = r[2].uw[0];
            r[2].ud[0] = 0x41f00000;
            f[0] = r[2].uw[0];
            f[0] = bozo::fmul(call.ctx, f[0], f[20]);
            DC_FIELD(CShockWave, sizeGrowth, call.ram, r[17].uw[0]) = f[0];
            DC_FIELD(CShockWave, baseSize, call.ram, r[17].uw[0]) = f[0];
            DC_FIELD(CShockWave, size, call.ram, r[17].uw[0]) = 0;
            r[2].ud[0] = 0x41700000;
            f[0] = r[2].uw[0];
            f[0] = bozo::fmul(call.ctx, f[0], f[20]);
            DC_FIELD(CShockWave, duration, call.ram, r[17].uw[0]) = f[0];
            DC_FIELD(CShockWave, phase, call.ram, r[17].uw[0]) = 0;
            DC_FIELD(CShockWave, alpha, call.ram, r[17].uw[0]) = 0;
            r[2].ud[0] = 1;
            DC_FIELD(CShockWave, active, call.ram, r[17].uw[0]) = r[2].uw[0];
        }
        else
        {
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L1d5af4:
            r[2].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d5984))
                    return;
                goto L1d5984;
            }
        }
    L1d5b00:
        r[2] = r[16];
        f[20] = word(call, call.sp());
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1d5940, 0x1d59a0, 0x1d59c0, 0x1d59d4, 0x1d59ec, 0x1d5a28, 0x1d5aa0, 0x1d5984);

    // CItemBombEffect::Draw(CCamera *): it calls CCamera::GetPos, MGSetGsALPHA, MGSetGsZBUF, sceVu0Normalize,
    // MGRotTransPers3DSprite, CTextureManager::GetTexture, fptoui, set3DSprite.
    DC_ROUTINE(0x1d5b30, "Draw__15CItemBombEffectFP7CCamera", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d5b70: goto L1d5b70;
        case 0x1d5be4: goto L1d5be4;
        case 0x1d5c10: goto L1d5c10;
        case 0x1d5cc8: goto L1d5cc8;
        case 0x1d5d90: goto L1d5d90;
        case 0x1d5e0c: goto L1d5e0c;
        case 0x1d5e20: goto L1d5e20;
        case 0x1d5e48: goto L1d5e48;
        case 0x1d5c1c: goto L1d5c1c;
        case 0x1d5e64: goto L1d5e64;
        case 0x1d5e70: goto L1d5e70;
        default: break;
        }
        call.open(0x130, saves);
        r[21] = r[4];
        r[4] = r[5];
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x124670, 0x1d5b70)) // CCamera::GetPos
            return;
    L1d5b70:
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
        DC_FIELD(GsAlphaReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
        r[3].ud[0] = byte(call, call.sp() + 0x120);
        r[6].ud[0] = 0 & 0x3;
        r[2].ud[0] = sx(0xfffffffc);
        r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
        byte(call, call.sp() + 0x120) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x120);
        r[3].ud[0] = 0 + 0x8;
        r[2].ud[0] = sx(0xfffffff3);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x120) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x120);
        r[3].ud[0] = sx(r[6].uw[0] << 4);
        r[2].ud[0] = sx(0xffffffcf);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x120) = static_cast<uint8_t>(r[2].uw[0]);
        r[5].ud[0] = byte(call, call.sp() + 0x120);
        r[3].ud[0] = 0 + 0x40;
        r[2].ud[0] = sx(0xffffff3f);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x120) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12ef90, 0x1d5be4)) // MGSetGsALPHA
            return;
    L1d5be4:
        r[4].ud[0] = sx(call.sp() + 0x128);
        r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
        DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
        r[5].ud[0] = byte(call, call.sp() + 0x12c);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = sx(0xfffffffe);
        r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
        r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
        byte(call, call.sp() + 0x12c) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12eec0, 0x1d5c10)) // MGSetGsZBUF
            return;
    L1d5c10:
        r[16] = {};
        goto L1d5e4c;
    L1d5c1c:
        r[17].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x64));
            if (sd(r[2].ud[0]) >= 0)
            {
                r[3] = r[16];
                r[2].ud[0] = sd(r[16].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[3].ud[0] = 3;
                }
                r[3].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = 0x280000;
                r[2].ud[0] = 0x27eb10;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                r[30].ud[0] = sx(r[2].uw[0] << 6);
                r[2].ud[0] = 0x280000;
                r[2].ud[0] = 0x27eb14;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                r[23].ud[0] = sx(r[2].uw[0] << 6);
                r[18].ud[0] = sx(r[16].uw[0] << 4);
                r[20].ud[0] = sx(r[21].uw[0] + r[18].uw[0]);
                f[1] = word(call, r[20].uw[0]);
                f[0] = word(call, call.sp() + 0xa0);
                f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                word(call, call.sp() + 0xb0) = f[0];
                r[2].ud[0] = sx(call.sp() + 0xb4);
                word(call, r[2].uw[0]) = 0;
                r[22].ud[0] = sx(r[20].uw[0] + 0x8);
                f[1] = word(call, r[20].uw[0] + 0x8);
                f[0] = word(call, call.sp() + 0xa8);
                f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                r[19].ud[0] = sx(call.sp() + 0xb8);
                word(call, r[19].uw[0]) = f[0];
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[5] = r[4];
                if (call.callGuest(8, 0x121648, 0x1d5cc8)) // sceVu0Normalize
                    return;
            L1d5cc8:
                r[3].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
                f[0] = word(call, r[3].uw[0] + 0x50);
                f[0] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = 0x40000000;
                f[2] = r[2].uw[0];
                call.ctx->facc = bozo::fmul(call.ctx, f[2], f[0]);
                r[2].ud[0] = 0x40a00000;
                f[1] = r[2].uw[0];
                f[0] = r[16].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[3] = bozo::fmul(call.ctx, f[1], f[0]);
                f[1] = bozo::fmadd(call.ctx, call.ctx->facc, f[1], f[0]);
                f[0] = word(call, call.sp() + 0xb0);
                f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                word(call, call.sp() + 0xb0) = f[0];
                f[0] = word(call, r[3].uw[0] + 0x50);
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[0] = bozo::fmul(call.ctx, f[2], f[0]);
                f[1] = bozo::fadd(call.ctx, f[3], f[0]);
                f[0] = word(call, r[19].uw[0]);
                f[0] = bozo::fmul(call.ctx, f[0], f[1]);
                word(call, r[19].uw[0]) = f[0];
                f[1] = word(call, call.sp() + 0xb0);
                f[0] = word(call, r[20].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0xc0) = f[0];
                r[2] = r[20];
                f[1] = word(call, r[2].uw[0] + 0x4);
                r[2].ud[0] = sx(call.sp() + 0xb4);
                f[0] = word(call, r[2].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                word(call, call.sp() + 0xc4) = f[0];
                f[1] = word(call, r[19].uw[0]);
                f[0] = word(call, r[22].uw[0]);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, call.sp() + 0xc8) = f[0];
                r[2].ud[0] = 0x3f800000;
                word(call, call.sp() + 0xcc) = r[2].uw[0];
                f[1] = word(call, r[3].uw[0] + 0x78);
                f[0] = DC_FIELD(CItemBombEffect, scale, call.ram, r[21].uw[0]);
                f[12] = bozo::fmul(call.ctx, f[1], f[0]);
                f[13] = bozo::fdiv(call.ctx, f[12], f[2]);
                r[4].ud[0] = sx(call.sp() + 0xd0);
                r[5].ud[0] = sx(call.sp() + 0xe0);
                r[6].ud[0] = sx(call.sp() + 0xc0);
                r[7] = {};
                if (call.callGuest(8, 0x12e740, 0x1d5d90)) // MGRotTransPers3DSprite
                    return;
            L1d5d90:
                r[3].ud[0] = 1;
                if (r[2].ud[0] == r[3].ud[0])
                {
                    r[2].ud[0] = sx(word(call, call.sp() + 0xe0));
                    word(call, call.sp() + 0xf0) = r[2].uw[0];
                    r[2].ud[0] = sx(word(call, call.sp() + 0xd4));
                    word(call, call.sp() + 0xf4) = r[2].uw[0];
                    r[2].ud[0] = sx(word(call, call.sp() + 0xd8));
                    word(call, call.sp() + 0xf8) = r[2].uw[0];
                    r[2].ud[0] = sx(word(call, call.sp() + 0xdc));
                    word(call, call.sp() + 0xfc) = r[2].uw[0];
                    r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
                    word(call, call.sp() + 0x100) = r[2].uw[0];
                    r[2].ud[0] = sx(word(call, call.sp() + 0xe4));
                    word(call, call.sp() + 0x104) = r[2].uw[0];
                    r[2].ud[0] = sx(word(call, call.sp() + 0xe8));
                    word(call, call.sp() + 0x108) = r[2].uw[0];
                    r[2].ud[0] = sx(word(call, call.sp() + 0xec));
                    word(call, call.sp() + 0x10c) = r[2].uw[0];
                    word(call, call.sp() + 0x110) = r[30].uw[0];
                    word(call, call.sp() + 0x114) = r[23].uw[0];
                    r[2].ud[0] = 0x40;
                    word(call, call.sp() + 0x118) = r[2].uw[0];
                    word(call, call.sp() + 0x11c) = r[2].uw[0];
                    r[2].ud[0] = 0x1c70000;
                    r[4].ud[0] = 0x1c75870;
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = 0x29ceb8;
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, 0x1312d0, 0x1d5e0c)) // CTextureManager::GetTexture
                        return;
                L1d5e0c:
                    r[18] = r[2];
                    r[2].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
                    f[12] = word(call, r[2].uw[0] + 0x8c);
                    if (call.callGuest(8, 0x111140, 0x1d5e20)) // fptoui
                        return;
                L1d5e20:
                    r[4].ud[0] = 0;
                    r[5] = r[18];
                    r[6].ud[0] = sx(call.sp() + 0x110);
                    r[7].ud[0] = sx(call.sp() + 0xd0);
                    r[8].ud[0] = sx(call.sp() + 0xf0);
                    r[9].ud[0] = sx(call.sp() + 0x100);
                    r[10].ud[0] = sx(call.sp() + 0xe0);
                    r[11] = r[2];
                    if (call.callGuest(8, 0x15d470, 0x1d5e48)) // set3DSprite
                        return;
                }
            }
        }
    L1d5e48:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d5e4c:
        r[2].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d5c1c))
                return;
            goto L1d5c1c;
        }
        r[4] = {};
        if (call.callGuest(8, 0x12ef90, 0x1d5e64)) // MGSetGsALPHA
            return;
    L1d5e64:
        r[4] = {};
        if (call.callGuest(8, 0x12eec0, 0x1d5e70)) // MGSetGsZBUF
            return;
    L1d5e70:
        goto out;
    out:
        call.close(0x130, saves);
    }
    DC_RESUMES(0x1d5b30, 0x1d5b70, 0x1d5be4, 0x1d5c10, 0x1d5cc8, 0x1d5d90, 0x1d5e0c, 0x1d5e20, 0x1d5e48, 0x1d5c1c,
               0x1d5e64, 0x1d5e70);

    // CItemBombEffect::Step(): a leaf (no calls).
    DC_ROUTINE(0x1d5eb0, "Step__15CItemBombEffectFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x1d5ebc: goto L1d5ebc;
        default: break;
        }
        r[3] = {};
        goto L1d608c;
    L1d5ebc:
        r[5].ud[0] = sx(r[3].uw[0] << 2);
        r[9].ud[0] = sx(r[5].uw[0] + r[4].uw[0]);
        r[10].ud[0] = sx(r[9].uw[0] + 0xa0);
        r[5].ud[0] = sx(word(call, r[9].uw[0] + 0xa0));
        r[8].ud[0] = 1;
        if (r[5].ud[0] == r[8].ud[0])
        {
            r[5].ud[0] = sx(r[9].uw[0] + 0x50);
            r[7].ud[0] = sx(word(call, r[9].uw[0] + 0x50));
            r[6].ud[0] = 3;
            if (r[7].ud[0] == r[6].ud[0])
                goto L1d6040;
            r[6].ud[0] = 2;
            if (r[7].ud[0] == r[6].ud[0])
                goto L1d5fe0;
            if (r[7].ud[0] != r[8].ud[0])
            {
                if (r[7].ud[0] != 0)
                {
                    goto L1d6088;
                }
                r[7].ud[0] = sx(r[9].uw[0] + 0x64);
                r[6].ud[0] = sx(word(call, r[9].uw[0] + 0x64));
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                word(call, r[9].uw[0] + 0x64) = r[6].uw[0];
                f[1] = word(call, r[9].uw[0] + 0x78);
                r[6].ud[0] = 0x40000000;
                f[0] = r[6].uw[0];
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[9].uw[0] + 0x78) = f[0];
                f[1] = word(call, r[9].uw[0] + 0x8c);
                r[6].ud[0] = 0x41000000;
                f[0] = r[6].uw[0];
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[9].uw[0] + 0x8c) = f[0];
                r[6].ud[0] = sx(word(call, r[9].uw[0] + 0x64));
                r[6].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
                if (r[6].ud[0] != 0)
                    goto L1d6088;
                word(call, r[7].uw[0]) = 0;
                r[6].ud[0] = sx(word(call, r[5].uw[0]));
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                word(call, r[5].uw[0]) = r[6].uw[0];
                goto L1d6088;
            }
            r[7].ud[0] = sx(r[9].uw[0] + 0x64);
            r[6].ud[0] = sx(word(call, r[9].uw[0] + 0x64));
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            word(call, r[9].uw[0] + 0x64) = r[6].uw[0];
            f[1] = word(call, r[9].uw[0] + 0x78);
            r[6].ud[0] = 0x3f800000;
            f[0] = r[6].uw[0];
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[9].uw[0] + 0x78) = f[0];
            f[1] = word(call, r[9].uw[0] + 0x8c);
            r[6].ud[0] = 0x41000000;
            f[0] = r[6].uw[0];
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[9].uw[0] + 0x8c) = f[0];
            r[6].ud[0] = sx(word(call, r[9].uw[0] + 0x64));
            r[6].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
            if (r[6].ud[0] == 0)
            {
                word(call, r[7].uw[0]) = 0;
                r[6].ud[0] = sx(word(call, r[5].uw[0]));
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                word(call, r[5].uw[0]) = r[6].uw[0];
                goto L1d6088;
            L1d5fe0:
                r[7].ud[0] = sx(r[9].uw[0] + 0x64);
                r[6].ud[0] = sx(word(call, r[9].uw[0] + 0x64));
                r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                word(call, r[9].uw[0] + 0x64) = r[6].uw[0];
                f[1] = word(call, r[9].uw[0] + 0x78);
                f[0] = gpWord(call, -0x7d70);
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                word(call, r[9].uw[0] + 0x78) = f[0];
                f[1] = word(call, r[9].uw[0] + 0x8c);
                r[6].ud[0] = 0x40400000;
                f[0] = r[6].uw[0];
                f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                word(call, r[9].uw[0] + 0x8c) = f[0];
                r[6].ud[0] = sx(word(call, r[9].uw[0] + 0x64));
                r[6].ud[0] = sd(r[6].ud[0]) < 20 ? 1 : 0;
                if (r[6].ud[0] == 0)
                {
                    word(call, r[7].uw[0]) = 0;
                    r[6].ud[0] = sx(word(call, r[5].uw[0]));
                    r[6].ud[0] = sx(r[6].uw[0] + 0x1);
                    word(call, r[5].uw[0]) = r[6].uw[0];
                    goto L1d6088;
                L1d6040:
                    r[5].ud[0] = sx(word(call, r[9].uw[0] + 0x64));
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                    word(call, r[9].uw[0] + 0x64) = r[5].uw[0];
                    f[1] = word(call, r[9].uw[0] + 0x78);
                    f[0] = gpWord(call, -0x7f80);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    word(call, r[9].uw[0] + 0x78) = f[0];
                    f[1] = word(call, r[9].uw[0] + 0x8c);
                    r[5].ud[0] = 0x40000000;
                    f[0] = r[5].uw[0];
                    f[0] = bozo::fsub(call.ctx, f[1], f[0]);
                    word(call, r[9].uw[0] + 0x8c) = f[0];
                    r[5].ud[0] = sx(word(call, r[9].uw[0] + 0x64));
                    r[5].ud[0] = sd(r[5].ud[0]) < 40 ? 1 : 0;
                    if (r[5].ud[0] == 0)
                    {
                        word(call, r[10].uw[0]) = 0;
                    }
                }
            }
        }
    L1d6088:
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L1d608c:
        r[5].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
        if (r[5].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d5ebc))
                return;
            goto L1d5ebc;
        }
        return;
    }
    DC_RESUMES(0x1d5eb0, 0x1d5ebc);

    // CItemBombEffect::SetBomb(float *, float): it calls sceVu0CopyVector.
    DC_ROUTINE(0x1d60a0, "SetBomb__15CItemBombEffectFPff", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1d60e4: goto L1d60e4;
        case 0x1d60d0: goto L1d60d0;
        default: break;
        }
        call.open(0x50, saves);
        word(call, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        f[20] = f[12];
        r[16] = {};
        goto L1d611c;
    L1d60d0:
        r[2].ud[0] = sx(r[16].uw[0] << 4);
        r[4].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        r[5] = r[17];
        if (call.callGuest(8, 0x121830, 0x1d60e4)) // sceVu0CopyVector
            return;
    L1d60e4:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[4].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        word(call, r[4].uw[0] + 0x50) = 0;
        r[3].ud[0] = sx(r[16].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[16].uw[0]);
        r[3].ud[0] = sx(0 - r[3].uw[0]);
        word(call, r[4].uw[0] + 0x64) = r[3].uw[0];
        r[3].ud[0] = 0x43000000;
        word(call, r[4].uw[0] + 0x8c) = r[3].uw[0];
        r[3].ud[0] = 0x41a00000;
        word(call, r[4].uw[0] + 0x78) = r[3].uw[0];
        r[3].ud[0] = 1;
        word(call, r[4].uw[0] + 0xa0) = r[3].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d611c:
        r[3].ud[0] = sd(r[16].ud[0]) < 5 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d60d0))
                return;
            goto L1d60d0;
        }
        DC_FIELD(CItemBombEffect, scale, call.ram, r[18].uw[0]) = f[20];
        r[3].ud[0] = 2;
        DC_FIELD(CItemBombEffect, puffPhase0, call.ram, r[18].uw[0]) = r[3].uw[0];
        r[3].ud[0] = 1;
        DC_FIELD(CItemBombEffect, puffPhase1, call.ram, r[18].uw[0]) = r[3].uw[0];
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1d60a0, 0x1d60e4, 0x1d60d0);

    // CItemBombEffect::CheckBomb(): a leaf (no calls).
    DC_ROUTINE(0x1d6160, "CheckBomb__15CItemBombEffectFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1d616c: goto L1d616c;
        default: break;
        }
        r[3] = {};
        goto L1d6190;
    L1d616c:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0xa0));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[3].ud[0] = sx(r[3].uw[0] + 0x1);
        L1d6190:
            r[2].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1d616c))
                    return;
                goto L1d616c;
            }
            r[2] = {};
        }
        return;
    }
    DC_RESUMES(0x1d6160, 0x1d616c);

    // CItemBombEffect::Initialize(): a leaf (no calls).
    DC_ROUTINE(0x1d61b0, "Initialize__15CItemBombEffectFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1d61bc: goto L1d61bc;
        default: break;
        }
        r[5] = {};
        goto L1d61cc;
    L1d61bc:
        r[3].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0] + 0xa0) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L1d61cc:
        r[3].ud[0] = sd(r[5].ud[0]) < 5 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d61bc))
                return;
            goto L1d61bc;
        }
        return;
    }
    DC_RESUMES(0x1d61b0, 0x1d61bc);

    // CShockWave::Draw(CCamera *): it calls CCamera::GetPos, sceVu0Normalize, sceVu0CopyVector, MGRotTransPers,
    // MGSetGsALPHA, MGSetGsZBUF, CTextureManager::GetTexture, fptoui and others.
    DC_ROUTINE(0x1d61e0, "Draw__10CShockWaveFP7CCamera", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d6210: goto L1d6210;
        case 0x1d624c: goto L1d624c;
        case 0x1d627c: goto L1d627c;
        case 0x1d62ac: goto L1d62ac;
        case 0x1d62dc: goto L1d62dc;
        case 0x1d630c: goto L1d630c;
        case 0x1d6340: goto L1d6340;
        case 0x1d635c: goto L1d635c;
        case 0x1d6378: goto L1d6378;
        case 0x1d6394: goto L1d6394;
        case 0x1d6410: goto L1d6410;
        case 0x1d643c: goto L1d643c;
        case 0x1d6470: goto L1d6470;
        case 0x1d6480: goto L1d6480;
        case 0x1d64a8: goto L1d64a8;
        case 0x1d64b4: goto L1d64b4;
        case 0x1d64c0: goto L1d64c0;
        default: break;
        }
        call.open(0xf0, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(DC_FIELD(CShockWave, active, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 0)
        {
            r[4] = r[5];
            r[5].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x124670, 0x1d6210)) // CCamera::GetPos
                return;
        L1d6210:
            f[1] = word(call, call.sp() + 0xb0);
            f[0] = DC_FIELD(CShockWave, posX, call.ram, r[16].uw[0]);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, call.sp() + 0xc0) = f[0];
            r[2].ud[0] = sx(call.sp() + 0xc4);
            word(call, r[2].uw[0]) = 0;
            f[1] = DC_FIELD(CShockWave, posZ, call.ram, r[16].uw[0]);
            f[0] = word(call, call.sp() + 0xb8);
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            r[17].ud[0] = sx(call.sp() + 0xc8);
            word(call, r[17].uw[0]) = f[0];
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[5] = r[4];
            if (call.callGuest(8, 0x121648, 0x1d624c)) // sceVu0Normalize
                return;
        L1d624c:
            r[2].ud[0] = 0x41200000;
            f[1] = r[2].uw[0];
            f[0] = word(call, call.sp() + 0xc0);
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0xc0) = f[0];
            f[0] = word(call, r[17].uw[0]);
            f[0] = bozo::fmul(call.ctx, f[0], f[1]);
            word(call, r[17].uw[0]) = f[0];
            r[4].ud[0] = sx(call.sp() + 0x30);
            r[5] = r[16];
            if (call.callGuest(8, 0x121830, 0x1d627c)) // sceVu0CopyVector
                return;
        L1d627c:
            f[1] = DC_FIELD(CShockWave, size, call.ram, r[16].uw[0]);
            f[0] = word(call, call.sp() + 0x30);
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x30) = f[0];
            f[1] = DC_FIELD(CShockWave, size, call.ram, r[16].uw[0]);
            f[0] = word(call, call.sp() + 0x38);
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x38) = f[0];
            r[4].ud[0] = sx(call.sp() + 0x40);
            r[5] = r[16];
            if (call.callGuest(8, 0x121830, 0x1d62ac)) // sceVu0CopyVector
                return;
        L1d62ac:
            f[1] = DC_FIELD(CShockWave, size, call.ram, r[16].uw[0]);
            f[0] = word(call, call.sp() + 0x40);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x40) = f[0];
            f[1] = DC_FIELD(CShockWave, size, call.ram, r[16].uw[0]);
            f[0] = word(call, call.sp() + 0x48);
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x48) = f[0];
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5] = r[16];
            if (call.callGuest(8, 0x121830, 0x1d62dc)) // sceVu0CopyVector
                return;
        L1d62dc:
            f[1] = DC_FIELD(CShockWave, size, call.ram, r[16].uw[0]);
            f[0] = word(call, call.sp() + 0x50);
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x50) = f[0];
            f[1] = DC_FIELD(CShockWave, size, call.ram, r[16].uw[0]);
            f[0] = word(call, call.sp() + 0x58);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x58) = f[0];
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5] = r[16];
            if (call.callGuest(8, 0x121830, 0x1d630c)) // sceVu0CopyVector
                return;
        L1d630c:
            f[1] = DC_FIELD(CShockWave, size, call.ram, r[16].uw[0]);
            f[0] = word(call, call.sp() + 0x60);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x60) = f[0];
            f[1] = DC_FIELD(CShockWave, size, call.ram, r[16].uw[0]);
            f[0] = word(call, call.sp() + 0x68);
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0x68) = f[0];
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[6] = {};
            if (call.callGuest(8, 0x12e290, 0x1d6340)) // MGRotTransPers
                return;
        L1d6340:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5].ud[0] = sx(call.sp() + 0x40);
                r[6] = {};
                if (call.callGuest(8, 0x12e290, 0x1d635c)) // MGRotTransPers
                    return;
            L1d635c:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0x90);
                    r[5].ud[0] = sx(call.sp() + 0x50);
                    r[6] = {};
                    if (call.callGuest(8, 0x12e290, 0x1d6378)) // MGRotTransPers
                        return;
                L1d6378:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = sx(call.sp() + 0xa0);
                        r[5].ud[0] = sx(call.sp() + 0x60);
                        r[6] = {};
                        if (call.callGuest(8, 0x12e290, 0x1d6394)) // MGRotTransPers
                            return;
                    L1d6394:
                        if (r[2].ud[0] != 0)
                        {
                            r[4].ud[0] = sx(call.sp() + 0xe0);
                            r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
                            DC_FIELD(GsAlphaReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
                            r[3].ud[0] = byte(call, call.sp() + 0xe0);
                            r[6].ud[0] = 0 & 0x3;
                            r[2].ud[0] = sx(0xfffffffc);
                            r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                            r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
                            byte(call, call.sp() + 0xe0) = static_cast<uint8_t>(r[2].uw[0]);
                            r[5].ud[0] = byte(call, call.sp() + 0xe0);
                            r[3].ud[0] = 0 + 0x8;
                            r[2].ud[0] = sx(0xfffffff3);
                            r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                            byte(call, call.sp() + 0xe0) = static_cast<uint8_t>(r[2].uw[0]);
                            r[5].ud[0] = byte(call, call.sp() + 0xe0);
                            r[3].ud[0] = sx(r[6].uw[0] << 4);
                            r[2].ud[0] = sx(0xffffffcf);
                            r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                            byte(call, call.sp() + 0xe0) = static_cast<uint8_t>(r[2].uw[0]);
                            r[5].ud[0] = byte(call, call.sp() + 0xe0);
                            r[3].ud[0] = 0 + 0x40;
                            r[2].ud[0] = sx(0xffffff3f);
                            r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                            byte(call, call.sp() + 0xe0) = static_cast<uint8_t>(r[2].uw[0]);
                            if (call.callGuest(8, 0x12ef90, 0x1d6410)) // MGSetGsALPHA
                                return;
                        L1d6410:
                            r[4].ud[0] = sx(call.sp() + 0xe8);
                            r[2].ud[0] = dword(call, call.gpRelative(-0x7410));
                            DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
                            r[5].ud[0] = byte(call, call.sp() + 0xec);
                            r[3].ud[0] = 0 + 0x1;
                            r[2].ud[0] = sx(0xfffffffe);
                            r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                            byte(call, call.sp() + 0xec) = static_cast<uint8_t>(r[2].uw[0]);
                            if (call.callGuest(8, 0x12eec0, 0x1d643c)) // MGSetGsZBUF
                                return;
                        L1d643c:
                            r[2].ud[0] = 0x80;
                            word(call, call.sp() + 0xd0) = r[2].uw[0];
                            word(call, call.sp() + 0xd4) = 0;
                            r[2].ud[0] = 0x40;
                            word(call, call.sp() + 0xd8) = r[2].uw[0];
                            word(call, call.sp() + 0xdc) = r[2].uw[0];
                            r[2].ud[0] = 0x1c70000;
                            r[4].ud[0] = 0x1c75870;
                            r[2].ud[0] = 0x2a0000;
                            r[5].ud[0] = 0x29ceb8;
                            r[6].ud[0] = sx(0xffffffff);
                            if (call.callGuest(8, 0x1312d0, 0x1d6470)) // CTextureManager::GetTexture
                                return;
                        L1d6470:
                            r[17] = r[2];
                            f[12] = DC_FIELD(CShockWave, alpha, call.ram, r[16].uw[0]);
                            if (call.callGuest(8, 0x111140, 0x1d6480)) // fptoui
                                return;
                        L1d6480:
                            r[4].ud[0] = 0;
                            r[5] = r[17];
                            r[6].ud[0] = sx(call.sp() + 0xd0);
                            r[7].ud[0] = sx(call.sp() + 0x70);
                            r[8].ud[0] = sx(call.sp() + 0x80);
                            r[9].ud[0] = sx(call.sp() + 0x90);
                            r[10].ud[0] = sx(call.sp() + 0xa0);
                            r[11] = r[2];
                            if (call.callGuest(8, 0x15d470, 0x1d64a8)) // set3DSprite
                                return;
                        L1d64a8:
                            r[4] = {};
                            if (call.callGuest(8, 0x12ef90, 0x1d64b4)) // MGSetGsALPHA
                                return;
                        L1d64b4:
                            r[4] = {};
                            if (call.callGuest(8, 0x12eec0, 0x1d64c0)) // MGSetGsZBUF
                                return;
                        }
                    }
                }
            }
        }
    L1d64c0:
        goto out;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x1d61e0, 0x1d6210, 0x1d624c, 0x1d627c, 0x1d62ac, 0x1d62dc, 0x1d630c, 0x1d6340, 0x1d635c, 0x1d6378,
               0x1d6394, 0x1d6410, 0x1d643c, 0x1d6470, 0x1d6480, 0x1d64a8, 0x1d64b4, 0x1d64c0);
}
