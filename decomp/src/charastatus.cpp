// Two of the menus' small animations: a character's status icon (CharaStatusMsgDraw: the worst of its status flags
// picks one of six icons from a 3 x 2 sheet, bobbing four pixels on a sine whose phase runs from -pi to pi, a step
// of pi / 50, or pi / (50 x the menu's speed) when asked) and an item's navigation arrows (ItemNaviCursor: up to
// three pairs of arrows blinking on a 60-frame cycle, by the item's kind). Their phase, cycle and first-call bytes
// left guest RAM for the native world (world.h: charaStatus..., itemNavi...).
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>
#include <utility>

namespace dc::game
{
    using namespace decomp;

    // void ItemNaviCursor(int item): which of three arrow pairs to show (the flags from gp - 0x7740, 3 bytes, at sp
    // + 0x9C), by GetItemData's kind: 1 (a weapon) the first, the second for 145 to 155 and 170; 3 the third for 177
    // and 178, the second for 176, and the first too when the character (0x1D9EBF2, a half) has no HP left; 2 the
    // second, and the first for 166 to 170 but 168 unless menuMode is set; else the second for 235. Each shown pair
    // (its place from 0x293590's three, at sp + 0x90) drawn for the first 30 frames of every 60: two 40 x 20 arrows
    // from (216, 0), the second 20 higher and 40 left in the sheet, from btStatus2Texture, alpha 128.
    DC_FUNCTION(0x2078e0, "ItemNaviCursor__Fi", void, ItemNaviCursor, (int item))
    {
        Frame<0xa0> frame;
        Pointer<IntRect> intRect(frame + 0x70);
        Pointer<IntRect> intRect2(frame + 0x80);
        World &w = world();
        int n = *Pointer<uint8_t>(0x2a20b2);
        *Pointer<uint16_t>(frame + 0x9c) = *Pointer<int16_t>(0x2a20b0);
        *Pointer<uint8_t>(frame + 0x9e) = n;
        Pointer<UseItemData> itemData(GetItemData(item));
        if (!itemData)
            return;
        int type = itemData->type;
        if (type == 2)
        {
            *Pointer<uint8_t>(frame + 0x9d) = 1;
            if (!w.menuMode && item >= 166 && item < 171 && item != 168)
                *Pointer<uint8_t>(frame + 0x9c) = 1;
        }
        else if (type == 3)
        {
            if (uint32_t(item - 177) < 2)
                *Pointer<uint8_t>(frame + 0x9e) = 1;
            if (item == 176)
            {
                *Pointer<uint8_t>(frame + 0x9d) = 1;
                if (Float(w.menuUserStatus->hp[itemMenuMode().chara]) <= 0.0f)
                    *Pointer<uint8_t>(frame + 0x9c) = 1;
            }
        }
        else if (type == 1)
        {
            *Pointer<uint8_t>(frame + 0x9c) = 1;
            if (item >= 145 && item < 156)
                *Pointer<uint8_t>(frame + 0x9d) = 1;
            if (item == 170)
                *Pointer<uint8_t>(frame + 0x9d) = 1;
        }
        else if (item == 235)
            *Pointer<uint8_t>(frame + 0x9d) = 1;
        if (!w.itemNaviStarted)
        {
            w.itemNaviFrame = 0;
            w.itemNaviStarted = 1;
        }
        Float f2 = asFloat(*Pointer<uint32_t>(0x293598 /* "d" */));
        *Pointer<uint64_t>(frame + 0x90) = *Pointer<uint64_t>(0x293590);
        *Pointer<uint32_t>(frame + 0x90 + 8) = f2.bits;
        w.itemNaviFrame++;
        for (int i = 0; turn(i < 3); i++)
        {
            if (*Pointer<int8_t>(i + (frame + 0) + 156) && w.itemNaviFrame % 60 < 30)
            {
                int n2 = *Pointer<int16_t>(i * 4 + (frame + 0) + 144);
                int i2 = *Pointer<int16_t>(i * 4 + (frame + 0) + 146);
                intRect->x = 216;
                intRect->y = 0;
                intRect->w = 40;
                intRect->h = 20;
                int i3 = 0;
                while (turn(i3 < 2))
                {
                    intRect2->x = n2;
                    intRect2->y = i2;
                    intRect2->w = intRect->w;
                    intRect2->h = intRect->h;
                    DrawMenu2DSprite(w.btStatus2Texture, intRect2, intRect, 128);
                    i3++;
                    i2 -= 20;
                    intRect->x -= 40;
                }
            }
        }
        if (w.itemNaviFrame < 60)
            return;
        w.itemNaviFrame = 0;
    }

    // void CharaStatusMsgDraw(int x, int y, int chara, int scaled, int alpha): the character's status word (gp -
    // 0x6B2C's table + 0x42C8, by character) gives the icon: 0x40 5, 0x20 2, 0x10 4, 8 1, 4 3 (the last set wins),
    // none -1; 0 when its HP (+ 0x12, a half) is 0 or less, or its 2 flag is set. The icon (column icon / 3, row
    // icon % 3) drawn 68 x 36 at (x, y + 4 sin(phase)), 35 high, with the alpha, from btStatus2Texture.
    DC_FUNCTION(0x207bc0, "CharaStatusMsgDraw__Fiiiii", void, CharaStatusMsgDraw, (int x4, int y4, int chara2, int scaled, int alpha))
    {
        Frame<0x80> frame;
        Pointer<IntRect> intRect(frame + 0x60);
        Pointer<IntRect> intRect2(frame + 0x70);
        World &w = world();
        if (!w.charaStatusStarted)
        {
            w.charaStatusPhase = -3.1415927f;
            w.charaStatusStarted = 1;
        }
        int fptosi2 = fptosi(Float(y4) + 4.0f * sinf(w.charaStatusPhase));
        int n = -1;
        Pointer<CDngStatusData> menuUserStatus = w.menuUserStatus;
        int statusErrors = menuUserStatus->statusErrors[chara2];
        if (statusErrors & 64)
            n = 5;
        if (statusErrors & 32)
            n = 2;
        if (statusErrors & 16)
            n = 4;
        if (statusErrors & 8)
            n = 1;
        if (statusErrors & 4)
            n = 3;
        if (menuUserStatus->hp[chara2] <= 0)
            n = 0;
        else if (statusErrors & 2)
            n = 0;
        if (n >= 0)
        {
            int n2 = n / 3;
            int n3 = n % 3;
            intRect2->x = n2 * 68 + 120;
            intRect2->y = n3 * 36 + 20;
            intRect2->w = 68;
            intRect2->h = 36;
            intRect->x = x4;
            intRect->y = fptosi2;
            intRect->w = 68;
            intRect->h = 35;
            DrawMenu2DSprite(w.btStatus2Texture, intRect, intRect2, alpha);
        }
        Float f2;
        if (scaled)
            f2 = 50.0f * Float(w.menuUserStatus->partySize);
        else
            f2 = 50.0f;
        Float f3 = w.charaStatusPhase + 3.1415927f / f2;
        w.charaStatusPhase = f3;
        if (f3 < 3.1415927f)
            return;
        w.charaStatusPhase = -3.1415927f;
    }
}
