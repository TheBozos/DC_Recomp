// The script's dungeon map: `_SET_DUNGEON_MAP name, number` keeps the map's file name (0x1D56980) and its number,
// copied to the dungeon's own word (0x1DD09CC). The number's gp word left guest RAM for the native world (world.h:
// dungeonMap); this command is its only reader and writer. `_SET_EVENT_SW` sets an event switch through the
// dungeon's event manager (world.h: dunEventMan).
#include "dc/decomp/routine.h"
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
        r[2].ud[0] = sx(static_cast<uint32_t>(world().dungeonMap));
        r[1].ud[0] = 0x1dd0000;
        *Ptr<uint32_t>{call.ram, 0x1dd09cc} = r[2].uw[0];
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
        if (r[5].ud[0] != r[2].ud[0])
            goto done;
        if (call.callGuest(8, 0x1bb930, 0x1bcfbc)) // GetStackInt
            return;
    got:
        world().dunAllDraw = r[2].uw[0];
    done:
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
}
