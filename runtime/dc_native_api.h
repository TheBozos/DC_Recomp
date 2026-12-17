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
    // What the HUD hooks run as the game's own (decomp/README.md: the decompiled routine when there is one); unset, the
    // recompiled functions. Before install.
    void setOriginal(RecompiledFunction (*original)(Runtime &, uint32_t));
    // The routines it only calls (SetTextureInfo): the decompiled ones once bound (decomp's portRoutine).
    void setRoutine(RecompiledFunction (*routine)(Runtime &, uint32_t));
}
