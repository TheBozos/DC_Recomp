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

    // void initialize_data(): the system messages and the sound text loaded, the dungeon floor none (-1) between.
    DC_ROUTINE(0x141080, "initialize_data__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x141090: goto messages;
        case 0x1410a0: goto out;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        if (call.callGuest(8, 0x140f70, 0x141090)) // LoadSystemMessage
            return;
    messages:
        r[2].ud[0] = ~0ull;
        world().dungeonFloor = -1;
        if (call.callGuest(8, 0x140e90, 0x1410a0)) // LoadSndTxt
            return;
    out:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x141080, 0x141090, 0x1410a0);

    // void init_all(): the boot's set-up. The IOP rebooted with the disc's IOPRP211 image (retried until
    // sceSifRebootIop takes it, then waited for), the CD and file system started twice around it, the nine IOP modules
    // loaded (each retried until it loads), then the CD files, the DMA channels' register blocks (VIF1 at 0x10009000,
    // which stays in its guest word: others read it; GIF at 0x1000A000 and fromSPR at 0x1000D000, which nothing reads:
    // DMA remnants the port's native graphics never use), the graphics (MGInit), the memory files, the data buffers and
    // the background reads.
    DC_ROUTINE(0x140b90, "init_all__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        constexpr uint32_t kSifInitRpc = 0x116c48, kCdInit = 0x10b010, kCdMmode = 0x10b950, kRebootIop = 0x119558,
                           kSyncIop = 0x119510, kFsReset = 0x117de0, kLoadModule = 0x119078;
        constexpr uint32_t kImage = 0x299220, kModules = 0x299240; // "cdrom0:\MODULES\IOPRP211.IMG;1", then 9 x 0x20
        uint32_t module = 0;
        switch (call.from)
        {
        case 0x140ba4: goto rpc;
        case 0x140bb0: goto cd;
        case 0x140bbc: goto reboot;
        case 0x140bcc: goto rebooted;
        case 0x140bd4: goto sync;
        case 0x140bdc: goto synced;
        case 0x140bf0: goto rpc2;
        case 0x140bfc: goto cd2;
        case 0x140c08: goto mmode2;
        case 0x140c10: module = 0; goto load;
        case 0x140c28: module = 0; goto loaded;
        case 0x140c30: module = 1; goto load;
        case 0x140c48: module = 1; goto loaded;
        case 0x140c50: module = 2; goto load;
        case 0x140c68: module = 2; goto loaded;
        case 0x140c70: module = 3; goto load;
        case 0x140c88: module = 3; goto loaded;
        case 0x140c90: module = 4; goto load;
        case 0x140ca8: module = 4; goto loaded;
        case 0x140cb0: module = 5; goto load;
        case 0x140cc8: module = 5; goto loaded;
        case 0x140cd0: module = 6; goto load;
        case 0x140ce8: module = 6; goto loaded;
        case 0x140cf0: module = 7; goto load;
        case 0x140d08: module = 7; goto loaded;
        case 0x140d10: module = 8; goto load;
        case 0x140d28: module = 8; goto loaded;
        case 0x140d38: goto files;
        case 0x140d78: goto graphics;
        case 0x140d80: goto memory;
        case 0x140d88: goto buffers;
        case 0x140d90: goto out;
        default: break;
        }
        call.open(0x10, {{31, 0}});
        r[4] = {};
        if (call.callGuest(8, kSifInitRpc, 0x140ba4))
            return;
    rpc:
        r[4] = {};
        if (call.callGuest(8, kCdInit, 0x140bb0))
            return;
    cd:
        r[4].ud[0] = 2;
        if (call.callGuest(8, kCdMmode, 0x140bbc))
            return;
    reboot:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = kImage;
        if (call.callGuest(8, kRebootIop, 0x140bcc))
            return;
    rebooted:
        if (r[2].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x140bbc))
                return;
            goto reboot;
        }
    sync:
        if (call.callGuest(8, kSyncIop, 0x140bdc))
            return;
    synced:
        if (r[2].ud[0] == 0)
        {
            if (call.checkpoint(32, 0x140bd4))
                return;
            goto sync;
        }
        r[4] = {};
        if (call.callGuest(8, kSifInitRpc, 0x140bf0))
            return;
    rpc2:
        r[4] = {};
        if (call.callGuest(8, kCdInit, 0x140bfc))
            return;
    cd2:
        r[4].ud[0] = 2;
        if (call.callGuest(8, kCdMmode, 0x140c08))
            return;
    mmode2:
        if (call.callGuest(8, kFsReset, 0x140c10))
            return;
        // The modules, each retried until it loads: the call at 0x140c10 + 0x20 * i returns to 0x140c28 + 0x20 * i,
        // and the retry goes back to its own load (the back edge's checkpoint names that load's address).
        for (module = 0; module < 9; ++module)
        {
        load:
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = kModules + 0x20 * module;
            r[5] = {};
            r[6] = {};
            if (call.callGuest(8, kLoadModule, 0x140c28 + 0x20 * module))
                return;
        loaded:
            if (static_cast<int64_t>(r[2].ud[0]) < 0)
            {
                if (call.checkpoint(32, 0x140c10 + 0x20 * module))
                    return;
                goto load;
            }
        }
        if (call.callGuest(8, 0x13f210, 0x140d38)) // InitCDFile
            return;
    files:
        r[4].ud[0] = 1;
        r[2].ud[0] = 0x10009000;
        world().vif1Channel = 0x10009000; // VIF1's channel (was 0x2A2538)
        r[4].ud[0] = 2;
        r[2].ud[0] = 0x1000a000;
        world().gifChannel = 0x1000a000;
        r[4].ud[0] = 8;
        r[2].ud[0] = 0x1000d000;
        world().fromSprChannel = 0x1000d000;
        if (call.callGuest(8, 0x12c220, 0x140d78)) // MGInit
            return;
    graphics:
        if (call.callGuest(8, 0x13f350, 0x140d80)) // InitMemoryFile
            return;
    memory:
        if (call.callGuest(8, 0x125bc0, 0x140d88)) // BufferAllClear
            return;
    buffers:
        if (call.callGuest(8, 0x13ea50, 0x140d90)) // InitReadBG
            return;
    out:
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x140b90, 0x140ba4, 0x140bb0, 0x140bbc, 0x140bcc, 0x140bd4, 0x140bdc, 0x140bf0, 0x140bfc, 0x140c08,
               0x140c10, 0x140c28, 0x140c30, 0x140c48, 0x140c50, 0x140c68, 0x140c70, 0x140c88, 0x140c90, 0x140ca8,
               0x140cb0, 0x140cc8, 0x140cd0, 0x140ce8, 0x140cf0, 0x140d08, 0x140d10, 0x140d28, 0x140d38, 0x140d78,
               0x140d80, 0x140d88, 0x140d90);
}
