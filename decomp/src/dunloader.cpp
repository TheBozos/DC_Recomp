// The dungeon overlay's loader menu (LoaderLoop, a debug screen): seven dungeons listed in the debug print buffer
// (0x1F068E0: its length at + 0x18, its text from + 0x1C), the chosen one marked, up and down to move, START or a
// face button to load it. The choice and its first-call byte left guest RAM for the native world (world.h:
// dunLoader...). A VIF1 packet's end (sceVif1Pk*) after it is never run (its jump skips it), kept only for the
// resumes: the port retires those builders, so reaching one throws.
#include "dc/decomp/records.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // bool LoaderLoop(): the title (0x1DC3530) printed, then each name (0x1DC2940's seven, copied to sp + 0x30) as
    // 0x1DC3550's line (the chosen one) or 0x1DC3560's with its number; the pad's 0x1000 up, 0x4000 down (0 to 6);
    // START (0x800) or 0x60 loads: the dungeon number (dunNumber, mainDungeon) set, 0x141D30(200 + it, -1), a
    // black fade (0x12E090(0, 0, 0, 128)), and true. Then the textures' group 12 set and the print buffer drawn
    // (0x13DF40).
    DC_OVERLAY_FUNCTION(dun, 0x1dc1510, "LoaderLoop__Fv", int, LoaderLoop, ())
    {
        Frame<0x90> frame;
        Pointer<uint8_t> bytes(frame + 0x30);
        World &w = world();
        int flag = 0;
        if (!w.dunLoaderStarted)
        {
            w.dunLoaderSelect = 0;
            w.dunLoaderStarted = 1;
        }
        dunLoaderFont().textLen = sprintf(dunLoaderFont().textLen + AddressOf(CDbgMsg, gap01C[0]).address, 0x1dc3530 /* "- MapInfomationFile Loader -\n" */);
        for (int dunLoaderSelect = 0; turn(dunLoaderSelect < 7); dunLoaderSelect++)
        {
            strcpy(bytes, MapInfoNameArea[dunLoaderSelect]);
            int sprintf2 = sprintf(dunLoaderFont().textLen + AddressOf(CDbgMsg, gap01C[0]).address, w.dunLoaderSelect == dunLoaderSelect ? 0x1dc3550 /* ">>[%2d] %s\n" */ : 0x1dc3560 /* "  [%2d] %s\n" */, dunLoaderSelect + 1, bytes);
            dunLoaderFont().textLen += sprintf2;
        }
        if (CGamePad_Down(GamePad, 4096))
        {
            int dunLoaderSelect = w.dunLoaderSelect;
            if (dunLoaderSelect)
                w.dunLoaderSelect = dunLoaderSelect - 1;
        }
        if (CGamePad_Down(GamePad, 16384))
        {
            int dunLoaderSelect = w.dunLoaderSelect;
            if (dunLoaderSelect != 6)
                w.dunLoaderSelect = dunLoaderSelect + 1;
        }
        if (CGamePad_Down(GamePad, 2048) || CGamePad_Down(GamePad, 96))
        {
            int dunLoaderSelect = w.dunLoaderSelect;
            w.dunNumber = dunLoaderSelect;
            w.mainDungeon = dunLoaderSelect;
            MapJump(w.dunNumber + 200, -1);
            MGSetBGColor2(0.0f, 0.0f, 0.0f, 128.0f);
            flag = 1;
        }
        CTextureManager_ReloadTexture(TexManager, 0, 12);
        CDebugFont_Draw(CDbgMsg);
        return flag;
    }
}
