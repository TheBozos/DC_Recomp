// The battle's system event script (BtSystemScriptLoad, BtSystemScriptRun): the dungeon's script file loaded into the
// battle allocator (CDataAlloc2<1> at 0x1F06870, emptied first) and run as an event script. Where it was loaded (the
// allocator's base) left guest RAM for the native world (world.h: btSystemScript); these two are its only readers
// and writers.
// BtSystemScriptAfter resets the battle's state after it (the follow camera set behind the player or where the camera
// was); BtSetMapJumpFloor sets the dungeon floor (world.h: dungeonFloor; also initialize_data, _GET_DUNGEON_FLOOR).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/world.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        constexpr uint32_t kAllocator = 0x1f06870; // CDataAlloc2<1>: its base at +0, its used quadwords at +8

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void BtSystemScriptLoad(int n): the script file named from n + 1 (sprintf into sp + 0x10) loaded at the empty
    // allocator's base (LoadFile, its size at sp + 0x3C, waiting for the load), that space taken (its size in
    // quadwords + 1), and set as an event script (EdSetEventScript(script, 0, allocator)), then the system's events
    // added (AddSystemEventScript).
    DC_ROUTINE(0x1bb260, "BtSystemScriptLoad__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bb280: goto named;
        case 0x1bb2b8: goto loading;
        case 0x1bb2c0: goto loaded;
        case 0x1bb2dc: goto taken;
        case 0x1bb2f4: goto set;
        case 0x1bb2fc: goto out;
        default: break;
        }
        call.open(0x40, saves);
        r[6].ud[0] = sx(r[4].uw[0] + 1);
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29bcb0); // the file name's format
        if (call.callGuest(8, 0x105058, 0x1bb280)) // sprintf
            return;
    named:
        r[1].ud[0] = 0x1f00000;
        word(call, kAllocator + 8) = 0;
        r[2].ud[0] = sx(word(call, kAllocator + 8));
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(word(call, kAllocator));
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        w.btSystemScript = r[2].uw[0];
        r[5].ud[0] = sx(w.btSystemScript);
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[6].ud[0] = sx(call.sp() + 0x3c);
        if (call.callGuest(8, 0x13f360, 0x1bb2b8)) // LoadFile
            return;
    loading:
        if (call.callGuest(8, 0x153f70, 0x1bb2c0)) // wait_now_loading_vsync
            return;
    loaded:
        r[2].ud[0] = sx(word(call, call.sp() + 0x3c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[5].ud[0] = sx(r[2].uw[0] + 1);
        r[2].ud[0] = 0x1f00000;
        r[4].ud[0] = sx(kAllocator);
        if (call.callGuest(8, 0x1278a0, 0x1bb2dc)) // CDataAlloc2<1>::Alloc
            return;
    taken:
        r[4].ud[0] = sx(w.btSystemScript);
        r[5] = r[0];
        r[2].ud[0] = 0x1f00000;
        r[6].ud[0] = sx(kAllocator);
        if (call.callGuest(8, 0x196cf0, 0x1bb2f4)) // EdSetEventScript
            return;
    set:
        if (call.callGuest(8, 0x1bd800, 0x1bb2fc)) // AddSystemEventScript
            return;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1bb260, 0x1bb280, 0x1bb2b8, 0x1bb2c0, 0x1bb2dc, 0x1bb2f4, 0x1bb2fc);
    DC_WAITS(0x1bb260);

    // void BtSystemScriptRun(int event, CDataAlloc2<1> *alloc): the loaded script's event run (EdEventInit(event,
    // alloc, script)).
    DC_ROUTINE(0x1bb8f0, "BtSystemScriptRun__FiP14CDataAlloc2<1>", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x1bb904)
            goto out;
        call.open(0x10, saves);
        r[6].ud[0] = sx(world().btSystemScript);
        if (call.callGuest(8, 0x1973b0, 0x1bb904)) // EdEventInit
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bb8f0, 0x1bb904);

    // void BtSetMapJumpFloor(int floor): the dungeon floor.
    DC_ROUTINE(0x1bb920, "BtSetMapJumpFloor__Fi", leaf, none)
    {
        world().dungeonFloor = static_cast<int32_t>(call.arg(0));
    }

    // void BtSystemScriptAfter(): the battle's state after its script: dunEventMode and btScriptActive 0, 0x1D56770 -1,
    // the mini map's status 1 (SetMIniMapStatus), 0x1EA2980..88 (-1.0f, 0, 0), the action's state (0x1DC448C 0,
    // 0x1DC4484/88 -1, 0x1DC4480, 0x1DC44D4/D8 1), 0x1D3D230/34 1, the events cleared (EdEventAllClear), the save
    // data's word +0x8B0C 0, the dungeon floor none; then with the jump's kind (0x1D3D214) positive: the follow camera
    // (0x1DC45E0) turned at once to the character's angle (its Y plus 0x1D3D218, less 2 pi past pi) and set behind the
    // default position (0x1EA1D30, 16 - 3 up), a step back; negative: the camera (0x1DC48E0)'s position and reference
    // taken, the follow camera put there (off, SetPos, SetRef, two steps, on), its height (pos.y - ref.y), its follow
    // point the reference, its angle atan2(pos.x - ref.x, pos.z - ref.z), two steps; dunCamera the follow camera.
    DC_ROUTINE(0x1bb5e0, "BtSystemScriptAfter__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kFollow = 0x1dc45e0, kCamera = 0x1dc48e0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto follow = [&](uint32_t callee, uint32_t site) {
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = sx(kFollow);
            return call.callGuest(8, callee, site);
        };
        const auto step = [&](int32_t n, uint32_t site) {
            r[2].ud[0] = 0x1dc0000;
            r[4].ud[0] = sx(kFollow);
            r[5].ud[0] = sx(static_cast<uint32_t>(n));
            return call.callGuest(8, 0x1247d0, site); // CCameraFollow::Step
        };
        switch (call.from)
        {
        case 0x1bb610: goto status;
        case 0x1bb67c: goto cleared;
        case 0x1bb6b8: goto defaultCopied;
        case 0x1bb6cc: goto rotation;
        case 0x1bb708: goto angled;
        case 0x1bb740: goto followSet;
        case 0x1bb754: goto stepped;
        case 0x1bb778: goto posGot;
        case 0x1bb78c: goto refGot;
        case 0x1bb79c: goto off;
        case 0x1bb7b0: goto posSet;
        case 0x1bb7c4: goto refSet;
        case 0x1bb7d8: goto step1;
        case 0x1bb7ec: goto step2;
        case 0x1bb7fc: goto on;
        case 0x1bb81c: goto height;
        case 0x1bb83c: goto followPoint;
        case 0x1bb850: goto dx;
        case 0x1bb868: goto dz;
        case 0x1bb878: goto atan;
        case 0x1bb884: goto single;
        case 0x1bb898: goto angledBack;
        case 0x1bb8ac: goto step3;
        case 0x1bb8c0: goto done;
        default: break;
        }
        call.open(0x50, saves);
        world().dunEventMode = 0;
        world().btScriptActive = 0;
        r[2].ud[0] = ~0ull;
        r[1].ud[0] = 0x1d50000;
        word(call, 0x1d56770) = 0xffffffff;
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x1dc12c0, 0x1bb610)) // SetMIniMapStatus
            return;
    status:
        r[1].ud[0] = 0x1ea0000;
        word(call, 0x1ea2988) = 0;
        word(call, 0x1ea2984) = 0;
        r[2].ud[0] = 0xffffffffbf800000ull;
        word(call, 0x1ea2980) = 0xbf800000; // -1.0f
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = 0;
        r[2].ud[0] = ~0ull;
        word(call, 0x1dc4484) = 0xffffffff;
        word(call, 0x1dc4488) = 0xffffffff;
        r[2].ud[0] = 1;
        word(call, 0x1dc4480) = 1;
        word(call, 0x1dc44d8) = 1;
        word(call, 0x1dc44d4) = 1;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d234) = 1;
        word(call, 0x1d3d230) = 1;
        if (call.callGuest(8, 0x197810, 0x1bb67c)) // EdEventAllClear
            return;
    cleared:
        r[3].ud[0] = sx(world().dunStatus);
        r[1].ud[0] = sx(r[3].uw[0] + 0x10000);
        word(call, r[1].uw[0] + 0xffff8b0cu) = 0;
        r[3].ud[0] = ~0ull;
        world().dungeonFloor = -1;
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(word(call, 0x1d3d214));
        if (static_cast<int64_t>(r[3].ud[0]) <= 0)
            goto stepped;
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = sx(0x1ea1d30);
        if (call.callGuest(8, 0x121830, 0x1bb6b8)) // sceVu0CopyVector
            return;
    defaultCopied:
        r[2].ud[0] = 0x1ea0000;
        r[4].ud[0] = sx(0x1ea1d20);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x156ef0, 0x1bb6cc)) // CObject::GetRotation
            return;
    rotation:
    {
        f[1] = local(0x44);
        r[1].ud[0] = 0x1d40000;
        f[0] = word(call, 0x1d3d218);
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        f[0] = gpWord(call, -0x7bbc);
        const bool le = bozo::ps2f::le(f[12], f[0]);
        call.leaveCondition(le);
        if (!le)
        {
            f[0] = gpWord(call, -0x7ad0);
            f[12] = bozo::fsub(call.ctx, f[12], f[0]);
        }
    }
        if (follow(0x124b30, 0x1bb708)) // CCameraFollow::SetAngleSoon
            return;
    angled:
        r[2].ud[0] = 0x41800000;
        f[1] = 0x41800000; // 16.0f
        f[0] = local(0x34);
        f[1] = bozo::fadd(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x40400000;
        f[0] = 0x40400000; // 3.0f
        f[13] = bozo::fsub(call.ctx, f[1], f[0]);
        f[12] = local(0x30);
        f[14] = local(0x38);
        if (follow(0x124ae0, 0x1bb740)) // CCameraFollow::SetFollow
            return;
    followSet:
        if (step(-1, 0x1bb754))
            return;
    stepped:
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(word(call, 0x1d3d214));
        if (static_cast<int64_t>(r[3].ud[0]) >= 0)
            goto done;
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(kCamera);
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x124670, 0x1bb778)) // CCamera::GetPos
            return;
    posGot:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = sx(kCamera);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x1246a0, 0x1bb78c)) // CCamera::GetRef
            return;
    refGot:
        if (follow(0x124b10, 0x1bb79c)) // CCameraFollow::FollowOff
            return;
    off:
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (follow(0x124290, 0x1bb7b0)) // CCamera::SetPos
            return;
    posSet:
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (follow(0x124310, 0x1bb7c4)) // CCamera::SetRef
            return;
    refSet:
        if (step(-1, 0x1bb7d8))
            return;
    step1:
        if (step(1, 0x1bb7ec))
            return;
    step2:
        if (follow(0x124b00, 0x1bb7fc)) // CCameraFollow::FollowOn
            return;
    on:
        f[1] = local(0x34);
        r[16].ud[0] = sx(call.sp() + 0x44);
        f[0] = word(call, r[16].uw[0]);
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (follow(0x124bb0, 0x1bb81c)) // CCameraFollow::SetHeight
            return;
    height:
        r[17].ud[0] = sx(call.sp() + 0x48);
        f[12] = local(0x40);
        f[13] = word(call, r[16].uw[0]);
        f[14] = word(call, r[17].uw[0]);
        if (follow(0x124ae0, 0x1bb83c))
            return;
    followPoint:
        f[1] = local(0x30);
        f[0] = local(0x40);
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x111240, 0x1bb850)) // fptodp
            return;
    dx:
        r[16] = r[2];
        f[1] = local(0x38);
        f[0] = word(call, r[17].uw[0]);
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x111240, 0x1bb868))
            return;
    dz:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x11da18, 0x1bb878)) // atan2 (soft double)
            return;
    atan:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1bb884)) // dptofp
            return;
    single:
        f[12] = f[0];
        if (follow(0x124b30, 0x1bb898))
            return;
    angledBack:
        if (step(-1, 0x1bb8ac))
            return;
    step3:
        if (step(1, 0x1bb8c0))
            return;
    done:
        r[3].ud[0] = sx(kFollow);
        world().dunCamera = kFollow;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1bb5e0, 0x1bb610, 0x1bb67c, 0x1bb6b8, 0x1bb6cc, 0x1bb708, 0x1bb740, 0x1bb754, 0x1bb778, 0x1bb78c,
               0x1bb79c, 0x1bb7b0, 0x1bb7c4, 0x1bb7d8, 0x1bb7ec, 0x1bb7fc, 0x1bb81c, 0x1bb83c, 0x1bb850, 0x1bb868,
               0x1bb878, 0x1bb884, 0x1bb898, 0x1bb8ac, 0x1bb8c0);

    // int _GET_RUBY_ELEMENT(RS_STACKDATA *, int): the script gets Ruby's element this floor (dunRubyElement).
DC_ROUTINE(0x1bd010, "_GET_RUBY_ELEMENT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bd024: goto L1bd024;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(w.dunRubyElement);
        if (call.callGuest(8, 0x1bb9c0, 0x1bd024)) // SetStack
            return;
    L1bd024:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bd010, 0x1bd024);

    // void BtSystemScriptInit(): the floor's battle script started (btScriptActive 1, dunEventMode 1), the camera's
    // place kept, the events and the script's state cleared.
    DC_ROUTINE(0x1bb310, "BtSystemScriptInit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bb334: goto L1bb334;
        case 0x1bb344: goto L1bb344;
        case 0x1bb354: goto L1bb354;
        case 0x1bb368: goto L1bb368;
        case 0x1bb37c: goto L1bb37c;
        case 0x1bb390: goto L1bb390;
        case 0x1bb3a8: goto L1bb3a8;
        case 0x1bb3f0: goto L1bb3f0;
        case 0x1bb46c: goto L1bb46c;
        case 0x1bb4bc: goto L1bb4bc;
        case 0x1bb524: goto L1bb524;
        case 0x1bb53c: goto L1bb53c;
        default: break;
        }
        call.open(0x30, saves);
        r[2].ud[0] = 1;
        world().dunEventMode = r[2].uw[0];
        w.btScriptActive = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCamera);
        r[5].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x124670, 0x1bb334)) // CCamera::GetPos
            return;
    L1bb334:
        r[4].ud[0] = sx(world().dunCamera);
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x1246a0, 0x1bb344)) // CCamera::GetRef
            return;
    L1bb344:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc48e0;
        if (call.callGuest(8, 0x124b10, 0x1bb354)) // CCamera::FollowOff
            return;
    L1bb354:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc48e0;
        r[5].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x124290, 0x1bb368)) // CCamera::SetPos
            return;
    L1bb368:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc48e0;
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x124310, 0x1bb37c)) // CCamera::SetRef
            return;
    L1bb37c:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc48e0;
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1247d0, 0x1bb390)) // CCameraFollow::Step
            return;
    L1bb390:
        r[2].ud[0] = 0x1dc0000;
        r[2].ud[0] = 0x1dc48e0;
        world().dunCamera = r[2].uw[0];
        r[4].ud[0] = sx(world().dunCamera);
        if (call.callGuest(8, 0x124b10, 0x1bb3a8)) // CCamera::FollowOff
            return;
    L1bb3a8:
        r[3].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x74f4) = r[2].uw[0];
        r[2].ud[0] = 0xffffffffbf800000ull;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d20c) = r[2].uw[0];
        r[2].ud[0] = sx(world().dunCamera);
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d210) = r[2].uw[0];
        r[2].ud[0] = 0x1ea0000;
        r[2].ud[0] = 0x1ea1d20;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d21c) = r[2].uw[0];
        r[4] = {};
        goto L1bb418;
    L1bb3f0:
        r[2].ud[0] = sx(r[4].uw[0] << 5);
        r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = 0x1eb0000;
        r[2].ud[0] = 0x1ea851c;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1bb418:
        r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1bb3f0))
                return;
            goto L1bb3f0;
        }
        r[2].ud[0] = 0x1eb0000;
        r[2].ud[0] = 0x1ea8460;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d228) = r[2].uw[0];
        r[2].ud[0] = 0x20;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d3c4) = r[2].uw[0];
        r[2].ud[0] = 0x11;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d240) = r[2].uw[0];
        r[2].ud[0] = 6;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d3c8) = r[2].uw[0];
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d3cc) = 0;
        r[4] = {};
        goto L1bb484;
    L1bb46c:
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = 0x1d3d3d0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1bb484:
        r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1bb46c))
                return;
            goto L1bb46c;
        }
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ebab60;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d3d4) = r[2].uw[0];
        r[2].ud[0] = 0x1ec0000;
        r[2].ud[0] = 0x1ebc320;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d3d8) = r[2].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x1bb4bc)) // CSaveData::GetConfigData
            return;
    L1bb4bc:
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x10));
        if (r[3].ud[0] == 0)
            goto L1bb4d4;
        f[0] = gpWord(call, -0x7f60);
        goto L1bb4dc;
    L1bb4d4:
        f[0] = gpWord(call, -0x7f84);
    L1bb4dc:
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(word(call, 0x1d3d3d4));
        word(call, r[3].uw[0] + 0xa4) = f[0];
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(word(call, 0x1d3d3d8));
        word(call, r[3].uw[0] + 0xa4) = f[0];
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(word(call, 0x1d3d3d4));
        word(call, r[3].uw[0] + 0xa8) = f[0];
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(word(call, 0x1d3d3d8));
        word(call, r[3].uw[0] + 0xa8) = f[0];
        r[1].ud[0] = 0x1d50000;
        r[3].ud[0] = sx(word(call, 0x1d567d0));
        if (r[3].ud[0] == 0)
            goto L1bb524;
        if (call.callGuest(8, 0x1896d0, 0x1bb524)) // EdFadeInit
            return;
    L1bb524:
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1d50000;
        word(call, 0x1d567d0) = r[3].uw[0];
        r[4] = {};
        goto L1bb56c;
    L1bb53c:
        r[3].ud[0] = sx(r[4].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d56800;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[3].ud[0] = 0x1d50000;
        r[3].ud[0] = 0x1d56804;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[4].ud[0] = sx(r[4].uw[0] + 0x1);
    L1bb56c:
        r[3].ud[0] = sd(r[4].ud[0]) < 32 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1bb53c))
                return;
            goto L1bb53c;
        }
        r[1].ud[0] = 0x1d50000;
        word(call, 0x1d56778) = 0;
        r[1].ud[0] = 0x1d50000;
        word(call, 0x1d567cc) = 0;
        r[1].ud[0] = 0x1d50000;
        word(call, 0x1d567f0) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc448c) = 0;
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4484) = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4488) = r[3].uw[0];
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4494) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4490) = 0;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc44a8) = 0;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1bb310, 0x1bb334, 0x1bb344, 0x1bb354, 0x1bb368, 0x1bb37c, 0x1bb390, 0x1bb3a8, 0x1bb3f0, 0x1bb46c,
               0x1bb4bc, 0x1bb524, 0x1bb53c);

    // int _BOM_SET(RS_STACKDATA *, int): the script's bomb set (on the floor's collision data).
    DC_ROUTINE(0x1bd270, "_BOM_SET__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bd2a8: goto L1bd2a8;
        case 0x1bd300: goto L1bd300;
        case 0x1bd324: goto L1bd324;
        case 0x1bd348: goto L1bd348;
        default: break;
        }
        call.open(0x60, saves);
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26b300;
        r[3].ud[0] = sx(call.sp() + 0x40);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1bd2a8)) // sceVu0CopyVector
            return;
    L1bd2a8:
        f[1] = word(call, call.sp() + 0x34);
        r[2].ud[0] = 0x41800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x34) = f[0];
        f[1] = word(call, call.sp() + 0x38);
        r[2].ud[0] = 0x40400000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x38) = f[0];
        r[3].ud[0] = sx(w.dunNumber);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[6].ud[0] = sx(r[2].uw[0] + 0x14);
        r[4].ud[0] = sx(call.sp() + 0x30);
        r[5].ud[0] = 1;
        f[12] = gpWord(call, -0x7eb0);
        if (call.callGuest(8, 0x1d5940, 0x1bd300)) // SetBombEffect
            return;
    L1bd300:
        r[16] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[16].ud[0] == r[2].ud[0])
            goto L1bd348;
        r[17].ud[0] = sx(w.dunCollision);
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x121648, 0x1bd324)) // sceVu0Normalize
            return;
    L1bd324:
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 5);
        r[2].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x20);
        r[5].ud[0] = sx(call.sp() + 0x50);
        f[12] = gpWord(call, -0x7eb0);
        if (call.callGuest(8, 0x122118, 0x1bd348)) // sceVu0ScaleVectorXYZ
            return;
    L1bd348:
        r[2].ud[0] = 0x1e;
        r[1].ud[0] = 0x1dc0000;
        half(call, 0x1dc45c8) = static_cast<uint16_t>(r[2].uw[0]);
        r[2].ud[0] = 1;
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1bd270, 0x1bd2a8, 0x1bd300, 0x1bd324, 0x1bd348);

    // int _SET_STATUS_ERR(RS_STACKDATA *, int): the script's status error set.
    DC_ROUTINE(0x1bd370, "_SET_STATUS_ERR__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bd380: goto L1bd380;
        case 0x1bd38c: goto L1bd38c;
        case 0x1bd3a0: goto L1bd3a0;
        case 0x1bd3ec: goto L1bd3ec;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x1bb930, 0x1bd380)) // GetStackInt
            return;
    L1bd380:
        r[4] = r[2];
        if (call.callGuest(8, 0x1b1bb0, 0x1bd38c)) // BtSetStatusErr
            return;
    L1bd38c:
        r[4].ud[0] = sx(call.sp() + 0x10);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1bd3a0)) // sceVu0CopyVector
            return;
    L1bd3a0:
        f[1] = word(call, call.sp() + 0x14);
        r[2].ud[0] = 0x41800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x14) = f[0];
        f[13] = 0;
        r[2].ud[0] = 0x40a00000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(w.dunCollision);
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[6].ud[0] = 2;
        r[7] = r[6];
        r[8].ud[0] = 1;
        r[9] = r[6];
        r[10] = {};
        r[11] = {};
        if (call.callGuest(8, 0x1b57a0, 0x1bd3ec)) // CCollisionData::Set
            return;
    L1bd3ec:
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1bd370, 0x1bd380, 0x1bd38c, 0x1bd3a0, 0x1bd3ec);

    // int _GET_PIERO_ITEM(RS_STACKDATA *, int): the script's Piero item got (by dunNumber).
    DC_ROUTINE(0x1bd790, "_GET_PIERO_ITEM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bd7b8: goto L1bd7b8;
        case 0x1bd7cc: goto L1bd7cc;
        case 0x1bd7dc: goto L1bd7dc;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[4].ud[0] = sx(w.dunNumber);
        r[5].ud[0] = sx(world().btUraDungeon);
        r[6].ud[0] = sx(call.sp() + 0x28);
        r[7].ud[0] = sx(call.sp() + 0x2c);
        if (call.callGuest(8, 0x1bfab0, 0x1bd7b8)) // GetPieroItem
            return;
    L1bd7b8:
        r[4] = r[16];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        r[5].ud[0] = sx(word(call, call.sp() + 0x28));
        if (call.callGuest(8, 0x1bb9c0, 0x1bd7cc)) // SetStack
            return;
    L1bd7cc:
        r[4] = r[16];
        r[5].ud[0] = sx(word(call, call.sp() + 0x2c));
        if (call.callGuest(8, 0x1bb9c0, 0x1bd7dc)) // SetStack
            return;
    L1bd7dc:
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1bd790, 0x1bd7b8, 0x1bd7cc, 0x1bd7dc);

    // int GET_FLOOR_LEVEL(RS_STACKDATA *, int): the script command that pushes the floor now (the dungeon's status
    // (UserStatus, dunStatus: the CDngStatusData in the save data)).
    DC_ROUTINE(0x1bba00, "_GET_FLOOR_LEVEL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bba18: goto L1bba18;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(world().dunStatus);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x2)));
        if (call.callGuest(8, 0x1bb9c0, 0x1bba18)) // SetStack
            return;
    L1bba18:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bba00, 0x1bba18);

    // int SET_FLOOR_LEVEL(RS_STACKDATA *, int): the floor set (SetNowFloor).
    DC_ROUTINE(0x1bba30, "_SET_FLOOR_LEVEL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bba40: goto L1bba40;
        case 0x1bba50: goto L1bba50;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1bb930, 0x1bba40)) // GetStackInt
            return;
    L1bba40:
        r[4].ud[0] = sx(world().dunStatus);
        r[5] = r[2];
        if (call.callGuest(8, 0x1bd900, 0x1bba50)) // CDngStatusData::SetNowFloor
            return;
    L1bba50:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bba30, 0x1bba40, 0x1bba50);

    // int GET_OLD_FLOOR_LEVEL(RS_STACKDATA *, int): the last floor pushed.
    DC_ROUTINE(0x1bba70, "_GET_OLD_FLOOR_LEVEL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bba88: goto L1bba88;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(world().dunStatus);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x3)));
        if (call.callGuest(8, 0x1bb9c0, 0x1bba88)) // SetStack
            return;
    L1bba88:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bba70, 0x1bba88);

    // int CHECK_EVENT_FLG(RS_STACKDATA *, int): the active character's event flag pushed (ChkEventFlag).
    DC_ROUTINE(0x1bbbc0, "_CHECK_EVENT_FLG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bbbd8: goto L1bbbd8;
        case 0x1bbbe8: goto L1bbbe8;
        case 0x1bbbf8: goto L1bbbf8;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bbbd8)) // GetStackInt
            return;
    L1bbbd8:
        r[4].ud[0] = sx(world().dunStatus);
        r[5] = r[2];
        if (call.callGuest(8, 0x1bdac0, 0x1bbbe8)) // CUserStatus::ChkEventFlag
            return;
    L1bbbe8:
        r[5] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x1bb9c0, 0x1bbbf8)) // SetStack
            return;
    L1bbbf8:
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1bbbc0, 0x1bbbd8, 0x1bbbe8, 0x1bbbf8);

    // int SET_EVENT_FLG(RS_STACKDATA *, int): an event flag set.
    DC_ROUTINE(0x1bbc10, "_SET_EVENT_FLG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bbc2c: goto L1bbc2c;
        case 0x1bbc3c: goto L1bbc3c;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bbc2c)) // GetStackInt
            return;
    L1bbc2c:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x1bb930, 0x1bbc3c)) // GetStackInt
            return;
    L1bbc3c:
        r[3].ud[0] = sx(world().dunStatus);
        if (sd(r[16].ud[0]) < 0)
            goto L1bbc64;
        r[1].ud[0] = sd(r[16].ud[0]) < 50 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1bbc64;
        r[3].ud[0] = sx(r[16].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        byte(call, r[1].uw[0] - 0x755c) = static_cast<uint8_t>(r[2].uw[0]);
    L1bbc64:
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1bbc10, 0x1bbc2c, 0x1bbc3c);

    // int LOAD_DUNGEON_MAP2(RS_STACKDATA *, int): the floor's map loaded (BtMapJumpLoad).
    DC_ROUTINE(0x1bc510, "_LOAD_DUNGEON_MAP2__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bc53c: goto L1bc53c;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x74f0) = r[2].uw[0];
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d56980;
        if (call.callGuest(8, 0x1b20e0, 0x1bc53c)) // BtMapJumpLoad
            return;
    L1bc53c:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bc510, 0x1bc53c);
    DC_WAITS(0x1bc510);

    // int CHK_ATRA_HAVE(RS_STACKDATA *, int): whether an Atla is had (GetAtraTipNowHave).
    DC_ROUTINE(0x1bc7f0, "_CHK_ATRA_HAVE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bc810: goto L1bc810;
        case 0x1bc828: goto L1bc828;
        case 0x1bc84c: goto L1bc84c;
        case 0x1bc85c: goto L1bc85c;
        default: break;
        }
        call.open(0x40, saves);
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bc810)) // GetStackInt
            return;
    L1bc810:
        r[16] = r[2];
        r[2].ud[0] = sx(world().dunStatus);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[4] = r[16];
        if (call.callGuest(8, 0x22aa40, 0x1bc828)) // GetAtraTipNowHave
            return;
    L1bc828:
        r[17] = r[2];
        r[2].ud[0] = sx(world().dunStatus);
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29bd28;
        r[5] = r[16];
        r[7] = r[17];
        if (call.callGuest(8, 0x104698, 0x1bc84c)) // printf
            return;
    L1bc84c:
        r[4] = r[18];
        r[5] = r[17];
        if (call.callGuest(8, 0x1bb9c0, 0x1bc85c)) // SetStack
            return;
    L1bc85c:
        r[2].ud[0] = 1;
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1bc7f0, 0x1bc810, 0x1bc828, 0x1bc84c, 0x1bc85c);

    // int GET_NOW_USER_ID(RS_STACKDATA *, int): the active character pushed.
    DC_ROUTINE(0x1bc990, "_GET_NOW_USER_ID__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bc9c0: goto L1bc9c0;
        case 0x1bc9d0: goto L1bc9d0;
        default: break;
        }
        call.open(0x30, saves);
        r[17] = r[4];
        r[2].ud[0] = sx(world().dunStatus);
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4)));
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29bd38;
        r[5] = r[16];
        if (call.callGuest(8, 0x104698, 0x1bc9c0)) // printf
            return;
    L1bc9c0:
        r[4] = r[17];
        r[5] = r[16];
        if (call.callGuest(8, 0x1bb9c0, 0x1bc9d0)) // SetStack
            return;
    L1bc9d0:
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1bc990, 0x1bc9c0, 0x1bc9d0);

    // int SET_LIMMIT_ZONE(RS_STACKDATA *, int): the floor's restriction zone set, its sound loaded.
    DC_ROUTINE(0x1bcf30, "_SET_LIMMIT_ZONE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bcf40: goto L1bcf40;
        case 0x1bcf5c: goto L1bcf5c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1bb930, 0x1bcf40)) // GetStackInt
            return;
    L1bcf40:
        r[3].ud[0] = sx(world().dunStatus);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[3].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x74f0) = r[2].uw[0];
        r[4].ud[0] = 0x1b;
        if (call.callGuest(8, 0x15b6d0, 0x1bcf5c)) // SndSPSeLoad
            return;
    L1bcf5c:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bcf30, 0x1bcf40, 0x1bcf5c);

    // int SET_DEAD_FLAG(RS_STACKDATA *, int): the dungeon's dead flag set (SetDead).
    DC_ROUTINE(0x1bcf70, "_SET_DEAD_FLAG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bcf84: goto L1bcf84;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(world().dunStatus);
        if (call.callGuest(8, 0x1beef0, 0x1bcf84)) // CDngStatusData::SetDead
            return;
    L1bcf84:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bcf70, 0x1bcf84);

    // int SET_RES_LIMMIT_ZONE(RS_STACKDATA *, int): the restriction zone set again (SetResLimmitZone).
    DC_ROUTINE(0x1bd090, "_SET_RES_LIMMIT_ZONE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bd0a4: goto L1bd0a4;
        case 0x1bd0cc: goto L1bd0cc;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(world().dunStatus);
        if (call.callGuest(8, 0x1bef10, 0x1bd0a4)) // CDngStatusData::SetResLimmitZone
            return;
    L1bd0a4:
        r[2].ud[0] = sx(world().dunStatus);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x74f0));
        r[2].ud[0] = sx(0xffffffff);
        if (r[3].ud[0] == r[2].ud[0])
            goto L1bd0cc;
        r[4].ud[0] = 0x1b;
        if (call.callGuest(8, 0x15b6d0, 0x1bd0cc)) // SndSPSeLoad
            return;
    L1bd0cc:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bd090, 0x1bd0a4, 0x1bd0cc);

    // int CLEAR_DEAMON_SHAFT(RS_STACKDATA *, int): the Demon Shaft marked cleared.
    DC_ROUTINE(0x1bd0e0, "_CLEAR_DEAMON_SHAFT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bd0f4: goto L1bd0f4;
        default: break;
        }
        call.open(0x10, saves);
        r[4].ud[0] = sx(world().dunStatus);
        if (call.callGuest(8, 0x1be050, 0x1bd0f4)) // CDngStatusData::ClearDeamonShaft
            return;
    L1bd0f4:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bd0e0, 0x1bd0f4);

    // int GET_MAP_CODE(RS_STACKDATA *, int): the dungeon's map code pushed.
    DC_ROUTINE(0x1bd5a0, "_GET_MAP_CODE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bd5bc: goto L1bd5bc;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(world().dunStatus);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
        r[5].ud[0] = sx(r[2].uw[0] + 0x1);
        if (call.callGuest(8, 0x1bb9c0, 0x1bd5bc)) // SetStack
            return;
    L1bd5bc:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bd5a0, 0x1bd5bc);

    // int GET_CHR_ID(RS_STACKDATA *, int): the active character's id pushed.
    DC_ROUTINE(0x1e4870, "_GET_CHR_ID__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e4888: goto L1e4888;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(world().dunStatus);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4)));
        if (call.callGuest(8, 0x1e16d0, 0x1e4888)) // SetStack
            return;
    L1e4888:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e4870, 0x1e4888);

    // int GUARD_SEARCH(RS_STACKDATA *, int): whether the player faces a point within reach (the guard's search).
    DC_ROUTINE(0x1e6200, "_GUARD_SEARCH__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1e6234: goto L1e6234;
        case 0x1e6264: goto L1e6264;
        case 0x1e6274: goto L1e6274;
        case 0x1e62b4: goto L1e62b4;
        case 0x1e62c8: goto L1e62c8;
        case 0x1e62d4: goto L1e62d4;
        case 0x1e62e4: goto L1e62e4;
        case 0x1e6310: goto L1e6310;
        case 0x1e6324: goto L1e6324;
        case 0x1e6338: goto L1e6338;
        default: break;
        }
        call.open(0x70, saves);
        word(call, call.sp()) = f[20];
        r[16] = r[4];
        r[2].ud[0] = sx(world().nowMonstorUnit);
        r[17].ud[0] = sx(word(call, r[2].uw[0] + 0x90));
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x1ea0000;
        r[5].ud[0] = 0x1ea1d30;
        if (call.callGuest(8, 0x121830, 0x1e6234)) // sceVu0CopyVector
            return;
    L1e6234:
        r[2].ud[0] = 0x3510;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(world().nowMonstorUnit);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0xfcd0;
        r[4].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1e6264))
            return;
    L1e6264:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x123590, 0x1e6274)) // DistVector
            return;
    L1e6274:
        f[20] = f[0];
        f[1] = word(call, call.sp() + 0x50);
        f[0] = word(call, call.sp() + 0x40);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x60) = f[0];
        word(call, call.sp() + 0x64) = 0;
        f[1] = word(call, call.sp() + 0x58);
        f[0] = word(call, call.sp() + 0x48);
        f[0] = bozo::fsub(call.ctx, f[1], f[0]);
        word(call, call.sp() + 0x68) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x6c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1e62b4)) // sceVu0Normalize
            return;
    L1e62b4:
        r[2].ud[0] = 0x1dc0000;
        r[4].ud[0] = 0x1dc4540;
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x121620, 0x1e62c8)) // sceVu0InnerProduct
            return;
    L1e62c8:
        f[12] = f[0];
        if (call.callGuest(8, 0x111240, 0x1e62d4)) // fptodp
            return;
    L1e62d4:
        r[5].ud[0] = dword(call, call.gpRelative(-0x7fe0));
        r[4] = r[2];
        if (call.callGuest(8, 0x100180, 0x1e62e4)) // _dpfge
            return;
    L1e62e4:
        if (r[2].ud[0] == 0)
            goto L1e62f8;
        r[2].ud[0] = 0xe10;
        r[1].ud[0] = 0x1dc0000;
        word(call, 0x1dc4560) = r[2].uw[0];
    L1e62f8:
        r[4] = r[16];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        r[1].ud[0] = 0x1dc0000;
        r[5].ud[0] = sx(word(call, 0x1dc4560));
        if (call.callGuest(8, 0x1e16d0, 0x1e6310)) // SetStack
            return;
    L1e6310:
        r[4] = r[16];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = f[20];
        if (call.callGuest(8, 0x1e16f0, 0x1e6324)) // SetStack
            return;
    L1e6324:
        r[2].ud[0] = sx(world().dunStatus);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0] + 0x4)));
        r[4] = r[16];
        if (call.callGuest(8, 0x1e16d0, 0x1e6338)) // SetStack
            return;
    L1e6338:
        r[2].ud[0] = 1;
        f[20] = word(call, call.sp());
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1e6200, 0x1e6234, 0x1e6264, 0x1e6274, 0x1e62b4, 0x1e62c8, 0x1e62d4, 0x1e62e4, 0x1e6310, 0x1e6324,
               0x1e6338);

    // int GET_USER_STATUS(RS_STACKDATA *, int): one of the active character's values pushed (life, max life...).
    DC_ROUTINE(0x1e64f0, "_GET_USER_STATUS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1e6508: goto L1e6508;
        case 0x1e654c: goto L1e654c;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1e1640, 0x1e6508)) // GetStackInt
            return;
    L1e6508:
        r[6].ud[0] = sx(world().dunStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[6].uw[0] + 0x4)));
        r[5] = {};
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x42c8));
        if (r[3].ud[0] == 0)
            goto L1e6540;
        if (r[2].ud[0] == 0)
            goto L1e6540;
        r[2].ud[0] = sx(r[4].uw[0] << 1);
        r[2].ud[0] = sx(r[2].uw[0] + r[6].uw[0]);
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x42e0)));
    L1e6540:
        r[4] = r[16];
        if (call.callGuest(8, 0x1e16d0, 0x1e654c)) // SetStack
            return;
    L1e654c:
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1e64f0, 0x1e6508, 0x1e654c);

    // int GetPieroItem(int, int, int *, int *): the clown's prize item picked.
    DC_ROUTINE(0x1bfab0, "GetPieroItem__FiiPiPi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1bfb58: goto L1bfb58;
        case 0x1bfb8c: goto L1bfb8c;
        case 0x1bfba8: goto L1bfba8;
        case 0x1bfbdc: goto L1bfbdc;
        case 0x1bfb50: goto L1bfb50;
        case 0x1bfc20: goto L1bfc20;
        case 0x1bfc54: goto L1bfc54;
        case 0x1bfc70: goto L1bfc70;
        case 0x1bfca4: goto L1bfca4;
        case 0x1bfc18: goto L1bfc18;
        case 0x1bfd20: goto L1bfd20;
        case 0x1bfd54: goto L1bfd54;
        case 0x1bfd70: goto L1bfd70;
        case 0x1bfda4: goto L1bfda4;
        case 0x1bfd18: goto L1bfd18;
        case 0x1bfde8: goto L1bfde8;
        case 0x1bfe1c: goto L1bfe1c;
        case 0x1bfe38: goto L1bfe38;
        case 0x1bfe6c: goto L1bfe6c;
        case 0x1bfde0: goto L1bfde0;
        default: break;
        }
        call.open(0x90, saves);
        r[17] = r[6];
        r[16] = r[7];
        r[3].ud[0] = sx(r[5].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] - r[5].uw[0]);
        r[3].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(r[3].uw[0] << 2);
        r[3].ud[0] = 0x280000;
        r[3].ud[0] = 0x279cf0;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[18].ud[0] = sx(word(call, r[3].uw[0]));
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        r[3].ud[0] = 0x280000;
        r[3].ud[0] = 0x279d30;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[19].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = sx(w.dunStatus);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[3].uw[0] + 0x2)));
        r[3].ud[0] = 0x280000;
        r[3].ud[0] = 0x279d70;
        r[3].ud[0] = sx(r[3].uw[0] + r[5].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1bfd00;
        r[20].ud[0] = sx(word(call, r[18].uw[0]));
        r[21].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        r[22].ud[0] = sx(0xffffffff);
        r[23] = r[22];
        goto L1bfc04;
    L1bfb50:
        if (call.callGuest(8, 0x1046f8, 0x1bfb58)) // rand
            return;
    L1bfb58:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = r[20].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1bfb8c)) // fptosi
            return;
    L1bfb8c:
        r[22] = r[2];
        r[2].ud[0] = sd(r[22].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1bfba0;
        r[22] = {};
    L1bfba0:
        if (call.callGuest(8, 0x1046f8, 0x1bfba8)) // rand
            return;
    L1bfba8:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1bfbdc)) // fptosi
            return;
    L1bfbdc:
        r[3].ud[0] = sx(r[22].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] - 0x2)));
        r[3].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1bfc04;
        r[22].ud[0] = sx(0xffffffff);
    L1bfc04:
        r[3].ud[0] = sx(0xffffffff);
        if (r[22].ud[0] == r[3].ud[0])
        {
            if (call.checkpoint(32, 0x1bfb50))
                return;
            goto L1bfb50;
        }
        goto L1bfccc;
    L1bfc18:
        if (call.callGuest(8, 0x1046f8, 0x1bfc20)) // rand
            return;
    L1bfc20:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = r[21].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1bfc54)) // fptosi
            return;
    L1bfc54:
        r[23] = r[2];
        r[2].ud[0] = sd(r[23].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1bfc68;
        r[23] = {};
    L1bfc68:
        if (call.callGuest(8, 0x1046f8, 0x1bfc70)) // rand
            return;
    L1bfc70:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1bfca4)) // fptosi
            return;
    L1bfca4:
        r[3].ud[0] = sx(r[23].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x108));
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] - 0x2)));
        r[3].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1bfccc;
        r[23].ud[0] = sx(0xffffffff);
    L1bfccc:
        r[3].ud[0] = sx(0xffffffff);
        if (r[23].ud[0] == r[3].ud[0])
        {
            if (call.checkpoint(32, 0x1bfc18))
                return;
            goto L1bfc18;
        }
        r[3].ud[0] = sx(r[22].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x8));
        word(call, r[17].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(r[23].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x108));
        word(call, r[16].uw[0]) = r[3].uw[0];
        goto L1bfec0;
    L1bfd00:
        r[20].ud[0] = sx(word(call, r[18].uw[0] + 0x208));
        r[21].ud[0] = sx(word(call, r[18].uw[0] + 0x20c));
        r[22].ud[0] = sx(0xffffffff);
        r[23] = r[22];
        goto L1bfdcc;
    L1bfd18:
        if (call.callGuest(8, 0x1046f8, 0x1bfd20)) // rand
            return;
    L1bfd20:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = r[20].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1bfd54)) // fptosi
            return;
    L1bfd54:
        r[22] = r[2];
        r[2].ud[0] = sd(r[22].ud[0]) < sd(r[20].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1bfd68;
        r[22] = {};
    L1bfd68:
        if (call.callGuest(8, 0x1046f8, 0x1bfd70)) // rand
            return;
    L1bfd70:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1bfda4)) // fptosi
            return;
    L1bfda4:
        r[3].ud[0] = sx(r[22].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x210));
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] - 0x2)));
        r[3].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1bfdcc;
        r[22].ud[0] = sx(0xffffffff);
    L1bfdcc:
        r[3].ud[0] = sx(0xffffffff);
        if (r[22].ud[0] == r[3].ud[0])
        {
            if (call.checkpoint(32, 0x1bfd18))
                return;
            goto L1bfd18;
        }
        goto L1bfe94;
    L1bfde0:
        if (call.callGuest(8, 0x1046f8, 0x1bfde8)) // rand
            return;
    L1bfde8:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = r[21].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1bfe1c)) // fptosi
            return;
    L1bfe1c:
        r[23] = r[2];
        r[2].ud[0] = sd(r[23].ud[0]) < sd(r[21].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
            goto L1bfe30;
        r[23] = {};
    L1bfe30:
        if (call.callGuest(8, 0x1046f8, 0x1bfe38)) // rand
            return;
    L1bfe38:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x42c80000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1bfe6c)) // fptosi
            return;
    L1bfe6c:
        r[3].ud[0] = sx(r[23].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x310));
        r[3].ud[0] = sx(r[3].uw[0] << 1);
        r[3].ud[0] = sx(r[3].uw[0] + r[19].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0] - 0x2)));
        r[3].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto L1bfe94;
        r[23].ud[0] = sx(0xffffffff);
    L1bfe94:
        r[3].ud[0] = sx(0xffffffff);
        if (r[23].ud[0] == r[3].ud[0])
        {
            if (call.checkpoint(32, 0x1bfde0))
                return;
            goto L1bfde0;
        }
        r[3].ud[0] = sx(r[22].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x210));
        word(call, r[17].uw[0]) = r[3].uw[0];
        r[3].ud[0] = sx(r[23].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + r[18].uw[0]);
        r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x310));
        word(call, r[16].uw[0]) = r[3].uw[0];
    L1bfec0:
        goto out;
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1bfab0, 0x1bfb58, 0x1bfb8c, 0x1bfba8, 0x1bfbdc, 0x1bfb50, 0x1bfc20, 0x1bfc54, 0x1bfc70, 0x1bfca4,
               0x1bfc18, 0x1bfd20, 0x1bfd54, 0x1bfd70, 0x1bfda4, 0x1bfd18, 0x1bfde8, 0x1bfe1c, 0x1bfe38, 0x1bfe6c,
               0x1bfde0);

    // int _GET_OBJHDL(RS_STACKDATA *, int): the script's GET_OBJHDL: an object's handle on the floor map.
    DC_ROUTINE(0x1bbc80, "_GET_OBJHDL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bbca0: goto L1bbca0;
        case 0x1bbcb4: goto L1bbcb4;
        case 0x1bbcc4: goto L1bbcc4;
        case 0x1bbcd4: goto L1bbcd4;
        case 0x1bbd10: goto L1bbd10;
        case 0x1bbd3c: goto L1bbd3c;
        case 0x1bbd5c: goto L1bbd5c;
        case 0x1bbd88: goto L1bbd88;
        default: break;
        }
        call.open(0x40, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bbca0)) // GetStackInt
            return;
    L1bbca0:
        r[18] = r[2];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bbcb4)) // GetStackInt
            return;
    L1bbcb4:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x1bb9b0, 0x1bbcc4)) // GetStackString
            return;
    L1bbcc4:
        r[17] = r[2];
        r[4] = r[18];
        if (call.callGuest(8, 0x1bb200, 0x1bbcd4)) // GetObjHDL
            return;
    L1bbcd4:
        r[18] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        if (r[16].ud[0] == r[2].ud[0])
            goto L1bbd4c;
        r[3].ud[0] = sx(w.nowDngMap);
        r[2].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] - r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(r[2].uw[0] + 0x490);
        r[5] = r[17];
        if (call.callGuest(8, 0x1c1590, 0x1bbd10)) // CDungeonParts::GetSearchFrame
            return;
    L1bbd10:
        if (r[2].ud[0] == 0)
            goto L1bbd28;
        word(call, r[18].uw[0]) = r[2].uw[0];
        word(call, r[18].uw[0] + 0x8) = 0;
        goto L1bbd90;
    L1bbd28:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29bcd0;
        r[5] = r[17];
        if (call.callGuest(8, 0x104698, 0x1bbd3c)) // printf
            return;
    L1bbd3c:
        word(call, r[18].uw[0]) = 0;
        word(call, r[18].uw[0] + 0x8) = 0;
        goto L1bbd90;
    L1bbd4c:
        r[4].ud[0] = sx(w.nowDngMap);
        r[5] = r[17];
        if (call.callGuest(8, 0x1c2330, 0x1bbd5c)) // CDungeonMap::GetFrameSearch
            return;
    L1bbd5c:
        if (r[2].ud[0] == 0)
            goto L1bbd74;
        word(call, r[18].uw[0]) = r[2].uw[0];
        word(call, r[18].uw[0] + 0x8) = 0;
        goto L1bbd90;
    L1bbd74:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29bd00;
        r[5] = r[17];
        if (call.callGuest(8, 0x104698, 0x1bbd88)) // printf
            return;
    L1bbd88:
        word(call, r[18].uw[0]) = 0;
        word(call, r[18].uw[0] + 0x8) = 0;
    L1bbd90:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1bbc80, 0x1bbca0, 0x1bbcb4, 0x1bbcc4, 0x1bbcd4, 0x1bbd10, 0x1bbd3c, 0x1bbd5c, 0x1bbd88);

    // int _GET_NPC_OBJHDL(RS_STACKDATA *, int): the script's GET_NPC_OBJHDL.
    DC_ROUTINE(0x1bcb30, "_GET_NPC_OBJHDL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bcb4c: goto L1bcb4c;
        case 0x1bcb5c: goto L1bcb5c;
        case 0x1bcb6c: goto L1bcb6c;
        case 0x1bcb90: goto L1bcb90;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bcb4c)) // GetStackInt
            return;
    L1bcb4c:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x1bb930, 0x1bcb5c)) // GetStackInt
            return;
    L1bcb5c:
        r[17] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x1bb200, 0x1bcb6c)) // GetObjHDL
            return;
    L1bcb6c:
        if (sd(r[17].ud[0]) < 0)
            goto L1bcb80;
        r[1].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1bcb9c;
    L1bcb80:
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = 0x29bd48;
        if (call.callGuest(8, 0x104698, 0x1bcb90)) // printf
            return;
    L1bcb90:
        r[2].ud[0] = 1;
        goto L1bcbe4;
    L1bcb9c:
        r[3].ud[0] = 0x1330;
        r[4].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(w.nowDngMap);
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + 0x3df8);
        r[4].ud[0] = sx(r[4].uw[0] + 0x7ff8);
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0xbc));
        if (r[3].ud[0] == 0)
            goto L1bcbd4;
        word(call, r[2].uw[0] + 0x4) = r[4].uw[0];
        r[3].ud[0] = 1;
        word(call, r[2].uw[0] + 0x8) = r[3].uw[0];
        goto L1bcbe0;
    L1bcbd4:
        word(call, r[2].uw[0] + 0x4) = 0;
        r[3].ud[0] = 1;
        word(call, r[2].uw[0] + 0x8) = r[3].uw[0];
    L1bcbe0:
        r[2].ud[0] = 1;
    L1bcbe4:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1bcb30, 0x1bcb4c, 0x1bcb5c, 0x1bcb6c, 0x1bcb90);

    // int _SET_MOTION_OBJHDL(RS_STACKDATA *, int): the script's SET_MOTION_OBJHDL: an object's motion.
    DC_ROUTINE(0x1bcc00, "_SET_MOTION_OBJHDL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bcc30: goto L1bcc30;
        case 0x1bcc44: goto L1bcc44;
        case 0x1bcc6c: goto L1bcc6c;
        case 0x1bcc78: goto L1bcc78;
        case 0x1bcc94: goto L1bcc94;
        case 0x1bcce4: goto L1bcce4;
        case 0x1bcd0c: goto L1bcd0c;
        default: break;
        }
        call.open(0x70, saves);
        r[20] = r[5];
        r[21].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bcc30)) // GetStackInt
            return;
    L1bcc30:
        r[16] = r[2];
        r[4] = r[21];
        r[21].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bcc44)) // GetStackInt
            return;
    L1bcc44:
        r[17] = r[2];
        r[18].ud[0] = sx(0xffffffff);
        r[19] = {};
        r[1].ud[0] = sd(r[20].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1bcc7c;
        r[4] = r[21];
        r[21].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb980, 0x1bcc6c)) // GetStackFloat
            return;
    L1bcc6c:
        f[12] = f[0];
        if (call.callGuest(8, 0x1110b0, 0x1bcc78)) // fptosi
            return;
    L1bcc78:
        r[18] = r[2];
    L1bcc7c:
        r[1].ud[0] = sd(r[20].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L1bcc98;
        r[4] = r[21];
        if (call.callGuest(8, 0x1bb930, 0x1bcc94)) // GetStackInt
            return;
    L1bcc94:
        r[19] = r[2];
    L1bcc98:
        r[4].ud[0] = sx(w.nowDngMap);
        r[2].ud[0] = 0x1330;
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[2].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[2].ud[0] = sx(word(call, r[1].uw[0] - 0x4154));
        if (r[2].ud[0] != 0)
            goto L1bccc8;
        r[2].ud[0] = 1;
        goto L1bcd10;
    L1bccc8:
        r[1].ud[0] = sd(r[20].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L1bccec;
        r[5] = r[16];
        r[6] = r[17];
        if (call.callGuest(8, 0x1c22b0, 0x1bcce4)) // CDungeonMap::NPCSetMotion
            return;
    L1bcce4:
        goto L1bcd0c;
    L1bccec:
        f[0] = r[18].uw[0];
        f[12] = bozo::ps2f::fromInt(f[0]);
        r[5] = r[16];
        r[6] = r[17];
        r[7] = r[19];
        if (call.callGuest(8, 0x1c22f0, 0x1bcd0c)) // CDungeonMap::NPCSetMotion
            return;
    L1bcd0c:
        r[2].ud[0] = 1;
    L1bcd10:
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x1bcc00, 0x1bcc30, 0x1bcc44, 0x1bcc6c, 0x1bcc78, 0x1bcc94, 0x1bcce4, 0x1bcd0c);

    // int _SET_NPC_ON_OFF(RS_STACKDATA *, int): the script's SET_NPC_ON_OFF.
    DC_ROUTINE(0x1bcd40, "_SET_NPC_ON_OFF__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bcd5c: goto L1bcd5c;
        case 0x1bcd6c: goto L1bcd6c;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bcd5c)) // GetStackInt
            return;
    L1bcd5c:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x1bb930, 0x1bcd6c)) // GetStackInt
            return;
    L1bcd6c:
        r[4].ud[0] = sx(w.nowDngMap);
        r[3].ud[0] = 0x1330;
        r[3].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[16].uw[0], r[3].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4154));
        if (r[3].ud[0] != 0)
            goto L1bcd9c;
        r[2].ud[0] = 1;
        goto L1bcdac;
    L1bcd9c:
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x3038) = r[2].uw[0];
        r[2].ud[0] = 1;
    L1bcdac:
        goto out;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1bcd40, 0x1bcd5c, 0x1bcd6c);

    // int _GET_GATEKEY_NO(RS_STACKDATA *, int): the script's GET_GATEKEY_NO.
    DC_ROUTINE(0x1bcdd0, "_GET_GATEKEY_NO__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bcde8: goto L1bcde8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(w.nowDngMap);
        r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x464));
        if (call.callGuest(8, 0x1bb9c0, 0x1bcde8)) // SetStack
            return;
    L1bcde8:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bcdd0, 0x1bcde8);

    // int _GET_ITEM_TRAPID(RS_STACKDATA *, int): the script's GET_ITEM_TRAPID.
    DC_ROUTINE(0x1bd1e0, "_GET_ITEM_TRAPID__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bd210: goto L1bd210;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(word(call, 0x1d567ec));
        r[3].ud[0] = sx(w.nowDngMap);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[5].ud[0] = sx(word(call, r[1].uw[0] - 0x4970));
        if (call.callGuest(8, 0x1bb9c0, 0x1bd210)) // SetStack
            return;
    L1bd210:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bd1e0, 0x1bd210);

    // int _RESET_ITEM_TRAP(RS_STACKDATA *, int): the script's RESET_ITEM_TRAP.
    DC_ROUTINE(0x1bd230, "_RESET_ITEM_TRAP__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[1].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(word(call, 0x1d567ec));
        r[3].ud[0] = sx(w.nowDngMap);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4970) = 0;
        r[1].ud[0] = 0x1d50000;
        word(call, 0x1d567ec) = 0;
        r[2].ud[0] = 1;
        return;
    }

    // int _SET_ATRA(RS_STACKDATA *, int): the script's SET_ATRA: the floor's Atla.
    DC_ROUTINE(0x1bc880, "_SET_ATRA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bc894: goto L1bc894;
        case 0x1bc8a8: goto L1bc8a8;
        case 0x1bc8bc: goto L1bc8bc;
        case 0x1bc8d4: goto L1bc8d4;
        case 0x1bc8e8: goto L1bc8e8;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb980, 0x1bc894)) // GetStackFloat
            return;
    L1bc894:
        word(call, call.sp() + 0x10) = f[0];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb980, 0x1bc8a8)) // GetStackFloat
            return;
    L1bc8a8:
        word(call, call.sp() + 0x14) = f[0];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb980, 0x1bc8bc)) // GetStackFloat
            return;
    L1bc8bc:
        word(call, call.sp() + 0x18) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x1c) = r[2].uw[0];
        r[4] = r[3];
        if (call.callGuest(8, 0x1bb930, 0x1bc8d4)) // GetStackInt
            return;
    L1bc8d4:
        r[4].ud[0] = sx(w.nowDngMap);
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[6] = r[2];
        if (call.callGuest(8, 0x1c8080, 0x1bc8e8)) // CDungeonMap::SetAtraBoll
            return;
    L1bc8e8:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1bc880, 0x1bc894, 0x1bc8a8, 0x1bc8bc, 0x1bc8d4, 0x1bc8e8);

    // int _SET_IBOX(RS_STACKDATA *, int): the script's SET_IBOX: an item box.
    DC_ROUTINE(0x1bc900, "_SET_IBOX__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bc914: goto L1bc914;
        case 0x1bc928: goto L1bc928;
        case 0x1bc93c: goto L1bc93c;
        case 0x1bc954: goto L1bc954;
        case 0x1bc970: goto L1bc970;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb980, 0x1bc914)) // GetStackFloat
            return;
    L1bc914:
        word(call, call.sp() + 0x10) = f[0];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb980, 0x1bc928)) // GetStackFloat
            return;
    L1bc928:
        word(call, call.sp() + 0x14) = f[0];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb980, 0x1bc93c)) // GetStackFloat
            return;
    L1bc93c:
        word(call, call.sp() + 0x18) = f[0];
        r[2].ud[0] = 0x3f800000;
        word(call, call.sp() + 0x1c) = r[2].uw[0];
        r[4] = r[3];
        if (call.callGuest(8, 0x1bb930, 0x1bc954)) // GetStackInt
            return;
    L1bc954:
        r[4].ud[0] = sx(w.nowDngMap);
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[6] = r[2];
        r[7].ud[0] = 1;
        r[8] = {};
        if (call.callGuest(8, 0x1c8240, 0x1bc970)) // CDungeonMap::SetTreasureBox
            return;
    L1bc970:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1bc900, 0x1bc914, 0x1bc928, 0x1bc93c, 0x1bc954, 0x1bc970);

    // int _SET_IBOX_ANGLE(RS_STACKDATA *, int): the script's SET_IBOX_ANGLE.
    DC_ROUTINE(0x1bd6f0, "_SET_IBOX_ANGLE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bd700: goto L1bd700;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1bb980, 0x1bd700)) // GetStackFloat
            return;
    L1bd700:
        r[3].ud[0] = sx(w.nowDngMap);
        r[1].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(word(call, 0x1d567ec));
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4974) = f[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bd6f0, 0x1bd700);

    // int _SET_IBOX_FINISH(RS_STACKDATA *, int): the script's SET_IBOX_FINISH.
    DC_ROUTINE(0x1bd740, "_SET_IBOX_FINISH__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[4].ud[0] = 0xffffffffc1f00000ull;
        r[3].ud[0] = sx(w.nowDngMap);
        r[1].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(word(call, 0x1d567ec));
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x4974) = r[4].uw[0];
        r[3].ud[0] = sx(w.nowDngMap);
        r[1].ud[0] = 0x1d50000;
        r[2].ud[0] = sx(word(call, 0x1d567ec));
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        word(call, r[1].uw[0] - 0x497c) = 0;
        r[2].ud[0] = 1;
        return;
    }

    // int _SET_RANDOM_MAP(RS_STACKDATA *, int): the script's SET_RANDOM_MAP.
    DC_ROUTINE(0x1bc580, "_SET_RANDOM_MAP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bc5ac: goto L1bc5ac;
        case 0x1bc5bc: goto L1bc5bc;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(w.nowDngMap);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
        r[3].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1bc5b4;
        if (call.callGuest(8, 0x1db8790, 0x1bc5ac)) // BtCleatRandomMap
            return;
    L1bc5ac:
        goto L1bc5bc;
    L1bc5b4:
        if (call.callGuest(8, 0x1db91c0, 0x1bc5bc)) // BtCleatFreeMap
            return;
    L1bc5bc:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bc580, 0x1bc5ac, 0x1bc5bc);

    // GetStackInt(RS_STACKDATA *): it calls fptosi.
    DC_ROUTINE(0x1bb930, "GetStackInt__FP12RS_STACKDATA", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bb954: goto L1bb954;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
            goto L1bb95c;
        f[12] = word(call, r[4].uw[0] + 0x4);
        if (call.callGuest(8, 0x1110b0, 0x1bb954)) // fptosi
            return;
    L1bb954:
        goto L1bb964;
    L1bb95c:
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
    L1bb964:
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bb930, 0x1bb954);

    // GetStackString(RS_STACKDATA *): a leaf (no calls).
    DC_ROUTINE(0x1bb9b0, "GetStackString__FP12RS_STACKDATA", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        return;
    }

    // SetStack(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x1bb9c0, "SetStack__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[6].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = 3;
        if (r[6].ud[0] != r[3].ud[0])
            goto L1bb9d8;
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        word(call, r[3].uw[0] + 0x4) = r[5].uw[0];
    L1bb9d8:
        return;
    }

    // _STOP_SND_NOW(RS_STACKDATA *, int): it calls GetStackInt, SndSeStop.
    DC_ROUTINE(0x1e4830, "_STOP_SND_NOW__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1e4840: goto L1e4840;
        case 0x1e4850: goto L1e4850;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1e1640, 0x1e4840)) // GetStackInt
            return;
    L1e4840:
        r[4] = r[2];
        r[5] = {};
        if (call.callGuest(8, 0x15a8b0, 0x1e4850)) // SndSeStop
            return;
    L1e4850:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1e4830, 0x1e4840, 0x1e4850);

    // GetStackFloat(RS_STACKDATA *): a leaf (no calls).
    DC_ROUTINE(0x1bb980, "GetStackFloat__FP12RS_STACKDATA", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        if (r[2].ud[0] != 0)
            goto L1bb99c;
        f[0] = word(call, r[4].uw[0] + 0x4);
        f[0] = bozo::ps2f::fromInt(f[0]);
        goto L1bb9a4;
    L1bb99c:
        f[0] = word(call, r[4].uw[0] + 0x4);
    L1bb9a4:
        return;
    }

    // SetStack(RS_STACKDATA *, float): a leaf (no calls).
    DC_ROUTINE(0x1bb9e0, "SetStack__FP12RS_STACKDATAf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[5].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = 3;
        if (r[5].ud[0] != r[3].ud[0])
            goto L1bb9f8;
        r[3].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        word(call, r[3].uw[0] + 0x4) = f[12];
    L1bb9f8:
        return;
    }
}
