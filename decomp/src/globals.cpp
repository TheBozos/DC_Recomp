// Small game globals (the small-data area, gp-relative) whose every reader and writer is decompiled here: no
// recompiled code touches them any more (the generated code has no other access to them, gp-relative or absolute;
// the port's runtime none either), so they are the first candidates to leave guest RAM (decomp/README.md, "Native
// state"). Until then they stay at their guest addresses.
#include "dc/decomp/routine.h"

#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        // gp = 0x2A97F0 (_gp).
        constexpr int16_t kEscapeDungeon = -0x6a9c;    // 0x2A2D54, int16: leaving the dungeon by an escape item
        constexpr int16_t kInteriorOut = -0x6a98;      // 0x2A2D58, int16: leaving an interior to the town
        constexpr int16_t kKeyMode = -0x78dc;          // 0x2A1F14: the town's enabled-buttons mask (check_key_mode)
        constexpr int16_t kPlayTimeCounting = -0x795c; // 0x2A1E94: PlayTimeCount adds a frame while set
        constexpr int16_t kSaveData = -0x72e4;         // 0x2A250C: CSaveData * (not moved: read only)

        template <class T> T &global(const Call &call, int16_t offset) { return *Ptr<T>{call.ram, call.gpRelative(offset)}; }
    }

    DC_ROUTINE(0x1f3fa0, "SetEscapeDngFlag__Fi", leaf, none) { global<int16_t>(call, kEscapeDungeon) = static_cast<int16_t>(call.arg(0)); }
    DC_ROUTINE(0x1f3fb0, "GetEscapeDngFlag__Fv", leaf, v0) { call.ret(static_cast<uint32_t>(static_cast<int32_t>(global<int16_t>(call, kEscapeDungeon)))); }
    DC_ROUTINE(0x1f3fc0, "SetInteriorOutFlag__Fi", leaf, none) { global<int16_t>(call, kInteriorOut) = static_cast<int16_t>(call.arg(0)); }
    DC_ROUTINE(0x1f3fd0, "GetInteriorOutFlag__Fv", leaf, v0) { call.ret(static_cast<uint32_t>(static_cast<int32_t>(global<int16_t>(call, kInteriorOut)))); }

    // void EdSetKeyMode(int mask). Returns the mask in v0, all 128 bits of a0 (the original's move).
    DC_ROUTINE(0x1697f0, "EdSetKeyMode__Fi", leaf, none)
    {
        global<uint32_t>(call, kKeyMode) = call.arg(0);
        call.leaveCopy(2, 4);
    }

    // int check_key_mode(int buttons): 1 for 0xFFFF (any), else whether one of them is enabled.
    DC_ROUTINE(0x1697c0, "check_key_mode__Fi", leaf, v0)
    {
        const uint64_t buttons = call.ctx->r[4].ud[0];
        const int64_t mask = static_cast<int32_t>(global<uint32_t>(call, kKeyMode)); // lw: sign-extended
        call.ret(buttons == 0xffff ? 1u : (static_cast<uint64_t>(mask) & buttons) != 0);
    }

    // void CSaveData::AddPlayTime(int frames): + 0x1D4, the play time in frames.
    DC_ROUTINE(0x157b90, "AddPlayTime__9CSaveDataFi", leaf, none)
    {
        uint32_t &playTime = *Ptr<uint32_t>{call.ram, call.arg(0) + 0x1d4};
        playTime += call.arg(1);
        call.leave(3, playTime);
    }

    // void PlayTimeCountFlag(int on); void PlayTimeCount(int): a frame more of play time while counting.
    DC_ROUTINE(0x140f20, "PlayTimeCountFlag__Fi", leaf, none) { global<uint32_t>(call, kPlayTimeCounting) = call.arg(0); }
    DC_ROUTINE(0x140f30, "PlayTimeCount__Fi", calls, none)
    {
        const uint32_t counting = global<uint32_t>(call, kPlayTimeCounting);
        call.leave(3, counting);
        if (!counting)
            return;
        const uint32_t saveData = global<uint32_t>(call, kSaveData);
        call.leave(4, saveData), call.leave(5, 1);
        call.charge(8);
        uint32_t &playTime = *Ptr<uint32_t>{call.ram, saveData + 0x1d4};
        playTime += 1;
        call.leave(3, playTime);
    }
}
