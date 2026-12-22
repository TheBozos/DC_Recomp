// The dungeon map's water (CDungeonMap::DrawWater): of the floor's 16 x 16 cells, the one nearest the player that
// has water (its part's + 0x520) under 320 is drawn: CWater's vertices from the cell's part, its frame at the cell
// (160 apart), its colour, every 30 frames its parameters (speed and height, 11) and a shake, its ripples (Hamon)
// and its VU1 draw (CWater::DrawVu1 with no packet: the port draws the water natively, so the packet argument is a
// GS remnant left as the original passes it); a cell's own frame drawn at it when it has one; and the water's
// sound (SE 0x3D, or 0x34 with no water) by its distance (under 300, SndGetVolPan's volume and pan, silent when
// asked), else off. Its 30-frame counter (a function static with its started byte) left guest RAM for the native
// world (world.h: dunWaterTimer).
#include "dc/decomp/functions.h"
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
    DC_FUNCTION(0x1c40c0, "DrawFire__11CDungeonMapFP9CFrameVu1P13CCameraFollow", void, CDungeonMap_DrawFire, (Pointer<DngMap> self, int a1, int a2))
    {
        Frame<0x140> frame;
        sceVu0CopyVector(frame + 0xe0, a1 + 544);
        CCamera_GetPos(a2, frame + 0x100);
        CCamera_GetPos(a2, frame + 0xf0);
        int n = frame + 0xf0;
        sceVu0ScaleVectorXYZ(n, n, asFloat(*Pointer<uint32_t>(0x2a1870)));
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29be48, -1);
        CFireOmni_SetTexture(self.address + 80, texture2, CTextureManager_GetTexture2(0x1c75870, 0x29be58, -1));
        CFireOmni_FireCreate(self.address + 80);
        sceVu0CopyVector(frame + 0x120, a1 + 544);
        Pointer<FVector>(frame + 0x120)->x = (asFloat(Pointer<FVector>(frame + 0x120)->x) / 10.0f).bits;
        Member(FVector, y, frame + 0x124) = (asFloat(Member(FVector, y, frame + 0x124)) / 10.0f).bits;
        Member(FVector, z, frame + 0x128) = (asFloat(Member(FVector, z, frame + 0x128)) / 10.0f).bits;
        uint32_t fptosi2 = fptosi(asFloat(Pointer<FVector>(frame + 0x100)->x) / 160.0f);
        int fptosi3 = fptosi(asFloat(Member(FVector, z, frame + 0x108)) / 160.0f);
        Float f = 16000.0f;
        int n2;
        int n3;
        Pointer<DngCell> dngCell;
        int i3;
        int part;
        int n4;
        int n5;
        int n6;
        int n7;
        uint32_t n8;
        int word04;
        int n9;
        int n10;
        Float f2;
        Float sinf2;
        Float f3;
        Float cosf2;
        Float f4;
        Float sinf3;
        Float f5;
        Float cosf3;
        Float z;
        Float x;
        Float f6;
        Float y;
        Float distVector2;
        int n11;
        for (int i = fptosi3 - 5; turn(i < fptosi3 + 5); i++)
        {
            for (int i2 = fptosi2 - 5; turn(i2 < int(fptosi2 + 5)); i2++)
            {
                if (i >= 0 && i < 20 && i2 >= 0 && i2 < 20)
                {
                    n2 = (i2 + (((i << 2) + i) << 2)) << 4;
                    n3 = n2 + self.address;
                    dngCell = Pointer<DngCell>(n3 + 40016);
                    if (dngCell->part != 0xffffffff && asFloat(Member(DngCell, word08, uint32_t(n3 + 40024))) <= 160.0f * (3.0f + asFloat(self->viewLevel)))
                    {
                        i3 = 0;
                        for (;;)
                        {
                            part = dngCell->part;
                            n4 = self.address + (((((part << 3) - part) << 2) + part) << 4);
                            n5 = n4 + 1168;
                            if (i3 >= int16_t(Member(CDungeonParts, pointCount, uint32_t(n4 + 1186))))
                                break;
                            loopTurned();
                            n6 = (i3 << 4) + n5;
                            Pointer<FVector>(frame + 0xd0)->x = *Pointer<uint32_t>(n6 + 32);
                            Member(FVector, y, frame + 0xd4) = *Pointer<uint32_t>(n6 + 36);
                            n7 = frame + 0xd8;
                            Member(FVector, z, uint32_t(n7)) = *Pointer<uint32_t>(n6 + 40);
                            Member(FVector, w, frame + 0xdc) = Float(1.0f).bits;
                            n8 = int8_t(*Pointer<uint8_t>(i3 + n5 + 128));
                            word04 = Member(DngCell, word04, uint32_t(n2 + self.address + 40020));
                            n9 = 4 - word04;
                            n10 = (n9 << 4) - n9;
                            f2 = asFloat(*Pointer<uint32_t>(0x2a18a0)) * Float(((n10 << 2) - n10) << 1) / 180.0f;
                            if (word04)
                            {
                                sinf2 = sinf(f2);
                                f3 = -asFloat(Member(FVector, z, uint32_t(n7))) * sinf2;
                                cosf2 = cosf(f2);
                                f4 = f3 - asFloat(Pointer<FVector>(frame + 0xd0)->x) * cosf2;
                                sinf3 = sinf(f2);
                                f5 = -asFloat(Pointer<FVector>(frame + 0xd0)->x) * sinf3;
                                cosf3 = cosf(f2);
                                z = f5 + asFloat(Member(FVector, z, uint32_t(n7))) * cosf3;
                                x = f4 * -1.0f;
                            }
                            else
                            {
                                x = asFloat(Pointer<FVector>(frame + 0xd0)->x);
                                z = asFloat(Member(FVector, z, uint32_t(n7)));
                            }
                            Pointer<FVector>(frame + 0xd0)->x = (x + 16.0f * Float(i2)).bits;
                            f6 = z + 16.0f * Float(i);
                            Member(FVector, z, uint32_t(n7)) = f6.bits;
                            y = asFloat(Member(FVector, y, frame + 0xd4));
                            self->fireX = (10.0f * asFloat(Pointer<FVector>(frame + 0xd0)->x)).bits;
                            self->fireY = (10.0f * y).bits;
                            self->fireZ = (10.0f * f6).bits;
                            self->fireW = 0x3f800000;
                            CFireOmni_DrawFire(self.address + 80, 1, 1, a2, frame + 0xe0, 1.0f, n8, 15.0f);
                            distVector2 = DistVector2(frame + 0xf0, frame + 0xd0);
                            if (f >= distVector2)
                            {
                                f = distVector2;
                                sceVu0CopyVector(frame + 0x110, frame + 0xd0);
                                n11 = frame + 0x110;
                                sceVu0ScaleVectorXYZ(n11, n11, 10.0f);
                            }
                            i3++;
                        }
                    }
                }
            }
        }
        if (f <= 30.0f)
        {
            SndGetVolPan(frame + 0x138, frame + 0x13c, frame + 0x110, 10.0f, 500.0f);
            SndSetSeVolf(53, asFloat(Member(DungeonDrawFireFrame, soundVolume, frame + 0x138)), 0);
            SndSetSePanf(53, asFloat(Member(DungeonDrawFireFrame, soundPan, frame + 0x13c)), 0);
        }
        else
            SndSetSeVol(53, 0, 0);
    }

    // CDungeonMap::DrawRaster(CFrameVu1 *): it calls sceVu0CopyVector, fptosi, sinf, cosf, CFireOmni::DrawRaster.
    DC_FUNCTION(0x1c4610, "DrawRaster__11CDungeonMapFP9CFrameVu1", void, CDungeonMap_DrawRaster, (Pointer<DngMap> self, int a1))
    {
        Frame<0xc0> frame;
        sceVu0CopyVector(frame + 0xb0, a1 + 544);
        int fptosi2 = fptosi(asFloat(Pointer<FVector>(frame + 0xb0)->x) / 160.0f);
        int fptosi3 = fptosi(asFloat(Member(FVector, z, frame + 0xb8)) / 160.0f);
        int i = fptosi3 - 4;
        int n;
        int n2;
        Pointer<DngCell> dngCell;
        int i3;
        int part;
        int n3;
        int n4;
        int n5;
        Float f;
        Float f2;
        Float f3;
        int word04;
        int n6;
        int n7;
        Float f4;
        Float f5;
        Float f6;
        Float f7;
        Float f8;
        for (;;)
        {
            if (i >= fptosi3 + 4)
                return;
            loopTurned();
            for (int i2 = fptosi2 - 4; turn(i2 < fptosi2 + 4); i2++)
            {
                if (i >= 0 && i < 20 && i2 >= 0 && i2 < 20)
                {
                    n = (i2 + (((i << 2) + i) << 2)) << 4;
                    n2 = n + self.address;
                    dngCell = Pointer<DngCell>(n2 + 40016);
                    if (dngCell->part != 0xffffffff && asFloat(Member(DngCell, word08, uint32_t(n2 + 40024))) <= 240.0f && Member(DngCell, word0C, uint32_t(n2 + 40028)) == 1)
                    {
                        i3 = 0;
                        for (;;)
                        {
                            part = dngCell->part;
                            n3 = self.address + (((((part << 3) - part) << 2) + part) << 4);
                            n4 = n3 + 1168;
                            if (i3 >= int16_t(Member(CDungeonParts, pointCount, uint32_t(n3 + 1186))))
                                break;
                            loopTurned();
                            n5 = (i3 << 4) + n4;
                            f = asFloat(*Pointer<uint32_t>(n5 + 32));
                            f2 = asFloat(*Pointer<uint32_t>(n5 + 36));
                            f3 = asFloat(*Pointer<uint32_t>(n5 + 40));
                            word04 = Member(DngCell, word04, uint32_t(n + self.address + 40020));
                            n6 = 4 - word04;
                            n7 = (n6 << 4) - n6;
                            f4 = asFloat(*Pointer<uint32_t>(0x2a18a0)) * Float(((n7 << 2) - n7) << 1) / 180.0f;
                            if (word04)
                            {
                                f5 = -f3 * sinf(f4);
                                f6 = f5 - f * cosf(f4);
                                f7 = -f * sinf(f4);
                                f3 = f7 + f3 * cosf(f4);
                                f8 = f6 * -1.0f;
                            }
                            else
                                f8 = f;
                            self->fireX = (10.0f * (f8 + 16.0f * Float(i2))).bits;
                            self->fireY = (10.0f * f2).bits;
                            self->fireZ = (10.0f * (f3 + 16.0f * Float(i))).bits;
                            self->fireW = 0x3f800000;
                            CFireOmni_DrawRaster(self.address + 80);
                            i3++;
                        }
                    }
                }
            }
            i++;
        }
    }

    // CDungeonMap::DrawItemBox(float *): it calls DistVector, CFrame::SetPosition, sceVu0CopyVector,
    // CFrame::SetRotation, MGDraw.
    DC_FUNCTION(0x1c4de0, "DrawItemBox__11CDungeonMapFPf", void, CDungeonMap_DrawItemBox, (Pointer<DngMap> self, int a1))
    {
        Frame<0x70> frame;
        if (!self->treasureBoxTop0)
            return;
        if (!self->treasureBoxModel0)
            return;
        if (!self->treasureBoxModel1)
            return;
        if (!self->treasureBoxTop1)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= 24)
                return;
            loopTurned();
            int n = i << 6;
            int n2 = n + self.address;
            if (Pointer<DngTreasureBox>(n2 + 46688)->used)
            {
                int n3 = n2 + 46704;
                Float distVector2 = DistVector2(n3, a1);
                if (distVector2 <= 160.0f * asFloat(self->viewLevel))
                {
                    int type = Member(DngTreasureBox, type, uint32_t(n + self.address + 46728));
                    if (type != 1)
                    {
                        if (!type)
                        {
                            CFrame_SetPosition(self->treasureBoxModel0, n3);
                            sceVu0CopyVector(frame + 0x60, self->treasureBoxModel0 + 544);
                            Member(FVector, y, frame + 0x64) = (asFloat(Member(FVector, y, frame + 0x64)) + 8.0f).bits;
                            Member(FVector, z, frame + 0x68) = (asFloat(Member(FVector, z, frame + 0x68)) - 5.0f).bits;
                            CFrame_SetPosition(self->treasureBoxTop0, frame + 0x60);
                            CFrame_SetRotation(self->treasureBoxTop0, asFloat(*Pointer<uint32_t>(0x2a18a0)) * asFloat(Member(DngTreasureBox, angle, uint32_t(n + self.address + 46732))) / 180.0f, 0.0f, 0.0f);
                            MGDraw(self->treasureBoxModel0);
                            MGDraw(self->treasureBoxTop0);
                        }
                    }
                    else
                    {
                        CFrame_SetPosition(self->treasureBoxModel1, n3);
                        sceVu0CopyVector(frame + 0x60, self->treasureBoxModel1 + 544);
                        Member(FVector, y, frame + 0x64) = (asFloat(Member(FVector, y, frame + 0x64)) + 3.0f).bits;
                        Member(FVector, z, frame + 0x68) = (asFloat(Member(FVector, z, frame + 0x68)) - 3.0f).bits;
                        CFrame_SetPosition(self->treasureBoxTop1, frame + 0x60);
                        CFrame_SetRotation(self->treasureBoxTop1, asFloat(*Pointer<uint32_t>(0x2a18a0)) * asFloat(Member(DngTreasureBox, angle, uint32_t(n + self.address + 46732))) / 180.0f, 0.0f, 0.0f);
                        MGDraw(self->treasureBoxModel1);
                        MGDraw(self->treasureBoxTop1);
                    }
                }
            }
            i++;
        }
    }

    // CDungeonMap::DrawAtraBoll(float *): it calls DistVector, sceVu0CopyVector, sinf, CFrame::SetPosition, MGDraw.
    DC_FUNCTION(0x1c5100, "DrawAtraBoll__11CDungeonMapFPf", void, CDungeonMap_DrawAtraBoll, (Pointer<DngMap> self, int a1))
    {
        Frame<0x70> frame;
        if (!self->atlaBallModel)
            return;
        int i = 0;
        for (;;)
        {
            if (i >= int(self->atlaBallCount))
                return;
            loopTurned();
            int n = i << 5;
            int n2 = n + self.address;
            if (Member(DngAtlaBall, active, uint32_t(n2 + 48276)))
            {
                int n3 = n2 + 48256;
                Float distVector2 = DistVector2(n3, a1);
                if (distVector2 <= 160.0f * asFloat(self->viewLevel))
                {
                    sceVu0CopyVector(frame + 0x60, n3);
                    int n4 = n + self.address + 48280;
                    Float sinf2 = sinf(asFloat(Member(DngAtlaBall, bob, uint32_t(n4))));
                    Member(FVector, y, frame + 0x64) = (asFloat(Member(FVector, y, frame + 0x64)) + sinf2).bits;
                    CFrame_SetPosition(self->atlaBallModel, frame + 0x60);
                    MGDraw(self->atlaBallModel);
                    Float bob = asFloat(Member(DngAtlaBall, bob, uint32_t(n4)));
                    if (bob <= 360.0f)
                        Member(DngAtlaBall, bob, uint32_t(n4)) = (bob + asFloat(*Pointer<uint32_t>(0x2a1870))).bits;
                    else
                        Member(DngAtlaBall, bob, uint32_t(n4)) = 0;
                }
            }
            i++;
        }
    }

    // CDungeonMap::CreateCollision(CCPoly *, CBoxVu0, int): it calls sceVu0CopyVector, DistVector, CFrame::SetPosition,
    // CFrame::PickUpNearPoly.
    DC_FUNCTION(0x1c5270, "CreateCollision__11CDungeonMapFP6CCPoly7CBoxVu0i", int, CDungeonMap_CreateCollision, (Pointer<DngMap> self, int a1, int a2, int a3))
    {
        Frame<0xa0> frame;
        int i = a3;
        int n = frame + 0x70;
        Quad quad = *Pointer<Quad>(a2 + 16);
        *Pointer<Quad>(n) = *Pointer<Quad>(a2);
        *Pointer<Quad>(n + 16) = quad;
        int rootFrame = charaMain().rootFrame;
        sceVu0CopyVector(frame + 0x90, rootFrame + 544);
        int atlaBallCollision = self->atlaBallCollision;
        if (!atlaBallCollision)
            return rootFrame;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= int(self->atlaBallCount))
                return i;
            loopTurned();
            int n2 = (i2 << 5) + self.address;
            if (Member(DngAtlaBall, active, uint32_t(n2 + 48276)))
            {
                int n3 = n2 + 48256;
                if (DistVector2(n3, frame + 0x90) <= 400.0f)
                {
                    CFrame_SetPosition(atlaBallCollision, n3);
                    i += CFrame_PickUpNearPoly(atlaBallCollision, a1 + (((i << 2) + i) << 4), frame + 0x70);
                }
            }
            i2++;
        }
    }

    // buildRoom(int, int, int, int, int): a leaf (no calls).
    DC_FUNCTION(0x1c53c0, "buildRoom__Fiiiii", int, buildRoom, (int a0, int a1, int a2, int a3, int a4))
    {
        int n = 1;
        int n2;
        int n3;
        int n4;
        for (int i = -1; turn(i < a3 + 2); i++)
        {
            for (int i2 = -1; turn(i2 < a2 + 2); i2++)
            {
                n2 = i2 + a0;
                if (n2 >= 0 && n2 < 20)
                {
                    n3 = i + a1;
                    if (n3 >= 0 && n3 < 20)
                    {
                        n4 = i2 + (a0 + (((n3 << 2) + n3) << 2));
                        if (Pointer<BuildMapCell>((((((n4 << 3) + n4) << 1) + n4) << 2) + 0x1d56da0)->kind != 0xffffffff)
                            n = 0;
                    }
                }
            }
        }
        if (!n)
            return n;
        int i3 = 0;
        int n5;
        int n6;
        int n7;
        int n8;
        for (;;)
        {
            if (i3 >= a3)
                return 1;
            loopTurned();
            for (int i4 = 0; turn(i4 < a2); i4++)
            {
                n5 = a1 + i3;
                n6 = i4 + (a0 + (((n5 << 2) + n5) << 2));
                n7 = ((((n6 << 3) + n6) << 1) + n6) << 2;
                Pointer<BuildMapCell>(n7 + 0x1d56da0)->kind = 17;
                Element(BuildMapCell, rooms, uint32_t((a4 << 2) + (n7 + 0x1d56da8))) = 1;
                n8 = n7 + 0x1d56de8;
                Member(BuildMapCell, flags, uint32_t(n8)) |= 1;
            }
            i3++;
        }
    }

    // mapPartsFilter(): it calls rand.
    DC_FUNCTION(0x1c5550, "mapPartsFilter__Fv", void, mapPartsFilter, ())
    {
        int i = 0;
        int n;
        int n2;
        int n3;
        int n4;
        int n5;
        int n6;
        int n7;
        int flags;
        int n8;
        int n9;
        int n10;
        int flags2;
        int flags3;
        int flags4;
        int n11;
        int n12;
        int n13;
        int n14;
        int i3;
        int n15;
        int i4;
        int n16;
        int n17;
        int n18;
        int n19;
        int n20;
        int n21;
        int n22;
        int n23;
        int n24;
        int n25;
        int i5;
        int n26;
        int n27;
        int n28;
        int n29;
        int n30;
        int n31;
        int i6;
        int n32;
        int n33;
        int flags5;
        int flags6;
        int flags7;
        int flags8;
        int n34;
        int n35;
        int n36;
        int n37;
        int i7;
        int n38;
        int n39;
        int flags9;
        int flags10;
        int flags11;
        int flags12;
        int n40;
        int n41;
        int n42;
        int n43;
        int i8;
        int n44;
        for (;;)
        {
            if (i >= 20)
                return;
            loopTurned();
            for (int i2 = 0; turn(i2 < 20); i2++)
            {
                n = i2 + (((i << 2) + i) << 2);
                n2 = ((((n << 3) + n) << 1) + n) << 2;
                n3 = n2 + 0x1d56de8;
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 2) == 2)
                {
                    n4 = 15;
                    n5 = i - 1;
                    n6 = i2 + (((n5 << 2) + n5) << 2);
                    n7 = ((((n6 << 3) + n6) << 1) + n6) << 2;
                    flags = Member(BuildMapCell, flags, uint32_t(n7 + 0x1d56de8));
                    n8 = i + 1;
                    n9 = i2 + (((n8 << 2) + n8) << 2);
                    n10 = ((((n9 << 3) + n9) << 1) + n9) << 2;
                    flags2 = Member(BuildMapCell, flags, uint32_t(n10 + 0x1d56de8));
                    flags3 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56e34));
                    flags4 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56d9c));
                    n11 = 1;
                    if ((flags & 5) == 1)
                        n11 = 0;
                    if (flags & 384 && Member(BuildMapCell, word04, uint32_t(n7 + 0x1d56da4)))
                        n11 = 0;
                    n12 = 1;
                    if ((flags2 & 5) == 1)
                        n12 = 0;
                    if (flags2 & 384 && Member(BuildMapCell, word04, uint32_t(n10 + 0x1d56da4)) != 2)
                        n12 = 0;
                    n13 = 1;
                    if ((flags3 & 5) == 1)
                        n13 = 0;
                    if (flags3 & 384 && Member(BuildMapCell, word04, uint32_t(n2 + 0x1d56df0)) != 1)
                        n13 = 0;
                    n14 = 1;
                    if ((flags4 & 5) == 1)
                        n14 = 0;
                    if (flags4 & 384 && *Pointer<uint32_t>(n2 + 0x1d56d58) != 3)
                        n14 = 0;
                    for (i3 = 0; turn(i3 < 16); i3++)
                    {
                        n15 = i3 << 2;
                        if (Element(BuildMapCell, rooms, uint32_t(n15 + (n2 + 0x1d56da8))) == 1)
                        {
                            if (Element(BuildMapCell, rooms, uint32_t(n15 + (n7 + 0x1d56da8))) == 1 && n11)
                                n4 = n4 & -2;
                            if (Element(BuildMapCell, rooms, uint32_t(n15 + (n10 + 0x1d56da8))) == 1 && n12)
                                n4 = n4 & -9;
                            if (*Pointer<uint32_t>(n15 + (n2 + 0x1d56df4)) == 1 && n13)
                                n4 = n4 & -3;
                            if (*Pointer<uint32_t>(n15 + (n2 + 0x1d56d5c)) == 1 && n14)
                                n4 = n4 & -5;
                        }
                    }
                    for (i4 = 0; turn(i4 < 15); i4++)
                    {
                        n16 = ((i4 << 1) + i4) << 2;
                        if (n4 == Pointer<PartsFilterRule>(n16 + 0x279ee0)->from)
                        {
                            Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = Member(PartsFilterRule, kind, uint32_t(n16 + 0x279ee4));
                            Member(BuildMapCell, word04, uint32_t(n2 + 0x1d56da4)) = Member(PartsFilterRule, word04, uint32_t(n16 + 0x279ee8));
                        }
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 1) == 1)
                {
                    n17 = 15;
                    if (i)
                    {
                        n18 = i - 1;
                        n19 = i2 + (((n18 << 2) + n18) << 2);
                        n20 = Member(BuildMapCell, flags, uint32_t((((((n19 << 3) + n19) << 1) + n19) << 2) + 0x1d56de8)) & 1;
                    }
                    else
                        n20 = 0;
                    if (i != 19)
                    {
                        n21 = i + 1;
                        n22 = i2 + (((n21 << 2) + n21) << 2);
                        n23 = Member(BuildMapCell, flags, uint32_t((((((n22 << 3) + n22) << 1) + n22) << 2) + 0x1d56de8)) & 1;
                    }
                    else
                        n23 = 0;
                    if (i2 != 19)
                        n24 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56e34)) & 1;
                    else
                        n24 = 0;
                    if (i2)
                        n25 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56d9c)) & 1;
                    else
                        n25 = 0;
                    if (n20 == 1)
                        n17 = 14;
                    if (n23 == 1)
                        n17 = n17 & -9;
                    if (n24 == 1)
                        n17 = n17 & -3;
                    if (n25 == 1)
                        n17 = n17 & -5;
                    for (i5 = 0; turn(i5 < 8); i5++)
                    {
                        n26 = ((i5 << 1) + i5) << 2;
                        if (n17 == Pointer<PartsFilterRule>(n26 + 0x279fa0)->from)
                        {
                            Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = Member(PartsFilterRule, kind, uint32_t(n26 + 0x279fa4));
                            Member(BuildMapCell, word04, uint32_t(n2 + 0x1d56da4)) = Member(PartsFilterRule, word04, uint32_t(n26 + 0x279fa8));
                        }
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 1028) == 4)
                {
                    n27 = 0;
                    n28 = i - 1;
                    n29 = i2 + (((n28 << 2) + n28) << 2);
                    if ((Member(BuildMapCell, flags, uint32_t((((((n29 << 3) + n29) << 1) + n29) << 2) + 0x1d56de8)) & 1) == 1)
                        n27 = 1;
                    n30 = i + 1;
                    n31 = i2 + (((n30 << 2) + n30) << 2);
                    if ((Member(BuildMapCell, flags, uint32_t((((((n31 << 3) + n31) << 1) + n31) << 2) + 0x1d56de8)) & 1) == 1)
                        n27 = n27 | 8;
                    if ((Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56e34)) & 1) == 1)
                        n27 = n27 | 2;
                    if ((Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56d9c)) & 1) == 1)
                        n27 = n27 | 4;
                    for (i6 = 0; turn(i6 < 4); i6++)
                    {
                        n32 = ((i6 << 1) + i6) << 2;
                        if (n27 == Pointer<PartsFilterRule>(n32 + 0x279eb0)->from)
                            Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = Member(PartsFilterRule, kind, uint32_t(n32 + 0x279eb4));
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 8) == 8)
                {
                    Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = 32;
                    Member(BuildMapCell, word04, uint32_t(n2 + 0x1d56da4)) = 0;
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 64) == 64)
                {
                    if (100.0f * Float(at_1046f8()) / 2.1474836e+09f <= 50.0f)
                        Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = 45;
                    else
                        Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = 46;
                    Member(BuildMapCell, word04, uint32_t(n2 + 0x1d56da4)) = 0;
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 16) == 16)
                {
                    n33 = 0;
                    flags5 = 0;
                    flags6 = 0;
                    flags7 = 0;
                    flags8 = 0;
                    if (i)
                    {
                        n34 = i - 1;
                        n35 = i2 + (((n34 << 2) + n34) << 2);
                        flags8 = Member(BuildMapCell, flags, uint32_t((((((n35 << 3) + n35) << 1) + n35) << 2) + 0x1d56de8));
                    }
                    if (i != 19)
                    {
                        n36 = i + 1;
                        n37 = i2 + (((n36 << 2) + n36) << 2);
                        flags7 = Member(BuildMapCell, flags, uint32_t((((((n37 << 3) + n37) << 1) + n37) << 2) + 0x1d56de8));
                    }
                    if (i2 != 19)
                        flags6 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56e34));
                    if (i2)
                        flags5 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56d9c));
                    if ((flags8 & 16) == 16)
                        n33 = 1;
                    if ((flags7 & 16) == 16)
                        n33 = n33 | 8;
                    if ((flags6 & 16) == 16)
                        n33 = n33 | 2;
                    if ((flags5 & 16) == 16)
                        n33 = n33 | 4;
                    if ((flags8 & 1) == 1)
                        n33 = n33 | 16;
                    if ((flags7 & 1) == 1)
                        n33 = n33 | 128;
                    if ((flags6 & 1) == 1)
                        n33 = n33 | 32;
                    if ((flags5 & 1) == 1)
                        n33 = n33 | 64;
                    for (i7 = 0; turn(i7 < 6); i7++)
                    {
                        n38 = ((i7 << 1) + i7) << 2;
                        if (n33 == Pointer<PartsFilterRule>(n38 + 0x27a000)->from)
                            Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = Member(PartsFilterRule, kind, uint32_t(n38 + 0x27a004));
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 32) == 32)
                {
                    n39 = 0;
                    flags9 = 0;
                    flags10 = 0;
                    flags11 = 0;
                    flags12 = 0;
                    if (i)
                    {
                        n40 = i - 1;
                        n41 = i2 + (((n40 << 2) + n40) << 2);
                        flags12 = Member(BuildMapCell, flags, uint32_t((((((n41 << 3) + n41) << 1) + n41) << 2) + 0x1d56de8));
                    }
                    if (i != 19)
                    {
                        n42 = i + 1;
                        n43 = i2 + (((n42 << 2) + n42) << 2);
                        flags11 = Member(BuildMapCell, flags, uint32_t((((((n43 << 3) + n43) << 1) + n43) << 2) + 0x1d56de8));
                    }
                    if (i2 != 19)
                        flags10 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56e34));
                    if (i2)
                        flags9 = Member(BuildMapCell, flags, uint32_t(n2 + 0x1d56d9c));
                    if ((flags12 & 16) == 16)
                        n39 = 1;
                    if ((flags11 & 16) == 16)
                        n39 = n39 | 8;
                    if ((flags10 & 16) == 16)
                        n39 = n39 | 2;
                    if ((flags9 & 16) == 16)
                        n39 = n39 | 4;
                    for (i8 = 0; turn(i8 < 2); i8++)
                    {
                        n44 = ((i8 << 1) + i8) << 2;
                        if (n39 == Pointer<PartsFilterRule>(n44 + 0x27a050)->from)
                            Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = Member(PartsFilterRule, kind, uint32_t(n44 + 0x27a054));
                    }
                }
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 128) == 128)
                    Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = 30;
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 256) == 256)
                    Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = 31;
                if ((Member(BuildMapCell, flags, uint32_t(n3)) & 512) == 512)
                    Pointer<BuildMapCell>(n2 + 0x1d56da0)->kind = 40;
            }
            i++;
        }
    }
}
