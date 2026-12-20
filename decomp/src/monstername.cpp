// The monster name window (the battle's ClsMes showing a monster's name): MonsterNameInit sets the message
// object up (its window, text slots and buffers) and whether the name is drawn (on unless the battle's monster at
// 0x157B30's has its + 0x20 set); SetMonsterNameDrawFlag / GetMonsterNameDrawFlag set and read it; MonsterNameMake
// shows a monster's name (message 3000 + n, none for 0), MonsterNamePosSet centres it, MonsterNameDraw draws it
// while it is wholly on screen (else turns it off). The window, the flag and a second half cleared with it left
// guest RAM for the native world (world.h: monsterName...); the escape question shares the window
// (src/escapemsg.cpp).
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void SetMonsterNameDrawFlag(int on).
    DC_ROUTINE(0x20eb60, "SetMonsterNameDrawFlag__Fi", leaf, none)
    {
        world().monsterNameDraw = static_cast<int16_t>(call.ctx->r[4].uw[0]);
    }

    // short GetMonsterNameDrawFlag().
    DC_ROUTINE(0x20eb70, "GetMonsterNameDrawFlag__Fv", leaf, v0)
    {
        call.ctx->r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(world().monsterNameDraw));
    }

    // void MonsterNameInit(ClsMes *mes, short *text, uchar *colours): none given is printed (0x29E1A0). Else the
    // window 70 x 10, its state cleared (InitMesWinTbl), its slots emptied (10 at + 0x16E0, 8 at + 0x1708, 10 pairs
    // at + 0x1750), Preset(4), its kind 26, the colours, shown, the text and the system text (systemMesEntry's) set.
    DC_ROUTINE(0x20eb80, "MonsterNameInit__FP6ClsMesPsPUc", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20ebbc: goto out;
        case 0x20ec14: goto table;
        case 0x20ec44: goto slots1;
        case 0x20ec70: goto slots2;
        case 0x20ecc4: goto slots3;
        case 0x20ecf8: goto preset;
        case 0x20ed28: goto buffered;
        case 0x20ed38: goto system;
        case 0x20ed4c: goto monster;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        w.monsterNameMes = 0;
        if (r[18].ud[0] == 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(0x29e1a0);
            if (call.callGuest(8, 0x104698, 0x20ebbc)) // printf
                return;
            goto out;
        }
        w.monsterNameMes = r[18].uw[0];
        r[2].ud[0] = 0x46;
        DC_FIELD(ClsMes, cols, call.ram, r[18].uw[0]) = 0x46;
        r[2].ud[0] = 0xa;
        DC_FIELD(ClsMes, rows, call.ram, r[18].uw[0]) = 0xa;
        DC_FIELD(ClsMes, lineCount, call.ram, r[18].uw[0]) = 0;
        DC_FIELD(ClsMes, textWidthPx, call.ram, r[18].uw[0]) = 0;
        DC_FIELD(ClsMes, textHeightPx, call.ram, r[18].uw[0]) = 0;
        DC_FIELD(ClsMes, fade, call.ram, r[18].uw[0]) = 0;
        r[2].ud[0] = 1;
        DC_FIELD(ClsMes, fadeIn, call.ram, r[18].uw[0]) = 1;
        f[0] = DC_FIELD(ClsMes, textSpeedNormal, call.ram, r[18].uw[0]);
        DC_FIELD(ClsMes, textSpeed, call.ram, r[18].uw[0]) = f[0];
        DC_FIELD(ClsMes, pageEnd, call.ram, r[18].uw[0]) = 0;
        DC_FIELD(ClsMes, shownChars, call.ram, r[18].uw[0]) = 0;
        DC_FIELD(ClsMes, entriesDone, call.ram, r[18].uw[0]) = 0;
        DC_FIELD(ClsMes, pageStart, call.ram, r[18].uw[0]) = 0;
        DC_FIELD(ClsMes, pageLast, call.ram, r[18].uw[0]) = 0;
        if (call.callGuest(8, 0x14f590, 0x20ec14)) // ClsMes::InitMesWinTbl
            return;
    table:
        r[2].ud[0] = sx(DC_FIELD(ClsMes, clutNow, call.ram, r[18].uw[0]));
        DC_FIELD(ClsMes, clutDefault, call.ram, r[18].uw[0]) = r[2].uw[0];
        DC_FIELD(ClsMes, waitFrames, call.ram, r[18].uw[0]) = 0;
        DC_FIELD(ClsMes, pageFrames, call.ram, r[18].uw[0]) = 0;
        DC_FIELD(ClsMes, pageAutoFrames, call.ram, r[18].uw[0]) = 0;
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(ClsMes, mesId, call.ram, r[18].uw[0]) = 0xffffffff;
        r[2].ud[0] = 0x80;
        DC_FIELD(ClsMes, alpha, call.ram, r[18].uw[0]) = 0x80;
        r[4] = {};
        goto test1;
        for (;;)
        {
        slots1:
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx((r[4].uw[0] << 2) + r[18].uw[0]);
            DC_ELEMENT(ClsMes, textVars, call.ram, r[2].uw[0] + 0x16e0) = 0xffffffff;
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        test1:
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x20ec44))
                return;
        }
        r[3] = {};
        goto test2;
        for (;;)
        {
        slots2:
            r[2].ud[0] = sx((r[3].uw[0] << 2) + r[18].uw[0]);
            DC_ELEMENT(ClsMes, numbers, call.ram, r[2].uw[0] + 0x1708) = 0;
            r[3].ud[0] = sx(r[3].uw[0] + 1);
        test2:
            r[2].ud[0] = sd(r[3].ud[0]) < 8 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x20ec70))
                return;
        }
        DC_FIELD(ClsMes, number, call.ram, r[18].uw[0]) = 0;
        DC_FIELD(ClsMes, numberSigned, call.ram, r[18].uw[0]) = 0;
        r[2].ud[0] = 1;
        DC_FIELD(ClsMes, numberZero, call.ram, r[18].uw[0]) = 1;
        DC_FIELD(ClsMes, numberNarrow, call.ram, r[18].uw[0]) = 0;
        r[2].ud[0] = sx(0xffffffff);
        DC_FIELD(ClsMes, extraW, call.ram, r[18].uw[0]) = 0xffffffff;
        DC_FIELD(ClsMes, extraH, call.ram, r[18].uw[0]) = 0xffffffff;
        DC_FIELD(ClsMes, cursorLine, call.ram, r[18].uw[0]) = 0xffffffff;
        DC_FIELD(ClsMes, cursorY, call.ram, r[18].uw[0]) = 0;
        DC_FIELD(ClsMes, cursorOnly, call.ram, r[18].uw[0]) = 0;
        r[4] = {};
        goto test3;
        for (;;)
        {
        slots3:
            r[3].ud[0] = sx(0xffffffff);
            r[2].ud[0] = sx((r[4].uw[0] << 3) + r[18].uw[0]);
            DC_MEMBER(MesLinePos, x, call.ram, r[2].uw[0] + 0x1750) = 0xffffffff;
            DC_MEMBER(MesLinePos, y, call.ram, r[2].uw[0] + 0x1754) = 0xffffffff;
            r[4].ud[0] = sx(r[4].uw[0] + 1);
        test3:
            r[2].ud[0] = sd(r[4].ud[0]) < 10 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x20ecc4))
                return;
        }
        r[4].ud[0] = sx(w.monsterNameMes);
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x14da60, 0x20ecf8)) // ClsMes::Preset
            return;
    preset:
        r[3].ud[0] = 0x1a;
        DC_FIELD(ClsMes, fontTexture, call.ram, w.monsterNameMes) = 0x1a;
        DC_FIELD(ClsMes, glyphBuf, call.ram, w.monsterNameMes) = r[16].uw[0];
        r[3].ud[0] = 1;
        r[2].ud[0] = sx(w.monsterNameMes);
        DC_FIELD(ClsMes, maxRows, call.ram, r[2].uw[0]) = 1;
        r[4].ud[0] = sx(w.monsterNameMes);
        r[5] = r[17];
        if (call.callGuest(8, 0x14da00, 0x20ed28)) // ClsMes::SetBuff
            return;
    buffered:
        r[4].ud[0] = sx(w.monsterNameMes);
        r[5].ud[0] = sx(world().systemMesEntry);
        if (call.callGuest(8, 0x14da30, 0x20ed38)) // ClsMes::SetBuff_system
            return;
    system:
        r[2].ud[0] = 1;
        w.monsterNameDraw = 1;
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x20ed4c))
            return;
    monster:
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = 0 < sx(DC_FIELD(CSaveData, monsterNames, call.ram, r[2].uw[0])) ? 1 : 0;
            r[3].ud[0] = (r[3].ud[0] ^ 1) & 0xff;
            w.monsterNameDraw = static_cast<int16_t>(r[3].uw[0]);
        }
        w.monsterName2 = 0;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x20eb80, 0x20ebbc, 0x20ec14, 0x20ec44, 0x20ec70, 0x20ecc4, 0x20ecf8, 0x20ed28, 0x20ed38, 0x20ed4c);
    // void MonsterNameMake(int monster): the window's message 3000 + monster unless already (a mark of
    // MakeMesWin's), shown unless it is 3000 (none).
    DC_ROUTINE(0x20ed90, "MonsterNameMake__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x20edc8: goto made;
        default: break;
        }
        call.open(0x20, saves);
        r[5].ud[0] = sx(w.monsterNameMes);
        if (r[5].ud[0] == 0)
            goto out;
        r[16].ud[0] = sx(r[4].uw[0] + 0xbb8);
        r[3].ud[0] = sx(DC_FIELD(ClsMes, mesId, call.ram, r[5].uw[0]));
        if (r[3].ud[0] == r[16].ud[0])
            goto out;
        r[4] = r[5];
        r[5] = r[16];
        if (call.callGuest(8, 0x150550, 0x20edc8)) // ClsMes::MakeMesWin
            return;
    made:
        r[3].ud[0] = 0xbb8;
        if (r[16].ud[0] == 0xbb8)
        {
            r[3].ud[0] = sx(w.monsterNameMes);
            DC_FIELD(ClsMes, fitToText, call.ram, r[3].uw[0]) = 0;
            goto out;
        }
        r[4].ud[0] = 1;
        r[3].ud[0] = sx(w.monsterNameMes);
        DC_FIELD(ClsMes, fitToText, call.ram, r[3].uw[0]) = 1;
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x20ed90, 0x20edc8);

    // void MonsterNamePosSet(int x, int y): the window centred on x (half 7 x its columns left) at y rounded up to
    // even.
    DC_ROUTINE(0x20ee10, "MonsterNamePosSet__Fii", leaf, none)
    {
        auto &r = call.ctx->r;
        r[6].ud[0] = sx(world().monsterNameMes);
        if (r[6].ud[0] == 0)
            return;
        r[7].ud[0] = sx(DC_FIELD(ClsMes, cols, call.ram, r[6].uw[0]));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(sx((r[7].uw[0] << 3) - r[7].uw[0]) << 33) >> 33);
        DC_FIELD(ClsMes, x, call.ram, r[6].uw[0]) = r[4].uw[0] - r[3].uw[0];
        r[3].ud[0] = r[5].ud[0] & 1;
        if (sd(r[5].ud[0]) < 0 && r[3].ud[0] != 0)
            r[3].ud[0] = sx(r[3].uw[0] - 2);
        if (r[3].ud[0] != 0)
            r[5].ud[0] = sx(r[5].uw[0] + 1);
        r[3].ud[0] = sx(world().monsterNameMes);
        DC_FIELD(ClsMes, y, call.ram, r[3].uw[0]) = r[5].uw[0];
    }

    // void MonsterNameDraw(): with the window, drawn names and the config's (saveDataPtr's) + 0x20 clear, a name
    // shown: inside 34..620 x 30..408 with its height 10..250 it is drawn (cursor off, its textures sent again,
    // bilinear off, stepped); else the names are turned off.
    DC_ROUTINE(0x20ee70, "MonsterNameDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x20ee8c: goto flag;
        case 0x20eea8: goto config;
        case 0x20ef30: goto out;
        case 0x20ef50: goto reloaded;
        case 0x20ef5c: goto bilinear;
        case 0x20ef68: goto stepped;
        case 0x20ef74: goto out;
        default: break;
        }
        call.open(0x10, saves);
        r[3].ud[0] = sx(w.monsterNameMes);
        if (r[3].ud[0] == 0)
            goto out;
        if (call.callGuest(8, 0x20eb70, 0x20ee8c)) // GetMonsterNameDrawFlag
            return;
    flag:
        if (r[2].ud[0] == 0)
            goto out;
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b30, 0x20eea8)) // CSaveData::GetConfigData
            return;
    config:
    {
        r[3].ud[0] = sx(DC_FIELD(CSaveData, monsterNames, call.ram, r[2].uw[0]));
        if (r[3].ud[0] != 0)
            goto out;
        r[4].ud[0] = sx(w.monsterNameMes);
        r[3].ud[0] = sx(DC_FIELD(ClsMes, mesId, call.ram, r[4].uw[0]));
        if (sd(r[3].ud[0]) < 0)
            goto out;
        r[3].ud[0] = sx(DC_FIELD(ClsMes, cols, call.ram, r[4].uw[0]));
        r[2].ud[0] = sx(DC_FIELD(ClsMes, cellW, call.ram, r[4].uw[0]));
        r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[3].ud[0] = sx(r[2].uw[0] + 0x20);
        r[5].ud[0] = sx(DC_FIELD(ClsMes, x, call.ram, r[4].uw[0]));
        // The range checks one by one, as the original leaves r1 and r2 at the first that fails.
        const auto test = [&](int reg, bool c) {
            r[reg].ud[0] = c ? 1 : 0;
            return c;
        };
        bool shown = false;
        if (!test(2, sd(r[5].ud[0]) < 34) && test(1, sd(r[5].ud[0]) < 621))
        {
            r[5].ud[0] = sx(DC_FIELD(ClsMes, y, call.ram, r[4].uw[0]));
            if (!test(2, sd(r[5].ud[0]) < 30) && test(1, sd(r[5].ud[0]) < 409) && test(1, sd(r[3].ud[0]) < 251) &&
                !test(1, sd(r[3].ud[0]) < 10))
                shown = true;
        }
        if (!shown)
        {
            r[4] = {};
            if (call.callGuest(8, 0x20eb60, 0x20ef30)) // SetMonsterNameDrawFlag
                return;
            goto out;
        }
    }
        r[2].ud[0] = sx(0xffffffffu);
        DC_FIELD(ClsMes, cursorLine, call.ram, r[4].uw[0]) = 0xffffffff;
        r[2].ud[0] = sx(w.monsterNameMes);
        r[4].ud[0] = sx(DC_FIELD(ClsMes, fontTexture, call.ram, r[2].uw[0]));
        if (call.callGuest(8, 0x22d0e0, 0x20ef50)) // MenuTextureReload
            return;
    reloaded:
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x20ef5c)) // setbilinear
            return;
    bilinear:
        r[4].ud[0] = sx(w.monsterNameMes);
        if (call.callGuest(8, 0x14dd90, 0x20ef68)) // ClsMes::Step
            return;
    stepped:
        r[4].ud[0] = sx(w.monsterNameMes);
        if (call.callGuest(8, 0x153310, 0x20ef74)) // ClsMes::DrawMesWin
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x20ee70, 0x20ee8c, 0x20eea8, 0x20ef30, 0x20ef50, 0x20ef5c, 0x20ef68, 0x20ef74);
}
