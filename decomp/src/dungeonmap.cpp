// The script's dungeon map: `_SET_DUNGEON_MAP name, number` keeps the map's file name (0x1D56980) and its number,
// copied to the dungeon's own word (0x1DD09CC). The number's gp word left guest RAM for the native world (world.h:
// dungeonMap); this command is its only reader and writer. `_SET_EVENT_SW` sets an event switch through the
// dungeon's event manager (world.h: dunEventMan).
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"
#include "dc/decomp/world.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
    }

    // int _SET_DUNGEON_MAP(RS_STACKDATA *args, int count): 1. The args pointer moves on in v1, which GetStackString
    // leaves alone.
    DC_FUNCTION(0x1bc4a0, "_SET_DUNGEON_MAP__FP12RS_STACKDATAi", int, _SET_DUNGEON_MAP, (int args, int count))
    {
        World &w = world();
        int stackString2 = GetStackString2(args);
        w.dungeonMap = GetStackInt2(args + 8);
        strcpy(0x1d56980, stackString2);
        mainDungeonMap().mapNumber = w.dungeonMap;
        return 1;
    }

    // int _ALL_DRAW_FLAG(RS_STACKDATA *args, int count): with one argument the dungeon's all-draw flag set from it
    // (GetStackInt: dunAllDraw, which motionDrive and MainDraw read); 1.
    DC_FUNCTION(0x1bcfa0, "_ALL_DRAW_FLAG__FP12RS_STACKDATAi", int, _ALL_DRAW_FLAG, (int args, int count))
    {
        if (count != 1)
            return 1;
        world().dunAllDraw = GetStackInt2(args);
        return 1;
    }

    // int _SET_EVENT_SW(RS_STACKDATA *, int): the script's event switch set (the dungeon's event manager's
    // SearchDataSwitch).
    DC_FUNCTION(0x1bc5d0, "_SET_EVENT_SW__FP12RS_STACKDATAi", int, _SET_EVENT_SW, (int a0, int a1))
    {
        int stackInt2 = GetStackInt2(a0);
        int stackInt22 = GetStackInt2(a0 + 8);
        CDungeonEventMan_SearchDataSwitch(world().dunEventMan, stackInt2, stackInt22);
        return 1;
    }

    // _GET_OBJHDL_POS(RS_STACKDATA *, int): it calls GetStackInt, GetObjHDL, CFrame::GetWorldPosition, SetStack.
    DC_FUNCTION(0x1bc100, "_GET_OBJHDL_POS__FP12RS_STACKDATAi", int, _GET_OBJHDL_POS, (int a0, int a1))
    {
        Frame<0x50> frame;
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x26b2e0);
        int n = a0 + 8;
        Pointer<BtObjHandle> objHDL(GetObjHDL(GetStackInt2(a0)));
        if (!objHDL->kind)
        {
            int frame2 = objHDL->frame;
            if (frame2)
                CFrame_GetWorldPosition(frame2, frame + 0x40, frame + 0x30);
        }
        if (objHDL->kind == 1)
        {
            Pointer<DngNpc> npc(objHDL->npc);
            if (npc)
                callAt<void>(Pointer<CCharacterVtbl>(npc->chara.vtable)->getPositionPtr, int(npc.address), int(frame + 0x40));
        }
        int n2 = n + 8;
        SetStack4(n, asFloat(Pointer<FVector>(frame + 0x40)->x));
        SetStack4(n2, asFloat(Member(FVector, y, frame + 0x44)));
        SetStack4(n2 + 8, asFloat(Member(FVector, z, frame + 0x48)));
        return 1;
    }

    // _GET_OBJHDL_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetObjHDL, CFrame::GetLWMatrix, atan2f, SetStack.
    DC_FUNCTION(0x1bc1f0, "_GET_OBJHDL_ROT__FP12RS_STACKDATAi", int, _GET_OBJHDL_ROT, (int a0, int a1))
    {
        Frame<0x80> frame;
        *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x26b2f0);
        int n = a0 + 8;
        Pointer<BtObjHandle> objHDL(GetObjHDL(GetStackInt2(a0)));
        if (!objHDL->kind)
        {
            int frame2 = objHDL->frame;
            if (frame2)
            {
                CFrame_GetLWMatrix(frame2, frame + 0x40);
                Pointer<FVector>(frame + 0x30)->x = 0;
                Member(FVector, y, frame + 0x34) = atan2f(asFloat(Member(FMatrix, m20, frame + 0x60)), asFloat(Member(FMatrix, m22, frame + 0x68))).bits;
                Member(FVector, z, frame + 0x38) = 0;
                Member(FVector, w, frame + 0x3c) = Float(1.0f).bits;
            }
        }
        if (objHDL->kind == 1)
        {
            Pointer<DngNpc> npc(objHDL->npc);
            if (npc)
                callAt<void>(Pointer<CCharacterVtbl>(npc->chara.vtable)->getRotationPtr, int(npc.address), int(frame + 0x30));
        }
        int n2 = n + 8;
        SetStack4(n, asFloat(Pointer<FVector>(frame + 0x30)->x));
        SetStack4(n2, asFloat(Member(FVector, y, frame + 0x34)));
        SetStack4(n2 + 8, asFloat(Member(FVector, z, frame + 0x38)));
        return 1;
    }

    // _SET_URA_DUNGEON(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bc300, "_SET_URA_DUNGEON__FP12RS_STACKDATAi", int, _SET_URA_DUNGEON, (int a0, int a1))
    {
        btEventInfo().request = 2;
        return 1;
    }

    // _GET_EVENT_POS(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x1bc320, "_GET_EVENT_POS__FP12RS_STACKDATAi", int, _GET_EVENT_POS, (int a0, int a1))
    {
        int n = a0 + 8;
        SetStack4(a0, asFloat(btEventInfo().posX));
        SetStack4(n, asFloat(btEventInfo().posY));
        SetStack4(n + 8, asFloat(btEventInfo().posZ));
        return 1;
    }

    // _GET_EVENT_ROT(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x1bc380, "_GET_EVENT_ROT__FP12RS_STACKDATAi", int, _GET_EVENT_ROT, (int a0, int a1))
    {
        int n = a0 + 8;
        SetStack4(a0, asFloat(btEventInfo().rotX));
        SetStack4(n, asFloat(btEventInfo().rotY));
        SetStack4(n + 8, asFloat(btEventInfo().rotZ));
        return 1;
    }

    // _OPEN_ENTRANCE_WINDOW(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bc3e0, "_OPEN_ENTRANCE_WINDOW__FP12RS_STACKDATAi", int, _OPEN_ENTRANCE_WINDOW, (Pointer<ScriptStackData> a0, int a1))
    {
        if (a0->type != 3)
            return 0;
        btEventInfo().entranceResultPtr = a0->value;
        btEventInfo().request = 3;
        return 1;
    }

    // _OPEN_ESCAPE_WINDOW(RS_STACKDATA *, int): it calls BtBattleMusic_Stop.
    DC_FUNCTION(0x1bc420, "_OPEN_ESCAPE_WINDOW__FP12RS_STACKDATAi", int, _OPEN_ESCAPE_WINDOW, (Pointer<ScriptStackData> a0, int a1))
    {
        if (a0->type != 3)
            return 0;
        btEventInfo().escapeResultPtr = a0->value;
        BtBattleMusic_Stop();
        btEventInfo().request = 6;
        return 1;
    }

    // _GO_DUNGEON(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x1bc480, "_GO_DUNGEON__FP12RS_STACKDATAi", int, _GO_DUNGEON, (int a0, int a1))
    {
        btEventInfo().request = 4;
        return 1;
    }
}
