// The title's cloud (DrawCloud): drawn once the title has reached its second step (world.h: titleCloudUp, set here),
// growing from nothing by 0.005 a frame to full size while the scroll is off, its fade (the overlay's 0x1DD666C)
// rising by 1 a frame to 80; reset to nothing before. Its size and first-call byte left guest RAM for the native
// world (world.h: titleCloud...).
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kFade = 0x1dd666c, kCloud = 0x1e1e4c0; // the cloud's CObject (the overlay's)
    }

    // void DrawCloud(): with the title past its first step, the textures' group 8 set (0x133070), the scroll's
    // texture moved when it is off (opPause, setCloudTexScroll), the cloud scaled (0x127F50 on 0x1E1E57C's
    // frame) and placed (at (0, 30, -10) turned pi, for the title's states 0x2C and 0x10; else at (0, 50, 15)),
    // drawn between a matrix push and pop (0x139310, SmokeProcess), then grown as above.
    DC_OVERLAY_FUNCTION(title, 0x1db6710, "DrawCloud__Fv", void, DrawCloud, ())
    {
        Frame<0x30> frame;
        World &w = world();
        if (!w.titleCloudStarted)
        {
            w.titleCloudSize = 0;
            w.titleCloudStarted = 1;
        }
        if (opScript().cue == 2)
            w.titleCloudUp = 1;
        if (int8_t(w.titleCloudUp) != 1)
        {
            w.titleCloudSize = 0;
            *Pointer<uint32_t>(kFade) = 0;
            return;
        }
        CTextureManager_ReloadTexture(0x1c75870, 0, 8);
        if (!w.opPause)
            setCloudTexScroll();
        Float titleCloudSize = asFloat(w.titleCloudSize);
        CFrame_SetScale2(titleCloudSky().rootFrame, titleCloudSize, titleCloudSize, titleCloudSize);
        int step = opScript().step;
        if (step != 44 && step != 16)
        {
            CCharacter_SetPosition3(kCloud, 0.0f, 50.0f, 15.0f);
            CCharacter_SetRotation3(kCloud, 0.0f, 0.0f, 0.0f);
        }
        else
        {
            CCharacter_SetPosition3(kCloud, 0.0f, 30.0f, -10.0f);
            CCharacter_SetRotation3(kCloud, 0.0f, asFloat(*Pointer<uint32_t>(0x2a18a0)), 0.0f);
        }
        MGGetAmbient(frame + 0x20);
        MGSetAmbient(0x1dd6660);
        CCharacter_Draw(kCloud);
        SmokeProcess();
        MGSetAmbient(frame + 0x20);
        if (w.opPause)
            return;
        Float titleCloudSize2 = asFloat(w.titleCloudSize);
        if (game_dpflt(fptodp(titleCloudSize2), 0x3ff0000000000000))
            w.titleCloudSize = (asFloat(*Pointer<uint32_t>(0x2a1bdc)) + titleCloudSize2).bits;
        Float f = asFloat(*Pointer<uint32_t>(kFade));
        if (f >= 80.0f)
            return;
        *Pointer<uint32_t>(kFade) = (f + 1.0f).bits;
    }
}
