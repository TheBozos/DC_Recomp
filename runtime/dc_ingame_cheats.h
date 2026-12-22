#pragma once
#include "bozo/app/video_settings.h"
#include <cstdint>
#include <filesystem>
#include <memory>
struct Runtime;
struct R5900Context;
namespace bozo::port { class Registry; }
namespace bozo::state { class Archive; }
namespace dc::cheats {
    // The original Options lifecycle stays in charge of loading, fading and
    // returning to gameplay. Native pages share the existing cheat controls.
    // original: what the four Options handlers run as theirs (decomp/README.md: the decompiled routine when there is
    // one); without it, the recompiled functions.
    using Original = void (*)(uint8_t *, R5900Context *, Runtime *);
    void installIngameMenu(Runtime &, bozo::port::Registry &, void (*prepareScene)() = nullptr,
                           Original (*original)(Runtime &, uint32_t) = nullptr);
    bool takeIngameQuitRequest(); // consumed at the application's frame boundary
    // The windowed build, before the game thread starts: the window's settings for the Graphics page (without them,
    // as headless, the page says they are unavailable).
    void setGraphicsAccess(bozo::app::video::Shared (*shared)(), void (*post)(const bozo::app::video::Settings &, bool));
    // The windowed build, before the game thread starts: game.ini, where the Language page saves the choice for the
    // next start (without it, as headless, the page says it needs the game window).
    void setLanguageFile(const std::filesystem::path &gameIni);
    // Save states: the native Options pages' state; on load the font is decoded again from `ram`.
    void menuState(bozo::state::Archive &, const uint8_t *ram);
    // The native Options pages' state, copied and put back as it was (the decomp's check runs the Options handlers
    // twice, the decompiled routine then the original, from the same state: decomp/core/install.cpp).
    struct IngameMenuCopy;
    std::shared_ptr<IngameMenuCopy> copyIngameMenu();
    void restoreIngameMenu(const IngameMenuCopy &);
}
