// The town editor's event scripts: EdSetEventScript loads a script (its stack, its calls, its messages and the
// external functions' table) and EdEventInit resets the event message windows, loads the script and runs its first
// step. Whether a script is set, and a word EdEventInit clears (written nowhere else, read nowhere), left guest RAM
// for the native world (world.h: edEventScriptSet, edEventInitWord).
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
    DC_FUNCTION(0x18bf40, "_SKIP__FP12RS_STACKDATAi", int, _SKIP, (int args, int count))
    {
        world().edSkip = GetStackInt(args);
        return 1;
    }

    // int _CLEAR_VILLAGER_BUFF(RS_STACKDATA *args, int count): the villager buffer (0x1D1B360) set back to the
    // event script's stack (its base + 16 x its used count, the free count less it), its fill 0; 1.
    DC_FUNCTION(0x18d4b0, "_CLEAR_VILLAGER_BUFF__FP12RS_STACKDATAi", int, _CLEAR_VILLAGER_BUFF, (int args, int count))
    {
        World &w = world();
        Pointer<CDataAlloc2> edEventStack(w.edEventStack);
        int used = edEventStack->used;
        edVillagerBuffer().base = edEventStack->base + (used << 4);
        edVillagerBuffer().size = edEventStack->size - used;
        edVillagerBuffer().used = 0;
        return 1;
    }

    // int EdInitEventParam(): the simple part (EdInitEventParamSimple), the villager buffer set back (as
    // _CLEAR_VILLAGER_BUFF) when there is an event stack, the 320 texture animations cleared and given to the
    // player's character (unless 0x1D3D220) and to each villager (its vtable's + 0xC4 first), each villager's texture
    // block deleted; the player's three animation words reset (0, 0, -1.0f). 1.
    DC_FUNCTION(0x197220, "EdInitEventParam__Fv", int, EdInitEventParam, ())
    {
        World &w = world();
        EdInitEventParamSimple();
        Pointer<CDataAlloc2> edEventStack(w.edEventStack);
        if (edEventStack)
        {
            int used = edEventStack->used;
            edVillagerBuffer().base = edEventStack->base + (used << 4);
            edVillagerBuffer().size = edEventStack->size - used;
            edVillagerBuffer().used = 0;
        }
        for (int i = 0; turn(i < 320); i++)
            CTexAnimeData_Initialize(((i * 11) << 3) + 0x1d41970);
        if (!edEventInfo().playerTexAnime)
            CCharacter_InitializeTexAnime(edEventInfo().player, 0x1d41970, 320);
        for (int i2 = 0; turn(i2 < int(edEventInfo().villagerCount)); i2++)
        {
            int n = i2 * 5280;
            Pointer<CCharacter> character(edEventInfo().villagers + n);
            callAt<void>(Pointer<CCharacterVtbl>(character->vtable)->initialize, int(character.address));
            CCharacter_InitializeTexAnime(edEventInfo().villagers + n, 0x1d41970, 320);
            CTextureManager_DeleteTextureBlock(0x1c75870, edEventInfo().charaBlockBase + i2);
        }
        Pointer<CCharacter> player(edEventInfo().player);
        if (!player)
            return 1;
        player->motionNo = 0;
        player->motionFlags = 0;
        player->motionOverride = Float(-1.0f).bits;
        return 1;
    }

    // char *get_pack_file(): the event script's active pack file (the table at 0x1D4A4D0 by the active index).
    DC_FUNCTION(0x18c2a0, "get_pack_file__Fv", int, get_pack_file, ())
    {
        return *Pointer<uint32_t>((world().edActiveFile << 2) + 0x1d4a4d0);
    }

    // void *get_buffer(): the event script's active buffer record: 0x1D1B380 for kind 1, else 0x1D1B370.
    DC_FUNCTION(0x18c2c0, "get_buffer__Fv", int, get_buffer, ())
    {
        return world().edActiveBuffer == 1 ? 0x1d1b380 : 0x1d1b370;
    }

    // int _ACTIVE_FILE_BUFFER(RS_STACKDATA *args, int count): the active file (its two ints: the index, kept to
    // 0..15, else 0) and buffer kind; 1.
    DC_FUNCTION(0x18c2f0, "_ACTIVE_FILE_BUFFER__FP12RS_STACKDATAi", int, _ACTIVE_FILE_BUFFER, (int args, int count))
    {
        World &w = world();
        w.edActiveFile = GetStackInt(args);
        w.edActiveBuffer = GetStackInt(args + 8);
        int edActiveFile = w.edActiveFile;
        if (edActiveFile < 0)
        {
            w.edActiveFile = 0;
            return 1;
        }
        if (edActiveFile < 16)
            return 1;
        w.edActiveFile = 0;
        return 1;
    }

    // int EdInitEventParamSimple(): the event state cleared: the cameras' and the event's words (-1, -1.0f, 0), the
    // active file and buffer, 16 slots' flags (0, 1, 1, 1, 0, 0), 266 action sequences' two words, ten action
    // sequences (CActionSeq::Initialize over the 266), the two sprite tables (32 x 4), texture blocks 45..49
    // deleted, the 32 object handles (0x1D3D620, 0x700 bytes), the character at 0x1D48FB0, the sprites while there
    // are (InitSprite), the object animations (ClearObjAnime(-1)); 1.
    DC_FUNCTION(0x196f00, "EdInitEventParamSimple__Fv", int, EdInitEventParamSimple, ())
    {
        World &w = world();
        edEventInfo().nextEvent = -1;
        edEventInfo().fadeoutEvent = -1;
        edEventInfo().interiorNo = -1;
        edEventInfo().projection = Float(-1.0f).bits;
        edEventInfo().result = 0;
        w.edEventFieldShown = 0;
        w.edScriptMenu = 0;
        currentDir().firstChar = 0;
        w.edActiveFile = 0;
        w.edActiveBuffer = 0;
        w.edFollowChara = 0;
        w.edCamRefChara = 0;
        w.edCamRefObject = 0;
        w.edCamPosObject = 0;
        syncCameraRefOffset().x = 0;
        syncCameraRefOffset().y = 0;
        syncCameraRefOffset().z = 0;
        edEventInfo().npcCollision = 0;
        edEventInfo().npcDraw = 1;
        edEventInfo().npcDrawShadow = 1;
        edEventInfo().npcFootSound = 1;
        edEventInfo().npcStop = 0;
        for (int i = 0; turn(i < 16); i++)
        {
            int n = i << 2;
            Element(EdEventInfo, npcCollisionOf, uint32_t(n + 0x1d3d244)) = 0;
            Element(EdEventInfo, npcDrawOf, uint32_t(n + 0x1d3d284)) = 1;
            Element(EdEventInfo, npcDrawShadowOf, uint32_t(n + 0x1d3d2c4)) = 1;
            Element(EdEventInfo, npcFootSoundOf, uint32_t(n + 0x1d3d304)) = 1;
            Element(EdEventInfo, npcStopOf, uint32_t(n + 0x1d3d344)) = 0;
            Element(EdEventInfo, npcDrawBefore, uint32_t(n + 0x1d3d384)) = 0;
        }
        for (int i2 = 0; turn(i2 < 266); i2++)
        {
            int n2 = i2 << 5;
            *Pointer<uint32_t>(n2 + 0x1d3f010) = 0;
            *Pointer<uint32_t>(n2 + 0x1d3f01c) = 0;
        }
        for (int i3 = 0; turn(i3 < 10); i3++)
            CActionSeq_Initialize(((i3 * 13) << 4) + 0x1d41150, 0x1d3f010, 266);
        CSpriteTable_Initialize(0x1d48e70, 0x1d48770, 32, 4);
        CSpriteTable_ClearPointer(0x1d48e70);
        CSpriteTable_Initialize(0x1d48f10, 0x1d48770, 32, 4);
        CSpriteTable_ClearPointer(0x1d48f10);
        for (int i4 = 45; turn(i4 < 50); i4++)
            CTextureManager_DeleteTextureBlock(0x1c75870, i4);
        at_103568(0x1d3d620, 0, 1792);
        w.edEventDebugCamera = 0;
        w.edEventPaused = 0;
        for (int i5 = 0; turn(i5 <= 0); i5++)
            Element(EdEventInfo, itemFrames, uint32_t((i5 << 2) + 0x1d3d42c)) = 0;
        CCharacter_Initialize(0x1d48fb0);
        for (int i6 = 0; turn(i6 < 16); i6++)
        {
            int sprite = GetSprite(i6);
            if (!sprite)
                break;
            InitSprite(sprite);
        }
        ClearObjAnime(-1);
        edEventInfo().windW = Float(-1.0f).bits;
        edEventInfo().soundOffCount = 0;
        return 1;
    }

    // int _GET_DUNGEON_FLOOR(RS_STACKDATA *ret, int count): the dungeon floor onto the script's stack; 1.
    DC_FUNCTION(0x18c0c0, "_GET_DUNGEON_FLOOR__FP12RS_STACKDATAi", int, _GET_DUNGEON_FLOOR, (int ret, int count))
    {
        SetStack(ret, world().dungeonFloor);
        return 1;
    }

    // int _GET_OLD_MAPNO(RS_STACKDATA *ret, int count): the map main ran before this one (mainOldMap) plus 1 onto
    // the script's stack (SetStack); 1.
    DC_FUNCTION(0x18c060, "_GET_OLD_MAPNO__FP12RS_STACKDATAi", int, _GET_OLD_MAPNO, (int ret, int count))
    {
        SetStack(ret, world().mainOldMap + 1);
        return 1;
    }

    // int _WORLD_MAP(RS_STACKDATA *ret, int count): when its argument is a script variable (its first word 3) the
    // world map opened: the variable's address (+ 4) kept for the pick (edWorldMapResult: EdEventMode writes the
    // map's number + 1 there when it closes) and the event menu's kind 7; 1. Otherwise 0.
    DC_FUNCTION(0x18bf00, "_WORLD_MAP__FP12RS_STACKDATAi", int, _WORLD_MAP, (Pointer<ScriptStackData> ret, int count))
    {
        World &w = world();
        if (ret->type != 3)
            return 0;
        w.edWorldMapResult = ret->value;
        w.edScriptMenu = 7;
        return 1;
    }

    // int _DRAW_THUNDER(RS_STACKDATA *args, int count): the town editor's thunder drawn or not by the argument
    // (GetStackInt: edThunder, which MainDraw reads); 1.
    DC_FUNCTION(0x1934d0, "_DRAW_THUNDER__FP12RS_STACKDATAi", int, _DRAW_THUNDER, (int args, int count))
    {
        world().edThunder = GetStackInt(args);
        return 1;
    }

    // int _SYNC_CAMERA_POS_OBJ(RS_STACKDATA *args, int count): the camera's place follows the object handle of the
    // argument (GetStackInt, GetObjHandle: edCamPosObject, which EdEventMode reads); 1.
    DC_FUNCTION(0x192b20, "_SYNC_CAMERA_POS_OBJ__FP12RS_STACKDATAi", int, _SYNC_CAMERA_POS_OBJ, (int args, int count))
    {
        world().edCamPosObject = GetObjHandle(GetStackInt(args));
        return 1;
    }

    // int _RELEASE_CAMERA_POS_OBJ(RS_STACKDATA *args, int count): edCamPosObject cleared; 1.
    DC_FUNCTION(0x192b60, "_RELEASE_CAMERA_POS_OBJ__FP12RS_STACKDATAi", int, _RELEASE_CAMERA_POS_OBJ, (int args, int count))
    {
        world().edCamPosObject = 0;
        return 1;
    }

    // int _SYNC_CAMERA_REF_CHARA(RS_STACKDATA *args, int count): the camera looks at the character of the argument
    // (GetChara: edCamRefChara); with 4 arguments the offset (0x1D3EF80..88) from the next three floats, else 0; 1.
    DC_FUNCTION(0x192980, "_SYNC_CAMERA_REF_CHARA__FP12RS_STACKDATAi", int, _SYNC_CAMERA_REF_CHARA, (int args, int count))
    {
        int n = args + 8;
        world().edCamRefChara = GetChara(GetStackInt(args));
        if (count != 4)
        {
            syncCameraRefOffset().x = 0;
            syncCameraRefOffset().y = 0;
            syncCameraRefOffset().z = 0;
            return 1;
        }
        int n2 = n + 8;
        syncCameraRefOffset().x = GetStackFloat(n).bits;
        syncCameraRefOffset().y = GetStackFloat(n2).bits;
        syncCameraRefOffset().z = GetStackFloat(n2 + 8).bits;
        return 1;
    }

    // int _RELEASE_CAMERA_REF_CHARA(RS_STACKDATA *args, int count): edCamRefChara cleared; 1.
    DC_FUNCTION(0x192a40, "_RELEASE_CAMERA_REF_CHARA__FP12RS_STACKDATAi", int, _RELEASE_CAMERA_REF_CHARA, (int args, int count))
    {
        world().edCamRefChara = 0;
        return 1;
    }

    // int _SYNC_CAMERA_REF_OBJ(RS_STACKDATA *args, int count): the camera looks at the object handle of the argument
    // (GetObjHandle: edCamRefObject); with 4 arguments the offset (0x1D3EF80..88) from the next three floats, else 0;
    // 1.
    DC_FUNCTION(0x192a50, "_SYNC_CAMERA_REF_OBJ__FP12RS_STACKDATAi", int, _SYNC_CAMERA_REF_OBJ, (int args, int count))
    {
        int n = args + 8;
        world().edCamRefObject = GetObjHandle(GetStackInt(args));
        if (count != 4)
        {
            syncCameraRefOffset().x = 0;
            syncCameraRefOffset().y = 0;
            syncCameraRefOffset().z = 0;
            return 1;
        }
        int n2 = n + 8;
        syncCameraRefOffset().x = GetStackFloat(n).bits;
        syncCameraRefOffset().y = GetStackFloat(n2).bits;
        syncCameraRefOffset().z = GetStackFloat(n2 + 8).bits;
        return 1;
    }

    // int _RELEASE_CAMERA_REF_OBJ(RS_STACKDATA *args, int count): edCamRefObject cleared; 1.
    DC_FUNCTION(0x192b10, "_RELEASE_CAMERA_REF_OBJ__FP12RS_STACKDATAi", int, _RELEASE_CAMERA_REF_OBJ, (int args, int count))
    {
        world().edCamRefObject = 0;
        return 1;
    }

    // int _GOTO_USE_ITEM(RS_STACKDATA *args, int count): when the first argument is a record (kind 3) it is kept
    // (edUseItemRecord: EdEventMode writes the item there), the other arguments are the items to choose from (-1
    // ended: EdUseItemInit, EdSetUseItem) and the menu asked for is 5 (edScriptMenu); 1, else 0.
    DC_FUNCTION(0x18bdf0, "_GOTO_USE_ITEM__FP12RS_STACKDATAi", int, _GOTO_USE_ITEM, (Pointer<ScriptStackData> args, int count))
    {
        Frame<0xc0> frame;
        World &w = world();
        if (args->type != 3)
            return 0;
        w.edUseItemRecord = args->value;
        int n = args.address + 8;
        int i;
        for (i = 0; turn(i < count - 1); i++)
        {
            int n2 = n;
            n = n2 + 8;
            Pointer<GotoUseItemScriptFrame>(frame + 0)->items[i] = GetStackInt(n2);
        }
        Pointer<GotoUseItemScriptFrame>(frame + 0)->items[i] = -1;
        EdUseItemInit();
        EdSetUseItem(frame + 0x40);
        w.edScriptMenu = 5;
        return 1;
    }

    // int _GOTO_CHANGE_ESA(RS_STACKDATA *args, int count): as _GOTO_USE_ITEM with the baits' list (0x269AE0, 32
    // words) and menu 9; 1, else 0.
    DC_FUNCTION(0x18c1c0, "_GOTO_CHANGE_ESA__FP12RS_STACKDATAi", int, _GOTO_CHANGE_ESA, (Pointer<ScriptStackData> args, int count))
    {
        Frame<0x90> frame;
        World &w = world();
        if (args->type != 3)
            return 0;
        w.edUseItemRecord = args->value;
        int i = 0x269ae0;
        int i2 = frame + 0x10;
        int i3 = 4;
        while (turn(true))
        {
            Quad quad = *Pointer<Quad>(i);
            Quad quad2 = *Pointer<Quad>(i + 16);
            i += 32;
            i3--;
            *Pointer<Quad>(i2) = quad;
            *Pointer<Quad>(i2 + 16) = quad2;
            i2 += 32;
            if (i3 <= 0)
            {
                EdUseItemInit();
                EdSetUseItem(frame + 0x10);
                w.edScriptMenu = 9;
                return 1;
            }
        }
    }

    // int _NAME_REGISTRY(RS_STACKDATA *, int): the name entry for the stack's number, the town menu 6.
DC_FUNCTION(0x18bec0, "_NAME_REGISTRY__FP12RS_STACKDATAi", int, _NAME_REGISTRY, (int a0, int a1))
    {
        EdSetNameRegChara(GetStackInt(a0));
        world().edScriptMenu = 6;
        return 1;
    }

    // int _GOTO_FP_CHANGE(RS_STACKDATA *, int): the town menu 8 (the FP exchange).
    DC_FUNCTION(0x18c180, "_GOTO_FP_CHANGE__FP12RS_STACKDATAi", int, _GOTO_FP_CHANGE, (int a0, int a1))
    {
        world().edScriptMenu = 8;
        return 1;
    }

    // int _GOTO_FISH_RANKING(RS_STACKDATA *, int): the town menu 10 (the fishing ranking).
    DC_FUNCTION(0x18c1a0, "_GOTO_FISH_RANKING__FP12RS_STACKDATAi", int, _GOTO_FISH_RANKING, (int a0, int a1))
    {
        world().edScriptMenu = 10;
        return 1;
    }

    // int _SET_CAMERA(RS_STACKDATA *, int): the town camera from the stack (its place, target, character).
    DC_FUNCTION(0x191a50, "_SET_CAMERA__FP12RS_STACKDATAi", int, _SET_CAMERA, (int a0, int a1))
    {
        Frame<0x60> frame;
        Pointer<decomp::CCamera> camera(edEventInfo().camera);
        if (!camera)
            return 0;
        GetPosition(a0, frame + 0x40);
        GetPosition(a0 + 24, frame + 0x50);
        Float stackFloat = GetStackFloat(a0 + 48);
        world().edFollowChara = 0;
        CCameraFollow_FollowOff(camera);
        CCamera_SetNextPos(camera, 0, asFloat(Pointer<FVector>(frame + 0x40)->x), asFloat(Member(FVector, y, frame + 0x44)), asFloat(Member(FVector, z, frame + 0x48)));
        CCamera_SetNextRef(camera, 0, asFloat(Pointer<FVector>(frame + 0x50)->x), asFloat(Member(FVector, y, frame + 0x54)), asFloat(Member(FVector, z, frame + 0x58)));
        CCamera_SetSpeed(camera, stackFloat);
        if (stackFloat <= 1.0f)
        {
            CCamera_SetPos(camera, frame + 0x40);
            CCamera_SetRef(camera, frame + 0x50);
            callAt<void>(Pointer<CCameraVtbl>(camera->vtable)->step, int(camera.address), int(-1));
        }
        return 1;
    }

    // int _SET_CAMERA_POS(RS_STACKDATA *, int): the town camera's place from the stack.
    DC_FUNCTION(0x191b80, "_SET_CAMERA_POS__FP12RS_STACKDATAi", int, _SET_CAMERA_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        int camera = edEventInfo().camera;
        if (!camera)
            return 0;
        world().edFollowChara = 0;
        CCameraFollow_FollowOff(camera);
        GetPosition(a0, frame + 0x30);
        CCamera_SetNextPos(camera, 0, asFloat(Pointer<FVector>(frame + 0x30)->x), asFloat(Member(FVector, y, frame + 0x34)), asFloat(Member(FVector, z, frame + 0x38)));
        return 1;
    }

    // int _SET_CAMERA_REF(RS_STACKDATA *, int): the town camera's target from the stack.
    DC_FUNCTION(0x191c90, "_SET_CAMERA_REF__FP12RS_STACKDATAi", int, _SET_CAMERA_REF, (int a0, int a1))
    {
        Frame<0x40> frame;
        int camera = edEventInfo().camera;
        if (!camera)
            return 0;
        world().edFollowChara = 0;
        CCameraFollow_FollowOff(camera);
        GetPosition(a0, frame + 0x30);
        CCamera_SetNextRef(camera, 0, asFloat(Pointer<FVector>(frame + 0x30)->x), asFloat(Member(FVector, y, frame + 0x34)), asFloat(Member(FVector, z, frame + 0x38)));
        return 1;
    }

    // int _SET_FOLLOW_CAMERA(RS_STACKDATA *, int): the follow camera on a character (edFollowChara), its angle, height
    // and distance from the stack.
    DC_FUNCTION(0x191e00, "_SET_FOLLOW_CAMERA__FP12RS_STACKDATAi", int, _SET_FOLLOW_CAMERA, (Pointer<ScriptStackData> a0, int a1))
    {
        Frame<0x80> frame;
        World &w = world();
        Pointer<decomp::CCamera> camera(edEventInfo().camera);
        if (!camera)
            return 0;
        int n;
        if (a0->type)
        {
            GetPosition(a0, frame + 0x60);
            n = a0.address + 24;
            w.edFollowChara = 0;
        }
        else
        {
            n = a0.address + 8;
            int stackInt = GetStackInt(a0);
            if (stackInt == -1)
                w.edFollowChara = edEventInfo().player;
            else
                w.edFollowChara = GetNPC(stackInt);
            Pointer<CCharacter> edFollowChara(w.edFollowChara);
            if (edFollowChara)
                callAt<void>(Pointer<CCharacterVtbl>(edFollowChara->vtable)->getPositionPtr, int(edFollowChara.address), int(frame + 0x60));
        }
        for (int i = 0; turn(i < 4); i++)
        {
            int n2 = n;
            n = n2 + 8;
            Pointer<SetFollowCameraFrame>(frame + 0)->args[i] = GetStackFloat(n2).bits;
        }
        int n3 = frame + 0x74;
        Member(SetFollowCameraFrame, rot.y, uint32_t(n3)) = Member(SetFollowCameraFrame, args[2], frame + 0x48);
        int n4 = frame + 0x70;
        GetWorldRot(n4, n4);
        CCameraFollow_FollowOn(camera);
        Float y = asFloat(Member(FVector, y, frame + 0x64));
        Float z = asFloat(Member(FVector, z, frame + 0x68));
        CCameraFollow_SetFollow(camera, asFloat(Pointer<FVector>(frame + 0x60)->x), y, z);
        CCameraFollow_SetHeight(camera, asFloat(Member(SetFollowCameraFrame, args[0], frame + 0x40)));
        CCameraFollow_SetDistance(camera, asFloat(Member(SetFollowCameraFrame, args[1], frame + 0x44)));
        CCameraFollow_SetAngle(camera, asFloat(*Pointer<uint32_t>(n3)));
        CCameraFollow_SetAngleSoon(camera, asFloat(*Pointer<uint32_t>(n3)));
        Float args = asFloat(Member(SetFollowCameraFrame, args[3], frame + 0x4c));
        CCamera_SetSpeed(camera, args);
        if (args <= 1.0f)
            callAt<void>(Pointer<CCameraVtbl>(camera->vtable)->step, int(camera.address), int(-1), Float(args), Float(y), Float(z));
        CCameraFollow_FollowOn(camera);
        return 1;
    }

    // int _CAMERA_STEP(RS_STACKDATA *, int): the town camera's step speed from the stack.
    DC_FUNCTION(0x192140, "_CAMERA_STEP__FP12RS_STACKDATAi", int, _CAMERA_STEP, (int a0, int a1))
    {
        Frame<0x30> frame;
        World &w = world();
        int camera = edEventInfo().camera;
        if (!camera)
            return 1;
        Pointer<CCharacter> edFollowChara(w.edFollowChara);
        if (edFollowChara)
        {
            callAt<void>(Pointer<CCharacterVtbl>(edFollowChara->vtable)->getPositionPtr, int(edFollowChara.address), int(frame + 0x20));
            CCameraFollow_SetFollow(camera, asFloat(Pointer<FVector>(frame + 0x20)->x), asFloat(Member(FVector, y, frame + 0x24)) + asFloat(*Pointer<uint32_t>(0x2a1940)) * asFloat(Pointer<CCharacter>(w.edFollowChara)->shopTalkScale), asFloat(Member(FVector, z, frame + 0x28)));
        }
        return 1;
    }

    // int _CHECK_PLACE(RS_STACKDATA *, int): the script's CHECK_PLACE: inside a house or not.
    DC_FUNCTION(0x1907d0, "_CHECK_PLACE__FP12RS_STACKDATAi", int, _CHECK_PLACE, (int a0, int a1))
    {
        SetStack(a0, world().edInterior);
        return 1;
    }

    // int _SET_OUT_BGM_NO(RS_STACKDATA *, int): the script's SET_OUT_BGM_NO: the music before going in kept.
    DC_FUNCTION(0x195e30, "_SET_OUT_BGM_NO__FP12RS_STACKDATAi", int, _SET_OUT_BGM_NO, (int a0, int a1))
    {
        world().edBeforeInBgm = GetStackInt(a0);
        return 1;
    }

    // int _GET_OUT_BGM_NO(RS_STACKDATA *, int): the script's GET_OUT_BGM_NO.
    DC_FUNCTION(0x195e60, "_GET_OUT_BGM_NO__FP12RS_STACKDATAi", int, _GET_OUT_BGM_NO, (int a0, int a1))
    {
        SetStack(a0, world().edBeforeInBgm);
        return 1;
    }

    // int _LOAD_BGM(RS_STACKDATA *, int): the script's LOAD_BGM.
    DC_FUNCTION(0x195c70, "_LOAD_BGM__FP12RS_STACKDATAi", int, _LOAD_BGM, (int a0, int a1))
    {
        StartReadBG();
        int stackInt = GetStackInt(a0);
        return SndBgmLoadBG(stackInt, world().readBuffer, 0);
    }

    // int _LOAD_SOUND_SET(RS_STACKDATA *, int): the script's LOAD_SOUND_SET.
    DC_FUNCTION(0x195bd0, "_LOAD_SOUND_SET__FP12RS_STACKDATAi", int, _LOAD_SOUND_SET, (int a0, int a1))
    {
        StartReadBG();
        int stackInt = GetStackInt(a0);
        return SndSoundLoadBG(stackInt, world().readBuffer, 0);
    }

    // int _LOAD_VOICE_SET(RS_STACKDATA *, int): the script's LOAD_VOICE_SET.
    DC_FUNCTION(0x195c20, "_LOAD_VOICE_SET__FP12RS_STACKDATAi", int, _LOAD_VOICE_SET, (int a0, int a1))
    {
        StartReadBG();
        int stackInt = GetStackInt(a0);
        return SndVoiceLoadBG(stackInt, world().readBuffer, 0);
    }

    // int _LOAD_SPECIAL_SE(RS_STACKDATA *, int): the script's LOAD_SPECIAL_SE.
    DC_FUNCTION(0x196230, "_LOAD_SPECIAL_SE__FP12RS_STACKDATAi", int, _LOAD_SPECIAL_SE, (int a0, int a1))
    {
        StartReadBG();
        int stackInt = GetStackInt(a0);
        SndSPSeLoadBG(stackInt, world().readBuffer, 0);
        return 1;
    }

    // int _LOAD_ITEM_FILE(RS_STACKDATA *, int): the script's LOAD_ITEM_FILE.
    DC_FUNCTION(0x18da50, "_LOAD_ITEM_FILE__FP12RS_STACKDATAi", int, _LOAD_ITEM_FILE, (int a0, int a1))
    {
        Frame<0x130> frame;
        EdGetItemFile(GetStackInt(a0), frame + 0x20, frame + 0xa0);
        if (!Member(LoadItemFileScriptFrame, mdsPath[0], frame + 0x20) || !Member(LoadItemFileScriptFrame, imgPath[0], frame + 0xa0))
            return 0;
        StartReadBG();
        int readBuffer = world().readBuffer;
        LoadFileBG(frame + 0xa0, readBuffer, frame + 0x12c);
        LoadFileBG(frame + 0x20, readBuffer + (((((int(Pointer<FileSize>(frame + 0x12c)->size) >> 6) + 1) << 6) >> 4) << 4), frame + 0x12c);
        return 1;
    }

    // int _GET_OBJ_POS(RS_STACKDATA *, int): the town script's GET_OBJ_POS: an object's position.
    DC_FUNCTION(0x190f50, "_GET_OBJ_POS__FP12RS_STACKDATAi", int, _GET_OBJ_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        if (a1 < 4)
            return 0;
        get_obj_pos(objHandle, frame + 0x30);
        int n2 = n + 8;
        SetStack2(n, asFloat(Pointer<FVector>(frame + 0x30)->x));
        SetStack2(n2, asFloat(Member(FVector, y, frame + 0x34)));
        SetStack2(n2 + 8, asFloat(Member(FVector, z, frame + 0x38)));
        return 1;
    }

    // _INITIALIZE(RS_STACKDATA *, int): it calls EdInitEventParam.
    DC_FUNCTION(0x18bd70, "_INITIALIZE__FP12RS_STACKDATAi", int, _INITIALIZE, (int a0, int a1))
    {
        EdInitEventParam();
        return 1;
    }

    // _EXIT_CODE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18bda0, "_EXIT_CODE__FP12RS_STACKDATAi", int, _EXIT_CODE, (int a0, int a1))
    {
        edEventInfo().exitCode = GetStackInt(a0);
        return 1;
    }

    // _DRAW_EXCLAMATION_MARK(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18bdd0, "_DRAW_EXCLAMATION_MARK__FP12RS_STACKDATAi", int, _DRAW_EXCLAMATION_MARK, (int a0, int a1))
    {
        edEventInfo().exclamationMark = 1;
        return 1;
    }

    // _GOTO_OUTSIDE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18bf70, "_GOTO_OUTSIDE__FP12RS_STACKDATAi", int, _GOTO_OUTSIDE, (int a0, int a1))
    {
        edEventInfo().outsideNo = GetStackInt(a0);
        edEventInfo().result = 7;
        return 1;
    }

    // _FINISH(RS_STACKDATA *, int): it calls EdEventAllClear.
    DC_FUNCTION(0x18bfb0, "_FINISH__FP12RS_STACKDATAi", int, _FINISH, (int a0, int a1))
    {
        EdEventAllClear();
        return 1;
    }

    // _MAP_JUMP(RS_STACKDATA *, int): it calls GetStackInt, MapJump.
    DC_FUNCTION(0x18bfe0, "_MAP_JUMP__FP12RS_STACKDATAi", int, _MAP_JUMP, (int a0, int a1))
    {
        int n = a0 + 8;
        int n2 = GetStackInt(a0) - 1;
        int stackInt = -1;
        if (a1 >= 2)
            stackInt = GetStackInt(n);
        MapJump(n2, stackInt);
        edEventInfo().result = 8;
        return 1;
    }

    // _SET_DUNGEON_FLOOR(RS_STACKDATA *, int): it calls GetStackInt, BtSetMapJumpFloor.
    DC_FUNCTION(0x18c090, "_SET_DUNGEON_FLOOR__FP12RS_STACKDATAi", int, _SET_DUNGEON_FLOOR, (int a0, int a1))
    {
        BtSetMapJumpFloor(GetStackInt(a0));
        return 1;
    }

    // _FADEOUT_TO_EVENT(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18c0f0, "_FADEOUT_TO_EVENT__FP12RS_STACKDATAi", int, _FADEOUT_TO_EVENT, (int a0, int a1))
    {
        edEventInfo().fadeoutEvent = GetStackInt(a0);
        return 1;
    }

    // _MAP_JUMP_BGM_STOP(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18c120, "_MAP_JUMP_BGM_STOP__FP12RS_STACKDATAi", int, _MAP_JUMP_BGM_STOP, (int a0, int a1))
    {
        edEventInfo().mapJumpBgmStop = GetStackInt(a0);
        return 1;
    }

    // _MAP_JUMP_BGM_PLAY(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x18c150, "_MAP_JUMP_BGM_PLAY__FP12RS_STACKDATAi", int, _MAP_JUMP_BGM_PLAY, (int a0, int a1))
    {
        edEventInfo().mapJumpBgmPlay = GetStackInt(a0);
        return 1;
    }

    // _SET_CURRENT_DIR(RS_STACKDATA *, int): it calls GetStackString, strcpy.
    DC_FUNCTION(0x18c250, "_SET_CURRENT_DIR__FP12RS_STACKDATAi", int, _SET_CURRENT_DIR, (int a0, int a1))
    {
        if (!GetStackString(a0))
            return 0;
        at_105568(0x1d3eea0);
        return 1;
    }

    // _LOAD_IN_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, GetVillagerInfo, GetStackString,
    // EdLoadVillager, memcpy, GetPosition, GetStackFloat and others.
    DC_FUNCTION(0x18cd60, "_LOAD_IN_VILLAGER__FP12RS_STACKDATAi", int, _LOAD_IN_VILLAGER, (int a0, int a1))
    {
        Frame<0x80> frame;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        Pointer<CNPCharacter> nPC(GetNPC(stackInt));
        if (!nPC)
            return 0;
        int n2 = n + 8;
        int villagerInfo = GetVillagerInfo(GetStackInt(n));
        int n3 = n2 + 8;
        int stackString = GetStackString(n2);
        if (!stackString)
            return 0;
        nPC->textureGroup = stackInt + 54;
        EdLoadVillager(stackString, nPC, 0x1d1b360);
        if (!villagerInfo)
        {
            nPC->partsNo = -1;
            nPC->talkInfo = -1;
        }
        else
        {
            at_1033b0((((stackInt << 3) + stackInt) << 4) + 0x1d329d0, villagerInfo, 144);
            nPC->partsNo = *Pointer<uint32_t>(villagerInfo + 72);
            nPC->talkInfo = *Pointer<uint32_t>(villagerInfo + 68);
        }
        nPC->shown = 1;
        nPC->on = 1;
        nPC->homeReady = 1;
        nPC->talkVariants = 1;
        nPC->fade = Float(128.0f).bits;
        int n4 = frame + 0x60;
        *Pointer<Quad>(n4) = *Pointer<Quad>(0x269b60);
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x269b70);
        if (a1 >= 4)
        {
            GetPosition(n3, n4);
            Member(FVector, y, frame + 0x74) = GetStackFloat(n3 + 24).bits;
            Member(FVector, z, frame + 0x78) = 0;
            Pointer<FVector>(frame + 0x70)->x = 0;
            int n5 = frame + 0x70;
            GetWorldRot(n5, n5);
        }
        callAt<void>(Pointer<CCharacterVtbl>(nPC->vtable)->setPositionPtr, int(nPC.address), int(frame + 0x60));
        callAt<void>(Pointer<CCharacterVtbl>(nPC->vtable)->setRotationPtr, int(nPC.address), int(frame + 0x70));
        nPC->motionNo = 0;
        nPC->motionFlags = 0;
        nPC->motionOverride = 0xbf800000;
        return 1;
    }

    // _LOAD_OUT_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, GetVillagerInfo, GetStackString,
    // EdLoadVillager, GetPosition, GetStackFloat, GetWorldRot.
    DC_FUNCTION(0x18cf60, "_LOAD_OUT_VILLAGER__FP12RS_STACKDATAi", int, _LOAD_OUT_VILLAGER, (int a0, int a1))
    {
        Frame<0x80> frame;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        Pointer<CNPCharacter> nPC(GetNPC(stackInt));
        if (!nPC)
            return 0;
        int n2 = n + 8;
        int villagerInfo = GetVillagerInfo(GetStackInt(n));
        int n3 = n2 + 8;
        int stackString = GetStackString(n2);
        if (!stackString)
            return 0;
        nPC->textureGroup = stackInt + 54;
        EdLoadVillager(stackString, nPC, 0x1d1b360);
        nPC->partsNo = -1;
        nPC->talkInfo = -1;
        if (villagerInfo)
            *Pointer<uint32_t>(villagerInfo + 68) = -1;
        nPC->shown = 1;
        nPC->on = 1;
        nPC->homeReady = 1;
        nPC->talkVariants = 0;
        nPC->fade = Float(128.0f).bits;
        int n4 = frame + 0x60;
        *Pointer<Quad>(n4) = *Pointer<Quad>(0x269b80);
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x269b90);
        if (a1 >= 4)
        {
            GetPosition(n3, n4);
            Member(FVector, y, frame + 0x74) = GetStackFloat(n3 + 24).bits;
            Member(FVector, z, frame + 0x78) = 0;
            Pointer<FVector>(frame + 0x70)->x = 0;
            int n5 = frame + 0x70;
            GetWorldRot(n5, n5);
        }
        callAt<void>(Pointer<CCharacterVtbl>(nPC->vtable)->setPositionPtr, int(nPC.address), int(frame + 0x60));
        callAt<void>(Pointer<CCharacterVtbl>(nPC->vtable)->setRotationPtr, int(nPC.address), int(frame + 0x70));
        nPC->motionNo = 0;
        nPC->motionFlags = 0;
        nPC->motionOverride = 0xbf800000;
        return 1;
    }

    // _LOAD_VILLAGER(RS_STACKDATA *, int): it calls EdSelectVillager, EdInitVilager, EdInitVilagerPosition.
    DC_FUNCTION(0x18d120, "_LOAD_VILLAGER__FP12RS_STACKDATAi", int, _LOAD_VILLAGER, (int a0, int a1))
    {
        edVillagerBuffer().used = 0;
        EdSelectVillager(0x1d329d0, asFloat(edEventInfo().nowTime), world().editMapList);
        EdInitVilager(0x1d329d0, edEventInfo().ground, 0);
        EdInitVilagerPosition(0x1d25b90, 0x1d329d0, edEventInfo().ground, 0);
        return 1;
    }

    // _CHECK_IN_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, EdCheckVillagerIn, SetStack.
    DC_FUNCTION(0x18d1a0, "_CHECK_IN_VILLAGER__FP12RS_STACKDATAi", int, _CHECK_IN_VILLAGER, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        SetStack(a0 + 8, EdCheckVillagerIn(stackInt, edEventInfo().villagerInfo + (((stackInt << 3) + stackInt) << 4)));
        return 1;
    }

    // _APPEAR_VILLAGER_ON(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearOn.
    DC_FUNCTION(0x18d210, "_APPEAR_VILLAGER_ON__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_ON, (int a0, int a1))
    {
        EdVillagerAppearOn(GetStackInt(a0), 1);
        return 1;
    }

    // _APPEAR_VILLAGER_OFF(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearOff.
    DC_FUNCTION(0x18d250, "_APPEAR_VILLAGER_OFF__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_OFF, (int a0, int a1))
    {
        EdVillagerAppearOff(GetStackInt(a0), 1);
        return 1;
    }

    // _APPEAR_VILLAGER_OUT(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearOut.
    DC_FUNCTION(0x18d290, "_APPEAR_VILLAGER_OUT__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_OUT, (int a0, int a1))
    {
        EdVillagerAppearOut(GetStackInt(a0), 1);
        return 1;
    }

    // _APPEAR_VILLAGER_IN(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearIn.
    DC_FUNCTION(0x18d2d0, "_APPEAR_VILLAGER_IN__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_IN, (int a0, int a1))
    {
        EdVillagerAppearIn(GetStackInt(a0), 1);
        return 1;
    }

    // _APPEAR_VILLAGER_MOVE(RS_STACKDATA *, int): it calls GetStackInt, EdVillagerAppearMove.
    DC_FUNCTION(0x18d310, "_APPEAR_VILLAGER_MOVE__FP12RS_STACKDATAi", int, _APPEAR_VILLAGER_MOVE, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        EdVillagerAppearMove(stackInt, GetStackInt(a0 + 8), 1);
        return 1;
    }

    // _DELETE_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, CTextureManager::DeleteTextureBlock.
    DC_FUNCTION(0x18d370, "_DELETE_CHARA__FP12RS_STACKDATAi", int, _DELETE_CHARA, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        Pointer<CNPCharacter> nPC(GetNPC(stackInt));
        if (!nPC)
            return 0;
        int textureGroup = nPC->textureGroup;
        CTextureManager_DeleteTextureBlock(0x1c75870, textureGroup);
        callAt<void>(Pointer<CCharacterVtbl>(nPC->vtable)->initialize, int(nPC.address), textureGroup);
        int n = stackInt << 2;
        Element(EdEventInfo, npcDrawOf, uint32_t(n + 0x1d3d284)) = 0;
        Element(EdEventInfo, npcDrawShadowOf, uint32_t(n + 0x1d3d2c4)) = 0;
        return 1;
    }

    // _INIT_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetNPC.
    DC_FUNCTION(0x18d420, "_INIT_CHARA__FP12RS_STACKDATAi", int, _INIT_CHARA, (int a0, int a1))
    {
        int n = a0;
        int i = 0;
        for (;;)
        {
            if (i >= a1)
                return 1;
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            Pointer<CNPCharacter> nPC(GetNPC(GetStackInt(n2)));
            if (nPC)
                callAt<void>(Pointer<CCharacterVtbl>(nPC->vtable)->initialize, int(nPC.address));
            i++;
        }
    }

    // _CLEAR_EVENT_BUFF(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18d4f0, "_CLEAR_EVENT_BUFF__FP12RS_STACKDATAi", int, _CLEAR_EVENT_BUFF, (int a0, int a1))
    {
        int used = edVillagerBuffer().used;
        edEventBuffer().base = edVillagerBuffer().base + (used << 4);
        edEventBuffer().size = edVillagerBuffer().size - used;
        edEventBuffer().used = 0;
        return 1;
    }

    // _CLEAR_EVENT_EXBUFF(RS_STACKDATA *, int): a leaf (no calls).
    DC_FUNCTION(0x18d540, "_CLEAR_EVENT_EXBUFF__FP12RS_STACKDATAi", int, _CLEAR_EVENT_EXBUFF, (int a0, int a1))
    {
        int used = edEventBuffer().used;
        edEventExBuffer().base = edEventBuffer().base + (used << 4);
        edEventExBuffer().size = edEventBuffer().size - used;
        edEventExBuffer().used = 0;
        return 1;
    }

    // _LOAD_SCENE(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetStackString, get_pack_file, get_buffer,
    // GetStackFloat.
    DC_FUNCTION(0x18d590, "_LOAD_SCENE__FP12RS_STACKDATAi", int, _LOAD_SCENE, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> scene(GetScene(GetStackInt(a0)));
        if (!scene)
            return 0;
        int n2 = n + 8;
        int stackString = GetStackString(n);
        if (!stackString)
            return 0;
        int _pack_file = get_pack_file();
        if (!_pack_file)
            return 0;
        int _buffer = get_buffer();
        int _buffer2 = get_buffer();
        callAt<void>(Pointer<CCharacterVtbl>(scene->vtable)->loadPackData, int(scene.address), _pack_file, stackString, _buffer, _buffer2);
        scene->motionCamera = 0x1d4a170;
        if (a1 >= 3)
            scene->motionOverride = GetStackFloat(n2).bits;
        return 1;
    }

    // _SYNC_SCENE_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetStackString, GetNPC,
    // CFrame::SearchFrame, CFrame::SetReference.
    DC_FUNCTION(0x18d6a0, "_SYNC_SCENE_CHARA__FP12RS_STACKDATAi", int, _SYNC_SCENE_CHARA, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> scene(GetScene(GetStackInt(a0)));
        if (!scene)
            return 0;
        int stackString = GetStackString(n);
        int stackInt = GetStackInt(n + 8);
        int player = edEventInfo().player;
        if (stackInt >= 0)
            player = GetNPC(stackInt);
        if (!player)
            return 0;
        int rootFrame = scene->rootFrame;
        if (!rootFrame)
            return 0;
        int frame = CFrame_SearchFrame(rootFrame, stackString);
        if (!frame)
            return 0;
        int n2 = *Pointer<uint32_t>(player + 188);
        if (!n2)
            return 0;
        CFrame_SetReference(n2, frame);
        int n3 = *Pointer<uint32_t>(player + 192);
        if (n3)
            CFrame_SetReference(n3, frame);
        return 1;
    }

    // _SYNC_SCENE_CAMERA(RS_STACKDATA *, int): it calls GetStackInt, GetScene, CCameraFollow::FollowOff.
    DC_FUNCTION(0x18d7d0, "_SYNC_SCENE_CAMERA__FP12RS_STACKDATAi", int, _SYNC_SCENE_CAMERA, (int a0, int a1))
    {
        Pointer<CCharacter> scene(GetScene(GetStackInt(a0)));
        if (!scene)
            return 0;
        int camera = edEventInfo().camera;
        if (camera)
        {
            CCameraFollow_FollowOff(camera);
            scene->motionCamera = edEventInfo().camera;
        }
        return 1;
    }

    // _RELEASE_SCENE_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetNPC, CFrame::DeleteReference.
    DC_FUNCTION(0x18d850, "_RELEASE_SCENE_CHARA__FP12RS_STACKDATAi", int, _RELEASE_SCENE_CHARA, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        int player = edEventInfo().player;
        if (stackInt >= 0)
            player = GetNPC(stackInt);
        if (!player)
            return 0;
        int n = *Pointer<uint32_t>(player + 188);
        if (n)
            CFrame_DeleteReference(n);
        int n2 = *Pointer<uint32_t>(player + 192);
        if (n2)
            CFrame_DeleteReference(n2);
        return 1;
    }

    // _RELEASE_SCENE_CAMERA(RS_STACKDATA *, int): it calls GetStackInt, GetScene.
    DC_FUNCTION(0x18d8e0, "_RELEASE_SCENE_CAMERA__FP12RS_STACKDATAi", int, _RELEASE_SCENE_CAMERA, (int a0, int a1))
    {
        Pointer<CCharacter> scene(GetScene(GetStackInt(a0)));
        if (!scene)
            return 0;
        scene->motionCamera = 0x1d4a170;
        return 1;
    }

    // _SET_SCENE_POS(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetPosition.
    DC_FUNCTION(0x18d930, "_SET_SCENE_POS__FP12RS_STACKDATAi", int, _SET_SCENE_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = a0 + 8;
        Pointer<CCharacter> scene(GetScene(GetStackInt(a0)));
        if (!scene)
            return 0;
        GetPosition(n, frame + 0x30);
        callAt<void>(Pointer<CCharacterVtbl>(scene->vtable)->setPositionPtr, int(scene.address), int(frame + 0x30));
        return 1;
    }

    // _SET_SCENE_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetScene, GetRotation.
    DC_FUNCTION(0x18d9c0, "_SET_SCENE_ROT__FP12RS_STACKDATAi", int, _SET_SCENE_ROT, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = a0 + 8;
        Pointer<CCharacter> scene(GetScene(GetStackInt(a0)));
        if (!scene)
            return 0;
        GetRotation(n, frame + 0x30);
        callAt<void>(Pointer<CCharacterVtbl>(scene->vtable)->setRotationPtr, int(scene.address), int(frame + 0x30));
        return 1;
    }

    // _LOAD_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetReadBGFile, get_buffer, CDataAlloc2_1_::Alloc, memcpy,
    // CTextureManager::DeleteTextureBlock, CTextureManager::LoadTextureBlockEX, LoadMDSFile.
    DC_FUNCTION(0x18db10, "_LOAD_ITEM__FP12RS_STACKDATAi", int, _LOAD_ITEM, (int a0, int a1))
    {
        Frame<0x70> frame;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt > 0)
            return 0;
        Pointer<ReadBGRequest> readBGFile(GetReadBGFile(0));
        if (!readBGFile)
            return 0;
        int size = readBGFile->size;
        int data = readBGFile->data;
        int n1_Alloc = CDataAlloc2_1_Alloc(get_buffer(), (size >> 4) + 1);
        at_1033b0(n1_Alloc, data, size);
        Member(TextureFileEntry, slot, frame + 0x54) = 40;
        Member(TextureFileEntry, value, frame + 0x58) = 0;
        Pointer<TextureFileEntry>(frame + 0x50)->name = n1_Alloc;
        Pointer<TextureFileEntry>(frame + 0x5c)->name = 0;
        CTextureManager_DeleteTextureBlock(0x1c75870, 40);
        CTextureManager_LoadTextureBlockEX(0x1c75870, 40, frame + 0x50);
        Pointer<ReadBGRequest> readBGFile2(GetReadBGFile(1));
        if (!readBGFile2)
            return 0;
        int _buffer = get_buffer();
        int loadMDSFile2 = LoadMDSFile2(readBGFile2->data, _buffer, 0, 0, 0);
        int n = (stackInt << 2) + 0x1d3d42c;
        Element(EdEventInfo, itemFrames, uint32_t(n)) = loadMDSFile2;
        if (!Element(EdEventInfo, itemFrames, uint32_t(n)))
            return 0;
        return 1;
    }

    // _SYNC_CHARA_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackString, CFrame::SearchFrame,
    // GetItemFrame, CFrame::SetReference.
    DC_FUNCTION(0x18dc80, "_SYNC_CHARA_ITEM__FP12RS_STACKDATAi", int, _SYNC_CHARA_ITEM, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> chara(GetChara(GetStackInt(a0)));
        int n2 = n + 8;
        int stackString = GetStackString(n);
        int frame = 0;
        if (stackString && *Pointer<uint8_t>(stackString))
            frame = CFrame_SearchFrame(chara->rootFrame, stackString);
        if (!frame)
            frame = chara->rootFrame;
        int itemFrame = GetItemFrame(GetStackInt(n2));
        if (!itemFrame)
            return 0;
        CFrame_SetReference(itemFrame, frame);
        return 1;
    }

    // _RELEASE_CHARA_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetItemFrame, CFrame::DeleteReference.
    DC_FUNCTION(0x18dd60, "_RELEASE_CHARA_ITEM__FP12RS_STACKDATAi", int, _RELEASE_CHARA_ITEM, (int a0, int a1))
    {
        int itemFrame = GetItemFrame(GetStackInt(a0));
        if (!itemFrame)
            return 1;
        CFrame_DeleteReference(itemFrame);
        return 1;
    }

    // _DELETE_ITEM(RS_STACKDATA *, int): it calls GetStackInt, DeleteItemFrame, CTextureManager::DeleteTextureBlock.
    DC_FUNCTION(0x18ddb0, "_DELETE_ITEM__FP12RS_STACKDATAi", int, _DELETE_ITEM, (int a0, int a1))
    {
        DeleteItemFrame(GetStackInt(a0));
        CTextureManager_DeleteTextureBlock(0x1c75870, 40);
        return 1;
    }

    // _SYNC_CHARA_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackString, CFrame::SearchFrame,
    // CFrame::SetReference.
    DC_FUNCTION(0x18de00, "_SYNC_CHARA_CHARA__FP12RS_STACKDATAi", int, _SYNC_CHARA_CHARA, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CCharacter> chara(GetChara(GetStackInt(a0)));
        if (!chara)
            return 0;
        int n2 = n + 8;
        int stackString = GetStackString(n);
        if (!stackString)
            return 0;
        int frame;
        if (*Pointer<uint8_t>(stackString))
            frame = CFrame_SearchFrame(chara->rootFrame, stackString);
        else
            frame = chara->rootFrame;
        int n3 = frame;
        if (!n3)
            return 0;
        Pointer<CCharacter> chara2(GetChara(GetStackInt(n2)));
        if (!chara2)
            return 0;
        int rootFrame = chara2->rootFrame;
        if (!rootFrame)
            return 0;
        CFrame_SetReference(rootFrame, n3);
        int partFrame = chara2->partFrame;
        if (partFrame)
            CFrame_SetReference(partFrame, n3);
        return 1;
    }

    // _RELEASE_CHARA_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetChara, CFrame::DeleteReference.
    DC_FUNCTION(0x18df30, "_RELEASE_CHARA_CHARA__FP12RS_STACKDATAi", int, _RELEASE_CHARA_CHARA, (int a0, int a1))
    {
        Pointer<CCharacter> chara(GetChara(GetStackInt(a0)));
        if (!chara)
            return 0;
        int rootFrame = chara->rootFrame;
        if (rootFrame)
            CFrame_DeleteReference(rootFrame);
        int partFrame = chara->partFrame;
        if (partFrame)
            CFrame_DeleteReference(partFrame);
        return 1;
    }

    // _GET_CHARA_POS(RS_STACKDATA *, int): it calls SetPosition.
    DC_FUNCTION(0x18dfb0, "_GET_CHARA_POS__FP12RS_STACKDATAi", int, _GET_CHARA_POS, (int a0, int a1))
    {
        Frame<0x30> frame;
        if (a1 < 3)
            return 0;
        Pointer<CCharacter> player(edEventInfo().player);
        callAt<void>(Pointer<CCharacterVtbl>(player->vtable)->getPositionPtr, int(player.address), int(frame + 0x20));
        SetPosition(a0, frame + 0x20);
        return 1;
    }

    // _GET_CHARA_TALK_POS(RS_STACKDATA *, int): it calls GetScrPosFromChar, SetStack.
    DC_FUNCTION(0x18e020, "_GET_CHARA_TALK_POS__FP12RS_STACKDATAi", int, _GET_CHARA_TALK_POS, (int a0, int a1))
    {
        Frame<0x30> frame;
        if (a1 < 2)
            return 0;
        GetScrPosFromChar(edEventInfo().player, frame + 0x28);
        SetStack(a0, Member(GetCharaTalkPosScriptFrame, screenPos.x, frame + 0x28));
        SetStack(a0 + 8, Member(GetCharaTalkPosScriptFrame, screenPos.y, frame + 0x2c));
        return 1;
    }

    // _SET_CHARA_POS(RS_STACKDATA *, int): it calls GetPosition.
    DC_FUNCTION(0x18e0a0, "_SET_CHARA_POS__FP12RS_STACKDATAi", int, _SET_CHARA_POS, (int a0, int a1))
    {
        Frame<0x20> frame;
        GetPosition(a0, frame + 0x10);
        Pointer<CCharacter> player(edEventInfo().player);
        callAt<void>(Pointer<CCharacterVtbl>(player->vtable)->setPositionPtr, int(player.address), int(frame + 0x10));
        return 1;
    }

    // _SET_CHARA_ROT(RS_STACKDATA *, int): it calls GetRotation, GetStackFloat, GetWorldRot.
    DC_FUNCTION(0x18e0f0, "_SET_CHARA_ROT__FP12RS_STACKDATAi", int, _SET_CHARA_ROT, (int a0, int a1))
    {
        Frame<0x40> frame;
        int i = a0;
        if (a1 == 3)
        {
            GetRotation(a0, frame + 0x30);
            i += 24;
        }
        if (a1 == 1)
        {
            Member(FVector, z, frame + 0x38) = 0;
            Pointer<FVector>(frame + 0x30)->x = 0;
            Member(FVector, y, frame + 0x34) = GetStackFloat(i).bits;
            int n = frame + 0x30;
            GetWorldRot(n, n);
        }
        Pointer<CCharacter> player(edEventInfo().player);
        callAt<void>(Pointer<CCharacterVtbl>(player->vtable)->setRotationPtr, int(player.address), int(frame + 0x30));
        return 1;
    }

    // _GET_CHARA_ROT(RS_STACKDATA *, int): it calls SetRotation.
    DC_FUNCTION(0x18e190, "_GET_CHARA_ROT__FP12RS_STACKDATAi", int, _GET_CHARA_ROT, (int a0, int a1))
    {
        Frame<0x30> frame;
        if (a1 < 3)
            return 0;
        Pointer<CCharacter> player(edEventInfo().player);
        callAt<void>(Pointer<CCharacterVtbl>(player->vtable)->getRotationPtr, int(player.address), int(frame + 0x20));
        SetRotation(a0, frame + 0x20);
        return 1;
    }

    // _TURN_CHARA(RS_STACKDATA *, int): it calls GetPosition, GetStackFloat, turn_chara.
    DC_FUNCTION(0x18e200, "_TURN_CHARA__FP12RS_STACKDATAi", int, _TURN_CHARA, (int a0, int a1))
    {
        Frame<0x30> frame;
        GetPosition(a0, frame + 0x20);
        Float stackFloat = GetStackFloat(a0 + 24);
        turn_chara(edEventInfo().player, frame + 0x20, stackFloat);
        return 1;
    }

    // _GET_NPC_TALK_POS(RS_STACKDATA *, int): it calls GetStackInt, _GET_CHARA_TALK_POS, GetScrPosFromChar, SetStack.
    DC_FUNCTION(0x18e260, "_GET_NPC_TALK_POS__FP12RS_STACKDATAi", int, _GET_NPC_TALK_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        if (a1 < 2)
            return 0;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt == -1)
            return _GET_CHARA_TALK_POS(n, a1 - 1);
        if (stackInt < 0 || stackInt >= int(edEventInfo().villagerCount))
            return 0;
        int n2 = (stackInt << 5) + stackInt;
        GetScrPosFromChar(edEventInfo().villagers + ((n2 + (n2 << 2)) << 5), frame + 0x38);
        SetStack(n, Member(GetNpcTalkPosScriptFrame, screenPos.x, frame + 0x38));
        SetStack(n + 8, Member(GetNpcTalkPosScriptFrame, screenPos.y, frame + 0x3c));
        return 1;
    }

    // _GET_NPC_POS(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack, SetPosition.
    DC_FUNCTION(0x18e350, "_GET_NPC_POS__FP12RS_STACKDATAi", int, _GET_NPC_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        if (a1 < 4)
            return 0;
        int n = a0 + 8;
        Pointer<CCharacter> chara(GetChara(GetStackInt(a0)));
        if (!chara)
            return 0;
        callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->getPositionPtr, int(chara.address), int(frame + 0x30));
        Pointer<CFrame> rootFrame(chara->rootFrame);
        if (!rootFrame || !rootFrame->parent)
        {
            SetPosition(n, frame + 0x30);
            return 1;
        }
        int n2 = n + 8;
        SetStack2(n, asFloat(Pointer<FVector>(frame + 0x30)->x));
        SetStack2(n2, asFloat(Member(FVector, y, frame + 0x34)));
        SetStack2(n2 + 8, asFloat(Member(FVector, z, frame + 0x38)));
        return 1;
    }

    // _SET_NPC_POS(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat, GetPosition.
    DC_FUNCTION(0x18e450, "_SET_NPC_POS__FP12RS_STACKDATAi", int, _SET_NPC_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = a0 + 8;
        Pointer<CCharacter> chara(GetChara(GetStackInt(a0)));
        if (!chara)
            return 0;
        Pointer<CFrame> rootFrame(chara->rootFrame);
        if (!rootFrame || !rootFrame->parent)
        {
            GetPosition(n, frame + 0x30);
            callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->setPositionPtr, int(chara.address), int(frame + 0x30));
            return 1;
        }
        int n2 = n + 8;
        Pointer<FVector>(frame + 0x30)->x = GetStackFloat(n).bits;
        Member(FVector, y, frame + 0x34) = GetStackFloat(n2).bits;
        Member(FVector, z, frame + 0x38) = GetStackFloat(n2 + 8).bits;
        Member(FVector, w, frame + 0x3c) = Float(1.0f).bits;
        callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->setPositionPtr, int(chara.address), int(frame + 0x30));
        return 1;
    }

    // _SET_NPC_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat, GetRotation, GetWorldRot.
    DC_FUNCTION(0x18e550, "_SET_NPC_ROT__FP12RS_STACKDATAi", int, _SET_NPC_ROT, (int a0, int a1))
    {
        Frame<0x60> frame;
        int i = a0 + 8;
        Pointer<CCharacter> chara(GetChara(GetStackInt(a0)));
        if (!chara)
            return 0;
        int parent = 0;
        Pointer<CFrame> rootFrame(chara->rootFrame);
        if (rootFrame)
            parent = rootFrame->parent;
        if (a1 == 4)
        {
            if (parent)
            {
                int n = i;
                int n2 = n + 8;
                Pointer<FVector>(frame + 0x50)->x = GetStackFloat(n).bits;
                int n3 = n2 + 8;
                Member(FVector, y, frame + 0x54) = GetStackFloat(n2).bits;
                i = n3 + 8;
                Member(FVector, z, frame + 0x58) = GetStackFloat(n3).bits;
            }
            else
            {
                GetRotation(i, frame + 0x50);
                i += 24;
            }
        }
        if (a1 == 2)
        {
            Member(FVector, z, frame + 0x58) = 0;
            Pointer<FVector>(frame + 0x50)->x = 0;
            Member(FVector, y, frame + 0x54) = GetStackFloat(i).bits;
            if (!parent)
            {
                int n4 = frame + 0x50;
                GetWorldRot(n4, n4);
            }
        }
        callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->setRotationPtr, int(chara.address), int(frame + 0x50));
        return 1;
    }

    // _GET_NPC_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack, SetRotation.
    DC_FUNCTION(0x18e6a0, "_GET_NPC_ROT__FP12RS_STACKDATAi", int, _GET_NPC_ROT, (int a0, int a1))
    {
        Frame<0x40> frame;
        if (a1 < 4)
            return 0;
        int n = a0 + 8;
        Pointer<CCharacter> chara(GetChara(GetStackInt(a0)));
        if (!chara)
            return 0;
        callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->getRotationPtr, int(chara.address), int(frame + 0x30));
        Pointer<CFrame> rootFrame(chara->rootFrame);
        if (!rootFrame || !rootFrame->parent)
        {
            SetRotation(n, frame + 0x30);
            return 1;
        }
        int n2 = n + 8;
        SetStack2(n, asFloat(Pointer<FVector>(frame + 0x30)->x));
        SetStack2(n2, asFloat(Member(FVector, y, frame + 0x34)));
        SetStack2(n2 + 8, asFloat(Member(FVector, z, frame + 0x38)));
        return 1;
    }

    // _SET_NPC_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackFloat.
    DC_FUNCTION(0x18e7a0, "_SET_NPC_SCALE__FP12RS_STACKDATAi", int, _SET_NPC_SCALE, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<CNPCharacter> chara(GetChara(GetStackInt(a0)));
        if (!chara)
            return 0;
        int n2 = n + 8;
        Float stackFloat = GetStackFloat(n);
        if (a1 == 2)
            callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->setScaleXyz, int(chara.address), Float(stackFloat), Float(stackFloat), Float(stackFloat));
        else
        {
            Float stackFloat2 = GetStackFloat(n2);
            Float stackFloat3 = GetStackFloat(n2 + 8);
            callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->setScaleXyz, int(chara.address), Float(stackFloat), Float(stackFloat2), Float(stackFloat3));
        }
        return 1;
    }

    // _GET_NPC_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetChara, SetStack.
    DC_FUNCTION(0x18e880, "_GET_NPC_SCALE__FP12RS_STACKDATAi", int, _GET_NPC_SCALE, (int a0, int a1))
    {
        Frame<0x30> frame;
        int n = a0 + 8;
        Pointer<CCharacter> chara(GetChara(GetStackInt(a0)));
        if (!chara)
            return 0;
        callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->getScale, int(chara.address), int(frame + 0x20));
        int n2 = n + 8;
        SetStack2(n, asFloat(Pointer<FVector>(frame + 0x20)->x));
        SetStack2(n2, asFloat(Member(FVector, y, frame + 0x24)));
        SetStack2(n2 + 8, asFloat(Member(FVector, z, frame + 0x28)));
        return 1;
    }

    // _NPC_POS_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetChara.
    DC_FUNCTION(0x18e920, "_NPC_POS_INIT__FP12RS_STACKDATAi", int, _NPC_POS_INIT, (int a0, int a1))
    {
        Frame<0x60> frame;
        int n = a0;
        *Pointer<Quad>(frame + 0x50) = *Pointer<Quad>(0x269ba0);
        int i = 0;
        for (;;)
        {
            if (i >= a1)
                return 1;
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            Pointer<CCharacter> chara(GetChara(GetStackInt(n2)));
            if (chara)
            {
                callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->setPositionPtr, int(chara.address), int(frame + 0x50));
                callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->setRotationPtr, int(chara.address), int(frame + 0x50));
            }
            i++;
        }
    }

    // _CHECK_MES_COMPLETE(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::State, SetStack.
    DC_FUNCTION(0x1900c0, "_CHECK_MES_COMPLETE__FP12RS_STACKDATAi", int, _CHECK_MES_COMPLETE, (int a0, int a1))
    {
        if (a1 < 2)
            return 0;
        int n = a0 + 8;
        int mes = GetMes(GetStackInt(a0));
        if (!mes)
            return 0;
        SetStack(n, uint32_t(ClsMes_State(mes) ^ 3) < 1);
        return 1;
    }

    // _CHECK_MES_WAIT(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::State, SetStack.
    DC_FUNCTION(0x190150, "_CHECK_MES_WAIT__FP12RS_STACKDATAi", int, _CHECK_MES_WAIT, (int a0, int a1))
    {
        if (a1 < 2)
            return 0;
        int n = a0 + 8;
        int mes = GetMes(GetStackInt(a0));
        if (!mes)
            return 0;
        SetStack(n, uint32_t(ClsMes_State(mes) ^ 5) < 1);
        return 1;
    }

    // _CHECK_MES(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::State, SetStack.
    DC_FUNCTION(0x1901e0, "_CHECK_MES__FP12RS_STACKDATAi", int, _CHECK_MES, (int a0, int a1))
    {
        if (a1 < 2)
            return 0;
        int n = a0 + 8;
        int mes = GetMes(GetStackInt(a0));
        if (!mes)
            return 0;
        SetStack(n, uint32_t(ClsMes_State(mes)) < 1);
        return 1;
    }

    // _SET_MES_FUKIDASHI(RS_STACKDATA *, int): it calls GetStackInt, GetMes, ClsMes::SetMesFukidashi.
    DC_FUNCTION(0x190270, "_SET_MES_FUKIDASHI__FP12RS_STACKDATAi", int, _SET_MES_FUKIDASHI, (int a0, int a1))
    {
        int n = a0 + 8;
        int mes = GetMes(GetStackInt(a0));
        if (!mes)
            return 0;
        ClsMes_SetMesFukidashi(mes, GetStackInt(n));
        return 1;
    }

    // _ITEM_GET_MES(RS_STACKDATA *, int): it calls GetStackInt, GetAddAttachItem, ItemGetMes.
    DC_FUNCTION(0x1902f0, "_ITEM_GET_MES__FP12RS_STACKDATAi", int, _ITEM_GET_MES, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int stackInt2 = -1;
        if (GetAddAttachItem(stackInt))
            stackInt2 = 3;
        if (a1 == 2)
            stackInt2 = GetStackInt(n);
        ItemGetMes(stackInt, stackInt2, 40, 1);
        return 1;
    }

    // _INIT_SYS_MES(RS_STACKDATA *, int): it calls ClearSystemMes.
    DC_FUNCTION(0x190390, "_INIT_SYS_MES__FP12RS_STACKDATAi", int, _INIT_SYS_MES, (int a0, int a1))
    {
        ClearSystemMes();
        return 1;
    }

    // _SKILL_GET_MES(RS_STACKDATA *, int): it calls GetStackInt, TecGetMes.
    DC_FUNCTION(0x1903c0, "_SKILL_GET_MES__FP12RS_STACKDATAi", int, _SKILL_GET_MES, (int a0, int a1))
    {
        TecGetMes(GetStackInt(a0), 40);
        return 1;
    }

    // _ADD_MAXITEM_MES(RS_STACKDATA *, int): it calls GetStackInt, EdAddMaxItem, MaxUpMes.
    DC_FUNCTION(0x190400, "_ADD_MAXITEM_MES__FP12RS_STACKDATAi", int, _ADD_MAXITEM_MES, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        if (stackInt < 0)
            stackInt = EdAddMaxItem(0);
        MaxUpMes(stackInt, 40);
        return 1;
    }

    // _CHECK_COMPLETE_PARTS(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::CheckComplete, SetStack.
    DC_FUNCTION(0x190450, "_CHECK_COMPLETE_PARTS__FP12RS_STACKDATAi", int, _CHECK_COMPLETE_PARTS, (int a0, int a1))
    {
        if (a1 < 2)
            return 0;
        SetStack(a0 + 8, CEditPartsInfo_CheckComplete(0x1d19bf0, GetStackInt(a0)));
        return 1;
    }

    // _GET_EDIT_PARTS_POS(RS_STACKDATA *, int): it calls GetStackInt, CEditGround::GetPartsObject,
    // CMapParts::GetPosition, SetStack.
    DC_FUNCTION(0x1904c0, "_GET_EDIT_PARTS_POS__FP12RS_STACKDATAi", int, _GET_EDIT_PARTS_POS, (int a0, int a1))
    {
        Frame<0x60> frame;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        Pointer<CMapParts> partsObject(CEditGround_GetPartsObject(edEventInfo().ground, stackInt));
        if (!partsObject)
            return 0;
        if (a1 < 4)
            return 0;
        CMapParts_GetPosition(partsObject, frame + 0x40);
        callAt<void>(Pointer<CObjectFrameVtbl>(partsObject->vtable)->getRotationPtr, int(partsObject.address), int(frame + 0x50));
        int n2 = n + 8;
        SetStack2(n, asFloat(Pointer<FVector>(frame + 0x40)->x));
        int n3 = n2 + 8;
        SetStack2(n2, asFloat(Member(FVector, y, frame + 0x44)));
        int n4 = n3 + 8;
        SetStack2(n3, asFloat(Member(FVector, z, frame + 0x48)));
        if (a1 == 7)
        {
            int n5 = n4 + 8;
            SetStack2(n4, asFloat(Pointer<FVector>(frame + 0x50)->x));
            SetStack2(n5, asFloat(Member(FVector, y, frame + 0x54)));
            SetStack2(n5 + 8, asFloat(Member(FVector, z, frame + 0x58)));
        }
        return 1;
    }

    // _GET_NOW_TIME(RS_STACKDATA *, int): it calls EdGetTime, SetStack.
    DC_FUNCTION(0x1905f0, "_GET_NOW_TIME__FP12RS_STACKDATAi", int, _GET_NOW_TIME, (int a0, int a1))
    {
        SetStack(a0, EdGetTime(asFloat(edEventInfo().nowTime)));
        return 1;
    }

    // _SET_CLOCK(RS_STACKDATA *, int): it calls GetStackFloat, EdSetClock.
    DC_FUNCTION(0x190640, "_SET_CLOCK__FP12RS_STACKDATAi", int, _SET_CLOCK, (int a0, int a1))
    {
        EdSetClock(GetStackFloat(a0));
        return 1;
    }

    // _GET_CLOCK(RS_STACKDATA *, int): it calls EdGetClock, SetStack.
    DC_FUNCTION(0x190670, "_GET_CLOCK__FP12RS_STACKDATAi", int, _GET_CLOCK, (int a0, int a1))
    {
        SetStack2(a0, EdGetClock());
        return 1;
    }

    // _SGET_CMP_EVENT(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::GetCompEvent, SetStack.
    DC_FUNCTION(0x1906b0, "_SGET_CMP_EVENT__FP12RS_STACKDATAi", int, _SGET_CMP_EVENT, (int a0, int a1))
    {
        SetStack(a0 + 8, CEditPartsInfo_GetCompEvent(0x1d19bf0, GetStackInt(a0)));
        return 1;
    }

    // _SSET_CMP_EVENT(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::SetCompEvent.
    DC_FUNCTION(0x190710, "_SSET_CMP_EVENT__FP12RS_STACKDATAi", int, _SSET_CMP_EVENT, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        CEditPartsInfo_SetCompEvent(0x1d19bf0, stackInt, GetStackInt(a0 + 8));
        return 1;
    }

    // _SCHECK_REQUEST(RS_STACKDATA *, int): it calls GetStackInt, CEditPartsInfo::GetRequest, SetStack.
    DC_FUNCTION(0x190770, "_SCHECK_REQUEST__FP12RS_STACKDATAi", int, _SCHECK_REQUEST, (int a0, int a1))
    {
        SetStack(a0 + 8, CEditPartsInfo_GetRequest(0x1d19bf0, GetStackInt(a0)));
        return 1;
    }

    // _CHECK_VILLAGER(RS_STACKDATA *, int): it calls GetStackInt, EdCheckVillager, SetStack.
    DC_FUNCTION(0x190800, "_CHECK_VILLAGER__FP12RS_STACKDATAi", int, _CHECK_VILLAGER, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        SetStack(a0 + 8, EdCheckVillager(stackInt, edEventInfo().villagerInfo + (((stackInt << 3) + stackInt) << 4), edEventInfo().ground));
        return 1;
    }

    // _DELETE_ROBO_PARTS(RS_STACKDATA *, int): it calls EdDeleteE05RoboParts.
    DC_FUNCTION(0x190870, "_DELETE_ROBO_PARTS__FP12RS_STACKDATAi", int, _DELETE_ROBO_PARTS, (int a0, int a1))
    {
        EdDeleteE05RoboParts();
        return 1;
    }

    // _HOBJ_FIXPARTS(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, SetObjHandle.
    DC_FUNCTION(0x1908a0, "_HOBJ_FIXPARTS__FP12RS_STACKDATAi", int, _HOBJ_FIXPARTS, (int a0, int a1))
    {
        if (!edEventInfo().fixParts)
            return 1;
        if (int(edEventInfo().fixPartsCount) <= 0)
            return 1;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        if (stackInt2 < 0 || stackInt2 >= int(edEventInfo().fixPartsCount))
            return 0;
        int stackString = GetStackString(n2);
        int n3 = (stackInt2 << 3) - stackInt2;
        int setObjHandle2 = SetObjHandle2(stackInt, edEventInfo().fixParts + (((n3 << 2) - n3) << 5), stackString);
        int n4 = 1;
        if (!setObjHandle2)
            n4 = 0;
        return n4;
    }

    // _HOBJ_EDITPARTS(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, SetObjHandle.
    DC_FUNCTION(0x1909a0, "_HOBJ_EDITPARTS__FP12RS_STACKDATAi", int, _HOBJ_EDITPARTS, (int a0, int a1))
    {
        if (!edEventInfo().editParts)
            return 1;
        if (int(edEventInfo().editPartsCount) <= 0)
            return 1;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        if (stackInt2 < 0 || stackInt2 >= int(edEventInfo().editPartsCount))
            return 0;
        int stackString = GetStackString(n2);
        int n3 = (stackInt2 << 3) - stackInt2;
        int setObjHandle2 = SetObjHandle2(stackInt, edEventInfo().editParts + (((n3 << 2) - n3) << 5), stackString);
        int n4 = 1;
        if (!setObjHandle2)
            n4 = 0;
        return n4;
    }

    // _HOBJ_INTERIORPARTS(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, SetObjHandle.
    DC_FUNCTION(0x190aa0, "_HOBJ_INTERIORPARTS__FP12RS_STACKDATAi", int, _HOBJ_INTERIORPARTS, (int a0, int a1))
    {
        if (!edEventInfo().interiorParts)
            return 1;
        if (int(edEventInfo().interiorPartsCount) <= 0)
            return 1;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        if (stackInt2 < 0 || stackInt2 >= int(edEventInfo().interiorPartsCount))
            return 0;
        int stackString = GetStackString(n2);
        int n3 = (stackInt2 << 3) - stackInt2;
        int setObjHandle2 = SetObjHandle2(stackInt, edEventInfo().interiorParts + (((n3 << 2) - n3) << 5), stackString);
        int n4 = 1;
        if (!setObjHandle2)
            n4 = 0;
        return n4;
    }

    // _HOBJ_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetChara, GetStackString, SetObjHandle.
    DC_FUNCTION(0x190ba0, "_HOBJ_CHARA__FP12RS_STACKDATAi", int, _HOBJ_CHARA, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int chara = GetChara(GetStackInt(n));
        if (!chara)
            return 0;
        int setObjHandle3 = SetObjHandle3(stackInt, chara, GetStackString(n2));
        int n3 = 1;
        if (!setObjHandle3)
            n3 = 0;
        return n3;
    }

    // _HOBJ_BT_HOBJ(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, memset, GetObjHDL.
    DC_FUNCTION(0x190c40, "_HOBJ_BT_HOBJ__FP12RS_STACKDATAi", int, _HOBJ_BT_HOBJ, (int a0, int a1))
    {
        int n = a1;
        int n2 = a0 + 8;
        Pointer<ObjectHandle> objHandle(GetObjHandle(GetStackInt(a0)));
        if (!objHandle)
            return 0;
        at_103568(objHandle.address, 0, 56);
        if (n >= 13)
            n = 12;
        int i = 0;
        for (;;)
        {
            if (i >= n - 1)
                return 1;
            loopTurned();
            int n3 = n2;
            n2 = n3 + 8;
            Pointer<BtObjHandle> objHDL(GetObjHDL(GetStackInt(n3)));
            if (!objHDL)
                return 0;
            if (objHDL->kind == 1)
            {
                if (n >= 3)
                    return 0;
                objHandle->character = objHDL->npc;
            }
            if (!objHDL->kind)
                objHandle->frames[i] = objHDL->frame;
            i++;
        }
    }

    // _HOBJ_ITEM(RS_STACKDATA *, int): it calls GetStackInt, GetItemFrame, SetObjHandle.
    DC_FUNCTION(0x190d70, "_HOBJ_ITEM__FP12RS_STACKDATAi", int, _HOBJ_ITEM, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        int itemFrame = GetItemFrame(GetStackInt(a0 + 8));
        if (!itemFrame)
            return 0;
        int setObjHandle = SetObjHandle(stackInt, itemFrame);
        int n = 1;
        if (!setObjHandle)
            n = 0;
        return n;
    }

    // _OBJ_DRAW(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, obj_draw.
    DC_FUNCTION(0x190df0, "_OBJ_DRAW__FP12RS_STACKDATAi", int, _OBJ_DRAW, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int i = 0;
        for (;;)
        {
            if (i >= a1 - 1)
                return 1;
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            int objHandle = GetObjHandle(GetStackInt(n2));
            if (objHandle)
                obj_draw(objHandle, stackInt);
            i++;
        }
    }

    // _SET_OBJ_POS(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, GetStackFloat, set_obj_pos.
    DC_FUNCTION(0x190ea0, "_SET_OBJ_POS__FP12RS_STACKDATAi", int, _SET_OBJ_POS, (int a0, int a1))
    {
        Frame<0x30> frame;
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        int n2 = n + 8;
        Pointer<FVector>(frame + 0x20)->x = GetStackFloat(n).bits;
        Member(FVector, y, frame + 0x24) = GetStackFloat(n2).bits;
        Member(FVector, z, frame + 0x28) = GetStackFloat(n2 + 8).bits;
        Member(FVector, w, frame + 0x2c) = Float(1.0f).bits;
        set_obj_pos(objHandle, frame + 0x20);
        return 1;
    }

    // _SET_OBJ_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, GetStackFloat, AngleLimit, set_obj_rot.
    DC_FUNCTION(0x191010, "_SET_OBJ_ROT__FP12RS_STACKDATAi", int, _SET_OBJ_ROT, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        int n2 = n + 8;
        Pointer<FVector>(frame + 0x30)->x = AngleLimit(GetStackFloat(n)).bits;
        Member(FVector, y, frame + 0x34) = AngleLimit(GetStackFloat(n2)).bits;
        Member(FVector, z, frame + 0x38) = AngleLimit(GetStackFloat(n2 + 8)).bits;
        Member(FVector, w, frame + 0x3c) = 0;
        set_obj_rot(objHandle, frame + 0x30);
        return 1;
    }

    // _GET_OBJ_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, get_obj_rot, SetStack.
    DC_FUNCTION(0x1910e0, "_GET_OBJ_ROT__FP12RS_STACKDATAi", int, _GET_OBJ_ROT, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        if (a1 < 4)
            return 0;
        get_obj_rot(objHandle, frame + 0x30);
        int n2 = n + 8;
        SetStack2(n, asFloat(Pointer<FVector>(frame + 0x30)->x));
        SetStack2(n2, asFloat(Member(FVector, y, frame + 0x34)));
        SetStack2(n2 + 8, asFloat(Member(FVector, z, frame + 0x38)));
        return 1;
    }

    // _SET_OBJ_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, GetStackFloat, set_obj_scale.
    DC_FUNCTION(0x1911a0, "_SET_OBJ_SCALE__FP12RS_STACKDATAi", int, _SET_OBJ_SCALE, (int a0, int a1))
    {
        Frame<0x30> frame;
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        int n2 = n + 8;
        Pointer<FVector>(frame + 0x20)->x = GetStackFloat(n).bits;
        Member(FVector, y, frame + 0x24) = GetStackFloat(n2).bits;
        Member(FVector, z, frame + 0x28) = GetStackFloat(n2 + 8).bits;
        Member(FVector, w, frame + 0x2c) = 0;
        set_obj_scale(objHandle, frame + 0x20);
        return 1;
    }

    // _GET_OBJ_SCALE(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, get_obj_scale, SetStack.
    DC_FUNCTION(0x191240, "_GET_OBJ_SCALE__FP12RS_STACKDATAi", int, _GET_OBJ_SCALE, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        if (a1 < 4)
            return 0;
        get_obj_scale(objHandle, frame + 0x30);
        int n2 = n + 8;
        SetStack2(n, asFloat(Pointer<FVector>(frame + 0x30)->x));
        SetStack2(n2, asFloat(Member(FVector, y, frame + 0x34)));
        SetStack2(n2 + 8, asFloat(Member(FVector, z, frame + 0x38)));
        return 1;
    }

    // _SYNC_OBJ_OBJ(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, sync_obj_obj.
    DC_FUNCTION(0x191300, "_SYNC_OBJ_OBJ__FP12RS_STACKDATAi", int, _SYNC_OBJ_OBJ, (int a0, int a1))
    {
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        int objHandle2 = GetObjHandle(GetStackInt(n));
        if (!objHandle2)
            return 0;
        sync_obj_obj(objHandle, objHandle2);
        return 1;
    }

    // _RELEASE_OBJ_OBJ(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, release_obj_obj.
    DC_FUNCTION(0x1913a0, "_RELEASE_OBJ_OBJ__FP12RS_STACKDATAi", int, _RELEASE_OBJ_OBJ, (int a0, int a1))
    {
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        release_obj_obj(objHandle);
        return 1;
    }

    // _SET_OBJ_FOG(RS_STACKDATA *, int): it calls GetStackInt, GetObjHandle, CFrameAttr::CFrameAttr, set_attr_obj.
    DC_FUNCTION(0x1913f0, "_SET_OBJ_FOG__FP12RS_STACKDATAi", int, _SET_OBJ_FOG, (int a0, int a1))
    {
        Frame<0x90> frame;
        int n = a0 + 8;
        int objHandle = GetObjHandle(GetStackInt(a0));
        if (!objHandle)
            return 0;
        CFrameAttr_construct(frame + 0x30);
        Member(FrameAttributes, renderByte, frame + 0x3c) = GetStackInt(n);
        set_attr_obj(objHandle, frame + 0x30, GetStackInt(n + 8), 64);
        return 1;
    }

    // _GET_TALKNPC_INFO_ID(RS_STACKDATA *, int): it calls EdNowTalkCharaInfoID, SetStack.
    DC_FUNCTION(0x191490, "_GET_TALKNPC_INFO_ID__FP12RS_STACKDATAi", int, _GET_TALKNPC_INFO_ID, (int a0, int a1))
    {
        if (a1 <= 0)
            return 0;
        SetStack(a0, EdNowTalkCharaInfoID());
        return 1;
    }

    // _GET_TALKNPC_ID(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x1914f0, "_GET_TALKNPC_ID__FP12RS_STACKDATAi", int, _GET_TALKNPC_ID, (int a0, int a1))
    {
        if (a1 <= 0)
            return 0;
        SetStack(a0, edEventInfo().talkNpc);
        return 1;
    }

    // _GET_TALKNPC_STATUS(RS_STACKDATA *, int): it calls SetStack.
    DC_FUNCTION(0x191530, "_GET_TALKNPC_STATUS__FP12RS_STACKDATAi", int, _GET_TALKNPC_STATUS, (int a0, int a1))
    {
        int talkNpc = edEventInfo().talkNpc;
        int n = 0;
        if (talkNpc >= 0 && talkNpc < int(edEventInfo().villagerCount))
        {
            int n2 = (talkNpc << 5) + talkNpc;
            n = *Pointer<uint32_t>(edEventInfo().villagers + ((n2 + (n2 << 2)) << 5) + 5244);
        }
        SetStack(a0, n);
        return 1;
    }

    // _SET_TALK_CAMERA(RS_STACKDATA *, int): it calls GetStackInt, sceVu0SubVector, atan2f, sceVu0AddVector,
    // sceVu0ScaleVector, CCameraFollow::FollowOff, CCamera::SetNextRef, CCamera::SetRef and others.
    DC_FUNCTION(0x1915b0, "_SET_TALK_CAMERA__FP12RS_STACKDATAi", int, _SET_TALK_CAMERA, (int a0, int a1))
    {
        Frame<0x130> frame;
        int stackInt = GetStackInt(a0);
        Pointer<CCharacter> player(edEventInfo().player);
        callAt<void>(Pointer<CCharacterVtbl>(player->vtable)->getPositionPtr, int(player.address), int(frame + 0x50));
        int talkNpc = edEventInfo().talkNpc;
        int n = (talkNpc << 5) + talkNpc;
        Pointer<CNPCharacter> nPCharacter(edEventInfo().villagers + ((n + (n << 2)) << 5));
        callAt<void>(Pointer<CCharacterVtbl>(nPCharacter->vtable)->getPositionPtr, int(nPCharacter.address), int(frame + 0x60));
        int talkNpc2 = edEventInfo().talkNpc;
        int n2 = (talkNpc2 << 5) + talkNpc2;
        if (!*Pointer<uint32_t>(((n2 + (n2 << 2)) << 5) + edEventInfo().villagers + 5244))
            stackInt = 0;
        sceVu0SubVector(frame + 0x70, frame + 0x60, frame + 0x50);
        Float atan2f2 = atan2f(asFloat(Pointer<FVector>(frame + 0x70)->x), asFloat(Member(FVector, z, frame + 0x78)));
        sceVu0AddVector(frame + 0x80, frame + 0x50, frame + 0x60);
        int n3 = frame + 0x80;
        sceVu0ScaleVector(n3, n3, 0.5f);
        int n4 = frame + 0x84;
        Member(FVector, y, uint32_t(n4)) = (asFloat(Member(FVector, y, uint32_t(n4))) + 15.0f).bits;
        int camera = edEventInfo().camera;
        if (camera)
        {
            CCameraFollow_FollowOff(camera);
            CCamera_SetNextRef(camera, 0, asFloat(Pointer<FVector>(frame + 0x80)->x), asFloat(Member(FVector, y, uint32_t(n4))), asFloat(Member(FVector, z, frame + 0x88)));
            CCamera_SetRef(camera, frame + 0x80);
        }
        sceVu0UnitMatrix(frame + 0xa0);
        int n5 = frame + 0xa0;
        sceVu0RotMatrixY(n5, n5, atan2f2);
        sceVu0ApplyMatrix(frame + 0x90, frame + 0xa0, (stackInt << 4) + 0x269bc0);
        int n6 = frame + 0x90;
        sceVu0AddVector(n6, frame + 0x80, n6);
        if (camera)
            CCamera_SetPos(camera, frame + 0x90);
        if (camera)
            CCamera_SetNextPos(camera, 0, asFloat(Pointer<FVector>(frame + 0x90)->x), asFloat(Member(FVector, y, frame + 0x94)), asFloat(Member(FVector, z, frame + 0x98)));
        if (!camera)
            return 1;
        CCamera_GetCameraMatrix(camera, frame + 0xe0);
        CCamera_GetPos(camera, frame + 0x120);
        MGSetViewMatrix2(frame + 0xe0, frame + 0x120);
        return 1;
    }

    // _SET_TALK_MES(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x191810, "_SET_TALK_MES__FP12RS_STACKDATAi", int, _SET_TALK_MES, (int a0, int a1))
    {
        int n = a0;
        for (int i = 0; turn(i < 16); i++)
            Element(EdEventInfo, talkMes, uint32_t((i << 2) + 0x1d3d434)) = -1;
        int i2 = 0;
        for (;;)
        {
            if (i2 >= a1)
                return 1;
            loopTurned();
            if (i2 >= 16)
                return 0;
            int n2 = n;
            n = n2 + 8;
            Element(EdEventInfo, talkMes, uint32_t((i2 << 2) + 0x1d3d434)) = GetStackInt(n2);
            i2++;
        }
    }

    // _SET_TALK_SELECT_MES(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1918e0, "_SET_TALK_SELECT_MES__FP12RS_STACKDATAi", int, _SET_TALK_SELECT_MES, (int a0, int a1))
    {
        edEventInfo().talkSelect = GetStackInt(a0);
        edEventInfo().talkSelectPage = GetStackInt(a0 + 8);
        return 1;
    }

    // _EVERY_TALK_EVENT(RS_STACKDATA *, int): it calls GetStackInt, GetNPC.
    DC_FUNCTION(0x191930, "_EVERY_TALK_EVENT__FP12RS_STACKDATAi", int, _EVERY_TALK_EVENT, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 16)
            return 0;
        int stackInt2 = stackInt + 260;
        if (a1 >= 2)
            stackInt2 = GetStackInt(n);
        int i = 0;
        for (;;)
        {
            if (i >= int(edEventInfo().villagerCount))
                return 1;
            loopTurned();
            Pointer<CNPCharacter> nPC(GetNPC(i));
            if (nPC->talkInfo == stackInt)
                nPC->word1490 = stackInt2;
            i++;
        }
    }

    // GetCamera(): it calls CCameraFollow::FollowOff.
    DC_FUNCTION(0x191a00, "GetCamera__Fv", int, GetCamera, ())
    {
        int camera = edEventInfo().camera;
        if (!camera)
            return 0;
        CCameraFollow_FollowOff(camera);
        return camera;
    }

    // _GET_CAMERA_POS(RS_STACKDATA *, int): it calls CCamera::GetPos, SetPosition.
    DC_FUNCTION(0x191c10, "_GET_CAMERA_POS__FP12RS_STACKDATAi", int, _GET_CAMERA_POS, (int a0, int a1))
    {
        Frame<0x30> frame;
        if (a1 < 3)
            return 0;
        int camera = edEventInfo().camera;
        if (!camera)
            return 0;
        CCamera_GetPos(camera, frame + 0x20);
        SetPosition(a0, frame + 0x20);
        return 1;
    }

    // _GET_CAMERA_REF(RS_STACKDATA *, int): it calls CCamera::GetRef, SetPosition.
    DC_FUNCTION(0x191d20, "_GET_CAMERA_REF__FP12RS_STACKDATAi", int, _GET_CAMERA_REF, (int a0, int a1))
    {
        Frame<0x30> frame;
        if (a1 < 3)
            return 0;
        int camera = edEventInfo().camera;
        if (!camera)
            return 0;
        CCamera_GetRef(camera, frame + 0x20);
        SetPosition(a0, frame + 0x20);
        return 1;
    }

    // _SET_CAMERA_SPEED(RS_STACKDATA *, int): it calls GetStackInt, CCamera::SetSpeed.
    DC_FUNCTION(0x191da0, "_SET_CAMERA_SPEED__FP12RS_STACKDATAi", int, _SET_CAMERA_SPEED, (int a0, int a1))
    {
        int camera = edEventInfo().camera;
        if (!camera)
            return 0;
        CCamera_SetSpeed(camera, Float(GetStackInt(a0)));
        return 1;
    }

    // _ADD_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::AddAngle, CCameraFollow::FollowOn.
    DC_FUNCTION(0x191ff0, "_ADD_CAMERA_ANGLE__FP12RS_STACKDATAi", int, _ADD_CAMERA_ANGLE, (int a0, int a1))
    {
        int camera = edEventInfo().camera;
        if (!camera)
            return 0;
        CCameraFollow_AddAngle(camera, GetStackFloat(a0));
        CCameraFollow_FollowOn(camera);
        return 1;
    }

    // _ADD_CAMERA_HEIGHT(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::AddHeight,
    // CCameraFollow::FollowOn.
    DC_FUNCTION(0x192060, "_ADD_CAMERA_HEIGHT__FP12RS_STACKDATAi", int, _ADD_CAMERA_HEIGHT, (int a0, int a1))
    {
        int camera = edEventInfo().camera;
        if (!camera)
            return 0;
        CCameraFollow_AddHeight(camera, GetStackFloat(a0));
        CCameraFollow_FollowOn(camera);
        return 1;
    }

    // _ADD_CAMERA_DIST(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::AddDistance,
    // CCameraFollow::FollowOn.
    DC_FUNCTION(0x1920d0, "_ADD_CAMERA_DIST__FP12RS_STACKDATAi", int, _ADD_CAMERA_DIST, (int a0, int a1))
    {
        int camera = edEventInfo().camera;
        if (!camera)
            return 0;
        CCameraFollow_AddDistance(camera, GetStackFloat(a0));
        CCameraFollow_FollowOn(camera);
        return 1;
    }

    // _SET_PROJECTION(RS_STACKDATA *, int): it calls GetStackFloat.
    DC_FUNCTION(0x1921d0, "_SET_PROJECTION__FP12RS_STACKDATAi", int, _SET_PROJECTION, (int a0, int a1))
    {
        edEventInfo().projection = GetStackFloat(a0).bits;
        return 1;
    }

    // _ITEM_GET_CAMERA(RS_STACKDATA *, int): it calls GetStackFloat, CCameraFollow::FollowOff, GetChara,
    // sceVu0UnitMatrix, sceVu0RotMatrixY, sceVu0CopyVector, sceVu0ApplyMatrix, CCamera::SetPos and others.
    DC_FUNCTION(0x192200, "_ITEM_GET_CAMERA__FP12RS_STACKDATAi", int, _ITEM_GET_CAMERA, (int a0, int a1))
    {
        Frame<0xc0> frame;
        int camera = edEventInfo().camera;
        if (!camera)
            return 0;
        Float stackFloat = GetStackFloat(a0);
        if (stackFloat < 0.0f)
            return 1;
        if (stackFloat < 10.0f)
            stackFloat = 10.0f;
        CCameraFollow_FollowOff(camera);
        Pointer<CCharacter> chara(GetChara(-1));
        callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->getPositionPtr, int(chara.address), int(frame + 0x40));
        Member(FVector, w, frame + 0x4c) = Float(1.0f).bits;
        callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->getRotationPtr, int(chara.address), int(frame + 0x50));
        sceVu0UnitMatrix(frame + 0x60);
        int n = frame + 0x60;
        sceVu0RotMatrixY(n, n, asFloat(*Pointer<uint32_t>(frame + 0x54)));
        sceVu0CopyVector(frame + 0x90, frame + 0x40);
        int n2 = frame + 0xa0;
        *Pointer<Quad>(n2) = *Pointer<Quad>(0x269bf0);
        Member(FVector, z, frame + 0xa8) = stackFloat.bits;
        *Pointer<Quad>(frame + 0xb0) = *Pointer<Quad>(0x269c00);
        sceVu0ApplyMatrix(n2, frame + 0x60, n2);
        int n3 = frame + 0xb0;
        sceVu0ApplyMatrix(n3, frame + 0x60, n3);
        CCamera_SetPos(camera, frame + 0xa0);
        CCamera_SetNextPos(camera, 0, asFloat(Pointer<FVector>(frame + 0xa0)->x), asFloat(Member(FVector, y, frame + 0xa4)), asFloat(Member(FVector, z, frame + 0xa8)));
        CCamera_SetRef(camera, frame + 0xb0);
        CCamera_SetNextRef(camera, 0, asFloat(Pointer<FVector>(frame + 0xb0)->x), asFloat(Member(FVector, y, frame + 0xb4)), asFloat(Member(FVector, z, frame + 0xb8)));
        return 1;
    }

    // _SET_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetCamera, GetStackFloat, AngleLimit, GetLocalRotY,
    // CCamera::GetPos, CCamera::GetRef, sceVu0SubVector, DistVector and others.
    DC_FUNCTION(0x1923d0, "_SET_CAMERA_ANGLE__FP12RS_STACKDATAi", int, _SET_CAMERA_ANGLE, (int a0, int a1))
    {
        Frame<0x110> frame;
        int camera = GetCamera();
        int n;
        if (!camera)
            n = 0;
        else
        {
            int n2 = a0 + 8;
            Float localRotY = GetLocalRotY(AngleLimit(GetStackFloat(a0)));
            CCamera_GetPos(camera, frame + 0x50);
            CCamera_GetRef(camera, frame + 0x60);
            sceVu0SubVector(frame + 0x70, frame + 0x60, frame + 0x50);
            if (a1 == 1)
                Member(FVector, y, frame + 0x74) = 0;
            Float distVector = DistVector(frame + 0x70);
            Float angleLimit = 0.0f;
            if (a1 == 2)
                angleLimit = AngleLimit(GetStackFloat(n2));
            *Pointer<Quad>(frame + 0x80) = *Pointer<Quad>(0x269c10);
            Member(FVector, z, frame + 0x88) = distVector.bits;
            sceVu0UnitMatrix(frame + 0x90);
            sceVu0RotMatrixX(frame + 0xd0, frame + 0x90, angleLimit);
            int n3 = frame + 0xd0;
            sceVu0RotMatrixY(n3, n3, localRotY);
            int n4 = frame + 0x80;
            sceVu0ApplyMatrix(n4, frame + 0xd0, n4);
            int n5 = frame + 0x80;
            sceVu0AddVector(n5, n5, frame + 0x50);
            Pointer<FVector>(frame + 0x60)->x = Pointer<FVector>(frame + 0x80)->x;
            Member(FVector, z, frame + 0x68) = Member(FVector, z, frame + 0x88);
            if (a1 == 2)
                Member(FVector, y, frame + 0x64) = Member(FVector, y, frame + 0x84);
            CCamera_SetRef(camera, frame + 0x60);
            n = 1;
        }
        return n;
    }

    // _GET_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetCamera, CCamera::GetPos, CCamera::GetRef, sceVu0SubVector,
    // DistVector, sceVu0Normalize, atan2f, GetLocalRotY and others.
    DC_FUNCTION(0x1925a0, "_GET_CAMERA_ANGLE__FP12RS_STACKDATAi", int, _GET_CAMERA_ANGLE, (int a0, int a1))
    {
        Frame<0x90> frame;
        int n = a0;
        int camera = GetCamera();
        if (!camera)
            return 0;
        CCamera_GetPos(camera, frame + 0x50);
        CCamera_GetRef(camera, frame + 0x60);
        sceVu0SubVector(frame + 0x70, frame + 0x60, frame + 0x50);
        Pointer<FVector>(frame + 0x80)->x = Pointer<FVector>(frame + 0x70)->x;
        Member(FVector, y, frame + 0x84) = 0;
        int n2 = frame + 0x88;
        Member(FVector, z, uint32_t(n2)) = Member(FVector, z, frame + 0x78);
        Member(FVector, w, frame + 0x8c) = 0;
        Float distVector = DistVector(frame + 0x80);
        int n3 = frame + 0x80;
        sceVu0Normalize(n3, n3);
        Float atan2f2 = atan2f(asFloat(Pointer<FVector>(frame + 0x80)->x), asFloat(Member(FVector, z, uint32_t(n2))));
        Float f = -atan2f(asFloat(Member(FVector, y, frame + 0x74)), distVector);
        if (a1 > 0)
        {
            Float localRotY = GetLocalRotY(atan2f2);
            int n4 = n;
            n = n4 + 8;
            SetStack2(n4, localRotY);
        }
        if (a1 >= 2)
            SetStack2(n, f);
        return 1;
    }

    // _SET_CAMERA_ROTATE(RS_STACKDATA *, int): it calls GetCamera, GetStackFloat, AngleLimit, GetWorldRotY,
    // CCamera::GetPos, CCamera::GetRef, sceVu0SubVector, DistVector and others.
    DC_FUNCTION(0x1926f0, "_SET_CAMERA_ROTATE__FP12RS_STACKDATAi", int, _SET_CAMERA_ROTATE, (int a0, int a1))
    {
        Frame<0x100> frame;
        int camera = GetCamera();
        if (!camera)
            return 0;
        Float worldRotY = GetWorldRotY(AngleLimit(GetStackFloat(a0)));
        CCamera_GetPos(camera, frame + 0x40);
        CCamera_GetRef(camera, frame + 0x50);
        sceVu0SubVector(frame + 0x60, frame + 0x50, frame + 0x40);
        Member(FVector, y, frame + 0x64) = 0;
        Float distVector = DistVector(frame + 0x60);
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x269c20);
        Member(FVector, z, frame + 0x78) = distVector.bits;
        sceVu0UnitMatrix(frame + 0x80);
        sceVu0RotMatrixY(frame + 0xc0, frame + 0x80, worldRotY);
        int n = frame + 0x70;
        sceVu0ApplyMatrix(n, frame + 0xc0, n);
        int n2 = frame + 0x70;
        sceVu0AddVector(n2, n2, frame + 0x50);
        Pointer<FVector>(frame + 0x40)->x = Pointer<FVector>(frame + 0x70)->x;
        Member(FVector, z, frame + 0x48) = Member(FVector, z, frame + 0x78);
        CCamera_SetPos(camera, frame + 0x40);
        return 1;
    }

    // _GET_CAMERA_ROTATE(RS_STACKDATA *, int): it calls GetCamera, CCamera::GetPos, CCamera::GetRef, sceVu0SubVector,
    // atan2f, GetLocalRotY, SetStack.
    DC_FUNCTION(0x192840, "_GET_CAMERA_ROTATE__FP12RS_STACKDATAi", int, _GET_CAMERA_ROTATE, (int a0, int a1))
    {
        Frame<0x60> frame;
        int camera = GetCamera();
        if (!camera)
            return 0;
        CCamera_GetPos(camera, frame + 0x30);
        CCamera_GetRef(camera, frame + 0x40);
        sceVu0SubVector(frame + 0x50, frame + 0x30, frame + 0x40);
        SetStack2(a0, GetLocalRotY(atan2f(asFloat(Pointer<FVector>(frame + 0x50)->x), asFloat(Member(FVector, z, frame + 0x58)))));
        return 1;
    }

    // _RESET_CAMERA(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1928f0, "_RESET_CAMERA__FP12RS_STACKDATAi", int, _RESET_CAMERA, (int a0, int a1))
    {
        edEventInfo().resetCamera = GetStackInt(a0);
        edEventInfo().resetCameraAngle = *Pointer<uint32_t>(0x2a1918);
        return 1;
    }

    // _RESET_CAMERA_ANGLE(RS_STACKDATA *, int): it calls GetStackFloat, AngleLimit.
    DC_FUNCTION(0x192930, "_RESET_CAMERA_ANGLE__FP12RS_STACKDATAi", int, _RESET_CAMERA_ANGLE, (int a0, int a1))
    {
        edEventInfo().resetCamera = 1;
        edEventInfo().resetCameraAngle = AngleLimit(GetStackFloat(a0)).bits;
        return 1;
    }

    // _SET_CAMERA_ROLL(RS_STACKDATA *, int): it calls GetCamera, GetStackFloat, CCamera::SetRoll.
    DC_FUNCTION(0x192b70, "_SET_CAMERA_ROLL__FP12RS_STACKDATAi", int, _SET_CAMERA_ROLL, (int a0, int a1))
    {
        int camera = GetCamera();
        if (!camera)
            return 0;
        CCamera_SetRoll(camera, GetStackFloat(a0));
        return 1;
    }

    // _GET_CAMERA_ROLL(RS_STACKDATA *, int): it calls GetCamera, CCamera::GetRoll, SetStack.
    DC_FUNCTION(0x192be0, "_GET_CAMERA_ROLL__FP12RS_STACKDATAi", int, _GET_CAMERA_ROLL, (int a0, int a1))
    {
        int camera = GetCamera();
        if (!camera)
            return 0;
        SetStack2(a0, CCamera_GetRoll(camera));
        return 1;
    }

    // _FADE_IN(RS_STACKDATA *, int): it calls GetStackInt, EdFadeIn.
    DC_FUNCTION(0x192c40, "_FADE_IN__FP12RS_STACKDATAi", int, _FADE_IN, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int stackInt2 = 0;
        int stackInt3 = 0;
        int stackInt4 = 0;
        if (a1 == 4)
        {
            int n2 = n + 8;
            stackInt4 = GetStackInt(n);
            stackInt3 = GetStackInt(n2);
            stackInt2 = GetStackInt(n2 + 8);
        }
        EdFadeIn(stackInt, Float(stackInt4), Float(stackInt3), Float(stackInt2));
        return 1;
    }

    // _FADE_OUT(RS_STACKDATA *, int): it calls GetStackInt, EdFadeOut.
    DC_FUNCTION(0x192d20, "_FADE_OUT__FP12RS_STACKDATAi", int, _FADE_OUT, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int stackInt2 = 0;
        int stackInt3 = 0;
        int stackInt4 = 0;
        if (a1 == 4)
        {
            int n2 = n + 8;
            stackInt4 = GetStackInt(n);
            stackInt3 = GetStackInt(n2);
            stackInt2 = GetStackInt(n2 + 8);
        }
        EdFadeOut(stackInt, Float(stackInt4), Float(stackInt3), Float(stackInt2));
        return 1;
    }

    // _CHECK_FADE(RS_STACKDATA *, int): it calls EdFadeOutCheck, SetStack.
    DC_FUNCTION(0x192e00, "_CHECK_FADE__FP12RS_STACKDATAi", int, _CHECK_FADE, (int a0, int a1))
    {
        if (a1 <= 0)
            return 0;
        SetStack(a0, EdFadeOutCheck());
        return 1;
    }

    // _INIT_SPRITE(RS_STACKDATA *, int): it calls CSpriteTable::ClearPointer.
    DC_FUNCTION(0x192e60, "_INIT_SPRITE__FP12RS_STACKDATAi", int, _INIT_SPRITE, (int a0, int a1))
    {
        CSpriteTable_ClearPointer(0x1d48e70);
        CSpriteTable_ClearPointer(0x1d48f10);
        return 1;
    }

    // _DRAW_SPRITE(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, CTextureManager::GetTexture,
    // CSpriteTable::AddTable.
    DC_FUNCTION(0x192ea0, "_DRAW_SPRITE__FP12RS_STACKDATAi", int, _DRAW_SPRITE, (int a0, int a1))
    {
        Frame<0x60> frame;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        int n3 = n2 + 8;
        int stackString = GetStackString(n2);
        int n4 = n3 + 8;
        Pointer<ScreenRect>(frame + 0x50)->x = GetStackInt(n3);
        int n5 = n4 + 8;
        Member(ScreenRect, y, frame + 0x54) = GetStackInt(n4);
        Member(ScreenRect, width, frame + 0x58) = GetStackInt(n5);
        Member(ScreenRect, height, frame + 0x5c) = GetStackInt(n5 + 8);
        int texture2 = CTextureManager_GetTexture2(0x1c75870, stackString, -1);
        if (!texture2)
            return 0;
        CSpriteTable_AddTable2(0x1d48e70, stackInt, stackInt2, texture2 + 40, frame + 0x50, 0, 0);
        return 1;
    }

    // _DRAW_BG_SPRITE(RS_STACKDATA *, int): it calls GetStackInt, GetStackString, CTextureManager::GetTexture,
    // CSpriteTable::AddTable.
    DC_FUNCTION(0x192fc0, "_DRAW_BG_SPRITE__FP12RS_STACKDATAi", int, _DRAW_BG_SPRITE, (int a0, int a1))
    {
        Frame<0x60> frame;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        int n3 = n2 + 8;
        int stackString = GetStackString(n2);
        int n4 = n3 + 8;
        Pointer<ScreenRect>(frame + 0x50)->x = GetStackInt(n3);
        int n5 = n4 + 8;
        Member(ScreenRect, y, frame + 0x54) = GetStackInt(n4);
        Member(ScreenRect, width, frame + 0x58) = GetStackInt(n5);
        Member(ScreenRect, height, frame + 0x5c) = GetStackInt(n5 + 8);
        int texture2 = CTextureManager_GetTexture2(0x1c75870, stackString, -1);
        if (!texture2)
            return 0;
        CSpriteTable_AddTable2(0x1d48f10, stackInt, stackInt2, texture2 + 40, frame + 0x50, 0, 0);
        return 1;
    }

    // _DRAW_BACK(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat.
    DC_FUNCTION(0x1930e0, "_DRAW_BACK__FP12RS_STACKDATAi", int, _DRAW_BACK, (int a0, int a1))
    {
        int n = a0 + 8;
        edEventInfo().drawBack = (GetStackInt(a0) ^ 1) & 255;
        Float stackFloat = -1.0f;
        if (a1 >= 2)
        {
            int n2 = n;
            n = n2 + 8;
            stackFloat = GetStackFloat(n2);
        }
        Float stackFloat2 = stackFloat;
        Float stackFloat3 = stackFloat;
        if (a1 == 4)
        {
            int n3 = n;
            stackFloat3 = GetStackFloat(n3);
            stackFloat2 = GetStackFloat(n3 + 8);
        }
        edEventInfo().backR = stackFloat.bits;
        edEventInfo().backG = stackFloat3.bits;
        edEventInfo().backB = stackFloat2.bits;
        return 1;
    }

    // _DRAW_SHADOW(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1931b0, "_DRAW_SHADOW__FP12RS_STACKDATAi", int, _DRAW_SHADOW, (int a0, int a1))
    {
        edEventInfo().drawShadow = (GetStackInt(a0) ^ 1) & 255;
        return 1;
    }

    // _SET_CLIP_POINT(RS_STACKDATA *, int): it calls GetPosition, GetStackFloat, sceVu0CopyVector.
    DC_FUNCTION(0x1931f0, "_SET_CLIP_POINT__FP12RS_STACKDATAi", int, _SET_CLIP_POINT, (int a0, int a1))
    {
        Frame<0x40> frame;
        GetPosition(a0, frame + 0x30);
        int n = a0 + 24;
        if (!edEventInfo().ground)
            return 1;
        Float stackFloat = GetStackFloat(n);
        Pointer<CEditGround> ground(edEventInfo().ground);
        sceVu0CopyVector(ground.address + 0x15f20, frame + 0x30);
        ground->clipDist = stackFloat.bits;
        return 1;
    }

    // _DRAW_EDIT_WATER(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x193280, "_DRAW_EDIT_WATER__FP12RS_STACKDATAi", int, _DRAW_EDIT_WATER, (int a0, int a1))
    {
        if (!edEventInfo().ground)
            return 1;
        int n = (GetStackInt(a0) ^ 1) & 255;
        Pointer<CEditGround>(edEventInfo().ground)->waterOff = n;
        return 1;
    }

    // _DRAW_WATER_SURFACE(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1932e0, "_DRAW_WATER_SURFACE__FP12RS_STACKDATAi", int, _DRAW_WATER_SURFACE, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int i = 0;
        for (;;)
        {
            if (i >= a1 - 1)
                return 1;
            loopTurned();
            if (edEventInfo().ground)
            {
                int n2 = n;
                n = n2 + 8;
                int stackInt2 = GetStackInt(n2);
                if (stackInt2 >= 0 && stackInt2 < 4)
                    Pointer<CEditGround>(edEventInfo().ground)->waters[stackInt2].on = stackInt;
            }
            i++;
        }
    }

    // _SCREEN_FILTER(RS_STACKDATA *, int): it calls GetStackInt.
    DC_FUNCTION(0x1933b0, "_SCREEN_FILTER__FP12RS_STACKDATAi", int, _SCREEN_FILTER, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0)
        {
            edEventInfo().screenFilter = 0;
            return 1;
        }
        int n2 = n + 8;
        int stackInt2 = GetStackInt(n);
        int stackInt3 = GetStackInt(n2);
        int stackInt4 = GetStackInt(n2 + 8);
        if (stackInt4 < 0)
        {
            edEventInfo().screenFilter = 0;
            return 1;
        }
        edEventInfo().screenFilter = 1;
        edEventInfo().filterR = Float(stackInt).bits;
        edEventInfo().filterG = Float(stackInt2).bits;
        edEventInfo().filterB = Float(stackInt3).bits;
        edEventInfo().filterA = Float(stackInt4).bits;
        return 1;
    }

    // _SET_LIGHT(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat, sceVu0Normalize.
    DC_FUNCTION(0x193500, "_SET_LIGHT__FP12RS_STACKDATAi", int, _SET_LIGHT, (int a0, int a1))
    {
        Frame<0x70> frame;
        edEventInfo().lightChanged = 1;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 4)
            return 0;
        int n2 = n + 8;
        Pointer<FVector>(frame + 0x60)->x = GetStackFloat(n).bits;
        int n3 = n2 + 8;
        Float stackFloat = GetStackFloat(n2);
        int n4 = frame + 0x64;
        Member(FVector, y, uint32_t(n4)) = stackFloat.bits;
        int n5 = n3 + 8;
        Float stackFloat2 = GetStackFloat(n3);
        int n6 = frame + 0x68;
        Member(FVector, z, uint32_t(n6)) = stackFloat2.bits;
        Member(FVector, w, frame + 0x6c) = 0;
        int n7 = frame + 0x60;
        sceVu0Normalize(n7, n7);
        int n8 = stackInt << 2;
        Element(EdEventLights, lightXs, uint32_t(n8 + 0x1d3d500)) = Pointer<FVector>(frame + 0x60)->x;
        Element(EdEventLights, lightYs, uint32_t(n8 + 0x1d3d510)) = Member(FVector, y, uint32_t(n4));
        Element(EdEventLights, lightZs, uint32_t(n8 + 0x1d3d520)) = Member(FVector, z, uint32_t(n6));
        if (a1 >= 5)
        {
            int n9 = n5 + 8;
            Float stackFloat3 = GetStackFloat(n5);
            int n10 = stackInt << 4;
            Pointer<FVector>(n10 + 0x1d3d540)->x = stackFloat3.bits;
            Member(FVector, y, uint32_t(n10 + 0x1d3d544)) = GetStackFloat(n9).bits;
            Member(FVector, z, uint32_t(n10 + 0x1d3d548)) = GetStackFloat(n9 + 8).bits;
        }
        return 1;
    }

    // _SET_LIGHT_COLOR(RS_STACKDATA *, int): it calls GetStackInt, GetStackFloat.
    DC_FUNCTION(0x193690, "_SET_LIGHT_COLOR__FP12RS_STACKDATAi", int, _SET_LIGHT_COLOR, (int a0, int a1))
    {
        edEventInfo().lightChanged = 1;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 4)
            return 0;
        int n2 = n + 8;
        Float stackFloat = GetStackFloat(n);
        int n3 = stackInt << 4;
        Pointer<FVector>(n3 + 0x1d3d540)->x = stackFloat.bits;
        Member(FVector, y, uint32_t(n3 + 0x1d3d544)) = GetStackFloat(n2).bits;
        Member(FVector, z, uint32_t(n3 + 0x1d3d548)) = GetStackFloat(n2 + 8).bits;
        return 1;
    }

    // _SET_AMBIENT(RS_STACKDATA *, int): it calls GetStackFloat.
    DC_FUNCTION(0x193750, "_SET_AMBIENT__FP12RS_STACKDATAi", int, _SET_AMBIENT, (int a0, int a1))
    {
        edEventInfo().lightChanged = 1;
        int n = a0 + 8;
        edEventInfo().ambientR = GetStackFloat(a0).bits;
        int n2 = n + 8;
        edEventInfo().ambientG = GetStackFloat(n).bits;
        int n3 = n2 + 8;
        edEventInfo().ambientB = GetStackFloat(n2).bits;
        edEventInfo().ambientA = Float(128.0f).bits;
        if (a1 < 4)
            return 1;
        edEventInfo().ambientA = GetStackFloat(n3).bits;
        return 1;
    }

    // _SAVE_LIGHT(RS_STACKDATA *, int): it calls GetStackInt, sceVu0CopyMatrix, sceVu0CopyVector.
    DC_FUNCTION(0x1937f0, "_SAVE_LIGHT__FP12RS_STACKDATAi", int, _SAVE_LIGHT, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 2)
            return 0;
        int n = stackInt << 6;
        sceVu0CopyMatrix(n + 0x1d4a510, 0x1d3d500);
        sceVu0CopyMatrix(n + 0x1d4a590, 0x1d3d540);
        sceVu0CopyVector((stackInt << 4) + 0x1d4a610, 0x1d3d580);
        return 1;
    }

    // _LOAD_LIGHT(RS_STACKDATA *, int): it calls GetStackInt, MGGetPLight, MGGetAmbient, sceVu0CopyMatrix,
    // sceVu0CopyVector.
    DC_FUNCTION(0x1938b0, "_LOAD_LIGHT__FP12RS_STACKDATAi", int, _LOAD_LIGHT, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        if (stackInt < 0)
        {
            MGGetPLight(0x1d3d500, 0x1d3d540);
            MGGetAmbient(0x1d3d580);
            return 1;
        }
        if (stackInt >= 2)
            return 0;
        int n = stackInt << 6;
        sceVu0CopyMatrix(0x1d3d500, n + 0x1d4a510);
        sceVu0CopyMatrix(0x1d3d540, n + 0x1d4a590);
        sceVu0CopyVector(0x1d3d580, (stackInt << 4) + 0x1d4a610);
        return 1;
    }

    // _SET_DOF_LEVEL(RS_STACKDATA *, int): it calls GetStackInt, EdSetDOFLevel.
    DC_FUNCTION(0x1939a0, "_SET_DOF_LEVEL__FP12RS_STACKDATAi", int, _SET_DOF_LEVEL, (int a0, int a1))
    {
        EdSetDOFLevel(GetStackInt(a0));
        return 1;
    }

    // _SP_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, InitSprite.
    DC_FUNCTION(0x1939d0, "_SP_INIT__FP12RS_STACKDATAi", int, _SP_INIT, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        if (stackInt >= 0)
        {
            int sprite = GetSprite(stackInt);
            if (!sprite)
                return 0;
            InitSprite(sprite);
            return 1;
        }
        int i = 0;
        while (turn(true))
        {
            int sprite2 = GetSprite(i);
            if (!sprite2)
                return 1;
            InitSprite(sprite2);
            i++;
        }
    }

    // _SP_SET_TEX(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, GetStackString, CTextureManager::GetTexture.
    DC_FUNCTION(0x193a70, "_SP_SET_TEX__FP12RS_STACKDATAi", int, _SP_SET_TEX, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<EdSprite> sprite(GetSprite(GetStackInt(a0)));
        if (!sprite)
            return 0;
        sprite->textured = 1;
        int n2 = n + 8;
        int stackString = GetStackString(n);
        int n3 = n2 + 8;
        sprite->texU = GetStackInt(n2);
        int n4 = n3 + 8;
        sprite->texV = GetStackInt(n3);
        int n5 = n4 + 8;
        sprite->texWidth = GetStackInt(n4);
        int n6 = n5 + 8;
        sprite->texHeight = GetStackInt(n5);
        if (a1 >= 7)
            sprite->bilinear = GetStackInt(n6);
        int texture2 = CTextureManager_GetTexture2(0x1c75870, stackString, -1);
        if (!texture2)
            return 0;
        int i = sprite.address + 56;
        int i2 = 5;
        while (turn(true))
        {
            uint64_t n7 = *Pointer<uint64_t>(texture2);
            uint64_t n8 = *Pointer<uint64_t>(texture2 + 8);
            texture2 += 16;
            i2--;
            *Pointer<uint64_t>(i) = n7;
            *Pointer<uint64_t>(i + 8) = n8;
            i += 16;
            if (i2 <= 0)
                return 1;
        }
    }

    // _SP_SET_POS(RS_STACKDATA *, int): it calls GetStackInt, GetSprite.
    DC_FUNCTION(0x193bc0, "_SP_SET_POS__FP12RS_STACKDATAi", int, _SP_SET_POS, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<EdSprite> sprite(GetSprite(GetStackInt(a0)));
        if (!sprite)
            return 0;
        int n2 = n + 8;
        sprite->x = Float(GetStackInt(n)).bits;
        int n3 = n2 + 8;
        sprite->y = Float(GetStackInt(n2)).bits;
        sprite->height = 65535;
        sprite->width = 65535;
        if (a1 >= 4)
        {
            int n4 = n3;
            n3 = n4 + 8;
            sprite->width = GetStackInt(n4);
        }
        if (a1 >= 5)
            sprite->height = GetStackInt(n3);
        return 1;
    }

    // _SP_SET_RGBA(RS_STACKDATA *, int): it calls GetStackInt, GetSprite.
    DC_FUNCTION(0x193cb0, "_SP_SET_RGBA__FP12RS_STACKDATAi", int, _SP_SET_RGBA, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<EdSprite> sprite(GetSprite(GetStackInt(a0)));
        if (!sprite)
            return 0;
        int n2 = n + 8;
        sprite->red = GetStackInt(n);
        int n3 = n2 + 8;
        sprite->green = GetStackInt(n2);
        int n4 = n3 + 8;
        sprite->blue = GetStackInt(n3);
        sprite->alpha = 128;
        if (a1 >= 5)
            sprite->alpha = GetStackInt(n4);
        return 1;
    }

    // _SP_SET_ROT(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, GetStackFloat.
    DC_FUNCTION(0x193d80, "_SP_SET_ROT__FP12RS_STACKDATAi", int, _SP_SET_ROT, (int a0, int a1))
    {
        int n = a0 + 8;
        Pointer<EdSprite> sprite(GetSprite(GetStackInt(a0)));
        if (!sprite)
            return 0;
        sprite->rotated = 1;
        int n2 = n + 8;
        sprite->pivotX = GetStackInt(n);
        sprite->pivotY = GetStackInt(n2);
        sprite->angle = GetStackFloat(n2 + 8).bits;
        return 1;
    }

    // _SP_SET_MOVE(RS_STACKDATA *, int): it calls GetStackInt, GetSprite, GetStackFloat.
    DC_FUNCTION(0x193e20, "_SP_SET_MOVE__FP12RS_STACKDATAi", int, _SP_SET_MOVE, (int a0, int a1))
    {
        int n = a0 + 8;
        int sprite = GetSprite(GetStackInt(a0));
        if (!sprite)
            return 0;
        *Pointer<uint32_t>(sprite + 44) = GetStackFloat(n).bits;
        *Pointer<uint32_t>(sprite + 48) = GetStackFloat(n + 8).bits;
        return 1;
    }

    // _SP_DRAW(RS_STACKDATA *, int): it calls GetStackInt, GetSprite.
    DC_FUNCTION(0x193ea0, "_SP_DRAW__FP12RS_STACKDATAi", int, _SP_DRAW, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int i = 0;
        for (;;)
        {
            if (i >= a1 - 1)
                return 1;
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            Pointer<EdSprite> sprite(GetSprite(GetStackInt(n2)));
            if (sprite)
                sprite->shown = stackInt;
            i++;
        }
    }

    // _INIT_DRAW_DAY(RS_STACKDATA *, int): it calls EdInitDrawDay.
    DC_FUNCTION(0x193f40, "_INIT_DRAW_DAY__FP12RS_STACKDATAi", int, _INIT_DRAW_DAY, (int a0, int a1))
    {
        EdInitDrawDay();
        return 1;
    }

    // _DRAW_DAY(RS_STACKDATA *, int): it calls EdStartDrawDay.
    DC_FUNCTION(0x193f70, "_DRAW_DAY__FP12RS_STACKDATAi", int, _DRAW_DAY, (int a0, int a1))
    {
        EdStartDrawDay();
        return 1;
    }

    // _MAP_TITLE_OFF(RS_STACKDATA *, int): it calls now_loading_off.
    DC_FUNCTION(0x193fa0, "_MAP_TITLE_OFF__FP12RS_STACKDATAi", int, _MAP_TITLE_OFF, (int a0, int a1))
    {
        now_loading_off();
        return 1;
    }

    // _SET_WIND(RS_STACKDATA *, int): it calls GetStackFloat.
    DC_FUNCTION(0x193fd0, "_SET_WIND__FP12RS_STACKDATAi", int, _SET_WIND, (int a0, int a1))
    {
        int n = a0 + 8;
        edEventInfo().windX = GetStackFloat(a0).bits;
        int n2 = n + 8;
        edEventInfo().windY = GetStackFloat(n).bits;
        edEventInfo().windZ = GetStackFloat(n2).bits;
        edEventInfo().windW = GetStackFloat(n2 + 8).bits;
        return 1;
    }

    // _ASQ_INIT(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, CActionSeq::ClearSeq.
    DC_FUNCTION(0x194050, "_ASQ_INIT__FP12RS_STACKDATAi", int, _ASQ_INIT, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        if (stackInt >= 0)
        {
            int actSeq = GetActSeq(stackInt);
            if (!actSeq)
                return 0;
            CActionSeq_ClearSeq(actSeq);
            return 1;
        }
        int i = 0;
        for (;;)
        {
            if (i >= 10)
                return 1;
            loopTurned();
            int actSeq2 = GetActSeq(stackInt);
            if (actSeq2)
                CActionSeq_ClearSeq(actSeq2);
            i++;
        }
    }

    // _ASQ_SYNC_CHARA(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetNPC, CActionSeq::SyncChara.
    DC_FUNCTION(0x194110, "_ASQ_SYNC_CHARA__FP12RS_STACKDATAi", int, _ASQ_SYNC_CHARA, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        int stackInt2 = GetStackInt(a0 + 8);
        int actSeq = GetActSeq(stackInt);
        if (!actSeq)
            return 0;
        int nPC = GetNPC(stackInt2);
        if (stackInt2 == -1)
            nPC = edEventInfo().player;
        if (!nPC)
            return 0;
        CActionSeq_SyncChara(actSeq, nPC);
        return 1;
    }

    // _ASQ_SET_POS(RS_STACKDATA *, int): it calls GetStackInt, GetActSeq, GetPosition, CActionSeq::SetPos.
    DC_FUNCTION(0x1941d0, "_ASQ_SET_POS__FP12RS_STACKDATAi", int, _ASQ_SET_POS, (int a0, int a1))
    {
        Frame<0x40> frame;
        int n = a0 + 8;
        int actSeq = GetActSeq(GetStackInt(a0));
        if (!actSeq)
            return 0;
        GetPosition(n, frame + 0x30);
        CActionSeq_SetPos(actSeq, frame + 0x30);
        return 1;
    }

    // _LOAD_SND_SYNC(RS_STACKDATA *, int): it calls SndSyncBG, SetStack.
    DC_FUNCTION(0x195b90, "_LOAD_SND_SYNC__FP12RS_STACKDATAi", int, _LOAD_SND_SYNC, (int a0, int a1))
    {
        SetStack(a0, SndSyncBG());
        return 1;
    }

    // _DELETE_BGM(RS_STACKDATA *, int): it calls SndBgmStop, SndBgmInit.
    DC_FUNCTION(0x195cc0, "_DELETE_BGM__FP12RS_STACKDATAi", int, _DELETE_BGM, (int a0, int a1))
    {
        SndBgmStop();
        SndBgmInit();
        return 1;
    }

    // _PLAY_BGM(RS_STACKDATA *, int): it calls GetStackInt, SndBgmPlay.
    DC_FUNCTION(0x195cf0, "_PLAY_BGM__FP12RS_STACKDATAi", int, _PLAY_BGM, (int a0, int a1))
    {
        SndBgmPlay(GetStackInt(a0));
        return 1;
    }

    // _STOP_BGM(RS_STACKDATA *, int): it calls SndBgmStop.
    DC_FUNCTION(0x195d20, "_STOP_BGM__FP12RS_STACKDATAi", int, _STOP_BGM, (int a0, int a1))
    {
        SndBgmStop();
        return 1;
    }

    // _SET_BGM_VOL(RS_STACKDATA *, int): it calls GetStackInt, SndSetBgmVol.
    DC_FUNCTION(0x195d50, "_SET_BGM_VOL__FP12RS_STACKDATAi", int, _SET_BGM_VOL, (int a0, int a1))
    {
        SndSetBgmVol(GetStackInt(a0));
        return 1;
    }

    // _SET_BGM_VOLF(RS_STACKDATA *, int): it calls GetStackFloat, SndSetBgmVolf.
    DC_FUNCTION(0x195d80, "_SET_BGM_VOLF__FP12RS_STACKDATAi", int, _SET_BGM_VOLF, (int a0, int a1))
    {
        SndSetBgmVolf(GetStackFloat(a0));
        return 1;
    }

    // _GET_BGM_VOL(RS_STACKDATA *, int): it calls SndGetBgmVol, SetStack.
    DC_FUNCTION(0x195db0, "_GET_BGM_VOL__FP12RS_STACKDATAi", int, _GET_BGM_VOL, (int a0, int a1))
    {
        SetStack(a0, SndGetBgmVol());
        return 1;
    }

    // _GET_BGM_NO(RS_STACKDATA *, int): it calls SndGetBgmNo, SetStack.
    DC_FUNCTION(0x195df0, "_GET_BGM_NO__FP12RS_STACKDATAi", int, _GET_BGM_NO, (int a0, int a1))
    {
        SetStack(a0, SndGetBgmNo());
        return 1;
    }

    // _BGM_FADE_IN(RS_STACKDATA *, int): it calls GetStackInt, SndBgmFadeIn.
    DC_FUNCTION(0x195e90, "_BGM_FADE_IN__FP12RS_STACKDATAi", int, _BGM_FADE_IN, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int stackInt2 = -1;
        int stackInt3 = 0;
        if (a1 >= 2)
        {
            int n2 = n;
            n = n2 + 8;
            stackInt2 = GetStackInt(n2);
        }
        if (a1 >= 3)
            stackInt3 = GetStackInt(n);
        SndBgmFadeIn(stackInt, stackInt2, stackInt3);
        return 1;
    }

    // _BGM_FADE_OUT(RS_STACKDATA *, int): it calls GetStackInt, SndBgmFadeOut.
    DC_FUNCTION(0x195f40, "_BGM_FADE_OUT__FP12RS_STACKDATAi", int, _BGM_FADE_OUT, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int stackInt2 = 0;
        if (a1 >= 2)
            stackInt2 = GetStackInt(n);
        SndBgmFadeOut(stackInt, stackInt2);
        return 1;
    }

    // _CHECK_BGM_FADE(RS_STACKDATA *, int): it calls SndCheckFade, SetStack.
    DC_FUNCTION(0x195fc0, "_CHECK_BGM_FADE__FP12RS_STACKDATAi", int, _CHECK_BGM_FADE, (int a0, int a1))
    {
        SetStack(a0, SndCheckFade());
        return 1;
    }

    // _PLAY_AMB_BGM(RS_STACKDATA *, int): it calls GetStackInt, SndAmbientPlay.
    DC_FUNCTION(0x196000, "_PLAY_AMB_BGM__FP12RS_STACKDATAi", int, _PLAY_AMB_BGM, (int a0, int a1))
    {
        SndAmbientPlay(GetStackInt(a0));
        return 1;
    }

    // _STOP_AMB_BGM(RS_STACKDATA *, int): it calls SndAmbientStop.
    DC_FUNCTION(0x196030, "_STOP_AMB_BGM__FP12RS_STACKDATAi", int, _STOP_AMB_BGM, (int a0, int a1))
    {
        SndAmbientStop();
        return 1;
    }

    // _SET_AMB_VOLF(RS_STACKDATA *, int): it calls GetStackFloat, SndAmbientSetVolf.
    DC_FUNCTION(0x196060, "_SET_AMB_VOLF__FP12RS_STACKDATAi", int, _SET_AMB_VOLF, (int a0, int a1))
    {
        SndAmbientSetVolf(GetStackFloat(a0));
        return 1;
    }

    // _PLAY_SE(RS_STACKDATA *, int): it calls GetStackInt, GetPosition, GetStackFloat, SndSePlay.
    DC_FUNCTION(0x196090, "_PLAY_SE__FP12RS_STACKDATAi", int, _PLAY_SE, (int a0, int a1))
    {
        Frame<0x50> frame;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (a1 < 4)
        {
            int stackInt2 = -1;
            if (a1 == 2)
                stackInt2 = GetStackInt(n);
            SndSePlay(stackInt, stackInt2, 0);
            return 1;
        }
        GetPosition(n, frame + 0x40);
        int n2 = n + 24;
        Float stackFloat = -1.0f;
        Float stackFloat2 = -1.0f;
        if (a1 >= 5)
        {
            int n3 = n2;
            n2 = n3 + 8;
            stackFloat = GetStackFloat(n3);
        }
        if (a1 >= 6)
            stackFloat2 = GetStackFloat(n2);
        SndSePlay3(stackInt, frame + 0x40, stackFloat, stackFloat2);
        return 1;
    }

    // _STOP_SE(RS_STACKDATA *, int): it calls GetStackInt, SndSeStop.
    DC_FUNCTION(0x196190, "_STOP_SE__FP12RS_STACKDATAi", int, _STOP_SE, (int a0, int a1))
    {
        SndSeStop(GetStackInt(a0), 0);
        return 1;
    }

    // _SET_SE_VOL(RS_STACKDATA *, int): it calls GetStackInt, SndSetSeVol.
    DC_FUNCTION(0x1961d0, "_SET_SE_VOL__FP12RS_STACKDATAi", int, _SET_SE_VOL, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        SndSetSeVol(stackInt, GetStackInt(a0 + 8), 0);
        return 1;
    }

    // _PLAY_SPECIAL_SE(RS_STACKDATA *, int): it calls GetStackInt, SndSPSePlay.
    DC_FUNCTION(0x196280, "_PLAY_SPECIAL_SE__FP12RS_STACKDATAi", int, _PLAY_SPECIAL_SE, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        int stackInt2 = -1;
        if (a1 >= 2)
            stackInt2 = GetStackInt(n);
        SndSPSePlay(stackInt, stackInt2);
        return 1;
    }

    // _STOP_SPECIAL_SE(RS_STACKDATA *, int): it calls GetStackInt, SndSPSeStop.
    DC_FUNCTION(0x196300, "_STOP_SPECIAL_SE__FP12RS_STACKDATAi", int, _STOP_SPECIAL_SE, (int a0, int a1))
    {
        SndSPSeStop(GetStackInt(a0));
        return 1;
    }

    // _SET_SPECIAL_SE_VOL(RS_STACKDATA *, int): it calls GetStackInt, GetPosition, GetStackFloat, SndGetVolPan,
    // SndSetSPSeVolf, SndSetSPSePanf.
    DC_FUNCTION(0x196330, "_SET_SPECIAL_SE_VOL__FP12RS_STACKDATAi", int, _SET_SPECIAL_SE_VOL, (int a0, int a1))
    {
        Frame<0x60> frame;
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        GetPosition(n, frame + 0x40);
        int n2 = n + 24;
        Float stackFloat = 10.0f;
        Float stackFloat2 = 500.0f;
        if (a1 >= 5)
        {
            int n3 = n2;
            n2 = n3 + 8;
            stackFloat = GetStackFloat(n3);
        }
        if (a1 >= 6)
            stackFloat2 = GetStackFloat(n2);
        SndGetVolPan(frame + 0x58, frame + 0x5c, frame + 0x40, stackFloat, stackFloat2);
        SndSetSPSeVolf(stackInt, asFloat(Member(SetSpecialSeVolScriptFrame, volume, frame + 0x58)));
        SndSetSPSePanf(stackInt, asFloat(Member(SetSpecialSeVolScriptFrame, pan, frame + 0x5c)));
        return 1;
    }

    // _SOUND_OFF_COUNT(RS_STACKDATA *, int): it calls GetStackInt, EdSetSoundOffCount.
    DC_FUNCTION(0x196410, "_SOUND_OFF_COUNT__FP12RS_STACKDATAi", int, _SOUND_OFF_COUNT, (int a0, int a1))
    {
        edEventInfo().soundOffCount = GetStackInt(a0);
        if (int(edEventInfo().soundOffCount) >= 11)
            edEventInfo().soundOffCount = 10;
        EdSetSoundOffCount(edEventInfo().soundOffCount);
        return 1;
    }

    // _GET_V_ARG(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x196470, "_GET_V_ARG__FP12RS_STACKDATAi", int, _GET_V_ARG, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 4)
            return 0;
        int i = 0;
        for (;;)
        {
            if (i >= a1 - 1)
                return 1;
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            SetStack2(n2, asFloat(*Pointer<uint32_t>((i << 2) + ((stackInt << 4) + 0x1d3d590))));
            i++;
        }
    }

    // _GET_I_ARG(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x196520, "_GET_I_ARG__FP12RS_STACKDATAi", int, _GET_I_ARG, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 8)
            return 0;
        SetStack(n, Element(EdEventInfo, iArgs, uint32_t((stackInt << 2) + 0x1d3d5d0)));
        return 1;
    }

    // _GET_F_ARG(RS_STACKDATA *, int): it calls GetStackInt, SetStack.
    DC_FUNCTION(0x196590, "_GET_F_ARG__FP12RS_STACKDATAi", int, _GET_F_ARG, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackInt = GetStackInt(a0);
        if (stackInt < 0 || stackInt >= 8)
            return 0;
        SetStack(n, Element(EdEventInfo, fArgs, uint32_t((stackInt << 2) + 0x1d3d5f0)));
        return 1;
    }

    // _EB_INIT(RS_STACKDATA *, int): it calls GetStackFloat, EBInit.
    DC_FUNCTION(0x196600, "_EB_INIT__FP12RS_STACKDATAi", int, _EB_INIT, (int a0, int a1))
    {
        EBInit(GetStackFloat(a0));
        return 1;
    }

    // _EB_SET_MOTION(RS_STACKDATA *, int): it calls GetStackInt, GetChara, EBSetMotion.
    DC_FUNCTION(0x196630, "_EB_SET_MOTION__FP12RS_STACKDATAi", int, _EB_SET_MOTION, (int a0, int a1))
    {
        Frame<0x250> frame;
        if (a1 < 2)
            return 0;
        int n = a0 + 8;
        int chara = GetChara(GetStackInt(a0));
        int i = 0;
        for (;;)
        {
            if (i >= a1 - 1)
            {
                Pointer<EbSetMotionScriptFrame>(frame + 0)->motions[i] = -1;
                EBSetMotion(chara, frame + 0x50);
                return 1;
            }
            loopTurned();
            int n2 = n;
            n = n2 + 8;
            Pointer<EbSetMotionScriptFrame>(frame + 0)->motions[i] = GetStackInt(n2);
            i++;
        }
    }

    // _EB_SET_KEY(RS_STACKDATA *, int): it calls GetStackFloat, GetStackInt, EBSetKey.
    DC_FUNCTION(0x196700, "_EB_SET_KEY__FP12RS_STACKDATAi", int, _EB_SET_KEY, (int a0, int a1))
    {
        int n = a0 + 8;
        Float stackFloat = GetStackFloat(a0);
        int n2 = n + 8;
        int stackInt = GetStackInt(n);
        int stackInt2 = 0;
        if (a1 >= 3)
            stackInt2 = GetStackInt(n2);
        EBSetKey(stackFloat, stackInt, stackInt2);
        return 1;
    }

    // _EB_LOOP(RS_STACKDATA *, int): it calls EBLoop, SetStack.
    DC_FUNCTION(0x1967a0, "_EB_LOOP__FP12RS_STACKDATAi", int, _EB_LOOP, (int a0, int a1))
    {
        SetStack(a0, EBLoop());
        return 1;
    }

    // _EB_INTRO_START(RS_STACKDATA *, int): it calls EBInitIntro.
    DC_FUNCTION(0x1967e0, "_EB_INTRO_START__FP12RS_STACKDATAi", int, _EB_INTRO_START, (int a0, int a1))
    {
        EBInitIntro();
        return 1;
    }

    // _EB_INTRO_LOOP(RS_STACKDATA *, int): it calls EBIntroLoop, SetStack.
    DC_FUNCTION(0x196810, "_EB_INTRO_LOOP__FP12RS_STACKDATAi", int, _EB_INTRO_LOOP, (int a0, int a1))
    {
        SetStack(a0, EBIntroLoop());
        return 1;
    }

    // _EB_INTRO_END(RS_STACKDATA *, int): it calls EBExit.
    DC_FUNCTION(0x196850, "_EB_INTRO_END__FP12RS_STACKDATAi", int, _EB_INTRO_END, (int a0, int a1))
    {
        EBExit();
        return 1;
    }

    // _EB_DEBUG(RS_STACKDATA *, int): it calls GetStackInt, EBDebug.
    DC_FUNCTION(0x196880, "_EB_DEBUG__FP12RS_STACKDATAi", int, _EB_DEBUG, (int a0, int a1))
    {
        EBDebug(GetStackInt(a0));
        return 1;
    }

    // _EB_FINISH_SOUND(RS_STACKDATA *, int): it calls GetStackInt, EBFinishSound.
    DC_FUNCTION(0x1968b0, "_EB_FINISH_SOUND__FP12RS_STACKDATAi", int, _EB_FINISH_SOUND, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        EBFinishSound(stackInt, GetStackInt(a0 + 8));
        return 1;
    }

    // _LOAD_MAIN_CHARA(RS_STACKDATA *, int): it calls GetStackString, GetStackInt, EdLoadMainChara.
    DC_FUNCTION(0x196910, "_LOAD_MAIN_CHARA__FP12RS_STACKDATAi", int, _LOAD_MAIN_CHARA, (int a0, int a1))
    {
        int n = a0 + 8;
        int stackString = GetStackString(a0);
        int stackString2 = GetStackString(n);
        int stackInt = GetStackInt(n + 8);
        int n2 = 0;
        if (stackInt == 1)
            n2 = 0x1d1b360;
        EdLoadMainChara(stackString, stackString2, n2);
        return 1;
    }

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
    DC_FUNCTION(0x196b30, "_GOTO_FISHING__FP12RS_STACKDATAi", int, _GOTO_FISHING, (int a0, int a1))
    {
        Frame<0x40> frame;
        Pointer<CCharacter> chara(GetChara(-1));
        if (!chara)
            return 0;
        callAt<void>(Pointer<CCharacterVtbl>(chara->vtable)->getPositionPtr, int(chara.address), int(frame + 0x20));
        if (chara->rootFrame)
        {
            *Pointer<Quad>(frame + 0x30) = *Pointer<Quad>(0x269c40);
            int frame2 = CFrame_SearchFrame(chara->rootFrame, 0x29b130);
            if (frame2)
                CFrame_GetWorldPosition(frame2, frame + 0x20, frame + 0x30);
            FishLineInit(frame + 0x20);
        }
        edEventInfo().result = 11;
        return 1;
    }

    // _INIT_FISH(RS_STACKDATA *, int): it calls GetStackFloat, FishingInitFish.
    DC_FUNCTION(0x196c00, "_INIT_FISH__FP12RS_STACKDATAi", int, _INIT_FISH, (int a0, int a1))
    {
        Frame<0x30> frame;
        int n = a0 + 8;
        Member(BoxCorners, minX, frame + 0x20) = GetStackFloat(a0).bits;
        int n2 = frame + 0x24;
        Member(BoxCorners, minY, uint32_t(n2)) = 0;
        int n3 = n + 8;
        Member(BoxCorners, minZ, frame + 0x28) = GetStackFloat(n).bits;
        Pointer<BoxCorners>(frame + 0x10)->maxX = GetStackFloat(n3).bits;
        Member(BoxCorners, minY, uint32_t(n2)) = 0;
        Member(BoxCorners, maxZ, frame + 0x18) = GetStackFloat(n3 + 8).bits;
        FishingInitFish(frame + 0x10);
        return 1;
    }

    // _EXIT_FISHING(RS_STACKDATA *, int): it calls FishingExit.
    DC_FUNCTION(0x196c80, "_EXIT_FISHING__FP12RS_STACKDATAi", int, _EXIT_FISHING, (int a0, int a1))
    {
        FishingExit();
        return 1;
    }

    // _SET_FISHING_ESA(RS_STACKDATA *, int): it calls GetStackInt, FishingLoadEsa.
    DC_FUNCTION(0x196cb0, "_SET_FISHING_ESA__FP12RS_STACKDATAi", int, _SET_FISHING_ESA, (int a0, int a1))
    {
        int stackInt = GetStackInt(a0);
        FishingLoadEsa(stackInt, edEventInfo().itemFrames[0], 40);
        return 1;
    }
}
