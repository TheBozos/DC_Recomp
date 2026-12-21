// The town editor's event scripts: EdSetEventScript loads a script (its stack, its calls, its messages and the
// external functions' table) and EdEventInit resets the event message windows, loads the script and runs its first
// step. Whether a script is set, and a word EdEventInit clears (written nowhere else, read nowhere), left guest RAM
// for the native world (world.h: edEventScriptSet, edEventInitWord).
#include "dc/decomp/ps2float.h"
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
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
        for (;;)
        {
        window:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(0x1d3d3d0 + r[3].uw[0]);
            r[17].ud[0] = sx(DC_ELEMENT(EdEventInfo, mesWin, call.ram, r[2].uw[0]));
            if (r[17].ud[0] != 0)
            {
                DC_FIELD(ClsMes, cols, call.ram, r[17].uw[0]) = 0x46;
                DC_FIELD(ClsMes, rows, call.ram, r[17].uw[0]) = 0xa;
                DC_FIELD(ClsMes, lineCount, call.ram, r[17].uw[0]) = 0;
                DC_FIELD(ClsMes, textWidthPx, call.ram, r[17].uw[0]) = 0;
                DC_FIELD(ClsMes, textHeightPx, call.ram, r[17].uw[0]) = 0;
                DC_FIELD(ClsMes, fade, call.ram, r[17].uw[0]) = 0;
                DC_FIELD(ClsMes, fadeIn, call.ram, r[17].uw[0]) = 1;
                f[0] = DC_FIELD(ClsMes, textSpeedNormal, call.ram, r[17].uw[0]);
                DC_FIELD(ClsMes, textSpeed, call.ram, r[17].uw[0]) = f[0];
                for (const uint32_t at : {0xacu, 0xb4u, 0xb8u, 0xbcu, 0xc0u})
                    word(call, r[17].uw[0] + at) = 0;
                r[2].ud[0] = 1;
                r[4] = r[17];
                if (call.callGuest(8, 0x14f590, 0x197468)) // ClsMes::InitMesWinTbl
                    return;
            table:
                DC_FIELD(ClsMes, clutDefault, call.ram, r[17].uw[0]) = DC_FIELD(ClsMes, clutNow, call.ram, r[17].uw[0]);
                DC_FIELD(ClsMes, waitFrames, call.ram, r[17].uw[0]) = 0;
                DC_FIELD(ClsMes, pageFrames, call.ram, r[17].uw[0]) = 0;
                DC_FIELD(ClsMes, pageAutoFrames, call.ram, r[17].uw[0]) = 0;
                DC_FIELD(ClsMes, mesId, call.ram, r[17].uw[0]) = 0xffffffffu;
                r[2].ud[0] = 0x80;
                DC_FIELD(ClsMes, alpha, call.ram, r[17].uw[0]) = 0x80;
                r[4] = {};
                goto lineTest;
                for (;;)
                {
                line:
                    r[3].ud[0] = sx(0xffffffffu);
                    r[2].ud[0] = sx((r[4].uw[0] << 2) + r[17].uw[0]);
                    DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0] + 0x16e0) = r[3].uw[0];
                    r[4].ud[0] = sx(r[4].uw[0] + 1);
                lineTest:
                    r[2].ud[0] = static_cast<int64_t>(r[4].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x197498))
                        return;
                }
                r[3] = {};
                goto flagTest;
                for (;;)
                {
                flag:
                    r[2].ud[0] = sx((r[3].uw[0] << 2) + r[17].uw[0]);
                    DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0] + 0x1708) = 0;
                    r[3].ud[0] = sx(r[3].uw[0] + 1);
                flagTest:
                    r[2].ud[0] = static_cast<int64_t>(r[3].ud[0]) < 8 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x1974c4))
                        return;
                }
                DC_FIELD(ClsMes, number, call.ram, r[17].uw[0]) = 0;
                DC_FIELD(ClsMes, numberSigned, call.ram, r[17].uw[0]) = 0;
                DC_FIELD(ClsMes, numberZero, call.ram, r[17].uw[0]) = 1;
                DC_FIELD(ClsMes, numberNarrow, call.ram, r[17].uw[0]) = 0;
                r[2].ud[0] = sx(0xffffffffu);
                DC_FIELD(ClsMes, extraW, call.ram, r[17].uw[0]) = 0xffffffffu;
                DC_FIELD(ClsMes, extraH, call.ram, r[17].uw[0]) = 0xffffffffu;
                DC_FIELD(ClsMes, cursorLine, call.ram, r[17].uw[0]) = 0xffffffffu;
                DC_FIELD(ClsMes, cursorY, call.ram, r[17].uw[0]) = 0;
                DC_FIELD(ClsMes, cursorOnly, call.ram, r[17].uw[0]) = 0;
                r[4] = {};
                goto pairTest;
                for (;;)
                {
                pair:
                    r[3].ud[0] = sx(0xffffffffu);
                    r[2].ud[0] = sx((r[4].uw[0] << 3) + r[17].uw[0]);
                    DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0] + 0x1750) = r[3].uw[0];
                    DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0] + 0x1754) = r[3].uw[0];
                    r[4].ud[0] = sx(r[4].uw[0] + 1);
                pairTest:
                    r[2].ud[0] = static_cast<int64_t>(r[4].ud[0]) < 10 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x197518))
                        return;
                }
            }
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        windowTest:
            r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1973fc))
                return;
        }
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d4a430);
        r[5] = r[18];
        if (call.callGuest(8, 0x23de10, 0x197560)) // CRunScript::reload
            return;
    loaded:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).result = 0;
        edEventInfo(call.ram).eventNo = r[20].uw[0];
        for (const uint32_t a : {0x1d3d61cu, 0x1d3d4a8u, 0x1d3d214u})
            word(call, a) = 0;
        r[2].ud[0] = sx(0xffffffffu);
        edEventInfo(call.ram).outsideNo = 0xffffffffu;
        for (const uint32_t a : {0x1d3d4acu, 0x1d3d4d0u, 0x1d3d4f0u, 0x1d3d4b0u, 0x1d3d618u})
            word(call, a) = 0;
        r[2].ud[0] = 1;
        edEventInfo(call.ram).mapJumpBgmStop = 1;
        edEventInfo(call.ram).mapJumpBgmPlay = 1;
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
    DC_WAITS(0x1973b0);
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
        r[4].ud[0] = sx(edEventInfo(call.ram).mesWin[1]);
        if (r[4].ud[0] != 0)
        {
            r[5] = r[18];
            if (call.callGuest(8, 0x14da00, 0x196da8)) // ClsMes::SetBuff
                return;
        }
    messages:
        r[16] = {};
        goto clearTest;
        for (;;)
        {
        clear:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(kExternals + r[3].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        clearTest:
            r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 1500 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x196db4))
                return;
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
        for (;;)
        {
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
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x196e04))
                return;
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
        }
        else
        {
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(kExternals + r[3].uw[0]);
            word(call, r[2].uw[0]) = r[7].uw[0];
        }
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
        r[5].ud[0] = sx(DC_FIELD(CDataAlloc2, used, call.ram, r[4].uw[0]));
        r[3].ud[0] = sx(DC_FIELD(CDataAlloc2, base, call.ram, r[4].uw[0]) + (r[5].uw[0] << 4));
        r[2].ud[0] = sx(DC_FIELD(CDataAlloc2, size, call.ram, r[4].uw[0]) - r[5].uw[0]);
        r[1].ud[0] = 0x1d20000;
        edVillagerBuffer(call.ram).base = r[3].uw[0];
        edVillagerBuffer(call.ram).size = r[2].uw[0];
        edVillagerBuffer(call.ram).used = 0;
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
        constexpr uint32_t kAnime = 0x1d41970, kInitTexAnime = 0x137ff0;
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
            r[5].ud[0] = sx(DC_FIELD(CDataAlloc2, used, call.ram, r[4].uw[0]));
            r[3].ud[0] = sx(DC_FIELD(CDataAlloc2, base, call.ram, r[4].uw[0]) + (r[5].uw[0] << 4));
            r[2].ud[0] = sx(DC_FIELD(CDataAlloc2, size, call.ram, r[4].uw[0]) - r[5].uw[0]);
            r[1].ud[0] = 0x1d20000;
            edVillagerBuffer(call.ram).base = r[3].uw[0];
            edVillagerBuffer(call.ram).size = r[2].uw[0];
            edVillagerBuffer(call.ram).used = 0;
        }
        r[16] = {};
        goto animeTest;
    anime:
        r[3].ud[0] = sx((r[16].uw[0] * 11) << 3);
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
        r[2].ud[0] = sx(edEventInfo(call.ram).playerTexAnime);
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = sx(edEventInfo(call.ram).player);
            r[5].ud[0] = sx(kAnime);
            r[6].ud[0] = 0x140;
            if (call.callGuest(8, kInitTexAnime, 0x1972e4)) // CCharacter::InitializeTexAnime
                return;
        }
    player:
        r[16] = {};
        goto villagerTest;
        for (;;)
        {
        villager:
            r[3].ud[0] = sx(r[16].uw[0] * 33);
            r[17].ud[0] = sx(r[16].uw[0] * 0x14a0);
            r[2].ud[0] = sx(edEventInfo(call.ram).villagers);
            r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_MEMBER(CCharacter, vtable, call.ram, r[4].uw[0] + 0xa0) + 0xc4));
            if (call.callGuest(8, r[25].uw[0], 0x197320))
                return;
        reset:
            r[2].ud[0] = sx(edEventInfo(call.ram).villagers);
            r[4].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[5].ud[0] = sx(kAnime);
            r[6].ud[0] = 0x140;
            if (call.callGuest(8, kInitTexAnime, 0x197340))
                return;
        given:
            r[5].ud[0] = sx(edEventInfo(call.ram).charaBlockBase + r[16].uw[0]);
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(0x1c75870);
            if (call.callGuest(8, 0x133700, 0x19735c)) // CTextureManager::DeleteTextureBlock
                return;
        deleted:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        villagerTest:
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < static_cast<int64_t>(sx(edEventInfo(call.ram).villagerCount)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1972f0))
                return;
        }
        r[3].ud[0] = sx(edEventInfo(call.ram).player);
        if (r[3].ud[0] != 0)
        {
            DC_FIELD(CCharacter, motionNo, call.ram, r[3].uw[0]) = 0;
            DC_FIELD(CCharacter, motionFlags, call.ram, r[3].uw[0]) = 0;
            r[2].ud[0] = 0xffffffffbf800000ull;
            DC_FIELD(CCharacter, motionOverride, call.ram, r[3].uw[0]) = r[2].uw[0];
        }
        r[2].ud[0] = 1;
        call.close(0x30, saves);
    }
    DC_RESUMES(0x197220, 0x197238, 0x197280, 0x1972a8, 0x1972e4, 0x1972f0, 0x197320, 0x197340, 0x19735c);

    // char *get_pack_file(): the event script's active pack file (the table at 0x1D4A4D0 by the active index).
    DC_ROUTINE(0x18c2a0, "get_pack_file__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[3].ud[0] = sx(world().edActiveFile << 2);
        r[2].ud[0] = sx(word(call, 0x1d4a4d0 + r[3].uw[0]));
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
    // deleted, the 32 object handles (0x1D3D620, 0x700 bytes), the character at 0x1D48FB0, the sprites while there
    // are (InitSprite), the object animations (ClearObjAnime(-1)); 1.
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
        edEventInfo(call.ram).nextEvent = 0xffffffff;
        edEventInfo(call.ram).fadeoutEvent = 0xffffffff;
        edEventInfo(call.ram).interiorNo = 0xffffffff;
        r[2].ud[0] = 0xffffffffbf800000ull;
        edEventInfo(call.ram).projection = 0xbf800000;
        edEventInfo(call.ram).result = 0;
        w.edEventFieldShown = 0;
        w.edScriptMenu = 0;
        currentDir(call.ram).firstChar = 0;
        w.edActiveFile = 0;
        w.edActiveBuffer = 0;
        world().edFollowChara = 0;
        w.edCamRefChara = 0;
        w.edCamRefObject = 0;
        w.edCamPosObject = 0;
        syncCameraRefOffset(call.ram).x = 0;
        syncCameraRefOffset(call.ram).y = 0;
        syncCameraRefOffset(call.ram).z = 0;
        edEventInfo(call.ram).npcCollision = 0;
        r[2].ud[0] = 1;
        edEventInfo(call.ram).npcDraw = 1;
        edEventInfo(call.ram).npcDrawShadow = 1;
        edEventInfo(call.ram).npcFootSound = 1;
        edEventInfo(call.ram).npcStop = 0;
        r[16] = {};
        goto slotTest;
        for (;;)
        {
        slot:
            r[4].ud[0] = sx(r[16].uw[0] << 2);
            DC_ELEMENT(EdEventInfo, npcCollisionOf, call.ram, 0x1d3d244 + r[4].uw[0]) = 0;
            r[3].ud[0] = 1;
            DC_ELEMENT(EdEventInfo, npcDrawOf, call.ram, 0x1d3d284 + r[4].uw[0]) = 1;
            DC_ELEMENT(EdEventInfo, npcDrawShadowOf, call.ram, 0x1d3d2c4 + r[4].uw[0]) = 1;
            DC_ELEMENT(EdEventInfo, npcFootSoundOf, call.ram, 0x1d3d304 + r[4].uw[0]) = 1;
            DC_ELEMENT(EdEventInfo, npcStopOf, call.ram, 0x1d3d344 + r[4].uw[0]) = 0;
            r[2].ud[0] = sx(0x1d3d384 + r[4].uw[0]);
            DC_ELEMENT(EdEventInfo, npcDrawBefore, call.ram, r[2].uw[0]) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        slotTest:
            r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x196fb4))
                return;
        }
        r[16] = {};
        goto seqTest;
        for (;;)
        {
        seq:
            r[3].ud[0] = sx(r[16].uw[0] << 5);
            word(call, 0x1d3f010 + r[3].uw[0]) = 0;
            r[2].ud[0] = sx(0x1d3f01c + r[3].uw[0]);
            word(call, r[2].uw[0]) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        seqTest:
            r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 266 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x197038))
                return;
        }
        r[16] = {};
        goto actionTest;
        for (;;)
        {
        action:
            r[3].ud[0] = sx((r[16].uw[0] * 13) << 4);
            r[4].ud[0] = sx(0x1d41150u + r[3].uw[0]);
            r[2].ud[0] = 0x1d40000;
            r[5].ud[0] = sx(0x1d3f010);
            r[6].ud[0] = 0x10a;
            if (call.callGuest(8, 0x154b30, 0x1970ac)) // CActionSeq::Initialize
                return;
        actionDone:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        actionTest:
            r[2].ud[0] = static_cast<int64_t>(r[16].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x197078))
                return;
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
        for (;;)
        {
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
            if (r[1].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x197128))
                return;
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
        for (;;)
        {
        one:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(0x1d3d42c + r[3].uw[0]);
            DC_ELEMENT(EdEventInfo, itemFrames, call.ram, r[2].uw[0]) = 0;
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        oneTest:
            if (!(static_cast<int64_t>(r[16].ud[0]) <= 0))
                break;
            if (call.checkpoint(32, 0x197178))
                return;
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
        if (r[2].ud[0] != 0)
        {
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
        }
        r[4].ud[0] = sx(0xffffffffu);
        if (call.callGuest(8, 0x18a230, 0x1971f0)) // ClearObjAnime
            return;
    anime:
        r[2].ud[0] = 0xffffffffbf800000ull;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).windW = 0xbf800000;
        edEventInfo(call.ram).soundOffCount = 0;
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
        r[3].ud[0] = sx(DC_FIELD(ScriptStackData, type, call.ram, r[4].uw[0]));
        if (r[3].ud[0] != 3)
        {
            r[2] = {};
            return;
        }
        world().edWorldMapResult = DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]);
        world().edScriptMenu = 7; // the event menu's kind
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
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x1929cc)) // GetStackFloat
                return;
        L1929cc:
            r[1].ud[0] = 0x1d40000;
            syncCameraRefOffset(call.ram).x = f[0];
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x1929e4)) // GetStackFloat
                return;
        L1929e4:
            r[1].ud[0] = 0x1d40000;
            syncCameraRefOffset(call.ram).y = f[0];
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3a0, 0x1929f8)) // GetStackFloat
                return;
        L1929f8:
            r[1].ud[0] = 0x1d40000;
            syncCameraRefOffset(call.ram).z = f[0];
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            syncCameraRefOffset(call.ram).x = 0;
            r[1].ud[0] = 0x1d40000;
            syncCameraRefOffset(call.ram).y = 0;
            r[1].ud[0] = 0x1d40000;
            syncCameraRefOffset(call.ram).z = 0;
        }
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
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x192a9c)) // GetStackFloat
                return;
        L192a9c:
            r[1].ud[0] = 0x1d40000;
            syncCameraRefOffset(call.ram).x = f[0];
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x192ab4)) // GetStackFloat
                return;
        L192ab4:
            r[1].ud[0] = 0x1d40000;
            syncCameraRefOffset(call.ram).y = f[0];
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3a0, 0x192ac8)) // GetStackFloat
                return;
        L192ac8:
            r[1].ud[0] = 0x1d40000;
            syncCameraRefOffset(call.ram).z = f[0];
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            syncCameraRefOffset(call.ram).x = 0;
            r[1].ud[0] = 0x1d40000;
            syncCameraRefOffset(call.ram).y = 0;
            r[1].ud[0] = 0x1d40000;
            syncCameraRefOffset(call.ram).z = 0;
        }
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
        r[3].ud[0] = sx(DC_FIELD(ScriptStackData, type, call.ram, r[4].uw[0]));
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(DC_FIELD(ScriptStackData, value, call.ram, r[18].uw[0]));
            w.edUseItemRecord = r[2].uw[0];
            r[18].ud[0] = sx(r[18].uw[0] + 0x8);
            r[16] = {};
            goto L18be60;
            for (;;)
            {
            L18be40:
                r[4] = r[18];
                r[18].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x18be50)) // GetStackInt
                    return;
            L18be50:
                r[3].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
                DC_ELEMENT(GotoUseItemScriptFrame, items, call.ram, r[3].uw[0] + 0x40) = r[2].uw[0];
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            L18be60:
                r[2].ud[0] = sd(r[16].ud[0]) < sd(sx(r[17].uw[0] - 0x1)) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18be40))
                    return;
            }
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx((r[16].uw[0] << 2) + call.sp());
            DC_ELEMENT(GotoUseItemScriptFrame, items, call.ram, r[2].uw[0] + 0x40) = r[3].uw[0];
            if (call.callGuest(8, 0x172bd0, 0x18be88)) // EdUseItemInit
                return;
        L18be88:
            r[4].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x172c00, 0x18be94)) // EdSetUseItem
                return;
        L18be94:
            w.edScriptMenu = 5;
            r[2].ud[0] = 1;
        }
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
        r[3].ud[0] = sx(DC_FIELD(ScriptStackData, type, call.ram, r[4].uw[0]));
        r[2].ud[0] = 3;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            w.edUseItemRecord = DC_FIELD(ScriptStackData, value, call.ram, r[4].uw[0]);
            r[2].ud[0] = 0x270000;
            r[6].ud[0] = 0x269ae0;
            r[5].ud[0] = sx(call.sp() + 0x10);
            r[4].ud[0] = 4;
            for (;;)
            {
            L18c1fc:
                lq(call.ram, r[6].uw[0], &r[3]);
                lq(call.ram, (r[6].uw[0] + 0x10), &r[2]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x20);
                r[4].ud[0] = sx(r[4].uw[0] - 0x1);
                sq(call.ram, r[5].uw[0], &r[3]);
                sq(call.ram, (r[5].uw[0] + 0x10), &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x20);
                if (sd(r[4].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x18c1fc))
                    return;
            }
            if (call.callGuest(8, 0x172bd0, 0x18c228)) // EdUseItemInit
                return;
        L18c228:
            r[4].ud[0] = sx(call.sp() + 0x10);
            if (call.callGuest(8, 0x172c00, 0x18c234)) // EdSetUseItem
                return;
        L18c234:
            w.edScriptMenu = 9;
            r[2].ud[0] = 1;
        }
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
        w.edScriptMenu = 6;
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
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(edEventInfo(call.ram).camera);
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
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
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40);
            f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x44);
            f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x48);
            if (call.callGuest(8, 0x1242d0, 0x191ae0)) // CCamera::SetNextPos
                return;
        L191ae0:
            r[4] = r[16];
            r[5] = {};
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50);
            f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x54);
            f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x58);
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
            r[25].ud[0] = sx(DC_MEMBER(CCameraVtbl, step, call.ram, DC_FIELD(CCamera, vtable, call.ram, r[16].uw[0]) + 0x8));
            if (call.callGuest(8, r[25].uw[0], 0x191b60))
                return;
        L191b60:
            r[2].ud[0] = 1;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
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
        r[16].ud[0] = sx(edEventInfo(call.ram).camera);
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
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
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30);
            f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34);
            f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38);
            if (call.callGuest(8, 0x1242d0, 0x191bec)) // CCamera::SetNextPos
                return;
        L191bec:
            r[2].ud[0] = 1;
        }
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
        r[16].ud[0] = sx(edEventInfo(call.ram).camera);
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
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
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30);
            f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34);
            f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38);
            if (call.callGuest(8, 0x124380, 0x191cfc)) // CCamera::SetNextRef
                return;
        L191cfc:
            r[2].ud[0] = 1;
        }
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
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(edEventInfo(call.ram).camera);
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(DC_FIELD(ScriptStackData, type, call.ram, r[17].uw[0]));
            if (r[2].ud[0] != 0)
                goto L191ea4;
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x191e4c)) // GetStackInt
                return;
        L191e4c:
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(edEventInfo(call.ram).player);
                w.edFollowChara = r[2].uw[0];
            }
            else
            {
                r[4] = r[2];
                if (call.callGuest(8, 0x18b1c0, 0x191e78)) // GetNPC
                    return;
            L191e78:
                w.edFollowChara = r[2].uw[0];
            }
            r[4].ud[0] = sx(w.edFollowChara);
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x60);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0xa0));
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
            }
        L191eb8:
            r[3] = {};
            goto L191ee4;
            for (;;)
            {
            L191ec4:
                r[4] = r[17];
                r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a3a0, 0x191ed4)) // GetStackFloat
                    return;
            L191ed4:
                r[2].ud[0] = sx((r[3].uw[0] << 2) + call.sp());
                DC_ELEMENT(SetFollowCameraFrame, args, call.ram, r[2].uw[0] + 0x40) = f[0];
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L191ee4:
                r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x191ec4))
                    return;
            }
            f[0] = DC_MEMBER(SetFollowCameraFrame, args[2], call.ram, call.sp() + 0x48);
            r[17].ud[0] = sx(call.sp() + 0x74);
            DC_MEMBER(SetFollowCameraFrame, rot.y, call.ram, r[17].uw[0]) = f[0];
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
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60);
            f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64);
            f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68);
            if (call.callGuest(8, 0x124ae0, 0x191f30)) // CCameraFollow::SetFollow
                return;
        L191f30:
            r[4] = r[16];
            f[12] = DC_MEMBER(SetFollowCameraFrame, args[0], call.ram, call.sp() + 0x40);
            if (call.callGuest(8, 0x124bb0, 0x191f40)) // CCamera::SetHeight
                return;
        L191f40:
            r[4] = r[16];
            f[12] = DC_MEMBER(SetFollowCameraFrame, args[1], call.ram, call.sp() + 0x44);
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
            f[20] = DC_MEMBER(SetFollowCameraFrame, args[3], call.ram, call.sp() + 0x4c);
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
            r[25].ud[0] = sx(DC_MEMBER(CCameraVtbl, step, call.ram, DC_FIELD(CCamera, vtable, call.ram, r[16].uw[0]) + 0x8));
            if (call.callGuest(8, r[25].uw[0], 0x191fb8))
                return;
        L191fb8:
            r[4] = r[16];
            if (call.callGuest(8, 0x124b00, 0x191fc4)) // CCamera::FollowOn
                return;
        L191fc4:
            r[2].ud[0] = 1;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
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
        r[16].ud[0] = sx(edEventInfo(call.ram).camera);
        if (r[16].ud[0] == 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[4].ud[0] = sx(w.edFollowChara);
            if (r[4].ud[0] != 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x20);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0xa0));
                if (call.callGuest(8, r[25].uw[0], 0x192188))
                    return;
            L192188:
                r[2].ud[0] = sx(w.edFollowChara);
                f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7eb0), DC_FIELD(CCharacter, shopTalkScale, call.ram, r[2].uw[0]));
                f[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24);
                f[13] = bozo::fadd(call.ctx, f[0], f[1]);
                r[4] = r[16];
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x20);
                f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x28);
                if (call.callGuest(8, 0x124ae0, 0x1921b4)) // CCameraFollow::SetFollow
                    return;
            }
        L1921b4:
            r[2].ud[0] = 1;
        }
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
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(LoadItemFileScriptFrame, mdsPath[0], call.ram, call.sp() + 0x20)));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_MEMBER(LoadItemFileScriptFrame, imgPath[0], call.ram, call.sp() + 0xa0)));
            if (r[2].ud[0] != 0)
                goto L18da9c;
        }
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
        r[2].ud[0] = sx((static_cast<uint32_t>(static_cast<int32_t>(DC_MEMBER(FileSize, size, call.ram, call.sp() + 0x12c)) >> 6) + 0x1) << 6);
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 4) << 4);
        r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0x12c);
        if (call.callGuest(8, 0x13eab0, 0x18daec)) // LoadFileBG
            return;
    L18daec:
        r[2].ud[0] = 1;
    L18daf0:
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
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2] = {};
                goto L190ff4;
            }
            r[4] = r[2];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18a930, 0x190fb8)) // get_obj_pos
                return;
        L190fb8:
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30);
            if (call.callGuest(8, 0x18a400, 0x190fcc)) // SetStack
                return;
        L190fcc:
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34);
            if (call.callGuest(8, 0x18a400, 0x190fe0)) // SetStack
                return;
        L190fe0:
            r[4] = r[17];
            f[12] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38);
            if (call.callGuest(8, 0x18a400, 0x190ff0)) // SetStack
                return;
        L190ff0:
            r[2].ud[0] = 1;
        }
    L190ff4:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x190f50, 0x190f70, 0x190f7c, 0x190fb8, 0x190fcc, 0x190fe0, 0x190ff0);

    // _INITIALIZE(RS_STACKDATA *, int): it calls EdInitEventParam.
    DC_ROUTINE(0x18bd70, "_INITIALIZE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18bd80: goto L18bd80;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x197220, 0x18bd80)) // EdInitEventParam
            return;
    L18bd80:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18bd70, 0x18bd80);

    // _EXIT_CODE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x18bda0, "_EXIT_CODE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18bdb0: goto L18bdb0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18bdb0)) // GetStackInt
            return;
    L18bdb0:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).exitCode = r[2].uw[0];
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18bda0, 0x18bdb0);

    // _DRAW_EXCLAMATION_MARK(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x18bdd0, "_DRAW_EXCLAMATION_MARK__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).exclamationMark = r[2].uw[0];
        return;
    }

    // _GOTO_OUTSIDE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x18bf70, "_GOTO_OUTSIDE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18bf80: goto L18bf80;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18bf80)) // GetStackInt
            return;
    L18bf80:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).outsideNo = r[2].uw[0];
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).result = 7;
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18bf70, 0x18bf80);

    // _FINISH(RS_STACKDATA *, int): it calls EdEventAllClear.
    DC_ROUTINE(0x18bfb0, "_FINISH__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18bfc0: goto L18bfc0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x197810, 0x18bfc0)) // EdEventAllClear
            return;
    L18bfc0:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18bfb0, 0x18bfc0);

    // _MAP_JUMP(RS_STACKDATA *, int): it calls GetStackInt, MapJump.
    DC_ROUTINE(0x18bfe0, "_MAP_JUMP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18c004: goto L18c004;
        case 0x18c024: goto L18c024;
        case 0x18c034: goto L18c034;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18c004)) // GetStackInt
            return;
    L18c004:
        r[16].ud[0] = sx(r[2].uw[0] - 0x1);
        r[2].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[4] = r[18];
            if (call.callGuest(8, 0x18a350, 0x18c024)) // GetStackInt
                return;
        }
    L18c024:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x141d30, 0x18c034)) // MapJump
            return;
    L18c034:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).result = 8;
        r[2].ud[0] = 1;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18bfe0, 0x18c004, 0x18c024, 0x18c034);

    // _SET_DUNGEON_FLOOR(RS_STACKDATA *, int): it calls GetStackInt, BtSetMapJumpFloor.
    DC_ROUTINE(0x18c090, "_SET_DUNGEON_FLOOR__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18c0a0: goto L18c0a0;
        case 0x18c0ac: goto L18c0ac;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18c0a0)) // GetStackInt
            return;
    L18c0a0:
        r[4] = r[2];
        if (call.callGuest(8, 0x1bb920, 0x18c0ac)) // BtSetMapJumpFloor
            return;
    L18c0ac:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18c090, 0x18c0a0, 0x18c0ac);

    // _FADEOUT_TO_EVENT(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x18c0f0, "_FADEOUT_TO_EVENT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18c100: goto L18c100;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18c100)) // GetStackInt
            return;
    L18c100:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).fadeoutEvent = r[2].uw[0];
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18c0f0, 0x18c100);

    // _MAP_JUMP_BGM_STOP(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x18c120, "_MAP_JUMP_BGM_STOP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18c130: goto L18c130;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18c130)) // GetStackInt
            return;
    L18c130:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).mapJumpBgmStop = r[2].uw[0];
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18c120, 0x18c130);

    // _MAP_JUMP_BGM_PLAY(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x18c150, "_MAP_JUMP_BGM_PLAY__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18c160: goto L18c160;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18c160)) // GetStackInt
            return;
    L18c160:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).mapJumpBgmPlay = r[2].uw[0];
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18c150, 0x18c160);

    // _SET_CURRENT_DIR(RS_STACKDATA *, int): it calls GetStackString, strcpy.
    DC_ROUTINE(0x18c250, "_SET_CURRENT_DIR__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18c260: goto L18c260;
        case 0x18c288: goto L18c288;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a3d0, 0x18c260)) // GetStackString
            return;
    L18c260:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = 0x1d40000;
            r[4].ud[0] = 0x1d3eea0;
            r[5] = r[2];
            if (call.callGuest(8, 0x105568, 0x18c288)) // strcpy
                return;
        L18c288:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18c250, 0x18c260, 0x18c288);

    // _LOAD_IN_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, GetVillagerInfo, GetStackString,
    // EdLoadVillager, memcpy, GetPosition, GetStackFloat and others.
    DC_ROUTINE(0x18cd60, "_LOAD_IN_VILLAGER__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18cd8c: goto L18cd8c;
        case 0x18cd9c: goto L18cd9c;
        case 0x18cdc4: goto L18cdc4;
        case 0x18cdd0: goto L18cdd0;
        case 0x18cde4: goto L18cde4;
        case 0x18ce18: goto L18ce18;
        case 0x18ce5c: goto L18ce5c;
        case 0x18cec8: goto L18cec8;
        case 0x18ced8: goto L18ced8;
        case 0x18cef4: goto L18cef4;
        case 0x18cf0c: goto L18cf0c;
        case 0x18cf24: goto L18cf24;
        default: break;
        }
        call.open(0x80, saves);
        r[19] = r[5];
        r[20].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18cd8c)) // GetStackInt
            return;
    L18cd8c:
        r[16] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x18b1c0, 0x18cd9c)) // GetNPC
            return;
    L18cd9c:
        r[17] = r[2];
        if (r[17].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[20];
            r[20].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18cdc4)) // GetStackInt
                return;
        L18cdc4:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b320, 0x18cdd0)) // GetVillagerInfo
                return;
        L18cdd0:
            r[18] = r[2];
            r[4] = r[20];
            r[20].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3d0, 0x18cde4)) // GetStackString
                return;
        L18cde4:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L18cf38;
            }
            r[3].ud[0] = sx(r[16].uw[0] + 0x36);
            DC_FIELD(CNPCharacter, textureGroup, call.ram, r[17].uw[0]) = r[3].uw[0];
            r[4] = r[2];
            r[5] = r[17];
            r[2].ud[0] = 0x1d20000;
            r[6].ud[0] = 0x1d1b360;
            if (call.callGuest(8, 0x186290, 0x18ce18)) // EdLoadVillager
                return;
        L18ce18:
            if (r[18].ud[0] == 0)
            {
                r[2].ud[0] = sx(0xffffffff);
                DC_FIELD(CNPCharacter, partsNo, call.ram, r[17].uw[0]) = r[2].uw[0];
                DC_FIELD(CNPCharacter, talkInfo, call.ram, r[17].uw[0]) = r[2].uw[0];
            }
            else
            {
                r[3].ud[0] = sx(((r[16].uw[0] << 3) + r[16].uw[0]) << 4);
                r[2].ud[0] = 0x1d30000;
                r[2].ud[0] = 0x1d329d0;
                r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[5] = r[18];
                r[6].ud[0] = 0x90;
                if (call.callGuest(8, 0x1033b0, 0x18ce5c)) // memcpy
                    return;
            L18ce5c:
                DC_FIELD(CNPCharacter, partsNo, call.ram, r[17].uw[0]) = word(call, r[18].uw[0] + 0x48);
                r[2].ud[0] = sx(word(call, r[18].uw[0] + 0x44));
                DC_FIELD(CNPCharacter, talkInfo, call.ram, r[17].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = 1;
            DC_FIELD(CNPCharacter, shown, call.ram, r[17].uw[0]) = r[2].uw[0];
            DC_FIELD(CNPCharacter, on, call.ram, r[17].uw[0]) = r[2].uw[0];
            DC_FIELD(CNPCharacter, homeReady, call.ram, r[17].uw[0]) = r[2].uw[0];
            DC_FIELD(CNPCharacter, talkVariants, call.ram, r[17].uw[0]) = r[2].uw[0];
            DC_FIELD(CNPCharacter, fade, call.ram, r[17].uw[0]) = 0x43000000;
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x269b60;
            r[5].ud[0] = sx(call.sp() + 0x60);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[5].uw[0], &r[2]);
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x269b70;
            r[3].ud[0] = sx(call.sp() + 0x70);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[1].ud[0] = sd(r[19].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[20];
                if (call.callGuest(8, 0x18b5f0, 0x18cec8)) // GetPosition
                    return;
            L18cec8:
                r[20].ud[0] = sx(r[20].uw[0] + 0x18);
                r[4] = r[20];
                if (call.callGuest(8, 0x18a3a0, 0x18ced8)) // GetStackFloat
                    return;
            L18ced8:
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x74) = f[0];
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78) = 0;
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70) = 0;
                r[4].ud[0] = sx(call.sp() + 0x70);
                r[5] = r[4];
                if (call.callGuest(8, 0x18b4d0, 0x18cef4)) // GetWorldRot
                    return;
            }
        L18cef4:
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[17].uw[0]) + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x18cf0c))
                return;
        L18cf0c:
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x70);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[17].uw[0]) + 0x34));
            if (call.callGuest(8, r[25].uw[0], 0x18cf24))
                return;
        L18cf24:
            DC_FIELD(CNPCharacter, motionNo, call.ram, r[17].uw[0]) = 0;
            DC_FIELD(CNPCharacter, motionFlags, call.ram, r[17].uw[0]) = 0;
            r[2].ud[0] = 0xffffffffbf800000ull;
            DC_FIELD(CNPCharacter, motionOverride, call.ram, r[17].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
    L18cf38:
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x18cd60, 0x18cd8c, 0x18cd9c, 0x18cdc4, 0x18cdd0, 0x18cde4, 0x18ce18, 0x18ce5c, 0x18cec8, 0x18ced8,
               0x18cef4, 0x18cf0c, 0x18cf24);

    // _LOAD_OUT_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, GetVillagerInfo, GetStackString,
    // EdLoadVillager, GetPosition, GetStackFloat, GetWorldRot.
    DC_ROUTINE(0x18cf60, "_LOAD_OUT_VILLAGER__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18cf8c: goto L18cf8c;
        case 0x18cf9c: goto L18cf9c;
        case 0x18cfc4: goto L18cfc4;
        case 0x18cfd0: goto L18cfd0;
        case 0x18cfe4: goto L18cfe4;
        case 0x18d018: goto L18d018;
        case 0x18d08c: goto L18d08c;
        case 0x18d09c: goto L18d09c;
        case 0x18d0b8: goto L18d0b8;
        case 0x18d0d0: goto L18d0d0;
        case 0x18d0e8: goto L18d0e8;
        default: break;
        }
        call.open(0x80, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18cf8c)) // GetStackInt
            return;
    L18cf8c:
        r[20] = r[2];
        r[4] = r[20];
        if (call.callGuest(8, 0x18b1c0, 0x18cf9c)) // GetNPC
            return;
    L18cf9c:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18cfc4)) // GetStackInt
                return;
        L18cfc4:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b320, 0x18cfd0)) // GetVillagerInfo
                return;
        L18cfd0:
            r[17] = r[2];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3d0, 0x18cfe4)) // GetStackString
                return;
        L18cfe4:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L18d0fc;
            }
            r[3].ud[0] = sx(r[20].uw[0] + 0x36);
            DC_FIELD(CNPCharacter, textureGroup, call.ram, r[16].uw[0]) = r[3].uw[0];
            r[4] = r[2];
            r[5] = r[16];
            r[2].ud[0] = 0x1d20000;
            r[6].ud[0] = 0x1d1b360;
            if (call.callGuest(8, 0x186290, 0x18d018)) // EdLoadVillager
                return;
        L18d018:
            r[2].ud[0] = sx(0xffffffff);
            DC_FIELD(CNPCharacter, partsNo, call.ram, r[16].uw[0]) = r[2].uw[0];
            DC_FIELD(CNPCharacter, talkInfo, call.ram, r[16].uw[0]) = r[2].uw[0];
            if (r[17].ud[0] != 0)
            {
                word(call, r[17].uw[0] + 0x44) = r[2].uw[0];
            }
            r[2].ud[0] = 1;
            DC_FIELD(CNPCharacter, shown, call.ram, r[16].uw[0]) = r[2].uw[0];
            DC_FIELD(CNPCharacter, on, call.ram, r[16].uw[0]) = r[2].uw[0];
            DC_FIELD(CNPCharacter, homeReady, call.ram, r[16].uw[0]) = r[2].uw[0];
            DC_FIELD(CNPCharacter, talkVariants, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(CNPCharacter, fade, call.ram, r[16].uw[0]) = 0x43000000;
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x269b80;
            r[5].ud[0] = sx(call.sp() + 0x60);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[5].uw[0], &r[2]);
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x269b90;
            r[3].ud[0] = sx(call.sp() + 0x70);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[1].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[19];
                if (call.callGuest(8, 0x18b5f0, 0x18d08c)) // GetPosition
                    return;
            L18d08c:
                r[19].ud[0] = sx(r[19].uw[0] + 0x18);
                r[4] = r[19];
                if (call.callGuest(8, 0x18a3a0, 0x18d09c)) // GetStackFloat
                    return;
            L18d09c:
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x74) = f[0];
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78) = 0;
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70) = 0;
                r[4].ud[0] = sx(call.sp() + 0x70);
                r[5] = r[4];
                if (call.callGuest(8, 0x18b4d0, 0x18d0b8)) // GetWorldRot
                    return;
            }
        L18d0b8:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[16].uw[0]) + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x18d0d0))
                return;
        L18d0d0:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x70);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[16].uw[0]) + 0x34));
            if (call.callGuest(8, r[25].uw[0], 0x18d0e8))
                return;
        L18d0e8:
            DC_FIELD(CNPCharacter, motionNo, call.ram, r[16].uw[0]) = 0;
            DC_FIELD(CNPCharacter, motionFlags, call.ram, r[16].uw[0]) = 0;
            r[2].ud[0] = 0xffffffffbf800000ull;
            DC_FIELD(CNPCharacter, motionOverride, call.ram, r[16].uw[0]) = r[2].uw[0];
            r[2].ud[0] = 1;
        }
    L18d0fc:
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x18cf60, 0x18cf8c, 0x18cf9c, 0x18cfc4, 0x18cfd0, 0x18cfe4, 0x18d018, 0x18d08c, 0x18d09c, 0x18d0b8,
               0x18d0d0, 0x18d0e8);

    // _LOAD_VILLAGER(RS_STACKDATA *, int): it calls EdSelectVillager, EdInitVilager, EdInitVilagerPosition.
    DC_ROUTINE(0x18d120, "_LOAD_VILLAGER__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18d14c: goto L18d14c;
        case 0x18d168: goto L18d168;
        case 0x18d18c: goto L18d18c;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1d20000;
        edVillagerBuffer(call.ram).used = 0;
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d329d0;
        r[1].ud[0] = 0x1d40000;
        f[12] = edEventInfo(call.ram).nowTime;
        r[5].ud[0] = sx(world().editMapList);
        if (call.callGuest(8, 0x1857e0, 0x18d14c)) // EdSelectVillager
            return;
    L18d14c:
        r[2].ud[0] = 0x1d30000;
        r[4].ud[0] = 0x1d329d0;
        r[1].ud[0] = 0x1d40000;
        r[5].ud[0] = sx(edEventInfo(call.ram).ground);
        r[6] = {};
        if (call.callGuest(8, 0x185f40, 0x18d168)) // EdInitVilager
            return;
    L18d168:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d25b90;
        r[2].ud[0] = 0x1d30000;
        r[5].ud[0] = 0x1d329d0;
        r[1].ud[0] = 0x1d40000;
        r[6].ud[0] = sx(edEventInfo(call.ram).ground);
        r[7] = {};
        if (call.callGuest(8, 0x186510, 0x18d18c)) // EdInitVilagerPosition
            return;
    L18d18c:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18d120, 0x18d14c, 0x18d168, 0x18d18c);

    // _CHECK_IN_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, EdCheckVillagerIn, SetStack.
    DC_ROUTINE(0x18d1a0, "_CHECK_IN_VILLAGER__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18d1b8: goto L18d1b8;
        case 0x18d1dc: goto L18d1dc;
        case 0x18d1ec: goto L18d1ec;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18d1b8)) // GetStackInt
            return;
    L18d1b8:
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(edEventInfo(call.ram).villagerInfo);
        r[5].ud[0] = sx(r[3].uw[0] + (((r[2].uw[0] << 3) + r[2].uw[0]) << 4));
        r[4] = r[2];
        if (call.callGuest(8, 0x185af0, 0x18d1dc)) // EdCheckVillagerIn
            return;
    L18d1dc:
        r[5] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x18a3e0, 0x18d1ec)) // SetStack
            return;
    L18d1ec:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18d1a0, 0x18d1b8, 0x18d1dc, 0x18d1ec);

    // _APPEAR_VILLAGER_ON(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearOn.
    DC_ROUTINE(0x18d210, "_APPEAR_VILLAGER_ON__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18d220: goto L18d220;
        case 0x18d230: goto L18d230;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18d220)) // GetStackInt
            return;
    L18d220:
        r[4] = r[2];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x1856b0, 0x18d230)) // EdVillagerAppearOn
            return;
    L18d230:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18d210, 0x18d220, 0x18d230);

    // _APPEAR_VILLAGER_OFF(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearOff.
    DC_ROUTINE(0x18d250, "_APPEAR_VILLAGER_OFF__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18d260: goto L18d260;
        case 0x18d270: goto L18d270;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18d260)) // GetStackInt
            return;
    L18d260:
        r[4] = r[2];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x185640, 0x18d270)) // EdVillagerAppearOff
            return;
    L18d270:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18d250, 0x18d260, 0x18d270);

    // _APPEAR_VILLAGER_OUT(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearOut.
    DC_ROUTINE(0x18d290, "_APPEAR_VILLAGER_OUT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18d2a0: goto L18d2a0;
        case 0x18d2b0: goto L18d2b0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18d2a0)) // GetStackInt
            return;
    L18d2a0:
        r[4] = r[2];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x185560, 0x18d2b0)) // EdVillagerAppearOut
            return;
    L18d2b0:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18d290, 0x18d2a0, 0x18d2b0);

    // _APPEAR_VILLAGER_IN(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearIn.
    DC_ROUTINE(0x18d2d0, "_APPEAR_VILLAGER_IN__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18d2e0: goto L18d2e0;
        case 0x18d2f0: goto L18d2f0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18d2e0)) // GetStackInt
            return;
    L18d2e0:
        r[4] = r[2];
        r[5].ud[0] = 1;
        if (call.callGuest(8, 0x1855d0, 0x18d2f0)) // EdVillagerAppearIn
            return;
    L18d2f0:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18d2d0, 0x18d2e0, 0x18d2f0);

    // _APPEAR_VILLAGER_MOVE(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearMove.
    DC_ROUTINE(0x18d310, "_APPEAR_VILLAGER_MOVE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18d32c: goto L18d32c;
        case 0x18d33c: goto L18d33c;
        case 0x18d350: goto L18d350;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18d32c)) // GetStackInt
            return;
    L18d32c:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x18d33c)) // GetStackInt
            return;
    L18d33c:
        r[4] = r[16];
        r[5] = r[2];
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x185720, 0x18d350)) // EdVillagerAppearMove
            return;
    L18d350:
        r[2].ud[0] = 1;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18d310, 0x18d32c, 0x18d33c, 0x18d350);

    // _DELETE_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, CTextureManager::DeleteTextureBlock.
    DC_ROUTINE(0x18d370, "_DELETE_CHARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18d388: goto L18d388;
        case 0x18d398: goto L18d398;
        case 0x18d3c4: goto L18d3c4;
        case 0x18d3d8: goto L18d3d8;
        default: break;
        }
        call.open(0x30, saves);
        if (call.callGuest(8, 0x18a350, 0x18d388)) // GetStackInt
            return;
    L18d388:
        r[16] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x18b1c0, 0x18d398)) // GetNPC
            return;
    L18d398:
        r[17] = r[2];
        if (r[17].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = sx(DC_FIELD(CNPCharacter, textureGroup, call.ram, r[17].uw[0]));
            if (call.callGuest(8, 0x133700, 0x18d3c4)) // CTextureManager::DeleteTextureBlock
                return;
        L18d3c4:
            r[4] = r[17];
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[17].uw[0]) + 0xc4));
            if (call.callGuest(8, r[25].uw[0], 0x18d3d8))
                return;
        L18d3d8:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(0x1d3d284u + r[3].uw[0]);
            DC_ELEMENT(EdEventInfo, npcDrawOf, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(0x1d3d2c4u + r[3].uw[0]);
            DC_ELEMENT(EdEventInfo, npcDrawShadowOf, call.ram, r[2].uw[0]) = 0;
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18d370, 0x18d388, 0x18d398, 0x18d3c4, 0x18d3d8);

    // _INIT_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetNPC.
    DC_ROUTINE(0x18d420, "_INIT_CHARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18d458: goto L18d458;
        case 0x18d464: goto L18d464;
        case 0x18d480: goto L18d480;
        case 0x18d448: goto L18d448;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = {};
        goto L18d484;
        for (;;)
        {
        L18d448:
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18d458)) // GetStackInt
                return;
        L18d458:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b1c0, 0x18d464)) // GetNPC
                return;
        L18d464:
            if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, initialize, call.ram, DC_FIELD(CNPCharacter, vtable, call.ram, r[2].uw[0]) + 0xc4));
                if (call.callGuest(8, r[25].uw[0], 0x18d480))
                    return;
            }
        L18d480:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L18d484:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x18d448))
                return;
        }
        r[2].ud[0] = 1;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18d420, 0x18d458, 0x18d464, 0x18d480, 0x18d448);

    // _CLEAR_EVENT_BUFF(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x18d4f0, "_CLEAR_EVENT_BUFF__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1d20000;
        r[4].ud[0] = sx(edVillagerBuffer(call.ram).used);
        r[1].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(edVillagerBuffer(call.ram).base + (r[4].uw[0] << 4));
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edVillagerBuffer(call.ram).size - r[4].uw[0]);
        r[1].ud[0] = 0x1d20000;
        edEventBuffer(call.ram).base = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        edEventBuffer(call.ram).size = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        edEventBuffer(call.ram).used = 0;
        r[2].ud[0] = 1;
        return;
    }

    // _CLEAR_EVENT_EXBUFF(RS_STACKDATA *, int): a leaf (no calls).
    DC_ROUTINE(0x18d540, "_CLEAR_EVENT_EXBUFF__FP12RS_STACKDATAi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1d20000;
        r[4].ud[0] = sx(edEventBuffer(call.ram).used);
        r[1].ud[0] = 0x1d20000;
        r[3].ud[0] = sx(edEventBuffer(call.ram).base + (r[4].uw[0] << 4));
        r[1].ud[0] = 0x1d20000;
        r[2].ud[0] = sx(edEventBuffer(call.ram).size - r[4].uw[0]);
        r[1].ud[0] = 0x1d20000;
        edEventExBuffer(call.ram).base = r[3].uw[0];
        r[1].ud[0] = 0x1d20000;
        edEventExBuffer(call.ram).size = r[2].uw[0];
        r[1].ud[0] = 0x1d20000;
        edEventExBuffer(call.ram).used = 0;
        r[2].ud[0] = 1;
        return;
    }

    // _LOAD_SCENE(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetStackString, get_pack_file, get_buffer,
    // GetStackFloat.
    DC_ROUTINE(0x18d590, "_LOAD_SCENE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18d5b4: goto L18d5b4;
        case 0x18d5c0: goto L18d5c0;
        case 0x18d5e8: goto L18d5e8;
        case 0x18d608: goto L18d608;
        case 0x18d628: goto L18d628;
        case 0x18d634: goto L18d634;
        case 0x18d64c: goto L18d64c;
        case 0x18d670: goto L18d670;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18d5b4)) // GetStackInt
            return;
    L18d5b4:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b1b0, 0x18d5c0)) // GetScene
            return;
    L18d5c0:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3d0, 0x18d5e8)) // GetStackString
                return;
        L18d5e8:
            r[6] = r[2];
            if (r[6].ud[0] == 0)
            {
                r[2] = {};
                goto L18d678;
            }
            if (call.callGuest(8, 0x18c2a0, 0x18d608)) // get_pack_file
                return;
        L18d608:
            r[5] = r[2];
            if (r[5].ud[0] == 0)
            {
                r[2] = {};
                goto L18d678;
            }
            if (call.callGuest(8, 0x18c2c0, 0x18d628)) // get_buffer
                return;
        L18d628:
            r[7] = r[2];
            if (call.callGuest(8, 0x18c2c0, 0x18d634)) // get_buffer
                return;
        L18d634:
            r[4] = r[16];
            r[8] = r[2];
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, loadPackData, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0xb4));
            if (call.callGuest(8, r[25].uw[0], 0x18d64c))
                return;
        L18d64c:
            r[2].ud[0] = 0x1d50000;
            DC_FIELD(CCharacter, motionCamera, call.ram, r[16].uw[0]) = 0x1d4a170;
            r[2].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[18];
                if (call.callGuest(8, 0x18a3a0, 0x18d670)) // GetStackFloat
                    return;
            L18d670:
                DC_FIELD(CCharacter, motionOverride, call.ram, r[16].uw[0]) = f[0];
            }
            r[2].ud[0] = 1;
        }
    L18d678:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18d590, 0x18d5b4, 0x18d5c0, 0x18d5e8, 0x18d608, 0x18d628, 0x18d634, 0x18d64c, 0x18d670);

    // _SYNC_SCENE_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetStackString, GetNPC,
    // CFrame::SearchFrame, CFrame::SetReference.
    DC_ROUTINE(0x18d6a0, "_SYNC_SCENE_CHARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18d6c0: goto L18d6c0;
        case 0x18d6cc: goto L18d6cc;
        case 0x18d6f4: goto L18d6f4;
        case 0x18d704: goto L18d704;
        case 0x18d720: goto L18d720;
        case 0x18d75c: goto L18d75c;
        case 0x18d798: goto L18d798;
        case 0x18d7b0: goto L18d7b0;
        default: break;
        }
        call.open(0x40, saves);
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18d6c0)) // GetStackInt
            return;
    L18d6c0:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b1b0, 0x18d6cc)) // GetScene
            return;
    L18d6cc:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3d0, 0x18d6f4)) // GetStackString
                return;
        L18d6f4:
            r[17] = r[2];
            r[4] = r[18];
            if (call.callGuest(8, 0x18a350, 0x18d704)) // GetStackInt
                return;
        L18d704:
            r[1].ud[0] = 0x1d40000;
            r[18].ud[0] = sx(edEventInfo(call.ram).player);
            if (sd(r[2].ud[0]) >= 0)
            {
                r[4] = r[2];
                if (call.callGuest(8, 0x18b1c0, 0x18d720)) // GetNPC
                    return;
            L18d720:
                r[18] = r[2];
            }
            if (r[18].ud[0] == 0)
            {
                r[2] = {};
                goto L18d7b4;
            }
            r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]));
            if (r[4].ud[0] == 0)
            {
                r[2] = {};
                goto L18d7b4;
            }
            r[5] = r[17];
            if (call.callGuest(8, 0x128700, 0x18d75c)) // CFrame::SearchFrame
                return;
        L18d75c:
            r[16] = r[2];
            if (r[16].ud[0] == 0)
            {
                r[2] = {};
                goto L18d7b4;
            }
            r[4].ud[0] = sx(word(call, r[18].uw[0] + 0xbc));
            if (r[4].ud[0] == 0)
            {
                r[2] = {};
                goto L18d7b4;
            }
            r[5] = r[16];
            if (call.callGuest(8, 0x128180, 0x18d798)) // C::SetReference
                return;
        L18d798:
            r[4].ud[0] = sx(word(call, r[18].uw[0] + 0xc0));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[16];
                if (call.callGuest(8, 0x128180, 0x18d7b0)) // C::SetReference
                    return;
            }
        L18d7b0:
            r[2].ud[0] = 1;
        }
    L18d7b4:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18d6a0, 0x18d6c0, 0x18d6cc, 0x18d6f4, 0x18d704, 0x18d720, 0x18d75c, 0x18d798, 0x18d7b0);

    // _SYNC_SCENE_CAMERA(RS_STACKDATA *, int): it calls GetStackInt, GetScene, CCameraFollow::FollowOff.
    DC_ROUTINE(0x18d7d0, "_SYNC_SCENE_CAMERA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18d7e4: goto L18d7e4;
        case 0x18d7f0: goto L18d7f0;
        case 0x18d820: goto L18d820;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x18a350, 0x18d7e4)) // GetStackInt
            return;
    L18d7e4:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b1b0, 0x18d7f0)) // GetScene
            return;
    L18d7f0:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).camera);
            if (r[4].ud[0] != 0)
            {
                if (call.callGuest(8, 0x124b10, 0x18d820)) // CCamera::FollowOff
                    return;
            L18d820:
                r[1].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(edEventInfo(call.ram).camera);
                DC_FIELD(CCharacter, motionCamera, call.ram, r[16].uw[0]) = r[2].uw[0];
            }
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18d7d0, 0x18d7e4, 0x18d7f0, 0x18d820);

    // _RELEASE_SCENE_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, CFrame::DeleteReference.
    DC_ROUTINE(0x18d850, "_RELEASE_SCENE_CHARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18d864: goto L18d864;
        case 0x18d880: goto L18d880;
        case 0x18d8ac: goto L18d8ac;
        case 0x18d8c0: goto L18d8c0;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x18a350, 0x18d864)) // GetStackInt
            return;
    L18d864:
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(edEventInfo(call.ram).player);
        if (sd(r[2].ud[0]) >= 0)
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x18b1c0, 0x18d880)) // GetNPC
                return;
        L18d880:
            r[16] = r[2];
        }
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xbc));
            if (r[4].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1281a0, 0x18d8ac)) // C::DeleteReference
                    return;
            }
        L18d8ac:
            r[4].ud[0] = sx(word(call, r[16].uw[0] + 0xc0));
            if (r[4].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1281a0, 0x18d8c0)) // C::DeleteReference
                    return;
            }
        L18d8c0:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18d850, 0x18d864, 0x18d880, 0x18d8ac, 0x18d8c0);

    // _RELEASE_SCENE_CAMERA(RS_STACKDATA *, int): it calls GetStackInt, GetScene.
    DC_ROUTINE(0x18d8e0, "_RELEASE_SCENE_CAMERA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18d8f0: goto L18d8f0;
        case 0x18d8fc: goto L18d8fc;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18d8f0)) // GetStackInt
            return;
    L18d8f0:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b1b0, 0x18d8fc)) // GetScene
            return;
    L18d8fc:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[3].ud[0] = 0x1d50000;
            r[3].ud[0] = 0x1d4a170;
            DC_FIELD(CCharacter, motionCamera, call.ram, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18d8e0, 0x18d8f0, 0x18d8fc);

    // _SET_SCENE_POS(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetPosition.
    DC_ROUTINE(0x18d930, "_SET_SCENE_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18d94c: goto L18d94c;
        case 0x18d958: goto L18d958;
        case 0x18d980: goto L18d980;
        case 0x18d998: goto L18d998;
        default: break;
        }
        call.open(0x40, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18d94c)) // GetStackInt
            return;
    L18d94c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b1b0, 0x18d958)) // GetScene
            return;
    L18d958:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18b5f0, 0x18d980)) // GetPosition
                return;
        L18d980:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x18d998))
                return;
        L18d998:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18d930, 0x18d94c, 0x18d958, 0x18d980, 0x18d998);

    // _SET_SCENE_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetRotation.
    DC_ROUTINE(0x18d9c0, "_SET_SCENE_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18d9dc: goto L18d9dc;
        case 0x18d9e8: goto L18d9e8;
        case 0x18da10: goto L18da10;
        case 0x18da28: goto L18da28;
        default: break;
        }
        call.open(0x40, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18d9dc)) // GetStackInt
            return;
    L18d9dc:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b1b0, 0x18d9e8)) // GetScene
            return;
    L18d9e8:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18b6d0, 0x18da10)) // GetRotation
                return;
        L18da10:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0x34));
            if (call.callGuest(8, r[25].uw[0], 0x18da28))
                return;
        L18da28:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18d9c0, 0x18d9dc, 0x18d9e8, 0x18da10, 0x18da28);

    // _LOAD_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetReadBGFile, get_buffer, CDataAlloc2_1_::Alloc, memcpy,
    // CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX, LoadMDSFile.
    DC_ROUTINE(0x18db10, "_LOAD_ITEM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18db30: goto L18db30;
        case 0x18db5c: goto L18db5c;
        case 0x18db84: goto L18db84;
        case 0x18db98: goto L18db98;
        case 0x18dbb0: goto L18dbb0;
        case 0x18dbd4: goto L18dbd4;
        case 0x18dbec: goto L18dbec;
        case 0x18dbf8: goto L18dbf8;
        case 0x18dc18: goto L18dc18;
        case 0x18dc34: goto L18dc34;
        default: break;
        }
        call.open(0x70, saves);
        if (call.callGuest(8, 0x18a350, 0x18db30)) // GetStackInt
            return;
    L18db30:
        r[16] = r[2];
        if (sd(r[16].ud[0]) >= 0)
        {
            if (sd(r[16].ud[0]) <= 0)
                goto L18db50;
        }
        r[2] = {};
        goto L18dc54;
    L18db50:
        r[4] = {};
        if (call.callGuest(8, 0x13ec60, 0x18db5c)) // GetReadBGFile
            return;
    L18db5c:
        r[4] = r[2];
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[17].ud[0] = sx(DC_FIELD(ReadBGRequest, size, call.ram, r[4].uw[0]));
            r[18].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[4].uw[0]));
            if (call.callGuest(8, 0x18c2c0, 0x18db84)) // get_buffer
                return;
        L18db84:
            r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[17].uw[0]) >> 4));
            r[5].ud[0] = sx(r[3].uw[0] + 0x1);
            r[4] = r[2];
            if (call.callGuest(8, 0x1278a0, 0x18db98)) // CDataAlloc2_1_::Alloc
                return;
        L18db98:
            r[19] = r[2];
            r[4] = r[19];
            r[5] = r[18];
            r[6] = r[17];
            if (call.callGuest(8, 0x1033b0, 0x18dbb0)) // memcpy
                return;
        L18dbb0:
            r[5].ud[0] = 0x28;
            DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x54) = r[5].uw[0];
            DC_MEMBER(TextureFileEntry, value, call.ram, call.sp() + 0x58) = 0;
            DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x50) = r[19].uw[0];
            DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x5c) = 0;
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            if (call.callGuest(8, 0x133700, 0x18dbd4)) // CTextureManager::DeleteTextureBlock
                return;
        L18dbd4:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5].ud[0] = 0x28;
            r[6].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x1340c0, 0x18dbec)) // CTextureManager::LoadTextureBlockEX
                return;
        L18dbec:
            r[4].ud[0] = 1;
            if (call.callGuest(8, 0x13ec60, 0x18dbf8)) // GetReadBGFile
                return;
        L18dbf8:
            r[4] = r[2];
            if (r[4].ud[0] == 0)
            {
                r[2] = {};
                goto L18dc54;
            }
            if (call.callGuest(8, 0x18c2c0, 0x18dc18)) // get_buffer
                return;
        L18dc18:
            r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[4].uw[0]));
            r[5] = r[2];
            r[6] = {};
            r[7] = {};
            r[8] = {};
            if (call.callGuest(8, 0x1262b0, 0x18dc34)) // LoadMDSFile
                return;
        L18dc34:
            r[4].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(0x1d3d42cu + r[4].uw[0]);
            DC_ELEMENT(EdEventInfo, itemFrames, call.ram, r[3].uw[0]) = r[2].uw[0];
            r[3].ud[0] = sx(DC_ELEMENT(EdEventInfo, itemFrames, call.ram, r[3].uw[0]));
            r[2].ud[0] = 1;
            if (r[3].ud[0] == 0) r[2].ud[0] = 0;
        }
    L18dc54:
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x18db10, 0x18db30, 0x18db5c, 0x18db84, 0x18db98, 0x18dbb0, 0x18dbd4, 0x18dbec, 0x18dbf8, 0x18dc18,
               0x18dc34);

    // _SYNC_CHARA_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackString, CFrame::SearchFrame,
    // GetItemFrame, CFrame::SetReference.
    DC_ROUTINE(0x18dc80, "_SYNC_CHARA_ITEM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18dca0: goto L18dca0;
        case 0x18dcac: goto L18dcac;
        case 0x18dcc0: goto L18dcc0;
        case 0x18dce8: goto L18dce8;
        case 0x18dd08: goto L18dd08;
        case 0x18dd14: goto L18dd14;
        case 0x18dd38: goto L18dd38;
        default: break;
        }
        call.open(0x40, saves);
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18dca0)) // GetStackInt
            return;
    L18dca0:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18dcac)) // GetChara
            return;
    L18dcac:
        r[16] = r[2];
        r[4] = r[18];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3d0, 0x18dcc0)) // GetStackString
            return;
    L18dcc0:
        r[17] = {};
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
            if (r[3].ud[0] != 0)
            {
                r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]));
                r[5] = r[2];
                if (call.callGuest(8, 0x128700, 0x18dce8)) // CFrame::SearchFrame
                    return;
            L18dce8:
                r[17] = r[2];
            }
        }
        if (r[17].ud[0] == 0)
        {
            r[17].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]));
        }
        r[4] = r[18];
        if (call.callGuest(8, 0x18a350, 0x18dd08)) // GetStackInt
            return;
    L18dd08:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b280, 0x18dd14)) // GetItemFrame
            return;
    L18dd14:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[2];
            r[5] = r[17];
            if (call.callGuest(8, 0x128180, 0x18dd38)) // C::SetReference
                return;
        L18dd38:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18dc80, 0x18dca0, 0x18dcac, 0x18dcc0, 0x18dce8, 0x18dd08, 0x18dd14, 0x18dd38);

    // _RELEASE_CHARA_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetItemFrame, CFrame::DeleteReference.
    DC_ROUTINE(0x18dd60, "_RELEASE_CHARA_ITEM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18dd70: goto L18dd70;
        case 0x18dd7c: goto L18dd7c;
        case 0x18dd90: goto L18dd90;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18dd70)) // GetStackInt
            return;
    L18dd70:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b280, 0x18dd7c)) // GetItemFrame
            return;
    L18dd7c:
        if (r[2].ud[0] != 0)
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x1281a0, 0x18dd90)) // C::DeleteReference
                return;
        }
    L18dd90:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18dd60, 0x18dd70, 0x18dd7c, 0x18dd90);

    // _DELETE_ITEM(RS_STACKDATA *, int): it calls GetStackInt, DeleteItemFrame, CTextureManager::DeleteTextureBlock.
    DC_ROUTINE(0x18ddb0, "_DELETE_ITEM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18ddc0: goto L18ddc0;
        case 0x18ddcc: goto L18ddcc;
        case 0x18dde0: goto L18dde0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x18ddc0)) // GetStackInt
            return;
    L18ddc0:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b2c0, 0x18ddcc)) // DeleteItemFrame
            return;
    L18ddcc:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5].ud[0] = 0x28;
        if (call.callGuest(8, 0x133700, 0x18dde0)) // CTextureManager::DeleteTextureBlock
            return;
    L18dde0:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x18ddb0, 0x18ddc0, 0x18ddcc, 0x18dde0);

    // _SYNC_CHARA_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackString, CFrame::SearchFrame,
    // CFrame::SetReference.
    DC_ROUTINE(0x18de00, "_SYNC_CHARA_CHARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18de1c: goto L18de1c;
        case 0x18de28: goto L18de28;
        case 0x18de50: goto L18de50;
        case 0x18de80: goto L18de80;
        case 0x18deb4: goto L18deb4;
        case 0x18dec0: goto L18dec0;
        case 0x18defc: goto L18defc;
        case 0x18df14: goto L18df14;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18de1c)) // GetStackInt
            return;
    L18de1c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18de28)) // GetChara
            return;
    L18de28:
        r[5] = r[2];
        if (r[5].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3d0, 0x18de50)) // GetStackString
                return;
        L18de50:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L18df18;
            }
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, r[2].uw[0])));
            if (r[3].ud[0] != 0)
            {
                r[4].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[5].uw[0] + 0xbc));
                r[5] = r[2];
                if (call.callGuest(8, 0x128700, 0x18de80)) // CFrame::SearchFrame
                    return;
            L18de80:
            }
            else
            {
                r[2].ud[0] = sx(DC_MEMBER(CCharacter, rootFrame, call.ram, r[5].uw[0] + 0xbc));
            }
            r[16] = r[2];
            if (r[16].ud[0] == 0)
            {
                r[2] = {};
                goto L18df18;
            }
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x18deb4)) // GetStackInt
                return;
        L18deb4:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b210, 0x18dec0)) // GetChara
                return;
        L18dec0:
            r[17] = r[2];
            if (r[17].ud[0] == 0)
            {
                r[2] = {};
                goto L18df18;
            }
            r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[17].uw[0]));
            if (r[4].ud[0] == 0)
            {
                r[2] = {};
                goto L18df18;
            }
            r[5] = r[16];
            if (call.callGuest(8, 0x128180, 0x18defc)) // C::SetReference
                return;
        L18defc:
            r[4].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[17].uw[0]));
            if (r[4].ud[0] != 0)
            {
                r[5] = r[16];
                if (call.callGuest(8, 0x128180, 0x18df14)) // C::SetReference
                    return;
            }
        L18df14:
            r[2].ud[0] = 1;
        }
    L18df18:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18de00, 0x18de1c, 0x18de28, 0x18de50, 0x18de80, 0x18deb4, 0x18dec0, 0x18defc, 0x18df14);

    // _RELEASE_CHARA_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CFrame::DeleteReference.
    DC_ROUTINE(0x18df30, "_RELEASE_CHARA_CHARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18df44: goto L18df44;
        case 0x18df50: goto L18df50;
        case 0x18df7c: goto L18df7c;
        case 0x18df90: goto L18df90;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x18a350, 0x18df44)) // GetStackInt
            return;
    L18df44:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18df50)) // GetChara
            return;
    L18df50:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]));
            if (r[4].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1281a0, 0x18df7c)) // C::DeleteReference
                    return;
            }
        L18df7c:
            r[4].ud[0] = sx(DC_FIELD(CCharacter, partFrame, call.ram, r[16].uw[0]));
            if (r[4].ud[0] != 0)
            {
                if (call.callGuest(8, 0x1281a0, 0x18df90)) // C::DeleteReference
                    return;
            }
        L18df90:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18df30, 0x18df44, 0x18df50, 0x18df7c, 0x18df90);

    // _GET_CHARA_POS(RS_STACKDATA *, int): it calls SetPosition.
    DC_ROUTINE(0x18dfb0, "_GET_CHARA_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18dff4: goto L18dff4;
        case 0x18e004: goto L18e004;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[1].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).player);
            r[5].ud[0] = sx(call.sp() + 0x20);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x18dff4))
                return;
        L18dff4:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x18b650, 0x18e004)) // SetPosition
                return;
        L18e004:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18dfb0, 0x18dff4, 0x18e004);

    // _GET_CHARA_TALK_POS(RS_STACKDATA *, int): it calls GetScrPosFromChar, SetStack.
    DC_ROUTINE(0x18e020, "_GET_CHARA_TALK_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18e05c: goto L18e05c;
        case 0x18e070: goto L18e070;
        case 0x18e080: goto L18e080;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[1].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).player);
            r[5].ud[0] = sx(call.sp() + 0x28);
            if (call.callGuest(8, 0x14c980, 0x18e05c)) // GetScrPosFromChar
                return;
        L18e05c:
            r[4] = r[16];
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            r[5].ud[0] = sx(DC_MEMBER(GetCharaTalkPosScriptFrame, screenPos.x, call.ram, call.sp() + 0x28));
            if (call.callGuest(8, 0x18a3e0, 0x18e070)) // SetStack
                return;
        L18e070:
            r[4] = r[16];
            r[5].ud[0] = sx(DC_MEMBER(GetCharaTalkPosScriptFrame, screenPos.y, call.ram, call.sp() + 0x2c));
            if (call.callGuest(8, 0x18a3e0, 0x18e080)) // SetStack
                return;
        L18e080:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18e020, 0x18e05c, 0x18e070, 0x18e080);

    // _SET_CHARA_POS(RS_STACKDATA *, int): it calls GetPosition.
    DC_ROUTINE(0x18e0a0, "_SET_CHARA_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x18e0b4: goto L18e0b4;
        case 0x18e0d0: goto L18e0d0;
        default: break;
        }
        call.open(0x20, saves);
        r[5].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x18b5f0, 0x18e0b4)) // GetPosition
            return;
    L18e0b4:
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).player);
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0x14));
        if (call.callGuest(8, r[25].uw[0], 0x18e0d0))
            return;
    L18e0d0:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x18e0a0, 0x18e0b4, 0x18e0d0);

    // _SET_CHARA_ROT(RS_STACKDATA *, int): it calls GetRotation, GetStackFloat, GetWorldRot.
    DC_ROUTINE(0x18e0f0, "_SET_CHARA_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18e120: goto L18e120;
        case 0x18e144: goto L18e144;
        case 0x18e158: goto L18e158;
        case 0x18e174: goto L18e174;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = 3;
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18b6d0, 0x18e120)) // GetRotation
                return;
        L18e120:
            r[17].ud[0] = sx(r[17].uw[0] + 0x18);
        }
        r[2].ud[0] = 1;
        if (r[16].ud[0] == r[2].ud[0])
        {
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38) = 0;
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30) = 0;
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3a0, 0x18e144)) // GetStackFloat
                return;
        L18e144:
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34) = f[0];
            r[4].ud[0] = sx(call.sp() + 0x30);
            r[5] = r[4];
            if (call.callGuest(8, 0x18b4d0, 0x18e158)) // GetWorldRot
                return;
        }
    L18e158:
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).player);
        r[5].ud[0] = sx(call.sp() + 0x30);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0x34));
        if (call.callGuest(8, r[25].uw[0], 0x18e174))
            return;
    L18e174:
        r[2].ud[0] = 1;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18e0f0, 0x18e120, 0x18e144, 0x18e158, 0x18e174);

    // _GET_CHARA_ROT(RS_STACKDATA *, int): it calls SetRotation.
    DC_ROUTINE(0x18e190, "_GET_CHARA_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18e1d4: goto L18e1d4;
        case 0x18e1e4: goto L18e1e4;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[1].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).player);
            r[5].ud[0] = sx(call.sp() + 0x20);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x18e1d4))
                return;
        L18e1d4:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x18b730, 0x18e1e4)) // SetRotation
                return;
        L18e1e4:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18e190, 0x18e1d4, 0x18e1e4);

    // _TURN_CHARA(RS_STACKDATA *, int): it calls GetPosition, GetStackFloat, turn_chara.
    DC_ROUTINE(0x18e200, "_TURN_CHARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18e21c: goto L18e21c;
        case 0x18e22c: goto L18e22c;
        case 0x18e244: goto L18e244;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[5].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x18b5f0, 0x18e21c)) // GetPosition
            return;
    L18e21c:
        r[16].ud[0] = sx(r[16].uw[0] + 0x18);
        r[4] = r[16];
        if (call.callGuest(8, 0x18a3a0, 0x18e22c)) // GetStackFloat
            return;
    L18e22c:
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).player);
        r[5].ud[0] = sx(call.sp() + 0x20);
        f[12] = f[0];
        if (call.callGuest(8, 0x18b0e0, 0x18e244)) // turn_chara
            return;
    L18e244:
        r[2].ud[0] = 1;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18e200, 0x18e21c, 0x18e22c, 0x18e244);

    // _GET_NPC_TALK_POS(RS_STACKDATA *, int): it calls GetStackInt, _GET_CHARA_TALK_POS, GetScrPosFromChar, SetStack.
    DC_ROUTINE(0x18e260, "_GET_NPC_TALK_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18e298: goto L18e298;
        case 0x18e2b4: goto L18e2b4;
        case 0x18e310: goto L18e310;
        case 0x18e324: goto L18e324;
        case 0x18e334: goto L18e334;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[1].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18e298)) // GetStackInt
                return;
        L18e298:
            r[3].ud[0] = sx(0xffffffff);
            if (r[2].ud[0] == r[3].ud[0])
            {
                r[5].ud[0] = sx(r[17].uw[0] - 0x1);
                r[4] = r[16];
                if (call.callGuest(8, 0x18e020, 0x18e2b4)) // _GET_CHARA_TALK_POS
                    return;
            L18e2b4:
                goto L18e338;
            }
            if (sd(r[2].ud[0]) < 0)
                goto L18e2d8;
            r[1].ud[0] = 0x1d40000;
            r[3].ud[0] = sd(r[2].ud[0]) < sd(sx(edEventInfo(call.ram).villagerCount)) ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
            L18e2d8:
                r[2] = {};
                goto L18e338;
            }
            r[3].ud[0] = sx((r[2].uw[0] << 5) + r[2].uw[0]);
            r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).villagers);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x38);
            if (call.callGuest(8, 0x14c980, 0x18e310)) // GetScrPosFromChar
                return;
        L18e310:
            r[4] = r[16];
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            r[5].ud[0] = sx(DC_MEMBER(GetNpcTalkPosScriptFrame, screenPos.x, call.ram, call.sp() + 0x38));
            if (call.callGuest(8, 0x18a3e0, 0x18e324)) // SetStack
                return;
        L18e324:
            r[4] = r[16];
            r[5].ud[0] = sx(DC_MEMBER(GetNpcTalkPosScriptFrame, screenPos.y, call.ram, call.sp() + 0x3c));
            if (call.callGuest(8, 0x18a3e0, 0x18e334)) // SetStack
                return;
        L18e334:
            r[2].ud[0] = 1;
        }
    L18e338:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18e260, 0x18e298, 0x18e2b4, 0x18e310, 0x18e324, 0x18e334);

    // _GET_NPC_POS(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack, SetPosition.
    DC_ROUTINE(0x18e350, "_GET_NPC_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18e384: goto L18e384;
        case 0x18e390: goto L18e390;
        case 0x18e3c0: goto L18e3c0;
        case 0x18e3ec: goto L18e3ec;
        case 0x18e400: goto L18e400;
        case 0x18e410: goto L18e410;
        case 0x18e42c: goto L18e42c;
        default: break;
        }
        call.open(0x40, saves);
        r[1].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18e384)) // GetStackInt
                return;
        L18e384:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b210, 0x18e390)) // GetChara
                return;
        L18e390:
            r[16] = r[2];
            if (r[16].ud[0] == 0)
            {
                r[2] = {};
                goto L18e430;
            }
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x18e3c0))
                return;
        L18e3c0:
            r[2].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CFrame, parent, call.ram, r[2].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[17];
                    r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30);
                    if (call.callGuest(8, 0x18a400, 0x18e3ec)) // SetStack
                        return;
                L18e3ec:
                    r[4] = r[17];
                    r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                    f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34);
                    if (call.callGuest(8, 0x18a400, 0x18e400)) // SetStack
                        return;
                L18e400:
                    r[4] = r[17];
                    f[12] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38);
                    if (call.callGuest(8, 0x18a400, 0x18e410)) // SetStack
                        return;
                L18e410:
                    r[2].ud[0] = 1;
                    goto L18e430;
                }
            }
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18b650, 0x18e42c)) // SetPosition
                return;
        L18e42c:
            r[2].ud[0] = 1;
        }
    L18e430:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18e350, 0x18e384, 0x18e390, 0x18e3c0, 0x18e3ec, 0x18e400, 0x18e410, 0x18e42c);

    // _SET_NPC_POS(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat, GetPosition.
    DC_ROUTINE(0x18e450, "_SET_NPC_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18e46c: goto L18e46c;
        case 0x18e478: goto L18e478;
        case 0x18e4b8: goto L18e4b8;
        case 0x18e4cc: goto L18e4cc;
        case 0x18e4dc: goto L18e4dc;
        case 0x18e500: goto L18e500;
        case 0x18e51c: goto L18e51c;
        case 0x18e534: goto L18e534;
        default: break;
        }
        call.open(0x40, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18e46c)) // GetStackInt
            return;
    L18e46c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18e478)) // GetChara
            return;
    L18e478:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CFrame, parent, call.ram, r[2].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[17];
                    r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                    if (call.callGuest(8, 0x18a3a0, 0x18e4b8)) // GetStackFloat
                        return;
                L18e4b8:
                    DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30) = f[0];
                    r[4] = r[17];
                    r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                    if (call.callGuest(8, 0x18a3a0, 0x18e4cc)) // GetStackFloat
                        return;
                L18e4cc:
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34) = f[0];
                    r[4] = r[17];
                    if (call.callGuest(8, 0x18a3a0, 0x18e4dc)) // GetStackFloat
                        return;
                L18e4dc:
                    DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38) = f[0];
                    r[2].ud[0] = 0x3f800000;
                    DC_MEMBER(FVector, w, call.ram, call.sp() + 0x3c) = r[2].uw[0];
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0x30);
                    r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0x14));
                    if (call.callGuest(8, r[25].uw[0], 0x18e500))
                        return;
                L18e500:
                    r[2].ud[0] = 1;
                    goto L18e538;
                }
            }
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18b5f0, 0x18e51c)) // GetPosition
                return;
        L18e51c:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0x14));
            if (call.callGuest(8, r[25].uw[0], 0x18e534))
                return;
        L18e534:
            r[2].ud[0] = 1;
        }
    L18e538:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18e450, 0x18e46c, 0x18e478, 0x18e4b8, 0x18e4cc, 0x18e4dc, 0x18e500, 0x18e51c, 0x18e534);

    // _SET_NPC_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat, GetRotation, GetWorldRot.
    DC_ROUTINE(0x18e550, "_SET_NPC_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18e578: goto L18e578;
        case 0x18e584: goto L18e584;
        case 0x18e5d8: goto L18e5d8;
        case 0x18e5ec: goto L18e5ec;
        case 0x18e600: goto L18e600;
        case 0x18e61c: goto L18e61c;
        case 0x18e640: goto L18e640;
        case 0x18e65c: goto L18e65c;
        case 0x18e674: goto L18e674;
        default: break;
        }
        call.open(0x60, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18e578)) // GetStackInt
            return;
    L18e578:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18e584)) // GetChara
            return;
    L18e584:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[17] = {};
            r[2].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[17].ud[0] = sx(DC_FIELD(CFrame, parent, call.ram, r[2].uw[0]));
            }
            r[2].ud[0] = 4;
            if (r[18].ud[0] == r[2].ud[0])
            {
                if (r[17].ud[0] != 0)
                {
                    r[4] = r[19];
                    r[19].ud[0] = sx(r[4].uw[0] + 0x8);
                    if (call.callGuest(8, 0x18a3a0, 0x18e5d8)) // GetStackFloat
                        return;
                L18e5d8:
                    DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50) = f[0];
                    r[4] = r[19];
                    r[19].ud[0] = sx(r[4].uw[0] + 0x8);
                    if (call.callGuest(8, 0x18a3a0, 0x18e5ec)) // GetStackFloat
                        return;
                L18e5ec:
                    DC_MEMBER(FVector, y, call.ram, call.sp() + 0x54) = f[0];
                    r[4] = r[19];
                    r[19].ud[0] = sx(r[4].uw[0] + 0x8);
                    if (call.callGuest(8, 0x18a3a0, 0x18e600)) // GetStackFloat
                        return;
                L18e600:
                    DC_MEMBER(FVector, z, call.ram, call.sp() + 0x58) = f[0];
                    goto L18e620;
                }
                r[4] = r[19];
                r[5].ud[0] = sx(call.sp() + 0x50);
                if (call.callGuest(8, 0x18b6d0, 0x18e61c)) // GetRotation
                    return;
            L18e61c:
                r[19].ud[0] = sx(r[19].uw[0] + 0x18);
            }
        L18e620:
            r[2].ud[0] = 2;
            if (r[18].ud[0] == r[2].ud[0])
            {
                DC_MEMBER(FVector, z, call.ram, call.sp() + 0x58) = 0;
                DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50) = 0;
                r[4] = r[19];
                if (call.callGuest(8, 0x18a3a0, 0x18e640)) // GetStackFloat
                    return;
            L18e640:
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x54) = f[0];
                if (r[17].ud[0] == 0)
                {
                    r[4].ud[0] = sx(call.sp() + 0x50);
                    r[5] = r[4];
                    if (call.callGuest(8, 0x18b4d0, 0x18e65c)) // GetWorldRot
                        return;
                }
            }
        L18e65c:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0x34));
            if (call.callGuest(8, r[25].uw[0], 0x18e674))
                return;
        L18e674:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x18e550, 0x18e578, 0x18e584, 0x18e5d8, 0x18e5ec, 0x18e600, 0x18e61c, 0x18e640, 0x18e65c, 0x18e674);

    // _GET_NPC_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack, SetRotation.
    DC_ROUTINE(0x18e6a0, "_GET_NPC_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18e6d4: goto L18e6d4;
        case 0x18e6e0: goto L18e6e0;
        case 0x18e710: goto L18e710;
        case 0x18e73c: goto L18e73c;
        case 0x18e750: goto L18e750;
        case 0x18e760: goto L18e760;
        case 0x18e77c: goto L18e77c;
        default: break;
        }
        call.open(0x40, saves);
        r[1].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18e6d4)) // GetStackInt
                return;
        L18e6d4:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b210, 0x18e6e0)) // GetChara
                return;
        L18e6e0:
            r[16] = r[2];
            if (r[16].ud[0] == 0)
            {
                r[2] = {};
                goto L18e780;
            }
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x18e710))
                return;
        L18e710:
            r[2].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(DC_FIELD(CFrame, parent, call.ram, r[2].uw[0]));
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[17];
                    r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                    f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30);
                    if (call.callGuest(8, 0x18a400, 0x18e73c)) // SetStack
                        return;
                L18e73c:
                    r[4] = r[17];
                    r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                    f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34);
                    if (call.callGuest(8, 0x18a400, 0x18e750)) // SetStack
                        return;
                L18e750:
                    r[4] = r[17];
                    f[12] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38);
                    if (call.callGuest(8, 0x18a400, 0x18e760)) // SetStack
                        return;
                L18e760:
                    r[2].ud[0] = 1;
                    goto L18e780;
                }
            }
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18b730, 0x18e77c)) // SetRotation
                return;
        L18e77c:
            r[2].ud[0] = 1;
        }
    L18e780:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x18e6a0, 0x18e6d4, 0x18e6e0, 0x18e710, 0x18e73c, 0x18e750, 0x18e760, 0x18e77c);

    // _SET_NPC_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat.
    DC_ROUTINE(0x18e7a0, "_SET_NPC_SCALE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18e7c0: goto L18e7c0;
        case 0x18e7cc: goto L18e7cc;
        case 0x18e7f4: goto L18e7f4;
        case 0x18e820: goto L18e820;
        case 0x18e838: goto L18e838;
        case 0x18e848: goto L18e848;
        case 0x18e860: goto L18e860;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[5];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18e7c0)) // GetStackInt
            return;
    L18e7c0:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18e7cc)) // GetChara
            return;
    L18e7cc:
        r[3] = r[2];
        if (r[3].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x18e7f4)) // GetStackFloat
                return;
        L18e7f4:
            f[12] = f[0];
            r[2].ud[0] = 2;
            if (r[16].ud[0] == r[2].ud[0])
            {
                r[4] = r[3];
                f[13] = f[12];
                f[14] = f[12];
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setScaleXyz, call.ram, DC_MEMBER(CNPCharacter, vtable, call.ram, r[3].uw[0] + 0xa0) + 0x84));
                if (call.callGuest(8, r[25].uw[0], 0x18e820))
                    return;
            L18e820:
            }
            else
            {
                r[4] = r[17];
                r[17].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a3a0, 0x18e838)) // GetStackFloat
                    return;
            L18e838:
                f[13] = f[0];
                r[4] = r[17];
                if (call.callGuest(8, 0x18a3a0, 0x18e848)) // GetStackFloat
                    return;
            L18e848:
                r[4] = r[3];
                f[14] = f[0];
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setScaleXyz, call.ram, DC_MEMBER(CNPCharacter, vtable, call.ram, r[3].uw[0] + 0xa0) + 0x84));
                if (call.callGuest(8, r[25].uw[0], 0x18e860))
                    return;
            }
        L18e860:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18e7a0, 0x18e7c0, 0x18e7cc, 0x18e7f4, 0x18e820, 0x18e838, 0x18e848, 0x18e860);

    // _GET_NPC_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack.
    DC_ROUTINE(0x18e880, "_GET_NPC_SCALE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x18e898: goto L18e898;
        case 0x18e8a4: goto L18e8a4;
        case 0x18e8d0: goto L18e8d0;
        case 0x18e8e4: goto L18e8e4;
        case 0x18e8f8: goto L18e8f8;
        case 0x18e908: goto L18e908;
        default: break;
        }
        call.open(0x30, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x18e898)) // GetStackInt
            return;
    L18e898:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x18e8a4)) // GetChara
            return;
    L18e8a4:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[2];
            r[5].ud[0] = sx(call.sp() + 0x20);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getScale, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[2].uw[0]) + 0x8c));
            if (call.callGuest(8, r[25].uw[0], 0x18e8d0))
                return;
        L18e8d0:
            r[4] = r[16];
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x20);
            if (call.callGuest(8, 0x18a400, 0x18e8e4)) // SetStack
                return;
        L18e8e4:
            r[4] = r[16];
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24);
            if (call.callGuest(8, 0x18a400, 0x18e8f8)) // SetStack
                return;
        L18e8f8:
            r[4] = r[16];
            f[12] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x28);
            if (call.callGuest(8, 0x18a400, 0x18e908)) // SetStack
                return;
        L18e908:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x18e880, 0x18e898, 0x18e8a4, 0x18e8d0, 0x18e8e4, 0x18e8f8, 0x18e908);

    // _NPC_POS_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_ROUTINE(0x18e920, "_NPC_POS_INIT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x18e970: goto L18e970;
        case 0x18e97c: goto L18e97c;
        case 0x18e9a0: goto L18e9a0;
        case 0x18e9b8: goto L18e9b8;
        case 0x18e960: goto L18e960;
        default: break;
        }
        call.open(0x60, saves);
        r[17] = r[4];
        r[16] = r[5];
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x269ba0;
        r[3].ud[0] = sx(call.sp() + 0x50);
        lq(call.ram, r[2].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[18] = {};
        goto L18e9bc;
        for (;;)
        {
        L18e960:
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x18e970)) // GetStackInt
                return;
        L18e970:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b210, 0x18e97c)) // GetChara
                return;
        L18e97c:
            r[19] = r[2];
            if (r[19].ud[0] != 0)
            {
                r[4] = r[19];
                r[5].ud[0] = sx(call.sp() + 0x50);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[19].uw[0]) + 0x14));
                if (call.callGuest(8, r[25].uw[0], 0x18e9a0))
                    return;
            L18e9a0:
                r[4] = r[19];
                r[5].ud[0] = sx(call.sp() + 0x50);
                r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, setRotationPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[19].uw[0]) + 0x34));
                if (call.callGuest(8, r[25].uw[0], 0x18e9b8))
                    return;
            }
        L18e9b8:
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L18e9bc:
            r[2].ud[0] = sd(r[18].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x18e960))
                return;
        }
        r[2].ud[0] = 1;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x18e920, 0x18e970, 0x18e97c, 0x18e9a0, 0x18e9b8, 0x18e960);

    // _CHECK_MES_COMPLETE(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::State, SetStack.
    DC_ROUTINE(0x1900c0, "_CHECK_MES_COMPLETE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1900f0: goto L1900f0;
        case 0x1900fc: goto L1900fc;
        case 0x19011c: goto L19011c;
        case 0x190130: goto L190130;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x1900f0)) // GetStackInt
                return;
        L1900f0:
            r[4] = r[2];
            if (call.callGuest(8, 0x18f990, 0x1900fc)) // GetMes
                return;
        L1900fc:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L190134;
            }
            r[4] = r[2];
            if (call.callGuest(8, 0x14e080, 0x19011c)) // ClsMes::State
                return;
        L19011c:
            r[2].ud[0] = r[2].ud[0] ^ 0x3;
            r[5].ud[0] = r[2].ud[0] < 0x1 ? 1 : 0;
            r[4] = r[16];
            if (call.callGuest(8, 0x18a3e0, 0x190130)) // SetStack
                return;
        L190130:
            r[2].ud[0] = 1;
        }
    L190134:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1900c0, 0x1900f0, 0x1900fc, 0x19011c, 0x190130);

    // _CHECK_MES_WAIT(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::State, SetStack.
    DC_ROUTINE(0x190150, "_CHECK_MES_WAIT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x190180: goto L190180;
        case 0x19018c: goto L19018c;
        case 0x1901ac: goto L1901ac;
        case 0x1901c0: goto L1901c0;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x190180)) // GetStackInt
                return;
        L190180:
            r[4] = r[2];
            if (call.callGuest(8, 0x18f990, 0x19018c)) // GetMes
                return;
        L19018c:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L1901c4;
            }
            r[4] = r[2];
            if (call.callGuest(8, 0x14e080, 0x1901ac)) // ClsMes::State
                return;
        L1901ac:
            r[2].ud[0] = r[2].ud[0] ^ 0x5;
            r[5].ud[0] = r[2].ud[0] < 0x1 ? 1 : 0;
            r[4] = r[16];
            if (call.callGuest(8, 0x18a3e0, 0x1901c0)) // SetStack
                return;
        L1901c0:
            r[2].ud[0] = 1;
        }
    L1901c4:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x190150, 0x190180, 0x19018c, 0x1901ac, 0x1901c0);

    // _CHECK_MES(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::State, SetStack.
    DC_ROUTINE(0x1901e0, "_CHECK_MES__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x190210: goto L190210;
        case 0x19021c: goto L19021c;
        case 0x19023c: goto L19023c;
        case 0x190250: goto L190250;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x190210)) // GetStackInt
                return;
        L190210:
            r[4] = r[2];
            if (call.callGuest(8, 0x18f990, 0x19021c)) // GetMes
                return;
        L19021c:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L190254;
            }
            r[4] = r[2];
            if (call.callGuest(8, 0x14e080, 0x19023c)) // ClsMes::State
                return;
        L19023c:
            r[5].ud[0] = (r[2].ud[0] ^ 0) < 0x1 ? 1 : 0;
            r[4] = r[16];
            if (call.callGuest(8, 0x18a3e0, 0x190250)) // SetStack
                return;
        L190250:
            r[2].ud[0] = 1;
        }
    L190254:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1901e0, 0x190210, 0x19021c, 0x19023c, 0x190250);

    // _SET_MES_FUKIDASHI(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::SetMesFukidashi.
    DC_ROUTINE(0x190270, "_SET_MES_FUKIDASHI__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19028c: goto L19028c;
        case 0x190298: goto L190298;
        case 0x1902bc: goto L1902bc;
        case 0x1902cc: goto L1902cc;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19028c)) // GetStackInt
            return;
    L19028c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18f990, 0x190298)) // GetMes
            return;
    L190298:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x1902bc)) // GetStackInt
                return;
        L1902bc:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x14dbb0, 0x1902cc)) // ClsMes::SetMesFukidashi
                return;
        L1902cc:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x190270, 0x19028c, 0x190298, 0x1902bc, 0x1902cc);

    // _ITEM_GET_MES(RS_STACKDATA *, int): it calls GetStackInt, GetAddAttachItem, ItemGetMes.
    DC_ROUTINE(0x1902f0, "_ITEM_GET_MES__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x190318: goto L190318;
        case 0x19032c: goto L19032c;
        case 0x190350: goto L190350;
        case 0x19036c: goto L19036c;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x190318)) // GetStackInt
            return;
    L190318:
        r[16] = r[2];
        r[17].ud[0] = sx(0xffffffff);
        r[4] = r[16];
        if (call.callGuest(8, 0x2255d0, 0x19032c)) // GetAddAttachItem
            return;
    L19032c:
        if (r[2].ud[0] != 0)
        {
            r[17].ud[0] = 3;
        }
        r[2].ud[0] = 2;
        if (r[18].ud[0] == r[2].ud[0])
        {
            r[4] = r[19];
            if (call.callGuest(8, 0x18a350, 0x190350)) // GetStackInt
                return;
        L190350:
            r[17] = r[2];
        }
        r[4] = r[16];
        r[5] = r[17];
        r[6].ud[0] = 0x28;
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x160290, 0x19036c)) // ItemGetMes
            return;
    L19036c:
        r[2].ud[0] = 1;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1902f0, 0x190318, 0x19032c, 0x190350, 0x19036c);

    // _INIT_SYS_MES(RS_STACKDATA *, int): it calls ClearSystemMes.
    DC_ROUTINE(0x190390, "_INIT_SYS_MES__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1903a0: goto L1903a0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1600d0, 0x1903a0)) // ClearSystemMes
            return;
    L1903a0:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x190390, 0x1903a0);

    // _SKILL_GET_MES(RS_STACKDATA *, int): it calls GetStackInt, TecGetMes.
    DC_ROUTINE(0x1903c0, "_SKILL_GET_MES__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1903d0: goto L1903d0;
        case 0x1903e0: goto L1903e0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x1903d0)) // GetStackInt
            return;
    L1903d0:
        r[4] = r[2];
        r[5].ud[0] = 0x28;
        if (call.callGuest(8, 0x160440, 0x1903e0)) // TecGetMes
            return;
    L1903e0:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1903c0, 0x1903d0, 0x1903e0);

    // _ADD_MAXITEM_MES(RS_STACKDATA *, int): it calls GetStackInt, EdAddMaxItem, MaxUpMes.
    DC_ROUTINE(0x190400, "_ADD_MAXITEM_MES__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x190410: goto L190410;
        case 0x190424: goto L190424;
        case 0x190434: goto L190434;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x190410)) // GetStackInt
            return;
    L190410:
        if (sd(r[2].ud[0]) < 0)
        {
            r[4] = {};
            if (call.callGuest(8, 0x173180, 0x190424)) // EdAddMaxItem
                return;
        }
    L190424:
        r[4] = r[2];
        r[5].ud[0] = 0x28;
        if (call.callGuest(8, 0x160490, 0x190434)) // MaxUpMes
            return;
    L190434:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x190400, 0x190410, 0x190424, 0x190434);

    // _CHECK_COMPLETE_PARTS(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::CheckComplete, SetStack.
    DC_ROUTINE(0x190450, "_CHECK_COMPLETE_PARTS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x190480: goto L190480;
        case 0x190494: goto L190494;
        case 0x1904a4: goto L1904a4;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = sd(r[5].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x190480)) // GetStackInt
                return;
        L190480:
            r[3].ud[0] = 0x1d20000;
            r[4].ud[0] = 0x1d19bf0;
            r[5] = r[2];
            if (call.callGuest(8, 0x19a020, 0x190494)) // CEditPartsInfo::CheckComplete
                return;
        L190494:
            r[5] = r[2];
            r[4] = r[16];
            if (call.callGuest(8, 0x18a3e0, 0x1904a4)) // SetStack
                return;
        L1904a4:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x190450, 0x190480, 0x190494, 0x1904a4);

    // _GET_EDIT_PARTS_POS(RS_STACKDATA *, int): it calls GetStackInt, CEditGround::GetPartsObject,
    // CMapParts::GetPosition, SetStack.
    DC_ROUTINE(0x1904c0, "_GET_EDIT_PARTS_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1904e4: goto L1904e4;
        case 0x1904f8: goto L1904f8;
        case 0x190538: goto L190538;
        case 0x190550: goto L190550;
        case 0x190564: goto L190564;
        case 0x190578: goto L190578;
        case 0x19058c: goto L19058c;
        case 0x1905ac: goto L1905ac;
        case 0x1905c0: goto L1905c0;
        case 0x1905d0: goto L1905d0;
        default: break;
        }
        call.open(0x60, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1904e4)) // GetStackInt
            return;
    L1904e4:
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).ground);
        r[5] = r[2];
        if (call.callGuest(8, 0x1a1880, 0x1904f8)) // CEditGround::GetPartsObject
            return;
    L1904f8:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2] = {};
                goto L1905d4;
            }
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x19a7b0, 0x190538)) // CMapParts::GetPosition
                return;
        L190538:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[25].ud[0] = sx(DC_MEMBER(CObjectFrameVtbl, getRotationPtr, call.ram, DC_FIELD(CMapParts, vtable, call.ram, r[16].uw[0]) + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x190550))
                return;
        L190550:
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40);
            if (call.callGuest(8, 0x18a400, 0x190564)) // SetStack
                return;
        L190564:
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x44);
            if (call.callGuest(8, 0x18a400, 0x190578)) // SetStack
                return;
        L190578:
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x48);
            if (call.callGuest(8, 0x18a400, 0x19058c)) // SetStack
                return;
        L19058c:
            r[2].ud[0] = 7;
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[4] = r[18];
                r[18].ud[0] = sx(r[4].uw[0] + 0x8);
                f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50);
                if (call.callGuest(8, 0x18a400, 0x1905ac)) // SetStack
                    return;
            L1905ac:
                r[4] = r[18];
                r[18].ud[0] = sx(r[4].uw[0] + 0x8);
                f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x54);
                if (call.callGuest(8, 0x18a400, 0x1905c0)) // SetStack
                    return;
            L1905c0:
                r[4] = r[18];
                f[12] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x58);
                if (call.callGuest(8, 0x18a400, 0x1905d0)) // SetStack
                    return;
            }
        L1905d0:
            r[2].ud[0] = 1;
        }
    L1905d4:
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x1904c0, 0x1904e4, 0x1904f8, 0x190538, 0x190550, 0x190564, 0x190578, 0x19058c, 0x1905ac, 0x1905c0,
               0x1905d0);

    // _GET_NOW_TIME(RS_STACKDATA *, int): it calls EdGetTime, SetStack.
    DC_ROUTINE(0x1905f0, "_GET_NOW_TIME__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x190610: goto L190610;
        case 0x190620: goto L190620;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        r[1].ud[0] = 0x1d40000;
        f[12] = edEventInfo(call.ram).nowTime;
        if (call.callGuest(8, 0x187e60, 0x190610)) // EdGetTime
            return;
    L190610:
        r[5] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x18a3e0, 0x190620)) // SetStack
            return;
    L190620:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1905f0, 0x190610, 0x190620);

    // _SET_CLOCK(RS_STACKDATA *, int): it calls GetStackFloat, EdSetClock.
    DC_ROUTINE(0x190640, "_SET_CLOCK__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x190650: goto L190650;
        case 0x19065c: goto L19065c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a3a0, 0x190650)) // GetStackFloat
            return;
    L190650:
        f[12] = f[0];
        if (call.callGuest(8, 0x178170, 0x19065c)) // EdSetClock
            return;
    L19065c:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x190640, 0x190650, 0x19065c);

    // _GET_CLOCK(RS_STACKDATA *, int): it calls EdGetClock, SetStack.
    DC_ROUTINE(0x190670, "_GET_CLOCK__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x190688: goto L190688;
        case 0x190698: goto L190698;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x178140, 0x190688)) // EdGetClock
            return;
    L190688:
        r[4] = r[16];
        f[12] = f[0];
        if (call.callGuest(8, 0x18a400, 0x190698)) // SetStack
            return;
    L190698:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x190670, 0x190688, 0x190698);

    // _SGET_CMP_EVENT(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::GetCompEvent, SetStack.
    DC_ROUTINE(0x1906b0, "_SGET_CMP_EVENT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1906c8: goto L1906c8;
        case 0x1906dc: goto L1906dc;
        case 0x1906ec: goto L1906ec;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1906c8)) // GetStackInt
            return;
    L1906c8:
        r[3].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d19bf0;
        r[5] = r[2];
        if (call.callGuest(8, 0x19a100, 0x1906dc)) // CEditPartsInfo::GetCompEvent
            return;
    L1906dc:
        r[5] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x18a3e0, 0x1906ec)) // SetStack
            return;
    L1906ec:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1906b0, 0x1906c8, 0x1906dc, 0x1906ec);

    // _SSET_CMP_EVENT(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::SetCompEvent.
    DC_ROUTINE(0x190710, "_SSET_CMP_EVENT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19072c: goto L19072c;
        case 0x19073c: goto L19073c;
        case 0x190754: goto L190754;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19072c)) // GetStackInt
            return;
    L19072c:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x19073c)) // GetStackInt
            return;
    L19073c:
        r[3].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d19bf0;
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, 0x19a0a0, 0x190754)) // CEditPartsInfo::SetCompEvent
            return;
    L190754:
        r[2].ud[0] = 1;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x190710, 0x19072c, 0x19073c, 0x190754);

    // _SCHECK_REQUEST(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::GetRequest, SetStack.
    DC_ROUTINE(0x190770, "_SCHECK_REQUEST__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x190788: goto L190788;
        case 0x19079c: goto L19079c;
        case 0x1907ac: goto L1907ac;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x190788)) // GetStackInt
            return;
    L190788:
        r[3].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d19bf0;
        r[5] = r[2];
        if (call.callGuest(8, 0x19a140, 0x19079c)) // CEditPartsInfo::GetRequest
            return;
    L19079c:
        r[5] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x18a3e0, 0x1907ac)) // SetStack
            return;
    L1907ac:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x190770, 0x190788, 0x19079c, 0x1907ac);

    // _CHECK_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, EdCheckVillager, SetStack.
    DC_ROUTINE(0x190800, "_CHECK_VILLAGER__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x190818: goto L190818;
        case 0x190844: goto L190844;
        case 0x190854: goto L190854;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x190818)) // GetStackInt
            return;
    L190818:
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(edEventInfo(call.ram).villagerInfo);
        r[5].ud[0] = sx(r[3].uw[0] + (((r[2].uw[0] << 3) + r[2].uw[0]) << 4));
        r[4] = r[2];
        r[1].ud[0] = 0x1d40000;
        r[6].ud[0] = sx(edEventInfo(call.ram).ground);
        if (call.callGuest(8, 0x185c50, 0x190844)) // EdCheckVillager
            return;
    L190844:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x190854)) // SetStack
            return;
    L190854:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x190800, 0x190818, 0x190844, 0x190854);

    // _DELETE_ROBO_PARTS(RS_STACKDATA *, int): it calls EdDeleteE05RoboParts.
    DC_ROUTINE(0x190870, "_DELETE_ROBO_PARTS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x190880: goto L190880;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x17ecf0, 0x190880)) // EdDeleteE05RoboParts
            return;
    L190880:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x190870, 0x190880);

    // _HOBJ_FIXPARTS(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, SetObjHandle.
    DC_ROUTINE(0x1908a0, "_HOBJ_FIXPARTS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1908f4: goto L1908f4;
        case 0x190908: goto L190908;
        case 0x190940: goto L190940;
        case 0x190970: goto L190970;
        default: break;
        }
        call.open(0x30, saves);
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).fixParts);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).fixPartsCount);
            if (sd(r[2].ud[0]) <= 0)
            {
                r[2].ud[0] = 1;
                goto L19097c;
            }
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x1908f4)) // GetStackInt
                return;
        L1908f4:
            r[16] = r[2];
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x190908)) // GetStackInt
                return;
        L190908:
            r[5] = r[2];
            if (sd(r[5].ud[0]) < 0)
                goto L190928;
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sd(r[5].ud[0]) < sd(sx(edEventInfo(call.ram).fixPartsCount)) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
            L190928:
                r[2] = {};
                goto L19097c;
            }
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3d0, 0x190940)) // GetStackString
                return;
        L190940:
            r[4].ud[0] = sx((r[5].uw[0] << 3) - r[5].uw[0]);
            r[1].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(edEventInfo(call.ram).fixParts);
            r[5].ud[0] = sx(r[3].uw[0] + (((r[4].uw[0] << 2) - r[4].uw[0]) << 5));
            r[4] = r[16];
            r[6] = r[2];
            if (call.callGuest(8, 0x18a470, 0x190970)) // SetObjHandle
                return;
        L190970:
            r[3].ud[0] = 1;
            if (r[2].ud[0] == 0) r[3].ud[0] = 0;
            r[2] = r[3];
        }
    L19097c:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1908a0, 0x1908f4, 0x190908, 0x190940, 0x190970);

    // _HOBJ_EDITPARTS(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, SetObjHandle.
    DC_ROUTINE(0x1909a0, "_HOBJ_EDITPARTS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1909f4: goto L1909f4;
        case 0x190a08: goto L190a08;
        case 0x190a40: goto L190a40;
        case 0x190a70: goto L190a70;
        default: break;
        }
        call.open(0x30, saves);
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).editParts);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).editPartsCount);
            if (sd(r[2].ud[0]) <= 0)
            {
                r[2].ud[0] = 1;
                goto L190a7c;
            }
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x1909f4)) // GetStackInt
                return;
        L1909f4:
            r[16] = r[2];
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x190a08)) // GetStackInt
                return;
        L190a08:
            r[5] = r[2];
            if (sd(r[5].ud[0]) < 0)
                goto L190a28;
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sd(r[5].ud[0]) < sd(sx(edEventInfo(call.ram).editPartsCount)) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
            L190a28:
                r[2] = {};
                goto L190a7c;
            }
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3d0, 0x190a40)) // GetStackString
                return;
        L190a40:
            r[4].ud[0] = sx((r[5].uw[0] << 3) - r[5].uw[0]);
            r[1].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(edEventInfo(call.ram).editParts);
            r[5].ud[0] = sx(r[3].uw[0] + (((r[4].uw[0] << 2) - r[4].uw[0]) << 5));
            r[4] = r[16];
            r[6] = r[2];
            if (call.callGuest(8, 0x18a470, 0x190a70)) // SetObjHandle
                return;
        L190a70:
            r[3].ud[0] = 1;
            if (r[2].ud[0] == 0) r[3].ud[0] = 0;
            r[2] = r[3];
        }
    L190a7c:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1909a0, 0x1909f4, 0x190a08, 0x190a40, 0x190a70);

    // _HOBJ_INTERIORPARTS(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, SetObjHandle.
    DC_ROUTINE(0x190aa0, "_HOBJ_INTERIORPARTS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x190af4: goto L190af4;
        case 0x190b08: goto L190b08;
        case 0x190b40: goto L190b40;
        case 0x190b70: goto L190b70;
        default: break;
        }
        call.open(0x30, saves);
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).interiorParts);
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 1;
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).interiorPartsCount);
            if (sd(r[2].ud[0]) <= 0)
            {
                r[2].ud[0] = 1;
                goto L190b7c;
            }
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x190af4)) // GetStackInt
                return;
        L190af4:
            r[16] = r[2];
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x190b08)) // GetStackInt
                return;
        L190b08:
            r[5] = r[2];
            if (sd(r[5].ud[0]) < 0)
                goto L190b28;
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sd(r[5].ud[0]) < sd(sx(edEventInfo(call.ram).interiorPartsCount)) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
            L190b28:
                r[2] = {};
                goto L190b7c;
            }
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3d0, 0x190b40)) // GetStackString
                return;
        L190b40:
            r[4].ud[0] = sx((r[5].uw[0] << 3) - r[5].uw[0]);
            r[1].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(edEventInfo(call.ram).interiorParts);
            r[5].ud[0] = sx(r[3].uw[0] + (((r[4].uw[0] << 2) - r[4].uw[0]) << 5));
            r[4] = r[16];
            r[6] = r[2];
            if (call.callGuest(8, 0x18a470, 0x190b70)) // SetObjHandle
                return;
        L190b70:
            r[3].ud[0] = 1;
            if (r[2].ud[0] == 0) r[3].ud[0] = 0;
            r[2] = r[3];
        }
    L190b7c:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x190aa0, 0x190af4, 0x190b08, 0x190b40, 0x190b70);

    // _HOBJ_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackString, SetObjHandle.
    DC_ROUTINE(0x190ba0, "_HOBJ_CHARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x190bbc: goto L190bbc;
        case 0x190bd0: goto L190bd0;
        case 0x190bdc: goto L190bdc;
        case 0x190c00: goto L190c00;
        case 0x190c10: goto L190c10;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x190bbc)) // GetStackInt
            return;
    L190bbc:
        r[16] = r[2];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x190bd0)) // GetStackInt
            return;
    L190bd0:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b210, 0x190bdc)) // GetChara
            return;
    L190bdc:
        r[5] = r[2];
        if (r[5].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3d0, 0x190c00)) // GetStackString
                return;
        L190c00:
            r[4] = r[16];
            r[6] = r[2];
            if (call.callGuest(8, 0x18a640, 0x190c10)) // SetObjHandle
                return;
        L190c10:
            r[3].ud[0] = 1;
            if (r[2].ud[0] == 0) r[3].ud[0] = 0;
            r[2] = r[3];
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x190ba0, 0x190bbc, 0x190bd0, 0x190bdc, 0x190c00, 0x190c10);

    // _HOBJ_BT_HOBJ(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, memset, GetObjHDL.
    DC_ROUTINE(0x190c40, "_HOBJ_BT_HOBJ__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x190c68: goto L190c68;
        case 0x190c74: goto L190c74;
        case 0x190ca0: goto L190ca0;
        case 0x190ccc: goto L190ccc;
        case 0x190cd8: goto L190cd8;
        case 0x190cbc: goto L190cbc;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x190c68)) // GetStackInt
            return;
    L190c68:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a430, 0x190c74)) // GetObjHandle
            return;
    L190c74:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            r[5] = {};
            r[6].ud[0] = 0x38;
            if (call.callGuest(8, 0x103568, 0x190ca0)) // memset
                return;
        L190ca0:
            r[1].ud[0] = sd(r[18].ud[0]) < 13 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[18].ud[0] = 0xc;
            }
            r[17] = {};
            goto L190d3c;
            for (;;)
            {
            L190cbc:
                r[4] = r[19];
                r[19].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x190ccc)) // GetStackInt
                    return;
            L190ccc:
                r[4] = r[2];
                if (call.callGuest(8, 0x1bb200, 0x190cd8)) // GetObjHDL
                    return;
            L190cd8:
                if (r[2].ud[0] == 0)
                {
                    r[2] = {};
                    goto L190d50;
                }
                r[4].ud[0] = sx(DC_FIELD(BtObjHandle, kind, call.ram, r[2].uw[0]));
                r[3].ud[0] = 1;
                if (r[4].ud[0] == r[3].ud[0])
                {
                    r[1].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[2] = {};
                        goto L190d50;
                    }
                    r[3].ud[0] = sx(DC_FIELD(BtObjHandle, npc, call.ram, r[2].uw[0]));
                    DC_FIELD(ObjectHandle, character, call.ram, r[16].uw[0]) = r[3].uw[0];
                }
                r[3].ud[0] = sx(DC_FIELD(BtObjHandle, kind, call.ram, r[2].uw[0]));
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = sx(DC_FIELD(BtObjHandle, frame, call.ram, r[2].uw[0]));
                    r[2].ud[0] = sx((r[17].uw[0] << 2) + r[16].uw[0]);
                    DC_ELEMENT(ObjectHandle, frames, call.ram, r[2].uw[0] + 0x8) = r[3].uw[0];
                }
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L190d3c:
                r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[18].uw[0] - 0x1)) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x190cbc))
                    return;
            }
            r[2].ud[0] = 1;
        }
    L190d50:
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x190c40, 0x190c68, 0x190c74, 0x190ca0, 0x190ccc, 0x190cd8, 0x190cbc);

    // _HOBJ_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetItemFrame, SetObjHandle.
    DC_ROUTINE(0x190d70, "_HOBJ_ITEM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x190d8c: goto L190d8c;
        case 0x190d9c: goto L190d9c;
        case 0x190da8: goto L190da8;
        case 0x190dcc: goto L190dcc;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x190d8c)) // GetStackInt
            return;
    L190d8c:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x190d9c)) // GetStackInt
            return;
    L190d9c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b280, 0x190da8)) // GetItemFrame
            return;
    L190da8:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x18a780, 0x190dcc)) // SetObjHandle
                return;
        L190dcc:
            r[3].ud[0] = 1;
            if (r[2].ud[0] == 0) r[3].ud[0] = 0;
            r[2] = r[3];
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x190d70, 0x190d8c, 0x190d9c, 0x190da8, 0x190dcc);

    // _OBJ_DRAW(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, obj_draw.
    DC_ROUTINE(0x190df0, "_OBJ_DRAW__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x190e18: goto L190e18;
        case 0x190e38: goto L190e38;
        case 0x190e44: goto L190e44;
        case 0x190e5c: goto L190e5c;
        case 0x190e28: goto L190e28;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x190e18)) // GetStackInt
            return;
    L190e18:
        r[16] = r[2];
        r[17] = {};
        goto L190e60;
        for (;;)
        {
        L190e28:
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x190e38)) // GetStackInt
                return;
        L190e38:
            r[4] = r[2];
            if (call.callGuest(8, 0x18a430, 0x190e44)) // GetObjHandle
                return;
        L190e44:
            r[4] = r[2];
            if (r[4].ud[0] != 0)
            {
                r[5] = r[16];
                if (call.callGuest(8, 0x18a7f0, 0x190e5c)) // obj_draw
                    return;
            }
        L190e5c:
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L190e60:
            r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[18].uw[0] - 0x1)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x190e28))
                return;
        }
        r[2].ud[0] = 1;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x190df0, 0x190e18, 0x190e38, 0x190e44, 0x190e5c, 0x190e28);

    // _SET_OBJ_POS(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, GetStackFloat, set_obj_pos.
    DC_ROUTINE(0x190ea0, "_SET_OBJ_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x190eb8: goto L190eb8;
        case 0x190ec4: goto L190ec4;
        case 0x190eec: goto L190eec;
        case 0x190f00: goto L190f00;
        case 0x190f10: goto L190f10;
        case 0x190f2c: goto L190f2c;
        default: break;
        }
        call.open(0x30, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x190eb8)) // GetStackInt
            return;
    L190eb8:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a430, 0x190ec4)) // GetObjHandle
            return;
    L190ec4:
        r[3] = r[2];
        if (r[3].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x190eec)) // GetStackFloat
                return;
        L190eec:
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x20) = f[0];
            r[4] = r[16];
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x190f00)) // GetStackFloat
                return;
        L190f00:
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24) = f[0];
            r[4] = r[16];
            if (call.callGuest(8, 0x18a3a0, 0x190f10)) // GetStackFloat
                return;
        L190f10:
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x28) = f[0];
            r[2].ud[0] = 0x3f800000;
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x2c) = r[2].uw[0];
            r[4] = r[3];
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x18a870, 0x190f2c)) // set_obj_pos
                return;
        L190f2c:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x190ea0, 0x190eb8, 0x190ec4, 0x190eec, 0x190f00, 0x190f10, 0x190f2c);

    // _SET_OBJ_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, GetStackFloat, AngleLimit, set_obj_rot.
    DC_ROUTINE(0x191010, "_SET_OBJ_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19102c: goto L19102c;
        case 0x191038: goto L191038;
        case 0x191060: goto L191060;
        case 0x19106c: goto L19106c;
        case 0x191080: goto L191080;
        case 0x19108c: goto L19108c;
        case 0x19109c: goto L19109c;
        case 0x1910a8: goto L1910a8;
        case 0x1910c0: goto L1910c0;
        default: break;
        }
        call.open(0x40, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19102c)) // GetStackInt
            return;
    L19102c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a430, 0x191038)) // GetObjHandle
            return;
    L191038:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x191060)) // GetStackFloat
                return;
        L191060:
            f[12] = f[0];
            if (call.callGuest(8, 0x123be0, 0x19106c)) // AngleLimit
                return;
        L19106c:
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30) = f[0];
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x191080)) // GetStackFloat
                return;
        L191080:
            f[12] = f[0];
            if (call.callGuest(8, 0x123be0, 0x19108c)) // AngleLimit
                return;
        L19108c:
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34) = f[0];
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3a0, 0x19109c)) // GetStackFloat
                return;
        L19109c:
            f[12] = f[0];
            if (call.callGuest(8, 0x123be0, 0x1910a8)) // AngleLimit
                return;
        L1910a8:
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38) = f[0];
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x3c) = 0;
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18aaa0, 0x1910c0)) // set_obj_rot
                return;
        L1910c0:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x191010, 0x19102c, 0x191038, 0x191060, 0x19106c, 0x191080, 0x19108c, 0x19109c, 0x1910a8, 0x1910c0);

    // _GET_OBJ_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, get_obj_rot, SetStack.
    DC_ROUTINE(0x1910e0, "_GET_OBJ_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x191100: goto L191100;
        case 0x19110c: goto L19110c;
        case 0x191148: goto L191148;
        case 0x19115c: goto L19115c;
        case 0x191170: goto L191170;
        case 0x191180: goto L191180;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[5];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x191100)) // GetStackInt
            return;
    L191100:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a430, 0x19110c)) // GetObjHandle
            return;
    L19110c:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2] = {};
                goto L191184;
            }
            r[4] = r[2];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18aba0, 0x191148)) // get_obj_rot
                return;
        L191148:
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30);
            if (call.callGuest(8, 0x18a400, 0x19115c)) // SetStack
                return;
        L19115c:
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34);
            if (call.callGuest(8, 0x18a400, 0x191170)) // SetStack
                return;
        L191170:
            r[4] = r[17];
            f[12] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38);
            if (call.callGuest(8, 0x18a400, 0x191180)) // SetStack
                return;
        L191180:
            r[2].ud[0] = 1;
        }
    L191184:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1910e0, 0x191100, 0x19110c, 0x191148, 0x19115c, 0x191170, 0x191180);

    // _SET_OBJ_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, GetStackFloat, set_obj_scale.
    DC_ROUTINE(0x1911a0, "_SET_OBJ_SCALE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1911b8: goto L1911b8;
        case 0x1911c4: goto L1911c4;
        case 0x1911ec: goto L1911ec;
        case 0x191200: goto L191200;
        case 0x191210: goto L191210;
        case 0x191228: goto L191228;
        default: break;
        }
        call.open(0x30, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1911b8)) // GetStackInt
            return;
    L1911b8:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a430, 0x1911c4)) // GetObjHandle
            return;
    L1911c4:
        r[3] = r[2];
        if (r[3].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x1911ec)) // GetStackFloat
                return;
        L1911ec:
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x20) = f[0];
            r[4] = r[16];
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x191200)) // GetStackFloat
                return;
        L191200:
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x24) = f[0];
            r[4] = r[16];
            if (call.callGuest(8, 0x18a3a0, 0x191210)) // GetStackFloat
                return;
        L191210:
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x28) = f[0];
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x2c) = 0;
            r[4] = r[3];
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x18ac50, 0x191228)) // set_obj_scale
                return;
        L191228:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1911a0, 0x1911b8, 0x1911c4, 0x1911ec, 0x191200, 0x191210, 0x191228);

    // _GET_OBJ_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, get_obj_scale, SetStack.
    DC_ROUTINE(0x191240, "_GET_OBJ_SCALE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x191260: goto L191260;
        case 0x19126c: goto L19126c;
        case 0x1912a8: goto L1912a8;
        case 0x1912bc: goto L1912bc;
        case 0x1912d0: goto L1912d0;
        case 0x1912e0: goto L1912e0;
        default: break;
        }
        call.open(0x40, saves);
        r[16] = r[5];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x191260)) // GetStackInt
            return;
    L191260:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a430, 0x19126c)) // GetObjHandle
            return;
    L19126c:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2] = {};
                goto L1912e4;
            }
            r[4] = r[2];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18ad10, 0x1912a8)) // get_obj_scale
                return;
        L1912a8:
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x30);
            if (call.callGuest(8, 0x18a400, 0x1912bc)) // SetStack
                return;
        L1912bc:
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x34);
            if (call.callGuest(8, 0x18a400, 0x1912d0)) // SetStack
                return;
        L1912d0:
            r[4] = r[17];
            f[12] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x38);
            if (call.callGuest(8, 0x18a400, 0x1912e0)) // SetStack
                return;
        L1912e0:
            r[2].ud[0] = 1;
        }
    L1912e4:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x191240, 0x191260, 0x19126c, 0x1912a8, 0x1912bc, 0x1912d0, 0x1912e0);

    // _SYNC_OBJ_OBJ(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, sync_obj_obj.
    DC_ROUTINE(0x191300, "_SYNC_OBJ_OBJ__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19131c: goto L19131c;
        case 0x191328: goto L191328;
        case 0x19134c: goto L19134c;
        case 0x191358: goto L191358;
        case 0x19137c: goto L19137c;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19131c)) // GetStackInt
            return;
    L19131c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a430, 0x191328)) // GetObjHandle
            return;
    L191328:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x19134c)) // GetStackInt
                return;
        L19134c:
            r[4] = r[2];
            if (call.callGuest(8, 0x18a430, 0x191358)) // GetObjHandle
                return;
        L191358:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L191380;
            }
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x18aea0, 0x19137c)) // sync_obj_obj
                return;
        L19137c:
            r[2].ud[0] = 1;
        }
    L191380:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x191300, 0x19131c, 0x191328, 0x19134c, 0x191358, 0x19137c);

    // _RELEASE_OBJ_OBJ(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, release_obj_obj.
    DC_ROUTINE(0x1913a0, "_RELEASE_OBJ_OBJ__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1913b0: goto L1913b0;
        case 0x1913bc: goto L1913bc;
        case 0x1913dc: goto L1913dc;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x1913b0)) // GetStackInt
            return;
    L1913b0:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a430, 0x1913bc)) // GetObjHandle
            return;
    L1913bc:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x18af60, 0x1913dc)) // release_obj_obj
                return;
        L1913dc:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1913a0, 0x1913b0, 0x1913bc, 0x1913dc);

    // _SET_OBJ_FOG(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, CFrameAttr::CFrameAttr, set_attr_obj.
    DC_ROUTINE(0x1913f0, "_SET_OBJ_FOG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19140c: goto L19140c;
        case 0x191418: goto L191418;
        case 0x19143c: goto L19143c;
        case 0x19144c: goto L19144c;
        case 0x19145c: goto L19145c;
        case 0x191474: goto L191474;
        default: break;
        }
        call.open(0x90, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19140c)) // GetStackInt
            return;
    L19140c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a430, 0x191418)) // GetObjHandle
            return;
    L191418:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x127d40, 0x19143c)) // C::__ct
                return;
        L19143c:
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x19144c)) // GetStackInt
                return;
        L19144c:
            DC_MEMBER(FrameAttributes, renderByte, call.ram, call.sp() + 0x3c) = static_cast<uint8_t>(r[2].uw[0]);
            r[4] = r[17];
            if (call.callGuest(8, 0x18a350, 0x19145c)) // GetStackInt
                return;
        L19145c:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[6] = r[2];
            r[7].ud[0] = 0x40;
            if (call.callGuest(8, 0x18afd0, 0x191474)) // set_attr_obj
                return;
        L191474:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1913f0, 0x19140c, 0x191418, 0x19143c, 0x19144c, 0x19145c, 0x191474);

    // _GET_TALKNPC_INFO_ID(RS_STACKDATA *, int): it calls EdNowTalkCharaInfoID, SetStack.
    DC_ROUTINE(0x191490, "_GET_TALKNPC_INFO_ID__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1914bc: goto L1914bc;
        case 0x1914cc: goto L1914cc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (sd(r[5].ud[0]) <= 0)
        {
            r[2] = {};
        }
        else
        {
            if (call.callGuest(8, 0x199080, 0x1914bc)) // EdNowTalkCharaInfoID
                return;
        L1914bc:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x18a3e0, 0x1914cc)) // SetStack
                return;
        L1914cc:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x191490, 0x1914bc, 0x1914cc);

    // _GET_TALKNPC_ID(RS_STACKDATA *, int): it calls SetStack.
    DC_ROUTINE(0x1914f0, "_GET_TALKNPC_ID__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x19151c: goto L19151c;
        default: break;
        }
        call.open(0x10, saves);
        if (sd(r[5].ud[0]) <= 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[5].ud[0] = sx(edEventInfo(call.ram).talkNpc);
            if (call.callGuest(8, 0x18a3e0, 0x19151c)) // SetStack
                return;
        L19151c:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1914f0, 0x19151c);

    // _GET_TALKNPC_STATUS(RS_STACKDATA *, int): it calls SetStack.
    DC_ROUTINE(0x191530, "_GET_TALKNPC_STATUS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x191590: goto L191590;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(edEventInfo(call.ram).talkNpc);
        r[5] = {};
        if (sd(r[3].ud[0]) >= 0)
        {
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).villagerCount);
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx((r[3].uw[0] << 5) + r[3].uw[0]);
                r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
                r[1].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(edEventInfo(call.ram).villagers + r[3].uw[0]);
                r[5].ud[0] = sx(word(call, r[2].uw[0] + 0x147c));
            }
        }
        if (call.callGuest(8, 0x18a3e0, 0x191590)) // SetStack
            return;
    L191590:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x191530, 0x191590);

    // _SET_TALK_CAMERA(RS_STACKDATA *, int): it calls GetStackInt, sceVu0SubVector, atan2f, sceVu0AddVector,
    // sceVu0ScaleVector, CCameraFollow::FollowOff, CCamera::SetNextRef, CCamera::SetRef and others.
    DC_ROUTINE(0x1915b0, "_SET_TALK_CAMERA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1915d0: goto L1915d0;
        case 0x1915f0: goto L1915f0;
        case 0x19162c: goto L19162c;
        case 0x191678: goto L191678;
        case 0x191688: goto L191688;
        case 0x1916a0: goto L1916a0;
        case 0x1916b8: goto L1916b8;
        case 0x1916f0: goto L1916f0;
        case 0x19170c: goto L19170c;
        case 0x19171c: goto L19171c;
        case 0x191728: goto L191728;
        case 0x19173c: goto L19173c;
        case 0x19175c: goto L19175c;
        case 0x191770: goto L191770;
        case 0x191788: goto L191788;
        case 0x1917ac: goto L1917ac;
        case 0x1917c4: goto L1917c4;
        case 0x1917d4: goto L1917d4;
        case 0x1917e4: goto L1917e4;
        default: break;
        }
        call.open(0x130, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        if (call.callGuest(8, 0x18a350, 0x1915d0)) // GetStackInt
            return;
    L1915d0:
        r[16] = r[2];
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).player);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[4].uw[0]) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x1915f0))
            return;
    L1915f0:
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(edEventInfo(call.ram).talkNpc);
        r[3].ud[0] = sx((r[3].uw[0] << 5) + r[3].uw[0]);
        r[3].ud[0] = sx((r[3].uw[0] + (r[3].uw[0] << 2)) << 5);
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).villagers);
        r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_MEMBER(CNPCharacter, vtable, call.ram, r[4].uw[0] + 0xa0) + 0xa0));
        if (call.callGuest(8, r[25].uw[0], 0x19162c))
            return;
    L19162c:
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).villagers);
        r[1].ud[0] = 0x1d40000;
        r[3].ud[0] = sx(edEventInfo(call.ram).talkNpc);
        r[3].ud[0] = sx((r[3].uw[0] << 5) + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, (((r[3].uw[0] + (r[3].uw[0] << 2)) << 5) + r[4].uw[0]) + 0x147c));
        if (r[2].ud[0] == 0)
        {
            r[16] = {};
        }
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5].ud[0] = sx(call.sp() + 0x60);
        r[6].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x1217b8, 0x191678)) // sceVu0SubVector
            return;
    L191678:
        f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70);
        f[13] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78);
        if (call.callGuest(8, 0x11dd40, 0x191688)) // atan2f
            return;
    L191688:
        f[20] = f[0];
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5].ud[0] = sx(call.sp() + 0x50);
        r[6].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x1217a0, 0x1916a0)) // sceVu0AddVector
            return;
    L1916a0:
        r[2].ud[0] = 0x3f000000;
        f[12] = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x80);
        r[5] = r[4];
        if (call.callGuest(8, 0x1217e8, 0x1916b8)) // sceVu0ScaleVector
            return;
    L1916b8:
        r[18].ud[0] = sx(call.sp() + 0x84);
        f[1] = DC_MEMBER(FVector, y, call.ram, r[18].uw[0]);
        r[2].ud[0] = 0x41700000;
        f[0] = bozo::fadd(call.ctx, f[1], r[2].uw[0]);
        DC_MEMBER(FVector, y, call.ram, r[18].uw[0]) = f[0];
        r[1].ud[0] = 0x1d40000;
        r[17].ud[0] = sx(edEventInfo(call.ram).camera);
        if (r[17].ud[0] != 0)
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x124b10, 0x1916f0)) // CCamera::FollowOff
                return;
        L1916f0:
            r[4] = r[17];
            r[5] = {};
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80);
            f[13] = DC_MEMBER(FVector, y, call.ram, r[18].uw[0]);
            f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x88);
            if (call.callGuest(8, 0x124380, 0x19170c)) // CCamera::SetNextRef
                return;
        L19170c:
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x80);
            if (call.callGuest(8, 0x124310, 0x19171c)) // CCamera::SetRef
                return;
        }
    L19171c:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x1218a8, 0x191728)) // sceVu0UnitMatrix
            return;
    L191728:
        r[4].ud[0] = sx(call.sp() + 0xa0);
        r[5] = r[4];
        f[12] = f[20];
        if (call.callGuest(8, 0x121a98, 0x19173c)) // sceVu0RotMatrixY
            return;
    L19173c:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x270000;
        r[2].ud[0] = 0x269bc0;
        r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x121588, 0x19175c)) // sceVu0ApplyMatrix
            return;
    L19175c:
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0x80);
        r[6] = r[4];
        if (call.callGuest(8, 0x1217a0, 0x191770)) // sceVu0AddVector
            return;
    L191770:
        if (r[17].ud[0] != 0)
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x90);
            if (call.callGuest(8, 0x124290, 0x191788)) // CCamera::SetPos
                return;
        }
    L191788:
        if (r[17].ud[0] != 0)
        {
            r[4] = r[17];
            r[5] = {};
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90);
            f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94);
            f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x98);
            if (call.callGuest(8, 0x1242d0, 0x1917ac)) // CCamera::SetNextPos
                return;
        }
    L1917ac:
        if (r[17].ud[0] != 0)
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0xe0);
            if (call.callGuest(8, 0x1243e0, 0x1917c4)) // CCamera::GetCameraMatrix
                return;
        L1917c4:
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x120);
            if (call.callGuest(8, 0x124670, 0x1917d4)) // CCamera::GetPos
                return;
        L1917d4:
            r[4].ud[0] = sx(call.sp() + 0xe0);
            r[5].ud[0] = sx(call.sp() + 0x120);
            if (call.callGuest(8, 0x12dfa0, 0x1917e4)) // MGSetViewMatrix
                return;
        }
    L1917e4:
        r[2].ud[0] = 1;
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x130, saves);
    }
    DC_RESUMES(0x1915b0, 0x1915d0, 0x1915f0, 0x19162c, 0x191678, 0x191688, 0x1916a0, 0x1916b8, 0x1916f0, 0x19170c,
               0x19171c, 0x191728, 0x19173c, 0x19175c, 0x191770, 0x191788, 0x1917ac, 0x1917c4, 0x1917d4, 0x1917e4);

    // _SET_TALK_MES(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x191810, "_SET_TALK_MES__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x191838: goto L191838;
        case 0x191894: goto L191894;
        case 0x19186c: goto L19186c;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[5] = {};
        goto L191854;
        for (;;)
        {
        L191838:
            r[4].ud[0] = sx(0xffffffff);
            r[3].ud[0] = sx(r[5].uw[0] << 2);
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(0x1d3d434u + r[3].uw[0]);
            DC_ELEMENT(EdEventInfo, talkMes, call.ram, r[2].uw[0]) = r[4].uw[0];
            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
        L191854:
            r[2].ud[0] = sd(r[5].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x191838))
                return;
        }
        r[16] = {};
        goto L1918ac;
    L19186c:
        r[2].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x191894)) // GetStackInt
                return;
        L191894:
            r[4].ud[0] = sx(r[16].uw[0] << 2);
            r[3].ud[0] = 0x1d40000;
            r[3].ud[0] = sx(0x1d3d434u + r[4].uw[0]);
            DC_ELEMENT(EdEventInfo, talkMes, call.ram, r[3].uw[0]) = r[2].uw[0];
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1918ac:
            r[2].ud[0] = sd(r[16].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x19186c))
                    return;
                goto L19186c;
            }
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x191810, 0x191838, 0x191894, 0x19186c);

    // _SET_TALK_SELECT_MES(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x1918e0, "_SET_TALK_SELECT_MES__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1918f8: goto L1918f8;
        case 0x19190c: goto L19190c;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1918f8)) // GetStackInt
            return;
    L1918f8:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).talkSelect = r[2].uw[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x18a350, 0x19190c)) // GetStackInt
            return;
    L19190c:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).talkSelectPage = r[2].uw[0];
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1918e0, 0x1918f8, 0x19190c);

    // _EVERY_TALK_EVENT(RS_STACKDATA *, int): it calls GetStackInt, GetNPC.
    DC_ROUTINE(0x191930, "_EVERY_TALK_EVENT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x191954: goto L191954;
        case 0x191994: goto L191994;
        case 0x1919ac: goto L1919ac;
        case 0x1919a4: goto L1919a4;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x191954)) // GetStackInt
            return;
    L191954:
        r[16] = r[2];
        if (sd(r[16].ud[0]) >= 0)
        {
            r[2].ud[0] = sd(r[16].ud[0]) < 16 ? 1 : 0;
            if (r[2].ud[0] != 0)
                goto L191978;
        }
        r[2] = {};
        goto L1919d8;
    L191978:
        r[5].ud[0] = sx(r[16].uw[0] + 0x104);
        r[1].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4] = r[18];
            if (call.callGuest(8, 0x18a350, 0x191994)) // GetStackInt
                return;
        L191994:
            r[5] = r[2];
        }
        r[4] = {};
        goto L1919c0;
        for (;;)
        {
        L1919a4:
            if (call.callGuest(8, 0x18b1c0, 0x1919ac)) // GetNPC
                return;
        L1919ac:
            r[3].ud[0] = sx(DC_FIELD(CNPCharacter, talkInfo, call.ram, r[2].uw[0]));
            if (r[3].ud[0] == r[16].ud[0])
            {
                DC_FIELD(CNPCharacter, word1490, call.ram, r[2].uw[0]) = r[5].uw[0];
            }
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1919c0:
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sd(r[4].ud[0]) < sd(sx(edEventInfo(call.ram).villagerCount)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1919a4))
                return;
        }
        r[2].ud[0] = 1;
    L1919d8:
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x191930, 0x191954, 0x191994, 0x1919ac, 0x1919a4);

    // GetCamera(): it calls CCameraFollow::FollowOff.
    DC_ROUTINE(0x191a00, "GetCamera__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x191a34: goto L191a34;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(edEventInfo(call.ram).camera);
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            if (call.callGuest(8, 0x124b10, 0x191a34)) // CCamera::FollowOff
                return;
        L191a34:
            r[2] = r[16];
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x191a00, 0x191a34);

    // _GET_CAMERA_POS(RS_STACKDATA *, int): it calls CCamera::GetPos, SetPosition.
    DC_ROUTINE(0x191c10, "_GET_CAMERA_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x191c60: goto L191c60;
        case 0x191c70: goto L191c70;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[1].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).camera);
            if (r[4].ud[0] == 0)
            {
                r[2] = {};
                goto L191c74;
            }
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x124670, 0x191c60)) // CCamera::GetPos
                return;
        L191c60:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x18b650, 0x191c70)) // SetPosition
                return;
        L191c70:
            r[2].ud[0] = 1;
        }
    L191c74:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x191c10, 0x191c60, 0x191c70);

    // _GET_CAMERA_REF(RS_STACKDATA *, int): it calls CCamera::GetRef, SetPosition.
    DC_ROUTINE(0x191d20, "_GET_CAMERA_REF__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x191d70: goto L191d70;
        case 0x191d80: goto L191d80;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[1].ud[0] = sd(r[5].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[1].ud[0] = 0x1d40000;
            r[4].ud[0] = sx(edEventInfo(call.ram).camera);
            if (r[4].ud[0] == 0)
            {
                r[2] = {};
                goto L191d84;
            }
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x1246a0, 0x191d70)) // CCamera::GetRef
                return;
        L191d70:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x20);
            if (call.callGuest(8, 0x18b650, 0x191d80)) // SetPosition
                return;
        L191d80:
            r[2].ud[0] = 1;
        }
    L191d84:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x191d20, 0x191d70, 0x191d80);

    // _SET_CAMERA_SPEED(RS_STACKDATA *, int): it calls GetStackInt, CCamera::SetSpeed.
    DC_ROUTINE(0x191da0, "_SET_CAMERA_SPEED__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x191dd0: goto L191dd0;
        case 0x191de8: goto L191de8;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(edEventInfo(call.ram).camera);
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            if (call.callGuest(8, 0x18a350, 0x191dd0)) // GetStackInt
                return;
        L191dd0:
            f[0] = r[2].uw[0];
            f[12] = bozo::ps2f::fromInt(f[0]);
            r[4] = r[16];
            if (call.callGuest(8, 0x124650, 0x191de8)) // CCamera::SetSpeed
                return;
        L191de8:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x191da0, 0x191dd0, 0x191de8);

    // _ADD_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::AddAngle, CCameraFollow::FollowOn.
    DC_ROUTINE(0x191ff0, "_ADD_CAMERA_ANGLE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x192020: goto L192020;
        case 0x192030: goto L192030;
        case 0x19203c: goto L19203c;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(edEventInfo(call.ram).camera);
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            if (call.callGuest(8, 0x18a3a0, 0x192020)) // GetStackFloat
                return;
        L192020:
            r[4] = r[16];
            f[12] = f[0];
            if (call.callGuest(8, 0x124b50, 0x192030)) // CCameraFollow::AddAngle
                return;
        L192030:
            r[4] = r[16];
            if (call.callGuest(8, 0x124b00, 0x19203c)) // CCamera::FollowOn
                return;
        L19203c:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x191ff0, 0x192020, 0x192030, 0x19203c);

    // _ADD_CAMERA_HEIGHT(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::AddHeight,
    // CCameraFollow::FollowOn.
    DC_ROUTINE(0x192060, "_ADD_CAMERA_HEIGHT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x192090: goto L192090;
        case 0x1920a0: goto L1920a0;
        case 0x1920ac: goto L1920ac;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(edEventInfo(call.ram).camera);
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            if (call.callGuest(8, 0x18a3a0, 0x192090)) // GetStackFloat
                return;
        L192090:
            r[4] = r[16];
            f[12] = f[0];
            if (call.callGuest(8, 0x124bd0, 0x1920a0)) // CCameraFollow::AddHeight
                return;
        L1920a0:
            r[4] = r[16];
            if (call.callGuest(8, 0x124b00, 0x1920ac)) // CCamera::FollowOn
                return;
        L1920ac:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x192060, 0x192090, 0x1920a0, 0x1920ac);

    // _ADD_CAMERA_DIST(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::AddDistance,
    // CCameraFollow::FollowOn.
    DC_ROUTINE(0x1920d0, "_ADD_CAMERA_DIST__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x192100: goto L192100;
        case 0x192110: goto L192110;
        case 0x19211c: goto L19211c;
        default: break;
        }
        call.open(0x20, saves);
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(edEventInfo(call.ram).camera);
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            if (call.callGuest(8, 0x18a3a0, 0x192100)) // GetStackFloat
                return;
        L192100:
            r[4] = r[16];
            f[12] = f[0];
            if (call.callGuest(8, 0x124b90, 0x192110)) // CCameraFollow::AddDistance
                return;
        L192110:
            r[4] = r[16];
            if (call.callGuest(8, 0x124b00, 0x19211c)) // CCamera::FollowOn
                return;
        L19211c:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1920d0, 0x192100, 0x192110, 0x19211c);

    // _SET_PROJECTION(RS_STACKDATA *, int): it calls GetStackFloat.
    DC_ROUTINE(0x1921d0, "_SET_PROJECTION__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1921e0: goto L1921e0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a3a0, 0x1921e0)) // GetStackFloat
            return;
    L1921e0:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).projection = f[0];
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1921d0, 0x1921e0);

    // _ITEM_GET_CAMERA(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::FollowOff, GetChara,
    // sceVu0UnitMatrix, sceVu0RotMatrixY, sceVu0CopyVector, sceVu0ApplyMatrix, CCamera::SetPos and others.
    DC_ROUTINE(0x192200, "_ITEM_GET_CAMERA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x192238: goto L192238;
        case 0x19228c: goto L19228c;
        case 0x192298: goto L192298;
        case 0x1922b4: goto L1922b4;
        case 0x1922d4: goto L1922d4;
        case 0x1922e0: goto L1922e0;
        case 0x1922f4: goto L1922f4;
        case 0x192304: goto L192304;
        case 0x192340: goto L192340;
        case 0x192354: goto L192354;
        case 0x192364: goto L192364;
        case 0x192380: goto L192380;
        case 0x192390: goto L192390;
        case 0x1923ac: goto L1923ac;
        default: break;
        }
        call.open(0xc0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[1].ud[0] = 0x1d40000;
        r[16].ud[0] = sx(edEventInfo(call.ram).camera);
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            if (call.callGuest(8, 0x18a3a0, 0x192238)) // GetStackFloat
                return;
        L192238:
            f[20] = f[0];
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L192260;
            }
            r[2].ud[0] = 1;
            goto L1923b0;
        L192260:
            r[2].ud[0] = 0x41200000;
            f[0] = r[2].uw[0];
            {
                const bool c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L192280;
            }
            f[20] = f[0];
        L192280:
            r[4] = r[16];
            if (call.callGuest(8, 0x124b10, 0x19228c)) // CCamera::FollowOff
                return;
        L19228c:
            r[4].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x18b210, 0x192298)) // GetChara
                return;
        L192298:
            r[17] = r[2];
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[2].uw[0]) + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x1922b4))
                return;
        L1922b4:
            r[2].ud[0] = 0x3f800000;
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x4c) = r[2].uw[0];
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getRotationPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[17].uw[0]) + 0x58));
            if (call.callGuest(8, r[25].uw[0], 0x1922d4))
                return;
        L1922d4:
            r[4].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x1218a8, 0x1922e0)) // sceVu0UnitMatrix
                return;
        L1922e0:
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5] = r[4];
            f[12] = word(call, call.sp() + 0x54);
            if (call.callGuest(8, 0x121a98, 0x1922f4)) // sceVu0RotMatrixY
                return;
        L1922f4:
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x121830, 0x192304)) // sceVu0CopyVector
                return;
        L192304:
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x269bf0;
            r[4].ud[0] = sx(call.sp() + 0xa0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[4].uw[0], &r[2]);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0xa8) = f[20];
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x269c00;
            r[3].ud[0] = sx(call.sp() + 0xb0);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6] = r[4];
            if (call.callGuest(8, 0x121588, 0x192340)) // sceVu0ApplyMatrix
                return;
        L192340:
            r[4].ud[0] = sx(call.sp() + 0xb0);
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6] = r[4];
            if (call.callGuest(8, 0x121588, 0x192354)) // sceVu0ApplyMatrix
                return;
        L192354:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x124290, 0x192364)) // CCamera::SetPos
                return;
        L192364:
            r[4] = r[16];
            r[5] = {};
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0);
            f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4);
            f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xa8);
            if (call.callGuest(8, 0x1242d0, 0x192380)) // CCamera::SetNextPos
                return;
        L192380:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0xb0);
            if (call.callGuest(8, 0x124310, 0x192390)) // CCamera::SetRef
                return;
        L192390:
            r[4] = r[16];
            r[5] = {};
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0);
            f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4);
            f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xb8);
            if (call.callGuest(8, 0x124380, 0x1923ac)) // CCamera::SetNextRef
                return;
        L1923ac:
            r[2].ud[0] = 1;
        }
    L1923b0:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x192200, 0x192238, 0x19228c, 0x192298, 0x1922b4, 0x1922d4, 0x1922e0, 0x1922f4, 0x192304, 0x192340,
               0x192354, 0x192364, 0x192380, 0x192390, 0x1923ac);

    // _SET_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetCamera, GetStackFloat, AngleLimit, GetLocalRotY,
    // CCamera::GetPos, CCamera::GetRef, sceVu0SubVector, DistVector and others.
    DC_ROUTINE(0x1923d0, "_SET_CAMERA_ANGLE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x192400: goto L192400;
        case 0x192428: goto L192428;
        case 0x192434: goto L192434;
        case 0x192444: goto L192444;
        case 0x192458: goto L192458;
        case 0x192468: goto L192468;
        case 0x19247c: goto L19247c;
        case 0x192498: goto L192498;
        case 0x1924b8: goto L1924b8;
        case 0x1924c4: goto L1924c4;
        case 0x1924ec: goto L1924ec;
        case 0x192500: goto L192500;
        case 0x192514: goto L192514;
        case 0x192528: goto L192528;
        case 0x19253c: goto L19253c;
        case 0x192570: goto L192570;
        default: break;
        }
        call.open(0x110, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        if (call.callGuest(8, 0x191a00, 0x192400)) // GetCamera
            return;
    L192400:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x192428)) // GetStackFloat
                return;
        L192428:
            f[12] = f[0];
            if (call.callGuest(8, 0x123be0, 0x192434)) // AngleLimit
                return;
        L192434:
            f[20] = f[0];
            f[12] = f[20];
            if (call.callGuest(8, 0x18b560, 0x192444)) // GetLocalRotY
                return;
        L192444:
            f[20] = f[0];
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x124670, 0x192458)) // CCamera::GetPos
                return;
        L192458:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x1246a0, 0x192468)) // CCamera::GetRef
                return;
        L192468:
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x1217b8, 0x19247c)) // sceVu0SubVector
                return;
        L19247c:
            r[2].ud[0] = 1;
            if (r[17].ud[0] == r[2].ud[0])
            {
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x74) = 0;
            }
            r[4].ud[0] = sx(call.sp() + 0x70);
            if (call.callGuest(8, 0x123560, 0x192498)) // DistVector
                return;
        L192498:
            f[21] = f[0];
            f[22] = 0;
            r[2].ud[0] = 2;
            if (r[17].ud[0] == r[2].ud[0])
            {
                r[4] = r[18];
                if (call.callGuest(8, 0x18a3a0, 0x1924b8)) // GetStackFloat
                    return;
            L1924b8:
                f[12] = f[0];
                if (call.callGuest(8, 0x123be0, 0x1924c4)) // AngleLimit
                    return;
            L1924c4:
                f[22] = f[0];
            }
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x269c10;
            r[3].ud[0] = sx(call.sp() + 0x80);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x88) = f[21];
            r[4].ud[0] = sx(call.sp() + 0x90);
            if (call.callGuest(8, 0x1218a8, 0x1924ec)) // sceVu0UnitMatrix
                return;
        L1924ec:
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = sx(call.sp() + 0x90);
            f[12] = f[22];
            if (call.callGuest(8, 0x1219f0, 0x192500)) // sceVu0RotMatrixX
                return;
        L192500:
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5] = r[4];
            f[12] = f[20];
            if (call.callGuest(8, 0x121a98, 0x192514)) // sceVu0RotMatrixY
                return;
        L192514:
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[5].ud[0] = sx(call.sp() + 0xd0);
            r[6] = r[4];
            if (call.callGuest(8, 0x121588, 0x192528)) // sceVu0ApplyMatrix
                return;
        L192528:
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[5] = r[4];
            r[6].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x1217a0, 0x19253c)) // sceVu0AddVector
                return;
        L19253c:
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80);
            f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x88);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x68) = f[0];
            r[2].ud[0] = 2;
            if (r[17].ud[0] == r[2].ud[0])
            {
                f[0] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84);
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64) = f[0];
            }
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x124310, 0x192570)) // CCamera::SetRef
                return;
        L192570:
            r[2].ud[0] = 1;
        }
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x110, saves);
    }
    DC_RESUMES(0x1923d0, 0x192400, 0x192428, 0x192434, 0x192444, 0x192458, 0x192468, 0x19247c, 0x192498, 0x1924b8,
               0x1924c4, 0x1924ec, 0x192500, 0x192514, 0x192528, 0x19253c, 0x192570);

    // _GET_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetCamera, CCamera::GetPos, CCamera::GetRef, sceVu0SubVector,
    // DistVector, sceVu0Normalize, atan2f, GetLocalRotY and others.
    DC_ROUTINE(0x1925a0, "_GET_CAMERA_ANGLE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1925cc: goto L1925cc;
        case 0x1925f4: goto L1925f4;
        case 0x192604: goto L192604;
        case 0x192618: goto L192618;
        case 0x192640: goto L192640;
        case 0x192654: goto L192654;
        case 0x192664: goto L192664;
        case 0x192678: goto L192678;
        case 0x192690: goto L192690;
        case 0x1926a4: goto L1926a4;
        case 0x1926c0: goto L1926c0;
        default: break;
        }
        call.open(0x90, saves);
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[18] = r[4];
        r[17] = r[5];
        if (call.callGuest(8, 0x191a00, 0x1925cc)) // GetCamera
            return;
    L1925cc:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x124670, 0x1925f4)) // CCamera::GetPos
                return;
        L1925f4:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x1246a0, 0x192604)) // CCamera::GetRef
                return;
        L192604:
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5].ud[0] = sx(call.sp() + 0x60);
            r[6].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x1217b8, 0x192618)) // sceVu0SubVector
                return;
        L192618:
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x84) = 0;
            f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78);
            r[16].ud[0] = sx(call.sp() + 0x88);
            DC_MEMBER(FVector, z, call.ram, r[16].uw[0]) = f[0];
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x8c) = 0;
            r[4].ud[0] = sx(call.sp() + 0x80);
            if (call.callGuest(8, 0x123560, 0x192640)) // DistVector
                return;
        L192640:
            f[20] = f[0];
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[5] = r[4];
            if (call.callGuest(8, 0x121648, 0x192654)) // sceVu0Normalize
                return;
        L192654:
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x80);
            f[13] = DC_MEMBER(FVector, z, call.ram, r[16].uw[0]);
            if (call.callGuest(8, 0x11dd40, 0x192664)) // atan2f
                return;
        L192664:
            f[21] = f[0];
            f[12] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0x74);
            f[13] = f[20];
            if (call.callGuest(8, 0x11dd40, 0x192678)) // atan2f
                return;
        L192678:
            f[1] = f[0] ^ 0x80000000;
            if (sd(r[17].ud[0]) > 0)
            {
                f[12] = f[21];
                if (call.callGuest(8, 0x18b560, 0x192690)) // GetLocalRotY
                    return;
            L192690:
                r[4] = r[18];
                r[18].ud[0] = sx(r[4].uw[0] + 0x8);
                f[12] = f[0];
                if (call.callGuest(8, 0x18a400, 0x1926a4)) // SetStack
                    return;
            }
        L1926a4:
            r[2].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[18];
                f[12] = f[1];
                if (call.callGuest(8, 0x18a400, 0x1926c0)) // SetStack
                    return;
            }
        L1926c0:
            r[2].ud[0] = 1;
        }
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x1925a0, 0x1925cc, 0x1925f4, 0x192604, 0x192618, 0x192640, 0x192654, 0x192664, 0x192678, 0x192690,
               0x1926a4, 0x1926c0);

    // _SET_CAMERA_ROTATE(RS_STACKDATA *, int): it calls GetCamera, GetStackFloat, AngleLimit, GetWorldRotY,
    // CCamera::GetPos, CCamera::GetRef, sceVu0SubVector, DistVector and others.
    DC_ROUTINE(0x1926f0, "_SET_CAMERA_ROTATE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x192710: goto L192710;
        case 0x192734: goto L192734;
        case 0x192740: goto L192740;
        case 0x192750: goto L192750;
        case 0x192764: goto L192764;
        case 0x192774: goto L192774;
        case 0x192788: goto L192788;
        case 0x192798: goto L192798;
        case 0x1927bc: goto L1927bc;
        case 0x1927d0: goto L1927d0;
        case 0x1927e4: goto L1927e4;
        case 0x1927f8: goto L1927f8;
        case 0x192818: goto L192818;
        default: break;
        }
        call.open(0x100, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[4];
        if (call.callGuest(8, 0x191a00, 0x192710)) // GetCamera
            return;
    L192710:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3a0, 0x192734)) // GetStackFloat
                return;
        L192734:
            f[12] = f[0];
            if (call.callGuest(8, 0x123be0, 0x192740)) // AngleLimit
                return;
        L192740:
            f[20] = f[0];
            f[12] = f[20];
            if (call.callGuest(8, 0x18b480, 0x192750)) // GetWorldRotY
                return;
        L192750:
            f[20] = f[0];
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x124670, 0x192764)) // CCamera::GetPos
                return;
        L192764:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x1246a0, 0x192774)) // CCamera::GetRef
                return;
        L192774:
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[6].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x1217b8, 0x192788)) // sceVu0SubVector
                return;
        L192788:
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x64) = 0;
            r[4].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x123560, 0x192798)) // DistVector
                return;
        L192798:
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x269c20;
            r[3].ud[0] = sx(call.sp() + 0x70);
            lq(call.ram, r[2].uw[0], &r[2]);
            sq(call.ram, r[3].uw[0], &r[2]);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78) = f[0];
            r[4].ud[0] = sx(call.sp() + 0x80);
            if (call.callGuest(8, 0x1218a8, 0x1927bc)) // sceVu0UnitMatrix
                return;
        L1927bc:
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[5].ud[0] = sx(call.sp() + 0x80);
            f[12] = f[20];
            if (call.callGuest(8, 0x121a98, 0x1927d0)) // sceVu0RotMatrixY
                return;
        L1927d0:
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5].ud[0] = sx(call.sp() + 0xc0);
            r[6] = r[4];
            if (call.callGuest(8, 0x121588, 0x1927e4)) // sceVu0ApplyMatrix
                return;
        L1927e4:
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[5] = r[4];
            r[6].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x1217a0, 0x1927f8)) // sceVu0AddVector
                return;
        L1927f8:
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70);
            f[0] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78);
            DC_MEMBER(FVector, z, call.ram, call.sp() + 0x48) = f[0];
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x124290, 0x192818)) // CCamera::SetPos
                return;
        L192818:
            r[2].ud[0] = 1;
        }
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x100, saves);
    }
    DC_RESUMES(0x1926f0, 0x192710, 0x192734, 0x192740, 0x192750, 0x192764, 0x192774, 0x192788, 0x192798, 0x1927bc,
               0x1927d0, 0x1927e4, 0x1927f8, 0x192818);

    // _GET_CAMERA_ROTATE(RS_STACKDATA *, int): it calls GetCamera, CCamera::GetPos, CCamera::GetRef, sceVu0SubVector,
    // atan2f, GetLocalRotY, SetStack.
    DC_ROUTINE(0x192840, "_GET_CAMERA_ROTATE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19285c: goto L19285c;
        case 0x192884: goto L192884;
        case 0x192894: goto L192894;
        case 0x1928a8: goto L1928a8;
        case 0x1928b8: goto L1928b8;
        case 0x1928c4: goto L1928c4;
        case 0x1928d4: goto L1928d4;
        default: break;
        }
        call.open(0x60, saves);
        r[17] = r[4];
        if (call.callGuest(8, 0x191a00, 0x19285c)) // GetCamera
            return;
    L19285c:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x124670, 0x192884)) // CCamera::GetPos
                return;
        L192884:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x1246a0, 0x192894)) // CCamera::GetRef
                return;
        L192894:
            r[4].ud[0] = sx(call.sp() + 0x50);
            r[5].ud[0] = sx(call.sp() + 0x30);
            r[6].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x1217b8, 0x1928a8)) // sceVu0SubVector
                return;
        L1928a8:
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x50);
            f[13] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x58);
            if (call.callGuest(8, 0x11dd40, 0x1928b8)) // atan2f
                return;
        L1928b8:
            f[12] = f[0];
            if (call.callGuest(8, 0x18b560, 0x1928c4)) // GetLocalRotY
                return;
        L1928c4:
            r[4] = r[17];
            f[12] = f[0];
            if (call.callGuest(8, 0x18a400, 0x1928d4)) // SetStack
                return;
        L1928d4:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x192840, 0x19285c, 0x192884, 0x192894, 0x1928a8, 0x1928b8, 0x1928c4, 0x1928d4);

    // _RESET_CAMERA(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x1928f0, "_RESET_CAMERA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x192900: goto L192900;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x192900)) // GetStackInt
            return;
    L192900:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).resetCamera = r[2].uw[0];
        f[0] = gpWord(call, -0x7ed8);
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).resetCameraAngle = f[0];
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1928f0, 0x192900);

    // _RESET_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetStackFloat, AngleLimit.
    DC_ROUTINE(0x192930, "_RESET_CAMERA_ANGLE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x19294c: goto L19294c;
        case 0x192958: goto L192958;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).resetCamera = r[2].uw[0];
        if (call.callGuest(8, 0x18a3a0, 0x19294c)) // GetStackFloat
            return;
    L19294c:
        f[12] = f[0];
        if (call.callGuest(8, 0x123be0, 0x192958)) // AngleLimit
            return;
    L192958:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).resetCameraAngle = f[0];
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x192930, 0x19294c, 0x192958);

    // _SET_CAMERA_ROLL(RS_STACKDATA *, int): it calls GetCamera, GetStackFloat, CCamera::SetRoll.
    DC_ROUTINE(0x192b70, "_SET_CAMERA_ROLL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x192b88: goto L192b88;
        case 0x192bac: goto L192bac;
        case 0x192bbc: goto L192bbc;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x191a00, 0x192b88)) // GetCamera
            return;
    L192b88:
        r[3] = r[2];
        if (r[3].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            if (call.callGuest(8, 0x18a3a0, 0x192bac)) // GetStackFloat
                return;
        L192bac:
            r[4] = r[3];
            f[12] = f[0];
            if (call.callGuest(8, 0x124660, 0x192bbc)) // CCamera::SetRoll
                return;
        L192bbc:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x192b70, 0x192b88, 0x192bac, 0x192bbc);

    // _GET_CAMERA_ROLL(RS_STACKDATA *, int): it calls GetCamera, CCamera::GetRoll, SetStack.
    DC_ROUTINE(0x192be0, "_GET_CAMERA_ROLL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x192bf8: goto L192bf8;
        case 0x192c18: goto L192c18;
        case 0x192c28: goto L192c28;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x191a00, 0x192bf8)) // GetCamera
            return;
    L192bf8:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x1246e0, 0x192c18)) // CCamera::GetRoll
                return;
        L192c18:
            r[4] = r[16];
            f[12] = f[0];
            if (call.callGuest(8, 0x18a400, 0x192c28)) // SetStack
                return;
        L192c28:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x192be0, 0x192bf8, 0x192c18, 0x192c28);

    // _FADE_IN(RS_STACKDATA *, int): it calls GetStackInt, EdFadeIn.
    DC_ROUTINE(0x192c40, "_FADE_IN__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x192c6c: goto L192c6c;
        case 0x192c98: goto L192c98;
        case 0x192cac: goto L192cac;
        case 0x192cbc: goto L192cbc;
        case 0x192cec: goto L192cec;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[5];
        r[20].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x192c6c)) // GetStackInt
            return;
    L192c6c:
        r[18] = r[2];
        r[2] = {};
        r[17] = {};
        r[16] = {};
        r[3].ud[0] = 4;
        if (r[19].ud[0] == r[3].ud[0])
        {
            r[4] = r[20];
            r[20].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x192c98)) // GetStackInt
                return;
        L192c98:
            r[16] = r[2];
            r[4] = r[20];
            r[20].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x192cac)) // GetStackInt
                return;
        L192cac:
            r[17] = r[2];
            r[4] = r[20];
            if (call.callGuest(8, 0x18a350, 0x192cbc)) // GetStackInt
                return;
        }
    L192cbc:
        f[12] = bozo::ps2f::fromInt(r[16].uw[0]);
        f[13] = bozo::ps2f::fromInt(r[17].uw[0]);
        f[0] = r[2].uw[0];
        f[14] = bozo::ps2f::fromInt(f[0]);
        r[4] = r[18];
        if (call.callGuest(8, 0x189710, 0x192cec)) // EdFadeIn
            return;
    L192cec:
        r[2].ud[0] = 1;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x192c40, 0x192c6c, 0x192c98, 0x192cac, 0x192cbc, 0x192cec);

    // _FADE_OUT(RS_STACKDATA *, int): it calls GetStackInt, EdFadeOut.
    DC_ROUTINE(0x192d20, "_FADE_OUT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x192d4c: goto L192d4c;
        case 0x192d78: goto L192d78;
        case 0x192d8c: goto L192d8c;
        case 0x192d9c: goto L192d9c;
        case 0x192dcc: goto L192dcc;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[5];
        r[20].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x192d4c)) // GetStackInt
            return;
    L192d4c:
        r[18] = r[2];
        r[2] = {};
        r[17] = {};
        r[16] = {};
        r[3].ud[0] = 4;
        if (r[19].ud[0] == r[3].ud[0])
        {
            r[4] = r[20];
            r[20].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x192d78)) // GetStackInt
                return;
        L192d78:
            r[16] = r[2];
            r[4] = r[20];
            r[20].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x192d8c)) // GetStackInt
                return;
        L192d8c:
            r[17] = r[2];
            r[4] = r[20];
            if (call.callGuest(8, 0x18a350, 0x192d9c)) // GetStackInt
                return;
        }
    L192d9c:
        f[12] = bozo::ps2f::fromInt(r[16].uw[0]);
        f[13] = bozo::ps2f::fromInt(r[17].uw[0]);
        f[0] = r[2].uw[0];
        f[14] = bozo::ps2f::fromInt(f[0]);
        r[4] = r[18];
        if (call.callGuest(8, 0x189790, 0x192dcc)) // EdFadeOut
            return;
    L192dcc:
        r[2].ud[0] = 1;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x192d20, 0x192d4c, 0x192d78, 0x192d8c, 0x192d9c, 0x192dcc);

    // _CHECK_FADE(RS_STACKDATA *, int): it calls EdFadeOutCheck, SetStack.
    DC_ROUTINE(0x192e00, "_CHECK_FADE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x192e2c: goto L192e2c;
        case 0x192e3c: goto L192e3c;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (sd(r[5].ud[0]) <= 0)
        {
            r[2] = {};
        }
        else
        {
            if (call.callGuest(8, 0x189810, 0x192e2c)) // EdFadeOutCheck
                return;
        L192e2c:
            r[4] = r[16];
            r[5] = r[2];
            if (call.callGuest(8, 0x18a3e0, 0x192e3c)) // SetStack
                return;
        L192e3c:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x192e00, 0x192e2c, 0x192e3c);

    // _INIT_SPRITE(RS_STACKDATA *, int): it calls CSpriteTable::ClearPointer.
    DC_ROUTINE(0x192e60, "_INIT_SPRITE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x192e78: goto L192e78;
        case 0x192e88: goto L192e88;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d48e70;
        if (call.callGuest(8, 0x12c0f0, 0x192e78)) // CSpriteTable::ClearPointer
            return;
    L192e78:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = 0x1d48f10;
        if (call.callGuest(8, 0x12c0f0, 0x192e88)) // CSpriteTable::ClearPointer
            return;
    L192e88:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x192e60, 0x192e78, 0x192e88);

    // _DRAW_SPRITE(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, CTextureManager::GetTexture,
    // CSpriteTable::AddTable.
    DC_ROUTINE(0x192ea0, "_DRAW_SPRITE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x192ec4: goto L192ec4;
        case 0x192ed8: goto L192ed8;
        case 0x192eec: goto L192eec;
        case 0x192f00: goto L192f00;
        case 0x192f14: goto L192f14;
        case 0x192f28: goto L192f28;
        case 0x192f38: goto L192f38;
        case 0x192f54: goto L192f54;
        case 0x192f90: goto L192f90;
        default: break;
        }
        call.open(0x60, saves);
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x192ec4)) // GetStackInt
            return;
    L192ec4:
        r[16] = r[2];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x192ed8)) // GetStackInt
            return;
    L192ed8:
        r[17] = r[2];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3d0, 0x192eec)) // GetStackString
            return;
    L192eec:
        r[18] = r[2];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x192f00)) // GetStackInt
            return;
    L192f00:
        DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0x50) = r[2].uw[0];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x192f14)) // GetStackInt
            return;
    L192f14:
        DC_MEMBER(ScreenRect, y, call.ram, call.sp() + 0x54) = r[2].uw[0];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x192f28)) // GetStackInt
            return;
    L192f28:
        DC_MEMBER(ScreenRect, width, call.ram, call.sp() + 0x58) = r[2].uw[0];
        r[4] = r[19];
        if (call.callGuest(8, 0x18a350, 0x192f38)) // GetStackInt
            return;
    L192f38:
        DC_MEMBER(ScreenRect, height, call.ram, call.sp() + 0x5c) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[18];
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x192f54)) // CTextureManager::GetTexture
            return;
    L192f54:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[7].ud[0] = sx(r[2].uw[0] + 0x28);
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d48e70;
            r[5] = r[16];
            r[6] = r[17];
            r[8].ud[0] = sx(call.sp() + 0x50);
            r[9] = {};
            r[10] = {};
            if (call.callGuest(8, 0x12bff0, 0x192f90)) // CSpriteTable::AddTable
                return;
        L192f90:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x192ea0, 0x192ec4, 0x192ed8, 0x192eec, 0x192f00, 0x192f14, 0x192f28, 0x192f38, 0x192f54, 0x192f90);

    // _DRAW_BG_SPRITE(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, CTextureManager::GetTexture,
    // CSpriteTable::AddTable.
    DC_ROUTINE(0x192fc0, "_DRAW_BG_SPRITE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x192fe4: goto L192fe4;
        case 0x192ff8: goto L192ff8;
        case 0x19300c: goto L19300c;
        case 0x193020: goto L193020;
        case 0x193034: goto L193034;
        case 0x193048: goto L193048;
        case 0x193058: goto L193058;
        case 0x193074: goto L193074;
        case 0x1930b0: goto L1930b0;
        default: break;
        }
        call.open(0x60, saves);
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x192fe4)) // GetStackInt
            return;
    L192fe4:
        r[16] = r[2];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x192ff8)) // GetStackInt
            return;
    L192ff8:
        r[17] = r[2];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3d0, 0x19300c)) // GetStackString
            return;
    L19300c:
        r[18] = r[2];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x193020)) // GetStackInt
            return;
    L193020:
        DC_MEMBER(ScreenRect, x, call.ram, call.sp() + 0x50) = r[2].uw[0];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x193034)) // GetStackInt
            return;
    L193034:
        DC_MEMBER(ScreenRect, y, call.ram, call.sp() + 0x54) = r[2].uw[0];
        r[4] = r[19];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x193048)) // GetStackInt
            return;
    L193048:
        DC_MEMBER(ScreenRect, width, call.ram, call.sp() + 0x58) = r[2].uw[0];
        r[4] = r[19];
        if (call.callGuest(8, 0x18a350, 0x193058)) // GetStackInt
            return;
    L193058:
        DC_MEMBER(ScreenRect, height, call.ram, call.sp() + 0x5c) = r[2].uw[0];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[5] = r[18];
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x193074)) // CTextureManager::GetTexture
            return;
    L193074:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[7].ud[0] = sx(r[2].uw[0] + 0x28);
            r[2].ud[0] = 0x1d50000;
            r[4].ud[0] = 0x1d48f10;
            r[5] = r[16];
            r[6] = r[17];
            r[8].ud[0] = sx(call.sp() + 0x50);
            r[9] = {};
            r[10] = {};
            if (call.callGuest(8, 0x12bff0, 0x1930b0)) // CSpriteTable::AddTable
                return;
        L1930b0:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x192fc0, 0x192fe4, 0x192ff8, 0x19300c, 0x193020, 0x193034, 0x193048, 0x193058, 0x193074, 0x1930b0);

    // _DRAW_BACK(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat.
    DC_ROUTINE(0x1930e0, "_DRAW_BACK__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x193100: goto L193100;
        case 0x193138: goto L193138;
        case 0x193160: goto L193160;
        case 0x193170: goto L193170;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[5];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x193100)) // GetStackInt
            return;
    L193100:
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).drawBack = r[2].uw[0];
        r[2].ud[0] = 0xffffffffbf800000ull;
        f[1] = r[2].uw[0];
        r[1].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x193138)) // GetStackFloat
                return;
        L193138:
            f[1] = f[0];
        }
        f[0] = f[1];
        f[2] = f[1];
        r[2].ud[0] = 4;
        if (r[16].ud[0] == r[2].ud[0])
        {
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x193160)) // GetStackFloat
                return;
        L193160:
            f[2] = f[0];
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3a0, 0x193170)) // GetStackFloat
                return;
        }
    L193170:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).backR = f[1];
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).backG = f[2];
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).backB = f[0];
        r[2].ud[0] = 1;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1930e0, 0x193100, 0x193138, 0x193160, 0x193170);

    // _DRAW_SHADOW(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x1931b0, "_DRAW_SHADOW__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1931c0: goto L1931c0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x1931c0)) // GetStackInt
            return;
    L1931c0:
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        r[2].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).drawShadow = r[2].uw[0];
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1931b0, 0x1931c0);

    // _SET_CLIP_POINT(RS_STACKDATA *, int): it calls GetPosition, GetStackFloat, sceVu0CopyVector.
    DC_ROUTINE(0x1931f0, "_SET_CLIP_POINT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x193210: goto L193210;
        case 0x193230: goto L193230;
        case 0x193254: goto L193254;
        default: break;
        }
        call.open(0x40, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[16] = r[4];
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x18b5f0, 0x193210)) // GetPosition
            return;
    L193210:
        r[16].ud[0] = sx(r[16].uw[0] + 0x18);
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).ground);
        if (r[2].ud[0] != 0)
        {
            r[4] = r[16];
            if (call.callGuest(8, 0x18a3a0, 0x193230)) // GetStackFloat
                return;
        L193230:
            f[20] = f[0];
            r[1].ud[0] = 0x1d40000;
            r[16].ud[0] = sx(edEventInfo(call.ram).ground);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x5f20;
            r[4].ud[0] = sx(r[16].uw[0] + r[1].uw[0]);
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x121830, 0x193254)) // sceVu0CopyVector
                return;
        L193254:
            r[1].ud[0] = sx(r[16].uw[0] + 0x10000u);
            DC_MEMBER(CEditGround, clipDist, call.ram, r[1].uw[0] + 0x5f2c) = f[20];
        }
        r[2].ud[0] = 1;
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1931f0, 0x193210, 0x193230, 0x193254);

    // _DRAW_EDIT_WATER(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x193280, "_DRAW_EDIT_WATER__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1932a0: goto L1932a0;
        default: break;
        }
        call.open(0x10, saves);
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).ground);
        if (r[2].ud[0] != 0)
        {
            if (call.callGuest(8, 0x18a350, 0x1932a0)) // GetStackInt
                return;
        L1932a0:
            r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
            r[3].ud[0] = (r[2].ud[0] ^ 0x1) & 0xff;
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).ground);
            r[1].ud[0] = sx(r[2].uw[0] + 0x20000u);
            DC_MEMBER(CEditGround, waterOff, call.ram, r[1].uw[0] + 0x95c) = r[3].uw[0];
        }
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x193280, 0x1932a0);

    // _DRAW_WATER_SURFACE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x1932e0, "_DRAW_WATER_SURFACE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x193308: goto L193308;
        case 0x193338: goto L193338;
        case 0x193318: goto L193318;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x193308)) // GetStackInt
            return;
    L193308:
        r[16] = r[2];
        r[17] = {};
        goto L19337c;
        for (;;)
        {
        L193318:
            r[1].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(edEventInfo(call.ram).ground);
            if (r[2].ud[0] != 0)
            {
                r[4] = r[19];
                r[19].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x193338)) // GetStackInt
                    return;
            L193338:
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1d40000;
                        r[4].ud[0] = sx(edEventInfo(call.ram).ground);
                        r[3].ud[0] = sx(((r[2].uw[0] << 4) - r[2].uw[0]) << 2);
                        r[2].ud[0] = sx(((r[3].uw[0] - r[2].uw[0]) << 4) + r[4].uw[0]);
                        r[1].ud[0] = sx(r[2].uw[0] + 0x10000u);
                        DC_MEMBER(CEditGround, waters[0].on, call.ram, r[1].uw[0] + 0x5060) = r[16].uw[0];
                    }
                }
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L19337c:
            r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[18].uw[0] - 0x1)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x193318))
                return;
        }
        r[2].ud[0] = 1;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1932e0, 0x193308, 0x193338, 0x193318);

    // _SCREEN_FILTER(RS_STACKDATA *, int): it calls GetStackInt.
    DC_ROUTINE(0x1933b0, "_SCREEN_FILTER__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x1933d4: goto L1933d4;
        case 0x193404: goto L193404;
        case 0x193418: goto L193418;
        case 0x193428: goto L193428;
        default: break;
        }
        call.open(0x50, saves);
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1933d4)) // GetStackInt
            return;
    L1933d4:
        r[16] = r[2];
        if (sd(r[16].ud[0]) < 0)
        {
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).screenFilter = 0;
            r[2].ud[0] = 1;
        }
        else
        {
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193404)) // GetStackInt
                return;
        L193404:
            r[17] = r[2];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193418)) // GetStackInt
                return;
        L193418:
            r[18] = r[2];
            r[4] = r[19];
            if (call.callGuest(8, 0x18a350, 0x193428)) // GetStackInt
                return;
        L193428:
            if (sd(r[2].ud[0]) < 0)
            {
                r[1].ud[0] = 0x1d40000;
                edEventInfo(call.ram).screenFilter = 0;
                r[2].ud[0] = 1;
                goto L1934a4;
            }
            r[3].ud[0] = 1;
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).screenFilter = r[3].uw[0];
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).filterR = bozo::ps2f::fromInt(r[16].uw[0]);
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).filterG = bozo::ps2f::fromInt(r[17].uw[0]);
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).filterB = bozo::ps2f::fromInt(r[18].uw[0]);
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).filterA = f[0];
            r[2] = r[3];
        }
    L1934a4:
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x1933b0, 0x1933d4, 0x193404, 0x193418, 0x193428);

    // _SET_LIGHT(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat, sceVu0Normalize.
    DC_ROUTINE(0x193500, "_SET_LIGHT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x193538: goto L193538;
        case 0x19356c: goto L19356c;
        case 0x193580: goto L193580;
        case 0x193598: goto L193598;
        case 0x1935b4: goto L1935b4;
        case 0x193610: goto L193610;
        case 0x193634: goto L193634;
        case 0x193650: goto L193650;
        default: break;
        }
        call.open(0x70, saves);
        r[19] = r[5];
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).lightChanged = r[2].uw[0];
        r[20].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x193538)) // GetStackInt
            return;
    L193538:
        r[16] = r[2];
        if (sd(r[16].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L19355c;
        }
        r[2] = {};
        goto L193664;
    L19355c:
        r[4] = r[20];
        r[20].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x19356c)) // GetStackFloat
            return;
    L19356c:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60) = f[0];
        r[4] = r[20];
        r[20].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x193580)) // GetStackFloat
            return;
    L193580:
        r[17].ud[0] = sx(call.sp() + 0x64);
        DC_MEMBER(FVector, y, call.ram, r[17].uw[0]) = f[0];
        r[4] = r[20];
        r[20].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x193598)) // GetStackFloat
            return;
    L193598:
        r[18].ud[0] = sx(call.sp() + 0x68);
        DC_MEMBER(FVector, z, call.ram, r[18].uw[0]) = f[0];
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x6c) = 0;
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1935b4)) // sceVu0Normalize
            return;
    L1935b4:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3d500u + r[3].uw[0]);
        DC_ELEMENT(EdEventLights, lightXs, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x60);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3d510u + r[3].uw[0]);
        DC_ELEMENT(EdEventLights, lightYs, call.ram, r[2].uw[0]) = DC_MEMBER(FVector, y, call.ram, r[17].uw[0]);
        f[0] = DC_MEMBER(FVector, z, call.ram, r[18].uw[0]);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3d520u + r[3].uw[0]);
        DC_ELEMENT(EdEventLights, lightZs, call.ram, r[2].uw[0]) = f[0];
        r[1].ud[0] = sd(r[19].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4] = r[20];
            r[20].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x193610)) // GetStackFloat
                return;
        L193610:
            r[3].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(0x1d3d540u + r[3].uw[0]);
            DC_MEMBER(FVector, x, call.ram, r[2].uw[0]) = f[0];
            r[4] = r[20];
            r[20].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x193634)) // GetStackFloat
                return;
        L193634:
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(0x1d3d544u + r[3].uw[0]);
            DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[0];
            r[4] = r[20];
            if (call.callGuest(8, 0x18a3a0, 0x193650)) // GetStackFloat
                return;
        L193650:
            r[2].ud[0] = 0x1d40000;
            r[2].ud[0] = sx(0x1d3d548u + r[3].uw[0]);
            DC_MEMBER(FVector, z, call.ram, r[2].uw[0]) = f[0];
        }
        r[2].ud[0] = 1;
    L193664:
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x193500, 0x193538, 0x19356c, 0x193580, 0x193598, 0x1935b4, 0x193610, 0x193634, 0x193650);

    // _SET_LIGHT_COLOR(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat.
    DC_ROUTINE(0x193690, "_SET_LIGHT_COLOR__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1936b4: goto L1936b4;
        case 0x1936e8: goto L1936e8;
        case 0x19370c: goto L19370c;
        case 0x193728: goto L193728;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).lightChanged = r[2].uw[0];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1936b4)) // GetStackInt
            return;
    L1936b4:
        r[3] = r[2];
        if (sd(r[3].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L1936d8;
        }
        r[2] = {};
        goto L19373c;
    L1936d8:
        r[4] = r[16];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x1936e8)) // GetStackFloat
            return;
    L1936e8:
        r[3].ud[0] = sx(r[3].uw[0] << 4);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3d540u + r[3].uw[0]);
        DC_MEMBER(FVector, x, call.ram, r[2].uw[0]) = f[0];
        r[4] = r[16];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x19370c)) // GetStackFloat
            return;
    L19370c:
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3d544u + r[3].uw[0]);
        DC_MEMBER(FVector, y, call.ram, r[2].uw[0]) = f[0];
        r[4] = r[16];
        if (call.callGuest(8, 0x18a3a0, 0x193728)) // GetStackFloat
            return;
    L193728:
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3d548u + r[3].uw[0]);
        DC_MEMBER(FVector, z, call.ram, r[2].uw[0]) = f[0];
        r[2].ud[0] = 1;
    L19373c:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x193690, 0x1936b4, 0x1936e8, 0x19370c, 0x193728);

    // _SET_AMBIENT(RS_STACKDATA *, int): it calls GetStackFloat.
    DC_ROUTINE(0x193750, "_SET_AMBIENT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x193770: goto L193770;
        case 0x193788: goto L193788;
        case 0x1937a0: goto L1937a0;
        case 0x1937cc: goto L1937cc;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).lightChanged = r[2].uw[0];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x193770)) // GetStackFloat
            return;
    L193770:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).ambientR = f[0];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x193788)) // GetStackFloat
            return;
    L193788:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).ambientG = f[0];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x1937a0)) // GetStackFloat
            return;
    L1937a0:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).ambientB = f[0];
        r[2].ud[0] = 0x43000000;
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).ambientA = r[2].uw[0];
        r[1].ud[0] = sd(r[5].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4] = r[3];
            if (call.callGuest(8, 0x18a3a0, 0x1937cc)) // GetStackFloat
                return;
        L1937cc:
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).ambientA = f[0];
        }
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x193750, 0x193770, 0x193788, 0x1937a0, 0x1937cc);

    // _SAVE_LIGHT(RS_STACKDATA *, int): it calls GetStackInt, sceVu0CopyMatrix, sceVu0CopyVector.
    DC_ROUTINE(0x1937f0, "_SAVE_LIGHT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x193808: goto L193808;
        case 0x19384c: goto L19384c;
        case 0x193868: goto L193868;
        case 0x193888: goto L193888;
        default: break;
        }
        call.open(0x30, saves);
        if (call.callGuest(8, 0x18a350, 0x193808)) // GetStackInt
            return;
    L193808:
        r[16] = r[2];
        if (sd(r[16].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L19382c;
        }
        r[2] = {};
        goto L19388c;
    L19382c:
        r[17].ud[0] = sx(r[16].uw[0] << 6);
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d4a510u + r[17].uw[0]);
        r[2].ud[0] = 0x1d40000;
        r[5].ud[0] = 0x1d3d500;
        if (call.callGuest(8, 0x121840, 0x19384c)) // sceVu0CopyMatrix
            return;
    L19384c:
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d4a590u + r[17].uw[0]);
        r[2].ud[0] = 0x1d40000;
        r[5].ud[0] = 0x1d3d540;
        if (call.callGuest(8, 0x121840, 0x193868)) // sceVu0CopyMatrix
            return;
    L193868:
        r[3].ud[0] = sx(r[16].uw[0] << 4);
        r[2].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(0x1d4a610u + r[3].uw[0]);
        r[2].ud[0] = 0x1d40000;
        r[5].ud[0] = 0x1d3d580;
        if (call.callGuest(8, 0x121830, 0x193888)) // sceVu0CopyVector
            return;
    L193888:
        r[2].ud[0] = 1;
    L19388c:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1937f0, 0x193808, 0x19384c, 0x193868, 0x193888);

    // _LOAD_LIGHT(RS_STACKDATA *, int): it calls GetStackInt, MGGetPLight, MGGetAmbient, sceVu0CopyMatrix,
    // sceVu0CopyVector.
    DC_ROUTINE(0x1938b0, "_LOAD_LIGHT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1938c8: goto L1938c8;
        case 0x1938ec: goto L1938ec;
        case 0x1938fc: goto L1938fc;
        case 0x193940: goto L193940;
        case 0x19395c: goto L19395c;
        case 0x19397c: goto L19397c;
        default: break;
        }
        call.open(0x30, saves);
        if (call.callGuest(8, 0x18a350, 0x1938c8)) // GetStackInt
            return;
    L1938c8:
        r[16] = r[2];
        if (sd(r[16].ud[0]) < 0)
        {
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = 0x1d3d500;
            r[2].ud[0] = 0x1d40000;
            r[5].ud[0] = 0x1d3d540;
            if (call.callGuest(8, 0x12dcb0, 0x1938ec)) // MGGetPLight
                return;
        L1938ec:
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = 0x1d3d580;
            if (call.callGuest(8, 0x12dd30, 0x1938fc)) // MGGetAmbient
                return;
        L1938fc:
            r[2].ud[0] = 1;
        }
        else
        {
            r[1].ud[0] = sd(r[16].ud[0]) < 2 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2] = {};
                goto L193980;
            }
            r[17].ud[0] = sx(r[16].uw[0] << 6);
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = sx(0x1d4a510u + r[17].uw[0]);
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = 0x1d3d500;
            if (call.callGuest(8, 0x121840, 0x193940)) // sceVu0CopyMatrix
                return;
        L193940:
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = sx(0x1d4a590u + r[17].uw[0]);
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = 0x1d3d540;
            if (call.callGuest(8, 0x121840, 0x19395c)) // sceVu0CopyMatrix
                return;
        L19395c:
            r[3].ud[0] = sx(r[16].uw[0] << 4);
            r[2].ud[0] = 0x1d50000;
            r[5].ud[0] = sx(0x1d4a610u + r[3].uw[0]);
            r[2].ud[0] = 0x1d40000;
            r[4].ud[0] = 0x1d3d580;
            if (call.callGuest(8, 0x121830, 0x19397c)) // sceVu0CopyVector
                return;
        L19397c:
            r[2].ud[0] = 1;
        }
    L193980:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1938b0, 0x1938c8, 0x1938ec, 0x1938fc, 0x193940, 0x19395c, 0x19397c);

    // _SET_DOF_LEVEL(RS_STACKDATA *, int): it calls GetStackInt, EdSetDOFLevel.
    DC_ROUTINE(0x1939a0, "_SET_DOF_LEVEL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1939b0: goto L1939b0;
        case 0x1939bc: goto L1939bc;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x1939b0)) // GetStackInt
            return;
    L1939b0:
        r[4] = r[2];
        if (call.callGuest(8, 0x172210, 0x1939bc)) // EdSetDOFLevel
            return;
    L1939bc:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1939a0, 0x1939b0, 0x1939bc);

    // _SP_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, InitSprite.
    DC_ROUTINE(0x1939d0, "_SP_INIT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1939e4: goto L1939e4;
        case 0x1939fc: goto L1939fc;
        case 0x193a10: goto L193a10;
        case 0x1939f0: goto L1939f0;
        case 0x193a34: goto L193a34;
        case 0x193a54: goto L193a54;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x18a350, 0x1939e4)) // GetStackInt
            return;
    L1939e4:
        if (sd(r[2].ud[0]) < 0)
        {
            r[16] = {};
        L1939f0:
            r[4] = r[16];
            if (call.callGuest(8, 0x18a150, 0x1939fc)) // GetSprite
                return;
        L1939fc:
            if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                if (call.callGuest(8, 0x18a190, 0x193a10)) // InitSprite
                    return;
            L193a10:
                r[16].ud[0] = sx(r[16].uw[0] + 0x1);
                if (call.checkpoint(32, 0x1939f0))
                    return;
                goto L1939f0;
            }
            r[2].ud[0] = 1;
        }
        else
        {
            r[4] = r[2];
            if (call.callGuest(8, 0x18a150, 0x193a34)) // GetSprite
                return;
        L193a34:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L193a58;
            }
            r[4] = r[2];
            if (call.callGuest(8, 0x18a190, 0x193a54)) // InitSprite
                return;
        L193a54:
            r[2].ud[0] = 1;
        }
    L193a58:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1939d0, 0x1939e4, 0x1939fc, 0x193a10, 0x1939f0, 0x193a34, 0x193a54);

    // _SP_SET_TEX(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, GetStackString, CTextureManager::GetTexture.
    DC_ROUTINE(0x193a70, "_SP_SET_TEX__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x193a98: goto L193a98;
        case 0x193aa4: goto L193aa4;
        case 0x193ad4: goto L193ad4;
        case 0x193ae8: goto L193ae8;
        case 0x193afc: goto L193afc;
        case 0x193b10: goto L193b10;
        case 0x193b24: goto L193b24;
        case 0x193b40: goto L193b40;
        case 0x193b5c: goto L193b5c;
        case 0x193b78: goto L193b78;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x193a98)) // GetStackInt
            return;
    L193a98:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a150, 0x193aa4)) // GetSprite
            return;
    L193aa4:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
            DC_FIELD(EdSprite, textured, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3d0, 0x193ad4)) // GetStackString
                return;
        L193ad4:
            r[17] = r[2];
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193ae8)) // GetStackInt
                return;
        L193ae8:
            DC_FIELD(EdSprite, texU, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193afc)) // GetStackInt
                return;
        L193afc:
            DC_FIELD(EdSprite, texV, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193b10)) // GetStackInt
                return;
        L193b10:
            DC_FIELD(EdSprite, texWidth, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193b24)) // GetStackInt
                return;
        L193b24:
            DC_FIELD(EdSprite, texHeight, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[1].ud[0] = sd(r[18].ud[0]) < 7 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[19];
                if (call.callGuest(8, 0x18a350, 0x193b40)) // GetStackInt
                    return;
            L193b40:
                DC_FIELD(EdSprite, bilinear, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[5] = r[17];
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x193b5c)) // CTextureManager::GetTexture
                return;
        L193b5c:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L193ba0;
            }
            r[6].ud[0] = sx(r[16].uw[0] + 0x38);
            r[5].ud[0] = 5;
            for (;;)
            {
            L193b78:
                r[4].ud[0] = dword(call, r[2].uw[0]);
                r[3].ud[0] = dword(call, r[2].uw[0] + 0x8);
                r[2].ud[0] = sx(r[2].uw[0] + 0x10);
                r[5].ud[0] = sx(r[5].uw[0] - 0x1);
                dword(call, r[6].uw[0]) = r[4].ud[0];
                dword(call, r[6].uw[0] + 0x8) = r[3].ud[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x10);
                if (sd(r[5].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x193b78))
                    return;
            }
            r[2].ud[0] = 1;
        }
    L193ba0:
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x193a70, 0x193a98, 0x193aa4, 0x193ad4, 0x193ae8, 0x193afc, 0x193b10, 0x193b24, 0x193b40, 0x193b5c,
               0x193b78);

    // _SP_SET_POS(RS_STACKDATA *, int): it calls GetStackInt, GetSprite.
    DC_ROUTINE(0x193bc0, "_SP_SET_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x193be4: goto L193be4;
        case 0x193bf0: goto L193bf0;
        case 0x193c18: goto L193c18;
        case 0x193c38: goto L193c38;
        case 0x193c70: goto L193c70;
        case 0x193c8c: goto L193c8c;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x193be4)) // GetStackInt
            return;
    L193be4:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a150, 0x193bf0)) // GetSprite
            return;
    L193bf0:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193c18)) // GetStackInt
                return;
        L193c18:
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            DC_FIELD(EdSprite, x, call.ram, r[16].uw[0]) = f[0];
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193c38)) // GetStackInt
                return;
        L193c38:
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            DC_FIELD(EdSprite, y, call.ram, r[16].uw[0]) = f[0];
            r[2].ud[0] = sx(0xffffffff);
            DC_FIELD(EdSprite, height, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            DC_FIELD(EdSprite, width, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[1].ud[0] = sd(r[17].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[18];
                r[18].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x193c70)) // GetStackInt
                    return;
            L193c70:
                DC_FIELD(EdSprite, width, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[1].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[18];
                if (call.callGuest(8, 0x18a350, 0x193c8c)) // GetStackInt
                    return;
            L193c8c:
                DC_FIELD(EdSprite, height, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x193bc0, 0x193be4, 0x193bf0, 0x193c18, 0x193c38, 0x193c70, 0x193c8c);

    // _SP_SET_RGBA(RS_STACKDATA *, int): it calls GetStackInt, GetSprite.
    DC_ROUTINE(0x193cb0, "_SP_SET_RGBA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x193cd4: goto L193cd4;
        case 0x193ce0: goto L193ce0;
        case 0x193d08: goto L193d08;
        case 0x193d1c: goto L193d1c;
        case 0x193d30: goto L193d30;
        case 0x193d54: goto L193d54;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x193cd4)) // GetStackInt
            return;
    L193cd4:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a150, 0x193ce0)) // GetSprite
            return;
    L193ce0:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193d08)) // GetStackInt
                return;
        L193d08:
            DC_FIELD(EdSprite, red, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193d1c)) // GetStackInt
                return;
        L193d1c:
            DC_FIELD(EdSprite, green, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193d30)) // GetStackInt
                return;
        L193d30:
            DC_FIELD(EdSprite, blue, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[2].ud[0] = 0x80;
            DC_FIELD(EdSprite, alpha, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[1].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4] = r[18];
                if (call.callGuest(8, 0x18a350, 0x193d54)) // GetStackInt
                    return;
            L193d54:
                DC_FIELD(EdSprite, alpha, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x193cb0, 0x193cd4, 0x193ce0, 0x193d08, 0x193d1c, 0x193d30, 0x193d54);

    // _SP_SET_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, GetStackFloat.
    DC_ROUTINE(0x193d80, "_SP_SET_ROT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x193d9c: goto L193d9c;
        case 0x193da8: goto L193da8;
        case 0x193dd8: goto L193dd8;
        case 0x193dec: goto L193dec;
        case 0x193dfc: goto L193dfc;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x193d9c)) // GetStackInt
            return;
    L193d9c:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a150, 0x193da8)) // GetSprite
            return;
    L193da8:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 1;
            DC_FIELD(EdSprite, rotated, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193dd8)) // GetStackInt
                return;
        L193dd8:
            DC_FIELD(EdSprite, pivotX, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193dec)) // GetStackInt
                return;
        L193dec:
            DC_FIELD(EdSprite, pivotY, call.ram, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
            r[4] = r[17];
            if (call.callGuest(8, 0x18a3a0, 0x193dfc)) // GetStackFloat
                return;
        L193dfc:
            DC_FIELD(EdSprite, angle, call.ram, r[16].uw[0]) = f[0];
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x193d80, 0x193d9c, 0x193da8, 0x193dd8, 0x193dec, 0x193dfc);

    // _SP_SET_MOVE(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, GetStackFloat.
    DC_ROUTINE(0x193e20, "_SP_SET_MOVE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x193e38: goto L193e38;
        case 0x193e44: goto L193e44;
        case 0x193e6c: goto L193e6c;
        case 0x193e7c: goto L193e7c;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x193e38)) // GetStackInt
            return;
    L193e38:
        r[4] = r[2];
        if (call.callGuest(8, 0x18a150, 0x193e44)) // GetSprite
            return;
    L193e44:
        r[3] = r[2];
        if (r[3].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            r[16].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x193e6c)) // GetStackFloat
                return;
        L193e6c:
            word(call, r[3].uw[0] + 0x2c) = f[0];
            r[4] = r[16];
            if (call.callGuest(8, 0x18a3a0, 0x193e7c)) // GetStackFloat
                return;
        L193e7c:
            word(call, r[3].uw[0] + 0x30) = f[0];
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x193e20, 0x193e38, 0x193e44, 0x193e6c, 0x193e7c);

    // _SP_DRAW(RS_STACKDATA *, int): it calls GetStackInt, GetSprite.
    DC_ROUTINE(0x193ea0, "_SP_DRAW__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x193ec8: goto L193ec8;
        case 0x193ee8: goto L193ee8;
        case 0x193ef4: goto L193ef4;
        case 0x193ed8: goto L193ed8;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[19].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x193ec8)) // GetStackInt
            return;
    L193ec8:
        r[16] = r[2];
        r[17] = {};
        goto L193f04;
        for (;;)
        {
        L193ed8:
            r[4] = r[19];
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x193ee8)) // GetStackInt
                return;
        L193ee8:
            r[4] = r[2];
            if (call.callGuest(8, 0x18a150, 0x193ef4)) // GetSprite
                return;
        L193ef4:
            if (r[2].ud[0] != 0)
            {
                DC_FIELD(EdSprite, shown, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[16].uw[0]);
            }
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L193f04:
            r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[18].uw[0] - 0x1)) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x193ed8))
                return;
        }
        r[2].ud[0] = 1;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x193ea0, 0x193ec8, 0x193ee8, 0x193ef4, 0x193ed8);

    // _INIT_DRAW_DAY(RS_STACKDATA *, int): it calls EdInitDrawDay.
    DC_ROUTINE(0x193f40, "_INIT_DRAW_DAY__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x193f50: goto L193f50;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x17d030, 0x193f50)) // EdInitDrawDay
            return;
    L193f50:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x193f40, 0x193f50);

    // _DRAW_DAY(RS_STACKDATA *, int): it calls EdStartDrawDay.
    DC_ROUTINE(0x193f70, "_DRAW_DAY__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x193f80: goto L193f80;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x17d010, 0x193f80)) // EdStartDrawDay
            return;
    L193f80:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x193f70, 0x193f80);

    // _MAP_TITLE_OFF(RS_STACKDATA *, int): it calls now_loading_off.
    DC_ROUTINE(0x193fa0, "_MAP_TITLE_OFF__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x193fb0: goto L193fb0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x153fb0, 0x193fb0)) // now_loading_off
            return;
    L193fb0:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x193fa0, 0x193fb0);

    // _SET_WIND(RS_STACKDATA *, int): it calls GetStackFloat.
    DC_ROUTINE(0x193fd0, "_SET_WIND__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x193fe4: goto L193fe4;
        case 0x193ffc: goto L193ffc;
        case 0x194014: goto L194014;
        case 0x194028: goto L194028;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x193fe4)) // GetStackFloat
            return;
    L193fe4:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).windX = f[0];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x193ffc)) // GetStackFloat
            return;
    L193ffc:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).windY = f[0];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x194014)) // GetStackFloat
            return;
    L194014:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).windZ = f[0];
        r[4] = r[3];
        if (call.callGuest(8, 0x18a3a0, 0x194028)) // GetStackFloat
            return;
    L194028:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).windW = f[0];
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x193fd0, 0x193fe4, 0x193ffc, 0x194014, 0x194028);

    // _ASQ_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::ClearSeq.
    DC_ROUTINE(0x194050, "_ASQ_INIT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x194068: goto L194068;
        case 0x19408c: goto L19408c;
        case 0x1940a0: goto L1940a0;
        case 0x194080: goto L194080;
        case 0x1940c8: goto L1940c8;
        case 0x1940e8: goto L1940e8;
        default: break;
        }
        call.open(0x30, saves);
        if (call.callGuest(8, 0x18a350, 0x194068)) // GetStackInt
            return;
    L194068:
        r[16] = r[2];
        if (sd(r[16].ud[0]) < 0)
        {
            r[17] = {};
            goto L1940a4;
            for (;;)
            {
            L194080:
                r[4] = r[16];
                if (call.callGuest(8, 0x18b090, 0x19408c)) // GetActSeq
                    return;
            L19408c:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[2];
                    if (call.callGuest(8, 0x154bc0, 0x1940a0)) // CActionSeq::ClearSeq
                        return;
                }
            L1940a0:
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1940a4:
                r[2].ud[0] = sd(r[17].ud[0]) < 10 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x194080))
                    return;
            }
            r[2].ud[0] = 1;
        }
        else
        {
            r[4] = r[16];
            if (call.callGuest(8, 0x18b090, 0x1940c8)) // GetActSeq
                return;
        L1940c8:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L1940ec;
            }
            r[4] = r[2];
            if (call.callGuest(8, 0x154bc0, 0x1940e8)) // CActionSeq::ClearSeq
                return;
        L1940e8:
            r[2].ud[0] = 1;
        }
    L1940ec:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x194050, 0x194068, 0x19408c, 0x1940a0, 0x194080, 0x1940c8, 0x1940e8);

    // _ASQ_SYNC_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetNPC, CActionSeq::SyncChara.
    DC_ROUTINE(0x194110, "_ASQ_SYNC_CHARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19412c: goto L19412c;
        case 0x19413c: goto L19413c;
        case 0x19414c: goto L19414c;
        case 0x194170: goto L194170;
        case 0x1941ac: goto L1941ac;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19412c)) // GetStackInt
            return;
    L19412c:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x19413c)) // GetStackInt
            return;
    L19413c:
        r[5] = r[2];
        r[4] = r[16];
        if (call.callGuest(8, 0x18b090, 0x19414c)) // GetActSeq
            return;
    L19414c:
        r[6] = r[2];
        if (r[6].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[5];
            if (call.callGuest(8, 0x18b1c0, 0x194170)) // GetNPC
                return;
        L194170:
            r[3].ud[0] = sx(0xffffffff);
            if (r[5].ud[0] == r[3].ud[0])
            {
                r[1].ud[0] = 0x1d40000;
                r[2].ud[0] = sx(edEventInfo(call.ram).player);
            }
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto L1941b0;
            }
            r[4] = r[6];
            r[5] = r[2];
            if (call.callGuest(8, 0x154c70, 0x1941ac)) // CActionSeq::SyncChara
                return;
        L1941ac:
            r[2].ud[0] = 1;
        }
    L1941b0:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x194110, 0x19412c, 0x19413c, 0x19414c, 0x194170, 0x1941ac);

    // _ASQ_SET_POS(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, CActionSeq::SetPos.
    DC_ROUTINE(0x1941d0, "_ASQ_SET_POS__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1941ec: goto L1941ec;
        case 0x1941f8: goto L1941f8;
        case 0x194220: goto L194220;
        case 0x194230: goto L194230;
        default: break;
        }
        call.open(0x40, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1941ec)) // GetStackInt
            return;
    L1941ec:
        r[4] = r[2];
        if (call.callGuest(8, 0x18b090, 0x1941f8)) // GetActSeq
            return;
    L1941f8:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x18b5f0, 0x194220)) // GetPosition
                return;
        L194220:
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x30);
            if (call.callGuest(8, 0x154fc0, 0x194230)) // CActionSeq::SetPos
                return;
        L194230:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x1941d0, 0x1941ec, 0x1941f8, 0x194220, 0x194230);

    // _LOAD_SND_SYNC(RS_STACKDATA *, int): it calls SndSyncBG, SetStack.
    DC_ROUTINE(0x195b90, "_LOAD_SND_SYNC__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195ba8: goto L195ba8;
        case 0x195bb8: goto L195bb8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x159670, 0x195ba8)) // SndSyncBG
            return;
    L195ba8:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x195bb8)) // SetStack
            return;
    L195bb8:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195b90, 0x195ba8, 0x195bb8);

    // _DELETE_BGM(RS_STACKDATA *, int): it calls SndBgmStop, SndBgmInit.
    DC_ROUTINE(0x195cc0, "_DELETE_BGM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x195cd0: goto L195cd0;
        case 0x195cd8: goto L195cd8;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x159ba0, 0x195cd0)) // SndBgmStop
            return;
    L195cd0:
        if (call.callGuest(8, 0x159930, 0x195cd8)) // SndBgmInit
            return;
    L195cd8:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x195cc0, 0x195cd0, 0x195cd8);

    // _PLAY_BGM(RS_STACKDATA *, int): it calls GetStackInt, SndBgmPlay.
    DC_ROUTINE(0x195cf0, "_PLAY_BGM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x195d00: goto L195d00;
        case 0x195d0c: goto L195d0c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x195d00)) // GetStackInt
            return;
    L195d00:
        r[4] = r[2];
        if (call.callGuest(8, 0x159b30, 0x195d0c)) // SndBgmPlay
            return;
    L195d0c:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x195cf0, 0x195d00, 0x195d0c);

    // _STOP_BGM(RS_STACKDATA *, int): it calls SndBgmStop.
    DC_ROUTINE(0x195d20, "_STOP_BGM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x195d30: goto L195d30;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x159ba0, 0x195d30)) // SndBgmStop
            return;
    L195d30:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x195d20, 0x195d30);

    // _SET_BGM_VOL(RS_STACKDATA *, int): it calls GetStackInt, SndSetBgmVol.
    DC_ROUTINE(0x195d50, "_SET_BGM_VOL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x195d60: goto L195d60;
        case 0x195d6c: goto L195d6c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x195d60)) // GetStackInt
            return;
    L195d60:
        r[4] = r[2];
        if (call.callGuest(8, 0x159d20, 0x195d6c)) // SndSetBgmVol
            return;
    L195d6c:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x195d50, 0x195d60, 0x195d6c);

    // _SET_BGM_VOLF(RS_STACKDATA *, int): it calls GetStackFloat, SndSetBgmVolf.
    DC_ROUTINE(0x195d80, "_SET_BGM_VOLF__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x195d90: goto L195d90;
        case 0x195d9c: goto L195d9c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a3a0, 0x195d90)) // GetStackFloat
            return;
    L195d90:
        f[12] = f[0];
        if (call.callGuest(8, 0x159d90, 0x195d9c)) // SndSetBgmVolf
            return;
    L195d9c:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x195d80, 0x195d90, 0x195d9c);

    // _GET_BGM_VOL(RS_STACKDATA *, int): it calls SndGetBgmVol, SetStack.
    DC_ROUTINE(0x195db0, "_GET_BGM_VOL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195dc8: goto L195dc8;
        case 0x195dd8: goto L195dd8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x159de0, 0x195dc8)) // SndGetBgmVol
            return;
    L195dc8:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x195dd8)) // SetStack
            return;
    L195dd8:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195db0, 0x195dc8, 0x195dd8);

    // _GET_BGM_NO(RS_STACKDATA *, int): it calls SndGetBgmNo, SetStack.
    DC_ROUTINE(0x195df0, "_GET_BGM_NO__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195e08: goto L195e08;
        case 0x195e18: goto L195e18;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x159d10, 0x195e08)) // SndGetBgmNo
            return;
    L195e08:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x195e18)) // SetStack
            return;
    L195e18:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195df0, 0x195e08, 0x195e18);

    // _BGM_FADE_IN(RS_STACKDATA *, int): it calls GetStackInt, SndBgmFadeIn.
    DC_ROUTINE(0x195e90, "_BGM_FADE_IN__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195ebc: goto L195ebc;
        case 0x195ee4: goto L195ee4;
        case 0x195f00: goto L195f00;
        case 0x195f18: goto L195f18;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[5];
        r[20].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x195ebc)) // GetStackInt
            return;
    L195ebc:
        r[16] = r[2];
        r[17].ud[0] = sx(0xffffffff);
        r[18] = {};
        r[1].ud[0] = sd(r[19].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4] = r[20];
            r[20].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x195ee4)) // GetStackInt
                return;
        L195ee4:
            r[17] = r[2];
        }
        r[1].ud[0] = sd(r[19].ud[0]) < 3 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4] = r[20];
            if (call.callGuest(8, 0x18a350, 0x195f00)) // GetStackInt
                return;
        L195f00:
            r[18] = r[2];
        }
        r[4] = r[16];
        r[5] = r[17];
        r[6] = r[18];
        if (call.callGuest(8, 0x159e40, 0x195f18)) // SndBgmFadeIn
            return;
    L195f18:
        r[2].ud[0] = 1;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x195e90, 0x195ebc, 0x195ee4, 0x195f00, 0x195f18);

    // _BGM_FADE_OUT(RS_STACKDATA *, int): it calls GetStackInt, SndBgmFadeOut.
    DC_ROUTINE(0x195f40, "_BGM_FADE_OUT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195f64: goto L195f64;
        case 0x195f84: goto L195f84;
        case 0x195f94: goto L195f94;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x195f64)) // GetStackInt
            return;
    L195f64:
        r[16] = r[2];
        r[2] = {};
        r[1].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4] = r[18];
            if (call.callGuest(8, 0x18a350, 0x195f84)) // GetStackInt
                return;
        }
    L195f84:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x159f10, 0x195f94)) // SndBgmFadeOut
            return;
    L195f94:
        r[2].ud[0] = 1;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x195f40, 0x195f64, 0x195f84, 0x195f94);

    // _CHECK_BGM_FADE(RS_STACKDATA *, int): it calls SndCheckFade, SetStack.
    DC_ROUTINE(0x195fc0, "_CHECK_BGM_FADE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x195fd8: goto L195fd8;
        case 0x195fe8: goto L195fe8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x15a090, 0x195fd8)) // SndCheckFade
            return;
    L195fd8:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x195fe8)) // SetStack
            return;
    L195fe8:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x195fc0, 0x195fd8, 0x195fe8);

    // _PLAY_AMB_BGM(RS_STACKDATA *, int): it calls GetStackInt, SndAmbientPlay.
    DC_ROUTINE(0x196000, "_PLAY_AMB_BGM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x196010: goto L196010;
        case 0x19601c: goto L19601c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x196010)) // GetStackInt
            return;
    L196010:
        r[4] = r[2];
        if (call.callGuest(8, 0x15b110, 0x19601c)) // SndAmbientPlay
            return;
    L19601c:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x196000, 0x196010, 0x19601c);

    // _STOP_AMB_BGM(RS_STACKDATA *, int): it calls SndAmbientStop.
    DC_ROUTINE(0x196030, "_STOP_AMB_BGM__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x196040: goto L196040;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x15b190, 0x196040)) // SndAmbientStop
            return;
    L196040:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x196030, 0x196040);

    // _SET_AMB_VOLF(RS_STACKDATA *, int): it calls GetStackFloat, SndAmbientSetVolf.
    DC_ROUTINE(0x196060, "_SET_AMB_VOLF__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x196070: goto L196070;
        case 0x19607c: goto L19607c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a3a0, 0x196070)) // GetStackFloat
            return;
    L196070:
        f[12] = f[0];
        if (call.callGuest(8, 0x15b240, 0x19607c)) // SndAmbientSetVolf
            return;
    L19607c:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x196060, 0x196070, 0x19607c);

    // _PLAY_SE(RS_STACKDATA *, int): it calls GetStackInt, GetPosition, GetStackFloat, SndSePlay.
    DC_ROUTINE(0x196090, "_PLAY_SE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1960b4: goto L1960b4;
        case 0x1960d4: goto L1960d4;
        case 0x196104: goto L196104;
        case 0x196120: goto L196120;
        case 0x196134: goto L196134;
        case 0x196158: goto L196158;
        case 0x19616c: goto L19616c;
        default: break;
        }
        call.open(0x50, saves);
        r[18] = r[5];
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1960b4)) // GetStackInt
            return;
    L1960b4:
        r[17] = r[2];
        r[2].ud[0] = sd(r[18].ud[0]) < 4 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x18b5f0, 0x1960d4)) // GetPosition
                return;
        L1960d4:
            r[16].ud[0] = sx(r[16].uw[0] + 0x18);
            r[2].ud[0] = 0xffffffffbf800000ull;
            f[12] = r[2].uw[0];
            f[13] = f[12];
            r[2].ud[0] = sd(r[18].ud[0]) < 5 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[16];
                r[16].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a3a0, 0x196104)) // GetStackFloat
                    return;
            L196104:
                f[12] = f[0];
            }
            r[2].ud[0] = sd(r[18].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[4] = r[16];
                if (call.callGuest(8, 0x18a3a0, 0x196120)) // GetStackFloat
                    return;
            L196120:
                f[13] = f[0];
            }
            r[4] = r[17];
            r[5].ud[0] = sx(call.sp() + 0x40);
            if (call.callGuest(8, 0x15a820, 0x196134)) // SndSePlay
                return;
        L196134:
        }
        else
        {
            r[2].ud[0] = sx(0xffffffff);
            r[3].ud[0] = 2;
            if (r[18].ud[0] == r[3].ud[0])
            {
                r[4] = r[16];
                if (call.callGuest(8, 0x18a350, 0x196158)) // GetStackInt
                    return;
            }
        L196158:
            r[4] = r[17];
            r[5] = r[2];
            r[6] = {};
            if (call.callGuest(8, 0x15a6b0, 0x19616c)) // SndSePlay
                return;
        }
    L19616c:
        r[2].ud[0] = 1;
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x196090, 0x1960b4, 0x1960d4, 0x196104, 0x196120, 0x196134, 0x196158, 0x19616c);

    // _STOP_SE(RS_STACKDATA *, int): it calls GetStackInt, SndSeStop.
    DC_ROUTINE(0x196190, "_STOP_SE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1961a0: goto L1961a0;
        case 0x1961b0: goto L1961b0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x1961a0)) // GetStackInt
            return;
    L1961a0:
        r[4] = r[2];
        r[5] = {};
        if (call.callGuest(8, 0x15a8b0, 0x1961b0)) // SndSeStop
            return;
    L1961b0:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x196190, 0x1961a0, 0x1961b0);

    // _SET_SE_VOL(RS_STACKDATA *, int): it calls GetStackInt, SndSetSeVol.
    DC_ROUTINE(0x1961d0, "_SET_SE_VOL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1961ec: goto L1961ec;
        case 0x1961fc: goto L1961fc;
        case 0x196210: goto L196210;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1961ec)) // GetStackInt
            return;
    L1961ec:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x1961fc)) // GetStackInt
            return;
    L1961fc:
        r[4] = r[16];
        r[5] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x15a900, 0x196210)) // SndSetSeVol
            return;
    L196210:
        r[2].ud[0] = 1;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1961d0, 0x1961ec, 0x1961fc, 0x196210);

    // _PLAY_SPECIAL_SE(RS_STACKDATA *, int): it calls GetStackInt, SndSPSePlay.
    DC_ROUTINE(0x196280, "_PLAY_SPECIAL_SE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1962a4: goto L1962a4;
        case 0x1962c4: goto L1962c4;
        case 0x1962d4: goto L1962d4;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1962a4)) // GetStackInt
            return;
    L1962a4:
        r[16] = r[2];
        r[2].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sd(r[17].ud[0]) < 2 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[4] = r[18];
            if (call.callGuest(8, 0x18a350, 0x1962c4)) // GetStackInt
                return;
        }
    L1962c4:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x15b880, 0x1962d4)) // SndSPSePlay
            return;
    L1962d4:
        r[2].ud[0] = 1;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x196280, 0x1962a4, 0x1962c4, 0x1962d4);

    // _STOP_SPECIAL_SE(RS_STACKDATA *, int): it calls GetStackInt, SndSPSeStop.
    DC_ROUTINE(0x196300, "_STOP_SPECIAL_SE__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x196310: goto L196310;
        case 0x19631c: goto L19631c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x196310)) // GetStackInt
            return;
    L196310:
        r[4] = r[2];
        if (call.callGuest(8, 0x15b900, 0x19631c)) // SndSPSeStop
            return;
    L19631c:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x196300, 0x196310, 0x19631c);

    // _SET_SPECIAL_SE_VOL(RS_STACKDATA *, int): it calls GetStackInt, GetPosition, GetStackFloat, SndGetVolPan,
    // SndSetSPSeVolf, SndSetSPSePanf.
    DC_ROUTINE(0x196330, "_SET_SPECIAL_SE_VOL__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x196354: goto L196354;
        case 0x196368: goto L196368;
        case 0x196398: goto L196398;
        case 0x1963b4: goto L1963b4;
        case 0x1963cc: goto L1963cc;
        case 0x1963dc: goto L1963dc;
        case 0x1963ec: goto L1963ec;
        default: break;
        }
        call.open(0x60, saves);
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x196354)) // GetStackInt
            return;
    L196354:
        r[16] = r[2];
        r[4] = r[18];
        r[5].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x18b5f0, 0x196368)) // GetPosition
            return;
    L196368:
        r[18].ud[0] = sx(r[18].uw[0] + 0x18);
        f[12] = 0x41200000;
        f[13] = 0x43fa0000;
        r[2].ud[0] = sd(r[17].ud[0]) < 5 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[4] = r[18];
            r[18].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a3a0, 0x196398)) // GetStackFloat
                return;
        L196398:
            f[12] = f[0];
        }
        r[2].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[4] = r[18];
            if (call.callGuest(8, 0x18a3a0, 0x1963b4)) // GetStackFloat
                return;
        L1963b4:
            f[13] = f[0];
        }
        r[4].ud[0] = sx(call.sp() + 0x58);
        r[5].ud[0] = sx(call.sp() + 0x5c);
        r[6].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x15ac00, 0x1963cc)) // SndGetVolPan
            return;
    L1963cc:
        r[4] = r[16];
        f[12] = DC_MEMBER(SetSpecialSeVolScriptFrame, volume, call.ram, call.sp() + 0x58);
        if (call.callGuest(8, 0x15b950, 0x1963dc)) // SndSetSPSeVolf
            return;
    L1963dc:
        r[4] = r[16];
        f[12] = DC_MEMBER(SetSpecialSeVolScriptFrame, pan, call.ram, call.sp() + 0x5c);
        if (call.callGuest(8, 0x15ba00, 0x1963ec)) // SndSetSPSePanf
            return;
    L1963ec:
        r[2].ud[0] = 1;
    out:
        call.close(0x60, saves);
    }
    DC_RESUMES(0x196330, 0x196354, 0x196368, 0x196398, 0x1963b4, 0x1963cc, 0x1963dc, 0x1963ec);

    // _SOUND_OFF_COUNT(RS_STACKDATA *, int): it calls GetStackInt, EdSetSoundOffCount.
    DC_ROUTINE(0x196410, "_SOUND_OFF_COUNT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x196420: goto L196420;
        case 0x196458: goto L196458;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x196420)) // GetStackInt
            return;
    L196420:
        r[1].ud[0] = 0x1d40000;
        edEventInfo(call.ram).soundOffCount = r[2].uw[0];
        r[1].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(edEventInfo(call.ram).soundOffCount);
        r[1].ud[0] = sd(r[2].ud[0]) < 11 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0xa;
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).soundOffCount = r[2].uw[0];
        }
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).soundOffCount);
        if (call.callGuest(8, 0x177760, 0x196458)) // EdSetSoundOffCount
            return;
    L196458:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x196410, 0x196420, 0x196458);

    // _GET_V_ARG(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_ROUTINE(0x196470, "_GET_V_ARG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x196490: goto L196490;
        case 0x1964e8: goto L1964e8;
        case 0x1964bc: goto L1964bc;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[5];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x196490)) // GetStackInt
            return;
    L196490:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[3].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto L1964b0;
        }
        r[2] = {};
        goto L196500;
    L1964b0:
        r[6] = {};
        goto L1964ec;
        for (;;)
        {
        L1964bc:
            r[4] = r[17];
            r[17].ud[0] = sx(r[4].uw[0] + 0x8);
            r[3].ud[0] = 0x1d40000;
            r[5].ud[0] = sx(0x1d3d590u + (r[2].uw[0] << 4));
            r[3].ud[0] = sx((r[6].uw[0] << 2) + r[5].uw[0]);
            f[12] = word(call, r[3].uw[0]);
            if (call.callGuest(8, 0x18a400, 0x1964e8)) // SetStack
                return;
        L1964e8:
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
        L1964ec:
            r[3].ud[0] = sd(r[6].ud[0]) < sd(sx(r[16].uw[0] - 0x1)) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1964bc))
                return;
        }
        r[2].ud[0] = 1;
    L196500:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x196470, 0x196490, 0x1964e8, 0x1964bc);

    // _GET_I_ARG(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_ROUTINE(0x196520, "_GET_I_ARG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x196538: goto L196538;
        case 0x196578: goto L196578;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x196538)) // GetStackInt
            return;
    L196538:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[3].ud[0] = sd(r[2].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto L196558;
        }
        r[2] = {};
        goto L19657c;
    L196558:
        r[4] = r[16];
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3d5d0u + r[3].uw[0]);
        r[5].ud[0] = sx(DC_ELEMENT(EdEventInfo, iArgs, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x18a3e0, 0x196578)) // SetStack
            return;
    L196578:
        r[2].ud[0] = 1;
    L19657c:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x196520, 0x196538, 0x196578);

    // _GET_F_ARG(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_ROUTINE(0x196590, "_GET_F_ARG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1965a8: goto L1965a8;
        case 0x1965e8: goto L1965e8;
        default: break;
        }
        call.open(0x20, saves);
        r[16].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1965a8)) // GetStackInt
            return;
    L1965a8:
        if (sd(r[2].ud[0]) >= 0)
        {
            r[3].ud[0] = sd(r[2].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] != 0)
                goto L1965c8;
        }
        r[2] = {};
        goto L1965ec;
    L1965c8:
        r[4] = r[16];
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x1d40000;
        r[2].ud[0] = sx(0x1d3d5f0u + r[3].uw[0]);
        r[5].ud[0] = sx(DC_ELEMENT(EdEventInfo, fArgs, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x18a3e0, 0x1965e8)) // SetStack
            return;
    L1965e8:
        r[2].ud[0] = 1;
    L1965ec:
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x196590, 0x1965a8, 0x1965e8);

    // _EB_INIT(RS_STACKDATA *, int): it calls GetStackFloat, EBInit.
    DC_ROUTINE(0x196600, "_EB_INIT__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x196610: goto L196610;
        case 0x19661c: goto L19661c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a3a0, 0x196610)) // GetStackFloat
            return;
    L196610:
        f[12] = f[0];
        if (call.callGuest(8, 0x168110, 0x19661c)) // EBInit
            return;
    L19661c:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x196600, 0x196610, 0x19661c);

    // _EB_SET_MOTION(RS_STACKDATA *, int): it calls GetStackInt, GetChara, EBSetMotion.
    DC_ROUTINE(0x196630, "_EB_SET_MOTION__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x196670: goto L196670;
        case 0x19667c: goto L19667c;
        case 0x19669c: goto L19669c;
        case 0x19668c: goto L19668c;
        case 0x1966dc: goto L1966dc;
        default: break;
        }
        call.open(0x250, saves);
        r[18] = r[5];
        r[1].ud[0] = sd(r[18].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2] = {};
        }
        else
        {
            r[19].ud[0] = sx(r[4].uw[0] + 0x8);
            if (call.callGuest(8, 0x18a350, 0x196670)) // GetStackInt
                return;
        L196670:
            r[4] = r[2];
            if (call.callGuest(8, 0x18b210, 0x19667c)) // GetChara
                return;
        L19667c:
            r[16] = r[2];
            r[17] = {};
            goto L1966ac;
            for (;;)
            {
            L19668c:
                r[4] = r[19];
                r[19].ud[0] = sx(r[4].uw[0] + 0x8);
                if (call.callGuest(8, 0x18a350, 0x19669c)) // GetStackInt
                    return;
            L19669c:
                r[3].ud[0] = sx((r[17].uw[0] << 2) + call.sp());
                DC_ELEMENT(EbSetMotionScriptFrame, motions, call.ram, r[3].uw[0] + 0x50) = r[2].uw[0];
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L1966ac:
                r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(r[18].uw[0] - 0x1)) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x19668c))
                    return;
            }
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx((r[17].uw[0] << 2) + call.sp());
            DC_ELEMENT(EbSetMotionScriptFrame, motions, call.ram, r[2].uw[0] + 0x50) = r[3].uw[0];
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x50);
            if (call.callGuest(8, 0x1682b0, 0x1966dc)) // EBSetMotion
                return;
        L1966dc:
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x250, saves);
    }
    DC_RESUMES(0x196630, 0x196670, 0x19667c, 0x19669c, 0x19668c, 0x1966dc);

    // _EB_SET_KEY(RS_STACKDATA *, int): it calls GetStackFloat, GetStackInt, EBSetKey.
    DC_ROUTINE(0x196700, "_EB_SET_KEY__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x196728: goto L196728;
        case 0x19673c: goto L19673c;
        case 0x19675c: goto L19675c;
        case 0x196770: goto L196770;
        default: break;
        }
        call.open(0x50, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[17] = r[5];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x196728)) // GetStackFloat
            return;
    L196728:
        f[20] = f[0];
        r[4] = r[18];
        r[18].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x19673c)) // GetStackInt
            return;
    L19673c:
        r[16] = r[2];
        r[2] = {};
        r[3].ud[0] = sd(r[17].ud[0]) < 3 ? 1 : 0;
        if (r[3].ud[0] == 0)
        {
            r[4] = r[18];
            if (call.callGuest(8, 0x18a350, 0x19675c)) // GetStackInt
                return;
        }
    L19675c:
        f[12] = f[20];
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x168430, 0x196770)) // EBSetKey
            return;
    L196770:
        r[2].ud[0] = 1;
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x196700, 0x196728, 0x19673c, 0x19675c, 0x196770);

    // _EB_LOOP(RS_STACKDATA *, int): it calls EBLoop, SetStack.
    DC_ROUTINE(0x1967a0, "_EB_LOOP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1967b8: goto L1967b8;
        case 0x1967c8: goto L1967c8;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x168690, 0x1967b8)) // EBLoop
            return;
    L1967b8:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x1967c8)) // SetStack
            return;
    L1967c8:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1967a0, 0x1967b8, 0x1967c8);

    // _EB_INTRO_START(RS_STACKDATA *, int): it calls EBInitIntro.
    DC_ROUTINE(0x1967e0, "_EB_INTRO_START__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x1967f0: goto L1967f0;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x168200, 0x1967f0)) // EBInitIntro
            return;
    L1967f0:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x1967e0, 0x1967f0);

    // _EB_INTRO_LOOP(RS_STACKDATA *, int): it calls EBIntroLoop, SetStack.
    DC_ROUTINE(0x196810, "_EB_INTRO_LOOP__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x196828: goto L196828;
        case 0x196838: goto L196838;
        default: break;
        }
        call.open(0x20, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x1685c0, 0x196828)) // EBIntroLoop
            return;
    L196828:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x18a3e0, 0x196838)) // SetStack
            return;
    L196838:
        r[2].ud[0] = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x196810, 0x196828, 0x196838);

    // _EB_INTRO_END(RS_STACKDATA *, int): it calls EBExit.
    DC_ROUTINE(0x196850, "_EB_INTRO_END__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x196860: goto L196860;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x168560, 0x196860)) // EBExit
            return;
    L196860:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x196850, 0x196860);

    // _EB_DEBUG(RS_STACKDATA *, int): it calls GetStackInt, EBDebug.
    DC_ROUTINE(0x196880, "_EB_DEBUG__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x196890: goto L196890;
        case 0x19689c: goto L19689c;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x196890)) // GetStackInt
            return;
    L196890:
        r[4] = r[2];
        if (call.callGuest(8, 0x168420, 0x19689c)) // EBDebug
            return;
    L19689c:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x196880, 0x196890, 0x19689c);

    // _EB_FINISH_SOUND(RS_STACKDATA *, int): it calls GetStackInt, EBFinishSound.
    DC_ROUTINE(0x1968b0, "_EB_FINISH_SOUND__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1968cc: goto L1968cc;
        case 0x1968dc: goto L1968dc;
        case 0x1968ec: goto L1968ec;
        default: break;
        }
        call.open(0x30, saves);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1968cc)) // GetStackInt
            return;
    L1968cc:
        r[16] = r[2];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a350, 0x1968dc)) // GetStackInt
            return;
    L1968dc:
        r[4] = r[16];
        r[5] = r[2];
        if (call.callGuest(8, 0x1681f0, 0x1968ec)) // EBFinishSound
            return;
    L1968ec:
        r[2].ud[0] = 1;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x1968b0, 0x1968cc, 0x1968dc, 0x1968ec);

    // _LOAD_MAIN_CHARA(RS_STACKDATA *, int): it calls GetStackString, GetStackInt, EdLoadMainChara.
    DC_ROUTINE(0x196910, "_LOAD_MAIN_CHARA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x19692c: goto L19692c;
        case 0x196940: goto L196940;
        case 0x196950: goto L196950;
        case 0x196978: goto L196978;
        default: break;
        }
        call.open(0x30, saves);
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3d0, 0x19692c)) // GetStackString
            return;
    L19692c:
        r[16] = r[2];
        r[4] = r[3];
        r[3].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3d0, 0x196940)) // GetStackString
            return;
    L196940:
        r[17] = r[2];
        r[4] = r[3];
        if (call.callGuest(8, 0x18a350, 0x196950)) // GetStackInt
            return;
    L196950:
        r[6] = {};
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
        {
            r[2].ud[0] = 0x1d20000;
            r[6].ud[0] = 0x1d1b360;
        }
        r[4] = r[16];
        r[5] = r[17];
        if (call.callGuest(8, 0x181480, 0x196978)) // EdLoadMainChara
            return;
    L196978:
        r[2].ud[0] = 1;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x196910, 0x19692c, 0x196940, 0x196950, 0x196978);

    // _LOAD_FISHING_DATA(RS_STACKDATA *, int): it calls GetStackInt, FishingInit, FishingLoad, FishingLoadFish,
    // GetStackFloat, FishingSetRect, FishingSetWaterLevel, CEditGround::PickUpPoly and others.
    DC_ROUTINE(0x1969a0, "_LOAD_FISHING_DATA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        switch (call.from)
        {
        case 0x1969c4: goto L1969c4;
        case 0x1969d0: goto L1969d0;
        case 0x1969e4: goto L1969e4;
        case 0x1969fc: goto L1969fc;
        case 0x196a0c: goto L196a0c;
        case 0x196a28: goto L196a28;
        case 0x196a3c: goto L196a3c;
        case 0x196a58: goto L196a58;
        case 0x196a68: goto L196a68;
        case 0x196a78: goto L196a78;
        case 0x196a88: goto L196a88;
        case 0x196a94: goto L196a94;
        case 0x196abc: goto L196abc;
        case 0x196ad4: goto L196ad4;
        case 0x196af0: goto L196af0;
        case 0x196b08: goto L196b08;
        default: break;
        }
        r[1].ud[0] = 0xfffffffffffe0000ull;
        r[1].ud[0] = r[1].ud[0] | 0xbfb0;
        r[29].ud[0] = sx(call.sp() + r[1].uw[0]);
        sq(call.ram, (call.sp() + 0x20), &r[31]);
        sq(call.ram, (call.sp() + 0x10), &r[17]);
        sq(call.ram, call.sp(), &r[16]);
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a350, 0x1969c4)) // GetStackInt
            return;
    L1969c4:
        r[16] = r[2];
        if (call.callGuest(8, 0x1a9070, 0x1969d0)) // FishingInit
            return;
    L1969d0:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = 0x1d1b360;
        r[5].ud[0] = 8;
        if (call.callGuest(8, 0x1a87e0, 0x1969e4)) // FishingLoad
            return;
    L1969e4:
        r[4] = r[16];
        r[2].ud[0] = 0x1d20000;
        r[5].ud[0] = 0x1d1b360;
        r[6].ud[0] = 0x36;
        if (call.callGuest(8, 0x1a88f0, 0x1969fc)) // FishingLoadFish
            return;
    L1969fc:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x196a0c)) // GetStackFloat
            return;
    L196a0c:
        DC_MEMBER(BoxCorners, minX, call.ram, call.sp() + 0x40) = f[0];
        r[2].ud[0] = 0xffffffffc47a0000ull;
        DC_MEMBER(BoxCorners, minY, call.ram, call.sp() + 0x44) = r[2].uw[0];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x196a28)) // GetStackFloat
            return;
    L196a28:
        DC_MEMBER(BoxCorners, minZ, call.ram, call.sp() + 0x48) = f[0];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x196a3c)) // GetStackFloat
            return;
    L196a3c:
        DC_MEMBER(BoxCorners, maxX, call.ram, call.sp() + 0x30) = f[0];
        r[2].ud[0] = 0x447a0000;
        DC_MEMBER(BoxCorners, maxY, call.ram, call.sp() + 0x34) = r[2].uw[0];
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x196a58)) // GetStackFloat
            return;
    L196a58:
        DC_MEMBER(BoxCorners, maxZ, call.ram, call.sp() + 0x38) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1a9260, 0x196a68)) // FishingSetRect
            return;
    L196a68:
        r[4] = r[17];
        r[17].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x196a78)) // GetStackFloat
            return;
    L196a78:
        f[12] = f[0];
        r[4] = r[17];
        if (call.callGuest(8, 0x18a3a0, 0x196a88)) // GetStackFloat
            return;
    L196a88:
        f[13] = f[0];
        if (call.callGuest(8, 0x1a9190, 0x196a94)) // FishingSetWaterLevel
            return;
    L196a94:
        r[16] = {};
        r[1].ud[0] = 0x1d40000;
        r[4].ud[0] = sx(edEventInfo(call.ram).ground);
        if (r[4].ud[0] != 0)
        {
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[6].ud[0] = sx(call.sp() + 0x30);
            r[7] = {};
            if (call.callGuest(8, 0x1a4f50, 0x196abc)) // CEditGround::PickUpPoly
                return;
        L196abc:
            r[16] = r[2];
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29b100;
            r[5] = r[16];
            if (call.callGuest(8, 0x104698, 0x196ad4)) // printf
                return;
        L196ad4:
            r[1].ud[0] = sd(r[16].ud[0]) < 1025 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29b110;
                if (call.callGuest(8, 0x104698, 0x196af0)) // printf
                    return;
            L196af0:
                if (call.checkpoint(32, 0x196af0))
                    return;
                goto L196af0;
            }
        }
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[5] = r[16];
        if (call.callGuest(8, 0x1a91e0, 0x196b08)) // FishingSetCPoly
            return;
    L196b08:
        r[2].ud[0] = 1;
        lq(call.ram, (call.sp() + 0x20), &r[31]);
        lq(call.ram, (call.sp() + 0x10), &r[17]);
        lq(call.ram, call.sp(), &r[16]);
        r[1].ud[0] = 0x10000;
        r[1].ud[0] = r[1].ud[0] | 0x4050;
        r[29].ud[0] = sx(call.sp() + r[1].uw[0]);
        return;
    }
    DC_RESUMES(0x1969a0, 0x1969c4, 0x1969d0, 0x1969e4, 0x1969fc, 0x196a0c, 0x196a28, 0x196a3c, 0x196a58, 0x196a68,
               0x196a78, 0x196a88, 0x196a94, 0x196abc, 0x196ad4, 0x196af0, 0x196b08);

    // _GOTO_FISHING(RS_STACKDATA *, int): it calls GetChara, CFrame::SearchFrame, CFrame::GetWorldPosition,
    // FishLineInit.
    DC_ROUTINE(0x196b30, "_GOTO_FISHING__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x196b48: goto L196b48;
        case 0x196b78: goto L196b78;
        case 0x196bac: goto L196bac;
        case 0x196bc8: goto L196bc8;
        case 0x196bd4: goto L196bd4;
        default: break;
        }
        call.open(0x40, saves);
        r[4].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x18b210, 0x196b48)) // GetChara
            return;
    L196b48:
        r[16] = r[2];
        if (r[16].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[4] = r[16];
            r[5].ud[0] = sx(call.sp() + 0x20);
            r[25].ud[0] = sx(DC_MEMBER(CCharacterVtbl, getPositionPtr, call.ram, DC_FIELD(CCharacter, vtable, call.ram, r[16].uw[0]) + 0xa0));
            if (call.callGuest(8, r[25].uw[0], 0x196b78))
                return;
        L196b78:
            r[2].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = 0x269c40;
                r[3].ud[0] = sx(call.sp() + 0x30);
                lq(call.ram, r[2].uw[0], &r[2]);
                sq(call.ram, r[3].uw[0], &r[2]);
                r[4].ud[0] = sx(DC_FIELD(CCharacter, rootFrame, call.ram, r[16].uw[0]));
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b130;
                if (call.callGuest(8, 0x128700, 0x196bac)) // CFrame::SearchFrame
                    return;
            L196bac:
                if (r[2].ud[0] != 0)
                {
                    r[4] = r[2];
                    r[5].ud[0] = sx(call.sp() + 0x20);
                    r[6].ud[0] = sx(call.sp() + 0x30);
                    if (call.callGuest(8, 0x128d60, 0x196bc8)) // CFrame::GetWorldPosition
                        return;
                }
            L196bc8:
                r[4].ud[0] = sx(call.sp() + 0x20);
                if (call.callGuest(8, 0x1a9bf0, 0x196bd4)) // FishLineInit
                    return;
            }
        L196bd4:
            r[1].ud[0] = 0x1d40000;
            edEventInfo(call.ram).result = 0xb;
            r[2].ud[0] = 1;
        }
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x196b30, 0x196b48, 0x196b78, 0x196bac, 0x196bc8, 0x196bd4);

    // _INIT_FISH(RS_STACKDATA *, int): it calls GetStackFloat, FishingInitFish.
    DC_ROUTINE(0x196c00, "_INIT_FISH__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x196c14: goto L196c14;
        case 0x196c30: goto L196c30;
        case 0x196c44: goto L196c44;
        case 0x196c58: goto L196c58;
        case 0x196c68: goto L196c68;
        default: break;
        }
        call.open(0x30, saves);
        r[5].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x196c14)) // GetStackFloat
            return;
    L196c14:
        DC_MEMBER(BoxCorners, minX, call.ram, call.sp() + 0x20) = f[0];
        r[3].ud[0] = sx(call.sp() + 0x24);
        DC_MEMBER(BoxCorners, minY, call.ram, r[3].uw[0]) = 0;
        r[4] = r[5];
        r[5].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x196c30)) // GetStackFloat
            return;
    L196c30:
        DC_MEMBER(BoxCorners, minZ, call.ram, call.sp() + 0x28) = f[0];
        r[4] = r[5];
        r[5].ud[0] = sx(r[4].uw[0] + 0x8);
        if (call.callGuest(8, 0x18a3a0, 0x196c44)) // GetStackFloat
            return;
    L196c44:
        DC_MEMBER(BoxCorners, maxX, call.ram, call.sp() + 0x10) = f[0];
        DC_MEMBER(BoxCorners, minY, call.ram, r[3].uw[0]) = 0;
        r[4] = r[5];
        if (call.callGuest(8, 0x18a3a0, 0x196c58)) // GetStackFloat
            return;
    L196c58:
        DC_MEMBER(BoxCorners, maxZ, call.ram, call.sp() + 0x18) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x1a9460, 0x196c68)) // FishingInitFish
            return;
    L196c68:
        r[2].ud[0] = 1;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x196c00, 0x196c14, 0x196c30, 0x196c44, 0x196c58, 0x196c68);

    // _EXIT_FISHING(RS_STACKDATA *, int): it calls FishingExit.
    DC_ROUTINE(0x196c80, "_EXIT_FISHING__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x196c90: goto L196c90;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x1a90f0, 0x196c90)) // FishingExit
            return;
    L196c90:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x196c80, 0x196c90);

    // _SET_FISHING_ESA(RS_STACKDATA *, int): it calls GetStackInt, FishingLoadEsa.
    DC_ROUTINE(0x196cb0, "_SET_FISHING_ESA__FP12RS_STACKDATAi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x196cc0: goto L196cc0;
        case 0x196cd8: goto L196cd8;
        default: break;
        }
        call.open(0x10, saves);
        if (call.callGuest(8, 0x18a350, 0x196cc0)) // GetStackInt
            return;
    L196cc0:
        r[4] = r[2];
        r[1].ud[0] = 0x1d40000;
        r[5].ud[0] = sx(edEventInfo(call.ram).itemFrames[0]);
        r[6].ud[0] = 0x28;
        if (call.callGuest(8, 0x1a8f50, 0x196cd8)) // FishingLoadEsa
            return;
    L196cd8:
        r[2].ud[0] = 1;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x196cb0, 0x196cc0, 0x196cd8);
}
