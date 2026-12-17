// The town editor's event scripts: EdSetEventScript loads a script (its stack, its calls, its messages and the
// external functions' table) and EdEventInit resets the event message windows, loads the script and runs its first
// step. Whether a script is set, and a word EdEventInit clears (written nowhere else, read nowhere), left guest RAM
// for the native world (world.h: edEventScriptSet, edEventInitWord).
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        constexpr uint32_t kPad = 0x1cbc540;
    }

    // bool EdEventInit(int event, CDataAlloc2<1> *alloc, char *script): false without a script. Each of the 8 message
    // windows (0x1D3D3D0's pointers) reset: 70 x 10, nothing shown, its table (InitMesWinTbl), its 10 lines and 10
    // pairs -1, its 8 flags clear, alpha 128. The script loaded (CRunScript::reload, 0x1D4A430), the run's words
    // (0x1D3D1D0..0x1D3D61C) reset with the event, the point light and ambient saved (0x1D3D500, 0x1D3D580). With a
    // script (EdSetEventScript's): the event's simple parameters, the alloc kept (gp - 0x6DA8) and the event run; one
    // that is not running ends the event (simpleEvent set, the pad's repeat and menu mode off): false. Else true.
    DC_ROUTINE(0x1973b0, "EdEventInit__FiP14CDataAlloc2<1>Pc", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1973fc: goto window;
        case 0x197468: goto table;
        case 0x197498: goto line;
        case 0x1974c4: goto flag;
        case 0x197518: goto pair;
        case 0x197560: goto loaded;
        case 0x1975e8: goto light;
        case 0x1975f8: goto ambient;
        case 0x197618: goto simple;
        case 0x19762c: goto run;
        case 0x19764c: goto repeatOff;
        case 0x19765c: goto menuOff;
        default: break;
        }
        call.open(0x60, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        if (r[18].ud[0] == 0)
        {
            r[2] = {};
            goto out;
        }
        w.edEventInitWord = 0;
        r[16] = {};
        goto windowTest;
    window:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(0x1d3d3d0 + r[3].uw[0]);
        r[17].ud[0] = sx(word(call, r[2].uw[0]));
        if (r[17].ud[0] == 0)
            goto nextWindow;
        word(call, r[17].uw[0] + 0x18) = 0x46;
        word(call, r[17].uw[0] + 0x1c) = 0xa;
        word(call, r[17].uw[0] + 0x20) = 0;
        word(call, r[17].uw[0] + 0x24) = 0;
        word(call, r[17].uw[0] + 0x28) = 0;
        word(call, r[17].uw[0] + 0x90) = 0;
        word(call, r[17].uw[0] + 0x94) = 1;
        f[0] = word(call, r[17].uw[0] + 0xa8);
        word(call, r[17].uw[0] + 0xa4) = f[0];
        for (const uint32_t at : {0xacu, 0xb4u, 0xb8u, 0xbcu, 0xc0u})
            word(call, r[17].uw[0] + at) = 0;
        r[2].ud[0] = 1;
        r[4] = r[17];
        if (call.callGuest(8, 0x14f590, 0x197468)) // ClsMes::InitMesWinTbl
            return;
    table:
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x16a8));
        word(call, r[17].uw[0] + 0x16ac) = r[2].uw[0];
        word(call, r[17].uw[0] + 0x16b0) = 0;
        word(call, r[17].uw[0] + 0x16b4) = 0;
        word(call, r[17].uw[0] + 0x16b8) = 0;
        word(call, r[17].uw[0] + 0x16bc) = 0xffffffffu;
        r[2].ud[0] = 0x80;
        word(call, r[17].uw[0] + 0x16d4) = 0x80;
        r[4] = {};
        goto lineTest;
    line:
        r[3].ud[0] = sx(0xffffffffu);
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0] + 0x16e0) = r[3].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    lineTest:
        r[2].ud[0] = static_cast<int64_t>(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x197498))
                return;
            goto line;
        }
        r[3] = {};
        goto flagTest;
    flag:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0] + 0x1708) = 0;
        r[3].ud[0] = sx(r[3].uw[0] + 1);
    flagTest:
        r[2].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1974c4))
                return;
            goto flag;
        }
        word(call, r[17].uw[0] + 0x1728) = 0;
        word(call, r[17].uw[0] + 0x172c) = 0;
        word(call, r[17].uw[0] + 0x1730) = 1;
        word(call, r[17].uw[0] + 0x1734) = 0;
        r[2].ud[0] = sx(0xffffffffu);
        word(call, r[17].uw[0] + 0x1738) = 0xffffffffu;
        word(call, r[17].uw[0] + 0x173c) = 0xffffffffu;
        word(call, r[17].uw[0] + 0x1740) = 0xffffffffu;
        word(call, r[17].uw[0] + 0x1744) = 0;
        word(call, r[17].uw[0] + 0x1748) = 0;
        r[4] = {};
        goto pairTest;
    pair:
        r[3].ud[0] = sx(0xffffffffu);
        r[2].ud[0] = sx(r[4].uw[0] << 3);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        word(call, r[2].uw[0] + 0x1750) = r[3].uw[0];
        word(call, r[2].uw[0] + 0x1754) = r[3].uw[0];
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    pairTest:
        r[2].ud[0] = static_cast<int64_t>(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x197518))
                return;
            goto pair;
        }
    nextWindow:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    windowTest:
        r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 8 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1973fc))
                return;
            goto window;
        }
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d4a430);
        r[5] = r[18];
        if (call.callGuest(8, 0x23de10, 0x197560)) // CRunScript::reload
            return;
    loaded:
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d618) = 0;
        word(call, 0x1d3d1d0) = r[20].uw[0];
        for (const uint32_t a : {0x1d3d61cu, 0x1d3d4a8u, 0x1d3d214u})
            word(call, a) = 0;
        r[2].ud[0] = sx(0xffffffffu);
        word(call, 0x1d3d4a4) = 0xffffffffu;
        for (const uint32_t a : {0x1d3d4acu, 0x1d3d4d0u, 0x1d3d4f0u, 0x1d3d4b0u, 0x1d3d618u})
            word(call, a) = 0;
        r[2].ud[0] = 1;
        word(call, 0x1d3d200) = 1;
        word(call, 0x1d3d204) = 1;
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(0x1d3d500);
        r[5].ud[0] = sx(0x1d3d540);
        if (call.callGuest(8, 0x12dcb0, 0x1975e8)) // MGGetPLight
            return;
    light:
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(0x1d3d580);
        if (call.callGuest(8, 0x12dd30, 0x1975f8)) // MGGetAmbient
            return;
    ambient:
        r[2].ud[0] = sx(w.edEventScriptSet);
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto out;
        }
        if (call.callGuest(8, 0x196f00, 0x197618)) // EdInitEventParamSimple
            return;
    simple:
        world().edEventStack = r[19].uw[0];
        r[4] = r[20];
        r[5] = r[19];
        if (call.callGuest(8, 0x197770, 0x19762c)) // EdRunEvent
            return;
    run:
        if (static_cast<int64_t>(r[2].ud[0]) > 0)
        {
            world().simpleEvent = 0;
            world().edSkip = 0;
            r[2].ud[0] = 1;
            goto out;
        }
        r[2].ud[0] = 1;
        world().simpleEvent = 1;
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        if (call.callGuest(8, 0x12b8f0, 0x19764c)) // CGamePad::AutoRepeatOff
            return;
    repeatOff:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        if (call.callGuest(8, 0x12b930, 0x19765c)) // CGamePad::MenuModeOff
            return;
    menuOff:
        r[2] = {};
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1973b0, 0x1973fc, 0x197468, 0x197498, 0x1974c4, 0x197518, 0x197560, 0x1975e8, 0x1975f8, 0x197618,
               0x19762c, 0x19764c, 0x19765c);
    // bool EdSetEventScript(char *script, char *messages, CDataAlloc2<1> *alloc): without a script, none set: false.
    // Else set; its stack (0x40 bytes) and calls (0x180) allocated and the script loaded into the runner (0x1D4A430,
    // 0x80 and 0x200 deep); its messages (the script's own, at its + 0x14, when none are given) given to the first
    // message window (0x1D3D3D4) when there is one. The 1500 external functions (0x1D4A630) cleared and filled from
    // the table at 0x269C50 (function, number pairs, to the first null): a number already used prints 0x29B140 and
    // stops there for good; one out of range prints 0x29B160. The table set (CRunScript::ext_func), the event not
    // ended (simpleEvent): true.
    DC_ROUTINE(0x196cf0, "EdSetEventScript__FPcPcP14CDataAlloc2<1>", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        constexpr uint32_t kRunner = 0x1d4a430, kExternals = 0x1d4a630, kTable = 0x269c50, kPrintf = 0x104698;
        switch (call.from)
        {
        case 0x196d44: goto stack;
        case 0x196d58: goto calls;
        case 0x196d7c: goto loaded;
        case 0x196da8: goto messages;
        case 0x196db4: goto clear;
        case 0x196ddc: goto entry;
        case 0x196e04: goto check;
        case 0x196e40: goto stuck;
        case 0x196e8c: goto next;
        case 0x196ed0: goto set;
        default: break;
        }
        call.open(0x50, saves);
        r[19] = r[4];
        r[18] = r[5];
        r[17] = r[6];
        if (r[19].ud[0] == 0)
        {
            w.edEventScriptSet = 0;
            r[2] = {};
            goto out;
        }
        r[2].ud[0] = 1;
        w.edEventScriptSet = 1;
        r[4] = r[17];
        r[5].ud[0] = 0x40;
        if (call.callGuest(8, 0x1278a0, 0x196d44)) // CDataAlloc2<1>::Alloc
            return;
    stack:
        r[16] = r[2];
        r[4] = r[17];
        r[5].ud[0] = 0x180;
        if (call.callGuest(8, 0x1278a0, 0x196d58))
            return;
    calls:
        r[3].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(kRunner);
        r[5] = r[19];
        r[6] = r[16];
        r[7].ud[0] = 0x80;
        r[8] = r[2];
        r[9].ud[0] = 0x200;
        if (call.callGuest(8, 0x23ddc0, 0x196d7c)) // CRunScript::load
            return;
    loaded:
        if (r[18].ud[0] == 0)
        {
            r[2].ud[0] = sx(word(call, r[19].uw[0] + 0x14));
            r[18].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        }
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(word(call, 0x1d3d3d4));
        if (r[4].ud[0] != 0)
        {
            r[5] = r[18];
            if (call.callGuest(8, 0x14da00, 0x196da8)) // ClsMes::SetBuff
                return;
        }
    messages:
        r[16] = {};
        goto clearTest;
    clear:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(kExternals + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    clearTest:
        r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 1500 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x196db4))
                return;
            goto clear;
        }
        r[16] = {};
    entry:
        r[6].ud[0] = sx(r[16].uw[0] << 3);
        r[2].ud[0] = sx(kTable + r[6].uw[0]);
        r[7].ud[0] = sx(word(call, r[2].uw[0]));
        if (r[7].ud[0] == 0)
            goto table;
        r[5] = {};
        goto checkTest;
    check:
        r[2].ud[0] = sx(kTable + 4 + r[6].uw[0]);
        r[4].ud[0] = sx(word(call, r[2].uw[0]));
        r[3].ud[0] = sx(r[5].uw[0] << 3);
        r[2].ud[0] = sx(kTable + 4 + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x29b140);
            if (call.callGuest(8, kPrintf, 0x196e40))
                return;
        stuck: // the original stops here for good
            if (call.checkpoint(32, 0x196e40))
                return;
            goto stuck;
        }
        r[5].ud[0] = sx(r[5].uw[0] + 1);
    checkTest:
        r[2].ud[0] = static_cast<int64_t>(r[5].ud[0]) < static_cast<int64_t>(r[16].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x196e04))
                return;
            goto check;
        }
        r[2].ud[0] = sx(kTable + 4 + r[6].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 1500 ? 1 : 0;
        if (static_cast<int64_t>(r[3].ud[0]) < 0 || r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x29b160);
            if (call.callGuest(8, kPrintf, 0x196e8c))
                return;
            goto next;
        }
        r[3].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(kExternals + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[7].uw[0];
    next:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
        if (call.checkpoint(32, 0x196ddc))
            return;
        goto entry;
    table:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(kRunner);
        r[5].ud[0] = sx(kExternals);
        r[6].ud[0] = 0x5dc;
        if (call.callGuest(8, 0x23de30, 0x196ed0)) // CRunScript::ext_func
            return;
    set:
        world().simpleEvent = 0;
        r[2].ud[0] = 1;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x196cf0, 0x196d44, 0x196d58, 0x196d7c, 0x196da8, 0x196db4, 0x196ddc, 0x196e04, 0x196e40, 0x196e8c,
               0x196ed0);

    // int _SKIP(RS_STACKDATA *args, int count): the script's skip count (its int) kept; 1.
    DC_ROUTINE(0x18bf40, "_SKIP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18bf50: goto got;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18bf50)) // GetStackInt
            return;
    got:
        world().edSkip = r[2].uw[0];
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18bf40, 0x18bf50);

    // int _CLEAR_VILLAGER_BUFF(RS_STACKDATA *args, int count): the villager buffer (0x1D1B360) set back to the
    // event script's stack (its base + 16 x its used count, the free count less it), its fill 0; 1.
    DC_ROUTINE(0x18d4b0, "_CLEAR_VILLAGER_BUFF__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[4].ud[0] = sx(world().edEventStack);
        r[5].ud[0] = sx(word(call, r[4].uw[0] + 8));
        r[3].ud[0] = sx(r[5].uw[0] << 4);
        r[2].ud[0] = sx(word(call, r[4].uw[0]));
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
        r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
        r[1].ud[0] = 0x1d20000;
        word(call, 0x1d1b360) = r[3].uw[0];
        word(call, 0x1d1b36c) = r[2].uw[0];
        word(call, 0x1d1b368) = 0;
        r[2].ud[0] = 1;
    }

    // int EdInitEventParam(): the simple part (EdInitEventParamSimple), the villager buffer set back (as
    // _CLEAR_VILLAGER_BUFF) when there is an event stack, the 320 texture animations cleared and given to the
    // player's character (unless 0x1D3D220) and to each villager (its vtable's + 0xC4 first), each villager's texture
    // block deleted; the player's three animation words reset (0, 0, -1.0f). 1.
    DC_ROUTINE(0x197220, "EdInitEventParam__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kAnime = 0x1d41970, kPlayer = 0x1d3d21c, kVillagers = 0x1d3d228, kVillagerCount = 0x1d3d3c8,
                           kInitTexAnime = 0x137ff0;
        switch (call.from)
        {
        case 0x197238: goto simple;
        case 0x197280: goto anime;
        case 0x1972a8: goto animeDone;
        case 0x1972e4: goto player;
        case 0x1972f0: goto villager;
        case 0x197320: goto reset;
        case 0x197340: goto given;
        case 0x19735c: goto deleted;
        default: break;
        }
        call.open(0x30, saves);
        if (call.callGuest(8, 0x196f00, 0x197238)) // EdInitEventParamSimple
            return;
    simple:
        r[4].ud[0] = sx(world().edEventStack);
        if (r[4].ud[0] != 0)
        {
            r[5].ud[0] = sx(word(call, r[4].uw[0] + 8));
            r[3].ud[0] = sx(r[5].uw[0] << 4);
            r[2].ud[0] = sx(word(call, r[4].uw[0]));
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[4].uw[0] + 0xc));
            r[2].ud[0] = sx(r[2].uw[0] - r[5].uw[0]);
            r[1].ud[0] = 0x1d20000;
            word(call, 0x1d1b360) = r[3].uw[0];
            word(call, 0x1d1b36c) = r[2].uw[0];
            word(call, 0x1d1b368) = 0;
        }
        r[16] = {};
        goto animeTest;
    anime:
        r[2].ud[0] = sx(r[16].uw[0] * 11);
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[2].ud[0] = sx(kAnime);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        if (call.callGuest(8, 0x1670d0, 0x1972a8)) // CTexAnimeData::Initialize
            return;
    animeDone:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    animeTest:
        r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 320 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x197280))
                return;
            goto anime;
        }
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(word(call, 0x1d3d220));
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = sx(word(call, kPlayer));
            r[5].ud[0] = sx(kAnime);
            r[6].ud[0] = 0x140;
            if (call.callGuest(8, kInitTexAnime, 0x1972e4)) // CCharacter::InitializeTexAnime
                return;
        }
    player:
        r[16] = {};
        goto villagerTest;
    villager:
        r[3].ud[0] = sx(r[16].uw[0] * 33);
        r[17].ud[0] = sx(r[16].uw[0] * 0x14a0);
        r[2].ud[0] = sx(word(call, kVillagers));
        r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xc4));
        if (call.callGuest(8, r[25].uw[0], 0x197320))
            return;
    reset:
        r[2].ud[0] = sx(word(call, kVillagers));
        r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        r[5].ud[0] = sx(kAnime);
        r[6].ud[0] = 0x140;
        if (call.callGuest(8, kInitTexAnime, 0x197340))
            return;
    given:
        r[2].ud[0] = sx(word(call, 0x1d3d3c4));
        r[5].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        if (call.callGuest(8, 0x133700, 0x19735c)) // CTextureManager::DeleteTextureBlock
            return;
    deleted:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    villagerTest:
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(word(call, kVillagerCount));
        r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < static_cast<int64_t>(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1972f0))
                return;
            goto villager;
        }
        r[3].ud[0] = sx(word(call, kPlayer));
        if (r[3].ud[0] != 0)
        {
            word(call, r[3].uw[0] + 0xc68) = 0;
            word(call, r[3].uw[0] + 0xc64) = 0;
            r[2].ud[0] = 0xffffffffbf800000ull;
            word(call, r[3].uw[0] + 0xc60) = r[2].uw[0];
        }
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x197220, 0x197238, 0x197280, 0x1972a8, 0x1972e4, 0x1972f0, 0x197320, 0x197340, 0x19735c);

    // char *get_pack_file(): the event script's active pack file (the table at 0x1D4A4D0 by the active index).
    DC_ROUTINE(0x18c2a0, "get_pack_file__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = sx(world().edActiveFile);
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = sx(0x1d4a4d0 + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
    }

    // void *get_buffer(): the event script's active buffer record: 0x1D1B380 for kind 1, else 0x1D1B370.
    DC_ROUTINE(0x18c2c0, "get_buffer__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(world().edActiveBuffer);
        r[2].ud[0] = 1;
        r[2].ud[0] = sx(r[3].ud[0] == 1 ? 0x1d1b380 : 0x1d1b370);
    }

    // int _ACTIVE_FILE_BUFFER(RS_STACKDATA *args, int count): the active file (its two ints: the index, kept to
    // 0..15, else 0) and buffer kind; 1.
    DC_ROUTINE(0x18c2f0, "_ACTIVE_FILE_BUFFER__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18c308: goto file;
        case 0x18c318: goto buffer;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 8);
        if (call.callGuest(8, 0x18a350, 0x18c308)) // GetStackInt
            return;
    file:
        w.edActiveFile = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x18a350, 0x18c318))
            return;
    buffer:
        w.edActiveBuffer = r[2].uw[0];
        r[2].ud[0] = sx(w.edActiveFile);
        if (static_cast<int64_t>(r[2].ud[0]) < 0)
            w.edActiveFile = 0;
        else
        {
            r[2].ud[0] = static_cast<int64_t>(r[2].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
                w.edActiveFile = 0;
        }
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18c2f0, 0x18c308, 0x18c318);

    // int EdInitEventParamSimple(): the event state cleared: the cameras' and the event's words (-1, -1.0f, 0), the
    // active file and buffer, 16 slots' flags (0, 1, 1, 1, 0, 0), 266 action sequences' two words, ten action
    // sequences (CActionSeq::Initialize over the 266), the two sprite tables (32 x 4), texture blocks 45..49
    // deleted, 0x1D3D620's 0x700 bytes, the character at 0x1D48FB0, the sprites while there are (InitSprite), the
    // object animations (ClearObjAnime(-1)); 1.
    DC_ROUTINE(0x196f00, "EdInitEventParamSimple__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x196fb4: goto slot;
        case 0x197038: goto seq;
        case 0x197078: goto action;
        case 0x1970ac: goto actionDone;
        case 0x1970dc: goto table1;
        case 0x1970ec: goto cleared1;
        case 0x19710c: goto table2;
        case 0x19711c: goto cleared2;
        case 0x197128: goto block;
        case 0x19713c: goto blockDone;
        case 0x197164: goto zeroed;
        case 0x197178: goto one;
        case 0x1971a8: goto character;
        case 0x1971b4: goto sprite;
        case 0x1971c0: goto spriteGot;
        case 0x1971d4: goto spriteDone;
        case 0x1971f0: goto anime;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = sx(0xffffffffu);
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d614) = 0xffffffff;
        word(call, 0x1d3d610) = 0xffffffff;
        word(call, 0x1d3d47c) = 0xffffffff;
        r[2].ud[0] = 0xffffffffbf800000ull;
        word(call, 0x1d3d20c) = 0xbf800000;
        word(call, 0x1d3d618) = 0;
        w.edEventFieldShown = 0;
        w.edScriptMenu = 0;
        *Ptr<uint8_t>{call.ram, 0x1d3eea0} = 0;
        w.edActiveFile = 0;
        w.edActiveBuffer = 0;
        world().edFollowChara = 0;
        w.edCamRefChara = 0;
        w.edCamRefObject = 0;
        w.edCamPosObject = 0;
        word(call, 0x1d3ef80) = 0;
        word(call, 0x1d3ef84) = 0;
        word(call, 0x1d3ef88) = 0;
        word(call, 0x1d3d22c) = 0;
        r[2].ud[0] = 1;
        word(call, 0x1d3d230) = 1;
        word(call, 0x1d3d234) = 1;
        word(call, 0x1d3d238) = 1;
        word(call, 0x1d3d23c) = 0;
        r[16] = {};
        goto slotTest;
    slot:
        r[4].ud[0] = sx(r[16].uw[0] << 2);
        word(call, 0x1d3d244 + r[4].uw[0]) = 0;
        r[3].ud[0] = 1;
        word(call, 0x1d3d284 + r[4].uw[0]) = 1;
        word(call, 0x1d3d2c4 + r[4].uw[0]) = 1;
        word(call, 0x1d3d304 + r[4].uw[0]) = 1;
        word(call, 0x1d3d344 + r[4].uw[0]) = 0;
        r[2].ud[0] = sx(0x1d3d384 + r[4].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    slotTest:
        r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x196fb4))
                return;
            goto slot;
        }
        r[16] = {};
        goto seqTest;
    seq:
        r[3].ud[0] = sx(r[16].uw[0] << 5);
        word(call, 0x1d3f010 + r[3].uw[0]) = 0;
        r[2].ud[0] = sx(0x1d3f01c + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    seqTest:
        r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 266 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x197038))
                return;
            goto seq;
        }
        r[16] = {};
        goto actionTest;
    action:
        r[2].ud[0] = sx(r[16].uw[0] * 13);
        r[3].ud[0] = sx(r[2].uw[0] << 4);
        r[2].ud[0] = sx(0x1d41150);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = 0x1d40000;
        r[5].ud[0] = sx(0x1d3f010);
        r[6].ud[0] = 0x10a;
        if (call.callGuest(8, 0x154b30, 0x1970ac)) // CActionSeq::Initialize
            return;
    actionDone:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    actionTest:
        r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x197078))
                return;
            goto action;
        }
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d48e70);
        r[5].ud[0] = sx(0x1d48770);
        r[6].ud[0] = 0x20;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x12c060, 0x1970dc)) // CSpriteTable::Initialize
            return;
    table1:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d48e70);
        if (call.callGuest(8, 0x12c0f0, 0x1970ec)) // CSpriteTable::ClearPointer
            return;
    cleared1:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d48f10);
        r[5].ud[0] = sx(0x1d48770);
        r[6].ud[0] = 0x20;
        r[7].ud[0] = 4;
        if (call.callGuest(8, 0x12c060, 0x19710c))
            return;
    table2:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d48f10);
        if (call.callGuest(8, 0x12c0f0, 0x19711c))
            return;
    cleared2:
        r[16].ud[0] = 0x2d;
        goto blockTest;
    block:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[5] = r[16];
        if (call.callGuest(8, 0x133700, 0x19713c)) // CTextureManager::DeleteTextureBlock
            return;
    blockDone:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    blockTest:
        r[1].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 50 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x197128))
                return;
            goto block;
        }
        r[2].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(0x1d3d620);
        r[5] = {};
        r[6].ud[0] = 0x700;
        if (call.callGuest(8, 0x103568, 0x197164)) // memset
            return;
    zeroed:
        w.edEventDebugCamera = 0;
        w.edEventPaused = 0;
        r[16] = {};
        goto oneTest;
    one:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(0x1d3d42c + r[3].uw[0]);
        word(call, r[2].uw[0]) = 0;
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    oneTest:
        if (static_cast<int64_t>(r[16].ud[0]) <= 0)
        {
            if (call.checkpoint(32, 0x197178))
                return;
            goto one;
        }
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d48fb0);
        if (call.callGuest(8, 0x1399d0, 0x1971a8)) // CCharacter::Initialize
            return;
    character:
        r[16] = {};
        goto spriteTest;
    sprite:
        r[4] = r[16];
        if (call.callGuest(8, 0x18a150, 0x1971c0)) // the sprite n
            return;
    spriteGot:
        if (r[2].ud[0] == 0)
            goto spritesDone;
        r[4] = r[2];
        if (call.callGuest(8, 0x18a190, 0x1971d4)) // InitSprite
            return;
    spriteDone:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    spriteTest:
        r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1971b4))
                return;
            goto sprite;
        }
    spritesDone:
        r[4].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, 0x18a230, 0x1971f0)) // ClearObjAnime
            return;
    anime:
        r[2].ud[0] = 0xffffffffbf800000ull;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3d40c) = 0xbf800000;
        word(call, 0x1d3d208) = 0;
        r[2].ud[0] = 1;
        call.close(0x20, saves);
    }
    DC_RESUMES(0x196f00, 0x196fb4, 0x197038, 0x197078, 0x1970ac, 0x1970dc, 0x1970ec, 0x19710c, 0x19711c, 0x197128,
               0x19713c, 0x197164, 0x197178, 0x1971a8, 0x1971b4, 0x1971c0, 0x1971d4, 0x1971f0);

    // int _GET_DUNGEON_FLOOR(RS_STACKDATA *ret, int count): the dungeon floor onto the script's stack; 1.
    DC_ROUTINE(0x18c0c0, "_GET_DUNGEON_FLOOR__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        if (call.from != 0x18c0d4)
        {
            call.open(0x10, {{31, 0}});
            r[5].ud[0] = sx(static_cast<uint32_t>(world().dungeonFloor));
            if (call.callGuest(8, 0x18a3e0, 0x18c0d4)) // SetStack
                return;
        }
        r[2].ud[0] = 1;
        call.close(0x10, {{31, 0}});
    }
    DC_RESUMES(0x18c0c0, 0x18c0d4);

    // int _GET_OLD_MAPNO(RS_STACKDATA *ret, int count): the map main ran before this one (mainOldMap) plus 1 onto
    // the script's stack (SetStack); 1.
    DC_ROUTINE(0x18c060, "_GET_OLD_MAPNO__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18c078: goto set;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = sx(static_cast<uint32_t>(world().mainOldMap));
        r[5].ud[0] = sx(r[2].uw[0] + 0x1);
        if (call.callGuest(8, 0x18a3e0, 0x18c078)) // SetStack__FP12RS_STACKDATAi
            return;
    set:
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18c060, 0x18c078);

    // int _WORLD_MAP(RS_STACKDATA *ret, int count): when its argument is a script variable (its first word 3) the
    // world map opened: the variable's address (+ 4) kept for the pick (edWorldMapResult: EdEventMode writes the
    // map's number + 1 there when it closes) and the event menu's kind 7; 1. Otherwise 0.
    DC_ROUTINE(0x18bf00, "_WORLD_MAP__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        if (r[3].ud[0] != 3)
        {
            r[2] = {};
            return;
        }
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        world().edWorldMapResult = r[2].uw[0];
        r[2].ud[0] = 7;
        world().edScriptMenu = r[2].uw[0]; // the event menu's kind
        r[2].ud[0] = 1;
    }

    // int _DRAW_THUNDER(RS_STACKDATA *args, int count): the town editor's thunder drawn or not by the argument
    // (GetStackInt: edThunder, which MainDraw reads); 1.
    DC_ROUTINE(0x1934d0, "_DRAW_THUNDER__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1934e0: goto got;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x1934e0)) // GetStackInt
            return;
    got:
        world().edThunder = r[2].uw[0];
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1934d0, 0x1934e0);

    // int _SYNC_CAMERA_POS_OBJ(RS_STACKDATA *args, int count): the camera's place follows the object handle of the
    // argument (GetStackInt, GetObjHandle: edCamPosObject, which EdEventMode reads); 1.
    DC_ROUTINE(0x192b20, "_SYNC_CAMERA_POS_OBJ__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x192b30: goto L192b30;
        case 0x192b3c: goto L192b3c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x192b30)) // GetStackInt
            return;
    L192b30:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a430, 0x192b3c)) // GetObjHandle
            return;
    L192b3c:
        w.edCamPosObject = r[2].uw[0];
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x192b20, 0x192b30, 0x192b3c);

    // int _RELEASE_CAMERA_POS_OBJ(RS_STACKDATA *args, int count): edCamPosObject cleared; 1.
    DC_ROUTINE(0x192b60, "_RELEASE_CAMERA_POS_OBJ__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        w.edCamPosObject = 0;
        r[2].ud[0] = 1;
    }

    // int _SYNC_CAMERA_REF_CHARA(RS_STACKDATA *args, int count): the camera looks at the character of the argument
    // (GetChara: edCamRefChara); with 4 arguments the offset (0x1D3EF80..88) from the next three floats, else 0; 1.
    DC_ROUTINE(0x192980, "_SYNC_CAMERA_REF_CHARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1929a0: goto L1929a0;
        case 0x1929ac: goto L1929ac;
        case 0x1929cc: goto L1929cc;
        case 0x1929e4: goto L1929e4;
        case 0x1929f8: goto L1929f8;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[5];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1929a0)) // GetStackInt
            return;
    L1929a0:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x1929ac)) // GetChara
            return;
    L1929ac:
        w.edCamRefChara = r[2].uw[0];
        r[2].ud[0] = 4;
        if (r[16].ud[0] != r[2].ud[0])
            goto L192a08;
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x1929cc)) // GetStackFloat
            return;
    L1929cc:
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3ef80) = f[0];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x1929e4)) // GetStackFloat
            return;
    L1929e4:
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3ef84) = f[0];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a3a0, 0x1929f8)) // GetStackFloat
            return;
    L1929f8:
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3ef88) = f[0];
        goto L192a20;
    L192a08:
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3ef80) = 0;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3ef84) = 0;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3ef88) = 0;
    L192a20:
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x192980, 0x1929a0, 0x1929ac, 0x1929cc, 0x1929e4, 0x1929f8);

    // int _RELEASE_CAMERA_REF_CHARA(RS_STACKDATA *args, int count): edCamRefChara cleared; 1.
    DC_ROUTINE(0x192a40, "_RELEASE_CAMERA_REF_CHARA__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        w.edCamRefChara = 0;
        r[2].ud[0] = 1;
    }

    // int _SYNC_CAMERA_REF_OBJ(RS_STACKDATA *args, int count): the camera looks at the object handle of the argument
    // (GetObjHandle: edCamRefObject); with 4 arguments the offset (0x1D3EF80..88) from the next three floats, else 0;
    // 1.
    DC_ROUTINE(0x192a50, "_SYNC_CAMERA_REF_OBJ__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x192a70: goto L192a70;
        case 0x192a7c: goto L192a7c;
        case 0x192a9c: goto L192a9c;
        case 0x192ab4: goto L192ab4;
        case 0x192ac8: goto L192ac8;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[5];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x192a70)) // GetStackInt
            return;
    L192a70:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a430, 0x192a7c)) // GetObjHandle
            return;
    L192a7c:
        w.edCamRefObject = r[2].uw[0];
        r[2].ud[0] = 4;
        if (r[16].ud[0] != r[2].ud[0])
            goto L192ad8;
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x192a9c)) // GetStackFloat
            return;
    L192a9c:
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3ef80) = f[0];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x192ab4)) // GetStackFloat
            return;
    L192ab4:
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3ef84) = f[0];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a3a0, 0x192ac8)) // GetStackFloat
            return;
    L192ac8:
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3ef88) = f[0];
        goto L192af0;
    L192ad8:
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3ef80) = 0;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3ef84) = 0;
        r[1].ud[0] = 0x1d40000;
        word(call, 0x1d3ef88) = 0;
    L192af0:
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x192a50, 0x192a70, 0x192a7c, 0x192a9c, 0x192ab4, 0x192ac8);

    // int _RELEASE_CAMERA_REF_OBJ(RS_STACKDATA *args, int count): edCamRefObject cleared; 1.
    DC_ROUTINE(0x192b10, "_RELEASE_CAMERA_REF_OBJ__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        w.edCamRefObject = 0;
        r[2].ud[0] = 1;
    }

    // int _GOTO_USE_ITEM(RS_STACKDATA *args, int count): when the first argument is a record (kind 3) it is kept
    // (edUseItemRecord: EdEventMode writes the item there), the other arguments are the items to choose from (-1
    // ended: EdUseItemInit, EdSetUseItem) and the menu asked for is 5 (edScriptMenu); 1, else 0.
    DC_ROUTINE(0x18bdf0, "_GOTO_USE_ITEM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18be50: goto L18be50;
        case 0x18be40: goto L18be40;
        case 0x18be88: goto L18be88;
        case 0x18be94: goto L18be94;
        default: break;
        }
        call.open(0xc0, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto L18be28;
        r[2] = {};
        goto L18bea0;
    L18be28:
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x4));
        w.edUseItemRecord = r[2].uw[0];
        r[18].ud[0] = sx(r[18].uw[0] + 0x8);
        r[16] = {};
        goto L18be60;
    L18be40:
        r[4] = r[18];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18be50)) // GetStackInt
            return;
    L18be50:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[3].ud[0] = sx(r[3].uw[0] + call.sp());
        word(call, r[3].uw[0] + 0x40) = r[2].uw[0];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
    L18be60:
        r[2].ud[0] = sx(r[17].uw[0] - 0x1);
        r[2].ud[0] = sd(r[16].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x18be40))
                return;
            goto L18be40;
        }
        r[3].ud[0] = sx(0xffffffff);
        r[2].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x40) = r[3].uw[0];
        if (call.callGuest(8, 0x172bd0, 0x18be88)) // EdUseItemInit
            return;
    L18be88:
        r[4].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x172c00, 0x18be94)) // EdSetUseItem
            return;
    L18be94:
        r[2].ud[0] = 5;
        w.edScriptMenu = r[2].uw[0];
        r[2].ud[0] = 1;
    L18bea0:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x18bdf0, 0x18be50, 0x18be40, 0x18be88, 0x18be94);

    // int _GOTO_CHANGE_ESA(RS_STACKDATA *args, int count): as _GOTO_USE_ITEM with the baits' list (0x269AE0, 32
    // words) and menu 9; 1, else 0.
    DC_ROUTINE(0x18c1c0, "_GOTO_CHANGE_ESA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18c1fc: goto L18c1fc;
        case 0x18c228: goto L18c228;
        case 0x18c234: goto L18c234;
        default: break;
        }
        call.open(0x90, saves);
        r[3].ud[0] = sx(word(call, r[4].uw[0]));
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto L18c1e4;
        r[2] = {};
        goto L18c240;
    L18c1e4:
        r[2].ud[0] = sx(word(call, r[4].uw[0] + 0x4));
        w.edUseItemRecord = r[2].uw[0];
        r[2].ud[0] = 0x270000;
        r[6].ud[0] = 0x269ae0;
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[4].ud[0] = 4;
    L18c1fc:
        bozo::load128(call.ram, call.ctx, call.rt, r[6].uw[0], &r[3]);
        bozo::load128(call.ram, call.ctx, call.rt, (r[6].uw[0] + 0x10), &r[2]);
        r[6].ud[0] = sx(r[6].uw[0] + 0x20);
        r[4].ud[0] = sx(r[4].uw[0] - 0x1);
        bozo::store128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[3]);
        bozo::store128(call.ram, call.ctx, call.rt, (r[5].uw[0] + 0x10), &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x20);
        if (sd(r[4].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x18c1fc))
                return;
            goto L18c1fc;
        }
        if (call.callGuest(8, 0x172bd0, 0x18c228)) // EdUseItemInit
            return;
    L18c228:
        r[4].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x172c00, 0x18c234)) // EdSetUseItem
            return;
    L18c234:
        r[2].ud[0] = 9;
        w.edScriptMenu = r[2].uw[0];
        r[2].ud[0] = 1;
    L18c240:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x18c1c0, 0x18c1fc, 0x18c228, 0x18c234);

    // int _NAME_REGISTRY(RS_STACKDATA *, int): the name entry for the stack's number, the town menu 6.
DC_ROUTINE(0x18bec0, "_NAME_REGISTRY__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18bed0: goto L18bed0;
        case 0x18bedc: goto L18bedc;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18bed0)) // GetStackInt
            return;
    L18bed0:
        r[4] = r[2];
        if (call.callGuest(8, 0x172cb0, 0x18bedc)) // EdSetNameRegChara
            return;
    L18bedc:
        r[2].ud[0] = 6;
        w.edScriptMenu = r[2].uw[0];
        r[2].ud[0] = 1;
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18bec0, 0x18bed0, 0x18bedc);

    // int _GOTO_FP_CHANGE(RS_STACKDATA *, int): the town menu 8 (the FP exchange).
    DC_ROUTINE(0x18c180, "_GOTO_FP_CHANGE__FP12RS_STACKDATAi", leaf, v0)
    {
        world().edScriptMenu = 8;
        call.ctx->r[2].ud[0] = 1;
    }

    // int _GOTO_FISH_RANKING(RS_STACKDATA *, int): the town menu 10 (the fishing ranking).
    DC_ROUTINE(0x18c1a0, "_GOTO_FISH_RANKING__FP12RS_STACKDATAi", leaf, v0)
    {
        world().edScriptMenu = 10;
        call.ctx->r[2].ud[0] = 1;
    }

    // int _SET_CAMERA(RS_STACKDATA *, int): the town camera from the stack (its place, target, character).
    DC_ROUTINE(0x191a50, "_SET_CAMERA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x191a90: goto L191a90;
        case 0x191aa0: goto L191aa0;
        case 0x191ab0: goto L191ab0;
        case 0x191ac4: goto L191ac4;
        case 0x191ae0: goto L191ae0;
        case 0x191afc: goto L191afc;
        case 0x191b0c: goto L191b0c;
        case 0x191b38: goto L191b38;
        case 0x191b48: goto L191b48;
        case 0x191b60: goto L191b60;
        default: break;
        }
        call.open(0x60, saves);
        word(call, call.sp()) = f[20];
        r[17] = r[4];
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(word(call, 0x1d3d210));
        if (r[16].ud[0] != 0)
            goto L191a84;
        r[2] = {};
        goto L191b64;
    L191a84:
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x18b5f0, 0x191a90)) // GetPosition
            return;
    L191a90:
        r[4].ud[0] = sx(r[17].uw[0] + 0x18);
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x18b5f0, 0x191aa0)) // GetPosition
            return;
    L191aa0:
        r[17].ud[0] = sx(r[17].uw[0] + 0x30);
        r[4] = r[17];
        if (call.callGuest(8, 0x18a3a0, 0x191ab0)) // GetStackFloat
            return;
    L191ab0:
        f[20] = f[0];
        w.edFollowChara = 0;
        r[4] = r[16];
        if (call.callGuest(8, 0x124b10, 0x191ac4)) // CCamera::FollowOff
            return;
    L191ac4:
        r[4] = r[16];
        r[5] = {};
        f[12] = word(call, call.sp() + 0x40);
        f[13] = word(call, call.sp() + 0x44);
        f[14] = word(call, call.sp() + 0x48);
        if (call.callGuest(8, 0x1242d0, 0x191ae0)) // CCamera::SetNextPos
            return;
    L191ae0:
        r[4] = r[16];
        r[5] = {};
        f[12] = word(call, call.sp() + 0x50);
        f[13] = word(call, call.sp() + 0x54);
        f[14] = word(call, call.sp() + 0x58);
        if (call.callGuest(8, 0x124380, 0x191afc)) // CCamera::SetNextRef
            return;
    L191afc:
        r[4] = r[16];
        f[12] = f[20];
        if (call.callGuest(8, 0x124650, 0x191b0c)) // CCamera::SetSpeed
            return;
    L191b0c:
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L191b60;
        }
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x124290, 0x191b38)) // CCamera::SetPos
            return;
    L191b38:
        r[4] = r[16];
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x124310, 0x191b48)) // CCamera::SetRef
            return;
    L191b48:
        r[4] = r[16];
        r[5].ud[0] = sx(0xffffffff);
        r[25].ud[0] = sx(word(call, r[16].uw[0] + 0x2b8));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
        if (call.callGuest(8, r[25].uw[0], 0x191b60))
            return;
    L191b60:
        r[2].ud[0] = 1;
    L191b64:
        f[20] = word(call, call.sp());
        call.close(0x60, saves);
    }
    DC_RESUMES(0x191a50, 0x191a90, 0x191aa0, 0x191ab0, 0x191ac4, 0x191ae0, 0x191afc, 0x191b0c, 0x191b38, 0x191b48,
               0x191b60);

    // int _SET_CAMERA_POS(RS_STACKDATA *, int): the town camera's place from the stack.
    DC_ROUTINE(0x191b80, "_SET_CAMERA_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x191bc0: goto L191bc0;
        case 0x191bd0: goto L191bd0;
        case 0x191bec: goto L191bec;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(word(call, 0x1d3d210));
        if (r[16].ud[0] != 0)
            goto L191bb0;
        r[2] = {};
        goto L191bf0;
    L191bb0:
        w.edFollowChara = 0;
        r[4] = r[16];
        if (call.callGuest(8, 0x124b10, 0x191bc0)) // CCamera::FollowOff
            return;
    L191bc0:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x18b5f0, 0x191bd0)) // GetPosition
            return;
    L191bd0:
        r[4] = r[16];
        r[5] = {};
        f[12] = word(call, call.sp() + 0x30);
        f[13] = word(call, call.sp() + 0x34);
        f[14] = word(call, call.sp() + 0x38);
        if (call.callGuest(8, 0x1242d0, 0x191bec)) // CCamera::SetNextPos
            return;
    L191bec:
        r[2].ud[0] = 1;
    L191bf0:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x191b80, 0x191bc0, 0x191bd0, 0x191bec);

    // int _SET_CAMERA_REF(RS_STACKDATA *, int): the town camera's target from the stack.
    DC_ROUTINE(0x191c90, "_SET_CAMERA_REF__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x191cd0: goto L191cd0;
        case 0x191ce0: goto L191ce0;
        case 0x191cfc: goto L191cfc;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(word(call, 0x1d3d210));
        if (r[16].ud[0] != 0)
            goto L191cc0;
        r[2] = {};
        goto L191d00;
    L191cc0:
        w.edFollowChara = 0;
        r[4] = r[16];
        if (call.callGuest(8, 0x124b10, 0x191cd0)) // CCamera::FollowOff
            return;
    L191cd0:
        r[4] = r[17];
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x18b5f0, 0x191ce0)) // GetPosition
            return;
    L191ce0:
        r[4] = r[16];
        r[5] = {};
        f[12] = word(call, call.sp() + 0x30);
        f[13] = word(call, call.sp() + 0x34);
        f[14] = word(call, call.sp() + 0x38);
        if (call.callGuest(8, 0x124380, 0x191cfc)) // CCamera::SetNextRef
            return;
    L191cfc:
        r[2].ud[0] = 1;
    L191d00:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x191c90, 0x191cd0, 0x191ce0, 0x191cfc);

    // int _SET_FOLLOW_CAMERA(RS_STACKDATA *, int): the follow camera on a character (edFollowChara), its angle, height
    // and distance from the stack.
    DC_ROUTINE(0x191e00, "_SET_FOLLOW_CAMERA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x191e4c: goto L191e4c;
        case 0x191e78: goto L191e78;
        case 0x191e9c: goto L191e9c;
        case 0x191eb0: goto L191eb0;
        case 0x191ed4: goto L191ed4;
        case 0x191ec4: goto L191ec4;
        case 0x191f0c: goto L191f0c;
        case 0x191f18: goto L191f18;
        case 0x191f30: goto L191f30;
        case 0x191f40: goto L191f40;
        case 0x191f50: goto L191f50;
        case 0x191f60: goto L191f60;
        case 0x191f70: goto L191f70;
        case 0x191f84: goto L191f84;
        case 0x191fb8: goto L191fb8;
        case 0x191fc4: goto L191fc4;
        default: break;
        }
        call.open(0x80, saves);
        word(call, call.sp()) = f[20];
        r[17] = r[4];
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(word(call, 0x1d3d210));
        if (r[16].ud[0] != 0)
            goto L191e34;
        r[2] = {};
        goto L191fc8;
    L191e34:
        r[2].ud[0] = sx(word(call, r[17].uw[0]));
        if (r[2].ud[0] != 0)
            goto L191ea4;
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x191e4c)) // GetStackInt
            return;
    L191e4c:
        r[3].ud[0] = sx(0xffffffff);
        if (r[2].ud[0] != r[3].ud[0])
            goto L191e6c;
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(word(call, 0x1d3d21c));
        w.edFollowChara = r[2].uw[0];
        goto L191e7c;
    L191e6c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b1c0, 0x191e78)) // GetNPC
            return;
    L191e78:
        w.edFollowChara = r[2].uw[0];
    L191e7c:
        r[4].ud[0] = sx(w.edFollowChara);
        if (r[4].ud[0] == 0)
            goto L191eb8;
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x191e9c))
            return;
    L191e9c:
        goto L191eb8;
    L191ea4:
        r[5].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x18b5f0, 0x191eb0)) // GetPosition
            return;
    L191eb0:
        r[17].ud[0] = sx(r[17].uw[0] + 0x18);
        w.edFollowChara = 0;
    L191eb8:
        r[3] = {};
        goto L191ee4;
    L191ec4:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x191ed4)) // GetStackFloat
            return;
    L191ed4:
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x40) = f[0];
        r[3].ud[0] = sx(r[3].uw[0] + 0x1);
    L191ee4:
        r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x191ec4))
                return;
            goto L191ec4;
        }
        f[0] = word(call, call.sp() + 0x48);
        r[17].ud[0] = sx(call.sp() + 0x74);
        word(call, r[17].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[4];
        if (call.callGuest(8, 0x18b4d0, 0x191f0c)) // GetWorldRot
            return;
    L191f0c:
        r[4] = r[16];
        if (call.callGuest(8, 0x124b00, 0x191f18)) // CCamera::FollowOn
            return;
    L191f18:
        r[4] = r[16];
        f[12] = word(call, call.sp() + 0x60);
        f[13] = word(call, call.sp() + 0x64);
        f[14] = word(call, call.sp() + 0x68);
        if (call.callGuest(8, 0x124ae0, 0x191f30)) // CCameraFollow::SetFollow
            return;
    L191f30:
        r[4] = r[16];
        f[12] = word(call, call.sp() + 0x40);
        if (call.callGuest(8, 0x124bb0, 0x191f40)) // CCamera::SetHeight
            return;
    L191f40:
        r[4] = r[16];
        f[12] = word(call, call.sp() + 0x44);
        if (call.callGuest(8, 0x124b70, 0x191f50)) // CCamera::SetDistance
            return;
    L191f50:
        r[4] = r[16];
        f[12] = word(call, r[17].uw[0]);
        if (call.callGuest(8, 0x124b20, 0x191f60)) // CCamera::SetAngle
            return;
    L191f60:
        r[4] = r[16];
        f[12] = word(call, r[17].uw[0]);
        if (call.callGuest(8, 0x124b30, 0x191f70)) // CCamera::SetAngleSoon
            return;
    L191f70:
        f[20] = word(call, call.sp() + 0x4c);
        r[4] = r[16];
        f[12] = f[20];
        if (call.callGuest(8, 0x124650, 0x191f84)) // CCamera::SetSpeed
            return;
    L191f84:
        r[2].ud[0] = 0x3f800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L191fb8;
        }
        r[4] = r[16];
        r[5].ud[0] = sx(0xffffffff);
        r[25].ud[0] = sx(word(call, r[16].uw[0] + 0x2b8));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0x8));
        if (call.callGuest(8, r[25].uw[0], 0x191fb8))
            return;
    L191fb8:
        r[4] = r[16];
        if (call.callGuest(8, 0x124b00, 0x191fc4)) // CCamera::FollowOn
            return;
    L191fc4:
        r[2].ud[0] = 1;
    L191fc8:
        f[20] = word(call, call.sp());
        call.close(0x80, saves);
    }
    DC_RESUMES(0x191e00, 0x191e4c, 0x191e78, 0x191e9c, 0x191eb0, 0x191ed4, 0x191ec4, 0x191f0c, 0x191f18, 0x191f30,
               0x191f40, 0x191f50, 0x191f60, 0x191f70, 0x191f84, 0x191fb8, 0x191fc4);

    // int _CAMERA_STEP(RS_STACKDATA *, int): the town camera's step speed from the stack.
    DC_ROUTINE(0x192140, "_CAMERA_STEP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x192188: goto L192188;
        case 0x1921b4: goto L1921b4;
        default: break;
        }
        call.open(0x30, saves);
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(word(call, 0x1d3d210));
        if (r[16].ud[0] != 0)
            goto L192168;
        r[2].ud[0] = 1;
        goto L1921b8;
    L192168:
        r[4].ud[0] = sx(w.edFollowChara);
        if (r[4].ud[0] == 0)
            goto L1921b4;
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[25].ud[0] = sx(word(call, r[4].uw[0] + 0xa0));
        r[25].ud[0] = sx(word(call, r[25].uw[0] + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x192188))
            return;
    L192188:
        r[2].ud[0] = sx(w.edFollowChara);
        f[1] = gpWord(call, -0x7eb0);
        f[0] = word(call, r[2].uw[0] + 0xb4);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        f[0] = word(call, call.sp() + 0x24);
        f[13] = bozo::fadd(call.ctx, f[0], f[1]);
        r[4] = r[16];
        f[12] = word(call, call.sp() + 0x20);
        f[14] = word(call, call.sp() + 0x28);
        if (call.callGuest(8, 0x124ae0, 0x1921b4)) // CCameraFollow::SetFollow
            return;
    L1921b4:
        r[2].ud[0] = 1;
    L1921b8:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x192140, 0x192188, 0x1921b4);

    // int _CHECK_PLACE(RS_STACKDATA *, int): the script's CHECK_PLACE: inside a house or not.
    DC_ROUTINE(0x1907d0, "_CHECK_PLACE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1907e4: goto L1907e4;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(w.edInterior);
        if (call.callGuest(8, 0x18a3e0, 0x1907e4)) // SetStack
            return;
    L1907e4:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1907d0, 0x1907e4);

    // int _SET_OUT_BGM_NO(RS_STACKDATA *, int): the script's SET_OUT_BGM_NO: the music before going in kept.
    DC_ROUTINE(0x195e30, "_SET_OUT_BGM_NO__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x195e40: goto L195e40;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x195e40)) // GetStackInt
            return;
    L195e40:
        w.edBeforeInBgm = r[2].uw[0];
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x195e30, 0x195e40);

    // int _GET_OUT_BGM_NO(RS_STACKDATA *, int): the script's GET_OUT_BGM_NO.
    DC_ROUTINE(0x195e60, "_GET_OUT_BGM_NO__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x195e74: goto L195e74;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(w.edBeforeInBgm);
        if (call.callGuest(8, 0x18a3e0, 0x195e74)) // SetStack
            return;
    L195e74:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x195e60, 0x195e74);

    // int _LOAD_BGM(RS_STACKDATA *, int): the script's LOAD_BGM.
    DC_ROUTINE(0x195c70, "_LOAD_BGM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195c88: goto L195c88;
        case 0x195c94: goto L195c94;
        case 0x195ca8: goto L195ca8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x13ecc0, 0x195c88)) // StartReadBG
            return;
    L195c88:
        r[4] = r[16];
        if (call.callGuest(8, 0x18a350, 0x195c94)) // GetStackInt
            return;
    L195c94:
        r[4] = r[2];
        r[5].ud[0] = sx(w.readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x1599f0, 0x195ca8)) // SndBgmLoadBG
            return;
    L195ca8:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195c70, 0x195c88, 0x195c94, 0x195ca8);

    // int _LOAD_SOUND_SET(RS_STACKDATA *, int): the script's LOAD_SOUND_SET.
    DC_ROUTINE(0x195bd0, "_LOAD_SOUND_SET__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195be8: goto L195be8;
        case 0x195bf4: goto L195bf4;
        case 0x195c08: goto L195c08;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x13ecc0, 0x195be8)) // StartReadBG
            return;
    L195be8:
        r[4] = r[16];
        if (call.callGuest(8, 0x18a350, 0x195bf4)) // GetStackInt
            return;
    L195bf4:
        r[4] = r[2];
        r[5].ud[0] = sx(w.readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x15a580, 0x195c08)) // SndSoundLoadBG
            return;
    L195c08:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195bd0, 0x195be8, 0x195bf4, 0x195c08);

    // int _LOAD_VOICE_SET(RS_STACKDATA *, int): the script's LOAD_VOICE_SET.
    DC_ROUTINE(0x195c20, "_LOAD_VOICE_SET__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195c38: goto L195c38;
        case 0x195c44: goto L195c44;
        case 0x195c58: goto L195c58;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x13ecc0, 0x195c38)) // StartReadBG
            return;
    L195c38:
        r[4] = r[16];
        if (call.callGuest(8, 0x18a350, 0x195c44)) // GetStackInt
            return;
    L195c44:
        r[4] = r[2];
        r[5].ud[0] = sx(w.readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x15b480, 0x195c58)) // SndVoiceLoadBG
            return;
    L195c58:
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195c20, 0x195c38, 0x195c44, 0x195c58);

    // int _LOAD_SPECIAL_SE(RS_STACKDATA *, int): the script's LOAD_SPECIAL_SE.
    DC_ROUTINE(0x196230, "_LOAD_SPECIAL_SE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x196248: goto L196248;
        case 0x196254: goto L196254;
        case 0x196268: goto L196268;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x13ecc0, 0x196248)) // StartReadBG
            return;
    L196248:
        r[4] = r[16];
        if (call.callGuest(8, 0x18a350, 0x196254)) // GetStackInt
            return;
    L196254:
        r[4] = r[2];
        r[5].ud[0] = sx(w.readBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x15b760, 0x196268)) // SndSPSeLoadBG
            return;
    L196268:
        r[2].ud[0] = 1;
        goto out;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x196230, 0x196248, 0x196254, 0x196268);

    // int _LOAD_ITEM_FILE(RS_STACKDATA *, int): the script's LOAD_ITEM_FILE.
    DC_ROUTINE(0x18da50, "_LOAD_ITEM_FILE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18da64: goto L18da64;
        case 0x18da78: goto L18da78;
        case 0x18daa4: goto L18daa4;
        case 0x18dabc: goto L18dabc;
        case 0x18daec: goto L18daec;
        default: break;
        }
        call.open(0x130, saves);
        if (call.callGuest(8, 0x18a350, 0x18da64)) // GetStackInt
            return;
    L18da64:
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x173350, 0x18da78)) // EdGetItemFile
            return;
    L18da78:
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.sp() + 0x20)));
        if (r[2].ud[0] == 0)
            goto L18da90;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.sp() + 0xa0)));
        if (r[2].ud[0] != 0)
            goto L18da9c;
    L18da90:
        r[2] = {};
        goto L18daf0;
    L18da9c:
        if (call.callGuest(8, 0x13ecc0, 0x18daa4)) // StartReadBG
            return;
    L18daa4:
        r[16].ud[0] = sx(w.readBuffer);
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x12c);
        if (call.callGuest(8, 0x13eab0, 0x18dabc)) // LoadFileBG
            return;
    L18dabc:
        r[2].ud[0] = sx(word(call, call.sp() + 0x12c));
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 6));
        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(r[2].uw[0] << 6);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4));
        r[2].ud[0] = sx(r[2].uw[0] << 4);
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x12c);
        if (call.callGuest(8, 0x13eab0, 0x18daec)) // LoadFileBG
            return;
    L18daec:
        r[2].ud[0] = 1;
    L18daf0:
        goto out;
    out:
        call.close(0x130, saves);
    }
    DC_RESUMES(0x18da50, 0x18da64, 0x18da78, 0x18daa4, 0x18dabc, 0x18daec);

    // int _GET_OBJ_POS(RS_STACKDATA *, int): the town script's GET_OBJ_POS: an object's position.
    DC_ROUTINE(0x190f50, "_GET_OBJ_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x190f70: goto L190f70;
        case 0x190f7c: goto L190f7c;
        case 0x190fb8: goto L190fb8;
        case 0x190fcc: goto L190fcc;
        case 0x190fe0: goto L190fe0;
        case 0x190ff0: goto L190ff0;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[5];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x190f70)) // GetStackInt
            return;
    L190f70:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a430, 0x190f7c)) // GetObjHandle
            return;
    L190f7c:
        if (r[2].ud[0] != 0)
            goto L190f90;
        r[2] = {};
        goto L190ff4;
    L190f90:
        r[1].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L190fa8;
        r[2] = {};
        goto L190ff4;
    L190fa8:
        r[4] = r[2];
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x18a930, 0x190fb8)) // get_obj_pos
            return;
    L190fb8:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x30);
        if (call.callGuest(8, 0x18a400, 0x190fcc)) // SetStack
            return;
    L190fcc:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        f[12] = word(call, call.sp() + 0x34);
        if (call.callGuest(8, 0x18a400, 0x190fe0)) // SetStack
            return;
    L190fe0:
        r[4] = r[17];
        f[12] = word(call, call.sp() + 0x38);
        if (call.callGuest(8, 0x18a400, 0x190ff0)) // SetStack
            return;
    L190ff0:
        r[2].ud[0] = 1;
    L190ff4:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x190f50, 0x190f70, 0x190f7c, 0x190fb8, 0x190fcc, 0x190fe0, 0x190ff0);
}
