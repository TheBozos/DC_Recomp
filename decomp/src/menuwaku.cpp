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
        Member(IntRect, w, frame + 0xd8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0xdc) = Float(Float::raw(0x16)).bits;
        Pointer<IntRect>(frame + 0xc0)->x = a0;
        Member(IntRect, y, frame + 0xc4) = a1;
        Member(IntRect, w, frame + 0xc8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0xcc) = Float(Float::raw(0x16)).bits;
        int n4 = a4 * 5;
        int n5 = (n4 * 20) >> 7;
        DrawMenu2DSprite(a7, frame + 0xc0, frame + 0xd0, n5);
        Pointer<IntRect>(frame + 0xf0)->x = a5;
        Member(IntRect, y, frame + 0xf4) = a6 + 22;
        Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x14)).bits;
        Pointer<IntRect>(frame + 0xe0)->x = a0;
        Member(IntRect, y, frame + 0xe4) = n2;
        Member(IntRect, w, frame + 0xe8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0xec) = n;
        DrawMenu2DSprite(a7, frame + 0xe0, frame + 0xf0, n5);
        Pointer<IntRect>(frame + 0x110)->x = a5;
        Member(IntRect, y, frame + 0x114) = a6 + 42;
        Member(IntRect, w, frame + 0x118) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x11c) = Float(Float::raw(0x16)).bits;
        Pointer<IntRect>(frame + 0x100)->x = a0;
        Member(IntRect, y, frame + 0x104) = n3;
        Member(IntRect, w, frame + 0x108) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x10c) = Float(Float::raw(0x16)).bits;
        DrawMenu2DSprite(a7, frame + 0x100, frame + 0x110, n5);
        int n6 = a0 + 24;
        Pointer<IntRect>(frame + 0x130)->x = a5 + 22;
        Member(IntRect, y, frame + 0x134) = a6;
        Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x16)).bits;
        Pointer<IntRect>(frame + 0x120)->x = n6;
        Member(IntRect, y, frame + 0x124) = a1;
        Member(IntRect, w, frame + 0x128) = fptosi2;
        Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x16)).bits;
        DrawMenu2DSprite(a7, frame + 0x120, frame + 0x130, n5);
        Pointer<IntRect>(frame + 0x150)->x = a5 + 22;
        Member(IntRect, y, frame + 0x154) = a6 + 22;
        Member(IntRect, w, frame + 0x158) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x15c) = Float(Float::raw(0x14)).bits;
        Pointer<IntRect>(frame + 0x140)->x = n6;
        Member(IntRect, y, frame + 0x144) = n2;
        Member(IntRect, w, frame + 0x148) = fptosi2;
        Member(IntRect, h, frame + 0x14c) = n;
        DrawMenu2DSprite(a7, frame + 0x140, frame + 0x150, n5);
        Pointer<IntRect>(frame + 0x170)->x = a5 + 22;
        Member(IntRect, y, frame + 0x174) = a6 + 42;
        Member(IntRect, w, frame + 0x178) = Float(Float::raw(0x10)).bits;
        Member(IntRect, h, frame + 0x17c) = Float(Float::raw(0x16)).bits;
        Pointer<IntRect>(frame + 0x160)->x = n6;
        Member(IntRect, y, frame + 0x164) = n3;
        Member(IntRect, w, frame + 0x168) = fptosi2;
        Member(IntRect, h, frame + 0x16c) = Float(Float::raw(0x16)).bits;
        DrawMenu2DSprite(a7, frame + 0x160, frame + 0x170, n5);
        int n7 = n6 + fptosi2;
        Pointer<IntRect>(frame + 0x190)->x = a5 + 38;
        Member(IntRect, y, frame + 0x194) = a6;
        Member(IntRect, w, frame + 0x198) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x19c) = Float(Float::raw(0x16)).bits;
        Pointer<IntRect>(frame + 0x180)->x = n7;
        Member(IntRect, y, frame + 0x184) = a1;
        Member(IntRect, w, frame + 0x188) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x18c) = Float(Float::raw(0x16)).bits;
        DrawMenu2DSprite(a7, frame + 0x180, frame + 0x190, n5);
        Pointer<IntRect>(frame + 0x1b0)->x = a5 + 38;
        Member(IntRect, y, frame + 0x1b4) = a6 + 22;
        Member(IntRect, w, frame + 0x1b8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x1bc) = Float(Float::raw(0x14)).bits;
        Pointer<IntRect>(frame + 0x1a0)->x = n7;
        Member(IntRect, y, frame + 0x1a4) = n2;
        Member(IntRect, w, frame + 0x1a8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x1ac) = n;
        DrawMenu2DSprite(a7, frame + 0x1a0, frame + 0x1b0, n5);
        Pointer<IntRect>(frame + 0x1d0)->x = a5 + 38;
        Member(IntRect, y, frame + 0x1d4) = a6 + 42;
        Member(IntRect, w, frame + 0x1d8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x1dc) = Float(Float::raw(0x16)).bits;
        Pointer<IntRect>(frame + 0x1c0)->x = n7;
        Member(IntRect, y, frame + 0x1c4) = n3;
        Member(IntRect, w, frame + 0x1c8) = Float(Float::raw(0x18)).bits;
        Member(IntRect, h, frame + 0x1cc) = Float(Float::raw(0x16)).bits;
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
    DC_FUNCTION(0x217dc0, "DrawMenuNumber__FiiiP8CTexture4RECTii", int, DrawMenuNumber, (int a0, int a1, int a2, int a3, Pointer<ScreenRect> a4, int a5, int a6))
    {
        Frame<0x30> frame;
        Pointer<ScreenRect> screenRect(frame + 0x20);
        screenRect->x = a4->x;
        screenRect->y = a4->y;
        screenRect->width = a4->width;
        screenRect->height = a4->height;
        Pointer<StackArgs>(frame + 0)->arg9 = uint64_t(a6);
        return DrawMenuNumber2(a0, a1, a2, screenRect, a3, a5, 0, 448, *Pointer<uint32_t>(frame + 0));
    }

    // DrawMenuNumber(int, int, int, RECT, CTexture *, int, unsigned char, unsigned char, unsigned char, int): it calls
    // GetNumberKeta, MenuTextureClip, DrawMenu2DSprite.
    DC_FUNCTION(0x217e20, "DrawMenuNumber__Fiii4RECTP8CTextureiUcUcUci", void, DrawMenuNumber3, (int a0, int a1, int a2, Pointer<ScreenRect> a3, int a4, int a5, int a6, int a7, int a8, int a9))
    {
        Frame<0xf0> frame;
        int n = a0;
        int i = a1;
        int n2 = frame + 0xb0;
        Float y = asFloat(a3->y);
        Float width = asFloat(a3->width);
        Float height = asFloat(a3->height);
        Member(DrawMenuNumberFrame, picture.x, uint32_t(n2)) = a3->x;
        Member(DrawMenuNumberFrame, picture.y, uint32_t(n2 + 4)) = y.bits;
        Member(DrawMenuNumberFrame, picture.width, uint32_t(n2 + 8)) = width.bits;
        Member(DrawMenuNumberFrame, picture.height, uint32_t(n2 + 12)) = height.bits;
        if (!a4)
            return;
        int numberKeta = GetNumberKeta(a0);
        for (;;)
        {
            if (numberKeta <= 0)
                return;
            loopTurned();
            Pointer<MenuClipY>(frame + 0xe4)->y = a2;
            int width2 = Member(DrawMenuNumberFrame, picture.width, frame + 0xb8);
            i -= width2 - a5;
            uint32_t n3 = Member(DrawMenuNumberFrame, picture.x, frame + 0xb0) + width2 * (n % 10);
            Pointer<MenuClipV>(frame + 0xe8)->v = Member(DrawMenuNumberFrame, picture.y, frame + 0xb4);
            Pointer<MenuClipHeight>(frame + 0xec)->height = Member(DrawMenuNumberFrame, picture.height, frame + 0xbc);
            MenuTextureClip(frame + 0xe4, frame + 0xe8, frame + 0xec, 0, 448);
            int height2 = Pointer<MenuClipHeight>(frame + 0xec)->height;
            int v = Pointer<MenuClipV>(frame + 0xe8)->v;
            Pointer<IntRect>(frame + 0xd0)->x = n3;
            Member(IntRect, y, frame + 0xd4) = v;
            Member(IntRect, w, frame + 0xd8) = width2;
            Member(IntRect, h, frame + 0xdc) = height2;
            int y2 = Pointer<MenuClipY>(frame + 0xe4)->y;
            Pointer<IntRect>(frame + 0xc0)->x = i;
            Member(IntRect, y, frame + 0xc4) = y2;
            Member(IntRect, w, frame + 0xc8) = width2;
            Member(IntRect, h, frame + 0xcc) = height2 - 1;
            DrawMenu2DSprite2(a4, frame + 0xc0, frame + 0xd0, a6, a7, uint8_t(a8), a9);
            n = n / 10;
            numberKeta--;
        }
    }
}
