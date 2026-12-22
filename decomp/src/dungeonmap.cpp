// The script's dungeon map: `_SET_DUNGEON_MAP name, number` keeps the map's file name (0x1D56980) and its number,
// copied to the dungeon's own word (0x1DD09CC). The number's gp word left guest RAM for the native world (world.h:
// dungeonMap); this command is its only reader and writer. `_SET_EVENT_SW` sets an event switch through the
// dungeon's event manager (world.h: dunEventMan).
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
    DC_ROUTINE(0x1bc4a0, "_SET_DUNGEON_MAP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bc4b8: goto named;
        case 0x1bc4c8: goto numbered;
        case 0x1bc4e0: goto copied;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = sx(r[4].uw[0] + 8);
        if (call.callGuest(8, 0x1bb9b0, 0x1bc4b8)) // GetStackString
            return;
    named:
        r[16] = r[2];
        r[4] = r[3];
        if (call.callGuest(8, 0x1bb930, 0x1bc4c8)) // GetStackInt
            return;
    numbered:
        world().dungeonMap = static_cast<int32_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d56980);
        r[5] = r[16];
        if (call.callGuest(8, 0x105568, 0x1bc4e0)) // strcpy
            return;
    copied:
        r[1].ud[0] = 0x1dd0000;
        mainDungeonMap(call.ram).mapNumber = static_cast<uint32_t>(world().dungeonMap);
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1bc4a0, 0x1bc4b8, 0x1bc4c8, 0x1bc4e0);

    // int _ALL_DRAW_FLAG(RS_STACKDATA *args, int count): with one argument the dungeon's all-draw flag set from it
    // (GetStackInt: dunAllDraw, which motionDrive and MainDraw read); 1.
    DC_ROUTINE(0x1bcfa0, "_ALL_DRAW_FLAG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bcfbc: goto got;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 1;
        if (r[5].ud[0] == r[2].ud[0])
        {
            if (call.callGuest(8, 0x1bb930, 0x1bcfbc)) // GetStackInt
                return;
        got:
            world().dunAllDraw = r[2].uw[0];
        }
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bcfa0, 0x1bcfbc);

    // int _SET_EVENT_SW(RS_STACKDATA *, int): the script's event switch set (the dungeon's event manager's
    // SearchDataSwitch).
    DC_ROUTINE(0x1bc5d0, "_SET_EVENT_SW__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bc5ec: goto L1bc5ec;
        case 0x1bc5fc: goto L1bc5fc;
        case 0x1bc610: goto L1bc610;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bc5ec)) // GetStackInt
            return;
    L1bc5ec:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x1bb930, 0x1bc5fc)) // GetStackInt
            return;
    L1bc5fc:
        r[4].ud[0] = sx(w.dunEventMan);
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, 0x1cc990, 0x1bc610)) // CDungeonEventMan::SearchDataSwitch
            return;
    L1bc610:
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1bc5d0, 0x1bc5ec, 0x1bc5fc, 0x1bc610);

    // _GET_OBJHDL_POS(RS_STACKDATA *, int): it calls GetStackInt, GetObjHDL, CFrame::GetWorldPosition, SetStack.
    DC_ROUTINE(0x1bc100, "_GET_OBJHDL_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bc130: goto L1bc130;
        case 0x1bc13c: goto L1bc13c;
        case 0x1bc168: goto L1bc168;
        case 0x1bc198: goto L1bc198;
        case 0x1bc1ac: goto L1bc1ac;
        case 0x1bc1c0: goto L1bc1c0;
        case 0x1bc1d0: goto L1bc1d0;
        default: break;
        }
        call.open(0x50, saves);
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26b2e0;
        r[3].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bc130)) // GetStackInt
            return;
    L1bc130:
        r[4] = r[2];
        if (call.callGuest(8, 0x1bb200, 0x1bc13c)) // GetObjHDL
            return;
    L1bc13c:
        r[16] = r[2];
        r[2].ud[0] = sx(DC_FIELD(BtObjHandle, kind, call.ram, r[2].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = sx(DC_FIELD(BtObjHandle, frame, call.ram, r[16].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x40);
                r[6].ud[0] = sx(call.sp() + 0x30);
                if (call.callGuest(8, 0x128d60, 0x1bc168)) // CFrame::GetWorldPosition
                    return;
            }
        }
    L1bc168:
        r[3].ud[0] = sx(DC_FIELD(BtObjHandle, kind, call.ram, r[16].uw[0]));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(DC_FIELD(BtObjHandle, npc, call.ram, r[16].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x40);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(DngNpc, chara.vtable, call.ram, r[4].uw[0]) + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x1bc198))
                    return;
            }
        }
    L1bc198:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40);
        if (call.callGuest(8, 0x1bb9e0, 0x1bc1ac)) // SetStack
            return;
    L1bc1ac:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x44);
        if (call.callGuest(8, 0x1bb9e0, 0x1bc1c0)) // SetStack
            return;
    L1bc1c0:
        r[4] = r[17];
        f[12] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x48);
        if (call.callGuest(8, 0x1bb9e0, 0x1bc1d0)) // SetStack
            return;
    L1bc1d0:
        r[2].ud[0] = 1;
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1bc100, 0x1bc130, 0x1bc13c, 0x1bc168, 0x1bc198, 0x1bc1ac, 0x1bc1c0, 0x1bc1d0);

    // _GET_OBJHDL_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetObjHDL, CFrame::GetLWMatrix, atan2f, SetStack.
    DC_ROUTINE(0x1bc1f0, "_GET_OBJHDL_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1bc220: goto L1bc220;
        case 0x1bc22c: goto L1bc22c;
        case 0x1bc254: goto L1bc254;
        case 0x1bc268: goto L1bc268;
        case 0x1bc2a8: goto L1bc2a8;
        case 0x1bc2bc: goto L1bc2bc;
        case 0x1bc2d0: goto L1bc2d0;
        case 0x1bc2e0: goto L1bc2e0;
        default: break;
        }
        call.open(0x80, saves);
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x26b2f0;
        r[3].ud[0] = sx(call.sp() + 0x30);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x1bb930, 0x1bc220)) // GetStackInt
            return;
    L1bc220:
        r[4] = r[2];
        if (call.callGuest(8, 0x1bb200, 0x1bc22c)) // GetObjHDL
            return;
    L1bc22c:
        r[16] = r[2];
        r[2].ud[0] = sx(DC_FIELD(BtObjHandle, kind, call.ram, r[2].uw[0]));
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = sx(DC_FIELD(BtObjHandle, frame, call.ram, r[16].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x40);
                if (call.callGuest(8, 0x1281b0, 0x1bc254)) // C::GetLWMatrix
                    return;
            L1bc254:
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30) = 0;
                f[12] = DC_MEMBER(FMatrix, m20, call.ram, call.sp() + 0x60);
                f[13] = DC_MEMBER(FMatrix, m22, call.ram, call.sp() + 0x68);
                if (call.callGuest(8, 0x11dd40, 0x1bc268)) // atan2f
                    return;
            L1bc268:
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34) = f[0];
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38) = 0;
                r[2].ud[0] = 0x3f800000;
                DC_MEMBER(FVector, w, call.ram, call.sp() + 0x3c) = r[2].uw[0];
            }
        }
        r[3].ud[0] = sx(DC_FIELD(BtObjHandle, kind, call.ram, r[16].uw[0]));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(DC_FIELD(BtObjHandle, npc, call.ram, r[16].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x30);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(DngNpc, chara.vtable, call.ram, r[4].uw[0]) + 0x58));
                if (call.callGuest(8, r[25].uw[0], 0x1bc2a8))
                    return;
            }
        }
    L1bc2a8:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30);
        if (call.callGuest(8, 0x1bb9e0, 0x1bc2bc)) // SetStack
            return;
    L1bc2bc:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34);
        if (call.callGuest(8, 0x1bb9e0, 0x1bc2d0)) // SetStack
            return;
    L1bc2d0:
        r[4] = r[17];
        f[12] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38);
        if (call.callGuest(8, 0x1bb9e0, 0x1bc2e0)) // SetStack
            return;
    L1bc2e0:
        r[2].ud[0] = 1;
        call.close(0x80, saves);
    }
    DC_RESUMES(0x1bc1f0, 0x1bc220, 0x1bc22c, 0x1bc254, 0x1bc268, 0x1bc2a8, 0x1bc2bc, 0x1bc2d0, 0x1bc2e0);

    // _SET_URA_DUNGEON(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x1bc300, "_SET_URA_DUNGEON__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1d50000;
        btEventInfo(call.ram).request = 2;
        r[2].ud[0] = 1;
        return;
    }

    // _GET_EVENT_POS(RS_STACKDATA *, int): it calls SetStack.
    DC_ROUTINE(0x1bc320, "_GET_EVENT_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bc33c: goto L1bc33c;
        case 0x1bc354: goto L1bc354;
        case 0x1bc368: goto L1bc368;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(r[4].uw[0] + 0x8);
        r[1].ud[0] = 0x1d50000;
        f[12] = btEventInfo(call.ram).posX;
        if (call.callGuest(8, 0x1bb9e0, 0x1bc33c)) // SetStack
            return;
    L1bc33c:
        r[4] = r[2];
        r[2].ud[0] = sx(r[4].uw[0] + 0x8);
        r[1].ud[0] = 0x1d50000;
        f[12] = btEventInfo(call.ram).posY;
        if (call.callGuest(8, 0x1bb9e0, 0x1bc354)) // SetStack
            return;
    L1bc354:
        r[4] = r[2];
        r[1].ud[0] = 0x1d50000;
        f[12] = btEventInfo(call.ram).posZ;
        if (call.callGuest(8, 0x1bb9e0, 0x1bc368)) // SetStack
            return;
    L1bc368:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bc320, 0x1bc33c, 0x1bc354, 0x1bc368);

    // _GET_EVENT_ROT(RS_STACKDATA *, int): it calls SetStack.
    DC_ROUTINE(0x1bc380, "_GET_EVENT_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bc39c: goto L1bc39c;
        case 0x1bc3b4: goto L1bc3b4;
        case 0x1bc3c8: goto L1bc3c8;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(r[4].uw[0] + 0x8);
        r[1].ud[0] = 0x1d50000;
        f[12] = btEventInfo(call.ram).rotX;
        if (call.callGuest(8, 0x1bb9e0, 0x1bc39c)) // SetStack
            return;
    L1bc39c:
        r[4] = r[2];
        r[2].ud[0] = sx(r[4].uw[0] + 0x8);
        r[1].ud[0] = 0x1d50000;
        f[12] = btEventInfo(call.ram).rotY;
        if (call.callGuest(8, 0x1bb9e0, 0x1bc3b4)) // SetStack
            return;
    L1bc3b4:
        r[4] = r[2];
        r[1].ud[0] = 0x1d50000;
        f[12] = btEventInfo(call.ram).rotZ;
        if (call.callGuest(8, 0x1bb9e0, 0x1bc3c8)) // SetStack
            return;
    L1bc3c8:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bc380, 0x1bc39c, 0x1bc3b4, 0x1bc3c8);

    // _OPEN_ENTRANCE_WINDOW(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x1bc3e0, "_OPEN_ENTRANCE_WINDOW__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(DC_FIELD(ScriptStackData, type, call.ram, r[4].uw[0]));
        r[3].ud[0] = 3;
        if (r[2].ud[0] != r[3].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1d50000;
            btEventInfo(call.ram).entranceResultPtr = DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]);
            r[1].ud[0] = 0x1d50000;
            btEventInfo(call.ram).request = r[3].uw[0];
            r[2].ud[0] = 1;
        }
        return;
    }

    // _OPEN_ESCAPE_WINDOW(RS_STACKDATA *, int): it calls BtBattleMusic_Stop.
    DC_ROUTINE(0x1bc420, "_OPEN_ESCAPE_WINDOW__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1bc458: goto L1bc458;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(DC_FIELD(ScriptStackData, type, call.ram, r[4].uw[0]));
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]));
            r[1].ud[0] = 0x1d50000;
            btEventInfo(call.ram).escapeResultPtr = r[2].uw[0];
            if (call.callGuest(8, 0x1b7640, 0x1bc458)) // BtBattleMusic_Stop
                return;
        L1bc458:
            r[1].ud[0] = 0x1d50000;
            btEventInfo(call.ram).request = 6;
            r[2].ud[0] = 1;
        }
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1bc420, 0x1bc458);

    // _GO_DUNGEON(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x1bc480, "_GO_DUNGEON__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1d50000;
        btEventInfo(call.ram).request = 4;
        r[2].ud[0] = 1;
        return;
    }
}
