// The battle's small menus run from an event: the character select (BtMiniChrSelect_Init / _Loop: the quick
// change screen started, waited on two frames, then closed) and the item select (BtMiniItemSelect / _Loop: the
// event item select started over the item pack, the choice written back). Each is a step counter (0 start, 1 wait,
// 2 open, 3 closing). And the escape (BtEscape_Init / _Loop: its effect read, then played once loaded). The steps,
// the character, the wait and the escape's data left guest RAM for the native world (world.h: btMini...,
// btEscape...). The pickups of a gate key (BtGetGateKey_Init / _Loop: its model shown on the player, the camera on
// the player, its message, the OK) and of an attachment (BtGetAttach_Init / _Loop: given, its message, the OK) share a
// step counter; it and the key left guest RAM (world.h: btGetStep, btGateKeyItem). Their calls into the dungeon
// overlay (0x1DC12C0: the battle's pause, 0x1DC1300, 0x1DBE970) go through the runtime like any call.
// BtAtraGetShort_Loop shows Atla found in a dungeon; its message and the message window's fade left guest RAM
// (world.h: btAtraShortMes, btAtraMesFade). BtGetTreasureboxSmall_Loop opens a small treasure box; its item's scale
// left guest RAM (world.h: btTreasureScale). BtGetTreasureboxSmall_Init opens it: the item and its count (also an
// attachment's) left guest RAM (world.h: btItem, btItemCount).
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
        constexpr uint32_t kPause = 0x1dc12c0, kPaused = 0x1ea7690;
        // The escape's allocator, the battle's event, its message switch, the auto camera's trial, the follow camera.
        constexpr uint32_t kAllocator = 0x1f06850, kEvent = 0x1dc448c, kMessageOn = 0x1dc451c, kAutoCam = 0x1dbe970,
                           kFollow = 0x1dc48e0;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void BtMiniChrSelect_Init(int chara): the battle unpaused (0x1DC12C0(0)), step 0, the character kept.
    DC_ROUTINE(0x1d3290, "BtMiniChrSelect_Init__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        if (call.from == 0x1d32ac)
            goto paused;
        call.open(0x20, saves);
        r[16] = r[4];
        r[4] = {};
        if (call.callGuest(8, kPause, 0x1d32ac))
            return;
    paused:
        r[1].ud[0] = 0x1ea0000;
        word(call, kPaused) = 0;
        world().btMiniChrStep = 0;
        world().btMiniChr = r[16].uw[0];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1d3290, 0x1d32ac);

    // int BtMiniChrSelect_Loop(): one frame of the character select; 1 once it closed.
    DC_ROUTINE(0x1d32d0, "BtMiniChrSelect_Loop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d3388: goto started;
        case 0x1d33a4: goto out;
        case 0x1d33b8: goto unpaused;
        case 0x1d33d8: goto closed;
        case 0x1d33e0: goto out;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = {};
        r[4].ud[0] = sx(w.btMiniChrStep);
        r[2].ud[0] = 3;
        if (r[4].ud[0] == 3)
            goto closing;
        r[2].ud[0] = 2;
        if (r[4].ud[0] == 2)
            goto open;
        r[3].ud[0] = 1;
        if (r[4].ud[0] == 1)
        {
            r[2].ud[0] = sx(w.btMiniChrWait + 1);
            w.btMiniChrWait = r[2].uw[0];
            r[2].ud[0] = sx(w.btMiniChrWait);
            r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto out;
            r[2].ud[0] = sx(r[4].uw[0] + 1);
            w.btMiniChrStep = r[2].uw[0];
            goto out;
        }
        if (r[4].ud[0] != 0)
            goto out;
        r[2].ud[0] = sx(r[4].uw[0] + 1);
        w.btMiniChrStep = r[2].uw[0];
        w.btMiniChrWait = 0;
        world().dunPaused = 1;
        world().dunMenuOpen = 1;
        goto out;
    open:
        world().dunMenuOpen = 0;
        world().dunPaused = 0;
        r[6].ud[0] = sx(call.sp() + 0x28);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7808)};
        *Ptr<uint64_t>{call.ram, r[6].uw[0]} = r[2].ud[0];
        r[4].ud[0] = sx(world().readBuffer);
        r[5].ud[0] = 0x17;
        r[7].ud[0] = sx(w.btMiniChr);
        if (call.callGuest(8, 0x228680, 0x1d3388)) // StartQuickChange
            return;
    started:
        r[2].ud[0] = 5;
        w.dunMenuMode = 5;
        r[2].ud[0] = sx(w.btMiniChrStep);
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        w.btMiniChrStep = r[2].uw[0];
        if (call.callGuest(8, 0x1dbe970, 0x1d33a4))
            return;
        goto out;
    closing:
        r[4].ud[0] = 1;
        if (call.callGuest(8, kPause, 0x1d33b8))
            return;
    unpaused:
        r[16].ud[0] = 1;
        r[1].ud[0] = 0x1ea0000;
        word(call, kPaused) = 1;
        r[2].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 4}));
        world().dunSelectChara = r[2].uw[0];
        if (call.callGuest(8, 0x1dc1300, 0x1d33d8))
            return;
    closed:
        if (call.callGuest(8, 0x1dbe970, 0x1d33e0))
            return;
    out:
        r[2] = r[16];
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1d32d0, 0x1d3388, 0x1d33a4, 0x1d33b8, 0x1d33d8, 0x1d33e0);

    // void BtMiniItemSelect(): the battle unpaused, step 0, dunPaused 1.
    DC_ROUTINE(0x1d3400, "BtMiniItemSelect__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x1d3414)
            goto paused;
        call.open(0x10, saves);
        r[4] = {};
        if (call.callGuest(8, kPause, 0x1d3414))
            return;
    paused:
        r[1].ud[0] = 0x1ea0000;
        word(call, kPaused) = 0;
        world().btMiniItemStep = 0;
        r[3].ud[0] = 1;
        world().dunPaused = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1d3400, 0x1d3414);

    // int BtMiniItemSelect_Loop(): one frame of the item select (InitEventItemSelect(0x18, 0x1D5677C, the pack at
    // dunStatus's + 0x4360, 180, 210, 0x1D567BC's, 0)); on closing the choice (gp - 0x6298) written to 0x1D567C0's
    // + 4 when there is one. 1 once it closed.
    DC_ROUTINE(0x1d3440, "BtMiniItemSelect_Loop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d34ec: goto started;
        case 0x1d3534: goto unpaused;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        r[4].ud[0] = sx(w.btMiniItemStep);
        r[2].ud[0] = 3;
        if (r[4].ud[0] == 3)
            goto closing;
        r[2].ud[0] = 2;
        if (r[4].ud[0] == 2)
            goto open;
        r[3].ud[0] = 1;
        if (r[4].ud[0] == 1)
        {
            r[2].ud[0] = sx(r[4].uw[0] + 1);
            w.btMiniItemStep = r[2].uw[0];
            goto out;
        }
        if (r[4].ud[0] != 0)
            goto out;
        r[2].ud[0] = sx(r[4].uw[0] + 1);
        w.btMiniItemStep = r[2].uw[0];
        world().dunMenuOpen = 1;
        goto out;
    open:
        world().dunMenuOpen = 0;
        world().dunPaused = 0;
        r[2].ud[0] = sx(0xffffffff);
        gpWord(call, -0x6298) = 0xffffffff;
        r[2].ud[0] = sx(world().dunStatus);
        r[6].ud[0] = sx(r[2].uw[0] + 0x4360);
        r[4].ud[0] = 0x18;
        r[2].ud[0] = 0x1d50000;
        r[5].ud[0] = sx(0x1d5677c);
        r[7].ud[0] = 0xb4;
        r[8].ud[0] = 0xd2;
        r[1].ud[0] = 0x1d50000;
        r[9].ud[0] = sx(btEventInfo(call.ram).itemListed);
        r[10] = {};
        if (call.callGuest(8, 0x223c60, 0x1d34ec)) // InitEventItemSelect
            return;
    started:
        r[2].ud[0] = 3;
        w.dunMenuMode = 3;
        r[2].ud[0] = sx(w.btMiniItemStep);
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        w.btMiniItemStep = r[2].uw[0];
        goto out;
    closing:
        r[1].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(btEventInfo(call.ram).itemResultPtr);
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = sx(gpWord(call, -0x6298));
            word(call, r[3].uw[0] + 4) = r[2].uw[0];
        }
        r[1].ud[0] = 0x1d50000;
        btEventInfo(call.ram).itemResultPtr = 0;
        r[4].ud[0] = 1;
        if (call.callGuest(8, kPause, 0x1d3534))
            return;
    unpaused:
        r[16].ud[0] = 1;
        r[1].ud[0] = 0x1ea0000;
        word(call, kPaused) = 1;
    out:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1d3440, 0x1d34ec, 0x1d3534);
    // void BtEscape_Init(): the escape effect's allocator (0x1F06850) set over readBuffer's buffer (0x445C0 big,
    // from 0), its read started: "dun/effect/escape.chr" at its top (kept, gp - 0x6B94), the allocator past it
    // (rounded to 64), then sound set 8 read past that and the allocator past it too. The battle unpaused, the
    // camera's flags set, 0x1DC12C0(0), the target none, 0x1DC1400, 0x1DC448C cleared, 0x1DC451C set, step 0,
    // 0x1DBE970.
    DC_ROUTINE(0x1d3bf0, "BtEscape_Init__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        constexpr uint32_t kAlloc = 0x1f06850;
        // The allocator's top (+ 8, quadwords) as an address.
        const auto top = [&] {
            r[1].ud[0] = 0x1f00000;
            r[2].ud[0] = sx(word(call, kAlloc + 8));
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[1].ud[0] = 0x1f00000;
            r[2].ud[0] = sx(word(call, kAlloc));
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        };
        // Alloc(kAlloc, the size read rounded up past a 64-byte line, in quadwords).
        const auto past = [&](uint32_t site) {
            r[2].ud[0] = sx(word(call, call.sp() + 0x1c));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            r[2].ud[0] = sx(r[2].uw[0] << 6);
            r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[2].ud[0] = 0x1f00000;
            r[4].ud[0] = sx(kAlloc);
            return call.callGuest(8, 0x1278a0, site); // CDataAlloc2::Alloc
        };
        switch (call.from)
        {
        case 0x1d3c24: goto started;
        case 0x1d3c54: goto effect;
        case 0x1d3c78: goto allocated;
        case 0x1d3ca0: goto sounds;
        case 0x1d3cc4: goto allocated2;
        case 0x1d3cfc: goto unpaused;
        case 0x1d3d0c: goto targeted;
        case 0x1d3d2c: goto out;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(world().readBuffer);
        r[1].ud[0] = 0x1f00000;
        word(call, kAlloc) = r[2].uw[0];
        r[2].ud[0] = 0x40000;
        r[2].ud[0] = r[2].ud[0] | 0x45c0;
        r[1].ud[0] = 0x1f00000;
        word(call, kAlloc + 0xc) = r[2].uw[0];
        r[1].ud[0] = 0x1f00000;
        word(call, kAlloc + 8) = 0;
        if (call.callGuest(8, 0x13ecc0, 0x1d3c24)) // StartReadBG
            return;
    started:
        top();
        w.btEscapeData = r[5].uw[0];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29c730);
        r[6].ud[0] = sx(call.sp() + 0x1c);
        if (call.callGuest(8, 0x13eab0, 0x1d3c54))
            return;
    effect:
        if (past(0x1d3c78))
            return;
    allocated:
        top();
        r[4].ud[0] = 8;
        r[6].ud[0] = sx(call.sp() + 0x1c);
        if (call.callGuest(8, 0x15b760, 0x1d3ca0))
            return;
    sounds:
        if (past(0x1d3cc4))
            return;
    allocated2:
        r[1].ud[0] = 0x1ea0000;
        word(call, kPaused) = 0;
        r[3].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] + 0xffff8b0c) = 1;
        world().dunHudFlag3 = 1;
        world().dunHudFlag4 = 1;
        world().dunHudFlag2 = 1;
        world().dunHudFlag = 1;
        r[4] = {};
        if (call.callGuest(8, kPause, 0x1d3cfc))
            return;
    unpaused:
        r[2].ud[0] = sx(0xffffffff);
        world().dunLockOn = 0xffffffff;
        if (call.callGuest(8, 0x1dc1400, 0x1d3d0c))
            return;
    targeted:
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).motion = 0;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).keepAnimated = 1;
        w.btEscapeStep = 0;
        if (call.callGuest(8, 0x1dbe970, 0x1d3d2c))
            return;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1d3bf0, 0x1d3c24, 0x1d3c54, 0x1d3c78, 0x1d3ca0, 0x1d3cc4, 0x1d3cfc, 0x1d3d0c, 0x1d3d2c);

    // bool BtEscape_Loop(): step 0, once the sounds and the read are in (0x15B800, ReadBGSync both 0), the effect's
    // character loaded from its pack (0x1EB2900, "info.cfg"), its motion 6 from -1 with nothing next, its scale 10,
    // btEscapeShown set, placed and turned as the player (0x1EA1D30's position, 0x1EA1D20's rotation through
    // 0x156EF0), 0x1896D0, 0x189790(120, 0, 0, 0), SP SE 8, then step 1; step 1 is done when 0x189810 says so.
    // 0x1DBE970 every frame of either.
    DC_ROUTINE(0x1d3d40, "BtEscape_Loop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        constexpr uint32_t kChara = 0x1eb2900;
        switch (call.from)
        {
        case 0x1d3d78: goto sounds;
        case 0x1d3d88: goto synced;
        case 0x1d3dc4: goto loaded;
        case 0x1d3e0c: goto copied;
        case 0x1d3e20: goto rotation;
        case 0x1d3e34: goto placed;
        case 0x1d3e48: goto turned;
        case 0x1d3e50: goto started;
        case 0x1d3e6c: goto moved;
        case 0x1d3e7c: goto played;
        case 0x1d3e90: case 0x1d3eb4: goto out;
        case 0x1d3ea0: goto checked;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = {};
        r[3].ud[0] = sx(w.btEscapeStep);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            if (call.callGuest(8, 0x189810, 0x1d3ea0))
                return;
            goto checked;
        }
        if (r[3].ud[0] != 0)
            goto out;
        if (call.callGuest(8, 0x15b800, 0x1d3d78))
            return;
    sounds:
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x13ee30, 0x1d3d88)) // ReadBGSync
                return;
        synced:
            if (r[2].ud[0] == 0)
            {
                r[5].ud[0] = sx(w.btEscapeData);
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(kChara);
                r[2].ud[0] = 0x2a0000;
                r[6].ud[0] = sx(0x29c6f8);
                r[2].ud[0] = 0x1f00000;
                r[7].ud[0] = sx(0x1f06850);
                r[8].ud[0] = 0x1c;
                r[2].ud[0] = 0x1f00000;
                r[9].ud[0] = sx(0x1f06850);
                r[10] = {};
                if (call.callGuest(8, 0x139850, 0x1d3dc4)) // CCharacter::LoadPackData2
                    return;
            loaded:
                r[1].ud[0] = 0x1eb0000;
                escapeEffect(call.ram).motionNo = 0;
                r[2].ud[0] = 6;
                r[1].ud[0] = 0x1eb0000;
                escapeEffect(call.ram).motionFlags = 6;
                r[2].ud[0] = 0xffffffffbf800000ull;
                r[1].ud[0] = 0x1eb0000;
                escapeEffect(call.ram).motionOverride = 0xbf800000; // -1
                r[2].ud[0] = 0x41200000;
                r[1].ud[0] = 0x1eb0000;
                escapeEffect(call.ram).motionFrame = 0x41200000; // 10
                r[2].ud[0] = 1;
                world().btEscapeShown = 1;
                r[4].ud[0] = sx(call.sp() + 0x20);
                r[2].ud[0] = 0x1ea0000;
                r[5].ud[0] = sx(0x1ea1d30);
                if (call.callGuest(8, 0x121830, 0x1d3e0c)) // sceVu0CopyVector
                    return;
            copied:
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = sx(0x1ea1d20);
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x156ef0, 0x1d3e20))
                    return;
            rotation:
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(kChara);
                r[5].ud[0] = sx(call.sp() + 0x20);
                if (call.callGuest(8, 0x1390e0, 0x1d3e34)) // CCharacter::SetPosition
                    return;
            placed:
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(kChara);
                r[5].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x1391e0, 0x1d3e48)) // CCharacter::SetRotation
                    return;
            turned:
                if (call.callGuest(8, 0x1896d0, 0x1d3e50))
                    return;
            started:
                f[13] = 0;
                f[14] = f[13];
                f[12] = f[13];
                r[4].ud[0] = 0x78;
                if (call.callGuest(8, 0x189790, 0x1d3e6c))
                    return;
            moved:
                r[4].ud[0] = 8;
                r[5].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, 0x15b880, 0x1d3e7c)) // SndSPSePlay
                    return;
            played:
                r[2].ud[0] = sx(w.btEscapeStep + 1);
                w.btEscapeStep = r[2].uw[0];
            }
        }
        if (call.callGuest(8, 0x1dbe970, 0x1d3e90))
            return;
        goto out;
    checked:
        if (r[2].ud[0] != 0)
            r[16].ud[0] = 1;
        if (call.callGuest(8, 0x1dbe970, 0x1d3eb4))
            return;
    out:
        r[2] = r[16];
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1d3d40, 0x1d3d78, 0x1d3d88, 0x1d3dc4, 0x1d3e0c, 0x1d3e20, 0x1d3e34, 0x1d3e48, 0x1d3e50, 0x1d3e6c,
               0x1d3e7c, 0x1d3e90, 0x1d3ea0, 0x1d3eb4);

    // void BtGetGateKey_Init(int item): the gate key's pickup: its model's and texture's paths (BtGetItemNamePath),
    // the escape's allocator (0x1F06850) set over readBuffer's buffer (0x445C0 big) and both read in the background
    // into it (each rounded up to 64 bytes), the move power reset, the battle paused, its event 0, its message on,
    // step 0 and the auto camera's trial. The item and the step left guest RAM for the native world (world.h:
    // btGateKeyItem, btGetStep).
    DC_ROUTINE(0x1d3560, "BtGetGateKey_Init__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        // The allocator's next block (gp word at), its file read into it (LoadFileBG), then that much allocated.
        const auto read = [&](uint32_t &at, uint32_t path, uint32_t ret) {
            r[1].ud[0] = 0x1f00000;
            r[2].ud[0] = sx(btCashBuffer(call.ram).used);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(btCashBuffer(call.ram).base);
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            at = r[5].uw[0];
            r[4].ud[0] = sx(call.sp() + path);
            r[6].ud[0] = sx(call.sp() + 0x9c);
            return call.callGuest(8, 0x13eab0, ret); // LoadFileBG
        };
        const auto alloc = [&](uint32_t ret) {
            r[2].ud[0] = sx(word(call, call.sp() + 0x9c));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
            r[2].ud[0] = sx((r[2].uw[0] + 1) << 6);
            r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[2].ud[0] = 0x1f00000;
            r[4].ud[0] = sx(kAllocator);
            return call.callGuest(8, 0x1278a0, ret); // CDataAlloc2<1>::Alloc
        };
        switch (call.from)
        {
        case 0x1d3580: goto named;
        case 0x1d35ac: goto reading;
        case 0x1d35d8: goto read1;
        case 0x1d35fc: goto alloc1;
        case 0x1d3628: goto read2;
        case 0x1d364c: goto alloc2;
        case 0x1d3654: goto reset;
        case 0x1d368c: goto out;
        default: break;
        }
        call.open(0xa0, saves);
        r[6] = r[4];
        w.btGateKeyItem = static_cast<int32_t>(r[6].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1b7120, 0x1d3580)) // BtGetItemNamePath
            return;
    named:
        r[2].ud[0] = sx(world().readBuffer);
        r[1].ud[0] = 0x1f00000;
        btCashBuffer(call.ram).base = r[2].uw[0];
        r[2].ud[0] = 0x445c0;
        btCashBuffer(call.ram).size = 0x445c0;
        btCashBuffer(call.ram).used = 0;
        if (call.callGuest(8, 0x13ecc0, 0x1d35ac)) // StartReadBG
            return;
    reading:
        if (read(w.btPickupModel, 0x10, 0x1d35d8))
            return;
    read1:
        if (alloc(0x1d35fc))
            return;
    alloc1:
        if (read(w.btPickupImage, 0x50, 0x1d3628))
            return;
    read2:
        if (alloc(0x1d364c))
            return;
    alloc2:
        if (call.callGuest(8, 0x1dc1400, 0x1d3654)) // ResetMovePower
            return;
    reset:
        r[1].ud[0] = 0x1ea0000;
        word(call, kPaused) = 0;
        r[3].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = 1;
        r[1].ud[0] = sx(r[3].uw[0] + 0x10000);
        word(call, r[1].uw[0] - 0x74f4) = 1;
        r[1].ud[0] = 0x1dc0000;
        word(call, kEvent) = 0;
        word(call, kMessageOn) = 1;
        w.btGetStep = 0;
        if (call.callGuest(8, kAutoCam, 0x1d368c)) // autoCamTrial
            return;
    out:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x1d3560, 0x1d3580, 0x1d35ac, 0x1d35d8, 0x1d35fc, 0x1d3628, 0x1d364c, 0x1d3654, 0x1d368c);

    // int BtGetGateKey_Loop(): 1 when done. Step 0: once both reads are in, the texture set (block 0x1C), the model
    // loaded and hung on the player's bone (0x29C728) at the origin, unturned, scale 1, its draw on, step 1; the auto
    // camera's trial each frame. Step 1: the mini map off, the menus closed, event 0x22, the camera set 12 above the
    // player and 40 in front (20 up), SE 0x128, step 2. Step 2: at the player's motion's last frame (within 0.5),
    // the item's message, event 0x23, step 3. Step 3: on the OK button, the texture block and list cleaned, the
    // battle resumed (the mini map on), the menus' words and the model's draw cleared, the message off and cleared,
    // the camera back to the follow (0x1DC45E0).
    DC_ROUTINE(0x1d36a0, "BtGetGateKey_Loop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        // The model's frame call: f12, f13, f14 all v.
        const auto frame = [&](uint32_t v, uint32_t fn, uint32_t ret) {
            f[13] = v;
            f[12] = f[13];
            f[14] = f[13];
            r[4].ud[0] = sx(world().btItemModel);
            return call.callGuest(8, fn, ret);
        };
        switch (call.from)
        {
        case 0x1d36f0: goto synced;
        case 0x1d3708: goto textured;
        case 0x1d3728: goto loaded;
        case 0x1d3744: goto found;
        case 0x1d3754: goto hung;
        case 0x1d3770: goto placed;
        case 0x1d378c: goto turned;
        case 0x1d37ac: goto scaled;
        case 0x1d37c8: goto out;
        case 0x1d37dc: goto mapOff;
        case 0x1d3814: goto followOff;
        case 0x1d3828: goto copied;
        case 0x1d3854: goto refSet;
        case 0x1d3868: goto copied2;
        case 0x1d3878: goto vectored;
        case 0x1d3890: goto scaledVector;
        case 0x1d38e0: goto posSet;
        case 0x1d3904: goto cameraCalled;
        case 0x1d3910: goto followOff2;
        case 0x1d3924: goto played;
        case 0x1d392c: goto trial1;
        case 0x1d39a0: goto said;
        case 0x1d39d4: goto pressed;
        case 0x1d39f0: goto deleted;
        case 0x1d3a00: goto cleaned;
        case 0x1d3a24: goto resumed;
        case 0x1d3a48: goto cleared;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = {};
        r[3].ud[0] = sx(static_cast<uint32_t>(w.btGetStep));
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto step3;
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto step2;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto step1;
        if (r[3].ud[0] != 0)
            goto out;
        if (call.callGuest(8, 0x13ee30, 0x1d36f0)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
            goto trial;
        r[5].ud[0] = sx(world().btPickupImage);
        r[4].ud[0] = 0x1c;
        if (call.callGuest(8, 0x1dabff0, 0x1d3708)) // SetTempTexture
            return;
    textured:
        r[4].ud[0] = sx(world().btPickupModel);
        r[2].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(kAllocator);
        r[6] = {};
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1d3728)) // LoadMDSFile
            return;
    loaded:
        world().btItemModel = r[2].uw[0];
        r[1].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(charaMain(call.ram).rootFrame);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29c728);
        if (call.callGuest(8, 0x128700, 0x1d3744)) // CFrame::SearchFrame
            return;
    found:
        r[4].ud[0] = sx(world().btItemModel);
        r[5] = r[2];
        if (call.callGuest(8, 0x128180, 0x1d3754)) // CFrame::SetReference
            return;
    hung:
        if (frame(0, 0x127e80, 0x1d3770)) // CFrame::SetPosition
            return;
    placed:
        if (frame(0, 0x128dc0, 0x1d378c)) // CFrame::SetRotation
            return;
    turned:
        r[2].ud[0] = 0x3f800000;
        if (frame(0x3f800000, 0x127f50, 0x1d37ac)) // CFrame::SetScale (1.0f)
            return;
    scaled:
        r[2].ud[0] = 1;
        world().btGateKeyShown = 1;
        r[2].ud[0] = sx(static_cast<uint32_t>(w.btGetStep) + 1);
        w.btGetStep = static_cast<int32_t>(r[2].uw[0]);
    trial:
        if (call.callGuest(8, kAutoCam, 0x1d37c8))
            return;
        goto out;
    step1:
        r[4] = {};
        if (call.callGuest(8, kPause, 0x1d37dc)) // SetMIniMapStatus
            return;
    mapOff:
        r[2].ud[0] = sx(0xffffffff);
        world().dunLockOn = 0xffffffff;
        r[2].ud[0] = 1;
        world().dunHudFlag3 = 1;
        world().dunHudFlag4 = 1;
        world().dunHudFlag2 = 1;
        world().dunHudFlag = 1;
        r[2].ud[0] = 0x22;
        r[1].ud[0] = 0x1dc0000;
        word(call, kEvent) = 0x22;
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(kFollow);
        if (call.callGuest(8, 0x124b10, 0x1d3814)) // CCameraFollow::FollowOff
            return;
    followOff:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = sx(0x1ea1d30);
        if (call.callGuest(8, 0x121830, 0x1d3828)) // sceVu0CopyVector
            return;
    copied:
        f[1] = local(0x34);
        r[2].ud[0] = 0x41400000;
        f[0] = 0x41400000; // 12.0f
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        local(0x34) = f[0];
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(kFollow);
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x124310, 0x1d3854)) // CCamera::SetRef
            return;
    refSet:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = sx(0x1ea1d30);
        if (call.callGuest(8, 0x121830, 0x1d3868))
            return;
    copied2:
        f[12] = 0;
        r[4].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1d41a0, 0x1d3878)) // getCharacterVector
            return;
    vectored:
        r[2].ud[0] = 0x42200000;
        f[12] = 0x42200000; // 40.0f
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = r[4];
        if (call.callGuest(8, 0x122118, 0x1d3890)) // sceVu0ScaleVectorXYZ
            return;
    scaledVector:
        f[1] = local(0x20);
        f[0] = local(0x40);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        local(0x20) = f[0];
        f[2] = local(0x24);
        r[2].ud[0] = 0x41a00000;
        f[1] = 0x41a00000; // 20.0f
        f[0] = local(0x44);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
        local(0x24) = f[0];
        f[1] = local(0x28);
        f[0] = local(0x48);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        local(0x28) = f[0];
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(kFollow);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x124290, 0x1d38e0)) // CCamera::SetPos
            return;
    posSet:
        r[2].ud[0] = sx(kFollow);
        world().dunCamera = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCamera);
        r[5].ud[0] = sx(0xffffffff);
        r[25].ud[0] = sx(DC_FIELD(CCamera, vtable, call.ram, r[4].uw[0]));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 8));
        if (call.callGuest(8, r[25].uw[0], 0x1d3904)) // the camera's virtual (+8)
            return;
    cameraCalled:
        r[4].ud[0] = sx(world().dunCamera);
        if (call.callGuest(8, 0x124b10, 0x1d3910))
            return;
    followOff2:
        r[4].ud[0] = 0x128;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x1d3924)) // SndSePlay
            return;
    played:
        if (call.callGuest(8, kAutoCam, 0x1d392c))
            return;
    trial1:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.btGetStep) + 1);
        w.btGetStep = static_cast<int32_t>(r[2].uw[0]);
        goto out;
    step2:
        r[1].ud[0] = 0x1ea0000;
        r[2].ud[0] = sx(charaMain(call.ram).keyData);
        f[0] = word(call, r[2].uw[0] + 0x224);
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[2] = charaMain(call.ram).motionFrame;
        r[2].ud[0] = 0x3f000000;
        f[0] = 0x3f000000; // 0.5f
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        {
            bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (c)
                goto out;
            c = bozo::ps2f::le(f[2], f[1]);
            call.leaveCondition(c);
            if (!c)
                goto out;
        }
        r[4].ud[0] = sx(static_cast<uint32_t>(w.btGateKeyItem));
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = 0x28;
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x160290, 0x1d39a0)) // ItemGetMes
            return;
    said:
        r[2].ud[0] = 0x23;
        r[1].ud[0] = 0x1dc0000;
        word(call, kEvent) = 0x23;
        r[2].ud[0] = sx(static_cast<uint32_t>(w.btGetStep) + 1);
        w.btGetStep = static_cast<int32_t>(r[2].uw[0]);
        goto out;
    step3:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(0x1cbc540);
        r[5].ud[0] = 0x60;
        if (call.callGuest(8, 0x12b870, 0x1d39d4)) // CGamePad::Down
            return;
    pressed:
        if (r[2].ud[0] == 0)
            goto out;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[5].ud[0] = 0x1c;
        if (call.callGuest(8, 0x133700, 0x1d39f0)) // CTextureManager::DeleteTextureBlock
            return;
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        if (call.callGuest(8, 0x133a60, 0x1d3a00)) // CTextureManager::CleanUpTextureList
            return;
    cleaned:
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x1ea0000;
        word(call, kPaused) = 1;
        r[2].ud[0] = sx(world().dunStatus);
        r[1].ud[0] = sx(r[2].uw[0] + 0x10000);
        word(call, r[1].uw[0] - 0x74f4) = 0;
        if (call.callGuest(8, kPause, 0x1d3a24))
            return;
    resumed:
        world().dunHudFlag3 = 0;
        world().dunHudFlag4 = 0;
        world().dunHudFlag2 = 0;
        world().dunHudFlag = 0;
        world().btGateKeyShown = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, kMessageOn) = 0;
        if (call.callGuest(8, 0x1600d0, 0x1d3a48)) // ClearSystemMes
            return;
    cleared:
        r[2].ud[0] = sx(0x1dc45e0);
        world().dunCamera = r[2].uw[0];
        r[16].ud[0] = 1;
    out:
        r[2] = r[16];
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1d36a0, 0x1d36f0, 0x1d3708, 0x1d3728, 0x1d3744, 0x1d3754, 0x1d3770, 0x1d378c, 0x1d37ac, 0x1d37c8,
               0x1d37dc, 0x1d3814, 0x1d3828, 0x1d3854, 0x1d3868, 0x1d3878, 0x1d3890, 0x1d38e0, 0x1d3904, 0x1d3910,
               0x1d3924, 0x1d392c, 0x1d39a0, 0x1d39d4, 0x1d39f0, 0x1d3a00, 0x1d3a24, 0x1d3a48);

    // void BtGetAttach_Init(int chara, int item): an attachment's pickup: (80 < item < 121) its volume made
    // (createAttachVolume), the item and that kept (gp - 0x6BC4, - 0x6BC0), given (0x1BE060), the message cleared
    // and the item's message shown.
    DC_ROUTINE(0x1d3a70, "BtGetAttach_Init__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d3ab0: goto made;
        case 0x1d3acc: goto given;
        case 0x1d3ad4: goto cleared;
        case 0x1d3aec: goto out;
        default: break;
        }
        call.open(0x20, saves);
        r[6] = r[4];
        r[16] = r[5];
        r[2] = {};
        r[3].ud[0] = sd(r[16].ud[0]) < 81 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 121 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4] = r[16];
                r[5] = r[6];
                if (call.callGuest(8, 0x1b7530, 0x1d3ab0)) // createAttachVolume
                    return;
            }
        }
    made:
        world().btItem = r[16].uw[0];
        world().btItemCount = r[2].uw[0];
        r[4].ud[0] = sx(world().dunStatus);
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, 0x1be060, 0x1d3acc))
            return;
    given:
        if (call.callGuest(8, 0x1600d0, 0x1d3ad4)) // ClearSystemMes
            return;
    cleared:
        r[4].ud[0] = sx(world().btItem);
        r[5].ud[0] = sx(world().btItemCount);
        r[6].ud[0] = 0x78;
        r[7] = {};
        if (call.callGuest(8, 0x160290, 0x1d3aec)) // ItemGetMes
            return;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1d3a70, 0x1d3ab0, 0x1d3acc, 0x1d3ad4, 0x1d3aec);

    // int BtGetAttach_Loop(): 1 when done. Step 0: the mini map off, the menus closed, the message, step 1. Step 1:
    // on the OK button, the battle resumed, the menus' words and the draw cleared, the message off and cleared.
    DC_ROUTINE(0x1d3b00, "BtGetAttach_Loop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d3b3c: goto mapOff;
        case 0x1d3b64: goto said;
        case 0x1d3b8c: goto pressed;
        case 0x1d3bb8: goto resumed;
        case 0x1d3bd4: goto cleared;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        r[3].ud[0] = sx(static_cast<uint32_t>(w.btGetStep));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto step1;
        if (r[3].ud[0] != 0)
            goto out;
        r[4] = {};
        if (call.callGuest(8, kPause, 0x1d3b3c)) // SetMIniMapStatus
            return;
    mapOff:
        r[2].ud[0] = sx(0xffffffff);
        world().dunLockOn = 0xffffffff;
        r[7].ud[0] = 1;
        world().dunHudFlag3 = 1;
        world().dunHudFlag4 = 1;
        r[4].ud[0] = sx(world().btItem);
        r[5].ud[0] = sx(world().btItemCount);
        r[6].ud[0] = 0x28;
        if (call.callGuest(8, 0x160290, 0x1d3b64)) // ItemGetMes
            return;
    said:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.btGetStep) + 1);
        w.btGetStep = static_cast<int32_t>(r[2].uw[0]);
        goto out;
    step1:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(0x1cbc540);
        r[5].ud[0] = 0x60;
        if (call.callGuest(8, 0x12b870, 0x1d3b8c)) // CGamePad::Down
            return;
    pressed:
        if (r[2].ud[0] == 0)
            goto out;
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x1ea0000;
        word(call, kPaused) = 1;
        r[2].ud[0] = sx(world().dunStatus);
        r[1].ud[0] = sx(r[2].uw[0] + 0x10000);
        word(call, r[1].uw[0] - 0x74f4) = 0;
        if (call.callGuest(8, kPause, 0x1d3bb8))
            return;
    resumed:
        world().dunHudFlag3 = 0;
        world().dunHudFlag4 = 0;
        world().btGateKeyShown = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, kMessageOn) = 0;
        if (call.callGuest(8, 0x1600d0, 0x1d3bd4)) // ClearSystemMes
            return;
    cleared:
        r[16].ud[0] = 1;
    out:
        r[2] = r[16];
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1d3b00, 0x1d3b3c, 0x1d3b64, 0x1d3b8c, 0x1d3bb8, 0x1d3bd4);

    // int BtAtraGetShort_Loop(int chara, int slot): one frame of Atla found in the dungeon (the short version), a
    // step counter (gp - 0x6BD4) through a jump table (0x29C710): 0 once the background is read: the player's
    // ("base2.cfg") and Atla's ("info.cfg") models loaded, the mini map off, the menus and the camera's switches on,
    // the player placed at the floor's Atla, facing nowhere, Atla's motion (6, -1.0) at that spot, its message
    // (world.h: btAtraShortMes) and the save's record of it, the player moved beside it, the event 46 and the camera
    // following off on the player's motion; 1 the screen's light up to 256, a sound between the motion's frames 53
    // and 54, then at the end Atla's message (40), the window's fade from 0 (world.h: btAtraMesFade), the event 47;
    // 2 that fade up to 128; 3 on OK the fade out; 4 once faded out, the fade in; 5 the end: the system message
    // cleared, the mini map back, the battle paused, the camera back, the switches off, the event and its message
    // off. 1 once done, else -1.
    DC_ROUTINE(0x1d2c70, "BtAtraGetShort_Loop__Fii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        constexpr uint32_t kPlayer = 0x1ea1d20, kAtlaModel = 0x1eb4ca0, kFade = 0x1dc4bd0, kSetPosition = 0x1390e0,
                           kSetRotation = 0x139150, kCopyVector = 0x121830, kFrame = 0x1eb4f90;
        // r2 = the floor's base (nowDngMap) + row * 80 for Atla's row (btAtraShortRow), r1 = it + 0x10000.
        const auto row = [&] {
            r[5].ud[0] = sx(world().nowDngMap);
            r[3].ud[0] = sx(w.btAtraShortRow);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        };
        const auto lt = [&](uint32_t a, uint32_t b) {
            const bool c = bozo::ps2f::lt(a, b);
            call.leaveCondition(c);
            return c;
        };
        const auto nextStep = [&] {
            r[2].ud[0] = sx(w.btAtraShortStep);
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            w.btAtraShortStep = r[2].uw[0];
        };
        uint32_t target = 0;
        switch (call.from)
        {
        case 0x1d2cc0: goto step0;
        case 0x1d2cc8: goto seSynced;
        case 0x1d2cd8: goto synced;
        case 0x1d2d0c: goto playerLoaded;
        case 0x1d2d48: goto atlaLoaded;
        case 0x1d2d54: goto mapOff;
        case 0x1d2d8c: goto copied;
        case 0x1d2da4: goto rotation;
        case 0x1d2df0: goto placed;
        case 0x1d2e10: goto turned;
        case 0x1d2f00: goto saved;
        case 0x1d2f1c: goto copied2;
        case 0x1d2f30: goto moved;
        case 0x1d2f50: goto turned2;
        case 0x1d2f7c: goto cameraCopied;
        case 0x1d2f94: goto followOff;
        case 0x1d2fa8: goto motionCamera;
        case 0x1d2fbc: goto out;
        case 0x1d2fc4: goto step1;
        case 0x1d3048: goto played;
        case 0x1d3078: goto said;
        case 0x1d30ac: goto step2;
        case 0x1d30f8: goto step3;
        case 0x1d310c: goto pressed;
        case 0x1d3128: goto fadeSet;
        case 0x1d3140: goto fadingOut;
        case 0x1d3154: goto step4;
        case 0x1d3164: goto rate;
        case 0x1d3198: goto fadingIn;
        case 0x1d31a0: goto trial;
        case 0x1d31b4: goto step5;
        case 0x1d31c8: goto cleared;
        case 0x1d31d4: goto mapOn;
        case 0x1d3210: goto turned3;
        case 0x1d3238: goto speed;
        case 0x1d3244: goto followOn;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[16].ud[0] = sx(0xffffffff);
        r[4].ud[0] = sx(w.btAtraShortStep);
        r[1].ud[0] = r[4].ud[0] < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[2].ud[0] = 0x2a0000;
        r[3].ud[0] = sx(0x29c710);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        target = r[2].uw[0];
        if (call.checkpoint(8, target))
            return;
        if (call.jump(target))
            return;
        switch (target)
        {
        case 0x1d2cc0: goto step0;
        case 0x1d2fc4: goto step1;
        case 0x1d30ac: goto step2;
        case 0x1d30f8: goto step3;
        case 0x1d3154: goto step4;
        case 0x1d31b4: goto step5;
        default: break;
        }
        call.tailCall(target); // never: the table holds only these (dispatched as bozo_call_indirect)
        return;
    step0:
        if (call.callGuest(8, 0x15b800, 0x1d2cc8)) // SndSPSeSyncBG
            return;
    seSynced:
        if (r[2].ud[0] != 0)
            goto trial0;
        if (call.callGuest(8, 0x13ee30, 0x1d2cd8)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
            goto trial0;
        r[5].ud[0] = sx(world().btPickupPack);
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = sx(0x29c670); // "base2.cfg"
        r[2].ud[0] = 0x1f00000;
        r[7].ud[0] = sx(kAllocator);
        r[8].ud[0] = sx(kAllocator);
        if (call.callGuest(8, 0x1397f0, 0x1d2d0c)) // CCharacter::LoadPackData
            return;
    playerLoaded:
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shadowOn = 0;
        r[5].ud[0] = sx(w.btAtraShortEffect);
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(kAtlaModel);
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = sx(0x29c6f8); // "info.cfg"
        r[2].ud[0] = 0x1f00000;
        r[7].ud[0] = sx(kAllocator);
        r[8].ud[0] = 0x1c;
        r[9].ud[0] = sx(kAllocator);
        r[10] = {};
        if (call.callGuest(8, 0x139850, 0x1d2d48)) // CCharacter::LoadPackData2
            return;
    atlaLoaded:
        r[4] = {};
        if (call.callGuest(8, kPause, 0x1d2d54)) // SetMIniMapStatus
            return;
    mapOff:
        r[2].ud[0] = sx(0xffffffff);
        world().dunLockOn = 0xffffffff;
        r[2].ud[0] = 1;
        world().dunLampState = 1;
        world().dunHudFlag3 = 1;
        world().dunHudFlag4 = 1;
        world().dunHudFlag2 = 1;
        world().dunHudFlag = 1;
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(0x1eb4c80);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = sx(0x1ea1d30);
        if (call.callGuest(8, kCopyVector, 0x1d2d8c)) // sceVu0CopyVector
            return;
    copied:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        r[2].ud[0] = 0x1eb0000;
        r[5].ud[0] = sx(0x1eb4c90);
        if (call.callGuest(8, 0x156ef0, 0x1d2da4)) // CObject::GetRotation
            return;
    rotation:
        r[2].ud[0] = 1;
        world().dunBattleTold = 1;
        r[4].ud[0] = sx(world().nowDngMap);
        r[3].ud[0] = sx(w.btAtraShortRow);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8d78));
        r[17].ud[0] = sx(r[2].uw[0] << 5);
        r[3].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(kAtlaModel);
        r[5].ud[0] = sx(r[3].uw[0] + 0x3c88);
        r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
        if (call.callGuest(8, kSetPosition, 0x1d2df0)) // CCharacter::SetPosition
            return;
    placed:
        f[12] = 0;
        f[14] = f[12];
        f[13] = f[12];
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(kAtlaModel);
        if (call.callGuest(8, kSetRotation, 0x1d2e10)) // CCharacter::SetRotation
            return;
    turned:
        r[1].ud[0] = 0x1eb0000;
        shortAtraEffect(call.ram).motionNo = 0;
        r[2].ud[0] = 6;
        shortAtraEffect(call.ram).motionFlags = 6;
        r[2].ud[0] = 0xffffffffbf800000ull;
        shortAtraEffect(call.ram).motionOverride = 0xbf800000; // -1.0f
        world().dunLampLevel = 0;
        r[4].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = sx(r[19].uw[0] << 4);
        r[3].ud[0] = sx(r[2].uw[0] - r[19].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[4].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(world().nowDngMap);
        r[2].ud[0] = sx(r[17].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0xbc90));
        r[2].ud[0] = sx(r[3].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x2078));
        w.btAtraShortMes = r[4].uw[0];
        r[3].ud[0] = sx(w.btAtraShortRow);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8d78));
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[2].uw[0] + 0xbc94) = 0;
        r[6].ud[0] = sx(0xffffffff);
        row();
        word(call, r[2].uw[0] + 0x8d58) = r[6].uw[0];
        r[2].ud[0] = sx(world().nowDngMap);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0xbc90));
        r[6].ud[0] = sx(world().saveDataPtr);
        r[7] = r[19];
        r[8] = r[18];
        if (call.callGuest(8, 0x1b7470, 0x1d2f00)) // getAtraToSaveData
            return;
    saved:
        r[2].ud[0] = sx(world().nowDngMap);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5].ud[0] = sx(r[2].uw[0] + 0x3c88);
        r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
        if (call.callGuest(8, kCopyVector, 0x1d2f1c))
            return;
    copied2:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, kSetPosition, 0x1d2f30))
            return;
    moved:
        f[12] = 0;
        f[14] = f[12];
        f[13] = f[12];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        if (call.callGuest(8, kSetRotation, 0x1d2f50))
            return;
    turned2:
        r[2].ud[0] = 0x2e;
        r[1].ud[0] = 0x1dc0000;
        word(call, kEvent) = 0x2e;
        r[2].ud[0] = 1;
        world().dunBattleTold = 1;
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(kFollow);
        r[5].ud[0] = sx(0x1dc45e0);
        if (call.callGuest(8, 0x124aa0, 0x1d2f7c)) // CCameraFollow::operator=
            return;
    cameraCopied:
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(kFollow);
        world().dunCamera = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCamera);
        if (call.callGuest(8, 0x124b10, 0x1d2f94)) // CCameraFollow::FollowOff
            return;
    followOff:
        r[2].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(kAtlaModel);
        r[5].ud[0] = sx(world().dunCamera);
        if (call.callGuest(8, 0x138370, 0x1d2fa8)) // CCharacter::SetMotionCamera
            return;
    motionCamera:
        nextStep();
    trial0:
        if (call.callGuest(8, kAutoCam, 0x1d2fbc))
            return;
        goto out;
    step1:
        f[1] = world().dunLampLevel;
        r[2].ud[0] = 0x43800000;
        f[0] = 0x43800000; // 256.0f
        if (lt(f[1], f[0]))
        {
            r[2].ud[0] = 0x40000000;
            f[0] = 0x40000000; // 2.0f
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            world().dunLampLevel = f[0];
        }
        r[1].ud[0] = 0x1eb0000;
        f[1] = word(call, kFrame);
        r[2].ud[0] = 0x42540000;
        f[0] = 0x42540000; // 53.0f
        if (lt(f[1], f[0]))
            goto played;
        r[2].ud[0] = 0x42580000;
        f[0] = 0x42580000; // 54.0f
        if (!lt(f[1], f[0]))
            goto played;
        r[4].ud[0] = 1;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x15b880, 0x1d3048)) // SndSPSePlay
            return;
    played:
        r[1].ud[0] = 0x1eb0000;
        f[1] = word(call, kFrame);
        f[0] = gpWord(call, -0x7a90);
        if (lt(f[1], f[0]))
            goto out;
        r[4] = r[19];
        r[5].ud[0] = sx(w.btAtraShortMes);
        r[6].ud[0] = 0x28;
        if (call.callGuest(8, 0x1603d0, 0x1d3078)) // AtraGetMes
            return;
    said:
        r[2].ud[0] = 2;
        world().dunLampState = 2;
        r[2].ud[0] = 1;
        w.dunMiniFlag = 1;
        w.btAtraMesFade = 0;
        r[2].ud[0] = 0x2f;
        r[1].ud[0] = 0x1dc0000;
        word(call, kEvent) = 0x2f;
        nextStep();
        goto out;
    step2:
        f[1] = w.btAtraMesFade;
        r[2].ud[0] = 0x43000000;
        f[0] = 0x43000000; // 128.0f
        if (!lt(f[1], f[0]))
        {
            r[2].ud[0] = sx(r[4].uw[0] + 1);
            w.btAtraShortStep = r[2].uw[0];
            goto out;
        }
        r[2].ud[0] = 0x40800000;
        f[0] = 0x40800000; // 4.0f
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        w.btAtraMesFade = f[0];
        goto out;
    step3:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(0x1cbc540);
        r[5].ud[0] = 0x60;
        if (call.callGuest(8, 0x12b870, 0x1d310c)) // CGamePad::Down
            return;
    pressed:
        if (r[2].ud[0] == 0)
            goto out;
        f[12] = 0;
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(kFade);
        if (call.callGuest(8, 0x13e650, 0x1d3128)) // CDispCtrl::FadeInit
            return;
    fadeSet:
        r[2].ud[0] = 0x41000000;
        f[12] = 0x41000000; // 8.0f
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(kFade);
        if (call.callGuest(8, 0x13e610, 0x1d3140)) // CDispCtrl::FadeOutStart
            return;
    fadingOut:
        nextStep();
        goto out;
    step4:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(kFade);
        if (call.callGuest(8, 0x13e670, 0x1d3164)) // CDispCtrl::GetRate
            return;
    rate:
        r[2].ud[0] = 0x43000000;
        f[1] = 0x43000000;
        {
            const bool eq = bozo::ps2f::eq(f[1], f[0]);
            call.leaveCondition(eq);
            if (!eq)
                goto out;
        }
        r[2].ud[0] = 0x41000000;
        f[12] = 0x41000000;
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(kFade);
        if (call.callGuest(8, 0x13e630, 0x1d3198)) // CDispCtrl::FadeInStart
            return;
    fadingIn:
        if (call.callGuest(8, kAutoCam, 0x1d31a0))
            return;
    trial:
        nextStep();
        goto out;
    step5:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shadowOn = 1;
        if (call.callGuest(8, 0x1600d0, 0x1d31c8)) // ClearSystemMes
            return;
    cleared:
        r[4].ud[0] = 1;
        if (call.callGuest(8, kPause, 0x1d31d4))
            return;
    mapOn:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1ea0000;
        word(call, kPaused) = 1;
        world().dunLampState = 0;
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(0x1dc45e0);
        world().dunCamera = r[2].uw[0];
        f[12] = 0;
        f[14] = f[12];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        f[13] = gpWord(call, -0x7a98);
        if (call.callGuest(8, kSetRotation, 0x1d3210))
            return;
    turned3:
        world().dunHudFlag3 = 0;
        world().dunHudFlag4 = 0;
        world().dunHudFlag2 = 0;
        world().dunHudFlag = 0;
        world().dunMiniFlag = 0;
        r[2].ud[0] = 0x40c00000;
        f[12] = 0x40c00000; // 6.0f
        r[4].ud[0] = sx(world().dunCamera);
        if (call.callGuest(8, 0x124650, 0x1d3238)) // CCamera::SetSpeed
            return;
    speed:
        r[4].ud[0] = sx(world().dunCamera);
        if (call.callGuest(8, 0x124b00, 0x1d3244)) // CCameraFollow::FollowOn
            return;
    followOn:
        r[2].ud[0] = sx(world().dunStatus);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[2].uw[0] + 0x8b0c) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, kEvent) = 0;
        word(call, kMessageOn) = 0;
        r[16].ud[0] = 1;
    out:
        r[2] = r[16];
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1d2c70, 0x1d2cc0, 0x1d2cc8, 0x1d2cd8, 0x1d2d0c, 0x1d2d48, 0x1d2d54, 0x1d2d8c, 0x1d2da4, 0x1d2df0,
               0x1d2e10, 0x1d2f00, 0x1d2f1c, 0x1d2f30, 0x1d2f50, 0x1d2f7c, 0x1d2f94, 0x1d2fa8, 0x1d2fbc, 0x1d2fc4,
               0x1d3048, 0x1d3078, 0x1d30ac, 0x1d30f8, 0x1d310c, 0x1d3128, 0x1d3140, 0x1d3154, 0x1d3164, 0x1d3198,
               0x1d31a0, 0x1d31b4, 0x1d31c8, 0x1d31d4, 0x1d3210, 0x1d3238, 0x1d3244);

    // int BtGetTreasureboxSmall_Loop(): one frame of a small treasure box opened in a dungeon, a step (gp - 0x6BD8):
    // 0 once the background is read: its texture and model ("BtGetGateKey"'s slots), the player ("base2.cfg");
    // 1 the mini map off, the switches on, the box's lid and body at the floor's box (its height -30), the item's
    // model 13 above them at its scale (world.h: btTreasureScale), the player there facing nowhere, the event 42,
    // the lid's and body's motions from frame 10, the camera on the follow camera, off; 2 the camera on the box's
    // "cam"/"int" path, its sounds between the motion's frames 19 and the next, the item growing between frames 50
    // and 55, from frame 79 the event 43 and the item's message; 3 on OK the box's textures dropped, the item given
    // (233, 234 set flags instead), the player back beside it, the system message cleared, the event and its message
    // off, the battle paused, the mini map back, the camera back; 10 (an empty box) on OK the same, the box's height
    // back to 0. 1 once done, else 0.
    DC_ROUTINE(0x1d2460, "BtGetTreasureboxSmall_Loop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kPlayer = 0x1ea1d20, kLid = 0x1eb5e50, kBody = 0x1eb5ef0, kFrame = 0x1eb5f10,
                           kDown = 0x12b870, kPad = 0x1cbc540, kSetFramePosition = 0x127ee0, kSetScale = 0x127f50,
                           kTextures = 0x1c75870;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto nextStep = [&] {
            r[2].ud[0] = sx(world().btBoxStep);
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            world().btBoxStep = r[2].uw[0];
        };
        // r2 = the floor's base (in r) + the box's row * 80, r1 = it + 0x10000; then the box's word: + 0x8D78.
        const auto boxRow = [&](int reg) {
            r[reg].ud[0] = sx(world().nowDngMap);
            r[3].ud[0] = sx(world().btBoxIndex);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[reg].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8d78));
        };
        // r2 = s1 + the floor's base, r1 = it + 0x10000.
        const auto boxAt = [&] {
            r[2].ud[0] = sx(world().nowDngMap);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        };
        const auto le = [&](uint32_t a, uint32_t b) {
            const bool c = bozo::ps2f::le(a, b);
            call.leaveCondition(c);
            return c;
        };
        const auto lt = [&](uint32_t a, uint32_t b) {
            const bool c = bozo::ps2f::lt(a, b);
            call.leaveCondition(c);
            return c;
        };
        // setCameraPassData(the body's frame, the camera, "cam", "int").
        const auto cameraPath = [&](uint32_t ret) {
            r[1].ud[0] = 0x1eb0000;
            r[4].ud[0] = sx(word(call, kBody));
            r[5].ud[0] = sx(world().dunCamera);
            r[2].ud[0] = 0x2a0000;
            r[6].ud[0] = sx(0x29c680);
            r[7].ud[0] = sx(0x29c688);
            return call.callGuest(8, 0x1b6e80, ret);
        };
        const auto down = [&](uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = 0x60;
            return call.callGuest(8, kDown, ret); // CGamePad::Down
        };
        // The battle paused, the event's message off (a0 = 1 for the mini map after).
        const auto resume = [&] {
            r[4].ud[0] = 1;
            r[1].ud[0] = 0x1ea0000;
            word(call, kPaused) = 1;
            r[2].ud[0] = sx(world().dunStatus);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[2].uw[0] + 0x8b0c) = 0;
            r[1].ud[0] = 0x1dc0000;
            word(call, kMessageOn) = 0;
        };
        switch (call.from)
        {
        case 0x1d24c0: goto synced;
        case 0x1d24d0: goto seSynced;
        case 0x1d24e0: goto textured;
        case 0x1d2500: goto loaded;
        case 0x1d2530: goto playerLoaded;
        case 0x1d254c: goto out;
        case 0x1d2560: goto mapOff;
        case 0x1d25bc: goto copied;
        case 0x1d25fc: goto lidPlaced;
        case 0x1d2610: goto bodyPlaced;
        case 0x1d2630: goto bodyTurned;
        case 0x1d265c: goto itemPlaced;
        case 0x1d268c: goto itemScaled;
        case 0x1d26a8: goto playerPlaced;
        case 0x1d26c8: goto playerTurned;
        case 0x1d2708: goto cameraCopied;
        case 0x1d2720: goto followOff;
        case 0x1d2728: goto trial1;
        case 0x1d2760: goto path2;
        case 0x1d27ac: goto se;
        case 0x1d27bc: goto played;
        case 0x1d2820: goto grown;
        case 0x1d2878: case 0x1d2898: goto said;
        case 0x1d28d0: goto path3;
        case 0x1d28e4: goto pressed;
        case 0x1d290c: goto deleted;
        case 0x1d291c: goto cleaned;
        case 0x1d2970: goto given;
        case 0x1d2984: goto copied3;
        case 0x1d29b0: goto moved;
        case 0x1d29d0: goto turned;
        case 0x1d29d8: goto mesCleared;
        case 0x1d2a0c: goto mapOn;
        case 0x1d2a4c: goto pressedEmpty;
        case 0x1d2a5c: goto mesClearedEmpty;
        case 0x1d2ac0: goto mapOnEmpty;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = {};
        r[3].ud[0] = sx(world().btBoxStep);
        r[2].ud[0] = 0xa;
        if (r[3].ud[0] == r[2].ud[0])
            goto step10;
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto step3;
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto step2;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto step1;
        if (r[3].ud[0] != 0)
            goto out;
        if (call.callGuest(8, 0x13ee30, 0x1d24c0)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
            goto trial0;
        if (call.callGuest(8, 0x15b800, 0x1d24d0)) // SndSPSeSyncBG
            return;
    seSynced:
        r[5].ud[0] = sx(world().btPickupImage);
        r[4].ud[0] = 0x1c;
        if (call.callGuest(8, 0x1dabff0, 0x1d24e0)) // SetTempTexture
            return;
    textured:
        r[4].ud[0] = sx(world().btPickupModel);
        r[2].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(kAllocator);
        r[6] = {};
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1d2500)) // LoadMDSFile
            return;
    loaded:
        world().btItemModel = r[2].uw[0];
        r[5].ud[0] = sx(world().btPickupPack);
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = sx(0x29c670); // "base2.cfg"
        r[2].ud[0] = 0x1f00000;
        r[7].ud[0] = sx(kAllocator);
        r[8].ud[0] = sx(kAllocator);
        if (call.callGuest(8, 0x1397f0, 0x1d2530)) // CCharacter::LoadPackData
            return;
    playerLoaded:
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shadowOn = 0;
        nextStep();
    trial0:
        if (call.callGuest(8, kAutoCam, 0x1d254c))
            return;
        goto out;
    step1:
        r[4] = {};
        if (call.callGuest(8, kPause, 0x1d2560)) // SetMIniMapStatus
            return;
    mapOff:
        r[2].ud[0] = sx(0xffffffff);
        world().dunLockOn = 0xffffffff;
        r[2].ud[0] = 1;
        world().dunHudFlag3 = 1;
        world().dunHudFlag4 = 1;
        world().dunHudFlag2 = 1;
        world().dunHudFlag = 1;
        boxRow(4);
        r[17].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(r[2].uw[0] + 0x3678);
        r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
        if (call.callGuest(8, 0x121830, 0x1d25bc)) // sceVu0CopyVector
            return;
    copied:
        r[3].ud[0] = 0xffffffffc1f00000ull;
        boxAt();
        word(call, r[2].uw[0] + 0xb68c) = 0xc1f00000; // -30.0f
        boxAt();
        word(call, r[2].uw[0] + 0xb684) = 0;
        r[1].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(word(call, kLid));
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, kSetFramePosition, 0x1d25fc)) // CFrame::SetPosition
            return;
    lidPlaced:
        r[1].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(word(call, kBody));
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, kSetFramePosition, 0x1d2610))
            return;
    bodyPlaced:
        f[13] = 0;
        f[12] = f[13];
        f[14] = f[13];
        r[1].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(word(call, kBody));
        if (call.callGuest(8, 0x128dc0, 0x1d2630)) // CFrame::SetRotation
            return;
    bodyTurned:
        r[17].ud[0] = sx(call.sp() + 0x34);
        f[1] = word(call, r[17].uw[0]);
        r[2].ud[0] = 0x41500000;
        f[0] = 0x41500000; // 13.0f
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, r[17].uw[0]) = f[0];
        r[4].ud[0] = sx(world().btItemModel);
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, kSetFramePosition, 0x1d265c))
            return;
    itemPlaced:
        f[1] = word(call, r[17].uw[0]);
        r[2].ud[0] = 0x41500000;
        f[0] = 0x41500000;
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, r[17].uw[0]) = f[0];
        r[4].ud[0] = sx(world().btItemModel);
        f[12] = gpWord(call, -0x7bec);
        f[13] = f[12];
        f[14] = f[12];
        if (call.callGuest(8, kSetScale, 0x1d268c)) // CFrame::SetScale
            return;
    itemScaled:
        f[0] = gpWord(call, -0x7f80);
        w.btTreasureScale = f[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1390e0, 0x1d26a8)) // CCharacter::SetPosition
            return;
    playerPlaced:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        if (call.callGuest(8, 0x139150, 0x1d26c8)) // CCharacter::SetRotation
            return;
    playerTurned:
        r[2].ud[0] = 0x2a;
        r[1].ud[0] = 0x1dc0000;
        word(call, kEvent) = 0x2a;
        r[2].ud[0] = 0x41200000;
        r[1].ud[0] = 0x1eb0000;
        itemOpenSmall(call.ram).motionFrame = 0x41200000; // 10.0f
        word(call, kFrame) = 0x41200000;
        r[2].ud[0] = 1;
        world().btSmallBoxShown = 1;
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(kFollow);
        r[5].ud[0] = sx(0x1dc45e0);
        if (call.callGuest(8, 0x124aa0, 0x1d2708)) // CCameraFollow::operator=
            return;
    cameraCopied:
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(kFollow);
        world().dunCamera = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCamera);
        if (call.callGuest(8, 0x124b10, 0x1d2720)) // CCameraFollow::FollowOff
            return;
    followOff:
        if (call.callGuest(8, kAutoCam, 0x1d2728))
            return;
    trial1:
        nextStep();
        goto out;
    step2:
        if (cameraPath(0x1d2760))
            return;
    path2:
        r[1].ud[0] = 0x1eb0000;
        f[1] = word(call, kFrame);
        r[2].ud[0] = 0x41980000;
        f[0] = 0x41980000; // 19.0f
        if (le(f[1], f[0]))
            goto played;
        f[0] = gpWord(call, -0x7a94);
        if (!lt(f[1], f[0]))
            goto played;
        r[4].ud[0] = 0xcf;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x1d27ac)) // SndSePlay
            return;
    se:
        r[4].ud[0] = 2;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x15b880, 0x1d27bc)) // SndSPSePlay
            return;
    played:
        r[1].ud[0] = 0x1eb0000;
        f[2] = word(call, kFrame);
        r[2].ud[0] = 0x42480000;
        f[1] = 0x42480000; // 50.0f
        if (le(f[2], f[1]))
            goto grown;
        r[2].ud[0] = 0x425c0000;
        f[0] = 0x425c0000; // 55.0f
        if (!le(f[2], f[0]))
            goto grown;
        f[1] = bozo::fsub(call.ctx, f[2], f[1]);
        f[0] = gpWord(call, -0x7ae4);
        f[12] = bozo::fmul(call.ctx, f[0], f[1]);
        w.btTreasureScale = f[12];
        r[4].ud[0] = sx(world().btItemModel);
        f[13] = f[12];
        f[14] = f[12];
        if (call.callGuest(8, kSetScale, 0x1d2820))
            return;
    grown:
        r[1].ud[0] = 0x1eb0000;
        f[1] = word(call, kFrame);
        r[2].ud[0] = 0x429e0000;
        f[0] = 0x429e0000; // 79.0f
        if (lt(f[1], f[0]))
            goto out;
        r[2].ud[0] = 0x2b;
        r[1].ud[0] = 0x1dc0000;
        word(call, kEvent) = 0x2b;
        r[2].ud[0] = 2;
        world().btSmallBoxShown = 2;
        r[5].ud[0] = sx(w.btItemCount);
        {
            const bool none = r[5].ud[0] == 0; // the message without a count
            if (none)
                r[5].ud[0] = sx(0xffffffff);
            r[4].ud[0] = sx(w.btItem);
            r[6].ud[0] = 0x28;
            r[7].ud[0] = 1;
            if (call.callGuest(8, 0x160290, none ? 0x1d2898 : 0x1d2878)) // ItemGetMes
                return;
        }
    said:
        nextStep();
        goto out;
    step3:
        if (cameraPath(0x1d28d0))
            return;
    path3:
        if (down(0x1d28e4))
            return;
    pressed:
        if (r[2].ud[0] == 0)
            goto out;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shadowOn = 1;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = 0x1c;
        if (call.callGuest(8, 0x133700, 0x1d290c)) // CTextureManager::DeleteTextureBlock
            return;
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x133a60, 0x1d291c)) // CTextureManager::CleanUpTextureList
            return;
    cleaned:
        r[5].ud[0] = sx(w.btItem);
        r[2].ud[0] = sx(r[5].uw[0] - 0xe9);
        r[1].ud[0] = r[2].ud[0] < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0xe9;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 1;
                world().dunMapReady = 1;
            }
            r[2].ud[0] = 0xea;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 1;
                world().equipMasuisyou = 1;
            }
            goto given;
        }
        r[4].ud[0] = sx(world().dunStatus);
        r[6].ud[0] = sx(w.btItemCount);
        if (call.callGuest(8, 0x1be060, 0x1d2970)) // CDngStatusData::GetItem
            return;
    given:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = sx(0x1ea1d30);
        if (call.callGuest(8, 0x121830, 0x1d2984)) // sceVu0CopyVector
            return;
    copied3:
        f[1] = local(0x48);
        r[2].ud[0] = 0x41200000;
        f[0] = 0x41200000; // 10.0f
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        local(0x48) = f[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1390e0, 0x1d29b0))
            return;
    moved:
        f[12] = 0;
        f[14] = f[12];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        f[13] = gpWord(call, -0x7a98);
        if (call.callGuest(8, 0x139150, 0x1d29d0))
            return;
    turned:
        if (call.callGuest(8, 0x1600d0, 0x1d29d8)) // ClearSystemMes
            return;
    mesCleared:
        r[1].ud[0] = 0x1dc0000;
        word(call, kEvent) = 0;
        resume();
        if (call.callGuest(8, kPause, 0x1d2a0c))
            return;
    mapOn:
        world().dunHudFlag3 = 0;
        world().dunHudFlag4 = 0;
        world().dunHudFlag2 = 0;
        world().dunHudFlag = 0;
        world().btSmallBoxShown = 0;
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(0x1dc45e0);
        world().dunCamera = r[2].uw[0];
        r[16].ud[0] = 1;
        goto out;
    step10:
        if (down(0x1d2a4c))
            return;
    pressedEmpty:
        if (r[2].ud[0] == 0)
            goto out;
        if (call.callGuest(8, 0x1600d0, 0x1d2a5c))
            return;
    mesClearedEmpty:
        resume();
        boxRow(5);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[2].uw[0] + 0xb68c) = 0;
        if (call.callGuest(8, kPause, 0x1d2ac0))
            return;
    mapOnEmpty:
        world().dunHudFlag3 = 0;
        world().dunHudFlag4 = 0;
        world().dunHudFlag2 = 0;
        world().dunHudFlag = 0;
        r[16].ud[0] = 1;
    out:
        r[2] = r[16];
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1d2460, 0x1d24c0, 0x1d24d0, 0x1d24e0, 0x1d2500, 0x1d2530, 0x1d254c, 0x1d2560, 0x1d25bc, 0x1d25fc,
               0x1d2610, 0x1d2630, 0x1d265c, 0x1d268c, 0x1d26a8, 0x1d26c8, 0x1d2708, 0x1d2720, 0x1d2728, 0x1d2760,
               0x1d27ac, 0x1d27bc, 0x1d2820, 0x1d2878, 0x1d2898, 0x1d28d0, 0x1d28e4, 0x1d290c, 0x1d291c, 0x1d2970,
               0x1d2984, 0x1d29b0, 0x1d29d0, 0x1d29d8, 0x1d2a0c, 0x1d2a4c, 0x1d2a5c, 0x1d2ac0);

    // void BtGetTreasureboxSmall_Init(int chara): a small treasure box opened. Its item (the floor's box's word);
    // with no room for it (CheckItemGet: 1 or 2, a message 0x48 or 0x51) the empty box's step (10, its height -20);
    // else the item's attachment volume, the item and volume kept (world.h: btItem, btItemCount, also the
    // attachment's), its model ("dun/item/main_data/" + its name + ".mds" / ".img"; with no name item 0x66) and the
    // box's model (0x27E7F0's names, by the character) and sound read into the allocator, the lid
    // turned back, step 0. Either way the battle paused, the event's message on and the auto camera's trial.
    DC_ROUTINE(0x1d1fc0, "BtGetTreasureboxSmall_Init__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kNames = 0x27e6cc, kStrcpy = 0x105568, kStrcat = 0x1052f0, kPrintf = 0x104698,
                           kLoadFileBG = 0x13eab0, kAlloc = 0x1278a0;
        // r2 = the floor's base (r4) + the box's row * 80, r1 = it + 0x10000.
        const auto row = [&] {
            r[4].ud[0] = sx(world().nowDngMap);
            r[3].ud[0] = sx(world().btBoxIndex);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        };
        // r2 = the box's record (+ 0x10000 in r1): the row's box number * 64 + the floor's base.
        const auto box = [&] {
            r[2].ud[0] = sx(r[2].uw[0] << 6);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        };
        // The allocator's free place (r5): its base + used blocks * 16.
        const auto freePlace = [&] {
            r[1].ud[0] = 0x1f00000;
            r[2].ud[0] = sx(btCashBuffer(call.ram).used);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(btCashBuffer(call.ram).base);
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        };
        // CDataAlloc2::Alloc of the size read (sp + 0xEC) rounded up to 64 bytes, in 16-byte blocks.
        const auto alloc = [&](uint32_t ret) {
            r[2].ud[0] = sx(word(call, call.sp() + 0xec));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            r[2].ud[0] = sx(r[2].uw[0] << 6);
            r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[2].ud[0] = 0x1f00000;
            r[4].ud[0] = sx(kAllocator);
            return call.callGuest(8, kAlloc, ret);
        };
        const auto load = [&](uint32_t name, uint32_t ret) {
            r[4].ud[0] = sx(name);
            r[6].ud[0] = sx(call.sp() + 0xec);
            return call.callGuest(8, kLoadFileBG, ret); // LoadFileBG
        };
        // The battle paused, the event's message on, the event 0, step 0.
        const auto pause = [&] {
            r[1].ud[0] = 0x1ea0000;
            word(call, kPaused) = 0;
            r[3].ud[0] = sx(world().dunStatus);
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[3].uw[0] + 0x8b0c) = 1;
            r[1].ud[0] = 0x1dc0000;
            word(call, kMessageOn) = 1;
            word(call, kEvent) = 0;
            world().btBoxStep = 0;
        };
        switch (call.from)
        {
        case 0x1d2018: goto reset;
        case 0x1d2028: goto checked;
        case 0x1d2048: goto played;
        case 0x1d2074: goto mes1;
        case 0x1d20a0: goto mes2;
        case 0x1d20e8: goto mapOff;
        case 0x1d213c: case 0x1d2444: goto out;
        case 0x1d21b8: goto volume;
        case 0x1d21d0: goto printed;
        case 0x1d21ec: goto copied;
        case 0x1d220c: goto named;
        case 0x1d221c: goto copied2;
        case 0x1d2230: goto mds;
        case 0x1d2244: goto img;
        case 0x1d225c: goto printed2;
        case 0x1d2274: goto printed3;
        case 0x1d22a0: goto reading;
        case 0x1d22cc: goto modelRead;
        case 0x1d22f0: goto modelAlloc;
        case 0x1d231c: goto textureRead;
        case 0x1d2340: goto textureAlloc;
        case 0x1d237c: goto boxRead;
        case 0x1d23a0: goto boxAlloc;
        case 0x1d23c8: goto soundRead;
        case 0x1d23ec: goto soundAlloc;
        case 0x1d240c: goto turned;
        default: break;
        }
        call.open(0xf0, saves);
        r[17] = r[4];
        row();
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8d78));
        box();
        r[16].ud[0] = sx(word(call, r[2].uw[0] + 0xb680));
        if (call.callGuest(8, 0x1dc1400, 0x1d2018)) // ResetMovePower
            return;
    reset:
        r[4].ud[0] = sx(world().dunStatus);
        r[5] = r[16];
        if (call.callGuest(8, 0x1bdd40, 0x1d2028)) // CDngStatusData::CheckItemGet
            return;
    checked:
        r[18] = r[2];
        if (r[18].ud[0] == 0)
            goto room;
        r[4].ud[0] = 0xcf;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x1d2048)) // SndSePlay
            return;
    played:
        r[2].ud[0] = 1;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = 0x48;
            r[5].ud[0] = sx(0xffffffff);
            r[6].ud[0] = 5;
            r[7] = {};
            r[8] = {};
            r[9] = {};
            if (call.callGuest(8, 0x160650, 0x1d2074)) // SetSystemMes
                return;
        }
    mes1:
        r[2].ud[0] = 2;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = 0x51;
            r[5].ud[0] = sx(0xffffffff);
            r[6].ud[0] = 5;
            r[7] = {};
            r[8] = {};
            r[9] = {};
            if (call.callGuest(8, 0x160650, 0x1d20a0))
                return;
        }
    mes2:
        row();
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8d78));
        r[3].ud[0] = 0xffffffffc1a00000ull;
        box();
        word(call, r[2].uw[0] + 0xb68c) = 0xc1a00000; // -20.0f
        r[4] = {};
        if (call.callGuest(8, kPause, 0x1d20e8)) // SetMIniMapStatus
            return;
    mapOff:
        r[2].ud[0] = sx(0xffffffff);
        world().dunLockOn = 0xffffffff;
        r[2].ud[0] = 1;
        world().dunHudFlag3 = 1;
        world().dunHudFlag4 = 1;
        world().dunHudFlag2 = 1;
        world().dunHudFlag = 1;
        r[1].ud[0] = 0x1ea0000;
        word(call, kPaused) = 0;
        r[3].ud[0] = sx(world().dunStatus);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[3].uw[0] + 0x8b0c) = r[2].uw[0];
        r[1].ud[0] = 0x1dc0000;
        word(call, kMessageOn) = r[2].uw[0];
        word(call, kEvent) = 0;
        r[2].ud[0] = 0xa;
        world().btBoxStep = 0xa;
        if (call.callGuest(8, kAutoCam, 0x1d213c))
            return;
        goto out;
    room:
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = sx(0x27e7f0);
        r[4].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x10};
        sq(call.ram, r[4].uw[0], &r[3]);
        *Ptr<uint64_t>{call.ram, r[4].uw[0] + 0x10} = r[2].ud[0];
        r[5].ud[0] = sx(0xffffffff);
        row();
        word(call, r[2].uw[0] + 0x8d58) = 0xffffffff;
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = sx(kNames + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        if (r[2].ud[0] == 0)
            r[16].ud[0] = 0x66;
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x1b7530, 0x1d21b8)) // createAttachVolume
            return;
    volume:
        r[17] = r[2];
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29c690); // "get attach vol = %d\n"
        r[5] = r[17];
        if (call.callGuest(8, kPrintf, 0x1d21d0))
            return;
    printed:
        w.btItem = r[16].uw[0];
        w.btItemCount = r[17].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29c6b0); // "dun/item/main_data/"
        if (call.callGuest(8, kStrcpy, 0x1d21ec))
            return;
    copied:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = sx(kNames + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5].ud[0] = sx(word(call, r[2].uw[0]));
        if (call.callGuest(8, kStrcat, 0x1d220c))
            return;
    named:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, kStrcpy, 0x1d221c))
            return;
    copied2:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29c6c8); // ".mds"
        if (call.callGuest(8, kStrcat, 0x1d2230))
            return;
    mds:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29c6d0); // ".img"
        if (call.callGuest(8, kStrcat, 0x1d2244))
            return;
    img:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29c6d8); // "[%d]%s\n"
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, kPrintf, 0x1d225c))
            return;
    printed2:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29c6d8);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, kPrintf, 0x1d2274))
            return;
    printed3:
        r[2].ud[0] = sx(world().readBuffer);
        r[1].ud[0] = 0x1f00000;
        btCashBuffer(call.ram).base = r[2].uw[0];
        r[2].ud[0] = 0x40000;
        r[2].ud[0] |= 0x45c0;
        btCashBuffer(call.ram).size = 0x445c0;
        btCashBuffer(call.ram).used = 0;
        if (call.callGuest(8, 0x13ecc0, 0x1d22a0)) // StartReadBG
            return;
    reading:
        freePlace();
        world().btPickupModel = r[5].uw[0];
        if (load(call.sp() + 0x60, 0x1d22cc))
            return;
    modelRead:
        if (alloc(0x1d22f0))
            return;
    modelAlloc:
        freePlace();
        world().btPickupImage = r[5].uw[0];
        if (load(call.sp() + 0xa0, 0x1d231c))
            return;
    textureRead:
        if (alloc(0x1d2340))
            return;
    textureAlloc:
        freePlace();
        world().btPickupPack = r[5].uw[0];
        r[2].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 4}));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        if (load(word(call, r[2].uw[0] + 0x40), 0x1d237c)) // the box by the weapon kind
            return;
    boxRead:
        if (alloc(0x1d23a0))
            return;
    boxAlloc:
        freePlace();
        r[4].ud[0] = 2;
        r[6].ud[0] = sx(call.sp() + 0xec);
        if (call.callGuest(8, 0x15b760, 0x1d23c8)) // SndSPSeLoadBG
            return;
    soundRead:
        if (alloc(0x1d23ec))
            return;
    soundAlloc:
        f[13] = 0;
        f[12] = f[13];
        f[14] = f[13];
        r[1].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(itemOpenSmall(call.ram).model);
        if (call.callGuest(8, 0x128dc0, 0x1d240c)) // CFrame::SetRotation
            return;
    turned:
        pause();
        if (call.callGuest(8, kAutoCam, 0x1d2444))
            return;
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x1d1fc0, 0x1d2018, 0x1d2028, 0x1d2048, 0x1d2074, 0x1d20a0, 0x1d20e8, 0x1d213c, 0x1d21b8, 0x1d21d0,
               0x1d21ec, 0x1d220c, 0x1d221c, 0x1d2230, 0x1d2244, 0x1d225c, 0x1d2274, 0x1d22a0, 0x1d22cc, 0x1d22f0,
               0x1d231c, 0x1d2340, 0x1d237c, 0x1d23a0, 0x1d23c8, 0x1d23ec, 0x1d240c, 0x1d2444);

    // void BtAtraGetShort_Init(): Atla found in the dungeon (the short version) starts. The allocator reset; the
    // player's model ("dun/mainchara/c01d_ex00.chr"), the sparkle ("dun/effect/saget.chr") and sound set 1 read into
    // it; the battle paused, the movement reset, the player's event flag on; the floor's box that held Atla kept
    // and cleared (-1), step 0, the event's message on. The sparkle, the box and the step left guest RAM
    // (world.h: btAtraShortEffect, btAtraShortRow, btAtraShortStep).
    DC_ROUTINE(0x1d2af0, "BtAtraGetShort_Init__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        constexpr uint32_t kAlloc = 0x1278a0, kLoadFileBG = 0x13eab0;
        // The allocator's free place (r5): its base + used blocks * 16.
        const auto freePlace = [&] {
            r[1].ud[0] = 0x1f00000;
            r[2].ud[0] = sx(btCashBuffer(call.ram).used);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(btCashBuffer(call.ram).base);
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        };
        // CDataAlloc2::Alloc of the size read (sp + 0x1C) rounded up to 64 bytes, in 16-byte blocks.
        const auto alloc = [&](uint32_t ret) {
            r[2].ud[0] = sx(word(call, call.sp() + 0x1c));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            r[2].ud[0] = sx(r[2].uw[0] << 6);
            r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[2].ud[0] = 0x1f00000;
            r[4].ud[0] = sx(kAllocator);
            return call.callGuest(8, kAlloc, ret);
        };
        const auto load = [&](uint32_t name, uint32_t ret) {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(name);
            r[6].ud[0] = sx(call.sp() + 0x1c);
            return call.callGuest(8, kLoadFileBG, ret); // LoadFileBG
        };
        switch (call.from)
        {
        case 0x1d2b2c: goto reading;
        case 0x1d2b5c: goto playerRead;
        case 0x1d2b80: goto playerAlloc;
        case 0x1d2bb0: goto effectRead;
        case 0x1d2bd4: goto effectAlloc;
        case 0x1d2bfc: goto soundRead;
        case 0x1d2c20: goto soundAlloc;
        case 0x1d2c30: goto reset;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 1;
        world().btAtraShortStarted = 1;
        r[2].ud[0] = sx(world().readBuffer);
        r[1].ud[0] = 0x1f00000;
        btCashBuffer(call.ram).base = r[2].uw[0];
        r[2].ud[0] = 0x445c0;
        btCashBuffer(call.ram).size = 0x445c0;
        btCashBuffer(call.ram).used = 0;
        if (call.callGuest(8, 0x13ecc0, 0x1d2b2c)) // StartReadBG
            return;
    reading:
        freePlace();
        world().btPickupPack = r[5].uw[0];
        if (load(0x29c5b0, 0x1d2b5c)) // "dun/mainchara/c01d_ex00.chr"
            return;
    playerRead:
        if (alloc(0x1d2b80))
            return;
    playerAlloc:
        freePlace();
        w.btAtraShortEffect = r[5].uw[0];
        if (load(0x29c6e0, 0x1d2bb0)) // "dun/effect/saget.chr"
            return;
    effectRead:
        if (alloc(0x1d2bd4))
            return;
    effectAlloc:
        freePlace();
        r[4].ud[0] = 1;
        r[6].ud[0] = sx(call.sp() + 0x1c);
        if (call.callGuest(8, 0x15b760, 0x1d2bfc)) // SndSPSeLoadBG
            return;
    soundRead:
        if (alloc(0x1d2c20))
            return;
    soundAlloc:
        r[1].ud[0] = 0x1ea0000;
        word(call, kPaused) = 0;
        if (call.callGuest(8, 0x1dc1400, 0x1d2c30)) // ResetMovePower
            return;
    reset:
        r[3].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[3].uw[0] + 0x8b0c) = 1;
        r[3].ud[0] = sx(world().btBoxIndex);
        w.btAtraShortRow = r[3].uw[0];
        r[3].ud[0] = sx(0xffffffff);
        world().btBoxIndex = 0xffffffff;
        w.btAtraShortStep = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, kMessageOn) = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1d2af0, 0x1d2b2c, 0x1d2b5c, 0x1d2b80, 0x1d2bb0, 0x1d2bd4, 0x1d2bfc, 0x1d2c20, 0x1d2c30);

    // int BtGetTreasureboxBig_Loop(): one frame of a big treasure box opened in a dungeon, a step (gp - 0x6BD8):
    // 0 once the sounds and background are read: its texture and model, the player ("base2.cfg"); 1 the mini map
    // off, the switches on, the box's lid and body at the floor's box (its height -30), the item's model 13 above
    // and 5 back, turned and placed by its kind (gp - 0x6BCC: 0..3; kind 3 aims for twice the size), the
    // player there facing nowhere, the event 44, the lid's and body's motions from frame 10, the camera on the follow
    // camera, off; 2 the camera on the box's "cam"/"int" path, its sounds between the motion's frames 14 and 15, the
    // item growing to its size between frames 50 and 55, from frame 79 the event 45 and the item's message; 3 on OK
    // the box's textures dropped, the item given, the player back beside it, the event off, the battle paused, the
    // mini map back, the system message cleared, the camera back; 10 (an empty box) on OK the same, the box's
    // height back to 0. 1 once done, else 0. The item's size and its aim left guest RAM (world.h: btBigScale,
    // btBigTarget).
    DC_ROUTINE(0x1d1810, "BtGetTreasureboxBig_Loop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kPlayer = 0x1ea1d20, kLid = 0x1eb5f90, kBody = 0x1eb6030, kFrame = 0x1eb6050,
                           kPad = 0x1cbc540, kSetFramePosition = 0x127ee0, kSetRotation = 0x128dc0,
                           kSetScale = 0x127f50, kTextures = 0x1c75870, kClearSystemMes = 0x1600d0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto nextStep = [&] {
            r[2].ud[0] = sx(world().btBoxStep);
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            world().btBoxStep = r[2].uw[0];
        };
        // r2 = the floor's box's word (+ 0x8D78 of its 80-byte row), the floor's base in r[reg].
        const auto boxRow = [&](int reg) {
            r[reg].ud[0] = sx(world().nowDngMap);
            r[3].ud[0] = sx(world().btBoxIndex);
            r[2].ud[0] = sx(r[3].uw[0] * 80 + r[reg].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8d78));
        };
        const auto boxAt = [&] {
            r[2].ud[0] = sx(world().nowDngMap);
            r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        };
        const auto le = [&](uint32_t a, uint32_t b) {
            const bool c = bozo::ps2f::le(a, b);
            call.leaveCondition(c);
            return c;
        };
        const auto lt = [&](uint32_t a, uint32_t b) {
            const bool c = bozo::ps2f::lt(a, b);
            call.leaveCondition(c);
            return c;
        };
        const auto cameraPath = [&](uint32_t ret) {
            r[5].ud[0] = sx(world().dunCamera);
            r[1].ud[0] = 0x1eb0000;
            r[4].ud[0] = sx(word(call, kBody));
            r[2].ud[0] = 0x2a0000;
            r[6].ud[0] = sx(0x29c680); // "cam"
            r[7].ud[0] = sx(0x29c688); // "int"
            return call.callGuest(8, 0x1b6e80, ret); // setCameraPassData
        };
        const auto down = [&](uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = 0x60;
            return call.callGuest(8, 0x12b870, ret); // CGamePad::Down
        };
        // The battle paused, the event's message off.
        const auto paused = [&] {
            r[4].ud[0] = 1;
            r[1].ud[0] = 0x1ea0000;
            word(call, kPaused) = 1;
            r[2].ud[0] = sx(world().dunStatus);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            word(call, r[2].uw[0] + 0x8b0c) = 0;
        };
        const auto modelAt = [&](uint32_t ret) {
            r[4].ud[0] = sx(world().btItemModel);
            r[5].ud[0] = sx(call.sp() + 0x40);
            return call.callGuest(8, kSetFramePosition, ret); // CFrame::SetPosition
        };
        const auto forward = [&](uint32_t by) {
            f[1] = local(0x40);
            r[2].ud[0] = by;
            f[0] = by;
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            local(0x40) = f[0];
        };
        switch (call.from)
        {
        case 0x1d1870: goto seSynced;
        case 0x1d1880: goto synced;
        case 0x1d1898: goto textured;
        case 0x1d18b8: goto loaded;
        case 0x1d18e8: goto playerLoaded;
        case 0x1d1904: goto out;
        case 0x1d1918: goto mapOff;
        case 0x1d1974: goto copied;
        case 0x1d19b4: goto lidPlaced;
        case 0x1d19c8: goto bodyPlaced;
        case 0x1d19e8: goto bodyTurned;
        case 0x1d19f8: goto itemAt;
        case 0x1d1a78: goto kind0Turned;
        case 0x1d1a88: case 0x1d1ad8: case 0x1d1b28: goto sizeOne;
        case 0x1d1ab0: goto kind1Turned;
        case 0x1d1b00: goto kind2Turned;
        case 0x1d1b54: goto kind3Turned;
        case 0x1d1b7c: goto sizeTwo;
        case 0x1d1b9c: goto itemScaled;
        case 0x1d1bb8: goto playerPlaced;
        case 0x1d1bd8: goto playerTurned;
        case 0x1d1c18: goto cameraCopied;
        case 0x1d1c30: goto followOff;
        case 0x1d1c38: goto trial1;
        case 0x1d1c70: goto path2;
        case 0x1d1cc4: goto se;
        case 0x1d1cd4: goto played;
        case 0x1d1d44: goto grown;
        case 0x1d1da0: goto out;
        case 0x1d1dcc: goto path3;
        case 0x1d1de0: goto pressed;
        case 0x1d1e08: goto deleted;
        case 0x1d1e18: goto cleaned;
        case 0x1d1e2c: goto given;
        case 0x1d1e38: goto followOn;
        case 0x1d1e4c: goto copied3;
        case 0x1d1e78: goto moved;
        case 0x1d1e98: goto turned;
        case 0x1d1ec4: goto mapOn;
        case 0x1d1ee8: goto mesCleared;
        case 0x1d1f14: goto pressedEmpty;
        case 0x1d1f24: goto mesClearedEmpty;
        case 0x1d1f88: goto mapOnEmpty;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = {};
        r[3].ud[0] = sx(world().btBoxStep);
        r[2].ud[0] = 0xa;
        if (r[3].ud[0] == r[2].ud[0])
            goto step10;
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto step3;
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto step2;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto step1;
        if (r[3].ud[0] != 0)
            goto out;
        if (call.callGuest(8, 0x15b800, 0x1d1870)) // SndSPSeSyncBG
            return;
    seSynced:
        if (r[2].ud[0] != 0)
            goto trial0;
        if (call.callGuest(8, 0x13ee30, 0x1d1880)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
            goto trial0;
        r[5].ud[0] = sx(world().btPickupImage);
        r[4].ud[0] = 0x1c;
        if (call.callGuest(8, 0x1dabff0, 0x1d1898)) // SetTempTexture
            return;
    textured:
        r[4].ud[0] = sx(world().btPickupModel);
        r[2].ud[0] = 0x1f00000;
        r[5].ud[0] = sx(kAllocator);
        r[6] = {};
        r[7] = {};
        r[8] = {};
        if (call.callGuest(8, 0x1262b0, 0x1d18b8)) // LoadMDSFile
            return;
    loaded:
        world().btItemModel = r[2].uw[0];
        r[5].ud[0] = sx(world().btPickupPack);
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = sx(0x29c670); // "base2.cfg"
        r[2].ud[0] = 0x1f00000;
        r[7].ud[0] = sx(kAllocator);
        r[2].ud[0] = 0x1f00000;
        r[8].ud[0] = sx(kAllocator);
        if (call.callGuest(8, 0x1397f0, 0x1d18e8)) // CCharacter::LoadPackData
            return;
    playerLoaded:
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shadowOn = 0;
        nextStep();
    trial0:
        if (call.callGuest(8, kAutoCam, 0x1d1904))
            return;
        goto out;
    step1:
        r[4] = {};
        if (call.callGuest(8, kPause, 0x1d1918)) // SetMIniMapStatus
            return;
    mapOff:
        r[2].ud[0] = sx(0xffffffff);
        world().dunLockOn = 0xffffffff;
        r[2].ud[0] = 1;
        world().dunHudFlag3 = 1;
        world().dunHudFlag4 = 1;
        world().dunHudFlag2 = 1;
        world().dunHudFlag = 1;
        boxRow(4);
        r[17].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[4].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = sx(r[2].uw[0] + 0x3678);
        r[5].ud[0] = sx(r[5].uw[0] + 0x7ff8);
        if (call.callGuest(8, 0x121830, 0x1d1974)) // sceVu0CopyVector
            return;
    copied:
        r[3].ud[0] = 0xffffffffc1f00000ull;
        boxAt();
        word(call, r[2].uw[0] + 0xb68c) = 0xc1f00000; // -30.0f
        boxAt();
        word(call, r[2].uw[0] + 0xb684) = 0;
        r[1].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(word(call, kLid));
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, kSetFramePosition, 0x1d19b4))
            return;
    lidPlaced:
        r[1].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(word(call, kBody));
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, kSetFramePosition, 0x1d19c8))
            return;
    bodyPlaced:
        f[12] = 0;
        f[13] = f[12];
        f[14] = f[12];
        r[1].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(word(call, kBody));
        if (call.callGuest(8, kSetRotation, 0x1d19e8)) // CFrame::SetRotation
            return;
    bodyTurned:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x121830, 0x1d19f8))
            return;
    itemAt:
        f[1] = local(0x40);
        r[2].ud[0] = 0x40a00000;
        f[0] = 0x40a00000; // 5.0f
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        local(0x40) = f[0];
        f[1] = local(0x44);
        r[2].ud[0] = 0x41500000;
        f[0] = 0x41500000; // 13.0f
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        local(0x44) = f[0];
        r[3].ud[0] = sx(world().btBigKind);
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto kind3;
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto kind2;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto kind1;
        if (r[3].ud[0] == 0)
        {
            f[13] = 0;
            r[4].ud[0] = sx(world().btItemModel);
            f[12] = gpWord(call, -0x7f38); // pi / 2
            f[14] = f[12];
            if (call.callGuest(8, kSetRotation, 0x1d1a78))
                return;
        kind0Turned:
            if (modelAt(0x1d1a88))
                return;
        sizeOne:
            r[2].ud[0] = 0x3f800000;
            w.btBigTarget = 0x3f800000; // 1.0f
            goto scale;
        kind1:
            f[14] = 0;
            r[4].ud[0] = sx(world().btItemModel);
            f[12] = gpWord(call, -0x7a9c); // -pi / 2
            f[13] = f[12];
            if (call.callGuest(8, kSetRotation, 0x1d1ab0))
                return;
        kind1Turned:
            forward(0x40600000); // 3.5f
            if (modelAt(0x1d1ad8))
                return;
            goto sizeOne;
        kind2:
            f[14] = 0;
            r[4].ud[0] = sx(world().btItemModel);
            f[12] = gpWord(call, -0x7a9c);
            f[13] = gpWord(call, -0x7bbc); // pi
            if (call.callGuest(8, kSetRotation, 0x1d1b00))
                return;
        kind2Turned:
            forward(0x40200000); // 2.5f
            if (modelAt(0x1d1b28))
                return;
            goto sizeOne;
        kind3:
            f[14] = 0;
            f[12] = f[14];
            r[4].ud[0] = sx(world().btItemModel);
            f[13] = gpWord(call, -0x7ba8); // pi / 2
            if (call.callGuest(8, kSetRotation, 0x1d1b54))
                return;
        kind3Turned:
            forward(0x40600000);
            if (modelAt(0x1d1b7c))
                return;
        sizeTwo:
            r[2].ud[0] = 0x40000000;
            w.btBigTarget = 0x40000000; // 2.0f
        }
    scale:
        r[4].ud[0] = sx(world().btItemModel);
        f[12] = gpWord(call, -0x7bec); // 0.01f
        f[13] = f[12];
        f[14] = f[12];
        if (call.callGuest(8, kSetScale, 0x1d1b9c)) // CFrame::SetScale
            return;
    itemScaled:
        f[0] = gpWord(call, -0x7f80);
        w.btBigScale = f[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1390e0, 0x1d1bb8)) // CCharacter::SetPosition
            return;
    playerPlaced:
        f[13] = 0;
        f[14] = f[13];
        f[12] = f[13];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        if (call.callGuest(8, 0x139150, 0x1d1bd8)) // CCharacter::SetRotation
            return;
    playerTurned:
        r[2].ud[0] = 0x2c;
        r[1].ud[0] = 0x1dc0000;
        word(call, kEvent) = 0x2c;
        r[2].ud[0] = 0x41200000;
        r[1].ud[0] = 0x1eb0000;
        itemOpenBig(call.ram).word88 = 0x41200000; // 10.0f
        word(call, kFrame) = 0x41200000;
        r[2].ud[0] = 1;
        world().btBigBoxShown = 1;
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(kFollow);
        r[5].ud[0] = sx(0x1dc45e0);
        if (call.callGuest(8, 0x124aa0, 0x1d1c18)) // CCameraFollow::operator=
            return;
    cameraCopied:
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(kFollow);
        world().dunCamera = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCamera);
        if (call.callGuest(8, 0x124b10, 0x1d1c30)) // CCameraFollow::FollowOff
            return;
    followOff:
        if (call.callGuest(8, kAutoCam, 0x1d1c38))
            return;
    trial1:
        nextStep();
        goto out;
    step2:
        if (cameraPath(0x1d1c70))
            return;
    path2:
        r[1].ud[0] = 0x1eb0000;
        f[1] = word(call, kFrame);
        r[2].ud[0] = 0x41600000;
        f[0] = 0x41600000; // 14.0f
        if (le(f[1], f[0]))
            goto played;
        r[2].ud[0] = 0x41700000;
        f[0] = 0x41700000; // 15.0f
        if (!lt(f[1], f[0]))
            goto played;
        r[4].ud[0] = 0xce;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x1d1cc4)) // SndSePlay
            return;
    se:
        r[4].ud[0] = 2;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x15b880, 0x1d1cd4)) // SndSPSePlay
            return;
    played:
        r[1].ud[0] = 0x1eb0000;
        f[3] = word(call, kFrame);
        r[2].ud[0] = 0x42480000;
        f[2] = 0x42480000; // 50.0f
        if (le(f[3], f[2]))
            goto grown;
        r[2].ud[0] = 0x425c0000;
        f[0] = 0x425c0000; // 55.0f
        if (!le(f[3], f[0]))
            goto grown;
        r[2].ud[0] = 0x40a00000;
        f[1] = 0x40a00000; // 5.0f
        f[0] = w.btBigTarget;
        f[1] = bozo::fdiv(call.ctx, f[0], f[1]);
        f[0] = bozo::fsub(call.ctx, f[3], f[2]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        w.btBigScale = f[12];
        r[4].ud[0] = sx(world().btItemModel);
        f[13] = f[12];
        f[14] = f[12];
        if (call.callGuest(8, kSetScale, 0x1d1d44))
            return;
    grown:
        r[1].ud[0] = 0x1eb0000;
        f[1] = word(call, kFrame);
        r[2].ud[0] = 0x429e0000;
        f[0] = 0x429e0000; // 79.0f
        if (lt(f[1], f[0]))
            goto out;
        r[2].ud[0] = 2;
        world().btBigBoxShown = 2;
        r[2].ud[0] = 0x2d;
        r[1].ud[0] = 0x1dc0000;
        word(call, kEvent) = 0x2d;
        nextStep();
        r[4].ud[0] = sx(world().btBigItem);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = 0x28;
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x160290, 0x1d1da0)) // ItemGetMes
            return;
        goto out;
    step3:
        if (cameraPath(0x1d1dcc))
            return;
    path3:
        if (down(0x1d1de0))
            return;
    pressed:
        if (r[2].ud[0] == 0)
            goto out;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1dc0000;
        btActStatus(call.ram).shadowOn = 1;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = 0x1c;
        if (call.callGuest(8, 0x133700, 0x1d1e08)) // CTextureManager::DeleteTextureBlock
            return;
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextures);
        if (call.callGuest(8, 0x133a60, 0x1d1e18)) // CTextureManager::CleanUpTextureList
            return;
    cleaned:
        r[4].ud[0] = sx(world().dunStatus);
        r[5].ud[0] = sx(world().btBigItem);
        r[6] = {};
        if (call.callGuest(8, 0x1be060, 0x1d1e2c)) // CDngStatusData::GetItem
            return;
    given:
        r[4].ud[0] = sx(world().dunCamera);
        if (call.callGuest(8, 0x124b00, 0x1d1e38)) // CCameraFollow::FollowOn
            return;
    followOn:
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = sx(0x1ea1d30);
        if (call.callGuest(8, 0x121830, 0x1d1e4c))
            return;
    copied3:
        f[1] = local(0x38);
        r[2].ud[0] = 0x41200000;
        f[0] = 0x41200000; // 10.0f
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        local(0x38) = f[0];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1390e0, 0x1d1e78))
            return;
    moved:
        f[12] = 0;
        f[14] = f[12];
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(kPlayer);
        f[13] = gpWord(call, -0x7a98); // -pi
        if (call.callGuest(8, 0x139150, 0x1d1e98))
            return;
    turned:
        r[1].ud[0] = 0x1dc0000;
        word(call, kEvent) = 0;
        paused();
        if (call.callGuest(8, kPause, 0x1d1ec4))
            return;
    mapOn:
        world().dunHudFlag3 = 0;
        world().dunHudFlag4 = 0;
        world().dunHudFlag2 = 0;
        world().dunHudFlag = 0;
        world().btBigBoxShown = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, kMessageOn) = 0;
        if (call.callGuest(8, kClearSystemMes, 0x1d1ee8))
            return;
    mesCleared:
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = sx(0x1dc45e0);
        world().dunCamera = r[2].uw[0];
        r[16].ud[0] = 1;
        goto out;
    step10:
        if (down(0x1d1f14))
            return;
    pressedEmpty:
        if (r[2].ud[0] == 0)
            goto out;
        if (call.callGuest(8, kClearSystemMes, 0x1d1f24))
            return;
    mesClearedEmpty:
        paused();
        r[1].ud[0] = 0x1dc0000;
        word(call, kMessageOn) = 0;
        boxRow(5);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[2].uw[0] + 0xb68c) = 0;
        if (call.callGuest(8, kPause, 0x1d1f88))
            return;
    mapOnEmpty:
        world().dunHudFlag3 = 0;
        world().dunHudFlag4 = 0;
        world().dunHudFlag2 = 0;
        world().dunHudFlag = 0;
        r[16].ud[0] = 1;
    out:
        r[2] = r[16];
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1d1810, 0x1d1870, 0x1d1880, 0x1d1898, 0x1d18b8, 0x1d18e8, 0x1d1904, 0x1d1918, 0x1d1974, 0x1d19b4,
               0x1d19c8, 0x1d19e8, 0x1d19f8, 0x1d1a78, 0x1d1a88, 0x1d1ab0, 0x1d1ad8, 0x1d1b00, 0x1d1b28, 0x1d1b54,
               0x1d1b7c, 0x1d1b9c, 0x1d1bb8, 0x1d1bd8, 0x1d1c18, 0x1d1c30, 0x1d1c38, 0x1d1c70, 0x1d1cc4, 0x1d1cd4,
               0x1d1d44, 0x1d1da0, 0x1d1dcc, 0x1d1de0, 0x1d1e08, 0x1d1e18, 0x1d1e2c, 0x1d1e38, 0x1d1e4c, 0x1d1e78,
               0x1d1e98, 0x1d1ec4, 0x1d1ee8, 0x1d1f14, 0x1d1f24, 0x1d1f88);

    // void BtGetTreasureboxBig_Init(): a big treasure box opened. Its item (the floor's box's word); with no room
    // for a weapon (CheckWeaponRot 10 or more: a sound, the message 0x49 + CheckWeaponUser) the empty box's step
    // (10, its height -20, the mini map off). Else (the item 0x12F becomes 0x130 once PlayerAllItemCheck says so)
    // its kind by CheckWeaponUser (1: 1, 5: 2, 3: 3, else 0), the item kept, the box's word -1, its model and image
    // ("BtGetItemNamePath") read into the allocator over readBuffer's buffer, the player's box pack (0x27E7D0's
    // names, by the character) and the box's sounds (SndSPSeLoadBG 2), the lid turned back, step 0. Either way the
    // battle paused, the event's message on and the auto camera's trial. The step, the item, its kind and the three
    // files left guest RAM (world.h: btBoxStep, btBigItem, btBigKind, btPickup...).
    DC_ROUTINE(0x1d13f0, "BtGetTreasureboxBig_Init__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        constexpr uint32_t kLoadFileBG = 0x13eab0, kAlloc = 0x1278a0, kWeaponUser = 0x1bded0;
        // r2 = the floor's box's row (the floor's base in r4), r1 = it + 0x10000.
        const auto row = [&] {
            r[4].ud[0] = sx(world().nowDngMap);
            r[3].ud[0] = sx(world().btBoxIndex);
            r[2].ud[0] = sx(r[3].uw[0] * 80 + r[4].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        };
        const auto box = [&] {
            r[2].ud[0] = sx(r[2].uw[0] << 6);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        };
        const auto freePlace = [&] {
            r[1].ud[0] = 0x1f00000;
            r[2].ud[0] = sx(btCashBuffer(call.ram).used);
            r[3].ud[0] = sx(r[2].uw[0] << 4);
            r[2].ud[0] = sx(btCashBuffer(call.ram).base);
            r[5].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        };
        const auto alloc = [&](uint32_t ret) {
            r[2].ud[0] = sx(word(call, call.sp() + 0xcc));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
            r[2].ud[0] = sx((r[2].uw[0] + 1) << 6);
            r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
            r[2].ud[0] = 0x1f00000;
            r[4].ud[0] = sx(kAllocator);
            return call.callGuest(8, kAlloc, ret); // CDataAlloc2<1>::Alloc
        };
        const auto load = [&](uint32_t &at, uint32_t path, uint32_t ret) {
            freePlace();
            at = r[5].uw[0];
            r[4].ud[0] = sx(call.sp() + path);
            r[6].ud[0] = sx(call.sp() + 0xcc);
            return call.callGuest(8, kLoadFileBG, ret); // LoadFileBG
        };
        const auto weaponUser = [&](uint32_t ret) {
            r[4].ud[0] = sx(world().dunStatus);
            r[5] = r[16];
            return call.callGuest(8, kWeaponUser, ret); // CDngStatusData::CheckWeaponUser
        };
        // The battle paused, the event's message on, the event 0.
        const auto pause = [&] {
            r[1].ud[0] = 0x1ea0000;
            word(call, kPaused) = 0;
            r[3].ud[0] = sx(world().dunStatus);
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
            word(call, r[3].uw[0] + 0x8b0c) = 1;
            r[1].ud[0] = 0x1dc0000;
            word(call, kEvent) = 0;
            word(call, kMessageOn) = 1;
        };
        switch (call.from)
        {
        case 0x1d143c: goto reset;
        case 0x1d144c: goto rot;
        case 0x1d146c: goto played;
        case 0x1d147c: goto user;
        case 0x1d149c: goto mes;
        case 0x1d14e4: goto mapOff;
        case 0x1d1538: case 0x1d17f4: goto out;
        case 0x1d1554: goto allChecked;
        case 0x1d1574: goto kind1;
        case 0x1d1594: goto kind2;
        case 0x1d15b8: goto kind3;
        case 0x1d1624: goto named;
        case 0x1d1650: goto reading;
        case 0x1d167c: goto modelRead;
        case 0x1d16a0: goto modelAlloc;
        case 0x1d16cc: goto imageRead;
        case 0x1d16f0: goto imageAlloc;
        case 0x1d172c: goto packRead;
        case 0x1d1750: goto packAlloc;
        case 0x1d1778: goto soundRead;
        case 0x1d179c: goto soundAlloc;
        case 0x1d17bc: goto turned;
        default: break;
        }
        call.open(0xd0, saves);
        row();
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8d78));
        box();
        r[16].ud[0] = sx(word(call, r[2].uw[0] + 0xb680));
        if (call.callGuest(8, 0x1dc1400, 0x1d143c)) // ResetMovePower
            return;
    reset:
        r[4].ud[0] = sx(world().dunStatus);
        r[5] = r[16];
        if (call.callGuest(8, 0x1bdf90, 0x1d144c)) // CDngStatusData::CheckWeaponRot
            return;
    rot:
        r[2].ud[0] = sd(r[2].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto room;
        r[4].ud[0] = 0xce;
        r[5].ud[0] = sx(0xffffffff);
        r[6] = {};
        if (call.callGuest(8, 0x15a6b0, 0x1d146c)) // SndSePlay
            return;
    played:
        if (weaponUser(0x1d147c))
            return;
    user:
        r[4].ud[0] = sx(r[2].uw[0] + 0x49);
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = 5;
        r[7] = {};
        r[8] = {};
        r[9] = {};
        if (call.callGuest(8, 0x160650, 0x1d149c)) // SetSystemMes
            return;
    mes:
        row();
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x8d78));
        r[3].ud[0] = 0xffffffffc1a00000ull;
        box();
        word(call, r[2].uw[0] + 0xb68c) = 0xc1a00000; // -20.0f
        r[4] = {};
        if (call.callGuest(8, kPause, 0x1d14e4)) // SetMIniMapStatus
            return;
    mapOff:
        r[2].ud[0] = sx(0xffffffff);
        world().dunLockOn = 0xffffffff;
        world().dunHudFlag3 = 1;
        world().dunHudFlag4 = 1;
        world().dunHudFlag2 = 1;
        world().dunHudFlag = 1;
        pause();
        r[2].ud[0] = 0xa;
        w.btBoxStep = 0xa;
        if (call.callGuest(8, kAutoCam, 0x1d1538))
            return;
        goto out;
    room:
        r[4].ud[0] = 0x12f;
        if (r[16].ud[0] == r[4].ud[0])
        {
            if (call.callGuest(8, 0x225530, 0x1d1554)) // PlayerAllItemCheck
                return;
        allChecked:
            if (r[2].ud[0] != 0)
                r[16].ud[0] = 0x130;
        }
        w.btBigKind = 0;
        if (weaponUser(0x1d1574))
            return;
    kind1:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
            w.btBigKind = 1;
        if (weaponUser(0x1d1594))
            return;
    kind2:
        r[3].ud[0] = 5;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 2;
            w.btBigKind = 2;
        }
        if (weaponUser(0x1d15b8))
            return;
    kind3:
        r[3].ud[0] = 3;
        if (r[2].ud[0] == r[3].ud[0])
            w.btBigKind = 3;
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = sx(0x27e7d0); // the box packs' names, "dun/mainchara/c01d_ex00.chr"...
        r[4].ud[0] = sx(call.sp() + 0x20);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x10};
        sq(call.ram, r[4].uw[0], &r[3]);
        *Ptr<uint64_t>{call.ram, r[4].uw[0] + 0x10} = r[2].ud[0];
        w.btBigItem = r[16].uw[0];
        r[5].ud[0] = sx(0xffffffff);
        row();
        word(call, r[2].uw[0] + 0x8d58) = 0xffffffff;
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6] = r[16];
        if (call.callGuest(8, 0x1b7120, 0x1d1624)) // BtGetItemNamePath
            return;
    named:
        r[2].ud[0] = sx(world().readBuffer);
        r[1].ud[0] = 0x1f00000;
        btCashBuffer(call.ram).base = r[2].uw[0];
        r[2].ud[0] = 0x445c0;
        btCashBuffer(call.ram).size = 0x445c0;
        btCashBuffer(call.ram).used = 0;
        if (call.callGuest(8, 0x13ecc0, 0x1d1650)) // StartReadBG
            return;
    reading:
        if (load(w.btPickupModel, 0x40, 0x1d167c))
            return;
    modelRead:
        if (alloc(0x1d16a0))
            return;
    modelAlloc:
        if (load(w.btPickupImage, 0x80, 0x1d16cc))
            return;
    imageRead:
        if (alloc(0x1d16f0))
            return;
    imageAlloc:
        freePlace();
        w.btPickupPack = r[5].uw[0];
        r[2].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 4}));
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x20));
        r[6].ud[0] = sx(call.sp() + 0xcc);
        if (call.callGuest(8, kLoadFileBG, 0x1d172c))
            return;
    packRead:
        if (alloc(0x1d1750))
            return;
    packAlloc:
        freePlace();
        r[4].ud[0] = 2;
        r[6].ud[0] = sx(call.sp() + 0xcc);
        if (call.callGuest(8, 0x15b760, 0x1d1778)) // SndSPSeLoadBG
            return;
    soundRead:
        if (alloc(0x1d179c))
            return;
    soundAlloc:
        f[14] = 0;
        f[12] = f[14];
        f[13] = f[14];
        r[1].ud[0] = 0x1eb0000;
        r[4].ud[0] = sx(itemOpenBig(call.ram).model);
        if (call.callGuest(8, 0x128dc0, 0x1d17bc)) // CFrame::SetRotation
            return;
    turned:
        pause();
        w.btBoxStep = 0;
        if (call.callGuest(8, kAutoCam, 0x1d17f4))
            return;
    out:
        call.close(0xd0, saves);
    }
    DC_RESUMES(0x1d13f0, 0x1d143c, 0x1d144c, 0x1d146c, 0x1d147c, 0x1d149c, 0x1d14e4, 0x1d1538, 0x1d1554, 0x1d1574,
               0x1d1594, 0x1d15b8, 0x1d1624, 0x1d1650, 0x1d167c, 0x1d16a0, 0x1d16cc, 0x1d16f0, 0x1d172c, 0x1d1750,
               0x1d1778, 0x1d179c, 0x1d17bc, 0x1d17f4);

    // void selectChrUnit(int chara, int weapon): the dungeon's character change: the character's and its weapon's
    // files (BtGetWeaponNamePath3, LoadFile, waiting on the loading screen), the character (LoadChara2), the weapon's
    // attachments, effect and colour, the voices, the active item's icon (LoadFileMenuData, SetTempTexture:
    // btItemIconLoaded set), the active character (dunSelectChara) and its life. It waits: DC_WAITS.
    DC_ROUTINE(0x1d1030, "selectChrUnit__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1d106c: goto L1d106c;
        case 0x1d10b0: goto L1d10b0;
        case 0x1d10b8: goto L1d10b8;
        case 0x1d1100: goto L1d1100;
        case 0x1d1118: goto L1d1118;
        case 0x1d1154: goto L1d1154;
        case 0x1d116c: goto L1d116c;
        case 0x1d1180: goto L1d1180;
        case 0x1d11b4: goto L1d11b4;
        case 0x1d11c8: goto L1d11c8;
        case 0x1d11fc: goto L1d11fc;
        case 0x1d1210: goto L1d1210;
        case 0x1d1218: goto L1d1218;
        case 0x1d1238: goto L1d1238;
        case 0x1d1244: goto L1d1244;
        case 0x1d1258: goto L1d1258;
        case 0x1d1274: goto L1d1274;
        case 0x1d128c: goto L1d128c;
        case 0x1d12a0: goto L1d12a0;
        case 0x1d12a8: goto L1d12a8;
        case 0x1d12bc: goto L1d12bc;
        case 0x1d12d0: goto L1d12d0;
        case 0x1d12f8: goto L1d12f8;
        case 0x1d1300: goto L1d1300;
        case 0x1d1310: goto L1d1310;
        case 0x1d1324: goto L1d1324;
        case 0x1d132c: goto L1d132c;
        case 0x1d133c: goto L1d133c;
        case 0x1d1358: goto L1d1358;
        default: break;
        }
        call.open(0x1a0, saves);
        r[18] = r[4];
        r[16] = r[5];
        r[2].ud[0] = sx(world().dunStatus);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29c518;
        r[6] = r[18];
        if (call.callGuest(8, 0x104698, 0x1d106c)) // printf
            return;
    L1d106c:
        r[3].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = sx(r[3].uw[0] + 0x4);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[3].uw[0])));
        if (r[18].ud[0] == r[3].ud[0])
        {
            if (r[16].ud[0] == 0)
                goto L1d1378;
        }
        byte(call, r[4].uw[0]) = static_cast<uint8_t>(r[18].uw[0]);
        r[17].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = 0x27e7b0;
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[5].ud[0] = sx(world().readBuffer);
        r[6].ud[0] = sx(call.sp() + 0x19c);
        if (call.callGuest(8, 0x13f360, 0x1d10b0)) // LoadFile
            return;
    L1d10b0:
        if (call.callGuest(8, 0x153f70, 0x1d10b8)) // wait_now_loading_vsync
            return;
    L1d10b8:
        r[2].ud[0] = sx(word(call, call.sp() + 0x19c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] >> 2);
        word(call, call.sp() + 0x19c) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x19c));
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(world().readBuffer);
        r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x280000;
        r[2].ud[0] = 0x27e790;
        r[17].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[6].ud[0] = sx(word(call, r[17].uw[0]));
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x1b73b0, 0x1d1100)) // BtGetWeaponNamePath3
            return;
    L1d1100:
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        r[6].ud[0] = sx(r[2].uw[0] + 0x1);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x1b73b0, 0x1d1118)) // BtGetWeaponNamePath3
            return;
    L1d1118:
        r[3].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = 0xaa8;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[18].uw[0], r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[18].uw[0] + r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4340)));
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x450c)));
        r[4].ud[0] = sx(call.sp() + 0xd0);
        r[5].ud[0] = sx(call.sp() + 0x110);
        if (call.callGuest(8, 0x1b73b0, 0x1d1154)) // BtGetWeaponNamePath3
            return;
    L1d1154:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29c530;
        r[6].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x105058, 0x1d116c)) // sprintf
            return;
    L1d116c:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x19c);
        if (call.callGuest(8, 0x13f360, 0x1d1180)) // LoadFile
            return;
    L1d1180:
        r[2].ud[0] = sx(word(call, call.sp() + 0x19c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] >> 2);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[17].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29c530;
        r[6].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x105058, 0x1d11b4)) // sprintf
            return;
    L1d11b4:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5] = r[17];
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1d11c8)) // LoadFile
            return;
    L1d11c8:
        r[2].ud[0] = sx(word(call, call.sp() + 0x19c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] >> 2);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[19].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29c530;
        r[6].ud[0] = sx(call.sp() + 0xd0);
        if (call.callGuest(8, 0x105058, 0x1d11fc)) // sprintf
            return;
    L1d11fc:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5] = r[19];
        r[6] = {};
        if (call.callGuest(8, 0x13f360, 0x1d1210)) // LoadFile
            return;
    L1d1210:
        if (call.callGuest(8, 0x153f70, 0x1d1218)) // wait_now_loading_vsync
            return;
    L1d1218:
        r[4] = r[18];
        r[5] = {};
        r[6].ud[0] = sx(world().readBuffer);
        r[7] = r[16];
        r[8] = r[17];
        r[9] = r[19];
        if (call.callGuest(8, 0x1dba3c0, 0x1d1238)) // LoadChara2
            return;
    L1d1238:
        r[4].ud[0] = sx(world().nowWeaponHave);
        if (call.callGuest(8, 0x225aa0, 0x1d1244)) // SetWeaponAttachStatus
            return;
    L1d1244:
        r[2].ud[0] = sx(world().nowWeaponHave);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(WeaponHave, element, call.ram, r[2].uw[0])));
        r[4] = r[18];
        if (call.callGuest(8, 0x1dba060, 0x1d1258)) // Get_Main_EffectPtr
            return;
    L1d1258:
        r[16] = r[2];
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29c550;
        r[6] = r[16];
        if (call.callGuest(8, 0x105058, 0x1d1274)) // sprintf
            return;
    L1d1274:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29c570;
        r[5] = r[18];
        r[6].ud[0] = sx(call.sp() + 0x150);
        if (call.callGuest(8, 0x104698, 0x1d128c)) // printf
            return;
    L1d128c:
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[5].ud[0] = sx(world().readBuffer);
        r[6].ud[0] = sx(call.sp() + 0x19c);
        if (call.callGuest(8, 0x13f360, 0x1d12a0)) // LoadFile
            return;
    L1d12a0:
        if (call.callGuest(8, 0x153f70, 0x1d12a8)) // wait_now_loading_vsync
            return;
    L1d12a8:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29c580;
        r[5].ud[0] = sx(word(call, call.sp() + 0x19c));
        if (call.callGuest(8, 0x104698, 0x1d12bc)) // printf
            return;
    L1d12bc:
        r[4] = r[16];
        r[5].ud[0] = sx(world().readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x1dba230, 0x1d12d0)) // MainChara_Effect
            return;
    L1d12d0:
        r[3].ud[0] = sx(world().dunPlayerChara);
        r[2].ud[0] = 0x1e60000;
        r[4].ud[0] = 0x1e58f40;
        r[5].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[3].uw[0]));
        r[2].ud[0] = 0x2a0000;
        r[6].ud[0] = 0x29c590;
        r[2].ud[0] = 0x2a0000;
        r[7].ud[0] = 0x29c598;
        if (call.callGuest(8, 0x1d65c0, 0x1d12f8)) // CWeaponEffect::InitSet
            return;
    L1d12f8:
        if (call.callGuest(8, 0x1db9e00, 0x1d1300)) // SetWeaponColor
            return;
    L1d1300:
        r[2].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x15b3f0, 0x1d1310)) // SndVoiceLoad
            return;
    L1d1310:
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29c5a0;
        if (call.callGuest(8, 0x22bb40, 0x1d1324)) // LoadFileMenuData
            return;
    L1d1324:
        if (call.callGuest(8, 0x153f70, 0x1d132c)) // wait_now_loading_vsync
            return;
    L1d132c:
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = 0x28;
        if (call.callGuest(8, 0x1dabff0, 0x1d133c)) // SetTempTexture
            return;
    L1d133c:
        r[2].ud[0] = 1;
        w.btItemIconLoaded = r[2].uw[0];
        r[4].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[4].uw[0])));
        world().dunSelectChara = r[2].uw[0];
        if (call.callGuest(8, 0x1be890, 0x1d1358)) // CUserStatus::CheckLife
            return;
    L1d1358:
        if (r[2].ud[0] == 0)
        {
            r[5].ud[0] = sx(world().dunStatus);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[5].uw[0])));
            r[4].ud[0] = 1;
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            half(call, r[3].uw[0] + 0x12) = static_cast<uint16_t>(r[4].uw[0]);
        }
    L1d1378:
        call.close(0x1a0, saves);
    }
    DC_RESUMES(0x1d1030, 0x1d106c, 0x1d10b0, 0x1d10b8, 0x1d1100, 0x1d1118, 0x1d1154, 0x1d116c, 0x1d1180, 0x1d11b4,
               0x1d11c8, 0x1d11fc, 0x1d1210, 0x1d1218, 0x1d1238, 0x1d1244, 0x1d1258, 0x1d1274, 0x1d128c, 0x1d12a0,
               0x1d12a8, 0x1d12bc, 0x1d12d0, 0x1d12f8, 0x1d1300, 0x1d1310, 0x1d1324, 0x1d132c, 0x1d133c, 0x1d1358);
    DC_WAITS(0x1d1030);

    // void LoadActiveItemIcon(): the active item's icon read (LoadFileMenuData, waiting on the loading screen) and set
    // as the temporary texture 0x28; btItemIconLoaded set. It waits: DC_WAITS.
    DC_ROUTINE(0x1d13a0, "LoadActiveItemIcon__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1d13bc: goto L1d13bc;
        case 0x1d13c4: goto L1d13c4;
        case 0x1d13d4: goto L1d13d4;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(world().readBuffer);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29c5a0;
        if (call.callGuest(8, 0x22bb40, 0x1d13bc)) // LoadFileMenuData
            return;
    L1d13bc:
        if (call.callGuest(8, 0x153f70, 0x1d13c4)) // wait_now_loading_vsync
            return;
    L1d13c4:
        r[5].ud[0] = sx(world().readBuffer);
        r[4].ud[0] = 0x28;
        if (call.callGuest(8, 0x1dabff0, 0x1d13d4)) // SetTempTexture
            return;
    L1d13d4:
        r[3].ud[0] = 1;
        w.btItemIconLoaded = r[3].uw[0];
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1d13a0, 0x1d13bc, 0x1d13c4, 0x1d13d4);
    DC_WAITS(0x1d13a0);

    // void BtSetActiveItemModel(unsigned *): the active items' models loaded (waits for the load).
    DC_ROUTINE(0x1d3ed0, "BtSetActiveItemModel__FPUi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1d3f3c: goto L1d3f3c;
        case 0x1d3f50: goto L1d3f50;
        case 0x1d3f58: goto L1d3f58;
        case 0x1d3f8c: goto L1d3f8c;
        case 0x1d3f94: goto L1d3f94;
        case 0x1d3fc4: goto L1d3fc4;
        case 0x1d3ffc: goto L1d3ffc;
        case 0x1d401c: goto L1d401c;
        case 0x1d3f10: goto L1d3f10;
        default: break;
        }
        call.open(0x120, saves);
        r[16] = r[4];
        r[3].ud[0] = sx(world().dunStatus);
        r[19].ud[0] = sx(r[3].uw[0] + 0x4360);
        r[17] = {};
        goto L1d4044;
    L1d3f10:
        r[3].ud[0] = sx(r[17].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[20].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x2)));
        r[3].ud[0] = sx(0xffffffff);
        if (r[20].ud[0] != r[3].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5].ud[0] = sx(call.sp() + 0xd0);
            r[6] = r[20];
            if (call.callGuest(8, 0x1b7120, 0x1d3f3c)) // BtGetItemNamePath
                return;
        L1d3f3c:
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5] = r[16];
            r[6].ud[0] = sx(call.sp() + 0x118);
            if (call.callGuest(8, 0x13f360, 0x1d3f50)) // LoadFile
                return;
        L1d3f50:
            if (call.callGuest(8, 0x153f70, 0x1d3f58)) // wait_now_loading_vsync
                return;
        L1d3f58:
            r[2].ud[0] = sx(word(call, call.sp() + 0x118));
            r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            r[2].ud[0] = sx(r[2].uw[0] << 6);
            r[2].ud[0] = sx(r[2].uw[0] >> 2);
            word(call, call.sp() + 0x118) = r[2].uw[0];
            r[2].ud[0] = sx(word(call, call.sp() + 0x118));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[5].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[6].ud[0] = sx(call.sp() + 0x11c);
            if (call.callGuest(8, 0x13f360, 0x1d3f8c)) // LoadFile
                return;
        L1d3f8c:
            if (call.callGuest(8, 0x153f70, 0x1d3f94)) // wait_now_loading_vsync
                return;
        L1d3f94:
            r[22].ud[0] = sx(r[17].uw[0] << 2);
            r[2].ud[0] = 0x1ec0000;
            r[2].ud[0] = 0x1ec7888;
            r[21].ud[0] = sx(r[2].uw[0] + r[22].uw[0]);
            r[5].ud[0] = sx(word(call, r[21].uw[0]));
            r[2].ud[0] = sx(0xffffffff);
            if (r[5].ud[0] != r[2].ud[0])
            {
                r[1].ud[0] = 0x1ec0000;
                r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                if (call.callGuest(8, 0x1d4770, 0x1d3fc4)) // CMainItemModel::DeleteModel
                    return;
            L1d3fc4:
                r[2].ud[0] = sx(0xffffffff);
                word(call, r[21].uw[0]) = r[2].uw[0];
            }
            r[18].ud[0] = sx(word(call, call.sp() + 0x11c));
            r[2].ud[0] = sx(word(call, call.sp() + 0x118));
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[23].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            r[5].ud[0] = sx(word(call, r[21].uw[0]));
            r[2].ud[0] = sx(0xffffffff);
            if (r[5].ud[0] != r[2].ud[0])
            {
                r[1].ud[0] = 0x1ec0000;
                r[4].ud[0] = sx(activeItem(call.ram).modelMan);
                if (call.callGuest(8, 0x1d4770, 0x1d3ffc)) // CMainItemModel::DeleteModel
                    return;
            }
        L1d3ffc:
            r[1].ud[0] = 0x1ec0000;
            r[4].ud[0] = sx(activeItem(call.ram).modelMan);
            r[5] = r[20];
            r[6] = r[16];
            r[7] = r[23];
            r[8] = r[18];
            if (call.callGuest(8, 0x1d45e0, 0x1d401c)) // CMainItemModel::SetCashModel
                return;
        L1d401c:
            word(call, r[21].uw[0]) = r[2].uw[0];
            r[3].ud[0] = 0x1ec0000;
            r[3].ud[0] = 0x1ec7898;
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            word(call, r[3].uw[0]) = 0;
            r[3].ud[0] = 0x1ec0000;
            r[3].ud[0] = 0x1ec7878;
            r[3].ud[0] = sx(r[3].uw[0] + r[22].uw[0]);
            word(call, r[3].uw[0]) = r[20].uw[0];
        }
        r[17].ud[0] = sx(r[17].uw[0] + 0x1);
    L1d4044:
        r[3].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d3f10))
                return;
            goto L1d3f10;
        }
        call.close(0x120, saves);
    }
    DC_RESUMES(0x1d3ed0, 0x1d3f3c, 0x1d3f50, 0x1d3f58, 0x1d3f8c, 0x1d3f94, 0x1d3fc4, 0x1d3ffc, 0x1d401c, 0x1d3f10);
    DC_WAITS(0x1d3ed0);

    // int checkItemUsed(int): whether an item can be used on the active character now.
    DC_ROUTINE(0x1d5580, "checkItemUsed__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[8].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CDngStatusData, chara, call.ram, r[8].uw[0])));
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
        f[1] = word(call, r[3].uw[0] + 0x4304);
        f[2] = word(call, r[3].uw[0] + 0x42ec);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[8].uw[0]);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x12)));
        r[7].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
        r[5].ud[0] = sx(word(call, r[3].uw[0] + 0x42c8));
        r[2].ud[0] = 1;
        r[8].ud[0] = sx(r[8].uw[0] + 0x4360);
        r[3].ud[0] = sx(r[4].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[8].uw[0]);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] + 0x2)));
        r[3].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = 0xaa;
            if (r[4].ud[0] == r[3].ud[0])
                goto L1d56c4;
            r[3].ud[0] = 0x9b;
            if (r[4].ud[0] == r[3].ud[0])
                goto L1d56c4;
            r[3].ud[0] = 0x95;
            if (r[4].ud[0] == r[3].ud[0])
                goto L1d56c4;
            r[3].ud[0] = 0x94;
            if (r[4].ud[0] == r[3].ud[0])
                goto L1d56c4;
            r[3].ud[0] = 0x9a;
            if (r[4].ud[0] == r[3].ud[0])
                goto L1d56ac;
            r[3].ud[0] = 0x99;
            if (r[4].ud[0] == r[3].ud[0])
                goto L1d5694;
            r[3].ud[0] = 0x97;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 0x93;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 0x92;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 0x91;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            goto L1d56e4;
                        }
                    }
                }
                f[0] = gpWord(call, -0x7ae4);
                f[0] = bozo::fadd(call.ctx, f[0], f[1]);
                {
                    const bool c = bozo::ps2f::lt(f[0], f[2]);
                    call.leaveCondition(c);
                    if (c)
                        goto L1d56e4;
                }
                r[2] = {};
                goto L1d56e4;
            }
            r[3].ud[0] = r[5].ud[0] & 0x10;
            if (r[3].ud[0] == 0)
            {
                r[2] = {};
                goto L1d56e4;
            L1d5694:
                r[3].ud[0] = r[5].ud[0] & 0x40;
                if (r[3].ud[0] == 0)
                {
                    r[2] = {};
                    goto L1d56e4;
                L1d56ac:
                    r[3].ud[0] = r[5].ud[0] & 0x74;
                    if (r[3].ud[0] == 0)
                    {
                        r[2] = {};
                        goto L1d56e4;
                    L1d56c4:
                        r[4].ud[0] = r[6].ud[0] << 48;
                        r[4].ud[0] = static_cast<uint64_t>(sd(r[4].ud[0]) >> 48);
                        r[3].ud[0] = r[7].ud[0] << 48;
                        r[3].ud[0] = static_cast<uint64_t>(sd(r[3].ud[0]) >> 48);
                        r[3].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                        if (r[3].ud[0] == 0)
                        {
                            r[2] = {};
                        }
                    }
                }
            }
        }
    L1d56e4:
        return;
    }

    // void usedActiveItem(CUserStatus *, int): an active item used: its life, water or ailment cure.
    DC_ROUTINE(0x1d56f0, "usedActiveItem__FP11CUserStatusi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d573c: goto L1d573c;
        case 0x1d5758: goto L1d5758;
        case 0x1d57d0: goto L1d57d0;
        case 0x1d5814: goto L1d5814;
        case 0x1d584c: goto L1d584c;
        case 0x1d5860: goto L1d5860;
        default: break;
        }
        call.open(0x70, saves);
        r[21] = r[4];
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CUserStatus, nowChara, call.ram, r[4].uw[0])));
        r[3].ud[0] = 0xaa;
        if (r[5].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x42c80000;
            f[12] = r[2].uw[0];
            r[5] = r[17];
            r[6].ud[0] = 0xc8;
            if (call.callGuest(8, 0x1be710, 0x1d573c)) // CUserStatus::AddNowLife
                return;
        L1d573c:
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CUserStatus, nowChara, call.ram, r[21].uw[0])));
            r[2].ud[0] = 0x40a00000;
            f[12] = r[2].uw[0];
            r[4] = r[21];
            r[6].ud[0] = sx(0xffffffec);
            if (call.callGuest(8, 0x1be510, 0x1d5758)) // CUserStatus::AddDrink
                return;
        L1d5758:
        }
        else
        {
            r[5].ud[0] = sx(r[5].uw[0] - 0x51);
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
            r[18].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = 0x280000;
            r[3].ud[0] = 0x27d0a8;
            r[20].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
            r[3].ud[0] = r[3].ud[0] & 0x4;
            if (r[3].ud[0] != 0)
            {
                r[16] = {};
                r[3].ud[0] = 0x280000;
                r[3].ud[0] = 0x27d0a4;
                r[19].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                r[3].ud[0] = sx(word(call, r[19].uw[0]));
                r[3].ud[0] = r[3].ud[0] & 0x40;
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = 0x280000;
                    r[2].ud[0] = 0x27d0aa;
                    r[2].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                    r[2].ud[0] = 0x42c80000;
                    f[12] = r[2].uw[0];
                    r[5] = r[17];
                    if (call.callGuest(8, 0x1be710, 0x1d57d0)) // CUserStatus::AddNowLife
                        return;
                L1d57d0:
                    r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                }
                r[3].ud[0] = sx(word(call, r[19].uw[0]));
                r[3].ud[0] = r[3].ud[0] & 0x80;
                if (r[3].ud[0] != 0)
                {
                    r[2].ud[0] = 0x280000;
                    r[2].ud[0] = 0x27d0aa;
                    r[3].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                    r[2].ud[0] = sx(r[16].uw[0] << 1);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[6].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
                    r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(CUserStatus, nowChara, call.ram, r[21].uw[0])));
                    r[2].ud[0] = 0x40a00000;
                    f[12] = r[2].uw[0];
                    r[4] = r[21];
                    if (call.callGuest(8, 0x1be510, 0x1d5814)) // CUserStatus::AddDrink
                        return;
                }
            }
        L1d5814:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[20].uw[0])));
            r[3].ud[0] = r[3].ud[0] & 0x1;
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = 0x280000;
                r[3].ud[0] = 0x27d0a4;
                r[16].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
                r[3].ud[0] = sx(word(call, r[16].uw[0]));
                r[3].ud[0] = r[3].ud[0] & 0x1000;
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = 8;
                    if (call.callGuest(8, 0x1b1bb0, 0x1d584c)) // BtSetStatusErr
                        return;
                L1d584c:
                    r[4].ud[0] = 0x6f;
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1d5860)) // SndSePlay
                        return;
                }
            L1d5860:
                r[4].ud[0] = sx(word(call, r[16].uw[0]));
                r[3].ud[0] = 0x20000;
                r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = sx(world().dunStatus);
                    r[3].ud[0] = sx(r[17].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[4].ud[0] = sx(r[3].uw[0] + 0x42c8);
                    r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x42c8));
                    r[3].ud[0] = r[3].ud[0] & 0x40;
                    if (r[3].ud[0] != 0)
                    {
                        word(call, r[4].uw[0]) = 0;
                    }
                }
                r[3].ud[0] = sx(word(call, r[16].uw[0]));
                r[3].ud[0] = r[3].ud[0] & 0x8000;
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = sx(world().dunStatus);
                    r[3].ud[0] = sx(r[17].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[4].ud[0] = sx(r[3].uw[0] + 0x42c8);
                    r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x42c8));
                    r[3].ud[0] = r[3].ud[0] & 0x10;
                    if (r[3].ud[0] != 0)
                    {
                        word(call, r[4].uw[0]) = 0;
                    }
                }
                r[4].ud[0] = sx(word(call, r[16].uw[0]));
                r[3].ud[0] = 0x30000;
                r[3].ud[0] = r[3].ud[0] | 0xc000;
                r[3].ud[0] = r[4].ud[0] & r[3].ud[0];
                if (r[3].ud[0] != 0)
                {
                    r[4].ud[0] = sx(world().dunStatus);
                    r[3].ud[0] = sx(r[17].uw[0] << 2);
                    r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                    r[5].ud[0] = sx(r[3].uw[0] + 0x42c8);
                    r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x42c8));
                    if (r[4].ud[0] != 0)
                        goto L1d590c;
                    r[3].ud[0] = 8;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                    L1d590c:
                        word(call, r[5].uw[0]) = 0;
                    }
                }
            }
        }
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1d56f0, 0x1d573c, 0x1d5758, 0x1d57d0, 0x1d5814, 0x1d584c, 0x1d5860);

    // GetWeaponData(int): it calls GetItemTypeInfo.
    DC_ROUTINE(0x1d0f50, "GetWeaponData__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1d0f64: goto L1d0f64;
        default: break;
        }
        call.open(0x20, saves);
        r[5].ud[0] = sx(call.sp() + 0x1c);
        if (call.callGuest(8, 0x1d0e30, 0x1d0f64)) // GetItemTypeInfo
            return;
    L1d0f64:
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.sp() + 0x1c)));
        r[3].ud[0] = 2;
        if (r[4].ud[0] == r[3].ud[0])
        {
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = sx(r[2].uw[0] << 3);
                r[3].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 1);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = 0x280000;
                r[2].ud[0] = 0x27a6c0;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                goto L1d0fac;
            }
        }
        r[2] = {};
    L1d0fac:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1d0f50, 0x1d0f64);

    // GetCommonItemDataMsg(int): it calls GetCommonItemInfo.
    DC_ROUTINE(0x1d0fc0, "GetCommonItemDataMsg__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d0fd8: goto L1d0fd8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = {};
        if (call.callGuest(8, 0x1d0dd0, 0x1d0fd8)) // GetCommonItemInfo
            return;
    L1d0fd8:
        if (r[2].ud[0] != 0)
        {
            r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
        }
        r[2] = r[16];
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1d0fc0, 0x1d0fd8);

    // GetCommonItemDataSystemMsg(int): it calls GetCommonItemDataMsg.
    DC_ROUTINE(0x1d1000, "GetCommonItemDataSystemMsg__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1d1010: goto L1d1010;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1d0fc0, 0x1d1010)) // GetCommonItemDataMsg
            return;
    L1d1010:
        r[2].ud[0] = sx(r[2].uw[0] + 0x64);
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1d1000, 0x1d1010);

    // ParabolicInitialVector(float *, float *, float *, float, float): a leaf (no calls).
    DC_ROUTINE(0x1d4080, "ParabolicInitialVector__FPfPfPfff", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        f[1] = word(call, r[6].uw[0]);
        f[0] = word(call, r[5].uw[0]);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[13]);
        word(call, r[4].uw[0]) = f[0];
        f[1] = word(call, r[6].uw[0] + 0x4);
        f[0] = word(call, r[5].uw[0] + 0x4);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        r[3].ud[0] = 0x40000000;
        f[2] = r[3].uw[0];
        call.ctx->facc = bozo::fmul(call.ctx, f[2], f[0]);
        f[0] = bozo::fmul(call.ctx, f[12], f[13]);
        f[1] = bozo::fmsub(call.ctx, call.ctx->facc, f[13], f[0]);
        f[0] = bozo::fmul(call.ctx, f[2], f[13]);
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        word(call, r[4].uw[0] + 0x4) = f[0];
        f[1] = word(call, r[6].uw[0] + 0x8);
        f[0] = word(call, r[5].uw[0] + 0x8);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[13]);
        word(call, r[4].uw[0] + 0x8) = f[0];
        r[3].ud[0] = 0x3f800000;
        word(call, r[4].uw[0] + 0xc) = r[3].uw[0];
        r[3].ud[0] = 0xffffffffbf800000ull;
        f[1] = r[3].uw[0];
        f[0] = word(call, r[4].uw[0] + 0x4);
        f[0] = bozo::fmul(call.ctx, f[0], f[1]);
        word(call, r[4].uw[0] + 0x4) = f[0];
        return;
    }

    // CMainItemModel::Initialize(): it calls CFrame::SetPosition, CFrame::SetRotation.
    DC_ROUTINE(0x1d5340, "Initialize__14CMainItemModelFv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1d5364: goto L1d5364;
        case 0x1d53dc: goto L1d53dc;
        case 0x1d53f8: goto L1d53f8;
        case 0x1d5394: goto L1d5394;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[4] = {};
        goto L1d537c;
    L1d5364:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[17].uw[0] + r[3].uw[0]);
        word(call, r[3].uw[0]) = 0;
        word(call, r[3].uw[0] + 0x30) = 0;
        word(call, r[3].uw[0] + 0x27d0) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1d537c:
        r[3].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d5364))
                return;
            goto L1d5364;
        }
        r[16] = {};
        goto L1d53fc;
    L1d5394:
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0] + 0x48) = r[3].uw[0];
        f[12] = 0;
        f[14] = f[12];
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[18].ud[0] = sx(r[2].uw[0] + 0xd0);
        f[13] = f[12];
        r[4] = r[18];
        if (call.callGuest(8, 0x127e80, 0x1d53dc)) // CFrame::SetPosition
            return;
    L1d53dc:
        f[13] = 0;
        f[14] = f[13];
        r[4] = r[18];
        f[12] = gpWord(call, -0x7f50);
        if (call.callGuest(8, 0x128dc0, 0x1d53f8)) // CFrame::SetRotation
            return;
    L1d53f8:
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L1d53fc:
        r[3].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1d5394))
                return;
            goto L1d5394;
        }
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1d5340, 0x1d5364, 0x1d53dc, 0x1d53f8, 0x1d5394);

    // CActiveItemPack::CheckStatusType(): a leaf (no calls).
    DC_ROUTINE(0x1d5430, "CheckStatusType__15CActiveItemPackFv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(CActiveItemPack, selectedSlot, call.ram, r[4].uw[0]));
        if (sd(r[2].ud[0]) <= 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x4));
            r[2].ud[0] = sx(0xffffffff);
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L1d556c;
            }
            r[3].ud[0] = 0xaa;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 0x9b;
                if (r[4].ud[0] != r[3].ud[0])
                {
                    r[3].ud[0] = 0x9a;
                    if (r[4].ud[0] != r[3].ud[0])
                    {
                        r[3].ud[0] = 0x99;
                        if (r[4].ud[0] != r[3].ud[0])
                        {
                            r[3].ud[0] = 0x95;
                            if (r[4].ud[0] != r[3].ud[0])
                            {
                                r[3].ud[0] = 0x94;
                                if (r[4].ud[0] != r[3].ud[0])
                                {
                                    r[3].ud[0] = 0x97;
                                    if (r[4].ud[0] != r[3].ud[0])
                                    {
                                        r[3].ud[0] = 0x96;
                                        if (r[4].ud[0] != r[3].ud[0])
                                        {
                                            r[3].ud[0] = 0x93;
                                            if (r[4].ud[0] != r[3].ud[0])
                                            {
                                                r[3].ud[0] = 0x92;
                                                if (r[4].ud[0] != r[3].ud[0])
                                                {
                                                    r[3].ud[0] = 0x91;
                                                    if (r[4].ud[0] != r[3].ud[0])
                                                    {
                                                        goto L1d5508;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    r[2].ud[0] = 2;
                                    goto L1d5508;
                                }
                            }
                        }
                    }
                }
            }
            r[2].ud[0] = 4;
        L1d5508:
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] != r[3].ud[0])
            {
                goto L1d556c;
            }
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x280000;
            r[2].ud[0] = 0x27ca54;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
            r[2].ud[0] = r[2].ud[0] & 0x2;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 1;
                goto L1d556c;
            }
            r[2].ud[0] = 0xeb;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 3;
                goto L1d556c;
            }
            r[2] = {};
        }
    L1d556c:
        return;
    }
}
