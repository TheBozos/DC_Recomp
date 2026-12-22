// The dungeon overlay's loader menu (LoaderLoop, a debug screen): seven dungeons listed in the debug print buffer
// (0x1F068E0: its length at + 0x18, its text from + 0x1C), the chosen one marked, up and down to move, START or a
// face button to load it. The choice and its first-call byte left guest RAM for the native world (world.h:
// dunLoader...). A VIF1 packet's end (sceVif1Pk*) after it is never run (its jump skips it), kept only for the
// resumes: the port retires those builders, so reaching one throws.
#include "dc/decomp/records.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kPrint = 0x1f068e0, kPad = 0x1cbc540, kSprintf = 0x105058;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // bool LoaderLoop(): the title (0x1DC3530) printed, then each name (0x1DC2940's seven, copied to sp + 0x30) as
    // 0x1DC3550's line (the chosen one) or 0x1DC3560's with its number; the pad's 0x1000 up, 0x4000 down (0 to 6);
    // START (0x800) or 0x60 loads: the dungeon number (dunNumber, mainDungeon) set, 0x141D30(200 + it, -1), a
    // black fade (0x12E090(0, 0, 0, 128)), and true. Then the textures' group 12 set and the print buffer drawn
    // (0x13DF40).
    DC_OVERLAY_FUNCTION(dun, 0x1dc1510, "LoaderLoop__Fv", int, LoaderLoop, ())
    {
        Frame<0x90> frame;
        World &w = world();
        int n = 0;
        if (!w.dunLoaderStarted)
        {
            w.dunLoaderSelect = 0;
            w.dunLoaderStarted = 1;
        }
        dunLoaderFont().textLen = sprintf(int(dunLoaderFont().textLen + 0x1f068fc), int(0x1dc3530));
        for (int i = 0; turn(i < 7); i++)
        {
            strcpy(frame + 0x30, *Pointer<uint32_t>((i << 2) + 0x1dc2940));
            int sprintf2 = sprintf(int(dunLoaderFont().textLen + 0x1f068fc), int(w.dunLoaderSelect == i ? 0x1dc3550 : 0x1dc3560), int(i + 1), int(frame + 0x30));
            dunLoaderFont().textLen += sprintf2;
        }
        if (CGamePad_Down(kPad, 4096))
        {
            int dunLoaderSelect = w.dunLoaderSelect;
            if (dunLoaderSelect)
                w.dunLoaderSelect = dunLoaderSelect - 1;
        }
        if (CGamePad_Down(kPad, 16384))
        {
            int dunLoaderSelect2 = w.dunLoaderSelect;
            if (dunLoaderSelect2 != 6)
                w.dunLoaderSelect = dunLoaderSelect2 + 1;
        }
        if (CGamePad_Down(kPad, 2048) || CGamePad_Down(kPad, 96))
        {
            int dunLoaderSelect3 = w.dunLoaderSelect;
            w.dunNumber = dunLoaderSelect3;
            w.mainDungeon = dunLoaderSelect3;
            MapJump(w.dunNumber + 200, -1);
            MGSetBGColor2(0.0f, 0.0f, 0.0f, 128.0f);
            n = 1;
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 12);
        CDebugFont_Draw(kPrint);
        return n;
    }
}
