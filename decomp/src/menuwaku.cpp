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
    DC_FUNCTION(0x217b00, "DrawMenuWaku__FffiiiP8CTexturei", void, DrawMenuWaku, (Float x, Float y, int w, int h, int kind, Pointer<CTexture> texture, int alpha))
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
            Float menuWakuFrame = 0.2f * Float(world().menuWakuFrame);
            int x2 = fptosi(x + menuWakuFrame);
            int y2 = fptosi(y + menuWakuFrame);
            int x3 = fptosi(x + Float(w) - menuWakuFrame);
            int y3 = fptosi(y + Float(h) - menuWakuFrame);
            copyBytes(values, 0x293e40 /* "J" */, 32);
            uint32_t y4 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 164);
            uint32_t w2 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 168);
            uint32_t h2 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 172);
            intRect->x = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 160);
            intRect->y = y4;
            intRect->w = w2;
            intRect->h = h2;
            DrawMenu2DSprite(texture, Rect(x2, y2, w2, h2), intRect, alpha);
            uint32_t y5 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 164);
            uint32_t w3 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 168);
            uint32_t h3 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 172);
            intRect2->x = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 160) + w3;
            intRect2->y = y5;
            intRect2->w = w3;
            intRect2->h = h3;
            DrawMenu2DSprite(texture, Rect(x3, y2, w3, h3), intRect2, alpha);
            uint32_t n = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 164);
            uint32_t w4 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 168);
            uint32_t h4 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 172);
            intRect3->x = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 160);
            intRect3->y = n + h4;
            intRect3->w = w4;
            intRect3->h = h4;
            DrawMenu2DSprite(texture, Rect(x2, y3, w4, h4), intRect3, alpha);
            uint32_t n2 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 164);
            uint32_t w5 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 168);
            uint32_t h5 = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 172);
            intRect4->x = *Pointer<uint32_t>(kind * 16 + (frame + 0) + 160) + w5;
            intRect4->y = n2 + h5;
            intRect4->w = w5;
            intRect4->h = h5;
            DrawMenu2DSprite(texture, Rect(x3, y3, w5, h5), intRect4, alpha);
            world().menuWakuFrame++;
            int menuWakuFrame2 = world().menuWakuFrame;
            if (menuWakuFrame2 < 0 || menuWakuFrame2 >= 30)
                world().menuWakuFrame = 0;
        }
    }

    // MenuHelpWinDraw2(int, int, float, float, int, int, int, CTexture *): it calls fptosi, DrawMenu2DSprite.
    DC_FUNCTION(0x217710, "MenuHelpWinDraw2__FiiffiiiP8CTexture", void, MenuHelpWinDraw23, (int x, int y, Float a2, Float a3, int alpha, int x2, int y2, Pointer<CTexture> texture))
    {
        Frame<0x1e0> frame;
        Pointer<IntRect> intRect(frame + 0xc0);
        Pointer<IntRect> intRect2(frame + 0xd0);
        int w = fptosi(a2);
        int n = fptosi(a3);
        uint32_t h = n;
        int y3 = y + 22;
        int y4 = y3 + n;
        if (!texture)
            return;
        *intRect2 = {x2, y2, 24, 22};
        *intRect = {x, y, 24, 22};
        int n2 = alpha * 5;
        int n3 = (n2 * 20) >> 7;
        DrawMenu2DSprite(texture, intRect, intRect2, n3);
        DrawMenu2DSprite(texture, Rect(x, y3, 24, h), Rect(x2, y2 + 22, 24, 20), n3);
        DrawMenu2DSprite(texture, Rect(x, y4, 24, 22), Rect(x2, y2 + 42, 24, 22), n3);
        int x3 = x + 24;
        DrawMenu2DSprite(texture, Rect(x3, y, w, 22), Rect(x2 + 22, y2, 16, 22), n3);
        DrawMenu2DSprite(texture, Rect(x3, y3, w, h), Rect(x2 + 22, y2 + 22, 16, 20), n3);
        DrawMenu2DSprite(texture, Rect(x3, y4, w, 22), Rect(x2 + 22, y2 + 42, 16, 22), n3);
        int x4 = x3 + w;
        DrawMenu2DSprite(texture, Rect(x4, y, 24, 22), Rect(x2 + 38, y2, 24, 22), n3);
        DrawMenu2DSprite(texture, Rect(x4, y3, 24, h), Rect(x2 + 38, y2 + 22, 24, 20), n3);
        DrawMenu2DSprite(texture, Rect(x4, y4, 24, 22), Rect(x2 + 38, y2 + 42, 24, 22), n3);
    }

    // MenuHelpWinDraw(int, int, float, float, int): it calls CTextureManager::GetTexture, MenuHelpWinDraw.
    DC_FUNCTION(0x217a60, "MenuHelpWinDraw__Fiiffi", void, MenuHelpWinDraw, (int x, int y, Float helpW, Float helpH, int alpha))
    {
        World &w = world();
        w.stayTexture = CTextureManager_GetTexture2(TexManager, 0x29e9f0 /* "stayframe" */, -1).address;
        MenuHelpWinDraw2(x, y, helpW, helpH, alpha, 0, 0, w.stayTexture);
    }

    // DrawMenuNumber(int, int, int, CTexture *, RECT, int, int): it calls DrawMenuNumber.
    DC_FUNCTION(0x217dc0, "DrawMenuNumber__FiiiP8CTexture4RECTii", int, DrawMenuNumber, (int btGetFloorLevel, int dungeon, int y, Pointer<CTexture> texture, Pointer<ScreenRect> screenRect, int a5, int stepFrames))
    {
        Frame<0x30> frame;
        Pointer<ScreenRect> screenRect2(frame + 0x20);
        *screenRect2 = {screenRect->x, screenRect->y, screenRect->width, screenRect->height};
        return DrawMenuNumber2(btGetFloorLevel, dungeon, y, screenRect2, texture, a5, 0, 448, stepFrames);
    }

    // DrawMenuNumber(int, int, int, RECT, CTexture *, int, unsigned char, unsigned char, unsigned char, int): it calls
    // GetNumberKeta, MenuTextureClip, DrawMenu2DSprite.
    DC_FUNCTION(0x217e20, "DrawMenuNumber__Fiii4RECTP8CTextureiUcUcUci", void, DrawMenuNumber3, (int a0, int a1, int y, Pointer<ScreenRect> screenRect, Pointer<CTexture> texture, int a5, int a6, int a7, int a8, int alpha))
    {
        Frame<0xf0> frame;
        Pointer<DrawMenuNumberFrame> drawMenuNumberFrame(frame + 0x0);
        Pointer<IntRect> intRect(frame + 0xd0);
        Pointer<MenuClipY> menuClipY(frame + 0xe4);
        Pointer<MenuClipV> menuClipV(frame + 0xe8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xec);
        int n = a0;
        int x = a1;
        Float y2 = asFloat(screenRect->y);
        Float width = asFloat(screenRect->width);
        Float height = asFloat(screenRect->height);
        drawMenuNumberFrame->picture.x = screenRect->x;
        drawMenuNumberFrame->picture.y = y2.bits;
        drawMenuNumberFrame->picture.width = width.bits;
        drawMenuNumberFrame->picture.height = height.bits;
        if (!texture)
            return;
        for (int numberKeta = GetNumberKeta(a0); turn(numberKeta > 0); numberKeta--)
        {
            menuClipY->y = y;
            int width2 = drawMenuNumberFrame->picture.width;
            x -= width2 - a5;
            uint32_t x2 = drawMenuNumberFrame->picture.x + width2 * (n % 10);
            menuClipV->v = drawMenuNumberFrame->picture.y;
            menuClipHeight->height = drawMenuNumberFrame->picture.height;
            MenuTextureClip(menuClipY, menuClipV, menuClipHeight, 0, 448);
            int height2 = menuClipHeight->height;
            int v = menuClipV->v;
            *intRect = {x2, v, width2, height2};
            int y3 = menuClipY->y;
            DrawMenu2DSprite2(texture, Rect(x, y3, width2, height2 - 1), intRect, a6, a7, uint8_t(a8), alpha);
            n = n / 10;
        }
    }
}
