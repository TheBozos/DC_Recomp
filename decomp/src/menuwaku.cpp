// The menus' window frame (waku): four corner sprites around a box, pulled in and out over a 30-frame cycle. The
// cycle's frame and whether it has started left guest RAM for the native world (world.h: menuWaku...); this
// routine is their only reader and writer.
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // void DrawMenuWaku(float x, float y, int w, int h, int kind, CTexture *texture, int alpha): with a texture, the
    // four corners of kind's frame (its rectangles at 0x293E40, 16 bytes each) at the box's corners, each pulled
    // out by the cycle's frame times the gp constant; the cycle moved on.
    DC_FUNCTION(0x217b00, "DrawMenuWaku__FffiiiP8CTexturei", void, DrawMenuWaku, (Float x4, Float y4, int w, int h, int kind, int texture, int alpha))
    {
        Frame<0x140> frame;
        if (texture)
        {
            if (!world().menuWakuStarted)
            {
                world().menuWakuFrame = 0;
                world().menuWakuStarted = 1;
            }
            Float f2 = 0.2f * Float(world().menuWakuFrame);
            int fptosi2 = fptosi(x4 + f2);
            int fptosi3 = fptosi(y4 + f2);
            int fptosi4 = fptosi(x4 + Float(w) - f2);
            int fptosi5 = fptosi(y4 + Float(h) - f2);
            Quad quad = *Pointer<Quad>(0x293e50 /* "j" */);
            *Pointer<Quad>(frame + 0xa0) = *Pointer<Quad>(0x293e40 /* "J" */);
            *Pointer<Quad>(frame + 0xa0 + 16) = quad;
            uint32_t n = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 164);
            uint32_t n2 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 168);
            uint32_t n3 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 172);
            *Pointer<uint32_t>(frame + 0xd0) = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 160);
            *Pointer<uint32_t>(frame + 0xd4) = n;
            *Pointer<uint32_t>(frame + 0xd8) = n2;
            *Pointer<uint32_t>(frame + 0xdc) = n3;
            *Pointer<uint32_t>(frame + 0xc0) = fptosi2;
            *Pointer<uint32_t>(frame + 0xc4) = fptosi3;
            *Pointer<uint32_t>(frame + 0xc8) = n2;
            *Pointer<uint32_t>(frame + 0xcc) = n3;
            DrawMenu2DSprite(texture, frame + 0xc0, frame + 0xd0, alpha);
            uint32_t n4 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 164);
            uint32_t n5 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 168);
            uint32_t n6 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 172);
            *Pointer<uint32_t>(frame + 0xf0) = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 160) + n5;
            *Pointer<uint32_t>(frame + 0xf4) = n4;
            *Pointer<uint32_t>(frame + 0xf8) = n5;
            *Pointer<uint32_t>(frame + 0xfc) = n6;
            *Pointer<uint32_t>(frame + 0xe0) = fptosi4;
            *Pointer<uint32_t>(frame + 0xe4) = fptosi3;
            *Pointer<uint32_t>(frame + 0xe8) = n5;
            *Pointer<uint32_t>(frame + 0xec) = n6;
            DrawMenu2DSprite(texture, frame + 0xe0, frame + 0xf0, alpha);
            uint32_t n7 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 164);
            uint32_t n8 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 168);
            uint32_t n9 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 172);
            *Pointer<uint32_t>(frame + 0x110) = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 160);
            *Pointer<uint32_t>(frame + 0x114) = n7 + n9;
            *Pointer<uint32_t>(frame + 0x118) = n8;
            *Pointer<uint32_t>(frame + 0x11c) = n9;
            *Pointer<uint32_t>(frame + 0x100) = fptosi2;
            *Pointer<uint32_t>(frame + 0x104) = fptosi5;
            *Pointer<uint32_t>(frame + 0x108) = n8;
            *Pointer<uint32_t>(frame + 0x10c) = n9;
            DrawMenu2DSprite(texture, frame + 0x100, frame + 0x110, alpha);
            uint32_t n10 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 164);
            uint32_t n11 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 168);
            uint32_t n12 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 172);
            *Pointer<uint32_t>(frame + 0x130) = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 160) + n11;
            *Pointer<uint32_t>(frame + 0x134) = n10 + n12;
            *Pointer<uint32_t>(frame + 0x138) = n11;
            *Pointer<uint32_t>(frame + 0x13c) = n12;
            *Pointer<uint32_t>(frame + 0x120) = fptosi4;
            *Pointer<uint32_t>(frame + 0x124) = fptosi5;
            *Pointer<uint32_t>(frame + 0x128) = n11;
            *Pointer<uint32_t>(frame + 0x12c) = n12;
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
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        Pointer<IntRect> intRect3(frame + 0xe0);
        Pointer<IntRect> intRect4(frame + 0xf0);
        Pointer<IntRect> intRect5(frame + 0x100);
        Pointer<IntRect> intRect6(frame + 0x110);
        Pointer<IntRect> intRect7(frame + 0x120);
        Pointer<IntRect> intRect8(frame + 0x130);
        Pointer<IntRect> intRect9(frame + 0x140);
        Pointer<IntRect> intRect10(frame + 0x150);
        Pointer<IntRect> intRect11(frame + 0x160);
        Pointer<IntRect> intRect12(frame + 0x170);
        Pointer<IntRect> intRect13(frame + 0x180);
        Pointer<IntRect> intRect14(frame + 0x190);
        Pointer<IntRect> intRect15(frame + 0x1a0);
        Pointer<IntRect> intRect16(frame + 0x1b0);
        Pointer<IntRect> intRect17(frame + 0x1c0);
        Pointer<IntRect> intRect18(frame + 0x1d0);
        int fptosi2 = fptosi(a2);
        int fptosi3 = fptosi(a3);
        uint32_t n = fptosi3;
        int n2 = a1 + 22;
        int n3 = n2 + fptosi3;
        if (!a7)
            return;
        intRect2->x = a5;
        intRect2->y = a6;
        intRect2->w = 24;
        intRect2->h = 22;
        intRect->x = a0;
        intRect->y = a1;
        intRect->w = 24;
        intRect->h = 22;
        int n4 = a4 * 5;
        int n5 = (n4 * 20) >> 7;
        DrawMenu2DSprite(a7, intRect, intRect2, n5);
        intRect4->x = a5;
        intRect4->y = a6 + 22;
        intRect4->w = 24;
        intRect4->h = 20;
        intRect3->x = a0;
        intRect3->y = n2;
        intRect3->w = 24;
        intRect3->h = n;
        DrawMenu2DSprite(a7, intRect3, intRect4, n5);
        intRect6->x = a5;
        intRect6->y = a6 + 42;
        intRect6->w = 24;
        intRect6->h = 22;
        intRect5->x = a0;
        intRect5->y = n3;
        intRect5->w = 24;
        intRect5->h = 22;
        DrawMenu2DSprite(a7, intRect5, intRect6, n5);
        int n6 = a0 + 24;
        intRect8->x = a5 + 22;
        intRect8->y = a6;
        intRect8->w = 16;
        intRect8->h = 22;
        intRect7->x = n6;
        intRect7->y = a1;
        intRect7->w = fptosi2;
        intRect7->h = 22;
        DrawMenu2DSprite(a7, intRect7, intRect8, n5);
        intRect10->x = a5 + 22;
        intRect10->y = a6 + 22;
        intRect10->w = 16;
        intRect10->h = 20;
        intRect9->x = n6;
        intRect9->y = n2;
        intRect9->w = fptosi2;
        intRect9->h = n;
        DrawMenu2DSprite(a7, intRect9, intRect10, n5);
        intRect12->x = a5 + 22;
        intRect12->y = a6 + 42;
        intRect12->w = 16;
        intRect12->h = 22;
        intRect11->x = n6;
        intRect11->y = n3;
        intRect11->w = fptosi2;
        intRect11->h = 22;
        DrawMenu2DSprite(a7, intRect11, intRect12, n5);
        int n7 = n6 + fptosi2;
        intRect14->x = a5 + 38;
        intRect14->y = a6;
        intRect14->w = 24;
        intRect14->h = 22;
        intRect13->x = n7;
        intRect13->y = a1;
        intRect13->w = 24;
        intRect13->h = 22;
        DrawMenu2DSprite(a7, intRect13, intRect14, n5);
        intRect16->x = a5 + 38;
        intRect16->y = a6 + 22;
        intRect16->w = 24;
        intRect16->h = 20;
        intRect15->x = n7;
        intRect15->y = n2;
        intRect15->w = 24;
        intRect15->h = n;
        DrawMenu2DSprite(a7, intRect15, intRect16, n5);
        intRect18->x = a5 + 38;
        intRect18->y = a6 + 42;
        intRect18->w = 24;
        intRect18->h = 22;
        intRect17->x = n7;
        intRect17->y = n3;
        intRect17->w = 24;
        intRect17->h = 22;
        DrawMenu2DSprite(a7, intRect17, intRect18, n5);
    }

    // MenuHelpWinDraw(int, int, float, float, int): it calls CTextureManager::GetTexture, MenuHelpWinDraw.
    DC_FUNCTION(0x217a60, "MenuHelpWinDraw__Fiiffi", void, MenuHelpWinDraw, (int a0, int a1, Float a2, Float a3, int a4))
    {
        World &w = world();
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29e9f0 /* "stayframe" */, -1);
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
        return DrawMenuNumber2(a0, a1, a2, screenRect, a3, a5, 0, 448, a6);
    }

    // DrawMenuNumber(int, int, int, RECT, CTexture *, int, unsigned char, unsigned char, unsigned char, int): it calls
    // GetNumberKeta, MenuTextureClip, DrawMenu2DSprite.
    DC_FUNCTION(0x217e20, "DrawMenuNumber__Fiii4RECTP8CTextureiUcUcUci", void, DrawMenuNumber3, (int a0, int a1, int a2, Pointer<ScreenRect> a3, int a4, int a5, int a6, int a7, int a8, int a9))
    {
        Frame<0xf0> frame;
        Pointer<DrawMenuNumberFrame> drawMenuNumberFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        Pointer<MenuClipY> menuClipY(frame + 0xe4);
        Pointer<MenuClipV> menuClipV(frame + 0xe8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xec);
        int n = a0;
        int i = a1;
        Float y4 = asFloat(a3->y);
        Float width = asFloat(a3->width);
        Float height = asFloat(a3->height);
        drawMenuNumberFrame->picture.x = a3->x;
        drawMenuNumberFrame->picture.y = y4.bits;
        drawMenuNumberFrame->picture.width = width.bits;
        drawMenuNumberFrame->picture.height = height.bits;
        if (!a4)
            return;
        for (int numberKeta = GetNumberKeta(a0); turn(numberKeta > 0); numberKeta--)
        {
            menuClipY->y = a2;
            int width2 = drawMenuNumberFrame->picture.width;
            i -= width2 - a5;
            uint32_t n2 = drawMenuNumberFrame->picture.x + width2 * (n % 10);
            menuClipV->v = drawMenuNumberFrame->picture.y;
            menuClipHeight->height = drawMenuNumberFrame->picture.height;
            MenuTextureClip(menuClipY, menuClipV, menuClipHeight, 0, 448);
            int height2 = menuClipHeight->height;
            int v = menuClipV->v;
            intRect2->x = n2;
            intRect2->y = v;
            intRect2->w = width2;
            intRect2->h = height2;
            int y5 = menuClipY->y;
            intRect->x = i;
            intRect->y = y5;
            intRect->w = width2;
            intRect->h = height2 - 1;
            DrawMenu2DSprite2(a4, intRect, intRect2, a6, a7, uint8_t(a8), a9);
            n = n / 10;
        }
    }
}
