// The dungeon map's water (CDungeonMap::DrawWater): of the floor's 16 x 16 cells, the one nearest the player that
// has water (its part's + 0x520) under 320 is drawn: CWater's vertices from the cell's part, its frame at the cell
// (160 apart), its colour, every 30 frames its parameters (speed and height, 11) and a shake, its ripples (Hamon)
// and its VU1 draw (CWater::DrawVu1 with no packet: the port draws the water natively, so the packet argument is a
// GS remnant left as the original passes it); a cell's own frame drawn at it when it has one; and the water's
// sound (SE 0x3D, or 0x34 with no water) by its distance (under 300, SndGetVolPan's volume and pan, silent when
// asked), else off. Its 30-frame counter (a function static with its started byte) left guest RAM for the native
// world (world.h: dunWaterTimer).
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
    row:
        r[16] = {};
        goto cells;
    cell:
        r[2].ud[0] = sx(r[17].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
        r[1].ud[0] = sx(r[2].uw[0] + 0x10000);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x63b0));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[2].ud[0])
            goto next;
        r[2].ud[0] = sx(r[3].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[21].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + 0x490);
        r[19].ud[0] = sx(r[3].uw[0] + 0x90);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x520));
        if (r[2].ud[0] == 0)
            goto next;
        r[2].ud[0] = 0x43200000;
        f[1] = 0x43200000; // 160.0f
        f[0] = bozo::ps2f::fromInt(r[16].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        local(0xc0) = f[0];
        f[0] = word(call, r[19].uw[0] + 0x14);
        r[2].ud[0] = sx(call.sp() + 0xc4);
        word(call, r[2].uw[0]) = f[0];
        f[0] = bozo::ps2f::fromInt(r[17].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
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
    next:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    cells:
        r[2].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c49f0))
                return;
            goto cell;
        }
        r[17].ud[0] = sx(r[17].uw[0] + 1);
    rows:
        r[2].ud[0] = sd(r[17].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1c49e4))
                return;
            goto row;
        }
        if (r[18].ud[0] == 0)
            goto drawn;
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
        if (r[22].ud[0] == 0)
            goto shaken;
        r[3].ud[0] = sx(gpWord(call, -0x625c));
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
    drawn:
        if (r[18].ud[0] == 0)
            goto silent;
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x5c));
        if (r[2].ud[0] == 0)
            goto frameDrawn;
        r[1].ud[0] = sx(r[21].uw[0] + 0x10000);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x4384));
        if (r[4].ud[0] == 0)
            goto frameDrawn;
        r[2].ud[0] = 0x43200000;
        f[1] = 0x43200000; // 160.0f
        r[2].ud[0] = sx(local(0xbc));
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = bozo::ps2f::fromInt(r[30].uw[0]);
        f[14] = bozo::fmul(call.ctx, f[1], f[0]);
        f[13] = 0;
        if (call.callGuest(8, 0x127e80, 0x1c4c6c)) // CFrame::SetPosition(fff)
            return;
    framePlaced:
        r[1].ud[0] = sx(r[21].uw[0] + 0x10000);
        r[4].ud[0] = sx(word(call, r[1].uw[0] - 0x4384));
        if (call.callGuest(8, 0x12ed80, 0x1c4c80)) // MGDraw
            return;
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
    silent:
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
}
