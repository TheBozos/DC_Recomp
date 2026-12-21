// The dungeon map's water (CDungeonMap::DrawWater): of the floor's 16 x 16 cells, the one nearest the player that
// has water (its part's + 0x520) under 320 is drawn: CWater's vertices from the cell's part, its frame at the cell
// (160 apart), its colour, every 30 frames its parameters (speed and height, 11) and a shake, its ripples (Hamon)
// and its VU1 draw (CWater::DrawVu1 with no packet: the port draws the water natively, so the packet argument is a
// GS remnant left as the original passes it); a cell's own frame drawn at it when it has one; and the water's
// sound (SE 0x3D, or 0x34 with no water) by its distance (under 300, SndGetVolPan's volume and pan, silent when
// asked), else off. Its 30-frame counter (a function static with its started byte) left guest RAM for the native
// world (world.h: dunWaterTimer).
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void CDungeonMap::DrawWater(float *player, int silent). s5 this; s7 player; s4 silent; s2 the nearest cell's
    // water; s6 the 30th frame; s1, s0 the row and column; s8 and sp + 0xBC the nearest's.
    DC_ROUTINE(0x1c4940, "DrawWater__11CDungeonMapFPfi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        auto lt = [&](uint32_t a, uint32_t b) {
            const bool c = bozo::ps2f::lt(a, b);
            call.leaveCondition(c);
            return c;
        };
        auto param = [&](uint32_t height, uint32_t ret) {
            r[2].ud[0] = 0x41300000;
            f[15] = 0x41300000; // 11.0f
            f[14] = height;
            r[4].ud[0] = sx(r[21].uw[0] + 0x90);
            f[12] = gpWord(call, -0x7ae0);
            f[13] = gpWord(call, -0x7acc);
            return call.callGuest(8, 0x1607a0, ret); // CWater::SetParam
        };
        // The sound by the distance: SndGetVolPan into sp + at and at + 4, then the SE's volume and pan; or off.
        auto sound = [&](uint32_t at, uint32_t ret) {
            r[2].ud[0] = 0x42480000;
            f[12] = 0x42480000; // 50.0f
            r[4].ud[0] = sx(call.sp() + at);
            r[5].ud[0] = sx(call.sp() + at + 4);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            return call.callGuest(8, 0x15ac00, ret); // SndGetVolPan
        };
        auto volume = [&](uint32_t se, uint32_t at, uint32_t fn, uint32_t ret) {
            r[4].ud[0] = se;
            f[12] = local(at);
            r[5] = {};
            return call.callGuest(8, fn, ret);
        };
        auto off = [&](uint32_t se, uint32_t ret) {
            r[4].ud[0] = se;
            r[5] = {};
            r[6] = {};
            return call.callGuest(8, 0x15a900, ret); // SndSetSeVol
        };
        switch (call.from)
        {
        case 0x1c49e4: goto row;
        case 0x1c49f0: goto cell;
        case 0x1c4a9c: goto distance;
        case 0x1c4b34: goto vertices;
        case 0x1c4b44: goto placed;
        case 0x1c4b60: goto coloured;
        case 0x1c4ba4: goto paramSet;
        case 0x1c4bcc: goto paramSet;
        case 0x1c4be4: goto shaken;
        case 0x1c4bf0: goto rippled;
        case 0x1c4c0c: goto drawn;
        case 0x1c4c6c: goto framePlaced;
        case 0x1c4c80: goto frameDrawn;
        case 0x1c4cb8: goto volPan;
        case 0x1c4cd8: goto volSet;
        case 0x1c4cec: goto out;
        case 0x1c4d08: goto out;
        case 0x1c4d48: goto volPan2;
        case 0x1c4d68: goto volSet2;
        case 0x1c4d7c: goto out;
        case 0x1c4d98: goto out;
        default: break;
        }
        call.open(0xf0, saves);
        local(4) = f[21];
        local(0) = f[20];
        r[21] = r[4];
        r[23] = r[5];
        r[20] = r[6];
        r[18] = {};
        r[2].ud[0] = 0x43a00000;
        f[20] = 0x43a00000; // 320.0f
        r[2].ud[0] = 0x43960000;
        f[21] = 0x43960000; // 300.0f
        r[22] = {};
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.dunWaterStarted)));
        if (r[2].ud[0] == 0)
        {
            w.dunWaterTimer = 0;
            r[2].ud[0] = 1;
            w.dunWaterStarted = 1;
        }
        r[3].ud[0] = sx(static_cast<uint32_t>(w.dunWaterTimer));
        r[2].ud[0] = sd(r[3].ud[0]) < 30 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            w.dunWaterTimer = 0;
            r[22].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = sx(r[3].uw[0] + 1);
            w.dunWaterTimer = static_cast<int32_t>(r[2].uw[0]);
        }
        r[17] = {};
        goto rows;
        for (;;)
        {
        row:
            r[16] = {};
            goto cells;
            for (;;)
            {
            cell:
                r[1].ud[0] = sx((((r[16].uw[0] + (((r[17].uw[0] << 2) + r[17].uw[0]) << 2)) << 4) + r[21].uw[0]) + 0x10000);
                r[3].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[1].uw[0] - 0x63b0));
                r[2].ud[0] = sx(0xffffffff);
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = sx(r[21].uw[0] + (((((r[3].uw[0] << 3) - r[3].uw[0]) << 2) + r[3].uw[0]) << 4));
                    r[3].ud[0] = sx(r[2].uw[0] + 0x490);
                    r[19].ud[0] = sx(r[3].uw[0] + 0x90);
                    r[2].ud[0] = sx(DC_MEMBER(CDungeonParts, waterSet, call.ram, r[2].uw[0] + 0x520));
                    if (r[2].ud[0] != 0)
                    {
                        r[2].ud[0] = 0x43200000;
                        f[1] = 0x43200000; // 160.0f
                        local(0xc0) = bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[16].uw[0]));
                        word(call, call.sp() + 0xc4) = DC_MEMBER(CDungeonParts, waterCorners[0].y, call.ram, r[19].uw[0] + 0x14);
                        f[0] = bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[17].uw[0]));
                        r[2].ud[0] = sx(call.sp() + 0xc8);
                        word(call, r[2].uw[0]) = f[0];
                        r[4] = r[23];
                        r[5].ud[0] = sx(call.sp() + 0xc0);
                        if (call.callGuest(8, 0x123590, 0x1c4a9c)) // DistVector
                            return;
                    distance:
                        if (lt(f[0], f[20]))
                        {
                            r[18] = r[19];
                            f[20] = f[0];
                            for (const uint32_t k : {0u, 4u, 8u})
                            {
                                r[2].ud[0] = sx(call.sp() + 0xc0 + k);
                                f[1] = word(call, r[2].uw[0]);
                                local(0xd0 + k) = f[1];
                            }
                            local(0xbc) = r[16].uw[0];
                            r[30] = r[17];
                        }
                        if (!lt(f[21], f[0]))
                            f[21] = f[0];
                    }
                }
                r[16].ud[0] = sx(r[16].uw[0] + 1);
            cells:
                r[2].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c49f0))
                    return;
            }
            r[17].ud[0] = sx(r[17].uw[0] + 1);
        rows:
            r[2].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1c49e4))
                return;
        }
        if (r[18].ud[0] != 0)
        {
            r[4].ud[0] = sx(r[21].uw[0] + 0x90);
            r[5].ud[0] = sx(r[18].uw[0] + 0x10);
            r[6].ud[0] = sx(r[18].uw[0] + 0x20);
            r[7].ud[0] = sx(r[18].uw[0] + 0x30);
            r[8].ud[0] = sx(r[18].uw[0] + 0x40);
            if (call.callGuest(8, 0x1612e0, 0x1c4b34)) // CWater::SetVertex
                return;
        vertices:
            r[4].ud[0] = sx(r[21].uw[0] + 0x140);
            r[5].ud[0] = sx(call.sp() + 0xd0);
            if (call.callGuest(8, 0x127ee0, 0x1c4b44)) // CFrame::SetPosition
                return;
        placed:
            r[5].ud[0] = *Ptr<uint8_t>{call.ram, r[18].uw[0] + 0x50};
            r[6].ud[0] = *Ptr<uint8_t>{call.ram, r[18].uw[0] + 0x54};
            r[7].ud[0] = *Ptr<uint8_t>{call.ram, r[18].uw[0] + 0x58};
            r[4].ud[0] = sx(r[21].uw[0] + 0x90);
            r[8].ud[0] = 0x80;
            if (call.callGuest(8, 0x1607c0, 0x1c4b60)) // CWater::SetColor
                return;
        coloured:
            if (r[22].ud[0] != 0)
            {
                r[3].ud[0] = sx(world().dunNumber);
                if (r[3].ud[0] == 0)
                {
                    r[2].ud[0] = 6;
                    if (r[3].ud[0] == r[2].ud[0]) // never (the original's test: dungeon 0, and 6)
                    {
                        r[2].ud[0] = 0x3f800000;
                        if (param(0x3f800000, 0x1c4ba4))
                            return;
                        goto paramSet;
                    }
                }
                if (param(0, 0x1c4bcc))
                    return;
            paramSet:
                r[4].ud[0] = sx(r[21].uw[0] + 0x90);
                r[5].ud[0] = 0x10;
                r[6].ud[0] = 4;
                f[12] = gpWord(call, -0x7a18);
                if (call.callGuest(8, 0x161370, 0x1c4be4)) // CWater::Shake
                    return;
            }
        shaken:
            r[4].ud[0] = sx(r[21].uw[0] + 0x90);
            if (call.callGuest(8, 0x1611d0, 0x1c4bf0)) // CWater::Hamon
                return;
        rippled:
            r[4].ud[0] = sx(r[21].uw[0] + 0x90);
            r[2].ud[0] = 0x1c70000;
            r[5].ud[0] = sx(0x1c75520);
            r[6].ud[0] = 0;
            r[7] = {};
            if (call.callGuest(8, 0x160f20, 0x1c4c0c)) // CWater::DrawVu1
                return;
        }
    drawn:
        if (r[18].ud[0] != 0)
        {
            r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x5c));
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = sx(r[21].uw[0] + 0x10000);
                r[4].ud[0] = sx(DC_MEMBER(DngMap, nearWaterModel, call.ram, r[1].uw[0] - 0x4384));
                if (r[4].ud[0] != 0)
                {
                    r[2].ud[0] = 0x43200000;
                    f[1] = 0x43200000; // 160.0f
                    r[2].ud[0] = sx(local(0xbc));
                    f[12] = bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[2].uw[0]));
                    f[0] = bozo::ps2f::fromInt(r[30].uw[0]);
                    f[14] = bozo::fmul(call.ctx, f[1], f[0]);
                    f[13] = 0;
                    if (call.callGuest(8, 0x127e80, 0x1c4c6c)) // CFrame::SetPosition(fff)
                        return;
                framePlaced:
                    r[1].ud[0] = sx(r[21].uw[0] + 0x10000);
                    r[4].ud[0] = sx(DC_MEMBER(DngMap, nearWaterModel, call.ram, r[1].uw[0] - 0x4384));
                    if (call.callGuest(8, 0x12ed80, 0x1c4c80)) // MGDraw
                        return;
                }
            }
        frameDrawn:
            r[2].ud[0] = 0x43960000;
            f[13] = 0x43960000; // 300.0f
            if (!lt(f[21], f[13]))
            {
                if (off(0x3d, 0x1c4d08))
                    return;
                goto out;
            }
            if (sound(0xe0, 0x1c4cb8))
                return;
        volPan:
            if (r[20].ud[0] != 0)
                local(0xe0) = 0;
            if (volume(0x3d, 0xe0, 0x15aab0, 0x1c4cd8)) // SndSetSeVolf
                return;
        volSet:
            if (volume(0x3d, 0xe4, 0x15ab10, 0x1c4cec)) // SndSetSePanf
                return;
            goto out;
        }
        r[2].ud[0] = 0x43960000;
        f[13] = 0x43960000; // 300.0f
        if (!lt(f[21], f[13]))
        {
            if (off(0x34, 0x1c4d98))
                return;
            goto out;
        }
        if (sound(0xe8, 0x1c4d48))
            return;
    volPan2:
        if (r[20].ud[0] != 0)
            local(0xe8) = 0;
        if (volume(0x34, 0xe8, 0x15aab0, 0x1c4d68)) // SndSetSeVolf
            return;
    volSet2:
        if (volume(0x34, 0xec, 0x15ab10, 0x1c4d7c)) // SndSetSePanf
            return;
    out:
        f[21] = local(4);
        f[20] = local(0);
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x1c4940, 0x1c49e4, 0x1c49f0, 0x1c4a9c, 0x1c4b34, 0x1c4b44, 0x1c4b60, 0x1c4ba4, 0x1c4bcc, 0x1c4be4,
               0x1c4bf0, 0x1c4c0c, 0x1c4c6c, 0x1c4c80, 0x1c4cb8, 0x1c4cd8, 0x1c4cec, 0x1c4d08, 0x1c4d48, 0x1c4d68,
               0x1c4d7c, 0x1c4d98);

    // CDungeonMap::DrawFire(CFrameVu1 *, CCameraFollow *): it calls sceVu0CopyVector, CCamera::GetPos,
    // sceVu0ScaleVectorXYZ, CTextureManager::GetTexture, CFireOmni::SetTexture, CFireOmni::FireCreate, fptosi, sinf and
    // others.
    DC_ROUTINE(0x1c40c0, "DrawFire__11CDungeonMapFP9CFrameVu1P13CCameraFollow", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1c4118: goto L1c4118;
        case 0x1c4128: goto L1c4128;
        case 0x1c4138: goto L1c4138;
        case 0x1c414c: goto L1c414c;
        case 0x1c4168: goto L1c4168;
        case 0x1c4188: goto L1c4188;
        case 0x1c419c: goto L1c419c;
        case 0x1c41a8: goto L1c41a8;
        case 0x1c41b8: goto L1c41b8;
        case 0x1c41fc: goto L1c41fc;
        case 0x1c4218: goto L1c4218;
        case 0x1c4384: goto L1c4384;
        case 0x1c439c: goto L1c439c;
        case 0x1c43b4: goto L1c43b4;
        case 0x1c43cc: goto L1c43cc;
        case 0x1c4494: goto L1c4494;
        case 0x1c44a4: goto L1c44a4;
        case 0x1c44c8: goto L1c44c8;
        case 0x1c44e0: goto L1c44e0;
        case 0x1c42e4: goto L1c42e4;
        case 0x1c4240: goto L1c4240;
        case 0x1c4230: goto L1c4230;
        case 0x1c4580: goto L1c4580;
        case 0x1c4594: goto L1c4594;
        case 0x1c45a8: goto L1c45a8;
        case 0x1c45c4: goto L1c45c4;
        default: break;
        }
        call.open(0x140, saves);
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[21] = r[4];
        r[16] = r[5];
        r[20] = r[6];
        r[4].ud[0] = sx(call.sp() + 0xe0);
        r[5].ud[0] = sx(r[16].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1c4118)) // sceVu0CopyVector
            return;
    L1c4118:
        r[4] = r[20];
        r[5].ud[0] = sx(call.sp() + 0x100);
        if (call.callGuest(8, 0x124670, 0x1c4128)) // CCamera::GetPos
            return;
    L1c4128:
        r[4] = r[20];
        r[5].ud[0] = sx(call.sp() + 0xf0);
        if (call.callGuest(8, 0x124670, 0x1c4138)) // CCamera::GetPos
            return;
    L1c4138:
        r[4].ud[0] = sx(call.sp() + 0xf0);
        r[5] = r[4];
        f[12] = gpWord(call, -0x7f80);
        if (call.callGuest(8, 0x122118, 0x1c414c)) // sceVu0ScaleVectorXYZ
            return;
    L1c414c:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29be48;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1c4168)) // CTextureManager::GetTexture
            return;
    L1c4168:
        r[17] = r[2];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29be58;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1c4188)) // CTextureManager::GetTexture
            return;
    L1c4188:
        r[4].ud[0] = sx(r[21].uw[0] + 0x50);
        r[5] = r[17];
        r[6] = r[2];
        if (call.callGuest(8, 0x161aa0, 0x1c419c)) // C::SetTexture
            return;
    L1c419c:
        r[4].ud[0] = sx(r[21].uw[0] + 0x50);
        if (call.callGuest(8, 0x1617c0, 0x1c41a8)) // CFireOmni::FireCreate
            return;
    L1c41a8:
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[5].ud[0] = sx(r[16].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1c41b8)) // sceVu0CopyVector
            return;
    L1c41b8:
        f[1] = 0x41200000;
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x120) = bozo::fdiv(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x120), f[1]);
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x124) = bozo::fdiv(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x124), f[1]);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x128) = bozo::fdiv(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0x128), f[1]);
        r[2].ud[0] = 0x43200000;
        f[1] = r[2].uw[0];
        f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x100);
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1c41fc)) // fptosi
            return;
    L1c41fc:
        DC_MEMBER(DungeonDrawFireFrame, cameraColumn, call.ram, call.sp() + 0xbc) = r[2].uw[0];
        r[2].ud[0] = 0x43200000;
        f[1] = r[2].uw[0];
        f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x108);
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1c4218)) // fptosi
            return;
    L1c4218:
        r[30] = r[2];
        r[2].ud[0] = 0x467a0000;
        f[20] = r[2].uw[0];
        r[18].ud[0] = sx(r[30].uw[0] - 0x5);
        goto L1c4530;
        for (;;)
        {
        L1c4230:
            r[2].ud[0] = sx(DC_MEMBER(DungeonDrawFireFrame, cameraColumn, call.ram, call.sp() + 0xbc));
            r[17].ud[0] = sx(r[2].uw[0] - 0x5);
            goto L1c4518;
            for (;;)
            {
            L1c4240:
                if (sd(r[18].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[18].ud[0]) < 20 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        if (sd(r[17].ud[0]) >= 0)
                        {
                            r[1].ud[0] = sd(r[17].ud[0]) < 20 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[23].ud[0] = sx((r[17].uw[0] + (((r[18].uw[0] << 2) + r[18].uw[0]) << 2)) << 4);
                                r[4].ud[0] = sx(r[23].uw[0] + r[21].uw[0]);
                                r[22].ud[0] = sx((r[4].uw[0] + 0x1c58) + 0x7ff8);
                                r[3].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[22].uw[0]));
                                r[2].ud[0] = sx(0xffffffff);
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                                    f[2] = DC_MEMBER(DngCell, word08, call.ram, r[1].uw[0] - 0x63a8);
                                    f[1] = bozo::fadd(call.ctx, 0x40400000u, DC_FIELD(DngMap, viewLevel, call.ram, r[21].uw[0]));
                                    r[2].ud[0] = 0x43200000;
                                    f[0] = bozo::fmul(call.ctx, r[2].uw[0], f[1]);
                                    {
                                        const bool c = bozo::ps2f::le(f[2], f[0]);
                                        call.leaveCondition(c);
                                        if (!c)
                                            goto L1c4514;
                                    }
                                    r[16] = {};
                                    goto L1c44e4;
                                    for (;;)
                                    {
                                    L1c42e4:
                                        r[3].ud[0] = sx((r[16].uw[0] << 4) + r[4].uw[0]);
                                        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0) = word(call, r[3].uw[0] + 0x20);
                                        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4) = word(call, r[3].uw[0] + 0x24);
                                        r[19].ud[0] = sx(call.sp() + 0xd8);
                                        DC_MEMBER(FVector, z, call.ram, r[19].uw[0]) = word(call, r[3].uw[0] + 0x28);
                                        DC_MEMBER(FVector, w, call.ram, call.sp() + 0xdc) = 0x3f800000;
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[16].uw[0] + r[4].uw[0]) + 0x80)));
                                        DC_MEMBER(DungeonDrawFireFrame, fireKind, call.ram, call.sp() + 0xc0) = r[2].uw[0];
                                        r[1].ud[0] = sx((r[23].uw[0] + r[21].uw[0]) + 0x10000u);
                                        r[4].ud[0] = sx(DC_MEMBER(DngCell, word04, call.ram, r[1].uw[0] - 0x63ac));
                                        r[3].ud[0] = sx(4u - r[4].uw[0]);
                                        r[3].ud[0] = sx((r[3].uw[0] << 4) - r[3].uw[0]);
                                        f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7f50), bozo::ps2f::fromInt(((r[3].uw[0] << 2) - r[3].uw[0]) << 1));
                                        r[2].ud[0] = 0x43340000;
                                        f[0] = r[2].uw[0];
                                        f[23] = bozo::fdiv(call.ctx, f[1], f[0]);
                                        if (r[4].ud[0] != 0)
                                        {
                                            f[12] = f[23];
                                            if (call.callGuest(8, 0x11d8a0, 0x1c4384)) // sinf
                                                return;
                                        L1c4384:
                                            f[1] = DC_MEMBER(FVector, z, call.ram, r[19].uw[0]) ^ 0x80000000;
                                            f[21] = bozo::fmul(call.ctx, f[1], f[0]);
                                            f[12] = f[23];
                                            if (call.callGuest(8, 0x11d6b0, 0x1c439c)) // cosf
                                                return;
                                        L1c439c:
                                            f[1] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0);
                                            f[0] = bozo::fmul(call.ctx, f[1], f[0]);
                                            f[22] = bozo::fsub(call.ctx, f[21], f[0]);
                                            f[12] = f[23];
                                            if (call.callGuest(8, 0x11d8a0, 0x1c43b4)) // sinf
                                                return;
                                        L1c43b4:
                                            f[1] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0) ^ 0x80000000;
                                            f[21] = bozo::fmul(call.ctx, f[1], f[0]);
                                            f[12] = f[23];
                                            if (call.callGuest(8, 0x11d6b0, 0x1c43cc)) // cosf
                                                return;
                                        L1c43cc:
                                            f[1] = DC_MEMBER(FVector, z, call.ram, r[19].uw[0]);
                                            f[2] = bozo::fadd(call.ctx, f[21], bozo::fmul(call.ctx, f[1], f[0]));
                                            r[2].ud[0] = 0xffffffffbf800000ull;
                                            f[0] = r[2].uw[0];
                                            f[22] = bozo::fmul(call.ctx, f[22], f[0]);
                                        }
                                        else
                                        {
                                            f[22] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0);
                                            f[2] = DC_MEMBER(FVector, z, call.ram, r[19].uw[0]);
                                        }
                                        f[1] = 0x41800000;
                                        f[0] = bozo::fadd(call.ctx, f[22], bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[17].uw[0])));
                                        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0) = f[0];
                                        f[2] = bozo::fadd(call.ctx, f[2], bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[18].uw[0])));
                                        DC_MEMBER(FVector, z, call.ram, r[19].uw[0]) = f[2];
                                        f[3] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4);
                                        f[1] = 0x41200000;
                                        DC_FIELD(DngMap, fireX, call.ram, r[21].uw[0]) = bozo::fmul(call.ctx, f[1], DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0));
                                        DC_FIELD(DngMap, fireY, call.ram, r[21].uw[0]) = bozo::fmul(call.ctx, f[1], f[3]);
                                        f[0] = bozo::fmul(call.ctx, f[1], f[2]);
                                        DC_FIELD(DngMap, fireZ, call.ram, r[21].uw[0]) = f[0];
                                        r[2].ud[0] = 0x3f800000;
                                        DC_FIELD(DngMap, fireW, call.ram, r[21].uw[0]) = r[2].uw[0];
                                        f[12] = r[2].uw[0];
                                        r[2].ud[0] = 0x41700000;
                                        f[13] = r[2].uw[0];
                                        r[4].ud[0] = sx(r[21].uw[0] + 0x50);
                                        r[5].ud[0] = 1;
                                        r[6] = r[5];
                                        r[7] = r[20];
                                        r[8].ud[0] = sx(call.sp() + 0xe0);
                                        r[9].ud[0] = sx(DC_MEMBER(DungeonDrawFireFrame, fireKind, call.ram, call.sp() + 0xc0));
                                        if (call.callGuest(8, 0x161ac0, 0x1c4494)) // CFireOmni::DrawFire
                                            return;
                                    L1c4494:
                                        r[4].ud[0] = sx(call.sp() + 0xf0);
                                        r[5].ud[0] = sx(call.sp() + 0xd0);
                                        if (call.callGuest(8, 0x123590, 0x1c44a4)) // DistVector
                                            return;
                                    L1c44a4:
                                        {
                                            const bool c = bozo::ps2f::lt(f[20], f[0]);
                                            call.leaveCondition(c);
                                            if (c)
                                                goto L1c44e0;
                                        }
                                        f[20] = f[0];
                                        r[4].ud[0] = sx(call.sp() + 0x110);
                                        r[5].ud[0] = sx(call.sp() + 0xd0);
                                        if (call.callGuest(8, 0x121830, 0x1c44c8)) // sceVu0CopyVector
                                            return;
                                    L1c44c8:
                                        r[2].ud[0] = 0x41200000;
                                        f[12] = r[2].uw[0];
                                        r[4].ud[0] = sx(call.sp() + 0x110);
                                        r[5] = r[4];
                                        if (call.callGuest(8, 0x122118, 0x1c44e0)) // sceVu0ScaleVectorXYZ
                                            return;
                                    L1c44e0:
                                        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                                    L1c44e4:
                                        r[3].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[22].uw[0]));
                                        r[2].ud[0] = sx(r[21].uw[0] + (((((r[3].uw[0] << 3) - r[3].uw[0]) << 2) + r[3].uw[0]) << 4));
                                        r[4].ud[0] = sx(r[2].uw[0] + 0x490);
                                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, pointCount, call.ram, r[2].uw[0] + 0x4a2)));
                                        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                        if (r[2].ud[0] == 0)
                                            break;
                                        if (call.checkpoint(32, 0x1c42e4))
                                            return;
                                    }
                                }
                            }
                        }
                    }
                }
            L1c4514:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1c4518:
                r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(DC_MEMBER(DungeonDrawFireFrame, cameraColumn, call.ram, call.sp() + 0xbc) + 0x5)) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c4240))
                    return;
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L1c4530:
            r[2].ud[0] = sd(r[18].ud[0]) < sd(sx(r[30].uw[0] + 0x5)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1c4230))
                return;
        }
        r[2].ud[0] = 0x41f00000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1c45b0;
        }
        f[12] = 0x41200000;
        r[2].ud[0] = 0x43fa0000;
        f[13] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x138);
        r[5].ud[0] = sx(call.sp() + 0x13c);
        r[6].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x15ac00, 0x1c4580)) // SndGetVolPan
            return;
    L1c4580:
        r[4].ud[0] = 0x35;
        f[12] = DC_MEMBER(DungeonDrawFireFrame, soundVolume, call.ram, call.sp() + 0x138);
        r[5] = {};
        if (call.callGuest(8, 0x15aab0, 0x1c4594)) // SndSetSeVolf
            return;
    L1c4594:
        r[4].ud[0] = 0x35;
        f[12] = DC_MEMBER(DungeonDrawFireFrame, soundPan, call.ram, call.sp() + 0x13c);
        r[5] = {};
        if (call.callGuest(8, 0x15ab10, 0x1c45a8)) // SndSetSePanf
            return;
    L1c45a8:
        goto L1c45c4;
    L1c45b0:
        r[4].ud[0] = 0x35;
        r[5] = {};
        r[6] = {};
        if (call.callGuest(8, 0x15a900, 0x1c45c4)) // SndSetSeVol
            return;
    L1c45c4:
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x140, saves);
    }
    DC_RESUMES(0x1c40c0, 0x1c4118, 0x1c4128, 0x1c4138, 0x1c414c, 0x1c4168, 0x1c4188, 0x1c419c, 0x1c41a8, 0x1c41b8,
               0x1c41fc, 0x1c4218, 0x1c4384, 0x1c439c, 0x1c43b4, 0x1c43cc, 0x1c4494, 0x1c44a4, 0x1c44c8, 0x1c44e0,
               0x1c42e4, 0x1c4240, 0x1c4230, 0x1c4580, 0x1c4594, 0x1c45a8, 0x1c45c4);

    // CDungeonMap::DrawRaster(CFrameVu1 *): it calls sceVu0CopyVector, fptosi, sinf, cosf, CFireOmni::DrawRaster.
    DC_ROUTINE(0x1c4610, "DrawRaster__11CDungeonMapFP9CFrameVu1", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {23, 0x90}, {22, 0x80}, {21, 0x70},
                                                                    {20, 0x60}, {19, 0x50}, {18, 0x40}, {17, 0x30},
                                                                    {16, 0x20}};
        switch (call.from)
        {
        case 0x1c4660: goto L1c4660;
        case 0x1c4678: goto L1c4678;
        case 0x1c4694: goto L1c4694;
        case 0x1c47cc: goto L1c47cc;
        case 0x1c47e0: goto L1c47e0;
        case 0x1c47f4: goto L1c47f4;
        case 0x1c4808: goto L1c4808;
        case 0x1c4894: goto L1c4894;
        case 0x1c4754: goto L1c4754;
        case 0x1c46b0: goto L1c46b0;
        case 0x1c46a4: goto L1c46a4;
        default: break;
        }
        call.open(0xc0, saves);
        DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10) = f[24];
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[5].ud[0] = sx(r[5].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1c4660)) // sceVu0CopyVector
            return;
    L1c4660:
        r[2].ud[0] = 0x43200000;
        f[1] = r[2].uw[0];
        f[0] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0);
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1c4678)) // fptosi
            return;
    L1c4678:
        r[23] = r[2];
        r[2].ud[0] = 0x43200000;
        f[1] = r[2].uw[0];
        f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xb8);
        f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x1c4694)) // fptosi
            return;
    L1c4694:
        r[20] = r[2];
        r[19].ud[0] = sx(r[20].uw[0] - 0x4);
        goto L1c48e0;
        for (;;)
        {
        L1c46a4:
            r[18].ud[0] = sx(r[23].uw[0] - 0x4);
            goto L1c48cc;
            for (;;)
            {
            L1c46b0:
                if (sd(r[19].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[19].ud[0]) < 20 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        if (sd(r[18].ud[0]) >= 0)
                        {
                            r[1].ud[0] = sd(r[18].ud[0]) < 20 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[21].ud[0] = sx((r[18].uw[0] + (((r[19].uw[0] << 2) + r[19].uw[0]) << 2)) << 4);
                                r[5].ud[0] = sx(r[21].uw[0] + r[16].uw[0]);
                                r[22].ud[0] = sx((r[5].uw[0] + 0x1c58) + 0x7ff8);
                                r[4].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[22].uw[0]));
                                r[3].ud[0] = sx(0xffffffff);
                                if (r[4].ud[0] != r[3].ud[0])
                                {
                                    r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                                    f[1] = DC_MEMBER(DngCell, word08, call.ram, r[1].uw[0] - 0x63a8);
                                    r[3].ud[0] = 0x43700000;
                                    f[0] = r[3].uw[0];
                                    {
                                        const bool c = bozo::ps2f::le(f[1], f[0]);
                                        call.leaveCondition(c);
                                        if (!c)
                                            goto L1c48c8;
                                    }
                                    r[1].ud[0] = sx(r[5].uw[0] + 0x10000u);
                                    r[4].ud[0] = sx(DC_MEMBER(DngCell, word0C, call.ram, r[1].uw[0] - 0x63a4));
                                    r[3].ud[0] = 1;
                                    if (r[4].ud[0] == r[3].ud[0])
                                    {
                                        r[17] = {};
                                        goto L1c4898;
                                        for (;;)
                                        {
                                        L1c4754:
                                            r[2].ud[0] = sx((r[17].uw[0] << 4) + r[4].uw[0]);
                                            f[20] = word(call, r[2].uw[0] + 0x20);
                                            f[21] = word(call, r[2].uw[0] + 0x24);
                                            f[22] = word(call, r[2].uw[0] + 0x28);
                                            r[1].ud[0] = sx((r[21].uw[0] + r[16].uw[0]) + 0x10000u);
                                            r[4].ud[0] = sx(DC_MEMBER(DngCell, word04, call.ram, r[1].uw[0] - 0x63ac));
                                            r[3].ud[0] = sx(4u - r[4].uw[0]);
                                            r[3].ud[0] = sx((r[3].uw[0] << 4) - r[3].uw[0]);
                                            f[0] = gpWord(call, -0x7f50);
                                            f[1] = bozo::fmul(call.ctx, f[0], bozo::ps2f::fromInt(((r[3].uw[0] << 2) - r[3].uw[0]) << 1));
                                            r[2].ud[0] = 0x43340000;
                                            f[0] = r[2].uw[0];
                                            f[24] = bozo::fdiv(call.ctx, f[1], f[0]);
                                            if (r[4].ud[0] != 0)
                                            {
                                                f[12] = f[24];
                                                if (call.callGuest(8, 0x11d8a0, 0x1c47cc)) // sinf
                                                    return;
                                            L1c47cc:
                                                f[1] = f[22] ^ 0x80000000;
                                                f[23] = bozo::fmul(call.ctx, f[1], f[0]);
                                                f[12] = f[24];
                                                if (call.callGuest(8, 0x11d6b0, 0x1c47e0)) // cosf
                                                    return;
                                            L1c47e0:
                                                f[0] = bozo::fmul(call.ctx, f[20], f[0]);
                                                f[23] = bozo::fsub(call.ctx, f[23], f[0]);
                                                f[12] = f[24];
                                                if (call.callGuest(8, 0x11d8a0, 0x1c47f4)) // sinf
                                                    return;
                                            L1c47f4:
                                                f[1] = f[20] ^ 0x80000000;
                                                f[20] = bozo::fmul(call.ctx, f[1], f[0]);
                                                f[12] = f[24];
                                                if (call.callGuest(8, 0x11d6b0, 0x1c4808)) // cosf
                                                    return;
                                            L1c4808:
                                                f[22] = bozo::fadd(call.ctx, f[20], bozo::fmul(call.ctx, f[22], f[0]));
                                                r[2].ud[0] = 0xffffffffbf800000ull;
                                                f[0] = r[2].uw[0];
                                                f[23] = bozo::fmul(call.ctx, f[23], f[0]);
                                            }
                                            else
                                            {
                                                f[23] = f[20];
                                            }
                                            f[1] = 0x41800000;
                                            f[20] = bozo::fadd(call.ctx, f[23], bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[18].uw[0])));
                                            f[22] = bozo::fadd(call.ctx, f[22], bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[19].uw[0])));
                                            f[1] = 0x41200000;
                                            DC_FIELD(DngMap, fireX, call.ram, r[16].uw[0]) = bozo::fmul(call.ctx, f[1], f[20]);
                                            DC_FIELD(DngMap, fireY, call.ram, r[16].uw[0]) = bozo::fmul(call.ctx, f[1], f[21]);
                                            f[0] = bozo::fmul(call.ctx, f[1], f[22]);
                                            DC_FIELD(DngMap, fireZ, call.ram, r[16].uw[0]) = f[0];
                                            r[2].ud[0] = 0x3f800000;
                                            DC_FIELD(DngMap, fireW, call.ram, r[16].uw[0]) = r[2].uw[0];
                                            r[4].ud[0] = sx(r[16].uw[0] + 0x50);
                                            if (call.callGuest(8, 0x162310, 0x1c4894)) // CFireOmni::DrawRaster
                                                return;
                                        L1c4894:
                                            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
                                        L1c4898:
                                            r[4].ud[0] = sx(DC_MEMBER(DngCell, part, call.ram, r[22].uw[0]));
                                            r[3].ud[0] = sx(r[16].uw[0] + (((((r[4].uw[0] << 3) - r[4].uw[0]) << 2) + r[4].uw[0]) << 4));
                                            r[4].ud[0] = sx(r[3].uw[0] + 0x490);
                                            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_MEMBER(CDungeonParts, pointCount, call.ram, r[3].uw[0] + 0x4a2)));
                                            r[3].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                                            if (r[3].ud[0] == 0)
                                                break;
                                            if (call.checkpoint(32, 0x1c4754))
                                                return;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            L1c48c8:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1c48cc:
                r[3].ud[0] = sd(r[18].ud[0]) < sd(sx(r[23].uw[0] + 0x4)) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c46b0))
                    return;
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1c48e0:
            r[3].ud[0] = sd(r[19].ud[0]) < sd(sx(r[20].uw[0] + 0x4)) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1c46a4))
                return;
        }
        f[24] = DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10);
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x1c4610, 0x1c4660, 0x1c4678, 0x1c4694, 0x1c47cc, 0x1c47e0, 0x1c47f4, 0x1c4808, 0x1c4894, 0x1c4754,
               0x1c46b0, 0x1c46a4);

    // CDungeonMap::DrawItemBox(float *): it calls DistVector, CFrame::SetPosition, sceVu0CopyVector,
    // CFrame::SetRotation, MGDraw.
    DC_ROUTINE(0x1c4de0, "DrawItemBox__11CDungeonMapFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c4ea4: goto L1c4ea4;
        case 0x1c4f08: goto L1c4f08;
        case 0x1c4f24: goto L1c4f24;
        case 0x1c4f6c: goto L1c4f6c;
        case 0x1c4fb4: goto L1c4fb4;
        case 0x1c4fc8: goto L1c4fc8;
        case 0x1c4fdc: goto L1c4fdc;
        case 0x1c4ffc: goto L1c4ffc;
        case 0x1c5018: goto L1c5018;
        case 0x1c5054: goto L1c5054;
        case 0x1c509c: goto L1c509c;
        case 0x1c50b0: goto L1c50b0;
        case 0x1c50c4: goto L1c50c4;
        case 0x1c4e70: goto L1c4e70;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[3].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxTop0, call.ram, r[1].uw[0] - 0x439c));
        if (r[3].ud[0] == 0)
            goto L1c4e2c;
        r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
        r[3].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxModel0, call.ram, r[1].uw[0] - 0x4398));
        if (r[3].ud[0] == 0)
        {
        L1c4e2c:
        }
        else
        {
            r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxModel1, call.ram, r[1].uw[0] - 0x438c));
            if (r[3].ud[0] == 0)
                goto L1c4e5c;
            r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
            r[3].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxTop1, call.ram, r[1].uw[0] - 0x4390));
            if (r[3].ud[0] == 0)
            {
            L1c4e5c:
                goto L1c50d4;
            }
            r[16] = {};
            goto L1c50c8;
            for (;;)
            {
            L1c4e70:
                r[17].ud[0] = sx(r[16].uw[0] << 6);
                r[4].ud[0] = sx(r[17].uw[0] + r[20].uw[0]);
                r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                r[3].ud[0] = sx(DC_MEMBER(DngTreasureBox, used, call.ram, r[1].uw[0] - 0x49a0));
                if (r[3].ud[0] != 0)
                {
                    r[18].ud[0] = sx((r[4].uw[0] + 0x3678) + 0x7ff8);
                    r[4] = r[18];
                    r[5] = r[19];
                    if (call.callGuest(8, 0x123590, 0x1c4ea4)) // DistVector
                        return;
                L1c4ea4:
                    r[3].ud[0] = 0x43200000;
                    f[2] = r[3].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[2], DC_FIELD(DngMap, viewLevel, call.ram, r[20].uw[0]));
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1c50c4;
                    }
                    r[1].ud[0] = sx((r[17].uw[0] + r[20].uw[0]) + 0x10000u);
                    r[4].ud[0] = sx(DC_MEMBER(DngTreasureBox, type, call.ram, r[1].uw[0] - 0x4978));
                    r[3].ud[0] = 1;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        if (r[4].ud[0] != 0)
                        {
                            goto L1c50c4;
                        }
                        r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                        r[4].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxModel0, call.ram, r[1].uw[0] - 0x4398));
                        r[5] = r[18];
                        if (call.callGuest(8, 0x127ee0, 0x1c4f08)) // CFrame::SetPosition
                            return;
                    L1c4f08:
                        r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                        r[2].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxModel0, call.ram, r[1].uw[0] - 0x4398));
                        r[4].ud[0] = sx(call.sp() + 0x60);
                        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                        if (call.callGuest(8, 0x121830, 0x1c4f24)) // sceVu0CopyVector
                            return;
                    L1c4f24:
                        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64), 0x41000000u);
                        f[1] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68);
                        r[2].ud[0] = 0x40a00000;
                        f[0] = bozo::fsub(call.ctx, f[1], r[2].uw[0]);
                        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68) = f[0];
                        r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                        r[4].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxTop0, call.ram, r[1].uw[0] - 0x439c));
                        r[5].ud[0] = sx(call.sp() + 0x60);
                        if (call.callGuest(8, 0x127ee0, 0x1c4f6c)) // CFrame::SetPosition
                            return;
                    L1c4f6c:
                        r[1].ud[0] = sx((r[17].uw[0] + r[20].uw[0]) + 0x10000u);
                        f[13] = 0;
                        f[14] = f[13];
                        f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7f50), DC_MEMBER(DngTreasureBox, angle, call.ram, r[1].uw[0] - 0x4974));
                        r[2].ud[0] = 0x43340000;
                        f[0] = r[2].uw[0];
                        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                        r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                        r[4].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxTop0, call.ram, r[1].uw[0] - 0x439c));
                        if (call.callGuest(8, 0x128dc0, 0x1c4fb4)) // CFrame::SetRotation
                            return;
                    L1c4fb4:
                        r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                        r[4].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxModel0, call.ram, r[1].uw[0] - 0x4398));
                        if (call.callGuest(8, 0x12ed80, 0x1c4fc8)) // MGDraw
                            return;
                    L1c4fc8:
                        r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                        r[4].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxTop0, call.ram, r[1].uw[0] - 0x439c));
                        if (call.callGuest(8, 0x12ed80, 0x1c4fdc)) // MGDraw
                            return;
                    L1c4fdc:
                        goto L1c50c4;
                    }
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[4].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxModel1, call.ram, r[1].uw[0] - 0x438c));
                    r[5] = r[18];
                    if (call.callGuest(8, 0x127ee0, 0x1c4ffc)) // CFrame::SetPosition
                        return;
                L1c4ffc:
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[2].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxModel1, call.ram, r[1].uw[0] - 0x438c));
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[5].ud[0] = sx(r[2].uw[0] + 0x220);
                    if (call.callGuest(8, 0x121830, 0x1c5018)) // sceVu0CopyVector
                        return;
                L1c5018:
                    r[2].ud[0] = 0x40400000;
                    f[1] = r[2].uw[0];
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64) = bozo::fadd(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64), f[1]);
                    f[0] = bozo::fsub(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68), f[1]);
                    DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68) = f[0];
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[4].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxTop1, call.ram, r[1].uw[0] - 0x4390));
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x127ee0, 0x1c5054)) // CFrame::SetPosition
                        return;
                L1c5054:
                    r[1].ud[0] = sx((r[17].uw[0] + r[20].uw[0]) + 0x10000u);
                    f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7f50), DC_MEMBER(DngTreasureBox, angle, call.ram, r[1].uw[0] - 0x4974));
                    r[2].ud[0] = 0x43340000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                    f[13] = 0;
                    f[14] = f[13];
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[4].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxTop1, call.ram, r[1].uw[0] - 0x4390));
                    if (call.callGuest(8, 0x128dc0, 0x1c509c)) // CFrame::SetRotation
                        return;
                L1c509c:
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[4].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxModel1, call.ram, r[1].uw[0] - 0x438c));
                    if (call.callGuest(8, 0x12ed80, 0x1c50b0)) // MGDraw
                        return;
                L1c50b0:
                    r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                    r[4].ud[0] = sx(DC_MEMBER(DngMap, treasureBoxTop1, call.ram, r[1].uw[0] - 0x4390));
                    if (call.callGuest(8, 0x12ed80, 0x1c50c4)) // MGDraw
                        return;
                }
            L1c50c4:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1c50c8:
                r[3].ud[0] = sd(r[16].ud[0]) < 24 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c4e70))
                    return;
            }
        }
    L1c50d4:
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1c4de0, 0x1c4ea4, 0x1c4f08, 0x1c4f24, 0x1c4f6c, 0x1c4fb4, 0x1c4fc8, 0x1c4fdc, 0x1c4ffc, 0x1c5018,
               0x1c5054, 0x1c509c, 0x1c50b0, 0x1c50c4, 0x1c4e70);

    // CDungeonMap::DrawAtraBoll(float *): it calls DistVector, sceVu0CopyVector, sinf, CFrame::SetPosition, MGDraw.
    DC_ROUTINE(0x1c5100, "DrawAtraBoll__11CDungeonMapFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c5178: goto L1c5178;
        case 0x1c51a8: goto L1c51a8;
        case 0x1c51c0: goto L1c51c0;
        case 0x1c51e4: goto L1c51e4;
        case 0x1c51f8: goto L1c51f8;
        case 0x1c5144: goto L1c5144;
        default: break;
        }
        call.open(0x70, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
        r[3].ud[0] = sx(DC_MEMBER(DngMap, atlaBallModel, call.ram, r[1].uw[0] - 0x427c));
        if (r[3].ud[0] != 0)
        {
            r[16] = {};
            goto L1c5234;
            for (;;)
            {
            L1c5144:
                r[17].ud[0] = sx(r[16].uw[0] << 5);
                r[4].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
                r[1].ud[0] = sx(r[4].uw[0] + 0x10000u);
                r[3].ud[0] = sx(DC_MEMBER(DngAtlaBall, active, call.ram, r[1].uw[0] - 0x436c));
                if (r[3].ud[0] != 0)
                {
                    r[20].ud[0] = sx((r[4].uw[0] + 0x3c88) + 0x7ff8);
                    r[4] = r[20];
                    r[5] = r[18];
                    if (call.callGuest(8, 0x123590, 0x1c5178)) // DistVector
                        return;
                L1c5178:
                    r[3].ud[0] = 0x43200000;
                    f[2] = r[3].uw[0];
                    f[1] = bozo::fmul(call.ctx, f[2], DC_FIELD(DngMap, viewLevel, call.ram, r[19].uw[0]));
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1c5230;
                    }
                    r[4].ud[0] = sx(call.sp() + 0x60);
                    r[5] = r[20];
                    if (call.callGuest(8, 0x121830, 0x1c51a8)) // sceVu0CopyVector
                        return;
                L1c51a8:
                    r[2].ud[0] = sx(r[17].uw[0] + r[19].uw[0]);
                    r[17].ud[0] = sx((r[2].uw[0] + 0x3ca0) + 0x7ff8);
                    f[12] = DC_MEMBER(DngAtlaBall, bob, call.ram, r[17].uw[0]);
                    if (call.callGuest(8, 0x11d8a0, 0x1c51c0)) // sinf
                        return;
                L1c51c0:
                    f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64);
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64) = f[0];
                    r[1].ud[0] = sx(r[19].uw[0] + 0x10000u);
                    r[4].ud[0] = sx(DC_MEMBER(DngMap, atlaBallModel, call.ram, r[1].uw[0] - 0x427c));
                    r[5].ud[0] = sx(call.sp() + 0x60);
                    if (call.callGuest(8, 0x127ee0, 0x1c51e4)) // CFrame::SetPosition
                        return;
                L1c51e4:
                    r[1].ud[0] = sx(r[19].uw[0] + 0x10000u);
                    r[4].ud[0] = sx(DC_MEMBER(DngMap, atlaBallModel, call.ram, r[1].uw[0] - 0x427c));
                    if (call.callGuest(8, 0x12ed80, 0x1c51f8)) // MGDraw
                        return;
                L1c51f8:
                    f[1] = DC_MEMBER(DngAtlaBall, bob, call.ram, r[17].uw[0]);
                    r[3].ud[0] = 0x43b40000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1c522c;
                    }
                    f[0] = bozo::fadd(call.ctx, f[1], gpWord(call, -0x7f80));
                    DC_MEMBER(DngAtlaBall, bob, call.ram, r[17].uw[0]) = f[0];
                    goto L1c5230;
                L1c522c:
                    DC_MEMBER(DngAtlaBall, bob, call.ram, r[17].uw[0]) = 0;
                }
            L1c5230:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L1c5234:
                r[1].ud[0] = sx(r[19].uw[0] + 0x10000u);
                r[3].ud[0] = sd(r[16].ud[0]) < sd(sx(DC_MEMBER(DngMap, atlaBallCount, call.ram, r[1].uw[0] - 0x4280))) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c5144))
                    return;
            }
        }
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1c5100, 0x1c5178, 0x1c51a8, 0x1c51c0, 0x1c51e4, 0x1c51f8, 0x1c5144);

    // CDungeonMap::CreateCollision(CCPoly *, CBoxVu0, int): it calls sceVu0CopyVector, DistVector, CFrame::SetPosition,
    // CFrame::PickUpNearPoly.
    DC_ROUTINE(0x1c5270, "CreateCollision__11CDungeonMapFP6CCPoly7CBoxVu0i", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1c52c8: goto L1c52c8;
        case 0x1c531c: goto L1c531c;
        case 0x1c5348: goto L1c5348;
        case 0x1c5368: goto L1c5368;
        case 0x1c52e8: goto L1c52e8;
        default: break;
        }
        call.open(0xa0, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[7];
        r[4].ud[0] = sx(call.sp() + 0x70);
        lq(call.ram, r[6].uw[0], &r[3]);
        lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
        sq(call.ram, r[4].uw[0], &r[3]);
        sq(call.ram, (r[4].uw[0] + 0x10), &r[2]);
        r[1].ud[0] = 0x1ea0000;
        r[2].ud[0] = sx(charaMain(call.ram).rootFrame);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(r[2].uw[0] + 0x220);
        if (call.callGuest(8, 0x121830, 0x1c52c8)) // sceVu0CopyVector
            return;
    L1c52c8:
        r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
        r[16].ud[0] = sx(DC_MEMBER(DngMap, atlaBallCollision, call.ram, r[1].uw[0] - 0x4278));
        if (r[16].ud[0] != 0)
        {
            r[17] = {};
            goto L1c5370;
            for (;;)
            {
            L1c52e8:
                r[3].ud[0] = sx((r[17].uw[0] << 5) + r[20].uw[0]);
                r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
                r[2].ud[0] = sx(DC_MEMBER(DngAtlaBall, active, call.ram, r[1].uw[0] - 0x436c));
                if (r[2].ud[0] != 0)
                {
                    r[21].ud[0] = sx((r[3].uw[0] + 0x3c88) + 0x7ff8);
                    r[4] = r[21];
                    r[5].ud[0] = sx(call.sp() + 0x90);
                    if (call.callGuest(8, 0x123590, 0x1c531c)) // DistVector
                        return;
                L1c531c:
                    r[2].ud[0] = 0x43c80000;
                    f[1] = r[2].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[0], f[1]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1c536c;
                    }
                    r[4] = r[16];
                    r[5] = r[21];
                    if (call.callGuest(8, 0x127ee0, 0x1c5348)) // CFrame::SetPosition
                        return;
                L1c5348:
                    r[2].ud[0] = sx(((r[18].uw[0] << 2) + r[18].uw[0]) << 4);
                    r[5].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
                    r[4] = r[16];
                    r[6].ud[0] = sx(call.sp() + 0x70);
                    if (call.callGuest(8, 0x12a390, 0x1c5368)) // C::PickUpNearPoly
                        return;
                L1c5368:
                    r[18].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
                }
            L1c536c:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1c5370:
                r[1].ud[0] = sx(r[20].uw[0] + 0x10000u);
                r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(DC_MEMBER(DngMap, atlaBallCount, call.ram, r[1].uw[0] - 0x4280))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c52e8))
                    return;
            }
            r[2] = r[18];
        }
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1c5270, 0x1c52c8, 0x1c531c, 0x1c5348, 0x1c5368, 0x1c52e8);

    // buildRoom(int, int, int, int, int): a leaf (no calls).
    DC_ROUTINE(0x1c53c0, "buildRoom__Fiiiii", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x1c53dc: goto L1c53dc;
        case 0x1c53d0: goto L1c53d0;
        case 0x1c54a4: goto L1c54a4;
        case 0x1c5498: goto L1c5498;
        default: break;
        }
        r[2].ud[0] = 1;
        r[9].ud[0] = sx(0xffffffff);
        goto L1c546c;
        for (;;)
        {
        L1c53d0:
            r[3].ud[0] = sx(0xffffffff);
            goto L1c5458;
            for (;;)
            {
            L1c53dc:
                r[10].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                if (sd(r[10].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[10].ud[0]) < 20 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[11].ud[0] = sx(r[9].uw[0] + r[5].uw[0]);
                        if (sd(r[11].ud[0]) >= 0)
                        {
                            r[1].ud[0] = sd(r[11].ud[0]) < 20 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[11].ud[0] = sx(r[3].uw[0] + (r[4].uw[0] + (((r[11].uw[0] << 2) + r[11].uw[0]) << 2)));
                                r[10].ud[0] = 0x1d50000;
                                r[10].ud[0] = sx(0x1d56da0u + (((((r[11].uw[0] << 3) + r[11].uw[0]) << 1) + r[11].uw[0]) << 2));
                                r[11].ud[0] = sx(DC_FIELD(BuildMapCell, kind, call.ram, r[10].uw[0]));
                                r[10].ud[0] = sx(0xffffffff);
                                if (r[11].ud[0] != r[10].ud[0])
                                {
                                    r[2] = {};
                                }
                            }
                        }
                    }
                }
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L1c5458:
                r[10].ud[0] = sd(r[3].ud[0]) < sd(sx(r[6].uw[0] + 0x2)) ? 1 : 0;
                if (r[10].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c53dc))
                    return;
            }
            r[9].ud[0] = sx(r[9].uw[0] + 0x1);
        L1c546c:
            r[3].ud[0] = sd(r[9].ud[0]) < sd(sx(r[7].uw[0] + 0x2)) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1c53d0))
                return;
        }
        if (r[2].ud[0] == 0)
        {
        }
        else
        {
            r[9] = {};
            goto L1c552c;
            for (;;)
            {
            L1c5498:
                r[3] = {};
                goto L1c551c;
                for (;;)
                {
                L1c54a4:
                    r[10].ud[0] = sx(r[5].uw[0] + r[9].uw[0]);
                    r[10].ud[0] = sx(r[3].uw[0] + (r[4].uw[0] + (((r[10].uw[0] << 2) + r[10].uw[0]) << 2)));
                    r[12].ud[0] = sx(((((r[10].uw[0] << 3) + r[10].uw[0]) << 1) + r[10].uw[0]) << 2);
                    r[2].ud[0] = 0x1d50000;
                    r[2].ud[0] = sx(0x1d56da0u + r[12].uw[0]);
                    DC_FIELD(BuildMapCell, kind, call.ram, r[2].uw[0]) = 0x11;
                    r[11].ud[0] = 1;
                    r[2].ud[0] = 0x1d50000;
                    r[10].ud[0] = sx(0x1d56da8u + r[12].uw[0]);
                    DC_ELEMENT(BuildMapCell, rooms, call.ram, (r[8].uw[0] << 2) + r[10].uw[0]) = r[11].uw[0];
                    r[2].ud[0] = 0x1d50000;
                    r[10].ud[0] = sx(0x1d56de8u + r[12].uw[0]);
                    r[2].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[10].uw[0])) | 0x1;
                    DC_MEMBER(BuildMapCell, flags, call.ram, r[10].uw[0]) = r[2].uw[0];
                    r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                L1c551c:
                    r[2].ud[0] = sd(r[3].ud[0]) < sd(r[6].ud[0]) ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1c54a4))
                        return;
                }
                r[9].ud[0] = sx(r[9].uw[0] + 0x1);
            L1c552c:
                r[2].ud[0] = sd(r[9].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c5498))
                    return;
            }
            r[2].ud[0] = 1;
        }
        return;
    }
    DC_RESUMES(0x1c53c0, 0x1c53dc, 0x1c53d0, 0x1c54a4, 0x1c5498);

    // mapPartsFilter(): it calls rand.
    DC_ROUTINE(0x1c5550, "mapPartsFilter__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1c5760: goto L1c5760;
        case 0x1c585c: goto L1c585c;
        case 0x1c5a3c: goto L1c5a3c;
        case 0x1c5bb4: goto L1c5bb4;
        case 0x1c5c5c: goto L1c5c5c;
        case 0x1c5e80: goto L1c5e80;
        case 0x1c6020: goto L1c6020;
        case 0x1c5580: goto L1c5580;
        case 0x1c5574: goto L1c5574;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = {};
        goto L1c6100;
        for (;;)
        {
        L1c5574:
            r[18] = {};
            goto L1c60f0;
            for (;;)
            {
            L1c5580:
                r[4].ud[0] = sx(r[18].uw[0] + (((r[19].uw[0] << 2) + r[19].uw[0]) << 2));
                r[16].ud[0] = sx(((((r[4].uw[0] << 3) + r[4].uw[0]) << 1) + r[4].uw[0]) << 2);
                r[3].ud[0] = 0x1d50000;
                r[17].ud[0] = sx(0x1d56de8u + r[16].uw[0]);
                r[4].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[17].uw[0])) & 0x2;
                r[3].ud[0] = 2;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0xf;
                    r[5].ud[0] = sx(r[19].uw[0] - 0x1);
                    r[5].ud[0] = sx(r[18].uw[0] + (((r[5].uw[0] << 2) + r[5].uw[0]) << 2));
                    r[10].ud[0] = sx(((((r[5].uw[0] << 3) + r[5].uw[0]) << 1) + r[5].uw[0]) << 2);
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(0x1d56de8u + r[10].uw[0]);
                    r[3].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[3].uw[0]));
                    r[6].ud[0] = sx(r[19].uw[0] + 0x1);
                    r[6].ud[0] = sx(r[18].uw[0] + (((r[6].uw[0] << 2) + r[6].uw[0]) << 2));
                    r[11].ud[0] = sx(((((r[6].uw[0] << 3) + r[6].uw[0]) << 1) + r[6].uw[0]) << 2);
                    r[5].ud[0] = 0x1d50000;
                    r[5].ud[0] = sx(0x1d56de8u + r[11].uw[0]);
                    r[5].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[5].uw[0]));
                    r[6].ud[0] = 0x1d50000;
                    r[6].ud[0] = sx(0x1d56e34u + r[16].uw[0]);
                    r[6].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[6].uw[0]));
                    r[7].ud[0] = 0x1d50000;
                    r[7].ud[0] = sx(0x1d56d9cu + r[16].uw[0]);
                    r[7].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[7].uw[0]));
                    r[8].ud[0] = 1;
                    r[9].ud[0] = r[3].ud[0] & 0x5;
                    if (r[9].ud[0] == r[8].ud[0])
                    {
                        r[8] = {};
                    }
                    r[3].ud[0] = r[3].ud[0] & 0x180;
                    if (r[3].ud[0] != 0)
                    {
                        r[3].ud[0] = 0x1d50000;
                        r[3].ud[0] = sx(0x1d56da4u + r[10].uw[0]);
                        r[3].ud[0] = sx(DC_MEMBER(BuildMapCell, word04, call.ram, r[3].uw[0]));
                        if (r[3].ud[0] != 0)
                        {
                            r[8] = {};
                        }
                    }
                    r[9].ud[0] = 1;
                    r[3].ud[0] = r[5].ud[0] & 0x5;
                    if (r[3].ud[0] == r[9].ud[0])
                    {
                        r[9] = {};
                    }
                    r[3].ud[0] = r[5].ud[0] & 0x180;
                    if (r[3].ud[0] != 0)
                    {
                        r[3].ud[0] = 0x1d50000;
                        r[3].ud[0] = sx(0x1d56da4u + r[11].uw[0]);
                        r[5].ud[0] = sx(DC_MEMBER(BuildMapCell, word04, call.ram, r[3].uw[0]));
                        r[3].ud[0] = 2;
                        if (r[5].ud[0] != r[3].ud[0])
                        {
                            r[9] = {};
                        }
                    }
                    r[5].ud[0] = 1;
                    r[3].ud[0] = r[6].ud[0] & 0x5;
                    if (r[3].ud[0] == r[5].ud[0])
                    {
                        r[5] = {};
                    }
                    r[3].ud[0] = r[6].ud[0] & 0x180;
                    if (r[3].ud[0] != 0)
                    {
                        r[3].ud[0] = 0x1d50000;
                        r[3].ud[0] = sx(0x1d56df0u + r[16].uw[0]);
                        r[6].ud[0] = sx(DC_MEMBER(BuildMapCell, word04, call.ram, r[3].uw[0]));
                        r[3].ud[0] = 1;
                        if (r[6].ud[0] != r[3].ud[0])
                        {
                            r[5] = {};
                        }
                    }
                    r[6].ud[0] = 1;
                    r[3].ud[0] = r[7].ud[0] & 0x5;
                    if (r[3].ud[0] == r[6].ud[0])
                    {
                        r[6] = {};
                    }
                    r[3].ud[0] = r[7].ud[0] & 0x180;
                    if (r[3].ud[0] != 0)
                    {
                        r[3].ud[0] = 0x1d50000;
                        r[3].ud[0] = sx(0x1d56d58u + r[16].uw[0]);
                        r[7].ud[0] = sx(word(call, r[3].uw[0]));
                        r[3].ud[0] = 3;
                        if (r[7].ud[0] != r[3].ud[0])
                        {
                            r[6] = {};
                        }
                    }
                    r[3] = {};
                    goto L1c5844;
                    for (;;)
                    {
                    L1c5760:
                        r[7].ud[0] = 0x1d50000;
                        r[12].ud[0] = sx(0x1d56da8u + r[16].uw[0]);
                        r[7].ud[0] = sx(r[3].uw[0] << 2);
                        r[12].ud[0] = sx(DC_ELEMENT(BuildMapCell, rooms, call.ram, r[7].uw[0] + r[12].uw[0]));
                        r[13].ud[0] = 1;
                        if (r[12].ud[0] == r[13].ud[0])
                        {
                            r[12].ud[0] = 0x1d50000;
                            r[12].ud[0] = sx(0x1d56da8u + r[10].uw[0]);
                            r[12].ud[0] = sx(DC_ELEMENT(BuildMapCell, rooms, call.ram, r[7].uw[0] + r[12].uw[0]));
                            if (r[12].ud[0] == r[13].ud[0])
                            {
                                if (r[8].ud[0] != 0)
                                {
                                    r[12].ud[0] = sx(0xfffffffe);
                                    r[4].ud[0] = r[4].ud[0] & r[12].ud[0];
                                }
                            }
                            r[12].ud[0] = 0x1d50000;
                            r[12].ud[0] = sx(0x1d56da8u + r[11].uw[0]);
                            r[13].ud[0] = sx(DC_ELEMENT(BuildMapCell, rooms, call.ram, r[7].uw[0] + r[12].uw[0]));
                            r[12].ud[0] = 1;
                            if (r[13].ud[0] == r[12].ud[0])
                            {
                                if (r[9].ud[0] != 0)
                                {
                                    r[12].ud[0] = sx(0xfffffff7);
                                    r[4].ud[0] = r[4].ud[0] & r[12].ud[0];
                                }
                            }
                            r[12].ud[0] = 0x1d50000;
                            r[12].ud[0] = sx(0x1d56df4u + r[16].uw[0]);
                            r[13].ud[0] = sx(word(call, r[7].uw[0] + r[12].uw[0]));
                            r[12].ud[0] = 1;
                            if (r[13].ud[0] == r[12].ud[0])
                            {
                                if (r[5].ud[0] != 0)
                                {
                                    r[12].ud[0] = sx(0xfffffffd);
                                    r[4].ud[0] = r[4].ud[0] & r[12].ud[0];
                                }
                            }
                            r[12].ud[0] = 0x1d50000;
                            r[12].ud[0] = sx(0x1d56d5cu + r[16].uw[0]);
                            r[12].ud[0] = sx(word(call, r[7].uw[0] + r[12].uw[0]));
                            r[7].ud[0] = 1;
                            if (r[12].ud[0] == r[7].ud[0])
                            {
                                if (r[6].ud[0] != 0)
                                {
                                    r[7].ud[0] = sx(0xfffffffb);
                                    r[4].ud[0] = r[4].ud[0] & r[7].ud[0];
                                }
                            }
                        }
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L1c5844:
                        r[7].ud[0] = sd(r[3].ud[0]) < 16 ? 1 : 0;
                        if (r[7].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1c5760))
                            return;
                    }
                    r[3] = {};
                    goto L1c58c4;
                    for (;;)
                    {
                    L1c585c:
                        r[7].ud[0] = sx(((r[3].uw[0] << 1) + r[3].uw[0]) << 2);
                        r[5].ud[0] = 0x280000;
                        r[5].ud[0] = sx(0x279ee0u + r[7].uw[0]);
                        r[5].ud[0] = sx(DC_MEMBER(PartsFilterRule, from, call.ram, r[5].uw[0]));
                        if (r[4].ud[0] == r[5].ud[0])
                        {
                            r[5].ud[0] = 0x280000;
                            r[5].ud[0] = sx(0x279ee4u + r[7].uw[0]);
                            r[6].ud[0] = sx(DC_MEMBER(PartsFilterRule, kind, call.ram, r[5].uw[0]));
                            r[5].ud[0] = 0x1d50000;
                            r[5].ud[0] = sx(0x1d56da0u + r[16].uw[0]);
                            DC_FIELD(BuildMapCell, kind, call.ram, r[5].uw[0]) = r[6].uw[0];
                            r[5].ud[0] = 0x280000;
                            r[5].ud[0] = sx(0x279ee8u + r[7].uw[0]);
                            r[6].ud[0] = sx(DC_MEMBER(PartsFilterRule, word04, call.ram, r[5].uw[0]));
                            r[5].ud[0] = 0x1d50000;
                            r[5].ud[0] = sx(0x1d56da4u + r[16].uw[0]);
                            DC_MEMBER(BuildMapCell, word04, call.ram, r[5].uw[0]) = r[6].uw[0];
                        }
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L1c58c4:
                        r[5].ud[0] = sd(r[3].ud[0]) < 15 ? 1 : 0;
                        if (r[5].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1c585c))
                            return;
                    }
                }
                r[4].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[17].uw[0])) & 0x1;
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0xf;
                    if (r[19].ud[0] != 0)
                    {
                        r[5].ud[0] = sx(r[19].uw[0] - 0x1);
                        r[5].ud[0] = sx(r[18].uw[0] + (((r[5].uw[0] << 2) + r[5].uw[0]) << 2));
                        r[5].ud[0] = sx(((((r[5].uw[0] << 3) + r[5].uw[0]) << 1) + r[5].uw[0]) << 2);
                        r[3].ud[0] = 0x1d50000;
                        r[3].ud[0] = sx(0x1d56de8u + r[5].uw[0]);
                        r[3].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[3].uw[0])) & 0x1;
                    }
                    else
                    {
                        r[3] = {};
                    }
                    r[5].ud[0] = 0x13;
                    if (r[19].ud[0] != r[5].ud[0])
                    {
                        r[6].ud[0] = sx(r[19].uw[0] + 0x1);
                        r[6].ud[0] = sx(r[18].uw[0] + (((r[6].uw[0] << 2) + r[6].uw[0]) << 2));
                        r[6].ud[0] = sx(((((r[6].uw[0] << 3) + r[6].uw[0]) << 1) + r[6].uw[0]) << 2);
                        r[5].ud[0] = 0x1d50000;
                        r[5].ud[0] = sx(0x1d56de8u + r[6].uw[0]);
                        r[5].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[5].uw[0])) & 0x1;
                    }
                    else
                    {
                        r[5] = {};
                    }
                    r[6].ud[0] = 0x13;
                    if (r[18].ud[0] != r[6].ud[0])
                    {
                        r[6].ud[0] = 0x1d50000;
                        r[6].ud[0] = sx(0x1d56e34u + r[16].uw[0]);
                        r[6].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[6].uw[0])) & 0x1;
                    }
                    else
                    {
                        r[6] = {};
                    }
                    if (r[18].ud[0] != 0)
                    {
                        r[7].ud[0] = 0x1d50000;
                        r[7].ud[0] = sx(0x1d56d9cu + r[16].uw[0]);
                        r[7].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[7].uw[0])) & 0x1;
                    }
                    else
                    {
                        r[7] = {};
                    }
                    r[8].ud[0] = 1;
                    if (r[3].ud[0] == r[8].ud[0])
                    {
                        r[3].ud[0] = sx(0xfffffffe);
                        r[4].ud[0] = r[4].ud[0] & r[3].ud[0];
                    }
                    r[3].ud[0] = 1;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[3].ud[0] = sx(0xfffffff7);
                        r[4].ud[0] = r[4].ud[0] & r[3].ud[0];
                    }
                    r[3].ud[0] = 1;
                    if (r[6].ud[0] == r[3].ud[0])
                    {
                        r[3].ud[0] = sx(0xfffffffd);
                        r[4].ud[0] = r[4].ud[0] & r[3].ud[0];
                    }
                    r[3].ud[0] = 1;
                    if (r[7].ud[0] == r[3].ud[0])
                    {
                        r[3].ud[0] = sx(0xfffffffb);
                        r[4].ud[0] = r[4].ud[0] & r[3].ud[0];
                    }
                    r[3] = {};
                    goto L1c5aa4;
                    for (;;)
                    {
                    L1c5a3c:
                        r[7].ud[0] = sx(((r[3].uw[0] << 1) + r[3].uw[0]) << 2);
                        r[5].ud[0] = 0x280000;
                        r[5].ud[0] = sx(0x279fa0u + r[7].uw[0]);
                        r[5].ud[0] = sx(DC_MEMBER(PartsFilterRule, from, call.ram, r[5].uw[0]));
                        if (r[4].ud[0] == r[5].ud[0])
                        {
                            r[5].ud[0] = 0x280000;
                            r[5].ud[0] = sx(0x279fa4u + r[7].uw[0]);
                            r[6].ud[0] = sx(DC_MEMBER(PartsFilterRule, kind, call.ram, r[5].uw[0]));
                            r[5].ud[0] = 0x1d50000;
                            r[5].ud[0] = sx(0x1d56da0u + r[16].uw[0]);
                            DC_FIELD(BuildMapCell, kind, call.ram, r[5].uw[0]) = r[6].uw[0];
                            r[5].ud[0] = 0x280000;
                            r[5].ud[0] = sx(0x279fa8u + r[7].uw[0]);
                            r[6].ud[0] = sx(DC_MEMBER(PartsFilterRule, word04, call.ram, r[5].uw[0]));
                            r[5].ud[0] = 0x1d50000;
                            r[5].ud[0] = sx(0x1d56da4u + r[16].uw[0]);
                            DC_MEMBER(BuildMapCell, word04, call.ram, r[5].uw[0]) = r[6].uw[0];
                        }
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L1c5aa4:
                        r[5].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
                        if (r[5].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1c5a3c))
                            return;
                    }
                }
                r[4].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[17].uw[0])) & 0x404;
                r[3].ud[0] = 4;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[4] = {};
                    r[5].ud[0] = sx(r[19].uw[0] - 0x1);
                    r[5].ud[0] = sx(r[18].uw[0] + (((r[5].uw[0] << 2) + r[5].uw[0]) << 2));
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(0x1d56de8u + (((((r[5].uw[0] << 3) + r[5].uw[0]) << 1) + r[5].uw[0]) << 2));
                    r[5].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[3].uw[0])) & 0x1;
                    r[3].ud[0] = 1;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x1;
                    }
                    r[5].ud[0] = sx(r[19].uw[0] + 0x1);
                    r[5].ud[0] = sx(r[18].uw[0] + (((r[5].uw[0] << 2) + r[5].uw[0]) << 2));
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(0x1d56de8u + (((((r[5].uw[0] << 3) + r[5].uw[0]) << 1) + r[5].uw[0]) << 2));
                    r[5].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[3].uw[0])) & 0x1;
                    r[3].ud[0] = 1;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x8;
                    }
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(0x1d56e34u + r[16].uw[0]);
                    r[5].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[3].uw[0])) & 0x1;
                    r[3].ud[0] = 1;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x2;
                    }
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(0x1d56d9cu + r[16].uw[0]);
                    r[5].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[3].uw[0])) & 0x1;
                    r[3].ud[0] = 1;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x4;
                    }
                    r[3] = {};
                    goto L1c5bfc;
                    for (;;)
                    {
                    L1c5bb4:
                        r[6].ud[0] = sx(((r[3].uw[0] << 1) + r[3].uw[0]) << 2);
                        r[5].ud[0] = 0x280000;
                        r[5].ud[0] = sx(0x279eb0u + r[6].uw[0]);
                        r[5].ud[0] = sx(DC_MEMBER(PartsFilterRule, from, call.ram, r[5].uw[0]));
                        if (r[4].ud[0] == r[5].ud[0])
                        {
                            r[5].ud[0] = 0x280000;
                            r[5].ud[0] = sx(0x279eb4u + r[6].uw[0]);
                            r[6].ud[0] = sx(DC_MEMBER(PartsFilterRule, kind, call.ram, r[5].uw[0]));
                            r[5].ud[0] = 0x1d50000;
                            r[5].ud[0] = sx(0x1d56da0u + r[16].uw[0]);
                            DC_FIELD(BuildMapCell, kind, call.ram, r[5].uw[0]) = r[6].uw[0];
                        }
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L1c5bfc:
                        r[5].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                        if (r[5].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1c5bb4))
                            return;
                    }
                }
                r[4].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[17].uw[0])) & 0x8;
                r[3].ud[0] = 8;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x20;
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(0x1d56da0u + r[16].uw[0]);
                    DC_FIELD(BuildMapCell, kind, call.ram, r[3].uw[0]) = r[4].uw[0];
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(0x1d56da4u + r[16].uw[0]);
                    DC_MEMBER(BuildMapCell, word04, call.ram, r[3].uw[0]) = 0;
                }
                r[4].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[17].uw[0])) & 0x40;
                r[3].ud[0] = 0x40;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    if (call.callGuest(8, 0x1046f8, 0x1c5c5c)) // rand
                        return;
                L1c5c5c:
                    f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x42c80000u, bozo::ps2f::fromInt(r[2].uw[0])), 0x4f000000u);
                    r[3].ud[0] = 0x42480000;
                    f[0] = r[3].uw[0];
                    {
                        const bool c = bozo::ps2f::le(f[1], f[0]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L1c5cc0;
                    }
                    r[4].ud[0] = 0x2d;
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(0x1d56da0u + r[16].uw[0]);
                    DC_FIELD(BuildMapCell, kind, call.ram, r[3].uw[0]) = r[4].uw[0];
                    goto L1c5cd4;
                L1c5cc0:
                    r[4].ud[0] = 0x2e;
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(0x1d56da0u + r[16].uw[0]);
                    DC_FIELD(BuildMapCell, kind, call.ram, r[3].uw[0]) = r[4].uw[0];
                L1c5cd4:
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(0x1d56da4u + r[16].uw[0]);
                    DC_MEMBER(BuildMapCell, word04, call.ram, r[3].uw[0]) = 0;
                }
                r[4].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[17].uw[0])) & 0x10;
                r[3].ud[0] = 0x10;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[4] = {};
                    r[7] = {};
                    r[6] = {};
                    r[5] = {};
                    r[3] = {};
                    if (r[19].ud[0] != 0)
                    {
                        r[8].ud[0] = sx(r[19].uw[0] - 0x1);
                        r[8].ud[0] = sx(r[18].uw[0] + (((r[8].uw[0] << 2) + r[8].uw[0]) << 2));
                        r[8].ud[0] = sx(((((r[8].uw[0] << 3) + r[8].uw[0]) << 1) + r[8].uw[0]) << 2);
                        r[3].ud[0] = 0x1d50000;
                        r[3].ud[0] = sx(0x1d56de8u + r[8].uw[0]);
                        r[3].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[3].uw[0]));
                    }
                    r[8].ud[0] = 0x13;
                    if (r[19].ud[0] != r[8].ud[0])
                    {
                        r[8].ud[0] = sx(r[19].uw[0] + 0x1);
                        r[8].ud[0] = sx(r[18].uw[0] + (((r[8].uw[0] << 2) + r[8].uw[0]) << 2));
                        r[8].ud[0] = sx(((((r[8].uw[0] << 3) + r[8].uw[0]) << 1) + r[8].uw[0]) << 2);
                        r[5].ud[0] = 0x1d50000;
                        r[5].ud[0] = sx(0x1d56de8u + r[8].uw[0]);
                        r[5].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[5].uw[0]));
                    }
                    r[8].ud[0] = 0x13;
                    if (r[18].ud[0] != r[8].ud[0])
                    {
                        r[6].ud[0] = 0x1d50000;
                        r[6].ud[0] = sx(0x1d56e34u + r[16].uw[0]);
                        r[6].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[6].uw[0]));
                    }
                    if (r[18].ud[0] != 0)
                    {
                        r[7].ud[0] = 0x1d50000;
                        r[7].ud[0] = sx(0x1d56d9cu + r[16].uw[0]);
                        r[7].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[7].uw[0]));
                    }
                    r[9].ud[0] = r[3].ud[0] & 0x10;
                    r[8].ud[0] = 0x10;
                    if (r[9].ud[0] == r[8].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x1;
                    }
                    r[9].ud[0] = r[5].ud[0] & 0x10;
                    r[8].ud[0] = 0x10;
                    if (r[9].ud[0] == r[8].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x8;
                    }
                    r[9].ud[0] = r[6].ud[0] & 0x10;
                    r[8].ud[0] = 0x10;
                    if (r[9].ud[0] == r[8].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x2;
                    }
                    r[9].ud[0] = r[7].ud[0] & 0x10;
                    r[8].ud[0] = 0x10;
                    if (r[9].ud[0] == r[8].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x4;
                    }
                    r[8].ud[0] = r[3].ud[0] & 0x1;
                    r[3].ud[0] = 1;
                    if (r[8].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x10;
                    }
                    r[5].ud[0] = r[5].ud[0] & 0x1;
                    r[3].ud[0] = 1;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x80;
                    }
                    r[5].ud[0] = r[6].ud[0] & 0x1;
                    r[3].ud[0] = 1;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x20;
                    }
                    r[5].ud[0] = r[7].ud[0] & 0x1;
                    r[3].ud[0] = 1;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x40;
                    }
                    r[3] = {};
                    goto L1c5ec8;
                    for (;;)
                    {
                    L1c5e80:
                        r[6].ud[0] = sx(((r[3].uw[0] << 1) + r[3].uw[0]) << 2);
                        r[5].ud[0] = 0x280000;
                        r[5].ud[0] = sx(0x27a000u + r[6].uw[0]);
                        r[5].ud[0] = sx(DC_MEMBER(PartsFilterRule, from, call.ram, r[5].uw[0]));
                        if (r[4].ud[0] == r[5].ud[0])
                        {
                            r[5].ud[0] = 0x280000;
                            r[5].ud[0] = sx(0x27a004u + r[6].uw[0]);
                            r[6].ud[0] = sx(DC_MEMBER(PartsFilterRule, kind, call.ram, r[5].uw[0]));
                            r[5].ud[0] = 0x1d50000;
                            r[5].ud[0] = sx(0x1d56da0u + r[16].uw[0]);
                            DC_FIELD(BuildMapCell, kind, call.ram, r[5].uw[0]) = r[6].uw[0];
                        }
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L1c5ec8:
                        r[5].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
                        if (r[5].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1c5e80))
                            return;
                    }
                }
                r[4].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[17].uw[0])) & 0x20;
                r[3].ud[0] = 0x20;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[4] = {};
                    r[7] = {};
                    r[6] = {};
                    r[5] = {};
                    r[3] = {};
                    if (r[19].ud[0] != 0)
                    {
                        r[8].ud[0] = sx(r[19].uw[0] - 0x1);
                        r[8].ud[0] = sx(r[18].uw[0] + (((r[8].uw[0] << 2) + r[8].uw[0]) << 2));
                        r[8].ud[0] = sx(((((r[8].uw[0] << 3) + r[8].uw[0]) << 1) + r[8].uw[0]) << 2);
                        r[3].ud[0] = 0x1d50000;
                        r[3].ud[0] = sx(0x1d56de8u + r[8].uw[0]);
                        r[3].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[3].uw[0]));
                    }
                    r[8].ud[0] = 0x13;
                    if (r[19].ud[0] != r[8].ud[0])
                    {
                        r[8].ud[0] = sx(r[19].uw[0] + 0x1);
                        r[8].ud[0] = sx(r[18].uw[0] + (((r[8].uw[0] << 2) + r[8].uw[0]) << 2));
                        r[8].ud[0] = sx(((((r[8].uw[0] << 3) + r[8].uw[0]) << 1) + r[8].uw[0]) << 2);
                        r[5].ud[0] = 0x1d50000;
                        r[5].ud[0] = sx(0x1d56de8u + r[8].uw[0]);
                        r[5].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[5].uw[0]));
                    }
                    r[8].ud[0] = 0x13;
                    if (r[18].ud[0] != r[8].ud[0])
                    {
                        r[6].ud[0] = 0x1d50000;
                        r[6].ud[0] = sx(0x1d56e34u + r[16].uw[0]);
                        r[6].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[6].uw[0]));
                    }
                    if (r[18].ud[0] != 0)
                    {
                        r[7].ud[0] = 0x1d50000;
                        r[7].ud[0] = sx(0x1d56d9cu + r[16].uw[0]);
                        r[7].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[7].uw[0]));
                    }
                    r[8].ud[0] = r[3].ud[0] & 0x10;
                    r[3].ud[0] = 0x10;
                    if (r[8].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x1;
                    }
                    r[5].ud[0] = r[5].ud[0] & 0x10;
                    r[3].ud[0] = 0x10;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x8;
                    }
                    r[5].ud[0] = r[6].ud[0] & 0x10;
                    r[3].ud[0] = 0x10;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x2;
                    }
                    r[5].ud[0] = r[7].ud[0] & 0x10;
                    r[3].ud[0] = 0x10;
                    if (r[5].ud[0] == r[3].ud[0])
                    {
                        r[4].ud[0] = r[4].ud[0] | 0x4;
                    }
                    r[3] = {};
                    goto L1c6068;
                    for (;;)
                    {
                    L1c6020:
                        r[6].ud[0] = sx(((r[3].uw[0] << 1) + r[3].uw[0]) << 2);
                        r[5].ud[0] = 0x280000;
                        r[5].ud[0] = sx(0x27a050u + r[6].uw[0]);
                        r[5].ud[0] = sx(DC_MEMBER(PartsFilterRule, from, call.ram, r[5].uw[0]));
                        if (r[4].ud[0] == r[5].ud[0])
                        {
                            r[5].ud[0] = 0x280000;
                            r[5].ud[0] = sx(0x27a054u + r[6].uw[0]);
                            r[6].ud[0] = sx(DC_MEMBER(PartsFilterRule, kind, call.ram, r[5].uw[0]));
                            r[5].ud[0] = 0x1d50000;
                            r[5].ud[0] = sx(0x1d56da0u + r[16].uw[0]);
                            DC_FIELD(BuildMapCell, kind, call.ram, r[5].uw[0]) = r[6].uw[0];
                        }
                        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
                    L1c6068:
                        r[5].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
                        if (r[5].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x1c6020))
                            return;
                    }
                }
                r[4].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[17].uw[0])) & 0x80;
                r[3].ud[0] = 0x80;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x1e;
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(0x1d56da0u + r[16].uw[0]);
                    DC_FIELD(BuildMapCell, kind, call.ram, r[3].uw[0]) = r[4].uw[0];
                }
                r[4].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[17].uw[0])) & 0x100;
                r[3].ud[0] = 0x100;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x1f;
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(0x1d56da0u + r[16].uw[0]);
                    DC_FIELD(BuildMapCell, kind, call.ram, r[3].uw[0]) = r[4].uw[0];
                }
                r[4].ud[0] = sx(DC_MEMBER(BuildMapCell, flags, call.ram, r[17].uw[0])) & 0x200;
                r[3].ud[0] = 0x200;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[4].ud[0] = 0x28;
                    r[3].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(0x1d56da0u + r[16].uw[0]);
                    DC_FIELD(BuildMapCell, kind, call.ram, r[3].uw[0]) = r[4].uw[0];
                }
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L1c60f0:
                r[3].ud[0] = sd(r[18].ud[0]) < 20 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x1c5580))
                    return;
            }
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1c6100:
            r[3].ud[0] = sd(r[19].ud[0]) < 20 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1c5574))
                return;
        }
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1c5550, 0x1c5760, 0x1c585c, 0x1c5a3c, 0x1c5bb4, 0x1c5c5c, 0x1c5e80, 0x1c6020, 0x1c5580, 0x1c5574);
}
