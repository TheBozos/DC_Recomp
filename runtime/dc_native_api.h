#pragma once
#include "bozo/port.h"
#include "bozo/runtime.h"
#include <bit>
#include <string>
namespace dc::native
{
    void finishSceneForMenu();
    void setAssetDirectory(const std::string &);
    // Widescreen (16:9 Hor+, the HUD at the edges): taken at the next frame's start. Any thread.
    void setWidescreen(bool on);
    // The host's frame (the one --capture-frame and cheat scripts count), for diagnostic lines. Any thread.
    void setHostFrame(uint64_t frame);
    // While on, the 2D the game's routines draw is part of topStatusInfo's top-left block (widescreen moves it to the
    // left edge with it): co-op's second gauge, drawn from a hook. The game's thread.
    void setStatusBlock(bool on);
}
