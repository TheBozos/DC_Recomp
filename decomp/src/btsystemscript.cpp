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
        Pointer<char> file(frame + 0x10);
        Pointer<FileSize> fileSize(frame + 0x3c);
        World &w = world();
        sprintf(file, 0x29bcb0 /* "dun/script/d0%d/event.stb" */, n + 1);
        btSystemScriptFileBuffer().used = 0;
        w.btSystemScript = btSystemScriptFileBuffer().base + (btSystemScriptFileBuffer().used << 4);
        LoadFile(file, w.btSystemScript, fileSize);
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
        Pointer<FVector> pos(frame + 0x30);
        Pointer<FVector> ref(frame + 0x40);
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
            sceVu0CopyVector(pos, AddressOf(CharaMain, posX));
            CObject_GetRotation2(CharaMain, ref);
            Float angle2 = ref->y + edEventInfo().resetCameraAngle;
            if (angle2 > 3.141592f)
                angle2 -= 6.2831855f;
            CCameraFollow_SetAngleSoon(MainCamera_3, angle2);
            CCameraFollow_SetFollow(MainCamera_3, pos->x, 16.0f + pos->y - 3.0f, pos->z);
            CCameraFollow_Step(MainCamera_3, -1);
        }
        if (edEventInfo().resetCamera < 0)
        {
            CCamera_GetPos(SubCamera, pos);
            CCamera_GetRef(SubCamera, ref);
            CCameraFollow_FollowOff(MainCamera_3);
            CCamera_SetPos(MainCamera_3, pos);
            CCamera_SetRef(MainCamera_3, ref);
            CCameraFollow_Step(MainCamera_3, -1);
            CCameraFollow_Step(MainCamera_3, 1);
            CCameraFollow_FollowOn(MainCamera_3);
            CCameraFollow_SetHeight(MainCamera_3, pos->y - ref->y);
            CCameraFollow_SetFollow(MainCamera_3, ref->x, ref->y, ref->z);
            uint64_t fptodp2 = fptodp(pos->x - ref->x);
            CCameraFollow_SetAngleSoon(MainCamera_3, dptofp(atan2(fptodp2, fptodp(pos->z - ref->z))));
            CCameraFollow_Step(MainCamera_3, -1);
            CCameraFollow_Step(MainCamera_3, 1);
        }
        w.dunCamera = MainCamera_3.as<CCamera>();
    }

    // int _GET_RUBY_ELEMENT(RS_STACKDATA *, int): the script gets Ruby's element this floor (dunRubyElement).
DC_FUNCTION(0x1bd010, "_GET_RUBY_ELEMENT__FP12RS_STACKDATAi", int, _GET_RUBY_ELEMENT, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack3(args, world().dunRubyElement);
        return 1;
    }

    // void BtSystemScriptInit(): the floor's battle script started (btScriptActive 1, dunEventMode 1), the camera's
    // place kept, the events and the script's state cleared.
    DC_FUNCTION(0x1bb310, "BtSystemScriptInit__Fv", void, BtSystemScriptInit, ())
    {
        Frame<0x30> frame;
        Pointer<FVector> pos(frame + 0x10);
        Pointer<FVector> ref(frame + 0x20);
        World &w = world();
        w.dunEventMode = 1;
        w.btScriptActive = 1;
        CCamera_GetPos(w.dunCamera, pos);
        CCamera_GetRef(w.dunCamera, ref);
        CCameraFollow_FollowOff(SubCamera);
        CCamera_SetPos(SubCamera, pos);
        CCamera_SetRef(SubCamera, ref);
        CCameraFollow_Step(SubCamera, -1);
        w.dunCamera = SubCamera.as<CCamera>();
        CCameraFollow_FollowOff(w.dunCamera);
        w.dunStatus->pickUpShown = 1;
        edEventInfo().projection = -1.0f;
        edEventInfo().camera = w.dunCamera.as<CCameraFollow>();
        edEventInfo().player = CharaMain;
        for (int i = 0; turn(i < 6); i++)
            NPCUnit[i].rootFrame = 0;
        edEventInfo().villagers = NPCUnit;
        edEventInfo().charaBlockBase = 32;
        edEventInfo().playerExtTex = 17;
        edEventInfo().villagerCount = 6;
        edEventInfo().villagerInfo = nullptr;
        for (int i = 0; turn(i < 8); i++)
            g_EdEventInfo->mesWin[i] = nullptr;
        edEventInfo().mesWin[1] = BtEventMes0;
        edEventInfo().mesWin[2] = BtEventMes1;
        Pointer<CSaveData> configData = CSaveData_GetConfigData(w.saveDataPtr);
        Float textSpeed;
        if (configData->messageSpeed)
            textSpeed = 0.6f;
        else
            textSpeed = 0.3f;
        edEventInfo().mesWin[1]->textSpeed = textSpeed;
        edEventInfo().mesWin[2]->textSpeed = textSpeed;
        edEventInfo().mesWin[1]->textSpeedNormal = textSpeed;
        edEventInfo().mesWin[2]->textSpeedNormal = textSpeed;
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
    DC_FUNCTION(0x1bd270, "_BOM_SET__FP12RS_STACKDATAi", int, _BOM_SET, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x60> frame;
        Pointer<FVector> pos(frame + 0x30);
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> direction(frame + 0x50);
        World &w = world();
        copyBytes(vector, 0x26b300, 16);
        sceVu0CopyVector(pos, AddressOf(CharaMain, posX));
        pos->y += 16.0f;
        pos->z -= 3.0f;
        int dunNumber = w.dunNumber;
        int setBombEffect = SetBombEffect(pos, 1, dunNumber * 20 + 20, 0.8f);
        if (setBombEffect != -1)
        {
            Pointer<CCollisionData> dunCollision = w.dunCollision;
            sceVu0Normalize(direction, vector);
            sceVu0ScaleVectorXYZ(AddressOf(dunCollision, entries[setBombEffect].vec20[0]), direction, 0.8f);
        }
        btActStatus().bombWait = 30;
        return 1;
    }

    // int _SET_STATUS_ERR(RS_STACKDATA *, int): the script's status error set.
    DC_FUNCTION(0x1bd370, "_SET_STATUS_ERR__FP12RS_STACKDATAi", int, _SET_STATUS_ERR, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x20> frame;
        Pointer<FVector> pos(frame + 0x10);
        BtSetStatusErr(GetStackInt2(args));
        sceVu0CopyVector(pos, AddressOf(CharaMain, posX));
        pos->y += 16.0f;
        CCollisionData_Set(world().dunCollision, pos, 2, 2, 5.0f, 0.0f, 1, 2, 0, 0);
        return 1;
    }

    // int _GET_PIERO_ITEM(RS_STACKDATA *, int): the script's Piero item got (by dunNumber).
    DC_FUNCTION(0x1bd790, "_GET_PIERO_ITEM__FP12RS_STACKDATAi", int, _GET_PIERO_ITEM, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x30> frame;
        Pointer<GetPieroItemScriptFrame> getPieroItemScriptFrame(frame + 0x0);
        World &w = world();
        GetPieroItem(w.dunNumber, w.btUraDungeon, AddressOf(getPieroItemScriptFrame, item0), AddressOf(getPieroItemScriptFrame, item1));
        SetStack3(args, getPieroItemScriptFrame->item0);
        SetStack3(args + 1, getPieroItemScriptFrame->item1);
        return 1;
    }

    // int GET_FLOOR_LEVEL(RS_STACKDATA *, int): the script command that pushes the floor now (the dungeon's status
    // (UserStatus, dunStatus: the CDngStatusData in the save data)).
    DC_FUNCTION(0x1bba00, "_GET_FLOOR_LEVEL__FP12RS_STACKDATAi", int, _GET_FLOOR_LEVEL, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack3(args, world().dunStatus->floor);
        return 1;
    }

    // int SET_FLOOR_LEVEL(RS_STACKDATA *, int): the floor set (SetNowFloor).
    DC_FUNCTION(0x1bba30, "_SET_FLOOR_LEVEL__FP12RS_STACKDATAi", int, _SET_FLOOR_LEVEL, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        CDngStatusData_SetNowFloor(world().dunStatus, stackInt);
        return 1;
    }

    // int GET_OLD_FLOOR_LEVEL(RS_STACKDATA *, int): the last floor pushed.
    DC_FUNCTION(0x1bba70, "_GET_OLD_FLOOR_LEVEL__FP12RS_STACKDATAi", int, _GET_OLD_FLOOR_LEVEL, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack3(args, world().dunStatus->lastFloor);
        return 1;
    }

    // int CHECK_EVENT_FLG(RS_STACKDATA *, int): the active character's event flag pushed (ChkEventFlag).
    DC_FUNCTION(0x1bbbc0, "_CHECK_EVENT_FLG__FP12RS_STACKDATAi", int, _CHECK_EVENT_FLG, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        SetStack3(args + 1, CUserStatus_ChkEventFlag(world().dunStatus, stackInt));
        return 1;
    }

    // int SET_EVENT_FLG(RS_STACKDATA *, int): an event flag set.
    DC_FUNCTION(0x1bbc10, "_SET_EVENT_FLG__FP12RS_STACKDATAi", int, _SET_EVENT_FLG, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        int stackInt2 = GetStackInt2(args + 1);
        Pointer<CDngStatusData> dunStatus = world().dunStatus;
        if (stackInt < 0)
            return 1;
        if (stackInt >= 50)
            return 1;
        dunStatus->eventFlags[stackInt] = stackInt2;
        return 1;
    }

    // int LOAD_DUNGEON_MAP2(RS_STACKDATA *, int): the floor's map loaded (BtMapJumpLoad).
    DC_FUNCTION(0x1bc510, "_LOAD_DUNGEON_MAP2__FP12RS_STACKDATAi", int, _LOAD_DUNGEON_MAP2, (Pointer<ScriptStackData> args, int argCount))
    {
        world().dunStatus->limitZone = -1;
        BtMapJumpLoad(BtLoadMapFileName);
        return 1;
    }
    DC_WAITS(0x1bc510);

    // int CHK_ATRA_HAVE(RS_STACKDATA *, int): whether an Atla is had (GetAtraTipNowHave).
    DC_FUNCTION(0x1bc7f0, "_CHK_ATRA_HAVE__FP12RS_STACKDATAi", int, _CHK_ATRA_HAVE, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int stackInt = GetStackInt2(args);
        int atraTipNowHave = GetAtraTipNowHave(stackInt, w.dunStatus->dungeon);
        printf(0x29bd28 /* "%d,%d --> %d\n" */, stackInt, w.dunStatus->dungeon, atraTipNowHave);
        SetStack3(args + 1, atraTipNowHave);
        return 1;
    }

    // int GET_NOW_USER_ID(RS_STACKDATA *, int): the active character pushed.
    DC_FUNCTION(0x1bc990, "_GET_NOW_USER_ID__FP12RS_STACKDATAi", int, _GET_NOW_USER_ID, (Pointer<ScriptStackData> args, int argCount))
    {
        int chara2 = world().dunStatus->chara;
        printf(0x29bd38 /* "get id = %d\n" */, chara2);
        SetStack3(args, chara2);
        return 1;
    }

    // int SET_LIMMIT_ZONE(RS_STACKDATA *, int): the floor's restriction zone set, its sound loaded.
    DC_FUNCTION(0x1bcf30, "_SET_LIMMIT_ZONE__FP12RS_STACKDATAi", int, _SET_LIMMIT_ZONE, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        world().dunStatus->limitZone = stackInt;
        SndSPSeLoad(27);
        return 1;
    }

    // int SET_DEAD_FLAG(RS_STACKDATA *, int): the dungeon's dead flag set (SetDead).
    DC_FUNCTION(0x1bcf70, "_SET_DEAD_FLAG__FP12RS_STACKDATAi", int, _SET_DEAD_FLAG, (Pointer<ScriptStackData> args, int argCount))
    {
        CDngStatusData_SetDead(world().dunStatus);
        return 1;
    }

    // int SET_RES_LIMMIT_ZONE(RS_STACKDATA *, int): the restriction zone set again (SetResLimmitZone).
    DC_FUNCTION(0x1bd090, "_SET_RES_LIMMIT_ZONE__FP12RS_STACKDATAi", int, _SET_RES_LIMMIT_ZONE, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        CDngStatusData_SetResLimmitZone(w.dunStatus);
        if (w.dunStatus->limitZone == -1)
            return 1;
        SndSPSeLoad(27);
        return 1;
    }

    // int CLEAR_DEAMON_SHAFT(RS_STACKDATA *, int): the Demon Shaft marked cleared.
    DC_FUNCTION(0x1bd0e0, "_CLEAR_DEAMON_SHAFT__FP12RS_STACKDATAi", int, _CLEAR_DEAMON_SHAFT, (Pointer<ScriptStackData> args, int argCount))
    {
        CDngStatusData_ClearDeamonShaft(world().dunStatus);
        return 1;
    }

    // int GET_MAP_CODE(RS_STACKDATA *, int): the dungeon's map code pushed.
    DC_FUNCTION(0x1bd5a0, "_GET_MAP_CODE__FP12RS_STACKDATAi", int, _GET_MAP_CODE, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack3(args, world().dunStatus->dungeon + 1);
        return 1;
    }

    // int GET_CHR_ID(RS_STACKDATA *, int): the active character's id pushed.
    DC_FUNCTION(0x1e4870, "_GET_CHR_ID__FP12RS_STACKDATAi", int, _GET_CHR_ID, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack5(args, world().dunStatus->chara);
        return 1;
    }

    // int GUARD_SEARCH(RS_STACKDATA *, int): whether the player faces a point within reach (the guard's search).
    DC_FUNCTION(0x1e6200, "_GUARD_SEARCH__FP12RS_STACKDATAi", int, _GUARD_SEARCH, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x70> frame;
        Pointer<FVector> vector(frame + 0x40);
        Pointer<FVector> out(frame + 0x50);
        Pointer<FVector> direction(frame + 0x60);
        World &w = world();
        int currentUnit = w.nowMonstorUnit->currentUnit;
        sceVu0CopyVector(vector, AddressOf(CharaMain, posX));
        Pointer<CMonstorUnit> nowMonstorUnit = w.nowMonstorUnit;
        nowMonstorUnit->units[currentUnit].charas[0].vtable->getPositionPtr(AddressOf(nowMonstorUnit, units[currentUnit]), out);
        Float distVector = DistVector2(vector, out);
        *direction = {out->x - vector->x, 0.0f, out->z - vector->z, 1.0f};
        sceVu0Normalize(direction, direction);
        uint64_t fptodp2 = fptodp(sceVu0InnerProduct(AddressOf(g_BtActStatus, dirX), direction));
        if (game_dpfge(fptodp2, 0x3fd6666666666666))
            btActStatus().sinceAttack = 3600;
        SetStack5(args, btActStatus().sinceAttack);
        SetStack6(args + 1, distVector);
        SetStack5(args + 2, w.dunStatus->chara);
        return 1;
    }

    // int GET_USER_STATUS(RS_STACKDATA *, int): one of the active character's values pushed (life, max life...).
    DC_FUNCTION(0x1e64f0, "_GET_USER_STATUS__FP12RS_STACKDATAi", int, _GET_USER_STATUS, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt3(args);
        Pointer<CDngStatusData> dunStatus = world().dunStatus;
        int chara2 = dunStatus->chara;
        int statusTimers = 0;
        if (dunStatus->statusErrors[chara2] && stackInt)
            statusTimers = dunStatus->statusTimers[chara2];
        SetStack5(args + 1, statusTimers);
        return 1;
    }

    // int GetPieroItem(int, int, int *, int *): the clown's prize item picked.
    DC_FUNCTION(0x1bfab0, "GetPieroItem__FiiPiPi", void, GetPieroItem, (int dunNumber, int btUraDungeon, Pointer<int> out, Pointer<int> out2))
    {
        Pointer<PieroPrizeSet> prizes = Element(DunPrizeTables, prizes, (PieroItemListPtr + (dunNumber + btUraDungeon * 7)).address);
        Pointer<uint16_t> chances = Element(DunPrizeTables, chances, (ItemSetRateTbl + dunNumber).address);
        if (world().dunStatus->floor < floorNum[dunNumber])
        {
            int count0 = prizes->count0;
            int count1 = prizes->count1;
            int n = -1;
            int n2 = -1;
            while (turn(n == -1))
            {
                n = fptosi(Float(count0) * Float(rand()) / 2.1474836e+09f);
                if (n >= count0)
                    n = 0;
                int n3 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                if (int16_t(chances[int(prizes->items0[n]) - 1]) >= n3)
                    n = -1;
            }
            for (;;)
            {
                if (n2 != -1)
                {
                    *out = prizes->items0[n];
                    *out2 = prizes->items1[n2];
                    return;
                }
                loopTurned();
                n2 = fptosi(Float(count1) * Float(rand()) / 2.1474836e+09f);
                if (n2 >= count1)
                    n2 = 0;
                int n3 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                if (int16_t(chances[int(prizes->items1[n2]) - 1]) >= n3)
                    n2 = -1;
            }
        }
        int count0 = prizes.as<PieroPrizes>()->deep.count0;
        int count1 = prizes.as<PieroPrizes>()->deep.count1;
        int n = -1;
        int n2 = -1;
        while (turn(n == -1))
        {
            n = fptosi(Float(count0) * Float(rand()) / 2.1474836e+09f);
            if (n >= count0)
                n = 0;
            int n3 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
            if (int16_t(chances[int(prizes->items0[n + 130]) - 1]) >= n3)
                n = -1;
        }
        for (;;)
        {
            if (n2 != -1)
            {
                *out = prizes->items0[n + 130];
                *out2 = prizes->items1[n2 + 130];
                return;
            }
            loopTurned();
            n2 = fptosi(Float(count1) * Float(rand()) / 2.1474836e+09f);
            if (n2 >= count1)
                n2 = 0;
            int n3 = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
            if (int16_t(chances[int(prizes->items1[n2 + 130]) - 1]) >= n3)
                n2 = -1;
        }
    }

    // int _GET_OBJHDL(RS_STACKDATA *, int): the script's GET_OBJHDL: an object's handle on the floor map.
    DC_FUNCTION(0x1bbc80, "_GET_OBJHDL__FP12RS_STACKDATAi", int, _GET_OBJHDL, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        int stackInt = GetStackInt2(args);
        int stackInt2 = GetStackInt2(args + 1);
        int stackString = GetStackString2(args + 2);
        Pointer<BtObjHandle> objHDL = GetObjHDL(stackInt);
        if (stackInt2 != -1)
        {
            Pointer<CFrame> searchFrame = CDungeonParts_GetSearchFrame(AddressOf(w.nowDngMap, parts[stackInt2]), stackString);
            if (searchFrame)
            {
                objHDL->frame = searchFrame;
                objHDL->kind = 0;
                return 1;
            }
            printf(0x29bcd0 /* "******** Frame NotFount %s *******\n" */, stackString);
            objHDL->frame = nullptr;
            objHDL->kind = 0;
            return 1;
        }
        int frameSearch = CDungeonMap_GetFrameSearch(w.nowDngMap, stackString);
        if (frameSearch)
        {
            objHDL->frame = Pointer<CFrame>(frameSearch);
            objHDL->kind = 0;
            return 1;
        }
        printf(0x29bd00 /* "******** All Frame NotFount %s *******\n" */, stackString);
        objHDL->frame = nullptr;
        objHDL->kind = 0;
        return 1;
    }

    // int _GET_NPC_OBJHDL(RS_STACKDATA *, int): the script's GET_NPC_OBJHDL.
    DC_FUNCTION(0x1bcb30, "_GET_NPC_OBJHDL__FP12RS_STACKDATAi", int, _GET_NPC_OBJHDL, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        int stackInt2 = GetStackInt2(args + 1);
        Pointer<BtObjHandle> objHDL = GetObjHDL(stackInt);
        if (stackInt2 < 0 || stackInt2 >= 4)
        {
            printf(0x29bd48 /* "over err\n" */);
            return 1;
        }
        Pointer<DngMap> nowDngMap = world().nowDngMap;
        if (nowDngMap->npcs[stackInt2].chara.rootFrame)
        {
            objHDL->npc = AddressOf(nowDngMap, npcs[stackInt2]);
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
    DC_FUNCTION(0x1bcc00, "_SET_MOTION_OBJHDL__FP12RS_STACKDATAi", int, _SET_MOTION_OBJHDL, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        Pointer<ScriptStackData> arg = args + 2;
        int stackInt2 = GetStackInt2(args + 1);
        int stackFloat = -1;
        int stackInt3 = 0;
        if (argCount >= 3)
            stackFloat = fptosi(GetStackFloat2(arg++));
        if (argCount >= 4)
            stackInt3 = GetStackInt2(arg);
        Pointer<DngMap> nowDngMap = world().nowDngMap;
        if (!nowDngMap->npcs[stackInt].chara.rootFrame)
            return 1;
        if (argCount < 3)
            CDungeonMap_NPCSetMotion(nowDngMap, stackInt, stackInt2);
        else
            CDungeonMap_NPCSetMotion2(nowDngMap, stackInt, stackInt2, Float(stackFloat), stackInt3);
        return 1;
    }

    // int _SET_NPC_ON_OFF(RS_STACKDATA *, int): the script's SET_NPC_ON_OFF.
    DC_FUNCTION(0x1bcd40, "_SET_NPC_ON_OFF__FP12RS_STACKDATAi", int, _SET_NPC_ON_OFF, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        int stackInt2 = GetStackInt2(args + 1);
        Pointer<DngMap> nowDngMap = world().nowDngMap;
        if (!nowDngMap->npcs[stackInt].chara.rootFrame)
            return 1;
        nowDngMap->npcs[stackInt].on = stackInt2;
        return 1;
    }

    // int _GET_GATEKEY_NO(RS_STACKDATA *, int): the script's GET_GATEKEY_NO.
    DC_FUNCTION(0x1bcdd0, "_GET_GATEKEY_NO__FP12RS_STACKDATAi", int, _GET_GATEKEY_NO, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack3(args, world().nowDngMap->gateKeyNo);
        return 1;
    }

    // int _GET_ITEM_TRAPID(RS_STACKDATA *, int): the script's GET_ITEM_TRAPID.
    DC_FUNCTION(0x1bd1e0, "_GET_ITEM_TRAPID__FP12RS_STACKDATAi", int, _GET_ITEM_TRAPID, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack3(args, world().nowDngMap->treasureBoxes[int(btEventInfo().itemTrapBox)].itemTrap);
        return 1;
    }

    // int _RESET_ITEM_TRAP(RS_STACKDATA *, int): the script's RESET_ITEM_TRAP.
    DC_FUNCTION(0x1bd230, "_RESET_ITEM_TRAP__FP12RS_STACKDATAi", int, _RESET_ITEM_TRAP, (Pointer<ScriptStackData> args, int argCount))
    {
        world().nowDngMap->treasureBoxes[int(btEventInfo().itemTrapBox)].itemTrap = 0;
        btEventInfo().itemTrapBox = 0;
        return 1;
    }

    // int _SET_ATRA(RS_STACKDATA *, int): the script's SET_ATRA: the floor's Atla.
    DC_FUNCTION(0x1bc880, "_SET_ATRA__FP12RS_STACKDATAi", int, _SET_ATRA, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x20> frame;
        Pointer<FVector> atraBoll(frame + 0x10);
        atraBoll->x = GetStackFloat2(args);
        atraBoll->y = GetStackFloat2(args + 1);
        atraBoll->z = GetStackFloat2(args + 2);
        atraBoll->w = 1.0f;
        int stackInt = GetStackInt2(args + 3);
        CDungeonMap_SetAtraBoll(world().nowDngMap, atraBoll, stackInt);
        return 1;
    }

    // int _SET_IBOX(RS_STACKDATA *, int): the script's SET_IBOX: an item box.
    DC_FUNCTION(0x1bc900, "_SET_IBOX__FP12RS_STACKDATAi", int, _SET_IBOX, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x20> frame;
        Pointer<FVector> vector(frame + 0x10);
        vector->x = GetStackFloat2(args);
        vector->y = GetStackFloat2(args + 1);
        vector->z = GetStackFloat2(args + 2);
        vector->w = 1.0f;
        int stackInt = GetStackInt2(args + 3);
        CDungeonMap_SetTreasureBox(world().nowDngMap, vector, stackInt, 1, 0);
        return 1;
    }

    // int _SET_IBOX_ANGLE(RS_STACKDATA *, int): the script's SET_IBOX_ANGLE.
    DC_FUNCTION(0x1bd6f0, "_SET_IBOX_ANGLE__FP12RS_STACKDATAi", int, _SET_IBOX_ANGLE, (Pointer<ScriptStackData> args, int argCount))
    {
        Float stackFloat = GetStackFloat2(args);
        world().nowDngMap->treasureBoxes[int(btEventInfo().itemTrapBox)].angle = stackFloat;
        return 1;
    }

    // int _SET_IBOX_FINISH(RS_STACKDATA *, int): the script's SET_IBOX_FINISH.
    DC_FUNCTION(0x1bd740, "_SET_IBOX_FINISH__FP12RS_STACKDATAi", int, _SET_IBOX_FINISH, (Pointer<ScriptStackData> args, int argCount))
    {
        World &w = world();
        w.nowDngMap->treasureBoxes[int(btEventInfo().itemTrapBox)].angle = -30.0f;
        w.nowDngMap->treasureBoxes[int(btEventInfo().itemTrapBox)].closed = 0;
        return 1;
    }

    // int _SET_RANDOM_MAP(RS_STACKDATA *, int): the script's SET_RANDOM_MAP.
    DC_FUNCTION(0x1bc580, "_SET_RANDOM_MAP__FP12RS_STACKDATAi", int, _SET_RANDOM_MAP, (Pointer<ScriptStackData> args, int argCount))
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
    DC_FUNCTION(0x1bb930, "GetStackInt__FP12RS_STACKDATA", int, GetStackInt2, (Pointer<ScriptStackData> scriptStackData))
    {
        if (scriptStackData->type == 1)
            return fptosi(asFloat(scriptStackData->value));
        return scriptStackData->value;
    }

    // GetStackString(RS_STACKDATA *): a leaf (no calls).
    DC_FUNCTION(0x1bb9b0, "GetStackString__FP12RS_STACKDATA", int, GetStackString2, (Pointer<ScriptStackData> scriptStackData))
    {
        return scriptStackData->value;
    }

    // SetStack(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bb9c0, "SetStack__FP12RS_STACKDATAi", void, SetStack3, (Pointer<ScriptStackData> args, int argCount))
    {
        if (args->type != 3)
            return;
        Pointer<ScriptStackData>(args->value)->value = argCount;
    }

    // _STOP_SND_NOW(RS_STACKDATA *, int): it calls GetStackInt, SndSeStop.
    DC_FUNCTION(0x1e4830, "_STOP_SND_NOW__FP12RS_STACKDATAi", int, _STOP_SND_NOW, (Pointer<ScriptStackData> args, int argCount))
    {
        SndSeStop(GetStackInt3(args), 0);
        return 1;
    }

    // GetStackFloat(RS_STACKDATA *): a leaf (no calls).
    DC_FUNCTION(0x1bb980, "GetStackFloat__FP12RS_STACKDATA", Float, GetStackFloat2, (Pointer<ScriptStackData> scriptStackData))
    {
        if (!scriptStackData->type)
            return Float(scriptStackData->value);
        return asFloat(scriptStackData->value);
    }

    // SetStack(RS_STACKDATA *, float): a leaf (no calls).
    DC_FUNCTION(0x1bb9e0, "SetStack__FP12RS_STACKDATAf", void, SetStack4, (Pointer<ScriptStackData> scriptStackData, Float a1))
    {
        if (scriptStackData->type != 3)
            return;
        Pointer<ScriptStackData>(scriptStackData->value)->value = a1.bits;
    }

    // CWeaponElement::Draw_Wind(): it calls CTextureManager::GetTexture, sceVu0CopyVector, sceVu0UnitMatrix,
    // sceVu0RotMatrixY, sceVu0ApplyMatrix, MGRotTransPers3DSprite, fptoui, set3DSprite.
    DC_FUNCTION(0x1b9880, "Draw_Wind__14CWeaponElementFv", void, CWeaponElement_Draw_Wind, (Pointer<CWeaponElement> self))
    {
        Frame<0x190> frame;
        Pointer<IntVector> intVector(frame + 0xa0);
        Pointer<int> intVector2(frame + 0xb0);
        Pointer<int> intVector3(frame + 0xc0);
        Pointer<int> intVector4(frame + 0xd0);
        Pointer<FVector> vector(frame + 0xe0);
        Pointer<FVector> pos(frame + 0xf0);
        Pointer<FMatrix> matrix(frame + 0x100);
        Pointer<FMatrix> matrix2(frame + 0x140);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29bc88 /* "element" */, -1);
        sceVu0CopyVector(vector, self->anchor);
        pos->w = 1.0f;
        for (int alpha = 0; turn(alpha < 32); alpha++)
        {
            int cells = self->cells[alpha];
            if (self->alphas[alpha] > 0.0f)
            {
                Float f = self->sizeScale * (self->sizes[alpha] * self->scales[alpha]);
                sceVu0UnitMatrix(matrix);
                sceVu0RotMatrixY(matrix2, matrix, self->angles[alpha]);
                sceVu0ApplyMatrix(pos, matrix2, AddressOf(self, offsets[alpha]));
                pos->x += vector->x;
                pos->y += vector->y;
                pos->z += vector->z;
                if (MGRotTransPers3DSprite(intVector, intVector4, pos, f, f / 2.0f, 0) == 1)
                {
                    intVector2[0] = intVector4[0];
                    intVector2[1] = intVector->y;
                    intVector2[2] = intVector->z;
                    intVector3[0] = intVector->x;
                    intVector3[1] = intVector4[1];
                    intVector3[2] = intVector4[2];
                    set3DSprite2(0, texture, Rect(96, cells, 64, 48), intVector, intVector2, intVector3, intVector4, fptoui(self->alphas[alpha]));
                }
            }
        }
    }

    // CWeaponElement::Init_Fire(float *): it calls fptosi, fptodp, dpadd, dptofp, sceVu0CopyVector, rand.
    DC_FUNCTION(0x1b9ac0, "Init_Fire__14CWeaponElementFPf", void, CWeaponElement_Init_Fire, (Pointer<CWeaponElement> self, Pointer<Float> a1))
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
        sceVu0CopyVector(AddressOf(self, gap004[12]), a1);
        for (int alpha = 0; turn(alpha < 32); alpha++)
        {
            self->scales[alpha] = 0.0f;
            self->alphas[alpha] = 0.0f;
        }
        for (int offset2 = 0; turn(offset2 < self->count); offset2++)
        {
            self->sizes[offset2] = 2.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
            self->scales[offset2] = 1.0f;
            self->alphas[offset2] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
            self->fading[offset2] = 0;
            Float spread = self->spread;
            self->offsets[offset2].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
            Float spread2 = self->spread;
            self->offsets[offset2].y = spread2 * Float(rand()) / 2.1474836e+09f - spread2 / 2.0f;
            Float spread3 = self->spread;
            self->offsets[offset2].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
            self->offsets[offset2].w = 1.0f;
            int n = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
            self->cells[offset2] = n * 48;
        }
    }

    // CWeaponElement::Step_Fire(): it calls rand, fptosi.
    DC_FUNCTION(0x1b9e20, "Step_Fire__14CWeaponElementFv", void, CWeaponElement_Step_Fire, (Pointer<CWeaponElement> self))
    {
        int i = 0;
        for (int alpha = 0; turn(alpha < 32); alpha++)
        {
            if (self->alphas[alpha] <= 0.0f)
                i++;
            else
            {
                int n = rand();
                self->offsets[alpha].y += 0.01f + 0.6f * Float(n) / 2.1474836e+09f;
                Float scales = self->scales[alpha] - 0.01f;
                self->scales[alpha] = scales;
                if (scales <= 0.0f)
                {
                    self->scales[alpha] = 0.0f;
                    self->alphas[alpha] = 0.0f;
                }
                if (self->cellTimer == 4)
                {
                    int n2 = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                    self->cells[alpha] = n2 * 48;
                }
                if (self->fading[alpha])
                {
                    Float alphas = self->alphas[alpha] - 8.0f;
                    self->alphas[alpha] = alphas;
                    if (alphas <= 0.0f)
                        self->alphas[alpha] = 0.0f;
                }
                else
                {
                    Float alphas = self->alphas[alpha] + 16.0f;
                    self->alphas[alpha] = alphas;
                    if (alphas >= 128.0f)
                        self->fading[alpha] = 1;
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
                for (int offset2 = 0; turn(offset2 < 32); offset2++)
                {
                    if (0.0f == self->alphas[offset2])
                    {
                        self->sizes[offset2] = 2.0f + 6.0f * Float(rand()) / 2.1474836e+09f;
                        self->scales[offset2] = 1.0f;
                        self->alphas[offset2] = 1.0f + 48.0f * Float(rand()) / 2.1474836e+09f;
                        self->fading[offset2] = 0;
                        Float spread = self->spread;
                        self->offsets[offset2].x = 2.0f * (spread * Float(rand())) / 2.1474836e+09f - spread;
                        Float spread2 = self->spread;
                        self->offsets[offset2].y = spread2 * Float(rand()) / 2.1474836e+09f - spread2 / 2.0f;
                        Float spread3 = self->spread;
                        self->offsets[offset2].z = 2.0f * (spread3 * Float(rand())) / 2.1474836e+09f - spread3;
                        self->offsets[offset2].w = 1.0f;
                        int n = fptosi(5.0f * Float(rand()) / 2.1474836e+09f);
                        self->cells[offset2] = n * 48;
                        Float f = Float(rand());
                        self->emitWait = fptosi(Float(self->emitInterval) * f / 2.1474836e+09f) + 1;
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
        Pointer<int> intVector2(frame + 0xa0);
        Pointer<int> intVector3(frame + 0xb0);
        Pointer<int> intVector4(frame + 0xc0);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> pos(frame + 0xe0);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29bc88 /* "element" */, -1);
        sceVu0CopyVector(vector, AddressOf(self, gap004[12]));
        pos->w = 1.0f;
        for (int offset2 = 0; turn(offset2 < 32); offset2++)
        {
            int cells = self->cells[offset2];
            if (self->alphas[offset2] > 0.0f)
            {
                Float f = self->sizeScale * (self->sizes[offset2] * self->scales[offset2]);
                pos->x = vector->x + self->offsets[offset2].x;
                pos->y = vector->y + self->offsets[offset2].y;
                pos->z = vector->z + self->offsets[offset2].z;
                if (MGRotTransPers3DSprite(intVector, intVector4, pos, f, f / 2.0f, 0) == 1)
                {
                    intVector2[0] = intVector4[0];
                    intVector2[1] = intVector->y;
                    intVector2[2] = intVector->z;
                    intVector3[0] = intVector->x;
                    intVector3[1] = intVector4[1];
                    intVector3[2] = intVector4[2];
                    set3DSprite2(0, texture, Rect(48, cells, 48, 48), intVector, intVector2, intVector3, intVector4, fptoui(self->alphas[offset2]));
                }
            }
        }
    }

    // CWeaponElement::Init_Thunder(float *): it calls fptosi, fptodp, dpadd, dptofp, rand, sceVu0Normalize,
    // sceVu0ScaleVectorXYZ.
    DC_FUNCTION(0x1ba4f0, "Init_Thunder__14CWeaponElementFPf", void, CWeaponElement_Init_Thunder, (Pointer<CWeaponElement> self, Pointer<FVector> vector))
    {
        Frame<0xb0> frame;
        Pointer<FVector> vector3(frame + 0x90);
        Pointer<FVector> direction(frame + 0xa0);
        self->count = fptosi(18.0f * self->power) + 6;
        self->boltCount = fptosi(7.0f * self->power) + 1;
        uint64_t fptodp2 = fptodp(0.4f * self->power);
        Float dptofp2 = dptofp(dpadd(0x3fe999999999999a, fptodp2));
        self->spread *= dptofp2;
        for (int velocity = 0; turn(velocity < self->count); velocity++)
        {
            self->velocities[velocity].x = 8.0f * Float(rand()) / 2.1474836e+09f - 4.0f;
            self->velocities[velocity].y = 4.0f * Float(rand()) / 2.1474836e+09f - 2.0f;
            self->velocities[velocity].z = 8.0f * Float(rand()) / 2.1474836e+09f - 4.0f;
            Pointer<FVector> vector2 = AddressOf(self, velocities[velocity]);
            sceVu0Normalize(direction, vector2);
            sceVu0ScaleVectorXYZ(vector3, direction, self->spread);
            int n = rand();
            self->offsets[velocity].x = vector->x + self->velocities[velocity].x + vector3->x * Float(n) / 2.1474836e+09f;
            int n2 = rand();
            self->offsets[velocity].y = vector->y + self->velocities[velocity].y + vector3->y * Float(n2) / 2.1474836e+09f;
            int n3 = rand();
            self->offsets[velocity].z = vector->z + self->velocities[velocity].z + vector3->z * Float(n3) / 2.1474836e+09f;
            self->offsets[velocity].w = 1.0f;
            sceVu0ScaleVectorXYZ(vector2, direction, 0.3f * Float(rand()) / 2.1474836e+09f);
            self->sizes[velocity] = 0.5f + 2.5f * Float(rand()) / 2.1474836e+09f;
            self->scales[velocity] = 1.0f;
            self->alphas[velocity] = 96.0f + Float(fptosi(64.0f * Float(rand()) / 2.1474836e+09f));
        }
        for (int boltCount = 0; turn(boltCount < self->boltCount); boltCount++)
        {
            Float f = Float(rand());
            self->boltFrom[boltCount] = fptosi(Float(self->count) * f / 2.1474836e+09f);
            Float f2 = Float(rand());
            self->boltTo[boltCount] = fptosi(Float(self->count) * f2 / 2.1474836e+09f);
            int n = fptosi(6.0f * Float(rand()) / 2.1474836e+09f);
            self->boltTimes[boltCount] = n * 3 + 3;
            self->boltFrames[boltCount] = fptosi(4.0f * Float(rand()) / 2.1474836e+09f);
        }
    }

    // CWeaponElement::Step_Thunder(): it calls rand, fptosi.
    DC_FUNCTION(0x1baa20, "Step_Thunder__14CWeaponElementFv", void, CWeaponElement_Step_Thunder, (Pointer<CWeaponElement> self))
    {
        int i = 0;
        int offset2 = 0;
        int count2;
        for (;;)
        {
            count2 = self->count;
            if (offset2 >= count2)
                break;
            loopTurned();
            if (self->alphas[offset2] <= 0.0f)
                i++;
            else
            {
                self->offsets[offset2].x += self->velocities[offset2].x;
                self->offsets[offset2].y += self->velocities[offset2].y;
                self->offsets[offset2].z += self->velocities[offset2].z;
                self->scales[offset2] -= 0.01f;
                Float alphas = self->alphas[offset2] - 4.0f;
                self->alphas[offset2] = alphas;
                if (alphas <= 3.0f)
                    self->alphas[offset2] = 0.0f;
            }
            offset2++;
        }
        if (i >= count2)
        {
            self->active = 0;
            return;
        }
        for (int boltFrame = 0; turn(boltFrame < self->boltCount); boltFrame++)
        {
            self->boltTimes[boltFrame]--;
            int boltTimes = self->boltTimes[boltFrame];
            if (boltTimes <= 0)
            {
                Float f = Float(rand());
                self->boltFrom[boltFrame] = fptosi(Float(self->count) * f / 2.1474836e+09f);
                Float f2 = Float(rand());
                self->boltTo[boltFrame] = fptosi(Float(self->count) * f2 / 2.1474836e+09f);
                int n = fptosi(6.0f * Float(rand()) / 2.1474836e+09f);
                self->boltTimes[boltFrame] = n * 3 + 3;
                self->boltFrames[boltFrame] = fptosi(4.0f * Float(rand()) / 2.1474836e+09f);
            }
            else if (!(boltTimes % 3))
            {
                self->boltFrames[boltFrame]++;
                if (self->boltFrames[boltFrame] >= 4)
                    self->boltFrames[boltFrame] = 0;
            }
        }
    }

    // CWeaponElement::Draw_Thunder(): it calls CTextureManager::GetTexture, sceVu0CopyVector, MGRotTransPers3DSprite,
    // fptoui, set3DSprite, MGRotTransPers.
    DC_FUNCTION(0x1bad00, "Draw_Thunder__14CWeaponElementFv", void, CWeaponElement_Draw_Thunder, (Pointer<CWeaponElement> self))
    {
        Frame<0x130> frame;
        Pointer<DrawThunderFrame> drawThunderFrame(frame + 0x0);
        Pointer<IntVector> intVector(frame + 0x90);
        Pointer<int> intVector2(frame + 0xa0);
        Pointer<int> intVector3(frame + 0xb0);
        Pointer<int> intVector4(frame + 0xc0);
        Pointer<FVector> vector(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0x100);
        Pointer<IntRect> intRect(frame + 0x120);
        Pointer<CTexture> texture = CTextureManager_GetTexture2(TexManager, 0x29bc88 /* "element" */, -1);
        sceVu0CopyVector(vector, self->anchor);
        for (int alpha = 0; turn(alpha < self->count); alpha++)
        {
            if (self->alphas[alpha] > 0.0f)
            {
                Float f = self->sizes[alpha] * self->scales[alpha];
                if (MGRotTransPers3DSprite(intVector, intVector4, AddressOf(self, offsets[alpha]), f, f / 2.0f, 0) == 1)
                {
                    intVector2[0] = intVector4[0];
                    intVector2[1] = intVector->y;
                    intVector2[2] = intVector->z;
                    intVector3[0] = intVector->x;
                    intVector3[1] = intVector4[1];
                    intVector3[2] = intVector4[2];
                    set3DSprite2(0, texture, Rect(0, 0, 48, 48), intVector, intVector2, intVector3, intVector4, fptoui(self->alphas[alpha]));
                }
            }
        }
        copyBytes(AddressOf(drawThunderFrame, boltCells[0]), 0x26b2c0, 32);
        for (int boltCount = 0; turn(boltCount < self->boltCount); boltCount++)
        {
            sceVu0CopyVector(vector2, AddressOf(self, offsets[self->boltFrom[boltCount]]));
            vector2->y += 1.0f;
            MGRotTransPers(intVector, vector2, 0);
            vector2->y -= 2.0f;
            MGRotTransPers(intVector2, vector2, 0);
            sceVu0CopyVector(vector2, AddressOf(self, offsets[self->boltTo[boltCount]]));
            vector2->y += 1.0f;
            MGRotTransPers(intVector3, vector2, 0);
            vector2->y -= 2.0f;
            MGRotTransPers(intVector4, vector2, 0);
            int boltFrames = self->boltFrames[boltCount];
            int y = drawThunderFrame->boltCells[boltFrames].y;
            *intRect = {drawThunderFrame->boltCells[boltFrames].x, y, 24, 104};
            set3DSprite2(0, texture, intRect, intVector, intVector2, intVector3, intVector4, fptoui(1.6f * self->alphas[self->boltFrom[boltCount]]));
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
        btEventInfo().entranceResultPtr = nullptr;
        btEventInfo().escapeResultPtr = nullptr;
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
        edEventInfo().villagers = NPCUnit;
        edEventInfo().charaBlockBase = 32;
        edEventInfo().playerExtTex = 17;
        edEventInfo().villagerCount = 6;
        edEventInfo().villagerInfo = nullptr;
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
    DC_FUNCTION(0x1bb200, "GetObjHDL__Fi", Pointer<BtObjHandle>, GetObjHDL, (int stackInt))
    {
        if (stackInt >= 0 && stackInt < 32)
            return BtObjHdl + stackInt;
        printf(0x29bc90 /* "** obj hdl err **\n" */);
        return nullptr;
    }

    // _GET_ACTION_MODE(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x1bbaa0, "_GET_ACTION_MODE__FP12RS_STACKDATAi", int, _GET_ACTION_MODE, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack3(args, btEventInfo().actionMode);
        return 1;
    }

    // _ITEM_USE_WINDOW(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1bbad0, "_ITEM_USE_WINDOW__FP12RS_STACKDATAi", int, _ITEM_USE_WINDOW, (Pointer<ScriptStackData> args, int argCount))
    {
        if (args->type != 3)
            return 0;
        btEventInfo().itemResultPtr = args->value;
        Pointer<ScriptStackData> arg = args + 1;
        int i;
        for (i = 0; turn(i < argCount - 1); i++)
            g_BtEventInfo->itemList[i] = GetStackInt2(arg++);
        btEventInfo().itemListed = 0;
        if (argCount >= 2)
            btEventInfo().itemListed = 1;
        g_BtEventInfo->itemList[i] = -1;
        btEventInfo().request = 1;
        return 1;
    }

    // _SET_OBJHDL_POS(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat, GetObjHDL, CFrame::SetPosition.
    DC_FUNCTION(0x1bbdb0, "_SET_OBJHDL_POS__FP12RS_STACKDATAi", int, _SET_OBJHDL_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        Float stackFloat = GetStackFloat2(args + 1);
        Float stackFloat2 = GetStackFloat2(args + 2);
        Float stackFloat3 = GetStackFloat2(args + 3);
        Pointer<BtObjHandle> objHDL = GetObjHDL(stackInt);
        if (!objHDL->kind)
        {
            Pointer<CFrame> frame2 = objHDL->frame;
            if (frame2)
                CFrame_SetPosition2(frame2, stackFloat, stackFloat2, stackFloat3);
        }
        if (objHDL->kind == 1)
        {
            Pointer<DngNpc> npc = objHDL->npc;
            if (npc)
                npc->chara.vtable->setPositionXyz(npc, stackFloat, stackFloat2, stackFloat3);
        }
        return 1;
    }

    // _SET_OBJHDL_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat, GetObjHDL, CFrame::SetRotType,
    // AngleLimit, CFrame::SetRotation.
    DC_FUNCTION(0x1bbeb0, "_SET_OBJHDL_ROT__FP12RS_STACKDATAi", int, _SET_OBJHDL_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        Float stackFloat = GetStackFloat2(args + 1);
        Float stackFloat2 = GetStackFloat2(args + 2);
        Float stackFloat3 = GetStackFloat2(args + 3);
        Pointer<BtObjHandle> objHDL = GetObjHDL(stackInt);
        if (!objHDL->kind)
        {
            Pointer<CFrame> frame2 = objHDL->frame;
            if (frame2)
            {
                CFrame_SetRotType(frame2, 2);
                Float angleLimit = AngleLimit(stackFloat);
                Float angleLimit2 = AngleLimit(stackFloat2);
                CFrame_SetRotation(frame2, angleLimit, angleLimit2, AngleLimit(stackFloat3));
            }
        }
        if (objHDL->kind == 1)
        {
            Pointer<DngNpc> npc = objHDL->npc;
            if (npc)
            {
                Float angleLimit = AngleLimit(stackFloat);
                Float angleLimit2 = AngleLimit(stackFloat2);
                Float angleLimit3 = AngleLimit(stackFloat3);
                npc->chara.vtable->setRotationXyz(npc, angleLimit, angleLimit2, angleLimit3);
            }
        }
        return 1;
    }

    // _SET_OBJHDL_DRAW_FLAG(RS_STACKDATA *, int): it calls GetStackInt, GetObjHDL.
    DC_FUNCTION(0x1bc030, "_SET_OBJHDL_DRAW_FLAG__FP12RS_STACKDATAi", int, _SET_OBJHDL_DRAW_FLAG, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        int stackInt2 = GetStackInt2(args + 1);
        Pointer<BtObjHandle> objHDL = GetObjHDL(stackInt);
        if (!objHDL->kind)
        {
            Pointer<CFrame> frame2 = objHDL->frame;
            if (frame2)
            {
                int collisionFlags = 2;
                if (stackInt2)
                    collisionFlags = 1;
                frame2->attr.drawFlags = collisionFlags;
                frame2->collisionFlags = Pointer<CFrame>(collisionFlags);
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
        int drawFlags = 2;
        if (stackInt2)
            drawFlags = 1;
        rootFrame->attr.drawFlags = drawFlags;
        return 1;
    }

    // _LOAD_MONSTOR(RS_STACKDATA *, int): it calls BtLoadMonstor, BtArrengeMonstor.
    DC_FUNCTION(0x1bc550, "_LOAD_MONSTOR__FP12RS_STACKDATAi", int, _LOAD_MONSTOR, (Pointer<ScriptStackData> args, int argCount))
    {
        BtLoadMonstor(0);
        BtArrengeMonstor();
        return 1;
    }

    // _RUN_SCRIPT_NO(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1bc9f0, "_RUN_SCRIPT_NO__FP12RS_STACKDATAi", int, _RUN_SCRIPT_NO, (Pointer<ScriptStackData> args, int argCount))
    {
        Pointer<ScriptStackData> arg = args + 1;
        int stackInt = GetStackInt2(args);
        btEventInfo().scriptReload = 0;
        if (argCount == 2)
            btEventInfo().scriptReload = GetStackInt2(arg++);
        if (argCount == 3)
        {
            btEventInfo().scriptReload = GetStackInt2(arg);
            btEventInfo().fadeBetween = GetStackInt2(arg + 1);
        }
        btEventInfo().request = 5;
        btEventInfo().requestEvent = stackInt;
        return 1;
    }

    // _CLEAN_MONSTOR_SCRIPT_NO(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1bcab0, "_CLEAN_MONSTOR_SCRIPT_NO__FP12RS_STACKDATAi", int, _CLEAN_MONSTOR_SCRIPT_NO, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        btEventInfo().clearReload = 0;
        if (argCount >= 2)
            btEventInfo().clearReload = GetStackInt2(args + 1);
        btEventInfo().clearEvent = stackInt;
        return 1;
    }

    // _USER_WEAPON_DRAW(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1bce00, "_USER_WEAPON_DRAW__FP12RS_STACKDATAi", int, _USER_WEAPON_DRAW, (Pointer<ScriptStackData> args, int argCount))
    {
        if (argCount != 1)
            return 1;
        btActStatus().weaponDrawn = GetStackInt2(args);
        return 1;
    }

    // _SET_MAIN_CHR2(RS_STACKDATA *, int): it calls GetStackInt, selectChrUnit.
    DC_FUNCTION(0x1bce40, "_SET_MAIN_CHR2__FP12RS_STACKDATAi", int, _SET_MAIN_CHR2, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        int stackInt2 = 0;
        if (argCount == 2)
            stackInt2 = GetStackInt2(args + 1);
        if (stackInt < 0 || stackInt >= 6)
            return 1;
        selectChrUnit(stackInt, stackInt2);
        btEventInfo().mainChr = stackInt;
        return 1;
    }
    DC_WAITS(0x1bce40);

    // _RESET_MAIN_CHR(RS_STACKDATA *, int): it calls selectChrUnit.
    DC_FUNCTION(0x1bcee0, "_RESET_MAIN_CHR__FP12RS_STACKDATAi", void, _RESET_MAIN_CHR, (Pointer<ScriptStackData> args, int argCount))
    {
        int mainChr = btEventInfo().mainChr;
        if (mainChr == -1)
            return;
        selectChrUnit(mainChr, 0);
        btEventInfo().mainChr = -1;
    }
    DC_WAITS(0x1bcee0);

    // _SET_FLOOR_TITLE(RS_STACKDATA *, int): it calls FloorTitleOn.
    DC_FUNCTION(0x1bcfe0, "_SET_FLOOR_TITLE__FP12RS_STACKDATAi", int, _SET_FLOOR_TITLE, (Pointer<ScriptStackData> args, int argCount))
    {
        FloorTitleOn();
        return 1;
    }

    // _SET_RUBY_ELEMENT(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1bd040, "_SET_RUBY_ELEMENT__FP12RS_STACKDATAi", int, _SET_RUBY_ELEMENT, (Pointer<ScriptStackData> args, int argCount))
    {
        GetStackInt2(args);
        return 1;
    }

    // _SET_FLOOR_TITLE_OFF(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bd070, "_SET_FLOOR_TITLE_OFF__FP12RS_STACKDATAi", int, _SET_FLOOR_TITLE_OFF, (Pointer<ScriptStackData> args, int argCount))
    {
        btEventInfo().floorTitleOff = 1;
        return 1;
    }

    // _INIT_BEE(RS_STACKDATA *, int): it calls GetStackInt, InitBee.
    DC_FUNCTION(0x1bd110, "_INIT_BEE__FP12RS_STACKDATAi", int, _INIT_BEE, (Pointer<ScriptStackData> args, int argCount))
    {
        btEventInfo().beeNo = GetStackInt2(args);
        InitBee(NPCUnit[btEventInfo().beeNo].rootFrame, 15);
        return 1;
    }

    // _END_BEE(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bd180, "_END_BEE__FP12RS_STACKDATAi", int, _END_BEE, (Pointer<ScriptStackData> args, int argCount))
    {
        btEventInfo().beeNo = -1;
        return 1;
    }

    // _EASTKING_COMPLETE(RS_STACKDATA *, int): it calls EastKingCheckComplete, SetStack.
    DC_FUNCTION(0x1bd1a0, "_EASTKING_COMPLETE__FP12RS_STACKDATAi", int, _EASTKING_COMPLETE, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack3(args, EastKingCheckComplete());
        return 1;
    }

    // _SET_ACTIVE_ITEM_ICON(RS_STACKDATA *, int): it calls LoadActiveItemIcon.
    DC_FUNCTION(0x1bd5d0, "_SET_ACTIVE_ITEM_ICON__FP12RS_STACKDATAi", int, _SET_ACTIVE_ITEM_ICON, (Pointer<ScriptStackData> args, int argCount))
    {
        LoadActiveItemIcon();
        return 1;
    }
    DC_WAITS(0x1bd5d0);

    // _GET_ITEM_UNIT_NO(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x1bd600, "_GET_ITEM_UNIT_NO__FP12RS_STACKDATAi", int, _GET_ITEM_UNIT_NO, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        int argCount2 = -1;
        int n = stackInt < 257;
        if (!n)
        {
            if (!n && stackInt < 299)
                argCount2 = 0;
            if (stackInt >= 299 && stackInt < 314)
                argCount2 = 1;
            if (stackInt >= 314 && stackInt < 331)
                argCount2 = 2;
            if (stackInt >= 331 && stackInt < 347)
                argCount2 = 3;
            if (stackInt >= 347 && stackInt < 363)
                argCount2 = 4;
            if (stackInt >= 363)
                argCount2 = 5;
        }
        SetStack3(args + 1, argCount2);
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
                int no = ext_func_info_2[i].no;
                if (no == ext_func_info_2[i2].no)
                {
                    printf(0x29bd60 /* "same ext_func_no!!!\n" */, no, i2, i * 8, func2);
                    do
                    {
                    } while (turn(true));
                }
            }
            int no = ext_func_info_2[i].no;
            if (no >= 0 && no < 1500)
                ext_func[no] = func2;
            else
                printf(0x29bd80 /* "ext func over!!" */);
            i++;
        } while (turn(true));
    }

    // PresetSmallItemNo_Get(int, int, int, int): it calls memcpy, GetNumHowManyItemsHave, printf, rand, fptosi.
    DC_FUNCTION(0x1bfef0, "PresetSmallItemNo_Get__Fiiii", int, PresetSmallItemNo_Get, (int dunNumber, int deepFloors, int a2, int a3))
    {
        Frame<0x5d0> frame;
        Pointer<PresetSmallItemFrame> presetSmallItemFrame(frame + 0x0);
        Pointer<uint8_t> bytes(frame + 0x0);
        Pointer<SmallItemList> smallItemList(ItemPutListPtr[dunNumber + a2 * 7]);
        int memcpy2 = memcpy(AddressOf(presetSmallItemFrame, chances[0]), ItemSetRateTbl + dunNumber, 380);
        for (int i = 257; turn(i < 380); i++)
        {
            memcpy2 = GetNumHowManyItemsHave(i);
            if (memcpy2 > 0)
            {
                if (memcpy2 == 1)
                    Element(PresetSmallItemFrame, chances, i * 2 + bytes.address + 686) -= 10;
                if (memcpy2 >= 2)
                    Element(PresetSmallItemFrame, chances, i * 2 + bytes.address + 686) -= 20;
                if (Element(PresetSmallItemFrame, chances, i * 2 + bytes.address + 686) <= 0)
                    Element(PresetSmallItemFrame, chances, i * 2 + bytes.address + 686) = 0;
            }
        }
        int i = 0;
        int floor2 = -1;
        do
        {
            int floor3 = smallItemList[i].floor;
            if (floor3 == -1)
                break;
            int n = deepFloors + 1;
            if (n == floor3)
                floor2 = n;
            i++;
        } while (turn(true));
        if (floor2 == -1)
        {
            if (deepFloors < floorNum[dunNumber])
                floor2 = 256;
            else
                floor2 = 255;
        }
        int i2 = 0;
        while (floor2 != smallItemList[i2].floor)
        {
            i2++;
            if (i2 >= 128)
            {
                printf(0x29bde0 /* "err itembox list \n" */, i2, floor2);
                return -1;
            }
            loopTurned();
        }
        if (a3)
        {
            int i3 = 0;
            int candidate = 0;
            for (;;)
            {
                int items = smallItemList->items[i3 + i2 * 130];
                if (items == -1)
                    break;
                loopTurned();
                if (items >= 81 && items < 257)
                {
                    presetSmallItemFrame->candidates[candidate] = items;
                    candidate++;
                }
                i3++;
            }
            int i4 = 0;
            do
            {
                Float f = Float(candidate) * Float(rand()) / 2.1474836e+09f;
                int n = fptosi(f);
                int candidate2 = n;
                if (f - Float(n) > 0.0f)
                    candidate2++;
                if (candidate2 < 0 || candidate2 >= candidate)
                    candidate2 = 0;
                int chances = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
                int candidates = presetSmallItemFrame->candidates[candidate2];
                if (Element(PresetSmallItemFrame, chances, int(AddressOf(presetSmallItemFrame, chances[candidates]).address) - 2) < chances)
                    return candidates;
                i4++;
            } while (turn(i4 < 65535));
            return -1;
        }
        if (a3)
            return memcpy2;
        int i3 = 0;
        int candidate = 0;
        for (;;)
        {
            int items = smallItemList->items[i3 + i2 * 130];
            if (items == -1)
                break;
            loopTurned();
            if (items >= 257)
            {
                presetSmallItemFrame->candidates[candidate] = items;
                candidate++;
            }
            i3++;
        }
        if (!candidate)
            return -1;
        int i4 = 0;
        do
        {
            Float f = Float(candidate) * Float(rand()) / 2.1474836e+09f;
            int n = fptosi(f);
            int candidate2 = n;
            if (f - Float(n) > 0.0f)
                candidate2++;
            if (candidate2 < 0 || candidate2 >= candidate)
                candidate2 = 0;
            int chances = fptosi(100.0f * Float(rand()) / 2.1474836e+09f);
            int candidates = presetSmallItemFrame->candidates[candidate2];
            if (Element(PresetSmallItemFrame, chances, int(AddressOf(presetSmallItemFrame, chances[candidates]).address) - 2) < chances)
                return candidates;
            i4++;
        } while (turn(i4 < 65535));
        return -1;
    }
}
