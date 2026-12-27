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
    // While on, the 2D the game's routines draw is part of topStatusInfo's top-left block (widescreen moves it to the
    // left edge with it): co-op's second gauge, drawn from a hook. The game's thread.
    void setStatusBlock(bool on);
    // Online co-op's own view (dc_coop): the scene is drawn from another eye looking the same way as the game's camera,
    // `shift` the eye's move in world space. Only the picture: the game, its camera and memory are left as they are. The
    // renderer asks once a frame, at the scene's first model (the game's thread); false: the game's own view.
    using ViewProvider = bool (*)(const uint8_t *ram, float shift[3]);
    void setViewProvider(ViewProvider provider);
    // Every player's own view (dc_coop), the same on every PC: the game's culling (MGClipVertex) passes what any of them
    // sees, and CFrameVu1::DrawVu1's box test is left out. Up to 4 shifts as ViewProvider's; 0: the game's own culling.
    using CullViews = int (*)(const uint8_t *ram, float (*shifts)[3]);
    void setCullViews(CullViews views);
}
