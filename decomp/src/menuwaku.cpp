// The menus' window frame (waku): four corner sprites around a box, pulled in and out over a 30-frame cycle. The
// cycle's frame and whether it has started left guest RAM for the native world (world.h: menuWaku...); this
// routine is their only reader and writer.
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
    DC_FUNCTION(0x217b00, "DrawMenuWaku__FffiiiP8CTexturei", void, DrawMenuWaku, (Float x, Float y, int w, int h, int kind, int texture, int alpha))
    {
        Frame<0x140> frame;
        if (texture)
        {
            if (!world().menuWakuStarted)
            {
                world().menuWakuFrame = 0;
                world().menuWakuStarted = 1;
            }
            Float f = asFloat(*Pointer<uint32_t>(0x2a1a8c)) * Float(world().menuWakuFrame);
            int fptosi2 = fptosi(x + f);
            int fptosi3 = fptosi(y + f);
            int fptosi4 = fptosi(x + Float(w) - f);
            int fptosi5 = fptosi(y + Float(h) - f);
            int n = frame + 0xa0;
            Quad quad = *Pointer<Quad>(0x293e50);
            *Pointer<Quad>(n) = *Pointer<Quad>(0x293e40);
            *Pointer<Quad>(n + 16) = quad;
            int n2 = (kind << 4) + (frame + 0) + 160;
            uint32_t n3 = n2;
            uint32_t n4 = *Pointer<uint32_t>(n3 + 4);
            uint32_t n5 = *Pointer<uint32_t>(n3 + 8);
            uint32_t n6 = *Pointer<uint32_t>(n3 + 12);
            *Pointer<uint32_t>(frame + 0xd0) = *Pointer<uint32_t>(n3);
            *Pointer<uint32_t>(frame + 0xd4) = n4;
            *Pointer<uint32_t>(frame + 0xd8) = n5;
            *Pointer<uint32_t>(frame + 0xdc) = n6;
            *Pointer<uint32_t>(frame + 0xc0) = fptosi2;
            *Pointer<uint32_t>(frame + 0xc4) = fptosi3;
            *Pointer<uint32_t>(frame + 0xc8) = n5;
            *Pointer<uint32_t>(frame + 0xcc) = n6;
            DrawMenu2DSprite(texture, frame + 0xc0, frame + 0xd0, alpha);
            uint32_t n7 = n2;
            uint32_t n8 = *Pointer<uint32_t>(n7 + 4);
            uint32_t n9 = *Pointer<uint32_t>(n7 + 8);
            uint32_t n10 = *Pointer<uint32_t>(n7 + 12);
            *Pointer<uint32_t>(frame + 0xf0) = *Pointer<uint32_t>(n7) + n9;
            *Pointer<uint32_t>(frame + 0xf4) = n8;
            *Pointer<uint32_t>(frame + 0xf8) = n9;
            *Pointer<uint32_t>(frame + 0xfc) = n10;
            *Pointer<uint32_t>(frame + 0xe0) = fptosi4;
            *Pointer<uint32_t>(frame + 0xe4) = fptosi3;
            *Pointer<uint32_t>(frame + 0xe8) = n9;
            *Pointer<uint32_t>(frame + 0xec) = n10;
            DrawMenu2DSprite(texture, frame + 0xe0, frame + 0xf0, alpha);
            uint32_t n11 = n2;
            uint32_t n12 = *Pointer<uint32_t>(n11 + 4);
            uint32_t n13 = *Pointer<uint32_t>(n11 + 8);
            uint32_t n14 = *Pointer<uint32_t>(n11 + 12);
            *Pointer<uint32_t>(frame + 0x110) = *Pointer<uint32_t>(n11);
            *Pointer<uint32_t>(frame + 0x114) = n12 + n14;
            *Pointer<uint32_t>(frame + 0x118) = n13;
            *Pointer<uint32_t>(frame + 0x11c) = n14;
            *Pointer<uint32_t>(frame + 0x100) = fptosi2;
            *Pointer<uint32_t>(frame + 0x104) = fptosi5;
            *Pointer<uint32_t>(frame + 0x108) = n13;
            *Pointer<uint32_t>(frame + 0x10c) = n14;
            DrawMenu2DSprite(texture, frame + 0x100, frame + 0x110, alpha);
            uint32_t n15 = n2;
            uint32_t n16 = *Pointer<uint32_t>(n15 + 4);
            uint32_t n17 = *Pointer<uint32_t>(n15 + 8);
            uint32_t n18 = *Pointer<uint32_t>(n15 + 12);
            *Pointer<uint32_t>(frame + 0x130) = *Pointer<uint32_t>(n15) + n17;
            *Pointer<uint32_t>(frame + 0x134) = n16 + n18;
            *Pointer<uint32_t>(frame + 0x138) = n17;
            *Pointer<uint32_t>(frame + 0x13c) = n18;
            *Pointer<uint32_t>(frame + 0x120) = fptosi4;
            *Pointer<uint32_t>(frame + 0x124) = fptosi5;
            *Pointer<uint32_t>(frame + 0x128) = n17;
            *Pointer<uint32_t>(frame + 0x12c) = n18;
            DrawMenu2DSprite(texture, frame + 0x120, frame + 0x130, alpha);
            world().menuWakuFrame++;
            int menuWakuFrame = world().menuWakuFrame;
            if (menuWakuFrame < 0 || menuWakuFrame >= 30)
                world().menuWakuFrame = 0;
        }
    }

    // MenuHelpWinDraw2(int, int, float, float, int, int, int, CTexture *): it calls fptosi, DrawMenu2DSprite.
    DC_FUNCTION(0x217710, "MenuHelpWinDraw2__FiiffiiiP8CTexture", void, MenuHelpWinDraw23, (int a0, int a1, Float a2, Float a3, int a4, int a5, int a6, int a7))
    {
        Frame<0x1e0> frame;
        int fptosi2 = fptosi(a2);
        int fptosi3 = fptosi(a3);
        uint32_t n = fptosi3;
        int n2 = a1 + 22;
        int n3 = n2 + fptosi3;
        if (!a7)
            return;
        Pointer<IntRect>(frame + 0xd0)->x = a5;
        Member(IntRect, y, frame + 0xd4) = a6;
        Member(IntRect, w, frame + 0xd8) = 24;
        Member(IntRect, h, frame + 0xdc) = 22;
        Pointer<IntRect>(frame + 0xc0)->x = a0;
        Member(IntRect, y, frame + 0xc4) = a1;
        Member(IntRect, w, frame + 0xc8) = 24;
        Member(IntRect, h, frame + 0xcc) = 22;
        int n4 = (a4 << 2) + a4;
        int n5 = ((n4 + (n4 << 2)) << 2) >> 7;
        DrawMenu2DSprite(a7, frame + 0xc0, frame + 0xd0, n5);
        Pointer<IntRect>(frame + 0xf0)->x = a5;
        Member(IntRect, y, frame + 0xf4) = a6 + 22;
        Member(IntRect, w, frame + 0xf8) = 24;
        Member(IntRect, h, frame + 0xfc) = 20;
        Pointer<IntRect>(frame + 0xe0)->x = a0;
        Member(IntRect, y, frame + 0xe4) = n2;
        Member(IntRect, w, frame + 0xe8) = 24;
        Member(IntRect, h, frame + 0xec) = n;
        DrawMenu2DSprite(a7, frame + 0xe0, frame + 0xf0, n5);
        Pointer<IntRect>(frame + 0x110)->x = a5;
        Member(IntRect, y, frame + 0x114) = a6 + 42;
        Member(IntRect, w, frame + 0x118) = 24;
        Member(IntRect, h, frame + 0x11c) = 22;
        Pointer<IntRect>(frame + 0x100)->x = a0;
        Member(IntRect, y, frame + 0x104) = n3;
        Member(IntRect, w, frame + 0x108) = 24;
        Member(IntRect, h, frame + 0x10c) = 22;
        DrawMenu2DSprite(a7, frame + 0x100, frame + 0x110, n5);
        int n6 = a0 + 24;
        Pointer<IntRect>(frame + 0x130)->x = a5 + 22;
        Member(IntRect, y, frame + 0x134) = a6;
        Member(IntRect, w, frame + 0x138) = 16;
        Member(IntRect, h, frame + 0x13c) = 22;
        Pointer<IntRect>(frame + 0x120)->x = n6;
        Member(IntRect, y, frame + 0x124) = a1;
        Member(IntRect, w, frame + 0x128) = fptosi2;
        Member(IntRect, h, frame + 0x12c) = 22;
        DrawMenu2DSprite(a7, frame + 0x120, frame + 0x130, n5);
        Pointer<IntRect>(frame + 0x150)->x = a5 + 22;
        Member(IntRect, y, frame + 0x154) = a6 + 22;
        Member(IntRect, w, frame + 0x158) = 16;
        Member(IntRect, h, frame + 0x15c) = 20;
        Pointer<IntRect>(frame + 0x140)->x = n6;
        Member(IntRect, y, frame + 0x144) = n2;
        Member(IntRect, w, frame + 0x148) = fptosi2;
        Member(IntRect, h, frame + 0x14c) = n;
        DrawMenu2DSprite(a7, frame + 0x140, frame + 0x150, n5);
        Pointer<IntRect>(frame + 0x170)->x = a5 + 22;
        Member(IntRect, y, frame + 0x174) = a6 + 42;
        Member(IntRect, w, frame + 0x178) = 16;
        Member(IntRect, h, frame + 0x17c) = 22;
        Pointer<IntRect>(frame + 0x160)->x = n6;
        Member(IntRect, y, frame + 0x164) = n3;
        Member(IntRect, w, frame + 0x168) = fptosi2;
        Member(IntRect, h, frame + 0x16c) = 22;
        DrawMenu2DSprite(a7, frame + 0x160, frame + 0x170, n5);
        int n7 = n6 + fptosi2;
        Pointer<IntRect>(frame + 0x190)->x = a5 + 38;
        Member(IntRect, y, frame + 0x194) = a6;
        Member(IntRect, w, frame + 0x198) = 24;
        Member(IntRect, h, frame + 0x19c) = 22;
        Pointer<IntRect>(frame + 0x180)->x = n7;
        Member(IntRect, y, frame + 0x184) = a1;
        Member(IntRect, w, frame + 0x188) = 24;
        Member(IntRect, h, frame + 0x18c) = 22;
        DrawMenu2DSprite(a7, frame + 0x180, frame + 0x190, n5);
        Pointer<IntRect>(frame + 0x1b0)->x = a5 + 38;
        Member(IntRect, y, frame + 0x1b4) = a6 + 22;
        Member(IntRect, w, frame + 0x1b8) = 24;
        Member(IntRect, h, frame + 0x1bc) = 20;
        Pointer<IntRect>(frame + 0x1a0)->x = n7;
        Member(IntRect, y, frame + 0x1a4) = n2;
        Member(IntRect, w, frame + 0x1a8) = 24;
        Member(IntRect, h, frame + 0x1ac) = n;
        DrawMenu2DSprite(a7, frame + 0x1a0, frame + 0x1b0, n5);
        Pointer<IntRect>(frame + 0x1d0)->x = a5 + 38;
        Member(IntRect, y, frame + 0x1d4) = a6 + 42;
        Member(IntRect, w, frame + 0x1d8) = 24;
        Member(IntRect, h, frame + 0x1dc) = 22;
        Pointer<IntRect>(frame + 0x1c0)->x = n7;
        Member(IntRect, y, frame + 0x1c4) = n3;
        Member(IntRect, w, frame + 0x1c8) = 24;
        Member(IntRect, h, frame + 0x1cc) = 22;
        DrawMenu2DSprite(a7, frame + 0x1c0, frame + 0x1d0, n5);
    }

    // MenuHelpWinDraw(int, int, float, float, int): it calls CTextureManager::GetTexture, MenuHelpWinDraw.
    DC_FUNCTION(0x217a60, "MenuHelpWinDraw__Fiiffi", void, MenuHelpWinDraw, (int a0, int a1, Float a2, Float a3, int a4))
    {
        World &w = world();
        w.stayTexture = CTextureManager_GetTexture2(0x1c75870, 0x29e9f0, -1);
        MenuHelpWinDraw2(a0, a1, a2, a3, a4, 0, 0, w.stayTexture);
    }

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
