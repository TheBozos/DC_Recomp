// The battle's system event script (BtSystemScriptLoad, BtSystemScriptRun): the dungeon's script file loaded into the
// battle allocator (CDataAlloc2<1> at 0x1F06870, emptied first) and run as an event script. Where it was loaded (the
// allocator's base) left guest RAM for the native world (world.h: btSystemScript); these two are its only readers
// and writers.
// BtSystemScriptAfter resets the battle's state after it (the follow camera set behind the player or where the camera
// was); BtSetMapJumpFloor sets the dungeon floor (world.h: dungeonFloor; also initialize_data, _GET_DUNGEON_FLOOR).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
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
        btSystemScriptFileBuffer(call.ram).used = 0;
        r[2].ud[0] = sx(btSystemScriptFileBuffer(call.ram).used);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(btSystemScriptFileBuffer(call.ram).base);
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
        r[5].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x3c)) >> 4) + 1);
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
    DC_WAITS(0x1bb8f0);

    // void BtSetMapJumpFloor(int floor): the dungeon floor.
    DC_FUNCTION(0x1bb920, "BtSetMapJumpFloor__Fi", void, BtSetMapJumpFloor, (int floor2))
    {
        world().dungeonFloor = floor2;
    }

    // void BtSystemScriptAfter(): the battle's state after its script: dunEventMode and btScriptActive 0, 0x1D56770 -1,
    // the mini map's status 1 (SetMIniMapStatus), 0x1EA2980..88 (-1.0f, 0, 0), the action's state (0x1DC448C 0,
    // 0x1DC4484/88 -1, 0x1DC4480, 0x1DC44D4/D8 1), 0x1D3D230/34 1, the events cleared (EdEventAllClear), the save
    // data's word +0x8B0C 0, the dungeon floor none; then with the jump's kind (0x1D3D214) positive: the follow camera
    // (0x1DC45E0) turned at once to the character's angle (its Y plus 0x1D3D218, less 2 pi past pi) and set behind the
    // default position (0x1EA1D30, 16 - 3 up), a step back; negative: the camera (0x1DC48E0)'s position and reference
    // taken, the follow camera put there (off, SetPos, SetRef, two steps, on), its height (pos.y - ref.y), its follow
    // point the reference, its angle atan2(pos.x - ref.x, pos.z - ref.z), two steps; dunCamera the follow camera.
    DC_FUNCTION(0x1bb5e0, "BtSystemScriptAfter__Fv", void, BtSystemScriptAfter, ())
    {
        Frame<0x50> frame;
        World &w = world();
        w.dunEventMode = 0;
        w.btScriptActive = 0;
        btEventInfo().runEvent = -1;
        SetMIniMapStatus(1);
        charaMain().motionNo = 0;
        charaMain().motionFlags = 0;
        charaMain().motionOverride = Float(-1.0f).bits;
        btActStatus().motion = 0;
        btActStatus().lastMotion = -1;
        btActStatus().lastMotion2 = -1;
        btActStatus().charaOn = 1;
        btActStatus().weaponDrawn = 1;
        btActStatus().shadowOn = 1;
        edEventInfo().npcDrawShadow = 1;
        edEventInfo().npcDraw = 1;
        EdEventAllClear();
        Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 0;
        w.dungeonFloor = -1;
        if (int(edEventInfo().resetCamera) > 0)
        {
            sceVu0CopyVector(frame + 0x30, 0x1ea1d30);
            CObject_GetRotation2(0x1ea1d20, frame + 0x40);
            Float f = asFloat(*Pointer<uint32_t>(frame + 0x44)) + asFloat(edEventInfo().resetCameraAngle);
            if (f > asFloat(*Pointer<uint32_t>(0x2a1c34)))
                f -= asFloat(*Pointer<uint32_t>(0x2a1d20));
            CCameraFollow_SetAngleSoon(0x1dc45e0, f);
            CCameraFollow_SetFollow(0x1dc45e0, asFloat(*Pointer<uint32_t>(frame + 0x30)), 16.0f + asFloat(*Pointer<uint32_t>(frame + 0x34)) - 3.0f, asFloat(*Pointer<uint32_t>(frame + 0x38)));
            CCameraFollow_Step(0x1dc45e0, -1);
        }
        if (int(edEventInfo().resetCamera) < 0)
        {
            CCamera_GetPos(0x1dc48e0, frame + 0x30);
            CCamera_GetRef(0x1dc48e0, frame + 0x40);
            CCameraFollow_FollowOff(0x1dc45e0);
            CCamera_SetPos(0x1dc45e0, frame + 0x30);
            CCamera_SetRef(0x1dc45e0, frame + 0x40);
            CCameraFollow_Step(0x1dc45e0, -1);
            CCameraFollow_Step(0x1dc45e0, 1);
            CCameraFollow_FollowOn(0x1dc45e0);
            int n = frame + 0x44;
            CCameraFollow_SetHeight(0x1dc45e0, asFloat(*Pointer<uint32_t>(frame + 0x34)) - asFloat(*Pointer<uint32_t>(n)));
            int n2 = frame + 0x48;
            CCameraFollow_SetFollow(0x1dc45e0, asFloat(*Pointer<uint32_t>(frame + 0x40)), asFloat(*Pointer<uint32_t>(n)), asFloat(*Pointer<uint32_t>(n2)));
            uint64_t fptodp2 = fptodp(asFloat(*Pointer<uint32_t>(frame + 0x30)) - asFloat(*Pointer<uint32_t>(frame + 0x40)));
            CCameraFollow_SetAngleSoon(0x1dc45e0, dptofp(atan2(fptodp2, fptodp(asFloat(*Pointer<uint32_t>(frame + 0x38)) - asFloat(*Pointer<uint32_t>(n2))))));
            CCameraFollow_Step(0x1dc45e0, -1);
            CCameraFollow_Step(0x1dc45e0, 1);
        }
        w.dunCamera = 0x1dc45e0;
    }

    // int _GET_RUBY_ELEMENT(RS_STACKDATA *, int): the script gets Ruby's element this floor (dunRubyElement).
DC_FUNCTION(0x1bd010, "_GET_RUBY_ELEMENT__FP12RS_STACKDATAi", int, _GET_RUBY_ELEMENT, (int a0, int a1))
    {
        SetStack3(a0, world().dunRubyElement);
        return 1;
    }

    // void BtSystemScriptInit(): the floor's battle script started (btScriptActive 1, dunEventMode 1), the camera's
    // place kept, the events and the script's state cleared.
    DC_FUNCTION(0x1bb310, "BtSystemScriptInit__Fv", void, BtSystemScriptInit, ())
    {
        Frame<0x30> frame;
        World &w = world();
        w.dunEventMode = 1;
        w.btScriptActive = 1;
        CCamera_GetPos(w.dunCamera, frame + 0x10);
        CCamera_GetRef(w.dunCamera, frame + 0x20);
        CCameraFollow_FollowOff(0x1dc48e0);
        CCamera_SetPos(0x1dc48e0, frame + 0x10);
        CCamera_SetRef(0x1dc48e0, frame + 0x20);
        CCameraFollow_Step(0x1dc48e0, -1);
        w.dunCamera = 0x1dc48e0;
        CCameraFollow_FollowOff(w.dunCamera);
        Pointer<CDngStatusData>(w.dunStatus)->pickUpShown = 1;
        edEventInfo().projection = Float(-1.0f).bits;
        edEventInfo().camera = w.dunCamera;
        edEventInfo().player = 0x1ea1d20;
        for (int i = 0; turn(i < 6); i++)
        {
            int n = i * 33;
            Member(CNPCharacter, rootFrame, uint32_t(n * 160 + 0x1ea851c)) = 0;
        }
        edEventInfo().villagers = 0x1ea8460;
        edEventInfo().charaBlockBase = 32;
        edEventInfo().playerExtTex = 17;
        edEventInfo().villagerCount = 6;
        edEventInfo().villagerInfo = 0;
        for (int i2 = 0; turn(i2 < 8); i2++)
            Element(EdEventInfo, mesWin, uint32_t((i2 << 2) + 0x1d3d3d0)) = 0;
        edEventInfo().mesWin[1] = 0x1ebab60;
        edEventInfo().mesWin[2] = 0x1ebc320;
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        Float f;
        if (configData->messageSpeed)
            f = asFloat(*Pointer<uint32_t>(0x2a1890));
        else
            f = asFloat(*Pointer<uint32_t>(0x2a186c));
        Pointer<ClsMes>(edEventInfo().mesWin[1])->textSpeed = f.bits;
        *Pointer<uint32_t>(edEventInfo().mesWin[2] + 164) = f.bits;
        Pointer<ClsMes>(edEventInfo().mesWin[1])->textSpeedNormal = f.bits;
        *Pointer<uint32_t>(edEventInfo().mesWin[2] + 168) = f.bits;
        if (btEventInfo().fadeBetween)
            EdFadeInit();
        btEventInfo().fadeBetween = 1;
        for (int i3 = 0; turn(i3 < 32); i3++)
        {
            int n2 = i3 * 12;
            Pointer<BtObjHandle>(n2 + 0x1d56800)->frame = 0;
            Member(BtObjHandle, npc, uint32_t(n2 + 0x1d56804)) = 0;
        }
        btEventInfo().eventStarted = 0;
        btEventInfo().floorTitleOff = 0;
        btEventInfo().noResetCharaNo = 0;
        btActStatus().motion = 0;
        btActStatus().lastMotion = -1;
        btActStatus().lastMotion2 = -1;
        btActStatus().attackKind = 0;
        btActStatus().attackRunning = 0;
        btActStatus().effectState = 0;
    }

    // int _BOM_SET(RS_STACKDATA *, int): the script's bomb set (on the floor's collision data).
    DC_FUNCTION(0x1bd270, "_BOM_SET__FP12RS_STACKDATAi", int, _BOM_SET, (int a0, int a1))
    {
        Frame<0x60> frame;
        World &w = world();
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x26b300);
        sceVu0CopyVector(frame + 0x30, 0x1ea1d30);
        Member(FVector, y, frame + 0x34) = (asFloat(Member(FVector, y, frame + 0x34)) + 16.0f).bits;
        Member(FVector, z, frame + 0x38) = (asFloat(Member(FVector, z, frame + 0x38)) - 3.0f).bits;
        int dunNumber = w.dunNumber;
        int setBombEffect = SetBombEffect(frame + 0x30, 1, dunNumber * 20 + 20, asFloat(*Pointer<uint32_t>(0x2a1940)));
        if (setBombEffect != -1)
        {
            int dunCollision = w.dunCollision;
            sceVu0Normalize(frame + 0x50, frame + 0x40);
            sceVu0ScaleVectorXYZ(dunCollision + setBombEffect * 160 + 32, frame + 0x50, asFloat(*Pointer<uint32_t>(0x2a1940)));
        }
        btActStatus().bombWait = 30;
        return 1;
    }

    // int _SET_STATUS_ERR(RS_STACKDATA *, int): the script's status error set.
    DC_FUNCTION(0x1bd370, "_SET_STATUS_ERR__FP12RS_STACKDATAi", int, _SET_STATUS_ERR, (int a0, int a1))
    {
        Frame<0x20> frame;
        BtSetStatusErr(GetStackInt2(a0));
        sceVu0CopyVector(frame + 0x10, 0x1ea1d30);
        Member(FVector, y, frame + 0x14) = (asFloat(Member(FVector, y, frame + 0x14)) + 16.0f).bits;
        CCollisionData_Set(world().dunCollision, frame + 0x10, 2, 2, 5.0f, 0.0f, 1, 2, 0, 0);
        return 1;
    }

    // int _GET_PIERO_ITEM(RS_STACKDATA *, int): the script's Piero item got (by dunNumber).
    DC_FUNCTION(0x1bd790, "_GET_PIERO_ITEM__FP12RS_STACKDATAi", int, _GET_PIERO_ITEM, (int a0, int a1))
    {
        Frame<0x30> frame;
        World &w = world();
        GetPieroItem(w.dunNumber, w.btUraDungeon, frame + 0x28, frame + 0x2c);
        SetStack3(a0, Member(GetPieroItemScriptFrame, item0, frame + 0x28));
        SetStack3(a0 + 8, Member(GetPieroItemScriptFrame, item1, frame + 0x2c));
        return 1;
    }

    // int GET_FLOOR_LEVEL(RS_STACKDATA *, int): the script command that pushes the floor now (the dungeon's status
    // (UserStatus, dunStatus: the CDngStatusData in the save data)).
    DC_FUNCTION(0x1bba00, "_GET_FLOOR_LEVEL__FP12RS_STACKDATAi", int, _GET_FLOOR_LEVEL, (int a0, int a1))
    {
        SetStack3(a0, int8_t(Pointer<CDngStatusData>(world().dunStatus)->floor));
        return 1;
    }

    // int SET_FLOOR_LEVEL(RS_STACKDATA *, int): the floor set (SetNowFloor).
    DC_FUNCTION(0x1bba30, "_SET_FLOOR_LEVEL__FP12RS_STACKDATAi", int, _SET_FLOOR_LEVEL, (int a0, int a1))
    {
        int stackInt2 = GetStackInt2(a0);
        CDngStatusData_SetNowFloor(world().dunStatus, stackInt2);
        return 1;
    }

    // int GET_OLD_FLOOR_LEVEL(RS_STACKDATA *, int): the last floor pushed.
    DC_FUNCTION(0x1bba70, "_GET_OLD_FLOOR_LEVEL__FP12RS_STACKDATAi", int, _GET_OLD_FLOOR_LEVEL, (int a0, int a1))
    {
        SetStack3(a0, int8_t(Pointer<CDngStatusData>(world().dunStatus)->lastFloor));
        return 1;
    }

    // int CHECK_EVENT_FLG(RS_STACKDATA *, int): the active character's event flag pushed (ChkEventFlag).
    DC_FUNCTION(0x1bbbc0, "_CHECK_EVENT_FLG__FP12RS_STACKDATAi", int, _CHECK_EVENT_FLG, (int a0, int a1))
    {
        int stackInt2 = GetStackInt2(a0);
        SetStack3(a0 + 8, CUserStatus_ChkEventFlag(world().dunStatus, stackInt2));
        return 1;
    }

    // int SET_EVENT_FLG(RS_STACKDATA *, int): an event flag set.
    DC_FUNCTION(0x1bbc10, "_SET_EVENT_FLG__FP12RS_STACKDATAi", int, _SET_EVENT_FLG, (int a0, int a1))
    {
        int stackInt2 = GetStackInt2(a0);
        int stackInt22 = GetStackInt2(a0 + 8);
        int dunStatus = world().dunStatus;
        if (stackInt2 < 0)
            return 1;
        if (stackInt2 >= 50)
            return 1;
        Pointer<CDngStatusData>(stackInt2 + dunStatus)->eventFlags[0] = stackInt22;
        return 1;
    }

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
        r[1].ud[0] = sx(r[3].uw[0] + 0x10000u);
        DC_MEMBER(CDngStatusData, limitZone, call.ram, r[1].uw[0] - 0x74f0) = 0xffffffff;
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
    DC_FUNCTION(0x1bc7f0, "_CHK_ATRA_HAVE__FP12RS_STACKDATAi", int, _CHK_ATRA_HAVE, (int a0, int a1))
    {
        World &w = world();
        int stackInt2 = GetStackInt2(a0);
        int atraTipNowHave = GetAtraTipNowHave(stackInt2, int8_t(Pointer<CDngStatusData>(w.dunStatus)->dungeon));
        printf(int(0x29bd28), stackInt2, int(int8_t(Pointer<CDngStatusData>(w.dunStatus)->dungeon)), atraTipNowHave);
        SetStack3(a0 + 8, atraTipNowHave);
        return 1;
    }

    // int GET_NOW_USER_ID(RS_STACKDATA *, int): the active character pushed.
    DC_FUNCTION(0x1bc990, "_GET_NOW_USER_ID__FP12RS_STACKDATAi", int, _GET_NOW_USER_ID, (int a0, int a1))
    {
        int chara = int8_t(Pointer<CDngStatusData>(world().dunStatus)->chara);
        printf(int(0x29bd38), chara);
        SetStack3(a0, chara);
        return 1;
    }

    // int SET_LIMMIT_ZONE(RS_STACKDATA *, int): the floor's restriction zone set, its sound loaded.
    DC_FUNCTION(0x1bcf30, "_SET_LIMMIT_ZONE__FP12RS_STACKDATAi", int, _SET_LIMMIT_ZONE, (int a0, int a1))
    {
        int stackInt2 = GetStackInt2(a0);
        Pointer<CDngStatusData>(world().dunStatus)->limitZone = stackInt2;
        SndSPSeLoad(27);
        return 1;
    }

    // int SET_DEAD_FLAG(RS_STACKDATA *, int): the dungeon's dead flag set (SetDead).
    DC_FUNCTION(0x1bcf70, "_SET_DEAD_FLAG__FP12RS_STACKDATAi", int, _SET_DEAD_FLAG, (int a0, int a1))
    {
        CDngStatusData_SetDead(world().dunStatus);
        return 1;
    }

    // int SET_RES_LIMMIT_ZONE(RS_STACKDATA *, int): the restriction zone set again (SetResLimmitZone).
    DC_FUNCTION(0x1bd090, "_SET_RES_LIMMIT_ZONE__FP12RS_STACKDATAi", int, _SET_RES_LIMMIT_ZONE, (int a0, int a1))
    {
        World &w = world();
        CDngStatusData_SetResLimmitZone(w.dunStatus);
        if (Pointer<CDngStatusData>(w.dunStatus)->limitZone == 0xffffffff)
            return 1;
        SndSPSeLoad(27);
        return 1;
    }

    // int CLEAR_DEAMON_SHAFT(RS_STACKDATA *, int): the Demon Shaft marked cleared.
    DC_FUNCTION(0x1bd0e0, "_CLEAR_DEAMON_SHAFT__FP12RS_STACKDATAi", int, _CLEAR_DEAMON_SHAFT, (int a0, int a1))
    {
        CDngStatusData_ClearDeamonShaft(world().dunStatus);
        return 1;
    }

    // int GET_MAP_CODE(RS_STACKDATA *, int): the dungeon's map code pushed.
    DC_FUNCTION(0x1bd5a0, "_GET_MAP_CODE__FP12RS_STACKDATAi", int, _GET_MAP_CODE, (int a0, int a1))
    {
        SetStack3(a0, int8_t(Pointer<CDngStatusData>(world().dunStatus)->dungeon) + 1);
        return 1;
    }

    // int GET_CHR_ID(RS_STACKDATA *, int): the active character's id pushed.
    DC_FUNCTION(0x1e4870, "_GET_CHR_ID__FP12RS_STACKDATAi", int, _GET_CHR_ID, (int a0, int a1))
    {
        SetStack5(a0, int8_t(Pointer<CDngStatusData>(world().dunStatus)->chara));
        return 1;
    }

    // int GUARD_SEARCH(RS_STACKDATA *, int): whether the player faces a point within reach (the guard's search).
    DC_FUNCTION(0x1e6200, "_GUARD_SEARCH__FP12RS_STACKDATAi", int, _GUARD_SEARCH, (int a0, int a1))
    {
        Frame<0x70> frame;
        World &w = world();
        int currentUnit = Pointer<CMonstorUnit>(w.nowMonstorUnit)->currentUnit;
        sceVu0CopyVector(frame + 0x40, 0x1ea1d30);
        Pointer<MonsterModel> monsterModel(w.nowMonstorUnit + currentUnit * 13584 + 0x1fcd0);
        callAt<void>(Pointer<CCharacterVtbl>(monsterModel->charas[0].vtable)->getPositionPtr, int(monsterModel.address), int(frame + 0x50));
        Float distVector2 = DistVector2(frame + 0x40, frame + 0x50);
        Pointer<FVector>(frame + 0x60)->x = (asFloat(Pointer<FVector>(frame + 0x50)->x) - asFloat(Pointer<FVector>(frame + 0x40)->x)).bits;
        Member(FVector, y, frame + 0x64) = 0;
        Member(FVector, z, frame + 0x68) = (asFloat(Member(FVector, z, frame + 0x58)) - asFloat(Member(FVector, z, frame + 0x48))).bits;
        Member(FVector, w, frame + 0x6c) = Float(1.0f).bits;
        int n = frame + 0x60;
        sceVu0Normalize(n, n);
        uint64_t fptodp2 = fptodp(sceVu0InnerProduct(0x1dc4540, frame + 0x60));
        if (game_dpfge(fptodp2, *Pointer<uint64_t>(0x2a1810)))
            btActStatus().sinceAttack = 3600;
        int n2 = a0 + 8;
        SetStack5(a0, btActStatus().sinceAttack);
        SetStack6(n2, distVector2);
        SetStack5(n2 + 8, int8_t(Pointer<CDngStatusData>(w.dunStatus)->chara));
        return 1;
    }

    // int GET_USER_STATUS(RS_STACKDATA *, int): one of the active character's values pushed (life, max life...).
    DC_FUNCTION(0x1e64f0, "_GET_USER_STATUS__FP12RS_STACKDATAi", int, _GET_USER_STATUS, (int a0, int a1))
    {
        World &w = world();
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        Pointer<CDngStatusData> dunStatus(w.dunStatus);
        int chara = int8_t(dunStatus->chara);
        int statusTimers = 0;
        if (dunStatus->statusErrors[chara] && stackInt3)
            statusTimers = int16_t(dunStatus->statusTimers[chara]);
        SetStack5(n, statusTimers);
        return 1;
    }

    // int GetPieroItem(int, int, int *, int *): the clown's prize item picked.
    DC_FUNCTION(0x1bfab0, "GetPieroItem__FiiPiPi", void, GetPieroItem, (int a0, int a1, int a2, int a3))
    {
        Pointer<PieroPrizeSet> prizes(Element(DunPrizeTables, prizes, uint32_t(((a0 + a1 * 7) << 2) + 0x279cf0)));
        int n = a0 << 2;
        int chances = Element(DunPrizeTables, chances, uint32_t(n + 0x279d30));
        if (int8_t(Pointer<CDngStatusData>(world().dunStatus)->floor) < int(Element(DunPrizeTables, deepFloors, uint32_t(n + 0x279d70))))
        {
            int count0 = Pointer<PieroPrizes>(prizes.address)->shallow.count0;
            int count1 = Pointer<PieroPrizes>(prizes.address)->shallow.count1;
            int fptosi2 = -1;
            int fptosi3 = -1;
            while (turn(fptosi2 == -1))
            {
                fptosi2 = fptosi(Float(count0) * Float(rand()) / 2.1474836e+09f);
                if (fptosi2 >= count0)
                    fptosi2 = 0;
                int fptosi4 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                if (int16_t(*Pointer<uint16_t>((prizes->items0[fptosi2] << 1) + chances - 2)) >= fptosi4)
                    fptosi2 = -1;
            }
            for (;;)
            {
                if (fptosi3 != -1)
                {
                    *Pointer<uint32_t>(a2) = prizes->items0[fptosi2];
                    *Pointer<uint32_t>(a3) = prizes->items1[fptosi3];
                    return;
                }
                loopTurned();
                fptosi3 = fptosi(Float(count1) * Float(rand()) / 2.1474836e+09f);
                if (fptosi3 >= count1)
                    fptosi3 = 0;
                int fptosi5 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                if (int16_t(*Pointer<uint16_t>((prizes->items1[fptosi3] << 1) + chances - 2)) >= fptosi5)
                    fptosi3 = -1;
            }
        }
        int count02 = Pointer<PieroPrizes>(prizes.address)->deep.count0;
        int count12 = Pointer<PieroPrizes>(prizes.address)->deep.count1;
        int fptosi6 = -1;
        int fptosi7 = -1;
        while (turn(fptosi6 == -1))
        {
            fptosi6 = fptosi(Float(count02) * Float(rand()) / 2.1474836e+09f);
            if (fptosi6 >= count02)
                fptosi6 = 0;
            int fptosi8 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
            if (int16_t(*Pointer<uint16_t>((prizes->items0[fptosi6 + 130] << 1) + chances - 2)) >= fptosi8)
                fptosi6 = -1;
        }
        for (;;)
        {
            if (fptosi7 != -1)
            {
                *Pointer<uint32_t>(a2) = prizes->items0[fptosi6 + 130];
                *Pointer<uint32_t>(a3) = prizes->items1[fptosi7 + 130];
                return;
            }
            loopTurned();
            fptosi7 = fptosi(Float(count12) * Float(rand()) / 2.1474836e+09f);
            if (fptosi7 >= count12)
                fptosi7 = 0;
            int fptosi9 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
            if (int16_t(*Pointer<uint16_t>((prizes->items1[fptosi7 + 130] << 1) + chances - 2)) >= fptosi9)
                fptosi7 = -1;
        }
    }

    // int _GET_OBJHDL(RS_STACKDATA *, int): the script's GET_OBJHDL: an object's handle on the floor map.
    DC_FUNCTION(0x1bbc80, "_GET_OBJHDL__FP12RS_STACKDATAi", int, _GET_OBJHDL, (int a0, int a1))
    {
        World &w = world();
        int n = a0 + 8;
        int stackInt2 = GetStackInt2(a0);
        int stackInt22 = GetStackInt2(n);
        int stackString2 = GetStackString2(n + 8);
        Pointer<BtObjHandle> objHDL(GetObjHDL(stackInt2));
        if (stackInt22 != -1)
        {
            int searchFrame = CDungeonParts_GetSearchFrame(w.nowDngMap + stackInt22 * 464 + 1168, stackString2);
            if (searchFrame)
            {
                objHDL->frame = searchFrame;
                objHDL->kind = 0;
                return 1;
            }
            printf(int(0x29bcd0), stackString2);
            objHDL->frame = 0;
            objHDL->kind = 0;
            return 1;
        }
        int frameSearch = CDungeonMap_GetFrameSearch(w.nowDngMap, stackString2);
        if (frameSearch)
        {
            objHDL->frame = frameSearch;
            objHDL->kind = 0;
            return 1;
        }
        printf(int(0x29bd00), stackString2);
        objHDL->frame = 0;
        objHDL->kind = 0;
        return 1;
    }

    // int _GET_NPC_OBJHDL(RS_STACKDATA *, int): the script's GET_NPC_OBJHDL.
    DC_FUNCTION(0x1bcb30, "_GET_NPC_OBJHDL__FP12RS_STACKDATAi", int, _GET_NPC_OBJHDL, (int a0, int a1))
    {
        World &w = world();
        int stackInt2 = GetStackInt2(a0);
        int stackInt22 = GetStackInt2(a0 + 8);
        Pointer<BtObjHandle> objHDL(GetObjHDL(stackInt2));
        if (stackInt22 < 0 || stackInt22 >= 4)
        {
            printf(int(0x29bd48));
            return 1;
        }
        Pointer<DngNpc> dngNpc(w.nowDngMap + stackInt22 * 4912 + 48624);
        if (dngNpc->chara.rootFrame)
        {
            objHDL->npc = dngNpc.address;
            objHDL->kind = 1;
        }
        else
        {
            objHDL->npc = 0;
            objHDL->kind = 1;
        }
        return 1;
    }

    // int _SET_MOTION_OBJHDL(RS_STACKDATA *, int): the script's SET_MOTION_OBJHDL: an object's motion.
    DC_FUNCTION(0x1bcc00, "_SET_MOTION_OBJHDL__FP12RS_STACKDATAi", int, _SET_MOTION_OBJHDL, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt2 = GetStackInt2(a0);
        int n2 = n + 8;
        int stackInt22 = GetStackInt2(n);
        int fptosi2 = -1;
        int stackInt23 = 0;
        if (a1 >= 3)
        {
            int n3 = n2;
            n2 = n3 + 8;
            fptosi2 = fptosi(GetStackFloat2(n3));
        }
        if (a1 >= 4)
            stackInt23 = GetStackInt2(n2);
        int nowDngMap = world().nowDngMap;
        if (!Member(DngNpc, chara.rootFrame, uint32_t(stackInt2 * 4912 + nowDngMap + 48812)))
            return 1;
        if (a1 < 3)
            CDungeonMap_NPCSetMotion(nowDngMap, stackInt2, stackInt22);
        else
            CDungeonMap_NPCSetMotion2(nowDngMap, stackInt2, stackInt22, Float(fptosi2), stackInt23);
        return 1;
    }

    // int _SET_NPC_ON_OFF(RS_STACKDATA *, int): the script's SET_NPC_ON_OFF.
    DC_FUNCTION(0x1bcd40, "_SET_NPC_ON_OFF__FP12RS_STACKDATAi", int, _SET_NPC_ON_OFF, (int a0, int a1))
    {
        int stackInt2 = GetStackInt2(a0);
        int stackInt22 = GetStackInt2(a0 + 8);
        int n = stackInt2 * 4912 + world().nowDngMap;
        if (!Member(DngNpc, chara.rootFrame, uint32_t(n + 48812)))
            return 1;
        Member(DngNpc, on, uint32_t(n + 53192)) = stackInt22;
        return 1;
    }

    // int _GET_GATEKEY_NO(RS_STACKDATA *, int): the script's GET_GATEKEY_NO.
    DC_FUNCTION(0x1bcdd0, "_GET_GATEKEY_NO__FP12RS_STACKDATAi", int, _GET_GATEKEY_NO, (int a0, int a1))
    {
        SetStack3(a0, Pointer<DngMap>(world().nowDngMap)->gateKeyNo);
        return 1;
    }

    // int _GET_ITEM_TRAPID(RS_STACKDATA *, int): the script's GET_ITEM_TRAPID.
    DC_FUNCTION(0x1bd1e0, "_GET_ITEM_TRAPID__FP12RS_STACKDATAi", int, _GET_ITEM_TRAPID, (int a0, int a1))
    {
        SetStack3(a0, Member(DngTreasureBox, itemTrap, uint32_t((btEventInfo().itemTrapBox << 6) + world().nowDngMap + 46736)));
        return 1;
    }

    // int _RESET_ITEM_TRAP(RS_STACKDATA *, int): the script's RESET_ITEM_TRAP.
    DC_FUNCTION(0x1bd230, "_RESET_ITEM_TRAP__FP12RS_STACKDATAi", int, _RESET_ITEM_TRAP, (int a0, int a1))
    {
        Member(DngTreasureBox, itemTrap, uint32_t((btEventInfo().itemTrapBox << 6) + world().nowDngMap + 46736)) = 0;
        btEventInfo().itemTrapBox = 0;
        return 1;
    }

    // int _SET_ATRA(RS_STACKDATA *, int): the script's SET_ATRA: the floor's Atla.
    DC_FUNCTION(0x1bc880, "_SET_ATRA__FP12RS_STACKDATAi", int, _SET_ATRA, (int a0, int a1))
    {
        Frame<0x20> frame;
        int n = a0 + 8;
        Pointer<FVector>(frame + 0x10)->x = GetStackFloat2(a0).bits;
        int n2 = n + 8;
        Member(FVector, y, frame + 0x14) = GetStackFloat2(n).bits;
        Member(FVector, z, frame + 0x18) = GetStackFloat2(n2).bits;
        Member(FVector, w, frame + 0x1c) = Float(1.0f).bits;
        int stackInt2 = GetStackInt2(n2 + 8);
        CDungeonMap_SetAtraBoll(world().nowDngMap, frame + 0x10, stackInt2);
        return 1;
    }

    // int _SET_IBOX(RS_STACKDATA *, int): the script's SET_IBOX: an item box.
    DC_FUNCTION(0x1bc900, "_SET_IBOX__FP12RS_STACKDATAi", int, _SET_IBOX, (int a0, int a1))
    {
        Frame<0x20> frame;
        int n = a0 + 8;
        Pointer<FVector>(frame + 0x10)->x = GetStackFloat2(a0).bits;
        int n2 = n + 8;
        Member(FVector, y, frame + 0x14) = GetStackFloat2(n).bits;
        Member(FVector, z, frame + 0x18) = GetStackFloat2(n2).bits;
        Member(FVector, w, frame + 0x1c) = Float(1.0f).bits;
        int stackInt2 = GetStackInt2(n2 + 8);
        CDungeonMap_SetTreasureBox(world().nowDngMap, frame + 0x10, stackInt2, 1, 0);
        return 1;
    }

    // int _SET_IBOX_ANGLE(RS_STACKDATA *, int): the script's SET_IBOX_ANGLE.
    DC_FUNCTION(0x1bd6f0, "_SET_IBOX_ANGLE__FP12RS_STACKDATAi", int, _SET_IBOX_ANGLE, (int a0, int a1))
    {
        Float stackFloat2 = GetStackFloat2(a0);
        Member(DngTreasureBox, angle, uint32_t((btEventInfo().itemTrapBox << 6) + world().nowDngMap + 46732)) = stackFloat2.bits;
        return 1;
    }

    // int _SET_IBOX_FINISH(RS_STACKDATA *, int): the script's SET_IBOX_FINISH.
    DC_FUNCTION(0x1bd740, "_SET_IBOX_FINISH__FP12RS_STACKDATAi", int, _SET_IBOX_FINISH, (int a0, int a1))
    {
        World &w = world();
        Member(DngTreasureBox, angle, uint32_t((btEventInfo().itemTrapBox << 6) + w.nowDngMap + 46732)) = Float(-30.0f).bits;
        Member(DngTreasureBox, closed, uint32_t((btEventInfo().itemTrapBox << 6) + w.nowDngMap + 46724)) = 0;
        return 1;
    }

    // int _SET_RANDOM_MAP(RS_STACKDATA *, int): the script's SET_RANDOM_MAP.
    DC_FUNCTION(0x1bc580, "_SET_RANDOM_MAP__FP12RS_STACKDATAi", int, _SET_RANDOM_MAP, (int a0, int a1))
    {
        if (Pointer<DngMap>(world().nowDngMap)->mapNumber == 1)
        {
            BtCleatRandomMap();
            return 1;
        }
        BtCleatFreeMap();
        return 1;
    }

    // GetStackInt(RS_STACKDATA *): it calls fptosi.
    DC_FUNCTION(0x1bb930, "GetStackInt__FP12RS_STACKDATA", int, GetStackInt2, (Pointer<ScriptStackData> a0))
    {
        if (a0->type == 1)
            return fptosi(asFloat(a0->value));
        return a0->value;
    }

    // GetStackString(RS_STACKDATA *): a leaf (no calls).
    DC_FUNCTION(0x1bb9b0, "GetStackString__FP12RS_STACKDATA", int, GetStackString2, (Pointer<ScriptStackData> a0))
    {
        return a0->value;
    }

    // SetStack(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bb9c0, "SetStack__FP12RS_STACKDATAi", void, SetStack3, (Pointer<ScriptStackData> a0, int a1))
    {
        if (a0->type != 3)
            return;
        Pointer<ScriptStackData>(a0->value)->value = a1;
    }

    // _STOP_SND_NOW(RS_STACKDATA *, int): it calls GetStackInt, SndSeStop.
    DC_FUNCTION(0x1e4830, "_STOP_SND_NOW__FP12RS_STACKDATAi", int, _STOP_SND_NOW, (int a0, int a1))
    {
        SndSeStop(GetStackInt3(a0), 0);
        return 1;
    }

    // GetStackFloat(RS_STACKDATA *): a leaf (no calls).
    DC_FUNCTION(0x1bb980, "GetStackFloat__FP12RS_STACKDATA", Float, GetStackFloat2, (Pointer<ScriptStackData> a0))
    {
        if (!a0->type)
            return Float(int(a0->value));
        return asFloat(a0->value);
    }

    // SetStack(RS_STACKDATA *, float): a leaf (no calls).
    DC_FUNCTION(0x1bb9e0, "SetStack__FP12RS_STACKDATAf", void, SetStack4, (Pointer<ScriptStackData> a0, Float a1))
    {
        if (a0->type != 3)
            return;
        Pointer<ScriptStackData>(a0->value)->value = a1.bits;
    }

    // CWeaponElement::Draw_Wind(): it calls CTextureManager::GetTexture, sceVu0CopyVector, sceVu0UnitMatrix,
    // sceVu0RotMatrixY, sceVu0ApplyMatrix, MGRotTransPers3DSprite, fptoui, set3DSprite.
    DC_FUNCTION(0x1b9880, "Draw_Wind__14CWeaponElementFv", void, CWeaponElement_Draw_Wind, (Pointer<CWeaponElement> self))
    {
        Frame<0x190> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29bc88, -1);
        sceVu0CopyVector(frame + 0xe0, self->anchor);
        Member(FVector, w, frame + 0xfc) = Float(1.0f).bits;
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            int cells = int16_t(self->cells[i]);
            int n = i << 2;
            Pointer<CWeaponElement> weaponElement(n + self.address);
            int n2 = weaponElement.address + 1312;
            if (asFloat(weaponElement->alphas[0]) > 0.0f)
            {
                Float f = asFloat(self->sizeScale) * (asFloat(weaponElement->sizes[0]) * asFloat(weaponElement->scales[0]));
                sceVu0UnitMatrix(frame + 0x100);
                sceVu0RotMatrixY(frame + 0x140, frame + 0x100, asFloat(Pointer<CWeaponElement>(n + self.address)->angles[0]));
                sceVu0ApplyMatrix(frame + 0xf0, frame + 0x140, self.address + (i << 4) + 32);
                Pointer<FVector>(frame + 0xf0)->x = (asFloat(Pointer<FVector>(frame + 0xf0)->x) + asFloat(Pointer<FVector>(frame + 0xe0)->x)).bits;
                Member(FVector, y, frame + 0xf4) = (asFloat(Member(FVector, y, frame + 0xf4)) + asFloat(Member(FVector, y, frame + 0xe4))).bits;
                Member(FVector, z, frame + 0xf8) = (asFloat(Member(FVector, z, frame + 0xf8)) + asFloat(Member(FVector, z, frame + 0xe8))).bits;
                int n3 = frame + 0xd0;
                if (MGRotTransPers3DSprite(frame + 0xa0, n3, frame + 0xf0, f, f / 2.0f, 0) == 1)
                {
                    int n4 = frame + 0xb0;
                    *Pointer<uint32_t>(n4) = *Pointer<uint32_t>(n3);
                    *Pointer<uint32_t>(frame + 0xb4) = Member(IntVector, y, frame + 0xa4);
                    *Pointer<uint32_t>(frame + 0xb8) = Member(IntVector, z, frame + 0xa8);
                    int n5 = frame + 0xc0;
                    *Pointer<uint32_t>(n5) = Pointer<IntVector>(frame + 0xa0)->x;
                    *Pointer<uint32_t>(frame + 0xc4) = *Pointer<uint32_t>(frame + 0xd4);
                    *Pointer<uint32_t>(frame + 0xc8) = *Pointer<uint32_t>(frame + 0xd8);
                    Pointer<IntRect>(frame + 0x180)->x = Float(Float::raw(0x60)).bits;
                    Member(IntRect, y, frame + 0x184) = cells;
                    Member(IntRect, w, frame + 0x188) = Float(Float::raw(0x40)).bits;
                    Member(IntRect, h, frame + 0x18c) = Float(Float::raw(0x30)).bits;
                    set3DSprite2(0, texture2, frame + 0x180, frame + 0xa0, n4, n5, n3, fptoui(asFloat(Element(CWeaponElement, alphas, uint32_t(n2)))));
                }
            }
            i++;
        }
    }

    // CWeaponElement::Init_Fire(float *): it calls fptosi, fptodp, dpadd, dptofp, sceVu0CopyVector, rand.
    DC_FUNCTION(0x1b9ac0, "Init_Fire__14CWeaponElementFPf", int, CWeaponElement_Init_Fire, (Pointer<CWeaponElement> self, int a1))
    {
        self->count = fptosi(12.0f * asFloat(self->power)) + 2;
        self->emitTime = fptosi(20.0f * asFloat(self->power)) + 10;
        self->emitInterval = 6 - fptosi(3.0f * asFloat(self->power));
        self->emitWait = 0;
        self->cellTimer = 4;
        uint64_t fptodp2 = fptodp(asFloat(*Pointer<uint32_t>(0x2a1b5c)) * asFloat(self->power));
        Float dptofp2 = dptofp(dpadd(*Pointer<uint64_t>(0x2a1858), fptodp2));
        self->spread = (asFloat(self->spread) * dptofp2).bits;
        int fptosi2 = 0x3f000000;
        self->sizeScale = (0.5f + asFloat(*Pointer<uint32_t>(0x2a18c4)) * asFloat(self->power)).bits;
        sceVu0CopyVector(self.address + 16, a1);
        for (int i = 0; turn(i < 32); i++)
        {
            Pointer<CWeaponElement> weaponElement((i << 2) + self.address);
            weaponElement->scales[0] = 0;
            weaponElement->alphas[0] = 0;
        }
        int i2 = 0;
        for (;;)
        {
            if (i2 >= int16_t(self->count))
                return fptosi2;
            loopTurned();
            Float f = 2.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
            int n = i2 << 2;
            Pointer<CWeaponElement> weaponElement2(n + self.address);
            weaponElement2->sizes[0] = f.bits;
            weaponElement2->scales[0] = Float(1.0f).bits;
            Pointer<CWeaponElement>(n + self.address)->alphas[0] = (1.0f + 48.0f * Float(rand()) / 2.1474836e+09f).bits;
            int n2 = i2 << 1;
            Pointer<CWeaponElement>(n2 + self.address)->fading[0] = 0;
            Float spread = asFloat(self->spread);
            Float f2 = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
            int n3 = i2 << 4;
            Pointer<FVector>(n3 + self.address + 32)->x = f2.bits;
            Float spread2 = asFloat(self->spread);
            Member(FVector, y, uint32_t(n3 + self.address + 36)) = (spread2 * Float(rand()) / 2.1474836e+09f - spread2 / 2.0f).bits;
            Float spread3 = asFloat(self->spread);
            Float f3 = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
            int n4 = n3 + self.address;
            Member(FVector, z, uint32_t(n4 + 40)) = f3.bits;
            Member(FVector, w, uint32_t(n4 + 44)) = Float(1.0f).bits;
            fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
            Pointer<CWeaponElement>(n2 + self.address)->cells[0] = fptosi2 * 48;
            i2++;
        }
    }

    // CWeaponElement::Step_Fire(): it calls rand, fptosi.
    DC_FUNCTION(0x1b9e20, "Step_Fire__14CWeaponElementFv", void, CWeaponElement_Step_Fire, (Pointer<CWeaponElement> self))
    {
        int i, i2, n, n2, rand2, n3, n4, fptosi2, n5, emitTime;
        int i3, n6, n7, n8, n9, n10, fptosi3;
        Pointer<CWeaponElement> weaponElement, weaponElement2, weaponElement3, weaponElement4, weaponElement5;
        Float f, f2, f3, f4, spread, f5, spread2, spread3, f6, f7;
        i = 0;
        for (i2 = 0; turn(i2 < 32); i2++)
        {
            n = i2 << 2;
            weaponElement = Pointer<CWeaponElement>(n + self.address);
            n2 = weaponElement.address + 1312;
            if (asFloat(weaponElement->alphas[0]) <= 0.0f)
                i++;
            else
            {
                rand2 = rand();
                n3 = (i2 << 4) + self.address;
                Member(FVector, y, uint32_t(n3 + 36)) = (asFloat(Member(FVector, y, uint32_t(n3 + 36))) + (asFloat(*Pointer<uint32_t>(0x2a1c04)) + asFloat(*Pointer<uint32_t>(0x2a1d34)) * Float(rand2) / 2.1474836e+09f)).bits;
                weaponElement2 = Pointer<CWeaponElement>(n + self.address);
                n4 = weaponElement2.address + 1184;
                f = asFloat(weaponElement2->scales[0]) - asFloat(*Pointer<uint32_t>(0x2a1c04));
                weaponElement2->scales[0] = f.bits;
                if (f <= 0.0f)
                {
                    Element(CWeaponElement, scales, uint32_t(n4)) = 0;
                    Element(CWeaponElement, alphas, uint32_t(n2)) = 0;
                }
                if (int16_t(self->cellTimer) == 4)
                {
                    fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                    self->cells[i2] = fptosi2 * 48;
                }
                weaponElement3 = Pointer<CWeaponElement>((i2 << 1) + self.address);
                n5 = weaponElement3.address + 1722;
                if (weaponElement3->fading[0])
                {
                    f2 = asFloat(Element(CWeaponElement, alphas, uint32_t(n2))) - 8.0f;
                    Element(CWeaponElement, alphas, uint32_t(n2)) = f2.bits;
                    if (f2 <= 0.0f)
                        Element(CWeaponElement, alphas, uint32_t(n2)) = 0;
                }
                else
                {
                    f3 = asFloat(Element(CWeaponElement, alphas, uint32_t(n2))) + 16.0f;
                    Element(CWeaponElement, alphas, uint32_t(n2)) = f3.bits;
                    if (f3 >= 128.0f)
                        Element(CWeaponElement, fading, uint32_t(n5)) = 1;
                }
            }
        }
        self->cellTimer--;
        if (!self->cellTimer)
            self->cellTimer = 4;
        emitTime = int16_t(self->emitTime);
        if (emitTime > 0)
        {
            self->emitTime = emitTime - 1;
            self->emitWait--;
            if (int16_t(self->emitWait) <= 0)
            {
                i3 = 0;
                for (;;)
                {
                    if (i3 >= 32)
                        goto L1;
                    loopTurned();
                    n6 = i3 << 2;
                    weaponElement4 = Pointer<CWeaponElement>(n6 + self.address);
                    n7 = weaponElement4.address + 1312;
                    if (0.0f == asFloat(weaponElement4->alphas[0]))
                        break;
                    i3++;
                }
                f4 = 2.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
                weaponElement5 = Pointer<CWeaponElement>(n6 + self.address);
                weaponElement5->sizes[0] = f4.bits;
                weaponElement5->scales[0] = Float(1.0f).bits;
                Element(CWeaponElement, alphas, uint32_t(n7)) = (1.0f + 48.0f * Float(rand()) / 2.1474836e+09f).bits;
                n8 = i3 << 1;
                Pointer<CWeaponElement>(n8 + self.address)->fading[0] = 0;
                spread = asFloat(self->spread);
                f5 = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
                n9 = i3 << 4;
                Pointer<FVector>(n9 + self.address + 32)->x = f5.bits;
                spread2 = asFloat(self->spread);
                Member(FVector, y, uint32_t(n9 + self.address + 36)) = (spread2 * Float(rand()) / 2.1474836e+09f - spread2 / 2.0f).bits;
                spread3 = asFloat(self->spread);
                f6 = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
                n10 = n9 + self.address;
                Member(FVector, z, uint32_t(n10 + 40)) = f6.bits;
                Member(FVector, w, uint32_t(n10 + 44)) = Float(1.0f).bits;
                fptosi3 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                Pointer<CWeaponElement>(n8 + self.address)->cells[0] = fptosi3 * 48;
                f7 = Float(rand());
                self->emitWait = fptosi(Float(int16_t(self->emitInterval)) * f7 / 2.1474836e+09f) + 1;
            }
        }
    L1:
        if (i < 32)
            return;
        self->active = 0;
    }

    // CWeaponElement::Draw_Fire(): it calls CTextureManager::GetTexture, sceVu0CopyVector, MGRotTransPers3DSprite,
    // fptoui, set3DSprite.
    DC_FUNCTION(0x1ba300, "Draw_Fire__14CWeaponElementFv", void, CWeaponElement_Draw_Fire, (Pointer<CWeaponElement> self))
    {
        Frame<0x100> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29bc88, -1);
        sceVu0CopyVector(frame + 0xd0, self.address + 16);
        Member(FVector, w, frame + 0xec) = Float(1.0f).bits;
        int i = 0;
        for (;;)
        {
            if (i >= 32)
                return;
            loopTurned();
            int cells = int16_t(self->cells[i]);
            Pointer<CWeaponElement> weaponElement((i << 2) + self.address);
            int n = weaponElement.address + 1312;
            if (asFloat(weaponElement->alphas[0]) > 0.0f)
            {
                Float f = asFloat(self->sizeScale) * (asFloat(weaponElement->sizes[0]) * asFloat(weaponElement->scales[0]));
                int n2 = (i << 4) + self.address;
                Pointer<FVector>(frame + 0xe0)->x = (asFloat(Pointer<FVector>(frame + 0xd0)->x) + asFloat(Pointer<FVector>(n2 + 32)->x)).bits;
                Member(FVector, y, frame + 0xe4) = (asFloat(Member(FVector, y, frame + 0xd4)) + asFloat(Member(FVector, y, uint32_t(n2 + 36)))).bits;
                Member(FVector, z, frame + 0xe8) = (asFloat(Member(FVector, z, frame + 0xd8)) + asFloat(Member(FVector, z, uint32_t(n2 + 40)))).bits;
                int n3 = frame + 0xc0;
                if (MGRotTransPers3DSprite(frame + 0x90, n3, frame + 0xe0, f, f / 2.0f, 0) == 1)
                {
                    int n4 = frame + 0xa0;
                    *Pointer<uint32_t>(n4) = *Pointer<uint32_t>(n3);
                    *Pointer<uint32_t>(frame + 0xa4) = Member(IntVector, y, frame + 0x94);
                    *Pointer<uint32_t>(frame + 0xa8) = Member(IntVector, z, frame + 0x98);
                    int n5 = frame + 0xb0;
                    *Pointer<uint32_t>(n5) = Pointer<IntVector>(frame + 0x90)->x;
                    *Pointer<uint32_t>(frame + 0xb4) = *Pointer<uint32_t>(frame + 0xc4);
                    *Pointer<uint32_t>(frame + 0xb8) = *Pointer<uint32_t>(frame + 0xc8);
                    Pointer<IntRect>(frame + 0xf0)->x = Float(Float::raw(0x30)).bits;
                    Member(IntRect, y, frame + 0xf4) = cells;
                    Member(IntRect, w, frame + 0xf8) = Float(Float::raw(0x30)).bits;
                    Member(IntRect, h, frame + 0xfc) = Float(Float::raw(0x30)).bits;
                    set3DSprite2(0, texture2, frame + 0xf0, frame + 0x90, n4, n5, n3, fptoui(asFloat(Element(CWeaponElement, alphas, uint32_t(n)))));
                }
            }
            i++;
        }
    }

    // CWeaponElement::Init_Thunder(float *): it calls fptosi, fptodp, dpadd, dptofp, rand, sceVu0Normalize,
    // sceVu0ScaleVectorXYZ.
    DC_ROUTINE(0x1ba4f0, "Init_Thunder__14CWeaponElementFPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1ba538: goto L1ba538;
        case 0x1ba558: goto L1ba558;
        case 0x1ba574: goto L1ba574;
        case 0x1ba584: goto L1ba584;
        case 0x1ba590: goto L1ba590;
        case 0x1ba5b0: goto L1ba5b0;
        case 0x1ba604: goto L1ba604;
        case 0x1ba654: goto L1ba654;
        case 0x1ba6b0: goto L1ba6b0;
        case 0x1ba6c4: goto L1ba6c4;
        case 0x1ba6cc: goto L1ba6cc;
        case 0x1ba710: goto L1ba710;
        case 0x1ba754: goto L1ba754;
        case 0x1ba7a0: goto L1ba7a0;
        case 0x1ba7d4: goto L1ba7d4;
        case 0x1ba7dc: goto L1ba7dc;
        case 0x1ba834: goto L1ba834;
        case 0x1ba868: goto L1ba868;
        case 0x1ba5a8: goto L1ba5a8;
        case 0x1ba8b4: goto L1ba8b4;
        case 0x1ba8ec: goto L1ba8ec;
        case 0x1ba900: goto L1ba900;
        case 0x1ba938: goto L1ba938;
        case 0x1ba948: goto L1ba948;
        case 0x1ba97c: goto L1ba97c;
        case 0x1ba998: goto L1ba998;
        case 0x1ba9cc: goto L1ba9cc;
        case 0x1ba8ac: goto L1ba8ac;
        default: break;
        }
        call.open(0xb0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[2].ud[0] = 0x41900000;
        f[1] = r[2].uw[0];
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[4].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1ba538)) // fptosi
            return;
    L1ba538:
        DC_FIELD(CWeaponElement, count, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0] + 0x6);
        r[2].ud[0] = 0x40e00000;
        f[1] = r[2].uw[0];
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[21].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1ba558)) // fptosi
            return;
    L1ba558:
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        DC_FIELD(CWeaponElement, boltCount, call.ram, r[21].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
        f[1] = gpWord(call, -0x7c94);
        f[0] = DC_FIELD(CWeaponElement, power, call.ram, r[21].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x111240, 0x1ba574)) // fptodp
            return;
    L1ba574:
        r[4].ud[0] = dword(call, call.gpRelative(-0x7f98));
        r[5] = r[2];
        if (call.callGuest(8, 0x10fdb8, 0x1ba584)) // dpadd
            return;
    L1ba584:
        r[4] = r[2];
        if (call.callGuest(8, 0x110648, 0x1ba590)) // dptofp
            return;
    L1ba590:
        f[1] = DC_FIELD(CWeaponElement, spread, call.ram, r[21].uw[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        DC_FIELD(CWeaponElement, spread, call.ram, r[21].uw[0]) = f[0];
        r[16] = {};
        goto L1ba890;
        for (;;)
        {
        L1ba5a8:
            if (call.callGuest(8, 0x1046f8, 0x1ba5b0)) // rand
                return;
        L1ba5b0:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x41000000u, f[1]), 0x4f000000u);
            f[0] = bozo::fsub(call.ctx, f[1], 0x40800000u);
            r[17].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            r[23].ud[0] = sx(r[2].uw[0] + 0x220);
            DC_MEMBER(FVector, x, call.ram, r[2].uw[0] + 0x220) = f[0];
            if (call.callGuest(8, 0x1046f8, 0x1ba604)) // rand
                return;
        L1ba604:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x40800000u, f[1]), 0x4f000000u);
            f[0] = bozo::fsub(call.ctx, f[1], 0x40000000u);
            r[2].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            r[22].ud[0] = sx(r[2].uw[0] + 0x224);
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0] + 0x224) = f[0];
            if (call.callGuest(8, 0x1046f8, 0x1ba654)) // rand
                return;
        L1ba654:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x41000000u, f[1]), 0x4f000000u);
            f[0] = bozo::fsub(call.ctx, f[1], 0x40800000u);
            r[2].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            r[18].ud[0] = sx(r[2].uw[0] + 0x228);
            DC_MEMBER(FVector, z, call.ram, r[2].uw[0] + 0x228) = f[0];
            r[19].ud[0] = sx(r[2].uw[0] + 0x220);
            r[4].ud[0] = sx(call.sp() + 0xa0);
            r[5] = r[19];
            if (call.callGuest(8, 0x121648, 0x1ba6b0)) // sceVu0Normalize
                return;
        L1ba6b0:
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5].ud[0] = sx(call.sp() + 0xa0);
            f[12] = DC_FIELD(CWeaponElement, spread, call.ram, r[21].uw[0]);
            if (call.callGuest(8, 0x122118, 0x1ba6c4)) // sceVu0ScaleVectorXYZ
                return;
        L1ba6c4:
            if (call.callGuest(8, 0x1046f8, 0x1ba6cc)) // rand
                return;
        L1ba6cc:
            f[1] = bozo::fmul(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90), bozo::ps2f::fromInt(r[2].uw[0]));
            f[2] = bozo::fdiv(call.ctx, f[1], 0x4f000000u);
            f[1] = DC_FIELD(FVector, x, call.ram, r[20].uw[0]);
            f[0] = bozo::fadd(call.ctx, bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, x, call.ram, r[23].uw[0])), f[2]);
            r[2].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            DC_MEMBER(FVector, x, call.ram, r[2].uw[0] + 0x20) = f[0];
            if (call.callGuest(8, 0x1046f8, 0x1ba710)) // rand
                return;
        L1ba710:
            f[1] = bozo::fmul(call.ctx, DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94), bozo::ps2f::fromInt(r[2].uw[0]));
            f[2] = bozo::fdiv(call.ctx, f[1], 0x4f000000u);
            f[1] = DC_FIELD(FVector, y, call.ram, r[20].uw[0]);
            f[0] = bozo::fadd(call.ctx, bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, y, call.ram, r[22].uw[0])), f[2]);
            r[2].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0] + 0x24) = f[0];
            if (call.callGuest(8, 0x1046f8, 0x1ba754)) // rand
                return;
        L1ba754:
            f[1] = bozo::fmul(call.ctx, DC_MEMBER(FVector, z, call.ram, call.sp() + 0x98), bozo::ps2f::fromInt(r[2].uw[0]));
            f[2] = bozo::fdiv(call.ctx, f[1], 0x4f000000u);
            f[1] = DC_FIELD(FVector, z, call.ram, r[20].uw[0]);
            f[0] = bozo::fadd(call.ctx, bozo::fadd(call.ctx, f[1], DC_MEMBER(FVector, z, call.ram, r[18].uw[0])), f[2]);
            r[3].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            DC_MEMBER(FVector, z, call.ram, r[3].uw[0] + 0x28) = f[0];
            r[2].ud[0] = 0x3f800000;
            DC_MEMBER(FVector, w, call.ram, r[3].uw[0] + 0x2c) = r[2].uw[0];
            if (call.callGuest(8, 0x1046f8, 0x1ba7a0)) // rand
                return;
        L1ba7a0:
            f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7d70), bozo::ps2f::fromInt(r[2].uw[0]));
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[4] = r[19];
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x122118, 0x1ba7d4)) // sceVu0ScaleVectorXYZ
                return;
        L1ba7d4:
            if (call.callGuest(8, 0x1046f8, 0x1ba7dc)) // rand
                return;
        L1ba7dc:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x40200000u, f[1]), 0x4f000000u);
            f[0] = bozo::fadd(call.ctx, 0x3f000000u, f[1]);
            r[17].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            DC_ELEMENT(CWeaponElement, sizes, call.ram, r[3].uw[0] + 0x420) = f[0];
            r[2].ud[0] = 0x3f800000;
            DC_ELEMENT(CWeaponElement, scales, call.ram, r[3].uw[0] + 0x4a0) = r[2].uw[0];
            if (call.callGuest(8, 0x1046f8, 0x1ba834)) // rand
                return;
        L1ba834:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x42800000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1ba868)) // fptosi
                return;
        L1ba868:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[0] = bozo::fadd(call.ctx, 0x42c00000u, f[1]);
            r[3].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            DC_ELEMENT(CWeaponElement, alphas, call.ram, r[3].uw[0] + 0x520) = f[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1ba890:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, count, call.ram, r[21].uw[0])));
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ba5a8))
                return;
        }
        r[16] = {};
        goto L1ba9d8;
        for (;;)
        {
        L1ba8ac:
            if (call.callGuest(8, 0x1046f8, 0x1ba8b4)) // rand
                return;
        L1ba8b4:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, count, call.ram, r[21].uw[0])));
            f[1] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(r[2].uw[0]), f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1ba8ec)) // fptosi
                return;
        L1ba8ec:
            r[17].ud[0] = sx(r[16].uw[0] << 1);
            r[3].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            DC_ELEMENT(CWeaponElement, boltFrom, call.ram, r[3].uw[0] + 0x73c) = static_cast<uint16_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x1046f8, 0x1ba900)) // rand
                return;
        L1ba900:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, count, call.ram, r[21].uw[0])));
            f[1] = bozo::fmul(call.ctx, bozo::ps2f::fromInt(r[2].uw[0]), f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1ba938)) // fptosi
                return;
        L1ba938:
            r[3].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            DC_ELEMENT(CWeaponElement, boltTo, call.ram, r[3].uw[0] + 0x75c) = static_cast<uint16_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x1046f8, 0x1ba948)) // rand
                return;
        L1ba948:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x40c00000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1ba97c)) // fptosi
                return;
        L1ba97c:
            r[3].ud[0] = sx(((r[2].uw[0] << 1) + r[2].uw[0]) + 0x3);
            r[2].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            DC_ELEMENT(CWeaponElement, boltTimes, call.ram, r[2].uw[0] + 0x77c) = static_cast<uint16_t>(r[3].uw[0]);
            if (call.callGuest(8, 0x1046f8, 0x1ba998)) // rand
                return;
        L1ba998:
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[1] = bozo::fmul(call.ctx, 0x40800000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x1ba9cc)) // fptosi
                return;
        L1ba9cc:
            r[3].ud[0] = sx(r[17].uw[0] + r[21].uw[0]);
            DC_ELEMENT(CWeaponElement, boltFrames, call.ram, r[3].uw[0] + 0x79c) = static_cast<uint16_t>(r[2].uw[0]);
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1ba9d8:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CWeaponElement, boltCount, call.ram, r[21].uw[0])));
            r[3].ud[0] = sd(r[16].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1ba8ac))
                return;
        }
    out:
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x1ba4f0, 0x1ba538, 0x1ba558, 0x1ba574, 0x1ba584, 0x1ba590, 0x1ba5b0, 0x1ba604, 0x1ba654, 0x1ba6b0,
               0x1ba6c4, 0x1ba6cc, 0x1ba710, 0x1ba754, 0x1ba7a0, 0x1ba7d4, 0x1ba7dc, 0x1ba834, 0x1ba868, 0x1ba5a8,
               0x1ba8b4, 0x1ba8ec, 0x1ba900, 0x1ba938, 0x1ba948, 0x1ba97c, 0x1ba998, 0x1ba9cc, 0x1ba8ac);

    // CWeaponElement::Step_Thunder(): it calls rand, fptosi.
    DC_FUNCTION(0x1baa20, "Step_Thunder__14CWeaponElementFv", void, CWeaponElement_Step_Thunder, (Pointer<CWeaponElement> self))
    {
        int i = 0;
        int i2 = 0;
        int count;
        for (;;)
        {
            count = int16_t(self->count);
            if (i2 >= count)
                break;
            loopTurned();
            Pointer<CWeaponElement> weaponElement((i2 << 2) + self.address);
            int n = weaponElement.address + 1312;
            if (asFloat(weaponElement->alphas[0]) <= 0.0f)
                i++;
            else
            {
                int n2 = (i2 << 4) + self.address;
                Pointer<FVector>(n2 + 32)->x = (asFloat(Pointer<FVector>(n2 + 32)->x) + asFloat(Pointer<FVector>(n2 + 544)->x)).bits;
                Member(FVector, y, uint32_t(n2 + 36)) = (asFloat(Member(FVector, y, uint32_t(n2 + 36))) + asFloat(Member(FVector, y, uint32_t(n2 + 548)))).bits;
                Member(FVector, z, uint32_t(n2 + 40)) = (asFloat(Member(FVector, z, uint32_t(n2 + 40))) + asFloat(Member(FVector, z, uint32_t(n2 + 552)))).bits;
                weaponElement->scales[0] = (asFloat(weaponElement->scales[0]) - asFloat(*Pointer<uint32_t>(0x2a1c04))).bits;
                Float f = asFloat(Element(CWeaponElement, alphas, uint32_t(n))) - 4.0f;
                Element(CWeaponElement, alphas, uint32_t(n)) = f.bits;
                if (f <= 3.0f)
                    Element(CWeaponElement, alphas, uint32_t(n)) = 0;
            }
            i2++;
        }
        if (i >= count)
        {
            self->active = 0;
            return;
        }
        int i3 = 0;
        for (;;)
        {
            if (i3 >= int16_t(self->boltCount))
                return;
            loopTurned();
            int n3 = i3 << 1;
            Pointer<CWeaponElement> weaponElement2(n3 + self.address);
            int n4 = weaponElement2.address + 1916;
            weaponElement2->boltTimes[0]--;
            int boltTimes = int16_t(weaponElement2->boltTimes[0]);
            if (boltTimes <= 0)
            {
                Float f2 = Float(rand());
                Pointer<CWeaponElement>(n3 + self.address)->boltFrom[0] = fptosi(Float(int16_t(self->count)) * f2 / 2.1474836e+09f);
                Float f3 = Float(rand());
                Pointer<CWeaponElement>(n3 + self.address)->boltTo[0] = fptosi(Float(int16_t(self->count)) * f3 / 2.1474836e+09f);
                int fptosi2 = fptosi(6.0f * Float(rand()) / 2.1474836e+09f);
                Element(CWeaponElement, boltTimes, uint32_t(n4)) = fptosi2 * 3 + 3;
                Pointer<CWeaponElement>(n3 + self.address)->boltFrames[0] = fptosi(4.0f * Float(rand()) / 2.1474836e+09f);
            }
            else if (!(boltTimes % 3))
            {
                int n5 = weaponElement2.address + 1948;
                weaponElement2->boltFrames[0]++;
                if (int16_t(weaponElement2->boltFrames[0]) >= 4)
                    Element(CWeaponElement, boltFrames, uint32_t(n5)) = 0;
            }
            i3++;
        }
    }

    // CWeaponElement::Draw_Thunder(): it calls CTextureManager::GetTexture, sceVu0CopyVector, MGRotTransPers3DSprite,
    // fptoui, set3DSprite, MGRotTransPers.
    DC_FUNCTION(0x1bad00, "Draw_Thunder__14CWeaponElementFv", void, CWeaponElement_Draw_Thunder, (Pointer<CWeaponElement> self))
    {
        Frame<0x130> frame;
        int texture2 = CTextureManager_GetTexture2(0x1c75870, 0x29bc88, -1);
        sceVu0CopyVector(frame + 0xd0, self->anchor);
        for (int i = 0; turn(i < int16_t(self->count)); i++)
        {
            Pointer<CWeaponElement> weaponElement((i << 2) + self.address);
            int n = weaponElement.address + 1312;
            if (asFloat(weaponElement->alphas[0]) > 0.0f)
            {
                Float f = asFloat(weaponElement->sizes[0]) * asFloat(weaponElement->scales[0]);
                int n2 = frame + 0xc0;
                if (MGRotTransPers3DSprite(frame + 0x90, n2, self.address + (i << 4) + 32, f, f / 2.0f, 0) == 1)
                {
                    int n3 = frame + 0xa0;
                    *Pointer<uint32_t>(n3) = *Pointer<uint32_t>(n2);
                    *Pointer<uint32_t>(frame + 0xa4) = Member(IntVector, y, frame + 0x94);
                    *Pointer<uint32_t>(frame + 0xa8) = Member(IntVector, z, frame + 0x98);
                    int n4 = frame + 0xb0;
                    *Pointer<uint32_t>(n4) = Pointer<IntVector>(frame + 0x90)->x;
                    *Pointer<uint32_t>(frame + 0xb4) = *Pointer<uint32_t>(frame + 0xc4);
                    *Pointer<uint32_t>(frame + 0xb8) = *Pointer<uint32_t>(frame + 0xc8);
                    Pointer<IntRect>(frame + 0x110)->x = 0;
                    Member(IntRect, y, frame + 0x114) = 0;
                    Member(IntRect, w, frame + 0x118) = Float(Float::raw(0x30)).bits;
                    Member(IntRect, h, frame + 0x11c) = Float(Float::raw(0x30)).bits;
                    set3DSprite2(0, texture2, frame + 0x110, frame + 0x90, n3, n4, n2, fptoui(asFloat(Element(CWeaponElement, alphas, uint32_t(n)))));
                }
            }
        }
        int n5 = frame + 0xe0;
        Quad quad = *Pointer<Quad>(0x26b2d0);
        *Pointer<Quad>(n5) = *Pointer<Quad>(0x26b2c0);
        *Pointer<Quad>(n5 + 16) = quad;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= int16_t(self->boltCount))
                return;
            loopTurned();
            int n6 = i2 << 1;
            Pointer<CWeaponElement> weaponElement2(n6 + self.address);
            sceVu0CopyVector(frame + 0x100, self.address + (int16_t(weaponElement2->boltFrom[0]) << 4) + 32);
            int n7 = frame + 0x104;
            Member(FVector, y, uint32_t(n7)) = (asFloat(Member(FVector, y, uint32_t(n7))) + 1.0f).bits;
            MGRotTransPers(frame + 0x90, frame + 0x100, 0);
            Member(FVector, y, uint32_t(n7)) = (asFloat(Member(FVector, y, uint32_t(n7))) - 2.0f).bits;
            int n8 = frame + 0xa0;
            MGRotTransPers(n8, frame + 0x100, 0);
            sceVu0CopyVector(frame + 0x100, self.address + (int16_t(Pointer<CWeaponElement>(n6 + self.address)->boltTo[0]) << 4) + 32);
            Member(FVector, y, uint32_t(n7)) = (asFloat(Member(FVector, y, uint32_t(n7))) + 1.0f).bits;
            int n9 = frame + 0xb0;
            MGRotTransPers(n9, frame + 0x100, 0);
            Member(FVector, y, uint32_t(n7)) = (asFloat(Member(FVector, y, uint32_t(n7))) - 2.0f).bits;
            int n10 = frame + 0xc0;
            MGRotTransPers(n10, frame + 0x100, 0);
            Pointer<DrawThunderFrame> drawThunderFrame((int16_t(Pointer<CWeaponElement>(n6 + self.address)->boltFrames[0]) << 3) + (frame + 0));
            int y = drawThunderFrame->boltCells[0].y;
            Pointer<IntRect>(frame + 0x120)->x = drawThunderFrame->boltCells[0].x;
            Member(IntRect, y, frame + 0x124) = y;
            Member(IntRect, w, frame + 0x128) = Float(Float::raw(0x18)).bits;
            Member(IntRect, h, frame + 0x12c) = Float(Float::raw(0x68)).bits;
            set3DSprite2(0, texture2, frame + 0x120, frame + 0x90, n8, n9, n10, fptoui(asFloat(*Pointer<uint32_t>(0x2a1c24)) * asFloat(self->alphas[int16_t(weaponElement2->boltFrom[0])])));
            i2++;
        }
    }

    // BtSystemScriptEventInfoInit(): it calls EdEventAllClear.
    DC_FUNCTION(0x1bb060, "BtSystemScriptEventInfoInit__Fv", void, BtSystemScriptEventInfoInit, ())
    {
        btEventInfo().nextEvent = -1;
        btEventInfo().runEvent = -1;
        btEventInfo().word28 = 1;
        btEventInfo().scriptReload = 0;
        btEventInfo().word20 = 1;
        btEventInfo().itemResultPtr = 0;
        btEventInfo().entranceResultPtr = 0;
        btEventInfo().escapeResultPtr = 0;
        btEventInfo().request = 0;
        btEventInfo().requestEvent = -1;
        btEventInfo().clearEvent = -1;
        btEventInfo().clearReload = 0;
        btEventInfo().mainChr = -1;
        btEventInfo().floorTitleOff = 0;
        btEventInfo().beeNo = -1;
        btEventInfo().fadeBetween = 1;
        btEventInfo().noStatusRecover = 0;
        edEventInfo().projection = Float(-1.0f).bits;
        edEventInfo().player = 0x1ea1d20;
        for (int i = 0; turn(i < 6); i++)
        {
            int n = i * 33;
            Member(CNPCharacter, rootFrame, uint32_t(n * 160 + 0x1ea851c)) = 0;
        }
        edEventInfo().villagers = 0x1ea8460;
        edEventInfo().charaBlockBase = 32;
        edEventInfo().playerExtTex = 17;
        edEventInfo().villagerCount = 6;
        edEventInfo().villagerInfo = 0;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= 8)
            {
                edEventInfo().mesWin[1] = 0x1ebab60;
                edEventInfo().mesWin[2] = 0x1ebc320;
                EdEventAllClear();
                return;
            }
            loopTurned();
            Element(EdEventInfo, mesWin, uint32_t((i2 << 2) + 0x1d3d3d0)) = 0;
            i2++;
        }
    }

    // GetObjHDL(int): it calls printf.
    DC_FUNCTION(0x1bb200, "GetObjHDL__Fi", int, GetObjHDL, (int a0))
    {
        if (a0 >= 0 && a0 < 32)
            return a0 * 12 + 0x1d56800;
        printf(int(0x29bc90));
        return 0;
    }

    // _GET_ACTION_MODE(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x1bbaa0, "_GET_ACTION_MODE__FP12RS_STACKDATAi", int, _GET_ACTION_MODE, (int a0, int a1))
    {
        SetStack3(a0, btEventInfo().actionMode);
        return 1;
    }

    // _ITEM_USE_WINDOW(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1bbad0, "_ITEM_USE_WINDOW__FP12RS_STACKDATAi", int, _ITEM_USE_WINDOW, (Pointer<ScriptStackData> a0, int a1))
    {
        if (a0->type != 3)
            return 0;
        btEventInfo().itemResultPtr = a0->value;
        int n = a0.address + 8;
        int i;
        for (i = 0; turn(i < a1 - 1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            Element(BtEventInfo, itemList, uint32_t((i << 2) + 0x1d5677c)) = GetStackInt2(n2);
        }
        btEventInfo().itemListed = 0;
        if (a1 >= 2)
            btEventInfo().itemListed = 1;
        Element(BtEventInfo, itemList, uint32_t((i << 2) + 0x1d5677c)) = -1;
        btEventInfo().request = 1;
        return 1;
    }

    // _SET_OBJHDL_POS(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat, GetObjHDL, CFrame::SetPosition.
    DC_FUNCTION(0x1bbdb0, "_SET_OBJHDL_POS__FP12RS_STACKDATAi", int, _SET_OBJHDL_POS, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt2 = GetStackInt2(a0);
        int n2 = n + 8;
        Float stackFloat2 = GetStackFloat2(n);
        Float stackFloat22 = GetStackFloat2(n2);
        Float stackFloat23 = GetStackFloat2(n2 + 8);
        Pointer<BtObjHandle> objHDL(GetObjHDL(stackInt2));
        if (!objHDL->kind)
        {
            int frame2 = objHDL->frame;
            if (frame2)
                CFrame_SetPosition2(frame2, stackFloat2, stackFloat22, stackFloat23);
        }
        if (objHDL->kind == 1)
        {
            Pointer<DngNpc> npc(objHDL->npc);
            if (npc)
                callAt<void>(Pointer<CCharacterVtbl>(npc->chara.vtable)->setPositionXyz, int(npc.address), Float(stackFloat2), Float(stackFloat22), Float(stackFloat23));
        }
        return 1;
    }

    // _SET_OBJHDL_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat, GetObjHDL, CFrame::SetRotType,
    // AngleLimit, CFrame::SetRotation.
    DC_FUNCTION(0x1bbeb0, "_SET_OBJHDL_ROT__FP12RS_STACKDATAi", int, _SET_OBJHDL_ROT, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt2 = GetStackInt2(a0);
        int n2 = n + 8;
        Float stackFloat2 = GetStackFloat2(n);
        Float stackFloat22 = GetStackFloat2(n2);
        Float stackFloat23 = GetStackFloat2(n2 + 8);
        Pointer<BtObjHandle> objHDL(GetObjHDL(stackInt2));
        if (!objHDL->kind)
        {
            int frame2 = objHDL->frame;
            if (frame2)
            {
                CFrame_SetRotType(frame2, 2);
                Float angleLimit = AngleLimit(stackFloat2);
                Float angleLimit2 = AngleLimit(stackFloat22);
                CFrame_SetRotation(frame2, angleLimit, angleLimit2, AngleLimit(stackFloat23));
            }
        }
        if (objHDL->kind == 1)
        {
            Pointer<DngNpc> npc(objHDL->npc);
            if (npc)
            {
                Float angleLimit3 = AngleLimit(stackFloat2);
                Float angleLimit4 = AngleLimit(stackFloat22);
                Float angleLimit5 = AngleLimit(stackFloat23);
                callAt<void>(Pointer<CCharacterVtbl>(npc->chara.vtable)->setRotationXyz, int(npc.address), Float(angleLimit3), Float(angleLimit4), Float(angleLimit5));
            }
        }
        return 1;
    }

    // _SET_OBJHDL_DRAW_FLAG(RS_STACKDATA *, int): it calls GetStackInt, GetObjHDL.
    DC_FUNCTION(0x1bc030, "_SET_OBJHDL_DRAW_FLAG__FP12RS_STACKDATAi", int, _SET_OBJHDL_DRAW_FLAG, (int a0, int a1))
    {
        int stackInt2 = GetStackInt2(a0);
        int stackInt22 = GetStackInt2(a0 + 8);
        Pointer<BtObjHandle> objHDL(GetObjHDL(stackInt2));
        if (!objHDL->kind)
        {
            Pointer<CFrame> frame2(objHDL->frame);
            if (frame2)
            {
                int n = 2;
                if (stackInt22)
                    n = 1;
                frame2->attr.drawFlags = n;
                frame2->collisionFlags = n;
            }
        }
        if (objHDL->kind != 1)
            return 1;
        Pointer<DngNpc> npc(objHDL->npc);
        if (!npc)
            return 1;
        Pointer<CFrame> rootFrame(npc->chara.rootFrame);
        if (!rootFrame)
            return 1;
        int n2 = 2;
        if (stackInt22)
            n2 = 1;
        rootFrame->attr.drawFlags = n2;
        return 1;
    }

    // _LOAD_MONSTOR(RS_STACKDATA *, int): it calls BtLoadMonstor, BtArrengeMonstor.
    DC_FUNCTION(0x1bc550, "_LOAD_MONSTOR__FP12RS_STACKDATAi", int, _LOAD_MONSTOR, (int a0, int a1))
    {
        BtLoadMonstor(0);
        BtArrengeMonstor();
        return 1;
    }

    // _RUN_SCRIPT_NO(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1bc9f0, "_RUN_SCRIPT_NO__FP12RS_STACKDATAi", int, _RUN_SCRIPT_NO, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt2 = GetStackInt2(a0);
        btEventInfo().scriptReload = 0;
        if (a1 == 2)
        {
            int n2 = n;
            n = n2 + 8;
            btEventInfo().scriptReload = GetStackInt2(n2);
        }
        if (a1 == 3)
        {
            int n3 = n;
            btEventInfo().scriptReload = GetStackInt2(n3);
            btEventInfo().fadeBetween = GetStackInt2(n3 + 8);
        }
        btEventInfo().request = 5;
        btEventInfo().requestEvent = stackInt2;
        return 1;
    }

    // _CLEAN_MONSTOR_SCRIPT_NO(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1bcab0, "_CLEAN_MONSTOR_SCRIPT_NO__FP12RS_STACKDATAi", int, _CLEAN_MONSTOR_SCRIPT_NO, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt2 = GetStackInt2(a0);
        btEventInfo().clearReload = 0;
        if (a1 >= 2)
            btEventInfo().clearReload = GetStackInt2(n);
        btEventInfo().clearEvent = stackInt2;
        return 1;
    }

    // _USER_WEAPON_DRAW(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1bce00, "_USER_WEAPON_DRAW__FP12RS_STACKDATAi", int, _USER_WEAPON_DRAW, (int a0, int a1))
    {
        if (a1 != 1)
            return 1;
        btActStatus().weaponDrawn = GetStackInt2(a0);
        return 1;
    }

    // _SET_MAIN_CHR2(RS_STACKDATA *, int): it calls GetStackInt, selectChrUnit.
    DC_ROUTINE(0x1bce40, "_SET_MAIN_CHR2__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bce64: goto L1bce64;
        case 0x1bce84: goto L1bce84;
        case 0x1bceb4: goto L1bceb4;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bce64)) // GetStackInt
            return;
    L1bce64:
        r[16] = r[2];
        r[2] = {};
        r[3].ud[0] = 2;
        if (r[17].ud[0] == r[3].ud[0])
        {
            r[4] = r[18];
            if (call.callGuest(8, 0x1bb930, 0x1bce84)) // GetStackInt
                return;
        }
    L1bce84:
        if (sd(r[16].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L1bcea4;
        }
        r[2].ud[0] = 1;
        goto L1bcec0;
    L1bcea4:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x1d1030, 0x1bceb4)) // selectChrUnit
            return;
    L1bceb4:
        r[1].ud[0] = 0x1d50000;
        btEventInfo(call.ram).mainChr = r[16].uw[0];
        r[2].ud[0] = 1;
    L1bcec0:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1bce40, 0x1bce64, 0x1bce84, 0x1bceb4);
    DC_WAITS(0x1bce40);

    // _RESET_MAIN_CHR(RS_STACKDATA *, int): it calls selectChrUnit.
    DC_ROUTINE(0x1bcee0, "_RESET_MAIN_CHR__FP12RS_STACKDATAi", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bcf14: goto L1bcf14;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(btEventInfo(call.ram).mainChr);
        r[2].ud[0] = sx(0xffffffff);
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[5] = {};
            if (call.callGuest(8, 0x1d1030, 0x1bcf14)) // selectChrUnit
                return;
        L1bcf14:
            r[3].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1d50000;
            btEventInfo(call.ram).mainChr = r[3].uw[0];
        }
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bcee0, 0x1bcf14);
    DC_WAITS(0x1bcee0);

    // _SET_FLOOR_TITLE(RS_STACKDATA *, int): it calls FloorTitleOn.
    DC_FUNCTION(0x1bcfe0, "_SET_FLOOR_TITLE__FP12RS_STACKDATAi", int, _SET_FLOOR_TITLE, (int a0, int a1))
    {
        FloorTitleOn();
        return 1;
    }

    // _SET_RUBY_ELEMENT(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1bd040, "_SET_RUBY_ELEMENT__FP12RS_STACKDATAi", int, _SET_RUBY_ELEMENT, (int a0, int a1))
    {
        GetStackInt2(a0);
        return 1;
    }

    // _SET_FLOOR_TITLE_OFF(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bd070, "_SET_FLOOR_TITLE_OFF__FP12RS_STACKDATAi", int, _SET_FLOOR_TITLE_OFF, (int a0, int a1))
    {
        btEventInfo().floorTitleOff = 1;
        return 1;
    }

    // _INIT_BEE(RS_STACKDATA *, int): it calls GetStackInt, InitBee.
    DC_FUNCTION(0x1bd110, "_INIT_BEE__FP12RS_STACKDATAi", int, _INIT_BEE, (int a0, int a1))
    {
        btEventInfo().beeNo = GetStackInt2(a0);
        int beeNo = btEventInfo().beeNo;
        int n = beeNo * 33;
        InitBee(Member(CNPCharacter, rootFrame, uint32_t(n * 160 + 0x1ea851c)), 15);
        return 1;
    }

    // _END_BEE(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bd180, "_END_BEE__FP12RS_STACKDATAi", int, _END_BEE, (int a0, int a1))
    {
        btEventInfo().beeNo = -1;
        return 1;
    }

    // _EASTKING_COMPLETE(RS_STACKDATA *, int): it calls EastKingCheckComplete, SetStack.
    DC_FUNCTION(0x1bd1a0, "_EASTKING_COMPLETE__FP12RS_STACKDATAi", int, _EASTKING_COMPLETE, (int a0, int a1))
    {
        SetStack3(a0, EastKingCheckComplete());
        return 1;
    }

    // _SET_ACTIVE_ITEM_ICON(RS_STACKDATA *, int): it calls LoadActiveItemIcon.
    DC_ROUTINE(0x1bd5d0, "_SET_ACTIVE_ITEM_ICON__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bd5e0: goto L1bd5e0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1d13a0, 0x1bd5e0)) // LoadActiveItemIcon
            return;
    L1bd5e0:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bd5d0, 0x1bd5e0);
    DC_WAITS(0x1bd5d0);

    // _GET_ITEM_UNIT_NO(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x1bd600, "_GET_ITEM_UNIT_NO__FP12RS_STACKDATAi", int, _GET_ITEM_UNIT_NO, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt2 = GetStackInt2(a0);
        int n2 = -1;
        int n3 = stackInt2 < 257;
        if (!n3)
        {
            if (!n3 && stackInt2 < 299)
                n2 = 0;
            if (stackInt2 >= 299 && stackInt2 < 314)
                n2 = 1;
            if (stackInt2 >= 314 && stackInt2 < 331)
                n2 = 2;
            if (stackInt2 >= 331 && stackInt2 < 347)
                n2 = 3;
            if (stackInt2 >= 347 && stackInt2 < 363)
                n2 = 4;
            if (stackInt2 >= 363)
                n2 = 5;
        }
        SetStack3(n, n2);
        return 1;
    }

    // AddSystemEventScript(): it calls printf.
    DC_FUNCTION(0x1bd800, "AddSystemEventScript__Fv", void, AddSystemEventScript, ())
    {
        int i, n, func2, i2, no, no2;
        i = 0;
        do
        {
            n = i << 3;
            func2 = Pointer<BtExtendFunc>(n + 0x26b310)->func;
            if (!func2)
                return;
            for (i2 = 0; turn(i2 < i); i2++)
            {
                no = Member(BtExtendFunc, no, uint32_t(n + 0x26b314));
                if (no == Member(BtExtendFunc, no, uint32_t((i2 << 3) + 0x26b314)))
                    goto L1;
            }
            no2 = Member(BtExtendFunc, no, uint32_t(n + 0x26b314));
            if (no2 >= 0 && no2 < 1500)
                *Pointer<uint32_t>((no2 << 2) + 0x1d4a630) = func2;
            else
                printf(int(0x29bd80));
            i++;
        } while (turn(true));
    L1:
        printf(int(0x29bd60), no, i2, n, func2);
        do
        {
        } while (turn(true));
    }

    // PresetSmallItemNo_Get(int, int, int, int): it calls memcpy, GetNumHowManyItemsHave, printf, rand, fptosi.
    DC_FUNCTION(0x1bfef0, "PresetSmallItemNo_Get__Fiiii", int, PresetSmallItemNo_Get, (int a0, int a1, int a2, int a3))
    {
        Frame<0x5d0> frame;
        Pointer<SmallItemList> smallItemList;
        int n, memcpy2, i, n2, n3, n4, i2, n5, floor2, n6;
        int i3, n7, i4, i5, items, i6, fptosi2, i7, fptosi3, candidates;
        int i8, i9, items2, i10, fptosi4, i11, fptosi5, candidates2;
        Pointer<PresetSmallItemFrame> presetSmallItemFrame, presetSmallItemFrame2;
        Float f, f2;
        smallItemList = Pointer<SmallItemList>(*Pointer<uint32_t>(((a0 + a2 * 7) << 2) + 0x2763d0));
        n = a0 << 2;
        memcpy2 = memcpy(frame + 0x2b0, n + 0x279d30, 380);
        for (i = 257; turn(i < 380); i++)
        {
            memcpy2 = GetNumHowManyItemsHave(i);
            if (memcpy2 > 0)
            {
                if (memcpy2 == 1)
                {
                    n2 = (i << 1) + (frame + 0);
                    Element(PresetSmallItemFrame, chances, uint32_t(n2 + 686)) -= 10;
                }
                if (memcpy2 >= 2)
                {
                    n3 = (i << 1) + (frame + 0);
                    Element(PresetSmallItemFrame, chances, uint32_t(n3 + 686)) -= 20;
                }
                n4 = (i << 1) + (frame + 0) + 686;
                if (int16_t(Element(PresetSmallItemFrame, chances, uint32_t(n4))) <= 0)
                    Element(PresetSmallItemFrame, chances, uint32_t(n4)) = 0;
            }
        }
        i2 = 0;
        n5 = -1;
        do
        {
            floor2 = smallItemList[i2].floor;
            if (floor2 == -1)
                break;
            n6 = a1 + 1;
            if (n6 == floor2)
                n5 = n6;
            i2++;
        } while (turn(true));
        if (n5 == -1)
        {
            if (a1 < int(Element(DunPrizeTables, deepFloors, uint32_t(n + 0x279d70))))
                n5 = 256;
            else
                n5 = 255;
        }
        i3 = 0;
        do
        {
            n7 = i3 * 520;
            if (n5 == Pointer<SmallItemList>(smallItemList.address + n7)->floor)
                break;
            i3++;
            if (i3 >= 128)
            {
                printf(int(0x29bde0), i3, n5);
                return -1;
            }
        } while (turn(true));
        if (a3)
        {
            i4 = 0;
            i5 = 0;
            for (;;)
            {
                items = Pointer<SmallItemList>(n7 + smallItemList.address)->items[i4];
                if (items == -1)
                    break;
                loopTurned();
                if (items >= 81 && items < 257)
                {
                    Pointer<PresetSmallItemFrame>(frame + 0)->candidates[i5] = items;
                    i5++;
                }
                i4++;
            }
            presetSmallItemFrame = Pointer<PresetSmallItemFrame>(frame + 0x2b0);
            i6 = 0;
            do
            {
                f = Float(i5) * Float(rand()) / 2.1474836e+09f;
                fptosi2 = fptosi(f);
                i7 = fptosi2;
                if (f - Float(fptosi2) > 0.0f)
                    i7++;
                if (i7 < 0 || i7 >= i5)
                    i7 = 0;
                fptosi3 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                candidates = Pointer<PresetSmallItemFrame>(frame + 0)->candidates[i7];
                if (int16_t(presetSmallItemFrame->chances[candidates - 345]) < fptosi3)
                    goto L1;
                i6++;
            } while (turn(i6 < 65535));
            candidates = -1;
        L1:
            return candidates;
        }
        if (a3)
            return memcpy2;
        i8 = 0;
        i9 = 0;
        for (;;)
        {
            items2 = Pointer<SmallItemList>(n7 + smallItemList.address)->items[i8];
            if (items2 == -1)
                break;
            loopTurned();
            if (items2 >= 257)
            {
                Pointer<PresetSmallItemFrame>(frame + 0)->candidates[i9] = items2;
                i9++;
            }
            i8++;
        }
        if (!i9)
            return -1;
        presetSmallItemFrame2 = Pointer<PresetSmallItemFrame>(frame + 0x2b0);
        i10 = 0;
        do
        {
            f2 = Float(i9) * Float(rand()) / 2.1474836e+09f;
            fptosi4 = fptosi(f2);
            i11 = fptosi4;
            if (f2 - Float(fptosi4) > 0.0f)
                i11++;
            if (i11 < 0 || i11 >= i9)
                i11 = 0;
            fptosi5 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
            candidates2 = Pointer<PresetSmallItemFrame>(frame + 0)->candidates[i11];
            if (int16_t(presetSmallItemFrame2->chances[candidates2 - 345]) < fptosi5)
                goto L2;
            i10++;
        } while (turn(i10 < 65535));
        candidates2 = -1;
    L2:
        return candidates2;
    }
}
