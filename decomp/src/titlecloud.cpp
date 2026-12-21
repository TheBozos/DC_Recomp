// The title's cloud (DrawCloud): drawn once the title has reached its second step (world.h: titleCloudUp, set here),
// growing from nothing by 0.005 a frame to full size while the scroll is off, its fade (the overlay's 0x1DD666C)
// rising by 1 a frame to 80; reset to nothing before. Its size and first-call byte left guest RAM for the native
// world (world.h: titleCloud...).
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
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kFade = 0x1dd666c, kCloud = 0x1e1e4c0; // the cloud's CObject (the overlay's)
    }

    // void DrawCloud(): with the title past its first step, the textures' group 8 set (0x133070), the scroll's
    // texture moved when it is off (opPause, setCloudTexScroll), the cloud scaled (0x127F50 on 0x1E1E57C's
    // frame) and placed (at (0, 30, -10) turned pi, for the title's states 0x2C and 0x10; else at (0, 50, 15)),
    // drawn between a matrix push and pop (0x139310, SmokeProcess), then grown as above.
    DC_OVERLAY_ROUTINE(title, 0x1db6710, "DrawCloud__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x1db6778: goto grouped;
        case 0x1db678c: goto scrolled;
        case 0x1db67a8: goto scaled;
        case 0x1db67ec: goto placedA;
        case 0x1db680c: case 0x1db6858: goto placed;
        case 0x1db6838: goto placedB;
        case 0x1db6864: goto pushed;
        case 0x1db6874: goto pushed2;
        case 0x1db6884: goto drawn;
        case 0x1db688c: goto smoked;
        case 0x1db6898: goto popped;
        case 0x1db68b4: goto widened;
        case 0x1db68c8: goto compared;
        default: break;
        }
        call.open(0x30, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.titleCloudStarted)));
        if (r[3].ud[0] == 0)
        {
            w.titleCloudSize = 0;
            r[3].ud[0] = 1;
            w.titleCloudStarted = 1;
        }
        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(opScript(call.ram).cue);
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[3].ud[0] = 1;
            w.titleCloudUp = 1;
        }
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.titleCloudUp)));
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
        {
            w.titleCloudSize = 0;
            r[1].ud[0] = 0x1dd0000;
            word(call, kFade) = 0;
        }
        else
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(0x1c75870);
            r[5] = {};
            r[6].ud[0] = 8;
            if (call.callGuest(8, 0x133070, 0x1db6778))
                return;
        grouped:
            r[2].ud[0] = sx(world().opPause);
            if (r[2].ud[0] == 0 && call.callGuest(8, 0x1db8550, 0x1db678c)) // setCloudTexScroll
                return;
        scrolled:
            f[12] = w.titleCloudSize;
            r[1].ud[0] = 0x1e20000;
            r[4].ud[0] = sx(titleCloudSky(call.ram).rootFrame);
            f[13] = f[12];
            f[14] = f[12];
            if (call.callGuest(8, 0x127f50, 0x1db67a8))
                return;
        scaled:
            r[1].ud[0] = 0x1de0000;
            r[3].ud[0] = sx(opScript(call.ram).step);
            r[2].ud[0] = 0x2c;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x10;
                if (r[3].ud[0] != r[2].ud[0])
                    goto other;
            }
            f[12] = 0;
            r[2].ud[0] = 0x41f00000;
            f[13] = 0x41f00000; // 30
            r[2].ud[0] = 0xffffffffc1200000ull;
            f[14] = 0xc1200000; // -10
            r[2].ud[0] = 0x1e20000;
            r[4].ud[0] = sx(kCloud);
            if (call.callGuest(8, 0x138fb0, 0x1db67ec))
                return;
        placedA:
            f[12] = 0;
            f[14] = f[12];
            r[2].ud[0] = 0x1e20000;
            r[4].ud[0] = sx(kCloud);
            f[13] = gpWord(call, -0x7f50); // pi
            if (call.callGuest(8, 0x139150, 0x1db680c))
                return;
            goto placed;
        other:
            f[12] = 0;
            r[2].ud[0] = 0x41700000;
            f[14] = 0x41700000; // 15
            r[2].ud[0] = 0x42480000;
            f[13] = 0x42480000; // 50
            r[2].ud[0] = 0x1e20000;
            r[4].ud[0] = sx(kCloud);
            if (call.callGuest(8, 0x138fb0, 0x1db6838))
                return;
        placedB:
            f[12] = 0;
            f[14] = f[12];
            f[13] = f[12];
            r[2].ud[0] = 0x1e20000;
            r[4].ud[0] = sx(kCloud);
            if (call.callGuest(8, 0x139150, 0x1db6858))
                return;
        placed:
            r[4].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x12dd30, 0x1db6864))
                return;
        pushed:
            r[2].ud[0] = 0x1dd0000;
            r[4].ud[0] = sx(0x1dd6660);
            if (call.callGuest(8, 0x12dd00, 0x1db6874))
                return;
        pushed2:
            r[2].ud[0] = 0x1e20000;
            r[4].ud[0] = sx(kCloud);
            if (call.callGuest(8, 0x139310, 0x1db6884))
                return;
        drawn:
            if (call.callGuest(8, 0x1db6940, 0x1db688c)) // SmokeProcess
                return;
        smoked:
            r[4].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x12dd00, 0x1db6898))
                return;
        popped:
            r[3].ud[0] = sx(world().opPause);
            if (r[3].ud[0] == 0)
            {
                f[20] = w.titleCloudSize;
                f[12] = f[20];
                if (call.callGuest(8, 0x111240, 0x1db68b4)) // fptodp
                    return;
            widened:
                r[3].ud[0] = 0x3ff00000;
                r[5].ud[0] = r[3].ud[0] << 32; // 1.0
                r[4] = r[2];
                if (call.callGuest(8, 0x100110, 0x1db68c8)) // the double compare (under 1.0)
                    return;
            compared:
                if (r[2].ud[0] != 0)
                {
                    f[0] = gpWord(call, -0x7c14); // 0.005
                    f[0] = bozo::fadd(call.ctx, f[0], f[20]);
                    w.titleCloudSize = f[0];
                }
                r[1].ud[0] = 0x1dd0000;
                f[1] = word(call, kFade);
                r[3].ud[0] = 0x42a00000;
                f[0] = 0x42a00000; // 80
                call.leaveCondition(bozo::ps2f::lt(f[1], f[0]));
                if (bozo::ps2f::lt(f[1], f[0]))
                {
                    r[3].ud[0] = 0x3f800000;
                    f[0] = bozo::fadd(call.ctx, f[1], 0x3f800000u);
                    r[1].ud[0] = 0x1dd0000;
                    word(call, kFade) = f[0];
                }
            }
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x30, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db6710, 0x1db6778, 0x1db678c, 0x1db67a8, 0x1db67ec, 0x1db680c, 0x1db6838, 0x1db6858,
                       0x1db6864, 0x1db6874, 0x1db6884, 0x1db688c, 0x1db6898, 0x1db68b4, 0x1db68c8);
}
