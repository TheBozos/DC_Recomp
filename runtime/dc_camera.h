#pragma once
// Camera in front of walls (issue #91), an option (off by default, as the game plays): in a dungeon the camera follows
// the party at its distance through pillars and walls (the dungeons' script camera tests no wall; the towns' own camera
// code does, EdMoveChara). With the option on, each frame the dungeon camera is placed, the line from what it looks at
// (the party) to it is tested against the floor's walls (the game's own collision, setCollisionData, as the party's
// moves are); a wall on it brings the camera in front of the wall. The game's own camera smoothing (CCamera::Step)
// then eases it back out once the wall is no longer in the way. Not online: there the game's camera must be the same
// on every PC whatever each one's option, and each PC's picture is its own player's view, which keeps out of walls
// itself (dc_coop).
#include "bozo/port.h"
#include "bozo/runtime.h"
#include <filesystem>

namespace dc::camera
{
    bool avoidWalls();
    // Saved to the settings file (setSettingsFile) when one is set.
    void setAvoidWalls(bool on);
    // <user folder>/camera.ini: read now, written on each change. DC_CAMERA_WALLS=0 / 1 overrides it for a run.
    void setSettingsFile(const std::filesystem::path &file);

    // original: a hooked routine's original (decomp's portOriginal; null: the recompiled one); routine: a routine it
    // only calls (decomp's portRoutine; null: the recompiled one).
    void install(Runtime &runtime, bozo::port::Registry &registry,
                 RecompiledFunction (*original)(Runtime &, uint32_t) = nullptr,
                 RecompiledFunction (*routine)(Runtime &, uint32_t) = nullptr);
    // Where a game word lives (dc::decomp::home): the words that left guest RAM for the native world (main's mode)
    // are read there. Unset: guest RAM.
    void setHome(uint8_t *(*home)(uint8_t *ram, uint32_t address));
    // The nearest wall on the line from `from` to `to` (0..1 along it; 1: none), the floor's walls as above. From a hook
    // in the game's thread (its context's gp); the scratch it borrows is put back as it was.
    float wallAlong(uint8_t *ram, const R5900Context *ctx, Runtime *rt, const float from[3], const float to[3]);
}
