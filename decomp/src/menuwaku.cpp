// The menus' window frame (waku): four corner sprites around a box, pulled in and out over a 30-frame cycle. The
// cycle's frame and whether it has started left guest RAM for the native world (world.h: menuWaku...); this
// routine is their only reader and writer.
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
        constexpr uint32_t kToInt = 0x1110b0, kSprite = 0x22cf20;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }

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
        if (r[21].ud[0] != 0)
        {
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
            lq(call.ram, r[2].uw[0], &r[3]);
            lq(call.ram, r[2].uw[0] + 0x10, &r[2]);
            sq(call.ram, r[4].uw[0], &r[3]);
            sq(call.ram, r[4].uw[0] + 0x10, &r[2]);
            r[2].ud[0] = sx((r[23].uw[0] << 4) + call.sp());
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
            wd.menuWakuFrame = static_cast<int32_t>(static_cast<uint32_t>(wd.menuWakuFrame) + 1);
            r[3].ud[0] = sx(static_cast<uint32_t>(wd.menuWakuFrame));
            if (static_cast<int64_t>(r[3].ud[0]) >= 0)
            {
                r[3].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 30 ? 1 : 0;
                if (r[3].ud[0] != 0)
                    goto done;
            }
            wd.menuWakuFrame = 0;
        }
    done:
        fu[22] = word(call, call.sp() + 8);
        fu[21] = word(call, call.sp() + 4);
        fu[20] = word(call, call.sp());
        call.close(0x140, saves);
    }
    DC_RESUMES(0x217b00, 0x217b8c, 0x217b9c, 0x217bbc, 0x217bdc, 0x217c58, 0x217cac, 0x217d00, 0x217d58);

    // MenuHelpWinDraw2(int, int, float, float, int, int, int, CTexture *): it calls fptosi, DrawMenu2DSprite.
    DC_ROUTINE(0x217710, "MenuHelpWinDraw2__FiiffiiiP8CTexture", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x217764: goto L217764;
        case 0x217774: goto L217774;
        case 0x2177e0: goto L2177e0;
        case 0x217828: goto L217828;
        case 0x21786c: goto L21786c;
        case 0x2178b4: goto L2178b4;
        case 0x217900: goto L217900;
        case 0x217948: goto L217948;
        case 0x217990: goto L217990;
        case 0x2179dc: goto L2179dc;
        case 0x217a24: goto L217a24;
        default: break;
        }
        call.open(0x1e0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[22] = r[4];
        r[21] = r[5];
        f[20] = f[13];
        r[17] = r[6];
        r[20] = r[7];
        r[19] = r[8];
        r[18] = r[9];
        if (call.callGuest(8, 0x1110b0, 0x217764)) // fptosi
            return;
    L217764:
        r[23] = r[2];
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x217774)) // fptosi
            return;
    L217774:
        word(call, call.sp() + 0xbc) = r[2].uw[0];
        r[16].ud[0] = sx(r[21].uw[0] + 0x16);
        r[30].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        if (r[18].ud[0] != 0)
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[20].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[19].uw[0];
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[3].uw[0];
            r[2].ud[0] = 0x16;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[21].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[2].uw[0];
            r[3].ud[0] = sx((r[17].uw[0] << 2) + r[17].uw[0]);
            r[2].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 2);
            r[17].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 7));
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0xc0);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x2177e0)) // DrawMenu2DSprite
                return;
        L2177e0:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = r[20].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = r[19].uw[0] + 0x16;
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = 0x14;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = r[16].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[3].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[6].ud[0] = sx(call.sp() + 0xf0);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x217828)) // DrawMenu2DSprite
                return;
        L217828:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[20].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = r[19].uw[0] + 0x2a;
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[3].uw[0];
            r[2].ud[0] = 0x16;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = r[30].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x100);
            r[6].ud[0] = sx(call.sp() + 0x110);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x21786c)) // DrawMenu2DSprite
                return;
        L21786c:
            r[22].ud[0] = sx(r[22].uw[0] + 0x18);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[20].uw[0] + 0x16;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = r[19].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = 0x10;
            r[2].ud[0] = 0x16;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = r[21].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[23].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x120);
            r[6].ud[0] = sx(call.sp() + 0x130);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x2178b4)) // DrawMenu2DSprite
                return;
        L2178b4:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[20].uw[0] + 0x16;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = r[19].uw[0] + 0x16;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = 0x10;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = 0x14;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = r[16].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[23].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x140);
            r[6].ud[0] = sx(call.sp() + 0x150);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x217900)) // DrawMenu2DSprite
                return;
        L217900:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x170) = r[20].uw[0] + 0x16;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x174) = r[19].uw[0] + 0x2a;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x178) = 0x10;
            r[2].ud[0] = 0x16;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x17c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x160) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x164) = r[30].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x168) = r[23].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x16c) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x160);
            r[6].ud[0] = sx(call.sp() + 0x170);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x217948)) // DrawMenu2DSprite
                return;
        L217948:
            r[22].ud[0] = sx(r[22].uw[0] + r[23].uw[0]);
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x190) = r[20].uw[0] + 0x26;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x194) = r[19].uw[0];
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x198) = r[3].uw[0];
            r[2].ud[0] = 0x16;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x19c) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = r[21].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x180);
            r[6].ud[0] = sx(call.sp() + 0x190);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x217990)) // DrawMenu2DSprite
                return;
        L217990:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1b0) = r[20].uw[0] + 0x26;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1b4) = r[19].uw[0] + 0x16;
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1b8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1bc) = 0x14;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1a0) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1a4) = r[16].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1a8) = r[3].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0xbc));
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ac) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x1a0);
            r[6].ud[0] = sx(call.sp() + 0x1b0);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x2179dc)) // DrawMenu2DSprite
                return;
        L2179dc:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1d0) = r[20].uw[0] + 0x26;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1d4) = r[19].uw[0] + 0x2a;
            r[3].ud[0] = 0x18;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1d8) = r[3].uw[0];
            r[2].ud[0] = 0x16;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1dc) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1c0) = r[22].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1c4) = r[30].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1c8) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1cc) = r[2].uw[0];
            r[4] = r[18];
            r[5].ud[0] = sx(call.sp() + 0x1c0);
            r[6].ud[0] = sx(call.sp() + 0x1d0);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x217a24)) // DrawMenu2DSprite
                return;
        }
    L217a24:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x1e0, saves);
    }
    DC_RESUMES(0x217710, 0x217764, 0x217774, 0x2177e0, 0x217828, 0x21786c, 0x2178b4, 0x217900, 0x217948, 0x217990,
               0x2179dc, 0x217a24);

    // MenuHelpWinDraw(int, int, float, float, int): it calls CTextureManager::GetTexture, MenuHelpWinDraw.
    DC_ROUTINE(0x217a60, "MenuHelpWinDraw__Fiiffi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x217aac: goto L217aac;
        case 0x217ad8: goto L217ad8;
        default: break;
        }
        call.open(0x50, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        f[21] = f[12];
        f[20] = f[13];
        r[16] = r[6];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29e9f0;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x217aac)) // CTextureManager::GetTexture
            return;
    L217aac:
        world().stayTexture = r[2].uw[0];
        r[4] = r[18];
        r[5] = r[17];
        f[12] = f[21];
        f[13] = f[20];
        r[6] = r[16];
        r[7] = {};
        r[8] = {};
        r[9].ud[0] = sx(world().stayTexture);
        if (call.callGuest(8, 0x2173a0, 0x217ad8)) // MenuHelpWinDraw
            return;
    L217ad8:
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x50, saves);
    }
    DC_RESUMES(0x217a60, 0x217aac, 0x217ad8);

    // DrawMenuNumber(int, int, int, CTexture *, RECT, int, int): it calls DrawMenuNumber.
    DC_ROUTINE(0x217dc0, "DrawMenuNumber__FiiiP8CTexture4RECTii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}};
        switch (call.from)
        {
        case 0x217e08: goto L217e08;
        default: break;
        }
        call.open(0x30, saves);
        r[2] = r[7];
        r[7].ud[0] = sx(call.sp() + 0x20);
        f[3] = DC_FIELD(ScreenRect, x, call.ram, r[8].uw[0]);
        f[2] = DC_FIELD(ScreenRect, y, call.ram, r[8].uw[0]);
        f[1] = DC_FIELD(ScreenRect, width, call.ram, r[8].uw[0]);
        f[0] = DC_FIELD(ScreenRect, height, call.ram, r[8].uw[0]);
        DC_FIELD(ScreenRect, x, call.ram, r[7].uw[0]) = f[3];
        DC_FIELD(ScreenRect, y, call.ram, r[7].uw[0]) = f[2];
        DC_FIELD(ScreenRect, width, call.ram, r[7].uw[0]) = f[1];
        DC_FIELD(ScreenRect, height, call.ram, r[7].uw[0]) = f[0];
        DC_MEMBER(StackArgs, arg9, call.ram, call.sp()) = r[10].ud[0];
        r[8] = r[2];
        r[10] = {};
        r[11].ud[0] = 0x1c0;
        if (call.callGuest(8, 0x217fd0, 0x217e08)) // DrawMenuNumber
            return;
    L217e08:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x217dc0, 0x217e08);

    // DrawMenuNumber(int, int, int, RECT, CTexture *, int, unsigned char, unsigned char, unsigned char, int): it calls
    // GetNumberKeta, MenuTextureClip, DrawMenu2DSprite.
    DC_ROUTINE(0x217e20, "DrawMenuNumber__Fiii4RECTP8CTextureiUcUcUci", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
                                                                    {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x217ea8: goto L217ea8;
        case 0x217f14: goto L217f14;
        case 0x217f6c: goto L217f6c;
        case 0x217eb4: goto L217eb4;
        default: break;
        }
        call.open(0xf0, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[8];
        r[18] = r[9];
        r[23] = r[10];
        r[30] = r[11];
        r[2].ud[0] = sx(call.sp() + 0xb0);
        f[3] = DC_FIELD(ScreenRect, x, call.ram, r[7].uw[0]);
        f[2] = DC_FIELD(ScreenRect, y, call.ram, r[7].uw[0]);
        f[1] = DC_FIELD(ScreenRect, width, call.ram, r[7].uw[0]);
        f[0] = DC_FIELD(ScreenRect, height, call.ram, r[7].uw[0]);
        DC_MEMBER(DrawMenuNumberFrame, picture.x, call.ram, r[2].uw[0]) = f[3];
        DC_MEMBER(DrawMenuNumberFrame, picture.y, call.ram, r[2].uw[0] + 0x4) = f[2];
        DC_MEMBER(DrawMenuNumberFrame, picture.width, call.ram, r[2].uw[0] + 0x8) = f[1];
        DC_MEMBER(DrawMenuNumberFrame, picture.height, call.ram, r[2].uw[0] + 0xc) = f[0];
        if (r[19].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            if (call.callGuest(8, 0x22df00, 0x217ea8)) // GetNumberKeta
                return;
        L217ea8:
            r[16] = r[2];
            goto L217f88;
            for (;;)
            {
            L217eb4:
                DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xe4) = r[20].uw[0];
                r[2].ud[0] = 0xa;
                bozo::div(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[2].uw[0]);
                r[3].ud[0] = call.ctx->hi;
                r[17].ud[0] = sx(DC_MEMBER(DrawMenuNumberFrame, picture.width, call.ram, call.sp() + 0xb8));
                r[2].ud[0] = sx(r[17].uw[0] - r[18].uw[0]);
                r[21].ud[0] = sx(r[21].uw[0] - r[2].uw[0]);
                r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[3].uw[0]);
                DC_MEMBER(DrawMenuNumberFrame, digitU, call.ram, call.sp() + 0xa0) = DC_MEMBER(DrawMenuNumberFrame, picture.x, call.ram, call.sp() + 0xb0) + r[3].uw[0];
                DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xe8) = DC_MEMBER(DrawMenuNumberFrame, picture.y, call.ram, call.sp() + 0xb4);
                r[2].ud[0] = sx(DC_MEMBER(DrawMenuNumberFrame, picture.height, call.ram, call.sp() + 0xbc));
                DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xec) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0xe4);
                r[5].ud[0] = sx(call.sp() + 0xe8);
                r[6].ud[0] = sx(call.sp() + 0xec);
                r[7] = {};
                r[8].ud[0] = 0x1c0;
                if (call.callGuest(8, 0x22de80, 0x217f14)) // MenuTextureClip
                    return;
            L217f14:
                r[4].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xec));
                r[3].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xe8));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = DC_MEMBER(DrawMenuNumberFrame, digitU, call.ram, call.sp() + 0xa0);
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[3].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[17].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[4].uw[0];
                r[3].ud[0] = sx(r[4].uw[0] - 0x1);
                r[2].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xe4));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[21].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = r[2].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[17].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = r[3].uw[0];
                r[4] = r[19];
                r[5].ud[0] = sx(call.sp() + 0xc0);
                r[6].ud[0] = sx(call.sp() + 0xd0);
                r[7] = r[23];
                r[8] = r[30];
                r[9].ud[0] = byte(call, call.sp() + 0xf0);
                r[10].ud[0] = sx(DC_MEMBER(StackArgWords, arg10, call.ram, call.sp() + 0xf8));
                if (call.callGuest(8, 0x22cf90, 0x217f6c)) // DrawMenu2DSprite
                    return;
            L217f6c:
                r[2].ud[0] = 0xa;
                bozo::div(call.ctx->hi, call.ctx->lo, r[22].uw[0], r[2].uw[0]);
                if (r[2].ud[0] == 0)
                {
                    call.ctx->pc = 0x217f7c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
                }
                r[22].ud[0] = call.ctx->lo;
                r[16].ud[0] = sx(r[16].uw[0] - 0x1);
            L217f88:
                r[2].ud[0] = sd(r[0].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x217eb4))
                    return;
            }
            r[2] = r[21];
        }
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x217e20, 0x217ea8, 0x217f14, 0x217f6c, 0x217eb4);
}
