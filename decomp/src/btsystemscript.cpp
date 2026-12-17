// The battle's system event script (BtSystemScriptLoad, BtSystemScriptRun): the dungeon's script file loaded into the
// battle allocator (CDataAlloc2<1> at 0x1F06870, emptied first) and run as an event script. Where it was loaded (the
// allocator's base) left guest RAM for the native world (world.h: btSystemScript); these two are its only readers
// and writers.
// BtSystemScriptAfter resets the battle's state after it (the follow camera set behind the player or where the camera
// was); BtSetMapJumpFloor sets the dungeon floor (world.h: dungeonFloor; also initialize_data, _GET_DUNGEON_FLOOR).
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
        r[3].ud[0] = sx(gpWord(call, -0x6388));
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
        r[3].ud[0] = sx(gpWord(call, -0x6388));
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
        r[4].ud[0] = sx(gpWord(call, -0x72e4));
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
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, r[3].uw[0], &r[2]);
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
        r[5].ud[0] = sx(gpWord(call, -0x633c));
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
}
