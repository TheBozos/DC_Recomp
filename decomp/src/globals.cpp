// Small game globals (the small-data area, gp-relative) whose every reader and writer is decompiled here: the generated
// code has no other access to them, gp-relative or absolute, and the port's runtime none either. So they left guest RAM
// for the native world (dc/decomp/world.h, decomp/README.md "Native state").
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"
#include "dc/decomp/world.h"

#include <cstdint>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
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
        uint32_t &playTime = DC_FIELD(CSaveData, playTime, call.ram, call.arg(0));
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
            const uint32_t saveData = world().saveDataPtr;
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

    // CheckChar(char): a leaf (no calls).
    DC_ROUTINE(0x140510, "CheckChar__Fc", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3] = {};
        r[4].ud[0] = r[4].ud[0] << 56;
        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 56);
        r[2].ud[0] = 0x20;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = 1;
        }
        r[2].ud[0] = 9;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = 1;
        }
        r[2].ud[0] = 0xa;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = 1;
        }
        r[2].ud[0] = 0xd;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = 1;
        }
        r[2].ud[0] = 0 < r[3].ud[0] ? 1 : 0;
        r[2].ud[0] = r[2].ud[0] ^ 0x1;
        r[2].ud[0] = r[2].ud[0] & 0xff;
        return;
    }

    // keyCtrl(float, float, MOTION_INFO *): a leaf (no calls).
    DC_ROUTINE(0x140570, "keyCtrl__FffP11MOTION_INFO", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[2] = {};
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[13]);
            call.leaveCondition(c);
            if (!c)
                goto L14059c;
        }
        {
            const bool c = bozo::ps2f::eq(f[0], f[12]);
            call.leaveCondition(c);
            if (c)
                goto L140658;
        }
    L14059c:
        r[2].ud[0] = 2;
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[12], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1405c8;
        }
        r[3].ud[0] = 0xffffffffbf800000ull;
        f[0] = r[3].uw[0];
        f[12] = bozo::fmul(call.ctx, f[12], f[0]);
    L1405c8:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[13], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1405f0;
        }
        r[3].ud[0] = 0xffffffffbf800000ull;
        f[0] = r[3].uw[0];
        f[13] = bozo::fmul(call.ctx, f[13], f[0]);
    L1405f0:
        {
            const bool c = bozo::ps2f::lt(f[12], f[13]);
            call.leaveCondition(c);
            if (c)
                goto L14060c;
        }
        f[1] = f[12];
        goto L140610;
    L14060c:
        f[1] = f[13];
    L140610:
        f[0] = gpWord(call, -0x7f80);
        f[1] = bozo::fadd(call.ctx, f[0], f[1]);
        f[0] = gpWord(call, -0x7c24);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        word(call, r[4].uw[0] + 0x28) = f[1];
        f[0] = gpWord(call, -0x7f2c);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L14063c;
        }
        word(call, r[4].uw[0] + 0x28) = f[0];
    L14063c:
        f[1] = bozo::fadd(call.ctx, f[12], f[13]);
        f[0] = gpWord(call, -0x7e90);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L140658;
        }
        r[2].ud[0] = 1;
    L140658:
        return;
    }

    // unitRotation(CFrameVu1 *, float): it calls CFrame::GetRotation, fptodp, _dpfle, dpsub, dptofp, _dpfge.
    DC_ROUTINE(0x140810, "unitRotation__FP9CFrameVu1f", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x14083c: goto L14083c;
        case 0x140888: goto L140888;
        case 0x140898: goto L140898;
        case 0x1408ac: goto L1408ac;
        case 0x1408bc: goto L1408bc;
        case 0x1408e0: goto L1408e0;
        case 0x1408f0: goto L1408f0;
        case 0x1408fc: goto L1408fc;
        case 0x14090c: goto L14090c;
        case 0x14091c: goto L14091c;
        case 0x14094c: goto L14094c;
        case 0x14095c: goto L14095c;
        case 0x1409b0: goto L1409b0;
        case 0x1409c0: goto L1409c0;
        case 0x140a18: goto L140a18;
        case 0x140a28: goto L140a28;
        case 0x140a4c: goto L140a4c;
        case 0x140a5c: goto L140a5c;
        default: break;
        }
        call.open(0x50, saves);
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        f[21] = f[12];
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x128e30, 0x14083c)) // CFrame::GetRotation
            return;
    L14083c:
        r[17].ud[0] = sx(call.sp() + 0x44);
        f[0] = word(call, r[17].uw[0]);
        f[20] = bozo::fsub(call.ctx, f[21], f[0]);
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L140878;
        }
        r[2].ud[0] = 0xffffffffbf800000ull;
        f[0] = r[2].uw[0];
        f[22] = bozo::fmul(call.ctx, f[0], f[20]);
        goto L14087c;
    L140878:
        f[22] = f[20];
    L14087c:
        f[12] = f[22];
        if (call.callGuest(8, 0x111240, 0x140888)) // fptodp
            return;
    L140888:
        r[5].ud[0] = dword(call, call.gpRelative(-0x7fe8));
        r[4] = r[2];
        if (call.callGuest(8, 0x100130, 0x140898)) // _dpfle
            return;
    L140898:
        if (r[2].ud[0] != 0)
        {
            f[12] = f[22];
            if (call.callGuest(8, 0x111240, 0x1408ac)) // fptodp
                return;
        L1408ac:
            r[5].ud[0] = dword(call, call.gpRelative(-0x7fb0));
            r[4] = r[2];
            if (call.callGuest(8, 0x100130, 0x1408bc)) // _dpfle
                return;
        L1408bc:
            if (r[2].ud[0] == 0)
                goto L140928;
            f[20] = 0;
        }
        else
        {
            r[16].ud[0] = dword(call, call.gpRelative(-0x7fa8));
            f[12] = f[22];
            if (call.callGuest(8, 0x111240, 0x1408e0)) // fptodp
                return;
        L1408e0:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x10fe10, 0x1408f0)) // dpsub
                return;
        L1408f0:
            r[4] = r[2];
            if (call.callGuest(8, 0x110648, 0x1408fc)) // dptofp
                return;
        L1408fc:
            f[22] = f[0];
            f[12] = f[22];
            if (call.callGuest(8, 0x111240, 0x14090c)) // fptodp
                return;
        L14090c:
            r[5].ud[0] = dword(call, call.gpRelative(-0x7fb0));
            r[4] = r[2];
            if (call.callGuest(8, 0x100130, 0x14091c)) // _dpfle
                return;
        L14091c:
            if (r[2].ud[0] != 0)
            {
                f[20] = 0;
            }
        }
    L140928:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L14098c;
        }
        f[12] = f[20];
        if (call.callGuest(8, 0x111240, 0x14094c)) // fptodp
            return;
    L14094c:
        r[5].ud[0] = dword(call, call.gpRelative(-0x7fe8));
        r[4] = r[2];
        if (call.callGuest(8, 0x100130, 0x14095c)) // _dpfle
            return;
    L14095c:
        if (r[2].ud[0] != 0)
        {
            f[1] = word(call, r[17].uw[0]);
            f[0] = gpWord(call, -0x7bd4);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[17].uw[0]) = f[0];
        }
        else
        {
            f[1] = word(call, r[17].uw[0]);
            f[0] = gpWord(call, -0x7bd4);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, r[17].uw[0]) = f[0];
        }
    L14098c:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L1409f0;
        }
        f[12] = f[20];
        if (call.callGuest(8, 0x111240, 0x1409b0)) // fptodp
            return;
    L1409b0:
        r[5].ud[0] = dword(call, call.gpRelative(-0x7fa0));
        r[4] = r[2];
        if (call.callGuest(8, 0x100180, 0x1409c0)) // _dpfge
            return;
    L1409c0:
        if (r[2].ud[0] != 0)
        {
            f[1] = word(call, r[17].uw[0]);
            f[0] = gpWord(call, -0x7bd4);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, r[17].uw[0]) = f[0];
        }
        else
        {
            f[1] = word(call, r[17].uw[0]);
            f[0] = gpWord(call, -0x7bd4);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[17].uw[0]) = f[0];
        }
    L1409f0:
        f[0] = 0;
        {
            const bool c = bozo::ps2f::eq(f[0], f[20]);
            call.leaveCondition(c);
            if (!c)
                goto L140a0c;
        }
        word(call, r[17].uw[0]) = f[21];
    L140a0c:
        f[12] = word(call, r[17].uw[0]);
        if (call.callGuest(8, 0x111240, 0x140a18)) // fptodp
            return;
    L140a18:
        r[5].ud[0] = dword(call, call.gpRelative(-0x7fa0));
        r[4] = r[2];
        if (call.callGuest(8, 0x100130, 0x140a28)) // _dpfle
            return;
    L140a28:
        if (r[2].ud[0] != 0)
        {
            f[1] = word(call, r[17].uw[0]);
            f[0] = gpWord(call, -0x7bd0);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            word(call, r[17].uw[0]) = f[0];
        }
        f[12] = word(call, r[17].uw[0]);
        if (call.callGuest(8, 0x111240, 0x140a4c)) // fptodp
            return;
    L140a4c:
        r[5].ud[0] = dword(call, call.gpRelative(-0x7fe8));
        r[4] = r[2];
        if (call.callGuest(8, 0x100180, 0x140a5c)) // _dpfge
            return;
    L140a5c:
        if (r[2].ud[0] != 0)
        {
            f[1] = word(call, r[17].uw[0]);
            f[0] = gpWord(call, -0x7bd0);
            f[0] = bozo::fsub(call.ctx, f[1], f[0]);
            word(call, r[17].uw[0]) = f[0];
        }
        f[0] = word(call, r[17].uw[0]);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        goto out;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x140810, 0x14083c, 0x140888, 0x140898, 0x1408ac, 0x1408bc, 0x1408e0, 0x1408f0, 0x1408fc, 0x14090c,
               0x14091c, 0x14094c, 0x14095c, 0x1409b0, 0x1409c0, 0x140a18, 0x140a28, 0x140a4c, 0x140a5c);

    // LoadOverlay(int): it calls strcmp, strcpy, strcat, mwLoadOverlay.
    DC_ROUTINE(0x140aa0, "LoadOverlay__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x140ae0: goto L140ae0;
        case 0x140afc: goto L140afc;
        case 0x140b14: goto L140b14;
        case 0x140b48: goto L140b48;
        case 0x140b5c: goto L140b5c;
        case 0x140b6c: goto L140b6c;
        default: break;
        }
        call.open(0xb0, saves);
        r[4].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = 0x250000;
        r[3].ud[0] = 0x251a40;
        r[17].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(word(call, r[17].uw[0]));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[4].uw[0])));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 0x250000;
            r[5].ud[0] = 0x251a80;
            if (call.callGuest(8, 0x105420, 0x140ae0)) // strcmp
                return;
        L140ae0:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x250000;
                r[4].ud[0] = 0x251a80;
                r[5].ud[0] = sx(word(call, r[17].uw[0]));
                if (call.callGuest(8, 0x105568, 0x140afc)) // strcpy
                    return;
            L140afc:
                r[1].ud[0] = 0x2a0000;
                r[16].ud[0] = sx(overlayLoadAddress(call.ram).address);
                r[2].ud[0] = 0x250000;
                r[6].ud[0] = 0x251b00;
                r[5].ud[0] = sx(call.sp() + 0x30);
                r[4].ud[0] = 4;
            L140b14:
                lq(call.ram, r[6].uw[0], &r[3]);
                lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x20);
                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                sq(call.ram, r[5].uw[0], &r[3]);
                sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x20);
                if (sd(r[4].ud[0]) > 0)
                {
                    if (call.checkpoint(32, 0x140b14))
                        return;
                    goto L140b14;
                }
                r[4].ud[0] = sx(call.sp() + 0x30);
                r[5].ud[0] = sx(word(call, r[17].uw[0]));
                if (call.callGuest(8, 0x1052f0, 0x140b48)) // strcat
                    return;
            L140b48:
                r[4].ud[0] = sx(call.sp() + 0x30);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x299218;
                if (call.callGuest(8, 0x1052f0, 0x140b5c)) // strcat
                    return;
            L140b5c:
                r[4].ud[0] = sx(call.sp() + 0x30);
                r[5] = r[16];
                if (call.callGuest(8, 0x122f40, 0x140b6c)) // mwLoadOverlay
                    return;
            }
        }
    L140b6c:
        goto out;
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x140aa0, 0x140ae0, 0x140afc, 0x140b14, 0x140b48, 0x140b5c, 0x140b6c);

    // LoadSndTxt(): it calls CSound::LoadSeInf, CSound::LoadSqInf, SndInitSeTable.
    DC_ROUTINE(0x140e90, "LoadSndTxt__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x140ee8: goto L140ee8;
        case 0x140f00: goto L140f00;
        case 0x140f08: goto L140f08;
        default: break;
        }
        call.open(0x3ba8, saves);
        r[29].ud[0] = sx(call.sp() + 0xffff8008);
        sq(call.ram, (call.sp() + 0x10), &r[31]);
        sq(call.ram, call.sp(), &r[16]);
        r[16].ud[0] = sx(call.sp() + 0x20);
        r[3].ud[0] = r[16].ud[0] & 0x3f;
        if (sd(r[16].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x40);
            }
        }
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 0x40;
            r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        }
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299360;
        r[6] = r[16];
        if (call.callGuest(8, 0x144bc0, 0x140ee8)) // CSound::LoadSeInf
            return;
    L140ee8:
        r[4].ud[0] = sx(call.gpRelative(-0x72c4));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x299380;
        r[6] = r[16];
        if (call.callGuest(8, 0x144a90, 0x140f00)) // CSound::LoadSqInf
            return;
    L140f00:
        if (call.callGuest(8, 0x159390, 0x140f08)) // SndInitSeTable
            return;
    L140f08:
        lq(call.ram, (call.sp() + 0x10), &r[31]);
        lq(call.ram, call.sp(), &r[16]);
        r[29].ud[0] = sx(call.sp() + 0x7ff8);
        goto out;
    out:
        call.close(0x3ba8, saves);
    }
    DC_RESUMES(0x140e90, 0x140ee8, 0x140f00, 0x140f08);

    // EdGetRXf(int): it calls check_key_mode, CGamePad::GetRXf.
    DC_ROUTINE(0x169800, "EdGetRXf__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x169810: goto L169810;
        case 0x169828: goto L169828;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1697c0, 0x169810)) // check_key_mode
            return;
    L169810:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b690, 0x169828)) // CGamePad::GetRXf
                return;
        L169828:
        }
        else
        {
            f[0] = 0;
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x169800, 0x169810, 0x169828);

    // EdGetRYf(int): it calls check_key_mode, CGamePad::GetRYf.
    DC_ROUTINE(0x169850, "EdGetRYf__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x169860: goto L169860;
        case 0x169878: goto L169878;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1697c0, 0x169860)) // check_key_mode
            return;
    L169860:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b6d0, 0x169878)) // CGamePad::GetRYf
                return;
        L169878:
        }
        else
        {
            f[0] = 0;
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x169850, 0x169860, 0x169878);

    // EdGetLXf(int): it calls check_key_mode, CGamePad::GetLXf.
    DC_ROUTINE(0x1698a0, "EdGetLXf__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1698b0: goto L1698b0;
        case 0x1698c8: goto L1698c8;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1697c0, 0x1698b0)) // check_key_mode
            return;
    L1698b0:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b710, 0x1698c8)) // CGamePad::GetLXf
                return;
        L1698c8:
        }
        else
        {
            f[0] = 0;
        }
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1698a0, 0x1698b0, 0x1698c8);

    // MoveImageTest(sceVif1Packet *, int, int, int, const CRect<i> &, int, int, int, int, int, int): it calls
    // sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD, sceVif1PkCloseGifTag,
    // sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x140660, "MoveImageTest__FP13sceVif1PacketiiiRC8CRect<i>iiiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1406b4: goto L1406b4;
        case 0x1406c4: goto L1406c4;
        case 0x1406dc: goto L1406dc;
        case 0x140744: goto L140744;
        case 0x140788: goto L140788;
        case 0x1407a8: goto L1407a8;
        case 0x1407bc: goto L1407bc;
        case 0x1407c8: goto L1407c8;
        case 0x1407d4: goto L1407d4;
        default: break;
        }
        call.open(0x90, saves);
        r[22] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        r[16] = r[10];
        r[23] = r[11];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x1406b4)) // sceVif1PkCnt
            return;
    L1406b4:
        r[4] = r[22];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x1406c4)) // sceVif1PkOpenDirectCode
            return;
    L1406c4:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[22];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x1406dc)) // sceVif1PkOpenGifTag
            return;
    L1406dc:
        r[3].ud[0] = r[21].ud[0] << 32;
        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 32);
        r[2].ud[0] = r[20].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 16;
        r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[2].ud[0] = r[19].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 24;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = r[17].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = r[16].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 48;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = r[23].ud[0] << 32;
        r[2].ud[0] = static_cast<uint64_t>(sd(r[2].ud[0]) >> 32);
        r[2].ud[0] = r[2].ud[0] << 56;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 0x50;
        if (call.callGuest(8, 0x121028, 0x140744)) // sceVif1PkAddGsAD
            return;
    L140744:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[3].ud[0] = r[2].ud[0] << 16;
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x90));
        r[2].ud[0] = r[2].ud[0] << 32;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x98));
        r[2].ud[0] = r[2].ud[0] << 48;
        r[3].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0xa0));
        r[2].ud[0] = r[2].ud[0] << 59;
        r[6].ud[0] = r[2].ud[0] | r[3].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 0x51;
        if (call.callGuest(8, 0x121028, 0x140788)) // sceVif1PkAddGsAD
            return;
    L140788:
        r[3].ud[0] = sx(word(call, r[18].uw[0] + 0x8));
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0xc));
        r[2].ud[0] = r[2].ud[0] << 32;
        r[6].ud[0] = r[3].ud[0] | r[2].ud[0];
        r[4] = r[22];
        r[5].ud[0] = 0x52;
        if (call.callGuest(8, 0x121028, 0x1407a8)) // sceVif1PkAddGsAD
            return;
    L1407a8:
        r[4] = r[22];
        r[5].ud[0] = 0x53;
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x121028, 0x1407bc)) // sceVif1PkAddGsAD
            return;
    L1407bc:
        r[4] = r[22];
        if (call.callGuest(8, 0x120ed8, 0x1407c8)) // sceVif1PkCloseGifTag
            return;
    L1407c8:
        r[4] = r[22];
        if (call.callGuest(8, 0x120e90, 0x1407d4)) // sceVif1PkCloseDirectCode
            return;
    L1407d4:
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x140660, 0x1406b4, 0x1406c4, 0x1406dc, 0x140744, 0x140788, 0x1407a8, 0x1407bc, 0x1407c8, 0x1407d4);
    DC_REPLACED(0x140660);

    // SetEnv(sceVif1Packet *): it calls sceVif1PkCnt, sceVif1PkOpenDirectCode, sceVif1PkOpenGifTag, sceVif1PkAddGsAD,
    // sceVif1PkCloseGifTag, sceVif1PkCloseDirectCode.
    DC_ROUTINE(0x140da0, "SetEnv__FP13sceVif1Packet", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x140dbc: goto L140dbc;
        case 0x140dcc: goto L140dcc;
        case 0x140de4: goto L140de4;
        case 0x140dfc: goto L140dfc;
        case 0x140e14: goto L140e14;
        case 0x140e2c: goto L140e2c;
        case 0x140e44: goto L140e44;
        case 0x140e58: goto L140e58;
        case 0x140e64: goto L140e64;
        case 0x140e70: goto L140e70;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[5] = {};
        if (call.callGuest(8, 0x120c80, 0x140dbc)) // sceVif1PkCnt
            return;
    L140dbc:
        r[4] = r[16];
        r[5] = {};
        if (call.callGuest(8, 0x120e38, 0x140dcc)) // sceVif1PkOpenDirectCode
            return;
    L140dcc:
        r[2].ud[0] = 0x1c70000;
        r[2].ud[0] = 0x1c752c0;
        r[4] = r[16];
        lq(call.ram, r[2].uw[0], &r[5]);
        if (call.callGuest(8, 0x120ec0, 0x140de4)) // sceVif1PkOpenGifTag
            return;
    L140de4:
        r[2].ud[0] = sx(call.gpRelative(-0x7420));
        r[4] = r[16];
        r[5].ud[0] = 0x14;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x140dfc)) // sceVif1PkAddGsAD
            return;
    L140dfc:
        r[2].ud[0] = sx(call.gpRelative(-0x7418));
        r[4] = r[16];
        r[5].ud[0] = 0x47;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x140e14)) // sceVif1PkAddGsAD
            return;
    L140e14:
        r[2].ud[0] = sx(call.gpRelative(-0x7410));
        r[4] = r[16];
        r[5].ud[0] = 0x4e;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x140e2c)) // sceVif1PkAddGsAD
            return;
    L140e2c:
        r[2].ud[0] = sx(call.gpRelative(-0x7408));
        r[4] = r[16];
        r[5].ud[0] = 0x42;
        r[6].ud[0] = dword(call, r[2].uw[0]);
        if (call.callGuest(8, 0x121028, 0x140e44)) // sceVif1PkAddGsAD
            return;
    L140e44:
        r[4] = r[16];
        r[5].ud[0] = 8;
        r[6].ud[0] = 5;
        if (call.callGuest(8, 0x121028, 0x140e58)) // sceVif1PkAddGsAD
            return;
    L140e58:
        r[4] = r[16];
        if (call.callGuest(8, 0x120ed8, 0x140e64)) // sceVif1PkCloseGifTag
            return;
    L140e64:
        r[4] = r[16];
        if (call.callGuest(8, 0x120e90, 0x140e70)) // sceVif1PkCloseDirectCode
            return;
    L140e70:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x140da0, 0x140dbc, 0x140dcc, 0x140de4, 0x140dfc, 0x140e14, 0x140e2c, 0x140e44, 0x140e58, 0x140e64,
               0x140e70);
    DC_REPLACED(0x140da0);
}
