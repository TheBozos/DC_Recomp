// The script's dungeon map: `_SET_DUNGEON_MAP name, number` keeps the map's file name (0x1D56980) and its number,
// copied to the dungeon's own word (0x1DD09CC). The number's gp word left guest RAM for the native world (world.h:
// dungeonMap); this command is its only reader and writer. `_SET_EVENT_SW` sets an event switch through the
// dungeon's event manager (world.h: dunEventMan).
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    // int _SET_DUNGEON_MAP(RS_STACKDATA *args, int count): 1. The args pointer moves on in v1, which GetStackString
    // leaves alone.
    DC_FUNCTION(0x1bc4a0, "_SET_DUNGEON_MAP__FP12RS_STACKDATAi", int, _SET_DUNGEON_MAP, (Pointer<ScriptStackData> args, int count2))
    {
        World &w = world();
        int stackString = GetStackString2(args);
        w.dungeonMap = GetStackInt2(args + 1);
        strcpy(BtLoadMapFileName, stackString);
        mainDungeonMap().mapNumber = w.dungeonMap;
        return 1;
    }

    // int _ALL_DRAW_FLAG(RS_STACKDATA *args, int count): with one argument the dungeon's all-draw flag set from it
    // (GetStackInt: dunAllDraw, which motionDrive and MainDraw read); 1.
    DC_FUNCTION(0x1bcfa0, "_ALL_DRAW_FLAG__FP12RS_STACKDATAi", int, _ALL_DRAW_FLAG, (Pointer<ScriptStackData> args, int count2))
    {
        if (count2 != 1)
            return 1;
        world().dunAllDraw = GetStackInt2(args);
        return 1;
    }

    // int _SET_EVENT_SW(RS_STACKDATA *, int): the script's event switch set (the dungeon's event manager's
    // SearchDataSwitch).
    DC_FUNCTION(0x1bc5d0, "_SET_EVENT_SW__FP12RS_STACKDATAi", int, _SET_EVENT_SW, (Pointer<ScriptStackData> args, int argCount))
    {
        int stackInt = GetStackInt2(args);
        int stackInt2 = GetStackInt2(args + 1);
        CDungeonEventMan_SearchDataSwitch(world().dunEventMan, stackInt, stackInt2);
        return 1;
    }

    // _GET_OBJHDL_POS(RS_STACKDATA *, int): it calls GetStackInt, GetObjHDL, CFrame::GetWorldPosition, SetStack.
    DC_FUNCTION(0x1bc100, "_GET_OBJHDL_POS__FP12RS_STACKDATAi", int, _GET_OBJHDL_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x50> frame;
        Pointer<FVector> local(frame + 0x30);
        Pointer<FVector> out(frame + 0x40);
        copyBytes(local, 0x26b2e0, 16);
        Pointer<BtObjHandle> objHDL = GetObjHDL(GetStackInt2(args));
        if (!objHDL->kind)
        {
            Pointer<CFrame> frame2 = objHDL->frame;
            if (frame2)
                CFrame_GetWorldPosition(frame2, out, local);
        }
        if (objHDL->kind == 1)
        {
            Pointer<DngNpc> npc = objHDL->npc;
            if (npc)
                npc->chara.vtable->getPositionPtr(npc, out);
        }
        SetStack4(args + 1, out->x);
        SetStack4(args + 2, out->y);
        SetStack4(args + 3, out->z);
        return 1;
    }

    // _GET_OBJHDL_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetObjHDL, CFrame::GetLWMatrix, atan2f, SetStack.
    DC_FUNCTION(0x1bc1f0, "_GET_OBJHDL_ROT__FP12RS_STACKDATAi", int, _GET_OBJHDL_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        Frame<0x80> frame;
        Pointer<FVector> xyz(frame + 0x30);
        Pointer<FMatrix> lWMatrix(frame + 0x40);
        copyBytes(xyz, 0x26b2f0, 16);
        Pointer<BtObjHandle> objHDL = GetObjHDL(GetStackInt2(args));
        if (!objHDL->kind)
        {
            Pointer<CFrame> frame2 = objHDL->frame;
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, lWMatrix);
                xyz->x = 0.0f;
                xyz->y = atan2f(lWMatrix->m20, lWMatrix->m22);
                xyz->z = 0.0f;
                xyz->w = 1.0f;
            }
        }
        if (objHDL->kind == 1)
        {
            Pointer<DngNpc> npc = objHDL->npc;
            if (npc)
                npc->chara.vtable->getRotationPtr(npc, xyz);
        }
        SetStack4(args + 1, xyz->x);
        SetStack4(args + 2, xyz->y);
        SetStack4(args + 3, xyz->z);
        return 1;
    }

    // _SET_URA_DUNGEON(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bc300, "_SET_URA_DUNGEON__FP12RS_STACKDATAi", int, _SET_URA_DUNGEON, (Pointer<ScriptStackData> args, int argCount))
    {
        btEventInfo().request = 2;
        return 1;
    }

    // _GET_EVENT_POS(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x1bc320, "_GET_EVENT_POS__FP12RS_STACKDATAi", int, _GET_EVENT_POS, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack4(args, btEventInfo().posX);
        SetStack4(args + 1, btEventInfo().posY);
        SetStack4(args + 2, btEventInfo().posZ);
        return 1;
    }

    // _GET_EVENT_ROT(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x1bc380, "_GET_EVENT_ROT__FP12RS_STACKDATAi", int, _GET_EVENT_ROT, (Pointer<ScriptStackData> args, int argCount))
    {
        SetStack4(args, btEventInfo().rotX);
        SetStack4(args + 1, btEventInfo().rotY);
        SetStack4(args + 2, btEventInfo().rotZ);
        return 1;
    }

    // _OPEN_ENTRANCE_WINDOW(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bc3e0, "_OPEN_ENTRANCE_WINDOW__FP12RS_STACKDATAi", int, _OPEN_ENTRANCE_WINDOW, (Pointer<ScriptStackData> args, int argCount))
    {
        if (args->type != 3)
            return 0;
        btEventInfo().entranceResultPtr = Pointer<int>(args->value);
        btEventInfo().request = 3;
        return 1;
    }

    // _OPEN_ESCAPE_WINDOW(RS_STACKDATA *, int): it calls BtBattleMusic_Stop.
    DC_FUNCTION(0x1bc420, "_OPEN_ESCAPE_WINDOW__FP12RS_STACKDATAi", int, _OPEN_ESCAPE_WINDOW, (Pointer<ScriptStackData> args, int argCount))
    {
        if (args->type != 3)
            return 0;
        btEventInfo().escapeResultPtr = Pointer<int>(args->value);
        BtBattleMusic_Stop();
        btEventInfo().request = 6;
        return 1;
    }

    // _GO_DUNGEON(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bc480, "_GO_DUNGEON__FP12RS_STACKDATAi", int, _GO_DUNGEON, (Pointer<ScriptStackData> args, int argCount))
    {
        btEventInfo().request = 4;
        return 1;
    }
}
