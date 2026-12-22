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
        Pointer<uint32_t> values(frame + 0xa0);
        Pointer<IntRect> intRect(frame + 0xd0);
        Pointer<IntRect> intRect2(frame + 0xf0);
        Pointer<IntRect> intRect3(frame + 0x110);
        Pointer<IntRect> intRect4(frame + 0x130);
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
            copyBytes(values, 0x293e40 /* "J" */, 32);
            uint32_t n = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 164);
            uint32_t n2 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 168);
            uint32_t n3 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 172);
            intRect->x = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 160);
            intRect->y = n;
            intRect->w = n2;
            intRect->h = n3;
            DrawMenu2DSprite(texture, Rect(fptosi2, fptosi3, n2, n3), intRect, alpha);
            uint32_t n4 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 164);
            uint32_t n5 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 168);
            uint32_t n6 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 172);
            intRect2->x = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 160) + n5;
            intRect2->y = n4;
            intRect2->w = n5;
            intRect2->h = n6;
            DrawMenu2DSprite(texture, Rect(fptosi4, fptosi3, n5, n6), intRect2, alpha);
            uint32_t n7 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 164);
            uint32_t n8 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 168);
            uint32_t n9 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 172);
            intRect3->x = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 160);
            intRect3->y = n7 + n9;
            intRect3->w = n8;
            intRect3->h = n9;
            DrawMenu2DSprite(texture, Rect(fptosi2, fptosi5, n8, n9), intRect3, alpha);
            uint32_t n10 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 164);
            uint32_t n11 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 168);
            uint32_t n12 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 172);
            intRect4->x = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 160) + n11;
            intRect4->y = n10 + n12;
            intRect4->w = n11;
            intRect4->h = n12;
            DrawMenu2DSprite(texture, Rect(fptosi4, fptosi5, n11, n12), intRect4, alpha);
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
        int fptosi2 = fptosi(a2);
        int fptosi3 = fptosi(a3);
        uint32_t n = fptosi3;
        int n2 = a1 + 22;
        int n3 = n2 + fptosi3;
        if (!a7)
            return;
        *intRect2 = {a5, a6, 24, 22};
        *intRect = {a0, a1, 24, 22};
        int n4 = a4 * 5;
        int n5 = (n4 * 20) >> 7;
        DrawMenu2DSprite(a7, intRect, intRect2, n5);
        DrawMenu2DSprite(a7, Rect(a0, n2, 24, n), Rect(a5, a6 + 22, 24, 20), n5);
        DrawMenu2DSprite(a7, Rect(a0, n3, 24, 22), Rect(a5, a6 + 42, 24, 22), n5);
        int n6 = a0 + 24;
        DrawMenu2DSprite(a7, Rect(n6, a1, fptosi2, 22), Rect(a5 + 22, a6, 16, 22), n5);
        DrawMenu2DSprite(a7, Rect(n6, n2, fptosi2, n), Rect(a5 + 22, a6 + 22, 16, 20), n5);
        DrawMenu2DSprite(a7, Rect(n6, n3, fptosi2, 22), Rect(a5 + 22, a6 + 42, 16, 22), n5);
        int n7 = n6 + fptosi2;
        DrawMenu2DSprite(a7, Rect(n7, a1, 24, 22), Rect(a5 + 38, a6, 24, 22), n5);
        DrawMenu2DSprite(a7, Rect(n7, n2, 24, n), Rect(a5 + 38, a6 + 22, 24, 20), n5);
        DrawMenu2DSprite(a7, Rect(n7, n3, 24, 22), Rect(a5 + 38, a6 + 42, 24, 22), n5);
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
        *screenRect = {a4->x, a4->y, a4->width, a4->height};
        return DrawMenuNumber2(a0, a1, a2, screenRect, a3, a5, 0, 448, a6);
    }

    // DrawMenuNumber(int, int, int, RECT, CTexture *, int, unsigned char, unsigned char, unsigned char, int): it calls
    // GetNumberKeta, MenuTextureClip, DrawMenu2DSprite.
    DC_FUNCTION(0x217e20, "DrawMenuNumber__Fiii4RECTP8CTextureiUcUcUci", void, DrawMenuNumber3, (int a0, int a1, int a2, Pointer<ScreenRect> a3, int a4, int a5, int a6, int a7, int a8, int a9))
    {
        Frame<0xf0> frame;
        Pointer<DrawMenuNumberFrame> drawMenuNumberFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xd0);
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
            *intRect = {n2, v, width2, height2};
            int y5 = menuClipY->y;
            DrawMenu2DSprite2(a4, Rect(i, y5, width2, height2 - 1), intRect, a6, a7, uint8_t(a8), a9);
            n = n / 10;
        }
    }
}
