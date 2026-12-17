// The menus' window frame (waku): four corner sprites around a box, pulled in and out over a 30-frame cycle. The
// cycle's frame and whether it has started left guest RAM for the native world (world.h: menuWaku...); this
// routine is their only reader and writer.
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
        constexpr uint32_t kToInt = 0x1110b0, kSprite = 0x22cf20;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }

        // One corner: the screen rectangle at sp + at (x, y and the corner's size), the texture's at sp + at + 0x10
        // (the kind's corner rectangle s0, moved by its own size to the right and/or down for the other corners),
        // then DrawMenu2DSprite(texture s5, screen, texture rect, alpha s4). v0 and v1 are left as the original
        // leaves them (the rectangle's w and h).
        bool corner(const Call &call, uint32_t at, uint32_t x, uint32_t y, bool right, bool down, uint32_t site)
        {
            auto &r = call.ctx->r;
            const uint32_t rect = r[16].uw[0], sp = call.sp();
            const uint32_t u = word(call, rect), v = word(call, rect + 4), w = word(call, rect + 8),
                           h = word(call, rect + 0xc);
            word(call, sp + at + 0x10) = right ? u + w : u;
            word(call, sp + at + 0x14) = down ? v + h : v;
            word(call, sp + at + 0x18) = w;
            word(call, sp + at + 0x1c) = h;
            r[3].ud[0] = sx(h);
            r[2].ud[0] = sx(w);
            word(call, sp + at) = x;
            word(call, sp + at + 4) = y;
            word(call, sp + at + 8) = w;
            word(call, sp + at + 0xc) = h;
            r[4] = r[21];
            r[5].ud[0] = sx(sp + at);
            r[6].ud[0] = sx(sp + at + 0x10);
            r[7] = r[20];
            return call.callGuest(8, kSprite, site);
        }
    }

    // void DrawMenuWaku(float x, float y, int w, int h, int kind, CTexture *texture, int alpha): with a texture, the
    // four corners of kind's frame (its rectangles at 0x293E40, 16 bytes each) at the box's corners, each pulled
    // out by the cycle's frame times the gp constant; the cycle moved on.
    DC_ROUTINE(0x217b00, "DrawMenuWaku__FffiiiP8CTexturei", calls, none)
    {
        auto &r = call.ctx->r;
        auto &fu = call.ctx->fu;
        World &wd = world();
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x217b8c: goto left;
        case 0x217b9c: goto top;
        case 0x217bbc: goto rightEdge;
        case 0x217bdc: goto bottom;
        case 0x217c58: goto topRight;
        case 0x217cac: goto bottomLeft;
        case 0x217d00: goto bottomRight;
        case 0x217d58: goto drawn;
        default: break;
        }
        call.open(0x140, saves);
        word(call, call.sp() + 8) = fu[22];
        word(call, call.sp() + 4) = fu[21];
        word(call, call.sp()) = fu[20];
        fu[22] = fu[12];
        fu[21] = fu[13];
        r[18] = r[4], r[16] = r[5], r[23] = r[6], r[21] = r[7], r[20] = r[8];
        if (r[21].ud[0] == 0)
            goto done;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(wd.menuWakuStarted)));
        if (r[2].ud[0] == 0)
        {
            wd.menuWakuFrame = 0;
            r[2].ud[0] = 1;
            wd.menuWakuStarted = 1;
        }
        fu[0] = static_cast<uint32_t>(wd.menuWakuFrame);
        fu[1] = bozo::ps2f::fromInt(fu[0]);
        fu[0] = word(call, call.gpRelative(-0x7d64));
        fu[20] = bozo::fmul(call.ctx, fu[0], fu[1]);
        fu[12] = bozo::fadd(call.ctx, fu[22], fu[20]);
        if (call.callGuest(8, kToInt, 0x217b8c)) // fptosi
            return;
    left:
        r[22] = r[2];
        fu[12] = bozo::fadd(call.ctx, fu[21], fu[20]);
        if (call.callGuest(8, kToInt, 0x217b9c))
            return;
    top:
        r[17] = r[2];
        fu[0] = r[18].uw[0];
        fu[0] = bozo::ps2f::fromInt(fu[0]);
        fu[0] = bozo::fadd(call.ctx, fu[22], fu[0]);
        fu[12] = bozo::fsub(call.ctx, fu[0], fu[20]);
        if (call.callGuest(8, kToInt, 0x217bbc))
            return;
    rightEdge:
        r[18] = r[2];
        fu[0] = r[16].uw[0];
        fu[0] = bozo::ps2f::fromInt(fu[0]);
        fu[0] = bozo::fadd(call.ctx, fu[21], fu[0]);
        fu[12] = bozo::fsub(call.ctx, fu[0], fu[20]);
        if (call.callGuest(8, kToInt, 0x217bdc))
            return;
    bottom:
        // The corner rectangles (32 bytes from 0x293E40) at sp + 0xA0; s0 the kind's.
        r[19] = r[2];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x293e40);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[3]);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0] + 0x10, &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[3]);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0] + 0x10, &r[2]);
        r[2].ud[0] = sx(r[23].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[16].ud[0] = sx(r[2].uw[0] + 0xa0);
        if (corner(call, 0xc0, r[22].uw[0], r[17].uw[0], false, false, 0x217c58))
            return;
    topRight:
        if (corner(call, 0xe0, r[18].uw[0], r[17].uw[0], true, false, 0x217cac))
            return;
    bottomLeft:
        if (corner(call, 0x100, r[22].uw[0], r[19].uw[0], false, true, 0x217d00))
            return;
    bottomRight:
        if (corner(call, 0x120, r[18].uw[0], r[19].uw[0], true, true, 0x217d58))
            return;
    drawn:
        r[3].ud[0] = sx(static_cast<uint32_t>(wd.menuWakuFrame) + 1);
        wd.menuWakuFrame = static_cast<int32_t>(r[3].uw[0]);
        r[3].ud[0] = sx(static_cast<uint32_t>(wd.menuWakuFrame));
        if (static_cast<int64_t>(r[3].ud[0]) >= 0)
        {
            r[3].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 30 ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto done;
        }
        wd.menuWakuFrame = 0;
    done:
        fu[22] = word(call, call.sp() + 8);
        fu[21] = word(call, call.sp() + 4);
        fu[20] = word(call, call.sp());
        call.close(0x140, saves);
    }
    DC_RESUMES(0x217b00, 0x217b8c, 0x217b9c, 0x217bbc, 0x217bdc, 0x217c58, 0x217cac, 0x217d00, 0x217d58);
}
