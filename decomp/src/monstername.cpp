// The monster name window (the battle's ClsMes showing a monster's name): MonsterNameInit sets the message
// object up (its window, text slots and buffers) and whether the name is drawn (on unless the battle's monster at
// 0x157B30's has its + 0x20 set); SetMonsterNameDrawFlag / GetMonsterNameDrawFlag set and read it; MonsterNameMake
// shows a monster's name (message 3000 + n, none for 0), MonsterNamePosSet centres it, MonsterNameDraw draws it
// while it is wholly on screen (else turns it off). The window, the flag and a second half cleared with it left
// guest RAM for the native world (world.h: monsterName...); the escape question shares the window
// (src/escapemsg.cpp).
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void SetMonsterNameDrawFlag(int on).
    DC_FUNCTION(0x20eb60, "SetMonsterNameDrawFlag__Fi", void, SetMonsterNameDrawFlag, (int on))
    {
        world().monsterNameDraw = on;
    }

    // short GetMonsterNameDrawFlag().
    DC_FUNCTION(0x20eb70, "GetMonsterNameDrawFlag__Fv", int, GetMonsterNameDrawFlag, ())
    {
        return world().monsterNameDraw;
    }

    // void MonsterNameInit(ClsMes *mes, short *text, uchar *colours): none given is printed (0x29E1A0). Else the
    // window 70 x 10, its state cleared (InitMesWinTbl), its slots emptied (10 at + 0x16E0, 8 at + 0x1708, 10 pairs
    // at + 0x1750), Preset(4), its kind 26, the colours, shown, the text and the system text (systemMesEntry's) set.
    DC_FUNCTION(0x20eb80, "MonsterNameInit__FP6ClsMesPsPUc", void, MonsterNameInit, (Pointer<ClsMes> mes, int text, int colours))
    {
        World &w = world();
        w.monsterNameMes = 0;
        if (!mes)
        {
            printf(int(0x29e1a0), text, colours);
            return;
        }
        w.monsterNameMes = mes.address;
        mes->cols = 70;
        mes->rows = 10;
        mes->lineCount = 0;
        mes->textWidthPx = 0;
        mes->textHeightPx = 0;
        mes->fade = 0;
        mes->fadeIn = 1;
        mes->textSpeed = mes->textSpeedNormal;
        mes->pageEnd = 0;
        mes->shownChars = 0;
        mes->entriesDone = 0;
        mes->pageStart = 0;
        mes->pageLast = 0;
        ClsMes_InitMesWinTbl(mes);
        mes->clutDefault = mes->clutNow;
        mes->waitFrames = 0;
        mes->pageFrames = 0;
        mes->pageAutoFrames = 0;
        mes->mesId = -1;
        mes->alpha = 128;
        for (int i = 0; turn(i < 10); i++)
            mes->textVars[i] = -1;
        for (int i2 = 0; turn(i2 < 8); i2++)
            mes->numbers[i2] = 0;
        mes->number = 0;
        mes->numberSigned = 0;
        mes->numberZero = 1;
        mes->numberNarrow = 0;
        mes->extraW = -1;
        mes->extraH = -1;
        mes->cursorLine = -1;
        mes->cursorY = 0;
        mes->cursorOnly = 0;
        for (int i3 = 0; turn(i3 < 10); i3++)
        {
            int n = (i3 << 3) + mes.address;
            Pointer<MesLinePos>(n + 5968)->x = -1;
            Member(MesLinePos, y, uint32_t(n + 5972)) = -1;
        }
        ClsMes_Preset(w.monsterNameMes, 4);
        Pointer<ClsMes>(w.monsterNameMes)->fontTexture = 26;
        Pointer<ClsMes>(w.monsterNameMes)->glyphBuf = colours;
        Pointer<ClsMes>(w.monsterNameMes)->maxRows = 1;
        ClsMes_SetBuff(w.monsterNameMes, text);
        ClsMes_SetBuff_system(w.monsterNameMes, w.systemMesEntry);
        w.monsterNameDraw = 1;
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        if (configData)
            w.monsterNameDraw = (configData->monsterNames != 0 ^ 1) & 255;
        w.monsterName2 = 0;
    }
    // void MonsterNameMake(int monster): the window's message 3000 + monster unless already (a mark of
    // MakeMesWin's), shown unless it is 3000 (none).
    DC_FUNCTION(0x20ed90, "MonsterNameMake__Fi", void, MonsterNameMake, (int monster))
    {
        World &w = world();
        Pointer<ClsMes> monsterNameMes(w.monsterNameMes);
        if (!monsterNameMes)
            return;
        int n = monster + 3000;
        if (monsterNameMes->mesId == n)
            return;
        ClsMes_MakeMesWin(monsterNameMes, n);
        if (n == 3000)
        {
            Pointer<ClsMes>(w.monsterNameMes)->fitToText = 0;
            return;
        }
        Pointer<ClsMes>(w.monsterNameMes)->fitToText = 1;
    }

    // void MonsterNamePosSet(int x, int y): the window centred on x (half 7 x its columns left) at y rounded up to
    // even.
    DC_FUNCTION(0x20ee10, "MonsterNamePosSet__Fii", void, MonsterNamePosSet, (int x, int y))
    {
        World &w = world();
        Pointer<ClsMes> monsterNameMes(w.monsterNameMes);
        if (!monsterNameMes)
            return;
        int cols = monsterNameMes->cols;
        monsterNameMes->x = x - int(int64_t(uint64_t(cols * 7) << 33) >> 33);
        int i = y & 1;
        if (y < 0 && i)
            i -= 2;
        if (i)
            y++;
        Pointer<ClsMes>(w.monsterNameMes)->y = y;
    }

    // void MonsterNameDraw(): with the window, drawn names and the config's (saveDataPtr's) + 0x20 clear, a name
    // shown: inside 34..620 x 30..408 with its height 10..250 it is drawn (cursor off, its textures sent again,
    // bilinear off, stepped); else the names are turned off.
    DC_FUNCTION(0x20ee70, "MonsterNameDraw__Fv", void, MonsterNameDraw, ())
    {
        World &w = world();
        if (!w.monsterNameMes)
            return;
        if (!GetMonsterNameDrawFlag())
            return;
        Pointer<CSaveData> configData(CSaveData_GetConfigData(w.saveDataPtr));
        if (configData->monsterNames)
            return;
        Pointer<ClsMes> monsterNameMes(w.monsterNameMes);
        if (int(monsterNameMes->mesId) < 0)
            return;
        int n = monsterNameMes->cellW * monsterNameMes->cols + 32;
        int x = monsterNameMes->x;
        bool c = false;
        if (x >= 34 && x < 621)
        {
            int y = monsterNameMes->y;
            if (y >= 30 && y < 409 && n < 251 && n >= 10)
                c = true;
        }
        if (!c)
        {
            SetMonsterNameDrawFlag(0);
            return;
        }
        monsterNameMes->cursorLine = -1;
        MenuTextureReload(Pointer<ClsMes>(w.monsterNameMes)->fontTexture);
        setbilinear(0);
        ClsMes_Step(w.monsterNameMes);
        ClsMes_DrawMesWin(w.monsterNameMes);
    }
}
