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
        Pointer<IntRect> corners(frame + 0xa0);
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
            copyBytes(corners, "J", 32);
            // The texture's four corner pieces of this kind, two by two, at the window's own corners.
            IntRect piece = corners[kind];
            DrawMenu2DSprite(texture, Rect(x2, y2, piece.w, piece.h), Rect(piece.x, piece.y, piece.w, piece.h), alpha);
            DrawMenu2DSprite(texture, Rect(x3, y2, piece.w, piece.h), Rect(piece.x + piece.w, piece.y, piece.w, piece.h), alpha);
            DrawMenu2DSprite(texture, Rect(x2, y3, piece.w, piece.h), Rect(piece.x, piece.y + piece.h, piece.w, piece.h), alpha);
            DrawMenu2DSprite(texture, Rect(x3, y3, piece.w, piece.h), Rect(piece.x + piece.w, piece.y + piece.h, piece.w, piece.h), alpha);
            world().menuWakuFrame++;
            int menuWakuFrame2 = world().menuWakuFrame;
            if (menuWakuFrame2 < 0 || menuWakuFrame2 >= 30)
                world().menuWakuFrame = 0;
        }
    }

    // MenuHelpWinDraw2(int, int, float, float, int, int, int, CTexture *): it calls fptosi, DrawMenu2DSprite.
    DC_FUNCTION(0x217710, "MenuHelpWinDraw2__FiiffiiiP8CTexture", void, MenuHelpWinDraw23, (int x, int y, Float width, Float height, int alpha, int x2, int y2, Pointer<CTexture> texture))
    {
        Frame<0x1e0> frame;
        Pointer<IntRect> dest(frame + 0xc0);
        Pointer<IntRect> source(frame + 0xd0);
        int w = fptosi(width);
        int openH = fptosi(height);
        uint32_t h = openH;
        int y3 = y + 22;
        int y4 = y3 + openH;
        if (!texture)
            return;
        *source = {x2, y2, 24, 22};
        *dest = {x, y, 24, 22};
        int alpha2 = (alpha * 5 * 20) >> 7;
        DrawMenu2DSprite(texture, dest, source, alpha2);
        DrawMenu2DSprite(texture, Rect(x, y3, 24, h), Rect(x2, y2 + 22, 24, 20), alpha2);
        DrawMenu2DSprite(texture, Rect(x, y4, 24, 22), Rect(x2, y2 + 42, 24, 22), alpha2);
        int x3 = x + 24;
        DrawMenu2DSprite(texture, Rect(x3, y, w, 22), Rect(x2 + 22, y2, 16, 22), alpha2);
        DrawMenu2DSprite(texture, Rect(x3, y3, w, h), Rect(x2 + 22, y2 + 22, 16, 20), alpha2);
        DrawMenu2DSprite(texture, Rect(x3, y4, w, 22), Rect(x2 + 22, y2 + 42, 16, 22), alpha2);
        x3 += w;
        DrawMenu2DSprite(texture, Rect(x3, y, 24, 22), Rect(x2 + 38, y2, 24, 22), alpha2);
        DrawMenu2DSprite(texture, Rect(x3, y3, 24, h), Rect(x2 + 38, y2 + 22, 24, 20), alpha2);
        DrawMenu2DSprite(texture, Rect(x3, y4, 24, 22), Rect(x2 + 38, y2 + 42, 24, 22), alpha2);
    }

    // MenuHelpWinDraw(int, int, float, float, int): it calls CTextureManager::GetTexture, MenuHelpWinDraw.
    DC_FUNCTION(0x217a60, "MenuHelpWinDraw__Fiiffi", void, MenuHelpWinDraw, (int x, int y, Float helpW, Float helpH, int alpha))
    {
        World &w = world();
        w.stayTexture = CTextureManager_GetTexture2(TexManager, "stayframe", -1).address;
        MenuHelpWinDraw2(x, y, helpW, helpH, alpha, 0, 0, w.stayTexture);
    }

    // DrawMenuNumber(int, int, int, CTexture *, RECT, int, int): it calls DrawMenuNumber.
    DC_FUNCTION(0x217dc0, "DrawMenuNumber__FiiiP8CTexture4RECTii", int, DrawMenuNumber, (int btGetFloorLevel, int dungeon, int y, Pointer<CTexture> texture, Pointer<ScreenRect> screenRect, int color, int stepFrames))
    {
        Frame<0x30> frame;
        Pointer<ScreenRect> screenRect2(frame + 0x20);
        *screenRect2 = {screenRect->x, screenRect->y, screenRect->width, screenRect->height};
        return DrawMenuNumber2(btGetFloorLevel, dungeon, y, screenRect2, texture, color, 0, 448, stepFrames);
    }

    // DrawMenuNumber(int, int, int, RECT, CTexture *, int, unsigned char, unsigned char, unsigned char, int): it calls
    // GetNumberKeta, MenuTextureClip, DrawMenu2DSprite.
    DC_FUNCTION(0x217e20, "DrawMenuNumber__Fiii4RECTP8CTextureiUcUcUci", void, DrawMenuNumber3, (int number, int x, int y, Pointer<ScreenRect> screenRect, Pointer<CTexture> texture, int right, int shade, int cellValue, int blue, int alpha))
    {
        Frame<0xf0> frame;
        Pointer<DrawMenuNumberFrame> drawMenuNumberFrame(frame + 0x0);
        Pointer<IntRect> source(frame + 0xd0);
        Pointer<MenuClipY> menuClipY(frame + 0xe4);
        Pointer<MenuClipV> menuClipV(frame + 0xe8);
        Pointer<MenuClipHeight> menuClipHeight(frame + 0xec);
        int rest = number;
        uint32_t y2 = screenRect->y;
        uint32_t width = screenRect->width;
        uint32_t height = screenRect->height;
        drawMenuNumberFrame->picture.x = screenRect->x;
        drawMenuNumberFrame->picture.y = y2;
        drawMenuNumberFrame->picture.width = width;
        drawMenuNumberFrame->picture.height = height;
        if (!texture)
            return;
        for (int numberKeta = GetNumberKeta(number); turn(numberKeta > 0); numberKeta--)
        {
            menuClipY->y = y;
            int width2 = drawMenuNumberFrame->picture.width;
            x -= width2 - right;
            uint32_t x2 = drawMenuNumberFrame->picture.x + width2 * (rest % 10);
            menuClipV->v = drawMenuNumberFrame->picture.y;
            menuClipHeight->height = drawMenuNumberFrame->picture.height;
            MenuTextureClip(menuClipY, menuClipV, menuClipHeight, 0, 448);
            int height2 = menuClipHeight->height;
            *source = {x2, menuClipV->v, width2, height2};
            DrawMenu2DSprite2(texture, Rect(x, menuClipY->y, width2, height2 - 1), source, shade, cellValue, uint8_t(blue), alpha);
            rest /= 10;
        }
    }
}
