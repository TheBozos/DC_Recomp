// Small game globals (the small-data area, gp-relative) whose every reader and writer is decompiled here: the generated
// code has no other access to them, gp-relative or absolute, and the port's runtime none either. So they left guest RAM
// for the native world (dc/decomp/world.h, decomp/README.md "Native state").
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr int16_t kSaveData = -0x72e4;         // gp - 0x72E4 = 0x2A250C: CSaveData * (stays: read only here)
    }

    DC_ROUTINE(0x1f3fa0, "SetEscapeDngFlag__Fi", leaf, none) { world().escapeDungeon = static_cast<int16_t>(call.arg(0)); }
    DC_ROUTINE(0x1f3fb0, "GetEscapeDngFlag__Fv", leaf, v0) { call.ret(static_cast<uint32_t>(static_cast<int32_t>(world().escapeDungeon))); }
    DC_ROUTINE(0x1f3fc0, "SetInteriorOutFlag__Fi", leaf, none) { world().interiorOut = static_cast<int16_t>(call.arg(0)); }
    DC_ROUTINE(0x1f3fd0, "GetInteriorOutFlag__Fv", leaf, v0) { call.ret(static_cast<uint32_t>(static_cast<int32_t>(world().interiorOut))); }

    // void EdSetKeyMode(int mask). Returns the mask in v0, all 128 bits of a0 (the original's move).
    DC_ROUTINE(0x1697f0, "EdSetKeyMode__Fi", leaf, none)
    {
        world().keyMode = call.arg(0);
        call.leaveCopy(2, 4);
    }

    // int check_key_mode(int buttons): 1 for 0xFFFF (any), else whether one of them is enabled.
    DC_ROUTINE(0x1697c0, "check_key_mode__Fi", leaf, v0)
    {
        const uint64_t buttons = call.ctx->r[4].ud[0];
        const int64_t mask = static_cast<int32_t>(world().keyMode); // lw: sign-extended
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
    DC_ROUTINE(0x140f20, "PlayTimeCountFlag__Fi", leaf, none) { world().playTimeCounting = call.arg(0); }
    DC_ROUTINE(0x140f30, "PlayTimeCount__Fi", calls, none)
    {
        if (call.from == 0x140f54) // run on after AddPlayTime
            return call.close(0x10, {{31, 0}});
        const uint32_t counting = world().playTimeCounting;
        call.open(0x10, {{31, 0}});
        call.leave(3, counting);
        if (counting)
        {
            const uint32_t saveData = *Ptr<uint32_t>{call.ram, call.gpRelative(kSaveData)};
            call.leave(4, saveData), call.leave(5, 1);
            if (call.callSite(8, 0x157b90, 0x140f54))
                return;
            uint32_t &playTime = *Ptr<uint32_t>{call.ram, saveData + 0x1d4};
            playTime += 1;
            call.leave(3, playTime);
        }
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x140f30, 0x140f54);

    // The menu's character effect: whether it is loaded (Set/Get), and the last kind asked for (written only).
    DC_ROUTINE(0x20d050, "SetMenuCharaEffectReadFlag__Fi", leaf, none) { world().menuCharaEffectRead = static_cast<int16_t>(call.arg(0)); }
    DC_ROUTINE(0x20d060, "GetMenuCharaEffectReadFlag__Fv", leaf, v0) { call.ret(static_cast<uint32_t>(static_cast<int32_t>(world().menuCharaEffectRead))); }
    DC_ROUTINE(0x20d090, "SetOldEffectKind__Fi", leaf, none) { world().oldEffectKind = static_cast<int16_t>(call.arg(0)); }
    // int GetNowTestNo(): a debug test number, 1 in the shipped game (nothing writes it).
    DC_ROUTINE(0x20d1c0, "GetNowTestNo__Fv", leaf, v0) { call.ret(static_cast<uint32_t>(world().nowTestNo)); }
}
