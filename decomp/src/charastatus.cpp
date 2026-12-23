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
        Pointer<IntRect> source(frame + 0x70);
        Pointer<int16_t> values(frame + 0x90);
        Pointer<uint8_t> bytes(frame + 0x9c);
        World &w = world();
        copyBytes(bytes, 0x2a20b0 /* 0, 0, 0 */, 3);
        Pointer<UseItemData> itemData = GetItemData(item);
        if (!itemData)
            return;
        switch (itemData->type)
        {
        case 1:
            bytes[0] = 1;
            if (item >= 145 && item < 156)
                bytes[1] = 1;
            if (item == 170)
                bytes[1] = 1;
            break;
        case 2:
            bytes[1] = 1;
            if (!w.menuMode && item >= 166 && item < 171 && item != 168)
                bytes[0] = 1;
            break;
        case 3:
            if (uint32_t(item - 177) < 2)
                bytes[2] = 1;
            if (item == 176)
            {
                bytes[1] = 1;
                if (Float(w.menuUserStatus->hp[itemMenuMode().chara]) <= 0.0f)
                    bytes[0] = 1;
            }
            break;
        default:
            if (item == 235)
                bytes[1] = 1;
            break;
        }
        if (!w.itemNaviStarted)
        {
            w.itemNaviFrame = 0;
            w.itemNaviStarted = 1;
        }
        setAll(values, {260, 172, 268, 70, 100, 170});
        w.itemNaviFrame++;
        for (int i = 0; turn(i < 3); i++)
        {
            if (bytes[i] && w.itemNaviFrame % 60 < 30)
            {
                int x = values[i * 2];
                int y = values[i * 2 + 1];
                *source = {216, 0, 40, 20};
                int count = 0;
                while (turn(count < 2))
                {
                    DrawMenu2DSprite(w.btStatus2Texture, Rect(x, y, source->w, source->h), source, 128);
                    count++;
                    y -= 20;
                    source->x -= 40;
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
    DC_FUNCTION(0x207bc0, "CharaStatusMsgDraw__Fiiiii", void, CharaStatusMsgDraw, (int x, int y, int chara2, int scaled, int alpha))
    {
        World &w = world();
        if (!w.charaStatusStarted)
        {
            w.charaStatusPhase = -3.1415927f;
            w.charaStatusStarted = 1;
        }
        int y2 = fptosi(Float(y) + 4.0f * sinf(w.charaStatusPhase));
        int message = -1;
        int statusErrors = w.menuUserStatus->statusErrors[chara2];
        if (statusErrors & 64)
            message = 5;
        if (statusErrors & 32)
            message = 2;
        if (statusErrors & 16)
            message = 4;
        if (statusErrors & 8)
            message = 1;
        if (statusErrors & 4)
            message = 3;
        if (w.menuUserStatus->hp[chara2] <= 0)
            message = 0;
        else if (statusErrors & 2)
            message = 0;
        if (message >= 0)
        {
            int column = message / 3;
            message = message % 3;
            DrawMenu2DSprite(w.btStatus2Texture, Rect(x, y2, 68, 35), Rect(column * 68 + 120, message * 36 + 20, 68, 36), alpha);
        }
        Float shown;
        if (scaled)
            shown = 50.0f * Float(w.menuUserStatus->partySize);
        else
            shown = 50.0f;
        Float charaStatusPhase = w.charaStatusPhase + 3.1415927f / shown;
        w.charaStatusPhase = charaStatusPhase;
        if (charaStatusPhase < 3.1415927f)
            return;
        w.charaStatusPhase = -3.1415927f;
    }
}
