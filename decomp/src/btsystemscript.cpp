// The battle's system event script (BtSystemScriptLoad, BtSystemScriptRun): the dungeon's script file loaded into the
// battle allocator (CDataAlloc2<1> at 0x1F06870, emptied first) and run as an event script. Where it was loaded (the
// allocator's base) left guest RAM for the native world (world.h: btSystemScript); these two are its only readers
// and writers.
// BtSystemScriptAfter resets the battle's state after it (the follow camera set behind the player or where the camera
// was); BtSetMapJumpFloor sets the dungeon floor (world.h: dungeonFloor; also initialize_data, _GET_DUNGEON_FLOOR).
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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
    { // CDataAlloc2<1>: its base at +0, its used quadwords at +8

    }

    // void BtSystemScriptLoad(int n): the script file named from n + 1 (sprintf into sp + 0x10) loaded at the empty
    // allocator's base (LoadFile, its size at sp + 0x3C, waiting for the load), that space taken (its size in
    // quadwords + 1), and set as an event script (EdSetEventScript(script, 0, allocator)), then the system's events
    // added (AddSystemEventScript).
    DC_FUNCTION(0x1bb260, "BtSystemScriptLoad__Fi", void, BtSystemScriptLoad, (int n))
    {
        Frame<0x40> frame;
        Pointer<FileSize> fileSize(frame + 0x3c);
        World &w = world();
        sprintf(int(frame + 0x10), int(0x29bcb0 /* "dun/script/d0%d/event.stb" */), int(n + 1));
        btSystemScriptFileBuffer().used = 0;
        w.btSystemScript = btSystemScriptFileBuffer().base + (btSystemScriptFileBuffer().used << 4);
        LoadFile(frame + 0x10, w.btSystemScript, fileSize);
        wait_now_loading_vsync();
        CDataAlloc2_1_Alloc(BtSystemScriptFileBuffer, (fileSize->size >> 4) + 1);
        EdSetEventScript(w.btSystemScript, 0, BtSystemScriptFileBuffer);
        AddSystemEventScript();
    }
    DC_WAITS(0x1bb260);

    // void BtSystemScriptRun(int event, CDataAlloc2<1> *alloc): the loaded script's event run (EdEventInit(event,
    // alloc, script)).
    DC_FUNCTION(0x1bb8f0, "BtSystemScriptRun__FiP14CDataAlloc2<1>", int, BtSystemScriptRun, (int event2, int alloc))
    {
        return EdEventInit(event2, alloc, world().btSystemScript);
    }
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
        charaMain().motionOverride = -1.0f;
        btActStatus().motion = 0;
        btActStatus().lastMotion = -1;
        btActStatus().lastMotion2 = -1;
        btActStatus().charaOn = 1;
        btActStatus().weaponDrawn = 1;
        btActStatus().shadowOn = 1;
        edEventInfo().npcDrawShadow = 1;
        edEventInfo().npcDraw = 1;
        EdEventAllClear();
        w.dunStatus->pickUpShown = 0;
        w.dungeonFloor = -1;
        if (edEventInfo().resetCamera > 0)
        {
            sceVu0CopyVector(frame + 0x30, 0x1ea1d30);
            CObject_GetRotation2(CharaMain, frame + 0x40);
            Float f2 = asFloat(*Pointer<uint32_t>(frame + 0x44)) + edEventInfo().resetCameraAngle;
            if (f2 > 3.141592f)
                f2 -= 6.2831855f;
            CCameraFollow_SetAngleSoon(MainCamera_3, f2);
            CCameraFollow_SetFollow(MainCamera_3, asFloat(*Pointer<uint32_t>(frame + 0x30)), 16.0f + asFloat(*Pointer<uint32_t>(frame + 0x34)) - 3.0f, asFloat(*Pointer<uint32_t>(frame + 0x38)));
            CCameraFollow_Step(MainCamera_3, -1);
        }
        if (edEventInfo().resetCamera < 0)
        {
            CCamera_GetPos(SubCamera, frame + 0x30);
            CCamera_GetRef(SubCamera, frame + 0x40);
            CCameraFollow_FollowOff(MainCamera_3);
            CCamera_SetPos(MainCamera_3, frame + 0x30);
            CCamera_SetRef(MainCamera_3, frame + 0x40);
            CCameraFollow_Step(MainCamera_3, -1);
            CCameraFollow_Step(MainCamera_3, 1);
            CCameraFollow_FollowOn(MainCamera_3);
            CCameraFollow_SetHeight(MainCamera_3, asFloat(*Pointer<uint32_t>(frame + 0x34)) - asFloat(*Pointer<uint32_t>(frame + 0x44)));
            CCameraFollow_SetFollow(MainCamera_3, asFloat(*Pointer<uint32_t>(frame + 0x40)), asFloat(*Pointer<uint32_t>(frame + 0x44)), asFloat(*Pointer<uint32_t>(frame + 0x48)));
            uint64_t fptodp2 = fptodp(asFloat(*Pointer<uint32_t>(frame + 0x30)) - asFloat(*Pointer<uint32_t>(frame + 0x40)));
            CCameraFollow_SetAngleSoon(MainCamera_3, dptofp(atan2(fptodp2, fptodp(asFloat(*Pointer<uint32_t>(frame + 0x38)) - asFloat(*Pointer<uint32_t>(frame + 0x48))))));
            CCameraFollow_Step(MainCamera_3, -1);
            CCameraFollow_Step(MainCamera_3, 1);
        }
        w.dunCamera = MainCamera_3.as<decomp::CCamera>();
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
        CCameraFollow_FollowOff(SubCamera);
        CCamera_SetPos(SubCamera, frame + 0x10);
        CCamera_SetRef(SubCamera, frame + 0x20);
        CCameraFollow_Step(SubCamera, -1);
        w.dunCamera = SubCamera.as<decomp::CCamera>();
        CCameraFollow_FollowOff(w.dunCamera);
        w.dunStatus->pickUpShown = 1;
        edEventInfo().projection = -1.0f;
        edEventInfo().camera = w.dunCamera;
        edEventInfo().player = CharaMain;
        for (int i = 0; turn(i < 6); i++)
            NPCUnit[i].rootFrame = 0;
        edEventInfo().villagers = 0x1ea8460;
        edEventInfo().charaBlockBase = 32;
        edEventInfo().playerExtTex = 17;
        edEventInfo().villagerCount = 6;
        edEventInfo().villagerInfo = 0;
        for (int i = 0; turn(i < 8); i++)
            g_EdEventInfo->mesWin[i] = nullptr;
        edEventInfo().mesWin[1] = BtEventMes0;
        edEventInfo().mesWin[2] = BtEventMes1;
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        Float f2;
        if (configData->messageSpeed)
            f2 = 0.6f;
        else
            f2 = 0.3f;
        edEventInfo().mesWin[1]->textSpeed = f2;
        edEventInfo().mesWin[2]->textSpeed = f2;
        edEventInfo().mesWin[1]->textSpeedNormal = f2;
        edEventInfo().mesWin[2]->textSpeedNormal = f2;
        if (btEventInfo().fadeBetween)
            EdFadeInit();
        btEventInfo().fadeBetween = 1;
        for (int i = 0; turn(i < 32); i++)
        {
            BtObjHdl[i].frame = nullptr;
            BtObjHdl[i].npc = nullptr;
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
        Pointer<FVector> vector(frame + 0x30);
        World &w = world();
        *Pointer<Quad>(frame + 0x40) = *Pointer<Quad>(0x26b300);
        sceVu0CopyVector(vector.address, 0x1ea1d30);
        vector->y += 16.0f;
        vector->z -= 3.0f;
        int dunNumber = w.dunNumber;
        int setBombEffect = SetBombEffect(vector, 1, dunNumber * 20 + 20, 0.8f);
        if (setBombEffect != -1)
        {
            int dunCollision = w.dunCollision.address;
            sceVu0Normalize(frame + 0x50, frame + 0x40);
            sceVu0ScaleVectorXYZ(dunCollision + setBombEffect * 160 + 32, frame + 0x50, 0.8f);
        }
        btActStatus().bombWait = 30;
        return 1;
    }

    // int _SET_STATUS_ERR(RS_STACKDATA *, int): the script's status error set.
    DC_FUNCTION(0x1bd370, "_SET_STATUS_ERR__FP12RS_STACKDATAi", int, _SET_STATUS_ERR, (int a0, int a1))
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
        BtSetStatusErr(GetStackInt2(a0));
        sceVu0CopyVector(vector.address, 0x1ea1d30);
        vector->y += 16.0f;
        CCollisionData_Set(world().dunCollision, vector, 2, 2, 5.0f, 0.0f, 1, 2, 0, 0);
        return 1;
    }

    // int _GET_PIERO_ITEM(RS_STACKDATA *, int): the script's Piero item got (by dunNumber).
    DC_FUNCTION(0x1bd790, "_GET_PIERO_ITEM__FP12RS_STACKDATAi", int, _GET_PIERO_ITEM, (int a0, int a1))
    {
        Frame<0x30> frame;
        Pointer<GetPieroItemScriptFrame> getPieroItemScriptFrame(frame + 0x0);
        World &w = world();
        GetPieroItem(w.dunNumber, w.btUraDungeon, frame + 0x28, frame + 0x2c);
        SetStack3(a0, getPieroItemScriptFrame->item0);
        SetStack3(a0 + 8, getPieroItemScriptFrame->item1);
        return 1;
    }

    // int GET_FLOOR_LEVEL(RS_STACKDATA *, int): the script command that pushes the floor now (the dungeon's status
    // (UserStatus, dunStatus: the CDngStatusData in the save data)).
    DC_FUNCTION(0x1bba00, "_GET_FLOOR_LEVEL__FP12RS_STACKDATAi", int, _GET_FLOOR_LEVEL, (int a0, int a1))
    {
        SetStack3(a0, world().dunStatus->floor);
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
        SetStack3(a0, world().dunStatus->lastFloor);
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
        int dunStatus = world().dunStatus.address;
        if (stackInt2 < 0)
            return 1;
        if (stackInt2 >= 50)
            return 1;
        Pointer<CDngStatusData>(stackInt2 + dunStatus)->eventFlags[0] = stackInt22;
        return 1;
    }

    // int LOAD_DUNGEON_MAP2(RS_STACKDATA *, int): the floor's map loaded (BtMapJumpLoad).
    DC_FUNCTION(0x1bc510, "_LOAD_DUNGEON_MAP2__FP12RS_STACKDATAi", int, _LOAD_DUNGEON_MAP2, (int a0, int a1))
    {
        world().dunStatus->limitZone = -1;
        BtMapJumpLoad(BtLoadMapFileName);
        return 1;
    }
    DC_WAITS(0x1bc510);

    // int CHK_ATRA_HAVE(RS_STACKDATA *, int): whether an Atla is had (GetAtraTipNowHave).
    DC_FUNCTION(0x1bc7f0, "_CHK_ATRA_HAVE__FP12RS_STACKDATAi", int, _CHK_ATRA_HAVE, (int a0, int a1))
    {
        World &w = world();
        int stackInt2 = GetStackInt2(a0);
        int atraTipNowHave = GetAtraTipNowHave(stackInt2, w.dunStatus->dungeon);
        printf(int(0x29bd28 /* "%d,%d --> %d\n" */), stackInt2, int(w.dunStatus->dungeon), atraTipNowHave);
        SetStack3(a0 + 8, atraTipNowHave);
        return 1;
    }

    // int GET_NOW_USER_ID(RS_STACKDATA *, int): the active character pushed.
    DC_FUNCTION(0x1bc990, "_GET_NOW_USER_ID__FP12RS_STACKDATAi", int, _GET_NOW_USER_ID, (int a0, int a1))
    {
        int chara2 = world().dunStatus->chara;
        printf(int(0x29bd38 /* "get id = %d\n" */), chara2);
        SetStack3(a0, chara2);
        return 1;
    }

    // int SET_LIMMIT_ZONE(RS_STACKDATA *, int): the floor's restriction zone set, its sound loaded.
    DC_FUNCTION(0x1bcf30, "_SET_LIMMIT_ZONE__FP12RS_STACKDATAi", int, _SET_LIMMIT_ZONE, (int a0, int a1))
    {
        int stackInt2 = GetStackInt2(a0);
        world().dunStatus->limitZone = stackInt2;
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
        if (w.dunStatus->limitZone == -1)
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
        SetStack3(a0, world().dunStatus->dungeon + 1);
        return 1;
    }

    // int GET_CHR_ID(RS_STACKDATA *, int): the active character's id pushed.
    DC_FUNCTION(0x1e4870, "_GET_CHR_ID__FP12RS_STACKDATAi", int, _GET_CHR_ID, (int a0, int a1))
    {
        SetStack5(a0, world().dunStatus->chara);
        return 1;
    }

    // int GUARD_SEARCH(RS_STACKDATA *, int): whether the player faces a point within reach (the guard's search).
    DC_FUNCTION(0x1e6200, "_GUARD_SEARCH__FP12RS_STACKDATAi", int, _GUARD_SEARCH, (int a0, int a1))
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> vector2(frame + 0x50);
        Pointer<FVector> vector3(frame + 0x60);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        sceVu0CopyVector(vector.address, 0x1ea1d30);
        Pointer<MonsterModel> monsterModel = AddressOf(w.nowMonstorUnit, units[currentUnit]);
        callAt<void>(monsterModel->charas[0].vtable->getPositionPtr, int(monsterModel.address), int(vector2.address));
        Float distVector2 = DistVector2(vector, vector2);
        vector3->x = vector2->x - vector->x;
        vector3->y = 0.0f;
        vector3->z = vector2->z - vector->z;
        vector3->w = 1.0f;
        sceVu0Normalize(vector3.address, vector3.address);
        uint64_t fptodp2 = fptodp(sceVu0InnerProduct(0x1dc4540, vector3.address));
        if (game_dpfge(fptodp2, 0x3fd6666666666666))
            btActStatus().sinceAttack = 3600;
        int n = a0 + 8;
        SetStack5(a0, btActStatus().sinceAttack);
        SetStack6(n, distVector2);
        SetStack5(n + 8, w.dunStatus->chara);
        return 1;
    }

    // int GET_USER_STATUS(RS_STACKDATA *, int): one of the active character's values pushed (life, max life...).
    DC_FUNCTION(0x1e64f0, "_GET_USER_STATUS__FP12RS_STACKDATAi", int, _GET_USER_STATUS, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt3 = GetStackInt3(a0);
        Pointer<CDngStatusData> dunStatus = world().dunStatus;
        int chara2 = dunStatus->chara;
        int statusTimers = 0;
        if (dunStatus->statusErrors[chara2] && stackInt3)
            statusTimers = dunStatus->statusTimers[chara2];
        SetStack5(n, statusTimers);
        return 1;
    }

    // int GetPieroItem(int, int, int *, int *): the clown's prize item picked.
    DC_FUNCTION(0x1bfab0, "GetPieroItem__FiiPiPi", void, GetPieroItem, (int a0, int a1, int a2, int a3))
    {
        Pointer<PieroPrizeSet> prizes = Element(DunPrizeTables, prizes, (PieroItemListPtr + (a0 + a1 * 7) * 4).address);
        int chances = Element(DunPrizeTables, chances, (ItemSetRateTbl + a0 * 4).address);
        if (world().dunStatus->floor < Element(DunPrizeTables, deepFloors, (floorNum + a0 * 4).address))
        {
            int count0 = prizes->count0;
            int count1 = prizes->count1;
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
                int fptosi4 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                if (int16_t(*Pointer<uint16_t>((prizes->items1[fptosi3] << 1) + chances - 2)) >= fptosi4)
                    fptosi3 = -1;
            }
        }
        int count0 = Pointer<PieroPrizes>(prizes.address)->deep.count0;
        int count1 = Pointer<PieroPrizes>(prizes.address)->deep.count1;
        int fptosi2 = -1;
        int fptosi3 = -1;
        while (turn(fptosi2 == -1))
        {
            fptosi2 = fptosi(Float(count0) * Float(rand()) / 2.1474836e+09f);
            if (fptosi2 >= count0)
                fptosi2 = 0;
            int fptosi4 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
            if (int16_t(*Pointer<uint16_t>((prizes->items0[fptosi2 + 130] << 1) + chances - 2)) >= fptosi4)
                fptosi2 = -1;
        }
        for (;;)
        {
            if (fptosi3 != -1)
            {
                *Pointer<uint32_t>(a2) = prizes->items0[fptosi2 + 130];
                *Pointer<uint32_t>(a3) = prizes->items1[fptosi3 + 130];
                return;
            }
            loopTurned();
            fptosi3 = fptosi(Float(count1) * Float(rand()) / 2.1474836e+09f);
            if (fptosi3 >= count1)
                fptosi3 = 0;
            int fptosi4 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
            if (int16_t(*Pointer<uint16_t>((prizes->items1[fptosi3 + 130] << 1) + chances - 2)) >= fptosi4)
                fptosi3 = -1;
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
            int searchFrame = CDungeonParts_GetSearchFrame(AddressOf(w.nowDngMap, parts[stackInt22]), stackString2);
            if (searchFrame)
            {
                objHDL->frame = Pointer<CFrame>(searchFrame);
                objHDL->kind = 0;
                return 1;
            }
            printf(int(0x29bcd0 /* "******** Frame NotFount %s *******\n" */), stackString2);
            objHDL->frame = nullptr;
            objHDL->kind = 0;
            return 1;
        }
        int frameSearch = CDungeonMap_GetFrameSearch(w.nowDngMap, stackString2);
        if (frameSearch)
        {
            objHDL->frame = Pointer<CFrame>(frameSearch);
            objHDL->kind = 0;
            return 1;
        }
        printf(int(0x29bd00 /* "******** All Frame NotFount %s *******\n" */), stackString2);
        objHDL->frame = nullptr;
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
            printf(int(0x29bd48 /* "over err\n" */));
            return 1;
        }
        Pointer<DngNpc> dngNpc = AddressOf(w.nowDngMap, npcs[stackInt22]);
        if (dngNpc->chara.rootFrame)
        {
            objHDL->npc = dngNpc;
            objHDL->kind = 1;
        }
        else
        {
            objHDL->npc = nullptr;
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
        int nowDngMap = world().nowDngMap.address;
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
        int n = stackInt2 * 4912 + world().nowDngMap.address;
        if (!Member(DngNpc, chara.rootFrame, uint32_t(n + 48812)))
            return 1;
        Member(DngNpc, on, uint32_t(n + 53192)) = stackInt22;
        return 1;
    }

    // int _GET_GATEKEY_NO(RS_STACKDATA *, int): the script's GET_GATEKEY_NO.
    DC_FUNCTION(0x1bcdd0, "_GET_GATEKEY_NO__FP12RS_STACKDATAi", int, _GET_GATEKEY_NO, (int a0, int a1))
    {
        SetStack3(a0, world().nowDngMap->gateKeyNo);
        return 1;
    }

    // int _GET_ITEM_TRAPID(RS_STACKDATA *, int): the script's GET_ITEM_TRAPID.
    DC_FUNCTION(0x1bd1e0, "_GET_ITEM_TRAPID__FP12RS_STACKDATAi", int, _GET_ITEM_TRAPID, (int a0, int a1))
    {
        SetStack3(a0, world().nowDngMap->treasureBoxes[int(btEventInfo().itemTrapBox)].itemTrap);
        return 1;
    }

    // int _RESET_ITEM_TRAP(RS_STACKDATA *, int): the script's RESET_ITEM_TRAP.
    DC_FUNCTION(0x1bd230, "_RESET_ITEM_TRAP__FP12RS_STACKDATAi", int, _RESET_ITEM_TRAP, (int a0, int a1))
    {
        world().nowDngMap->treasureBoxes[int(btEventInfo().itemTrapBox)].itemTrap = 0;
        btEventInfo().itemTrapBox = 0;
        return 1;
    }

    // int _SET_ATRA(RS_STACKDATA *, int): the script's SET_ATRA: the floor's Atla.
    DC_FUNCTION(0x1bc880, "_SET_ATRA__FP12RS_STACKDATAi", int, _SET_ATRA, (int a0, int a1))
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
        int n = a0 + 8;
        vector->x = GetStackFloat2(a0);
        int n2 = n + 8;
        vector->y = GetStackFloat2(n);
        vector->z = GetStackFloat2(n2);
        vector->w = 1.0f;
        int stackInt2 = GetStackInt2(n2 + 8);
        CDungeonMap_SetAtraBoll(world().nowDngMap, vector, stackInt2);
        return 1;
    }

    // int _SET_IBOX(RS_STACKDATA *, int): the script's SET_IBOX: an item box.
    DC_FUNCTION(0x1bc900, "_SET_IBOX__FP12RS_STACKDATAi", int, _SET_IBOX, (int a0, int a1))
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
        int n = a0 + 8;
        vector->x = GetStackFloat2(a0);
        int n2 = n + 8;
        vector->y = GetStackFloat2(n);
        vector->z = GetStackFloat2(n2);
        vector->w = 1.0f;
        int stackInt2 = GetStackInt2(n2 + 8);
        CDungeonMap_SetTreasureBox(world().nowDngMap, vector, stackInt2, 1, 0);
        return 1;
    }

    // int _SET_IBOX_ANGLE(RS_STACKDATA *, int): the script's SET_IBOX_ANGLE.
    DC_FUNCTION(0x1bd6f0, "_SET_IBOX_ANGLE__FP12RS_STACKDATAi", int, _SET_IBOX_ANGLE, (int a0, int a1))
    {
        Float stackFloat2 = GetStackFloat2(a0);
        world().nowDngMap->treasureBoxes[int(btEventInfo().itemTrapBox)].angle = stackFloat2;
        return 1;
    }

    // int _SET_IBOX_FINISH(RS_STACKDATA *, int): the script's SET_IBOX_FINISH.
    DC_FUNCTION(0x1bd740, "_SET_IBOX_FINISH__FP12RS_STACKDATAi", int, _SET_IBOX_FINISH, (int a0, int a1))
    {
        World &w = world();
        w.nowDngMap->treasureBoxes[int(btEventInfo().itemTrapBox)].angle = -30.0f;
        w.nowDngMap->treasureBoxes[int(btEventInfo().itemTrapBox)].closed = 0;
        return 1;
    }

    // int _SET_RANDOM_MAP(RS_STACKDATA *, int): the script's SET_RANDOM_MAP.
    DC_FUNCTION(0x1bc580, "_SET_RANDOM_MAP__FP12RS_STACKDATAi", int, _SET_RANDOM_MAP, (int a0, int a1))
    {
        if (world().nowDngMap->mapNumber == 1)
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
            return Float(a0->value);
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
        Pointer<IntVector> intVector(frame + 0xa0);
        Pointer<FVector> vector(frame + 0xe0);
        Pointer<FVector> vector2(frame + 0xf0);
        Pointer<IntRect> intRect(frame + 0x180);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29bc88 /* "element" */, -1);
        sceVu0CopyVector(vector.address, self->anchor);
        vector2->w = 1.0f;
        for (int i = 0; turn(i < 32); i++)
        {
            int cells = self->cells[i];
            if (self->alphas[i] > 0.0f)
            {
                Float f2 = self->sizeScale * (self->sizes[i] * self->scales[i]);
                sceVu0UnitMatrix(frame + 0x100);
                sceVu0RotMatrixY(frame + 0x140, frame + 0x100, self->angles[i]);
                sceVu0ApplyMatrix(vector2.address, frame + 0x140, int(AddressOf(self, offsets[i]).address));
                vector2->x += vector->x;
                vector2->y += vector->y;
                vector2->z += vector->z;
                if (MGRotTransPers3DSprite(intVector, frame + 0xd0, vector2, f2, f2 / 2.0f, 0) == 1)
                {
                    *Pointer<uint32_t>(frame + 0xb0) = *Pointer<uint32_t>(frame + 0xd0);
                    *Pointer<uint32_t>(frame + 0xb4) = intVector->y;
                    *Pointer<uint32_t>(frame + 0xb8) = intVector->z;
                    *Pointer<uint32_t>(frame + 0xc0) = intVector->x;
                    *Pointer<uint32_t>(frame + 0xc4) = *Pointer<uint32_t>(frame + 0xd4);
                    *Pointer<uint32_t>(frame + 0xc8) = *Pointer<uint32_t>(frame + 0xd8);
                    intRect->x = 96;
                    intRect->y = cells;
                    intRect->w = 64;
                    intRect->h = 48;
                    set3DSprite2(0, texture2, intRect, intVector, frame + 0xb0, frame + 0xc0, frame + 0xd0, fptoui(self->alphas[i]));
                }
            }
        }
    }

    // CWeaponElement::Init_Fire(float *): it calls fptosi, fptodp, dpadd, dptofp, sceVu0CopyVector, rand.
    DC_FUNCTION(0x1b9ac0, "Init_Fire__14CWeaponElementFPf", void, CWeaponElement_Init_Fire, (Pointer<CWeaponElement> self, int a1))
    {
        self->count = fptosi(12.0f * self->power) + 2;
        self->emitTime = fptosi(20.0f * self->power) + 10;
        self->emitInterval = 6 - fptosi(3.0f * self->power);
        self->emitWait = 0;
        self->cellTimer = 4;
        uint64_t fptodp2 = fptodp(0.4f * self->power);
        Float dptofp2 = dptofp(dpadd(0x3fe999999999999a, fptodp2));
        self->spread *= dptofp2;
        self->sizeScale = 0.5f + 0.7f * self->power;
        sceVu0CopyVector(int(AddressOf(self, gap004[12]).address), a1);
        for (int i = 0; turn(i < 32); i++)
        {
            self->scales[i] = 0.0f;
            self->alphas[i] = 0.0f;
        }
        for (int i = 0; turn(i < self->count); i++)
        {
            self->sizes[i] = 2.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
            self->scales[i] = 1.0f;
            self->alphas[i] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
            self->fading[i] = 0;
            Float spread = self->spread;
            self->offsets[i].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
            Float spread2 = self->spread;
            self->offsets[i].y = spread2 * Float(rand()) / 2.1474836e+09f - spread2 / 2.0f;
            Float spread3 = self->spread;
            self->offsets[i].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
            self->offsets[i].w = 1.0f;
            int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
            self->cells[i] = fptosi2 * 48;
        }
    }

    // CWeaponElement::Step_Fire(): it calls rand, fptosi.
    DC_FUNCTION(0x1b9e20, "Step_Fire__14CWeaponElementFv", void, CWeaponElement_Step_Fire, (Pointer<CWeaponElement> self))
    {
        int i = 0;
        for (int i2 = 0; turn(i2 < 32); i2++)
        {
            if (self->alphas[i2] <= 0.0f)
                i++;
            else
            {
                int rand2 = rand();
                self->offsets[i2].y += 0.01f + 0.6f * Float(rand2) / 2.1474836e+09f;
                Float f2 = self->scales[i2] - 0.01f;
                self->scales[i2] = f2;
                if (f2 <= 0.0f)
                {
                    self->scales[i2] = 0.0f;
                    self->alphas[i2] = 0.0f;
                }
                if (self->cellTimer == 4)
                {
                    int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                    self->cells[i2] = fptosi2 * 48;
                }
                if (self->fading[i2])
                {
                    Float f3 = self->alphas[i2] - 8.0f;
                    self->alphas[i2] = f3;
                    if (f3 <= 0.0f)
                        self->alphas[i2] = 0.0f;
                }
                else
                {
                    Float f3 = self->alphas[i2] + 16.0f;
                    self->alphas[i2] = f3;
                    if (f3 >= 128.0f)
                        self->fading[i2] = 1;
                }
            }
        }
        self->cellTimer--;
        if (!self->cellTimer)
            self->cellTimer = 4;
        int emitTime = self->emitTime;
        if (emitTime > 0)
        {
            self->emitTime = emitTime - 1;
            self->emitWait--;
            if (self->emitWait <= 0)
            {
                for (int i2 = 0; turn(i2 < 32); i2++)
                {
                    if (0.0f == self->alphas[i2])
                    {
                        self->sizes[i2] = 2.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
                        self->scales[i2] = 1.0f;
                        self->alphas[i2] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
                        self->fading[i2] = 0;
                        Float spread = self->spread;
                        self->offsets[i2].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
                        Float spread2 = self->spread;
                        self->offsets[i2].y = spread2 * Float(rand()) / 2.1474836e+09f - spread2 / 2.0f;
                        Float spread3 = self->spread;
                        self->offsets[i2].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
                        self->offsets[i2].w = 1.0f;
                        int fptosi2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                        self->cells[i2] = fptosi2 * 48;
                        Float f2 = Float(rand());
                        self->emitWait = fptosi(Float(self->emitInterval) * f2 / 2.1474836e+09f) + 1;
                        break;
                    }
                }
            }
        }
        if (i < 32)
            return;
        self->active = 0;
    }

    // CWeaponElement::Draw_Fire(): it calls CTextureManager::GetTexture, sceVu0CopyVector, MGRotTransPers3DSprite,
    // fptoui, set3DSprite.
    DC_FUNCTION(0x1ba300, "Draw_Fire__14CWeaponElementFv", void, CWeaponElement_Draw_Fire, (Pointer<CWeaponElement> self))
    {
        Frame<0x100> frame;
        Pointer<IntVector> intVector(frame + 0x90);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<IntRect> intRect(frame + 0xf0);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29bc88 /* "element" */, -1);
        sceVu0CopyVector(vector.address, int(AddressOf(self, gap004[12]).address));
        vector2->w = 1.0f;
        for (int i = 0; turn(i < 32); i++)
        {
            int cells = self->cells[i];
            if (self->alphas[i] > 0.0f)
            {
                Float f2 = self->sizeScale * (self->sizes[i] * self->scales[i]);
                vector2->x = vector->x + self->offsets[i].x;
                vector2->y = vector->y + self->offsets[i].y;
                vector2->z = vector->z + self->offsets[i].z;
                if (MGRotTransPers3DSprite(intVector, frame + 0xc0, vector2, f2, f2 / 2.0f, 0) == 1)
                {
                    *Pointer<uint32_t>(frame + 0xa0) = *Pointer<uint32_t>(frame + 0xc0);
                    *Pointer<uint32_t>(frame + 0xa4) = intVector->y;
                    *Pointer<uint32_t>(frame + 0xa8) = intVector->z;
                    *Pointer<uint32_t>(frame + 0xb0) = intVector->x;
                    *Pointer<uint32_t>(frame + 0xb4) = *Pointer<uint32_t>(frame + 0xc4);
                    *Pointer<uint32_t>(frame + 0xb8) = *Pointer<uint32_t>(frame + 0xc8);
                    intRect->x = 48;
                    intRect->y = cells;
                    intRect->w = 48;
                    intRect->h = 48;
                    set3DSprite2(0, texture2, intRect, intVector, frame + 0xa0, frame + 0xb0, frame + 0xc0, fptoui(self->alphas[i]));
                }
            }
        }
    }

    // CWeaponElement::Init_Thunder(float *): it calls fptosi, fptodp, dpadd, dptofp, rand, sceVu0Normalize,
    // sceVu0ScaleVectorXYZ.
    DC_FUNCTION(0x1ba4f0, "Init_Thunder__14CWeaponElementFPf", void, CWeaponElement_Init_Thunder, (Pointer<CWeaponElement> self, Pointer<FVector> a1))
    {
        Frame<0xb0> frame;
        Pointer<FVector> vector(frame + 0x90);
        self->count = fptosi(18.0f * self->power) + 6;
        self->boltCount = fptosi(7.0f * self->power) + 1;
        uint64_t fptodp2 = fptodp(0.4f * self->power);
        Float dptofp2 = dptofp(dpadd(0x3fe999999999999a, fptodp2));
        self->spread *= dptofp2;
        for (int i = 0; turn(i < self->count); i++)
        {
            self->velocities[i].x = 8.0f * Float(rand()) / 2.1474836e+09f - 4.0f;
            self->velocities[i].y = 4.0f * Float(rand()) / 2.1474836e+09f - 2.0f;
            self->velocities[i].z = 8.0f * Float(rand()) / 2.1474836e+09f - 4.0f;
            int n = int(AddressOf(self, velocities[i]).address);
            sceVu0Normalize(frame + 0xa0, n);
            sceVu0ScaleVectorXYZ(vector.address, frame + 0xa0, self->spread);
            int rand2 = rand();
            self->offsets[i].x = a1->x + self->velocities[i].x + vector->x * Float(rand2) / 2.1474836e+09f;
            int rand3 = rand();
            self->offsets[i].y = a1->y + self->velocities[i].y + vector->y * Float(rand3) / 2.1474836e+09f;
            int rand4 = rand();
            self->offsets[i].z = a1->z + self->velocities[i].z + vector->z * Float(rand4) / 2.1474836e+09f;
            self->offsets[i].w = 1.0f;
            sceVu0ScaleVectorXYZ(n, frame + 0xa0, 0.3f * Float(rand()) / 2.1474836e+09f);
            self->sizes[i] = 0.5f + 2.5f * Float(rand()) / 2.1474836e+09f;
            self->scales[i] = 1.0f;
            self->alphas[i] = 96.0f + Float(fptosi(64.0f * Float(rand()) / 2.1474836e+09f));
        }
        for (int i = 0; turn(i < self->boltCount); i++)
        {
            Float f2 = Float(rand());
            self->boltFrom[i] = fptosi(Float(self->count) * f2 / 2.1474836e+09f);
            Float f3 = Float(rand());
            self->boltTo[i] = fptosi(Float(self->count) * f3 / 2.1474836e+09f);
            int fptosi2 = fptosi(6.0f * Float(rand()) / 2.1474836e+09f);
            self->boltTimes[i] = fptosi2 * 3 + 3;
            self->boltFrames[i] = fptosi(4.0f * Float(rand()) / 2.1474836e+09f);
        }
    }

    // CWeaponElement::Step_Thunder(): it calls rand, fptosi.
    DC_FUNCTION(0x1baa20, "Step_Thunder__14CWeaponElementFv", void, CWeaponElement_Step_Thunder, (Pointer<CWeaponElement> self))
    {
        int i = 0;
        int i2 = 0;
        int count2;
        for (;;)
        {
            count2 = self->count;
            if (i2 >= count2)
                break;
            loopTurned();
            if (self->alphas[i2] <= 0.0f)
                i++;
            else
            {
                self->offsets[i2].x += self->velocities[i2].x;
                self->offsets[i2].y += self->velocities[i2].y;
                self->offsets[i2].z += self->velocities[i2].z;
                self->scales[i2] -= 0.01f;
                Float f2 = self->alphas[i2] - 4.0f;
                self->alphas[i2] = f2;
                if (f2 <= 3.0f)
                    self->alphas[i2] = 0.0f;
            }
            i2++;
        }
        if (i >= count2)
        {
            self->active = 0;
            return;
        }
        for (int i3 = 0; turn(i3 < self->boltCount); i3++)
        {
            self->boltTimes[i3]--;
            int boltTimes = self->boltTimes[i3];
            if (boltTimes <= 0)
            {
                Float f2 = Float(rand());
                self->boltFrom[i3] = fptosi(Float(self->count) * f2 / 2.1474836e+09f);
                Float f3 = Float(rand());
                self->boltTo[i3] = fptosi(Float(self->count) * f3 / 2.1474836e+09f);
                int fptosi2 = fptosi(6.0f * Float(rand()) / 2.1474836e+09f);
                self->boltTimes[i3] = fptosi2 * 3 + 3;
                self->boltFrames[i3] = fptosi(4.0f * Float(rand()) / 2.1474836e+09f);
            }
            else if (!(boltTimes % 3))
            {
                self->boltFrames[i3]++;
                if (self->boltFrames[i3] >= 4)
                    self->boltFrames[i3] = 0;
            }
        }
    }

    // CWeaponElement::Draw_Thunder(): it calls CTextureManager::GetTexture, sceVu0CopyVector, MGRotTransPers3DSprite,
    // fptoui, set3DSprite, MGRotTransPers.
    DC_FUNCTION(0x1bad00, "Draw_Thunder__14CWeaponElementFv", void, CWeaponElement_Draw_Thunder, (Pointer<CWeaponElement> self))
    {
        Frame<0x130> frame;
        Pointer<IntVector> intVector(frame + 0x90);
        Pointer<FVector> vector(frame + 0x100);
        Pointer<IntRect> intRect(frame + 0x110);
        Pointer<IntRect> intRect2(frame + 0x120);
        int texture2 = CTextureManager_GetTexture2(TexManager, 0x29bc88 /* "element" */, -1);
        sceVu0CopyVector(frame + 0xd0, self->anchor);
        for (int i = 0; turn(i < self->count); i++)
        {
            if (self->alphas[i] > 0.0f)
            {
                Float f2 = self->sizes[i] * self->scales[i];
                if (MGRotTransPers3DSprite(intVector, frame + 0xc0, AddressOf(self, offsets[i]), f2, f2 / 2.0f, 0) == 1)
                {
                    *Pointer<uint32_t>(frame + 0xa0) = *Pointer<uint32_t>(frame + 0xc0);
                    *Pointer<uint32_t>(frame + 0xa4) = intVector->y;
                    *Pointer<uint32_t>(frame + 0xa8) = intVector->z;
                    *Pointer<uint32_t>(frame + 0xb0) = intVector->x;
                    *Pointer<uint32_t>(frame + 0xb4) = *Pointer<uint32_t>(frame + 0xc4);
                    *Pointer<uint32_t>(frame + 0xb8) = *Pointer<uint32_t>(frame + 0xc8);
                    intRect->x = 0;
                    intRect->y = 0;
                    intRect->w = 48;
                    intRect->h = 48;
                    set3DSprite2(0, texture2, intRect, intVector, frame + 0xa0, frame + 0xb0, frame + 0xc0, fptoui(self->alphas[i]));
                }
            }
        }
        Quad quad = *Pointer<Quad>(0x26b2d0);
        *Pointer<Quad>(frame + 0xe0) = *Pointer<Quad>(0x26b2c0);
        *Pointer<Quad>(frame + 0xe0 + 16) = quad;
        for (int i = 0; turn(i < self->boltCount); i++)
        {
            sceVu0CopyVector(vector.address, int(AddressOf(self, offsets[self->boltFrom[i]]).address));
            vector->y += 1.0f;
            MGRotTransPers(intVector, vector, 0);
            vector->y -= 2.0f;
            MGRotTransPers(frame + 0xa0, vector, 0);
            sceVu0CopyVector(vector.address, int(AddressOf(self, offsets[self->boltTo[i]]).address));
            vector->y += 1.0f;
            MGRotTransPers(frame + 0xb0, vector, 0);
            vector->y -= 2.0f;
            MGRotTransPers(frame + 0xc0, vector, 0);
            Pointer<DrawThunderFrame> drawThunderFrame((self->boltFrames[i] << 3) + (frame + 0));
            int y4 = drawThunderFrame->boltCells[0].y;
            intRect2->x = drawThunderFrame->boltCells[0].x;
            intRect2->y = y4;
            intRect2->w = 24;
            intRect2->h = 104;
            set3DSprite2(0, texture2, intRect2, intVector, frame + 0xa0, frame + 0xb0, frame + 0xc0, fptoui(1.6f * self->alphas[self->boltFrom[i]]));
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
        edEventInfo().projection = -1.0f;
        edEventInfo().player = CharaMain;
        for (int i = 0; turn(i < 6); i++)
            NPCUnit[i].rootFrame = 0;
        edEventInfo().villagers = 0x1ea8460;
        edEventInfo().charaBlockBase = 32;
        edEventInfo().playerExtTex = 17;
        edEventInfo().villagerCount = 6;
        edEventInfo().villagerInfo = 0;
        int i = 0;
        for (;;)
        {
            if (i >= 8)
            {
                edEventInfo().mesWin[1] = BtEventMes0;
                edEventInfo().mesWin[2] = BtEventMes1;
                EdEventAllClear();
                return;
            }
            loopTurned();
            g_EdEventInfo->mesWin[i] = nullptr;
            i++;
        }
    }

    // GetObjHDL(int): it calls printf.
    DC_FUNCTION(0x1bb200, "GetObjHDL__Fi", int, GetObjHDL, (int a0))
    {
        if (a0 >= 0 && a0 < 32)
            return (BtObjHdl + a0).address;
        printf(int(0x29bc90 /* "** obj hdl err **\n" */));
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
            g_BtEventInfo->itemList[i] = GetStackInt2(n2);
        }
        btEventInfo().itemListed = 0;
        if (a1 >= 2)
            btEventInfo().itemListed = 1;
        g_BtEventInfo->itemList[i] = -1;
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
            int frame2 = objHDL->frame.address;
            if (frame2)
                CFrame_SetPosition2(frame2, stackFloat2, stackFloat22, stackFloat23);
        }
        if (objHDL->kind == 1)
        {
            Pointer<DngNpc> npc = objHDL->npc;
            if (npc)
                callAt<void>(npc->chara.vtable->setPositionXyz, int(npc.address), Float(stackFloat2), Float(stackFloat22), Float(stackFloat23));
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
            int frame2 = objHDL->frame.address;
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
            Pointer<DngNpc> npc = objHDL->npc;
            if (npc)
            {
                Float angleLimit = AngleLimit(stackFloat2);
                Float angleLimit2 = AngleLimit(stackFloat22);
                Float angleLimit3 = AngleLimit(stackFloat23);
                callAt<void>(npc->chara.vtable->setRotationXyz, int(npc.address), Float(angleLimit), Float(angleLimit2), Float(angleLimit3));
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
            Pointer<CFrame> frame2 = objHDL->frame;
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
        Pointer<DngNpc> npc = objHDL->npc;
        if (!npc)
            return 1;
        Pointer<CFrame> rootFrame = npc->chara.rootFrame;
        if (!rootFrame)
            return 1;
        int n = 2;
        if (stackInt22)
            n = 1;
        rootFrame->attr.drawFlags = n;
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
            int n2 = n;
            btEventInfo().scriptReload = GetStackInt2(n2);
            btEventInfo().fadeBetween = GetStackInt2(n2 + 8);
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
    DC_FUNCTION(0x1bce40, "_SET_MAIN_CHR2__FP12RS_STACKDATAi", int, _SET_MAIN_CHR2, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt2 = GetStackInt2(a0);
        int stackInt22 = 0;
        if (a1 == 2)
            stackInt22 = GetStackInt2(n);
        if (stackInt2 < 0 || stackInt2 >= 6)
            return 1;
        selectChrUnit(stackInt2, stackInt22);
        btEventInfo().mainChr = stackInt2;
        return 1;
    }
    DC_WAITS(0x1bce40);

    // _RESET_MAIN_CHR(RS_STACKDATA *, int): it calls selectChrUnit.
    DC_FUNCTION(0x1bcee0, "_RESET_MAIN_CHR__FP12RS_STACKDATAi", void, _RESET_MAIN_CHR, (int a0, int a1))
    {
        int mainChr = btEventInfo().mainChr;
        if (mainChr == -1)
            return;
        selectChrUnit(mainChr, 0);
        btEventInfo().mainChr = -1;
    }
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
        InitBee(NPCUnit[btEventInfo().beeNo].rootFrame, 15);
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
    DC_FUNCTION(0x1bd5d0, "_SET_ACTIVE_ITEM_ICON__FP12RS_STACKDATAi", int, _SET_ACTIVE_ITEM_ICON, (int a0, int a1))
    {
        LoadActiveItemIcon();
        return 1;
    }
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
        int i = 0;
        do
        {
            int func2 = ext_func_info_2[i].func;
            if (!func2)
                return;
            for (int i2 = 0; turn(i2 < i); i2++)
            {
                int no2 = ext_func_info_2[i].no;
                if (no2 == ext_func_info_2[i2].no)
                {
                    printf(int(0x29bd60 /* "same ext_func_no!!!\n" */), no2, i2, int(i * 8), func2);
                    do
                    {
                    } while (turn(true));
                }
            }
            int no2 = ext_func_info_2[i].no;
            if (no2 >= 0 && no2 < 1500)
                ext_func[no2] = func2;
            else
                printf(int(0x29bd80 /* "ext func over!!" */));
            i++;
        } while (turn(true));
    }

    // PresetSmallItemNo_Get(int, int, int, int): it calls memcpy, GetNumHowManyItemsHave, printf, rand, fptosi.
    DC_FUNCTION(0x1bfef0, "PresetSmallItemNo_Get__Fiiii", int, PresetSmallItemNo_Get, (int a0, int a1, int a2, int a3))
    {
        Frame<0x5d0> frame;
        Pointer<PresetSmallItemFrame> presetSmallItemFrame(frame + 0x0);
        Pointer<SmallItemList> smallItemList(ItemPutListPtr[a0 + a2 * 7]);
        int memcpy2 = memcpy(frame + 0x2b0, (ItemSetRateTbl + a0 * 4).address, 380);
        for (int i = 257; turn(i < 380); i++)
        {
            memcpy2 = GetNumHowManyItemsHave(i);
            if (memcpy2 > 0)
            {
                if (memcpy2 == 1)
                    Element(PresetSmallItemFrame, chances, i * 2 + presetSmallItemFrame.address + 686) -= 10;
                if (memcpy2 >= 2)
                    Element(PresetSmallItemFrame, chances, i * 2 + presetSmallItemFrame.address + 686) -= 20;
                if (Element(PresetSmallItemFrame, chances, i * 2 + presetSmallItemFrame.address + 686) <= 0)
                    Element(PresetSmallItemFrame, chances, i * 2 + presetSmallItemFrame.address + 686) = 0;
            }
        }
        int i = 0;
        int n = -1;
        do
        {
            int floor2 = smallItemList[i].floor;
            if (floor2 == -1)
                break;
            int n2 = a1 + 1;
            if (n2 == floor2)
                n = n2;
            i++;
        } while (turn(true));
        if (n == -1)
        {
            if (a1 < Element(DunPrizeTables, deepFloors, (floorNum + a0 * 4).address))
                n = 256;
            else
                n = 255;
        }
        int i2 = 0;
        while (n != smallItemList[i2].floor)
        {
            i2++;
            if (i2 >= 128)
            {
                printf(int(0x29bde0 /* "err itembox list \n" */), i2, n);
                return -1;
            }
            loopTurned();
        }
        if (a3)
        {
            int i3 = 0;
            int i4 = 0;
            for (;;)
            {
                int items = smallItemList->items[i2 * 130 + i3];
                if (items == -1)
                    break;
                loopTurned();
                if (items >= 81 && items < 257)
                {
                    presetSmallItemFrame->candidates[i4] = items;
                    i4++;
                }
                i3++;
            }
            int i5 = 0;
            do
            {
                Float f2 = Float(i4) * Float(rand()) / 2.1474836e+09f;
                int fptosi2 = fptosi(f2);
                int i6 = fptosi2;
                if (f2 - Float(fptosi2) > 0.0f)
                    i6++;
                if (i6 < 0 || i6 >= i4)
                    i6 = 0;
                int fptosi3 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                int candidates = presetSmallItemFrame->candidates[i6];
                if (Element(PresetSmallItemFrame, chances, candidates * 2 + (frame + 0x2b0) - 2) < fptosi3)
                    return candidates;
                i5++;
            } while (turn(i5 < 65535));
            return -1;
        }
        if (a3)
            return memcpy2;
        int i3 = 0;
        int i4 = 0;
        for (;;)
        {
            int items = smallItemList->items[i2 * 130 + i3];
            if (items == -1)
                break;
            loopTurned();
            if (items >= 257)
            {
                presetSmallItemFrame->candidates[i4] = items;
                i4++;
            }
            i3++;
        }
        if (!i4)
            return -1;
        int i5 = 0;
        do
        {
            Float f2 = Float(i4) * Float(rand()) / 2.1474836e+09f;
            int fptosi2 = fptosi(f2);
            int i6 = fptosi2;
            if (f2 - Float(fptosi2) > 0.0f)
                i6++;
            if (i6 < 0 || i6 >= i4)
                i6 = 0;
            int fptosi3 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
            int candidates = presetSmallItemFrame->candidates[i6];
            if (Element(PresetSmallItemFrame, chances, candidates * 2 + (frame + 0x2b0) - 2) < fptosi3)
                return candidates;
            i5++;
        } while (turn(i5 < 65535));
        return -1;
    }
}
