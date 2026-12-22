// The debug start menu (MenuLoop): "Dark Cloud Ver2.17 2001/05/11" and nine rows (0x251F50's names: game start,
// a town e01..e05, a dungeon floor, the interior, dungeon and opening starts, an event, the memory card's slot, the
// language), moved through with the pad and printed with the debug font (its text at 0x1CE735C, its length at
// 0x1CE7358, drawn through GetVif1Packet's packet, ReloadTexture and CDebugFont::Draw, which the port runs natively).
// Its cursor, the town, the floor, the event and its first-call byte are native (world.h: debugMenu...), as are the
// memory card's slot (saveMenuMode) and main's mode and floor it sets (mainMode, mainSubMap); the language (gp -
// 0x7968) and main's map word (mapNo) stay in guest RAM; its dungeon word is native (mainDungeon).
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // int MenuLoop(): one frame of the debug start menu. The first call puts the cursor on game start. The rows are
    // counted (to the empty name); the pad moves the cursor (down 0x4000, up 0x1000, kept on the rows) and the row's
    // value: the town (0x2000 / 0x8000 one, 0..4), the floor (and 8 / 4 ten, wrapping 0..98), the event (0..2,
    // wrapping), the memory card (0..3, wrapping), the language (0..6, kept). The text (the version, then each row
    // with its "> " or blank mark from gp - 0x7958) is printed and drawn. With 0x20 or 0x10 down (debugMenuPickedAlt: 0x10)
    // the row is picked: the auto repeat off, two words -1 (mainOldMap, gp - 0x7960), the row's mode (0x251F80's) and
    // the next state 2: the town's map or the floor plus 11 as the map, the event's map jump (0x251FA8 / 0x251FB8's
    // pair), the memory card (state 13), or by the mode 200 (state 9), 800 (the title: state 1, the counter at gp -
    // 0x72D8 counted, "title" copied to 0x1CBC440) or 400 (state 5). 1 when picked, else 0.
    DC_ROUTINE(0x141e60, "MenuLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        constexpr uint32_t kFont = 0x1ce7340, kNames = 0x251f50, kSprintf = 0x105058;
        // The pad's keys, by the value they change (0 the cursor, 1 the town, 2 the floor, 3 the event, 4 the memory
        // card, 5 the language), the button, the change and the call's return.
        struct Key
        {
            int value;
            uint32_t bit;
            int32_t delta;
            uint32_t ret;
        };
        static constexpr Key kKeys[] = {
            {0, 0x4000, 1, 0x141edc}, {0, 0x1000, -1, 0x141f04}, {1, 0x2000, 1, 0x141f64}, {1, 0x8000, -1, 0x141f8c},
            {2, 0x2000, 1, 0x141fec}, {2, 0x8000, -1, 0x142014}, {2, 8, 10, 0x14203c},     {2, 4, -10, 0x142064},
            {3, 0x2000, 1, 0x1420c4}, {3, 0x8000, -1, 0x1420ec}, {3, 8, 10, 0x142114},     {3, 4, -10, 0x14213c},
            {4, 0x2000, 1, 0x14219c}, {4, 0x8000, -1, 0x1421c4}, {5, 0x2000, 1, 0x142224}, {5, 0x8000, -1, 0x14224c}};
        constexpr int kKeyCount = sizeof(kKeys) / sizeof(kKeys[0]);
        int k = 0;
        const auto value = [&](int which) -> int32_t & {
            switch (which)
            {
            case 0: return w.debugMenuCursor;
            case 1: return w.debugMenuTown;
            case 2: return w.debugMenuFloor;
            case 3: return w.debugMenuEvent;
            case 4: return w.saveMenuMode;
            default: return reinterpret_cast<int32_t &>(world().languageCode);
            }
        };
        const auto cursor = [&] { return static_cast<uint32_t>(w.debugMenuCursor); };
        // CGamePad::Down(the pad, bit).
        const auto down = [&](uint32_t bit, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(0x1cbc540);
            r[5].ud[0] = bit;
            return call.callGuest(8, 0x12b870, ret);
        };
        // The text's end: r[reg] = the font + its length.
        const auto end = [&](int reg) {
            r[1].ud[0] = 0x1ce0000;
            r[3].ud[0] = sx(menuDebugFont(call.ram).textLen);
            r[2].ud[0] = 0x1ce0000;
            r[2].ud[0] = sx(kFont);
            r[reg].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        };
        // The length grown by sprintf's count.
        const auto grow = [&] {
            r[1].ud[0] = 0x1ce0000;
            r[3].ud[0] = sx(menuDebugFont(call.ram).textLen);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            menuDebugFont(call.ram).textLen = r[2].uw[0];
        };
        // The mark's place for row (r2 = 4 when it is the cursor's, then + sp).
        const auto mark = [&](uint32_t row) {
            r[2].ud[0] = (row ^ cursor()) == 0 ? 1 : 0;
            r[2].ud[0] = sx(r[2].uw[0] << 2);
        };
        // The memory card's (6 + 1) and the language's (6 + 2) rows' text but their value.
        const auto lastRow = [&](uint32_t add) {
            end(5);
            r[4].ud[0] = sx(r[16].uw[0] + add);
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = sx(kNames);
            r[3].ud[0] = sx(r[2].uw[0] + (r[4].uw[0] << 2));
            mark(r[4].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[4].ud[0] = sx(r[5].uw[0] + 0x1c);
            r[5].ud[0] = sx(word(call, r[3].uw[0]));
            r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
        };
        for (const Key &key : kKeys)
        {
            if (key.ret == call.from)
                goto keyDone;
            ++k;
        }
        switch (call.from)
        {
        case 0x141e98: goto count;
        case 0x1422b0: goto banner;
        case 0x14230c: goto row0;
        case 0x142368: goto row1;
        case 0x1423c4: goto row2;
        case 0x1423e4: goto row;
        case 0x142438: goto rowDone;
        case 0x1424ac: goto row6;
        case 0x142514: goto row7;
        case 0x14257c: goto row8;
        case 0x142598: goto packet;
        case 0x1425b0: goto reloaded;
        case 0x1425c0: goto drawn;
        case 0x1425d4: goto confirm;
        case 0x1425f0: goto cancel;
        case 0x142610: goto which;
        case 0x14263c: goto repeatOff;
        case 0x1426d4: goto picked;
        case 0x142758: goto titled;
        default: break;
        }
        call.open(0x30, saves);
        r[1].ud[0] = 0x1ce0000;
        menuDebugFont(call.ram).textLen = 0;
        r[16] = {};
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.debugMenuStarted)));
        if (r[2].ud[0] == 0)
        {
            w.debugMenuCursor = 0;
            r[2].ud[0] = 1;
            w.debugMenuStarted = 1;
        }
        goto countTest;
        for (;;)
        {
        count:
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        countTest:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = sx(kNames);
            r[2].ud[0] = sx(word(call, r[2].uw[0] + r[3].uw[0]));
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0]}));
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x141e98))
                return;
        }
        r[3].ud[0] = sx(call.sp() + 0x28);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x7958)};
        *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
        k = 0;
    keyRun:
        if (down(kKeys[k].bit, kKeys[k].ret))
            return;
    keyDone:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(value(kKeys[k].value) + kKeys[k].delta));
            value(kKeys[k].value) = static_cast<int32_t>(r[2].uw[0]);
        }
        ++k;
        if (k < kKeyCount && kKeys[k].value == kKeys[k - 1].value)
            goto keyRun;
        switch (kKeys[k - 1].value)
        {
        case 0:
            r[2].ud[0] = sx(cursor());
            if (sd(r[2].ud[0]) < 0)
                w.debugMenuCursor = 0;
            r[2].ud[0] = sd(sx(cursor())) < sd(r[16].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(r[16].uw[0] - 1);
                w.debugMenuCursor = static_cast<int32_t>(r[2].uw[0]);
            }
            goto town;
        case 1:
            r[2].ud[0] = sx(static_cast<uint32_t>(w.debugMenuTown));
            if (sd(r[2].ud[0]) < 0)
                w.debugMenuTown = 0;
            r[2].ud[0] = sx(static_cast<uint32_t>(w.debugMenuTown));
            r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 4;
                w.debugMenuTown = 4;
            }
            goto floor;
        case 2:
            r[2].ud[0] = sx(static_cast<uint32_t>(w.debugMenuFloor));
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = 0x62;
                w.debugMenuFloor = 0x62;
            }
            r[2].ud[0] = sx(static_cast<uint32_t>(w.debugMenuFloor));
            r[1].ud[0] = sd(r[2].ud[0]) < 99 ? 1 : 0;
            if (r[1].ud[0] == 0)
                w.debugMenuFloor = 0;
            goto event;
        case 3:
            r[2].ud[0] = sx(static_cast<uint32_t>(w.debugMenuEvent));
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = 2;
                w.debugMenuEvent = 2;
            }
            r[2].ud[0] = sx(static_cast<uint32_t>(w.debugMenuEvent));
            r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
            if (r[1].ud[0] == 0)
                w.debugMenuEvent = 0;
            goto card;
        case 4:
            r[2].ud[0] = sx(w.saveMenuMode);
            if (sd(r[2].ud[0]) < 0)
            {
                r[2].ud[0] = 3;
                w.saveMenuMode = 3;
            }
            r[2].ud[0] = sx(w.saveMenuMode);
            r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
                w.saveMenuMode = 0;
            goto language;
        default:
            r[2].ud[0] = sx(world().languageCode);
            if (sd(r[2].ud[0]) < 0)
                world().languageCode = 0;
            r[2].ud[0] = sx(world().languageCode);
            r[1].ud[0] = sd(r[2].ud[0]) < 7 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 6;
                world().languageCode = 6;
            }
            goto draw;
        }
    town:
        k = 2;
        goto rowTest;
    floor:
        k = 4;
        goto rowTest;
    event:
        k = 8;
        goto rowTest;
    card:
        k = 12;
        goto rowTest;
    language:
        k = 14;
    rowTest: // the row's keys when the cursor is on it (rows 1, 2, 6, 7, 8), else the next row's test
        r[3].ud[0] = sx(cursor());
        r[2].ud[0] = k == 2 ? 1 : k == 4 ? 2 : k == 8 ? 6 : k == 12 ? 7 : 8;
        if (r[3].ud[0] == r[2].ud[0])
            goto keyRun;
        switch (k)
        {
        case 2: goto floor;
        case 4: goto event;
        case 8: goto card;
        case 12: goto language;
        default: break;
        }
    draw:
        end(2);
        r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x299540); // "Dark Cloud Ver2.17 2001/05/11\n"
        if (call.callGuest(8, kSprintf, 0x1422b0))
            return;
    banner:
        grow();
        end(4);
        mark(0);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[4].ud[0] = sx(r[4].uw[0] + 0x1c);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x299560); // "%s%s\n"
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x28));
        r[1].ud[0] = 0x250000;
        r[7].ud[0] = sx(word(call, kNames));
        if (call.callGuest(8, kSprintf, 0x14230c))
            return;
    row0:
        grow();
        end(4);
        mark(1);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(static_cast<uint32_t>(w.debugMenuTown));
        r[7].ud[0] = sx(r[2].uw[0] + 1);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1c);
        r[1].ud[0] = 0x250000;
        r[5].ud[0] = sx(word(call, kNames + 4));
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x28));
        if (call.callGuest(8, kSprintf, 0x142368))
            return;
    row1:
        grow();
        end(4);
        mark(2);
        r[3].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(static_cast<uint32_t>(w.debugMenuFloor));
        r[7].ud[0] = sx(r[2].uw[0] + 1);
        r[4].ud[0] = sx(r[4].uw[0] + 0x1c);
        r[1].ud[0] = 0x250000;
        r[5].ud[0] = sx(word(call, kNames + 8));
        r[6].ud[0] = sx(word(call, r[3].uw[0] + 0x28));
        if (call.callGuest(8, kSprintf, 0x1423c4))
            return;
    row2:
        grow();
        r[16].ud[0] = 3;
        goto rowLoopTest;
        for (;;)
        {
        row:
            end(4);
            mark(r[16].uw[0]);
            r[6].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = sx(kNames);
            r[3].ud[0] = sx(r[2].uw[0] + (r[16].uw[0] << 2));
            r[4].ud[0] = sx(r[4].uw[0] + 0x1c);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x299560);
            r[6].ud[0] = sx(word(call, r[6].uw[0] + 0x28));
            r[7].ud[0] = sx(word(call, r[3].uw[0]));
            if (call.callGuest(8, kSprintf, 0x142438))
                return;
        rowDone:
            grow();
            r[16].ud[0] = sx(r[16].uw[0] + 1);
        rowLoopTest:
            r[2].ud[0] = sd(r[16].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1423e4))
                return;
        }
        end(4);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = sx(kNames);
        r[3].ud[0] = sx(r[2].uw[0] + (r[16].uw[0] << 2));
        mark(r[16].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[4].ud[0] = sx(r[4].uw[0] + 0x1c);
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x28));
        r[7].ud[0] = sx(static_cast<uint32_t>(w.debugMenuEvent));
        if (call.callGuest(8, kSprintf, 0x1424ac))
            return;
    row6:
        grow();
        lastRow(1);
        r[7].ud[0] = sx(w.saveMenuMode);
        if (call.callGuest(8, kSprintf, 0x142514))
            return;
    row7:
        grow();
        lastRow(2);
        r[7].ud[0] = sx(world().languageCode);
        if (call.callGuest(8, kSprintf, 0x14257c))
            return;
    row8:
        grow();
        if (call.callGuest(8, 0x12e280, 0x142598)) // GetVif1Packet
            return;
    packet:
        r[3].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(0x1c75870);
        r[5] = r[2];
        r[6] = {};
        if (call.callGuest(8, 0x133070, 0x1425b0)) // CTextureManager::ReloadTexture
            return;
    reloaded:
        r[2].ud[0] = 0x1ce0000;
        r[4].ud[0] = sx(kFont);
        if (call.callGuest(8, 0x13df40, 0x1425c0)) // CDebugFont::Draw
            return;
    drawn:
        if (down(0x20, 0x1425d4))
            return;
    confirm:
        if (r[2].ud[0] == 0)
        {
            if (down(0x10, 0x1425f0))
                return;
        cancel:
            if (r[2].ud[0] == 0)
            {
                r[2] = {};
                goto out;
            }
        }
        w.debugMenuPickedAlt = 0;
        if (down(0x10, 0x142610))
            return;
    which:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            w.debugMenuPickedAlt = 1;
        }
        r[2].ud[0] = sx(0xffffffff);
        w.mainOldMap = static_cast<int32_t>(r[2].uw[0]);
        world().nextMapNo = r[2].uw[0];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(0x1cbc540);
        if (call.callGuest(8, 0x12b8f0, 0x14263c)) // CGamePad::AutoRepeatOff
            return;
    repeatOff:
        r[4].ud[0] = sx(cursor());
        r[3].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = sx(0x251f80u + r[3].uw[0]);
        world().mainDungeon = word(call, r[2].uw[0]);
        r[2].ud[0] = 2;
        w.mainMode = 2;
        r[2].ud[0] = 1;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(w.debugMenuTown));
            world().mainDungeon = r[2].uw[0];
            w.mainSubMap = r[2].uw[0];
        }
        r[2].ud[0] = 2;
        if (r[4].ud[0] == r[2].ud[0])
        {
            world().mainDungeon = static_cast<uint32_t>(w.debugMenuFloor) + 0xb;
            r[2].ud[0] = sx(world().mainDungeon);
            w.mainSubMap = r[2].uw[0];
        }
        r[2].ud[0] = 6;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(static_cast<uint32_t>(w.debugMenuEvent) << 2);
            r[2].ud[0] = 0x250000;
            r[3].ud[0] = sx(0x251fa8u + r[4].uw[0]);
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = sx(0x251fb8u + r[4].uw[0]);
            r[4].ud[0] = sx(word(call, r[3].uw[0]));
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            if (call.callGuest(8, 0x141d30, 0x1426d4)) // MapJump
                return;
        }
        else
        {
            r[2].ud[0] = 7;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0xd;
                w.mainMode = 0xd;
                goto picked;
            }
            r[3].ud[0] = sx(world().mainDungeon);
            world().mapNo = r[3].uw[0];
            r[2].ud[0] = 0xc8;
            if (r[3].ud[0] == r[2].ud[0])
            {
                world().mainDungeon = 0;
                r[2].ud[0] = 9;
                w.mainMode = 9;
            }
            r[3].ud[0] = sx(world().mainDungeon);
            r[2].ud[0] = 0x320;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(world().mapNo);
                world().mapNo = r[2].uw[0] + 1;
                world().mainDungeon = 0;
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = sx(0x1cbc440);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = sx(0x2993e0); // "title"
                if (call.callGuest(8, 0x105568, 0x142758)) // strcpy
                    return;
            }
            else
            {
                goto last;
            }
        titled:
            r[2].ud[0] = 1;
            w.mainMode = 1;
        last:
            r[3].ud[0] = sx(world().mainDungeon);
            r[2].ud[0] = 0x190;
            if (r[3].ud[0] == r[2].ud[0])
            {
                world().mainDungeon = 0;
                r[2].ud[0] = 5;
                w.mainMode = 5;
            }
        }
    picked:
        r[2].ud[0] = 1;
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x141e60, 0x141e98, 0x141edc, 0x141f04, 0x141f64, 0x141f8c, 0x141fec, 0x142014, 0x14203c, 0x142064,
               0x1420c4, 0x1420ec, 0x142114, 0x14213c, 0x14219c, 0x1421c4, 0x142224, 0x14224c, 0x1422b0, 0x14230c,
               0x142368, 0x1423c4, 0x1423e4, 0x142438, 0x1424ac, 0x142514, 0x14257c, 0x142598, 0x1425b0, 0x1425c0,
               0x1425d4, 0x1425f0, 0x142610, 0x14263c, 0x1426d4, 0x142758);

    // int DebugInfomationIF(): the debug information's keys: its page (debugInfoPage) and the switches.
    DC_FUNCTION(0x1b47c0, "DebugInfomationIF__Fv", int, DebugInfomationIF, ())
    {
        World &w = world();
        if (CGamePad_Down(0x1cbc540, 1024))
        {
            w.debugStatus.page = 0;
            CGamePad_AutoRepeatOff(0x1cbc540);
            CGamePad_MenuModeOff(0x1cbc540);
            return 1;
        }
        if (CGamePad_Down(0x1cbc540, 16) && Element(DebugInfoPages, codes, uint32_t((w.debugInfoPage << 2) + 0x26b0e0)) == 90)
        {
            w.debugStatus.page = 0;
            w.debugStatus.setting30 = 1;
            CGamePad_AutoRepeatOff(0x1cbc540);
            CGamePad_MenuModeOff(0x1cbc540);
            return 40;
        }
        if (CGamePad_Down(0x1cbc540, 32))
        {
            int codes = Element(DebugInfoPages, codes, uint32_t((w.debugInfoPage << 2) + 0x26b0e0));
            if (codes == 140)
            {
                w.debugStatus.page = 0;
                CGamePad_AutoRepeatOff(0x1cbc540);
                CGamePad_MenuModeOff(0x1cbc540);
                int dunEventMan = w.dunEventMan;
                for (int i = 0; turn(i < 96); i++)
                {
                    int n = dunEventMan + (i << 6);
                    Pointer<CDungeonEventData>(n + 4096)->event = 0;
                    Member(CDungeonEventData, active, uint32_t(n + 4148)) = 0;
                    Member(CDungeonEventData, used, uint32_t(n + 4152)) = 0;
                    Member(CDungeonEventData, word30, uint32_t(n + 4144)) = 0;
                    Member(CDungeonEventData, word3C, uint32_t(n + 4156)) = -1;
                }
                printf(int(0x29bae8), int(CDungeonMap_SetCharaDoor(w.nowDngMap, w.debugStatus.setting4C)));
                Pointer<DngMap> nowDngMap(w.nowDngMap);
                for (int i2 = 0; turn(i2 < 48); i2++)
                {
                    int n2 = i2 * 80 + nowDngMap.address;
                    Member(DngEvent, kind, uint32_t(n2 + 36184)) = -1;
                    Member(DngEvent, word2C, uint32_t(n2 + 36220)) = 0;
                }
                for (int i3 = 0; turn(i3 < 24); i3++)
                {
                    int n3 = (i3 << 6) + nowDngMap.address;
                    Pointer<DngTreasureBox>(n3 + 46688)->used = 0;
                    Member(DngTreasureBox, angle, uint32_t(n3 + 46732)) = 0;
                    Member(DngTreasureBox, itemTrap, uint32_t(n3 + 46736)) = 0;
                }
                nowDngMap->treasureBoxCount = 0;
                for (int i4 = 0; turn(i4 < 8); i4++)
                    Member(DngAtlaBall, active, uint32_t((i4 << 5) + nowDngMap.address + 48276)) = 0;
                nowDngMap->atlaBallCount = 0;
                int i5 = 0;
                for (;;)
                {
                    if (i5 >= 4)
                    {
                        Pointer<DngMap> nowDngMap2(w.nowDngMap);
                        CDungeonEventMan_SetupEvent(w.dunEventMan, nowDngMap2, nowDngMap2->mapNumber);
                        return 140;
                    }
                    loopTurned();
                    Member(DngRoomLink, boxSet, uint32_t(i5 * 24 + nowDngMap.address + 48540)) = 0;
                    i5++;
                }
            }
            if (codes != 130)
            {
                if (codes == 120)
                {
                    w.debugStatus.page = 0;
                    CGamePad_AutoRepeatOff(0x1cbc540);
                    CGamePad_MenuModeOff(0x1cbc540);
                    return 120;
                }
                if (codes == 90)
                {
                    w.debugStatus.page = 0;
                    w.debugStatus.setting30 = 0;
                    CGamePad_AutoRepeatOff(0x1cbc540);
                    CGamePad_MenuModeOff(0x1cbc540);
                    return 90;
                }
                if (codes == 80)
                {
                    w.debugStatus.page = 0;
                    CGamePad_AutoRepeatOff(0x1cbc540);
                    CGamePad_MenuModeOff(0x1cbc540);
                    return 80;
                }
                if (codes == 100)
                {
                    w.debugStatus.page = 0;
                    CGamePad_AutoRepeatOff(0x1cbc540);
                    CGamePad_MenuModeOff(0x1cbc540);
                    return 100;
                }
                if (codes == 60)
                {
                    w.debugStatus.page = 0;
                    CGamePad_AutoRepeatOff(0x1cbc540);
                    CGamePad_MenuModeOff(0x1cbc540);
                    return 60;
                }
                if (codes == 40)
                {
                    w.debugStatus.page = 0;
                    CGamePad_AutoRepeatOff(0x1cbc540);
                    CGamePad_MenuModeOff(0x1cbc540);
                    return 40;
                }
            }
            else
                SndSePlay(w.debugStatus.setting48, -1, 0);
        }
        int i6;
        for (i6 = 0; turn(Element(DebugInfoPages, codes, uint32_t((i6 << 2) + 0x26b0e0)) != 0xffffffff); i6++)
        {
        }
        if (!w.debugStatus.setting08)
        {
            if (CGamePad_Down(0x1cbc540, 16384))
            {
                int debugInfoPage = w.debugInfoPage;
                if (debugInfoPage == i6 - 1)
                    w.debugInfoPage = 0;
                else
                    w.debugInfoPage = debugInfoPage + 1;
            }
            if (CGamePad_Down(0x1cbc540, 4096))
            {
                int debugInfoPage2 = w.debugInfoPage;
                if (!debugInfoPage2)
                    w.debugInfoPage = i6 - 1;
                else
                    w.debugInfoPage = debugInfoPage2 - 1;
            }
            if (CGamePad_Down(0x1cbc540, 8192))
            {
                int codes2 = Element(DebugInfoPages, codes, uint32_t((w.debugInfoPage << 2) + 0x26b0e0));
                if (codes2 != 140)
                {
                    if (codes2 != 130)
                    {
                        if (codes2 != 120)
                        {
                            if (codes2 != 110)
                            {
                                if (codes2 != 90)
                                {
                                    if (codes2 != 41)
                                    {
                                        if (codes2 != 100)
                                        {
                                            if (codes2 != 150)
                                            {
                                                if (codes2 != 70)
                                                {
                                                    if (codes2 != 50)
                                                    {
                                                        if (codes2 != 30)
                                                        {
                                                            if (codes2 != 20)
                                                            {
                                                                if (codes2 == 10)
                                                                {
                                                                    if (!w.debugStatus.setting0C)
                                                                        w.debugStatus.setting0C = 1;
                                                                    else
                                                                        w.debugStatus.setting0C = 0;
                                                                }
                                                            }
                                                            else if (!w.debugStatus.setting14)
                                                                w.debugStatus.setting14 = 1;
                                                            else
                                                                w.debugStatus.setting14 = 0;
                                                        }
                                                        else if (!w.debugStatus.setting18)
                                                            w.debugStatus.setting18 = 1;
                                                        else
                                                            w.debugStatus.setting18 = 0;
                                                    }
                                                    else if (!w.debugStatus.setting10)
                                                        w.debugStatus.setting10 = 1;
                                                    else
                                                        w.debugStatus.setting10 = 0;
                                                }
                                                else if (!w.debugStatus.setting28)
                                                    w.debugStatus.setting28 = 1;
                                                else
                                                    w.debugStatus.setting28 = 0;
                                            }
                                            else
                                            {
                                                int setting50 = w.debugStatus.setting50;
                                                if (setting50 == 2)
                                                    w.debugStatus.setting50 = 0;
                                                else
                                                    w.debugStatus.setting50 = setting50 + 1;
                                            }
                                        }
                                        else
                                        {
                                            int setting38 = w.debugStatus.setting38;
                                            if (setting38 < 4)
                                                w.debugStatus.setting38 = setting38 + 1;
                                            else
                                                w.debugStatus.setting38 = 0;
                                        }
                                    }
                                    else
                                    {
                                        w.debugStatus.setting24++;
                                        int setting24 = w.debugStatus.setting24;
                                        if (setting24 != -1)
                                        {
                                            SndBgmLoad(setting24 * 10 + 100);
                                            SndBgmPlay(0);
                                        }
                                        else
                                            SndBgmStop();
                                    }
                                }
                                else
                                    w.debugStatus.setting2C++;
                            }
                            else if (!w.debugStatus.setting40)
                                w.debugStatus.setting40 = 1;
                            else
                                w.debugStatus.setting40 = 0;
                        }
                        else
                        {
                            int setting44 = w.debugStatus.setting44;
                            if (setting44 == 5)
                                w.debugStatus.setting44 = 0;
                            else
                                w.debugStatus.setting44 = setting44 + 1;
                        }
                    }
                    else
                        w.debugStatus.setting48++;
                }
                else
                {
                    int setting4C = w.debugStatus.setting4C;
                    if (setting4C >= 5)
                        w.debugStatus.setting4C = 0;
                    else
                        w.debugStatus.setting4C = setting4C + 1;
                }
            }
            if (CGamePad_Down(0x1cbc540, 32768))
            {
                int codes3 = Element(DebugInfoPages, codes, uint32_t((w.debugInfoPage << 2) + 0x26b0e0));
                if (codes3 == 140)
                {
                    int setting4C2 = w.debugStatus.setting4C;
                    if (setting4C2 <= 0)
                        w.debugStatus.setting4C = 5;
                    else
                        w.debugStatus.setting4C = setting4C2 - 1;
                }
                else if (codes3 == 130)
                    w.debugStatus.setting48--;
                else if (codes3 == 120)
                {
                    int setting442 = w.debugStatus.setting44;
                    if (!setting442)
                        w.debugStatus.setting44 = 5;
                    else
                        w.debugStatus.setting44 = setting442 - 1;
                }
                else if (codes3 == 110)
                {
                    if (!w.debugStatus.setting40)
                        w.debugStatus.setting40 = 1;
                    else
                        w.debugStatus.setting40 = 0;
                }
                else if (codes3 != 90)
                {
                    if (codes3 != 41)
                    {
                        if (codes3 != 100)
                        {
                            if (codes3 != 150)
                            {
                                if (codes3 != 70)
                                {
                                    if (codes3 != 50)
                                    {
                                        if (codes3 != 30)
                                        {
                                            if (codes3 != 20)
                                            {
                                                if (codes3 == 10)
                                                {
                                                    if (!w.debugStatus.setting0C)
                                                        w.debugStatus.setting0C = 1;
                                                    else
                                                        w.debugStatus.setting0C = 0;
                                                }
                                            }
                                            else if (!w.debugStatus.setting14)
                                                w.debugStatus.setting14 = 1;
                                            else
                                                w.debugStatus.setting14 = 0;
                                        }
                                        else if (!w.debugStatus.setting18)
                                            w.debugStatus.setting18 = 1;
                                        else
                                            w.debugStatus.setting18 = 0;
                                    }
                                    else if (!w.debugStatus.setting10)
                                        w.debugStatus.setting10 = 1;
                                    else
                                        w.debugStatus.setting10 = 0;
                                }
                                else if (!w.debugStatus.setting28)
                                    w.debugStatus.setting28 = 1;
                                else
                                    w.debugStatus.setting28 = 0;
                            }
                            else
                            {
                                int setting502 = w.debugStatus.setting50;
                                if (!setting502)
                                    w.debugStatus.setting50 = 2;
                                else
                                    w.debugStatus.setting50 = setting502 - 1;
                            }
                        }
                        else
                        {
                            int setting382 = w.debugStatus.setting38;
                            if (setting382 > 0)
                                w.debugStatus.setting38 = setting382 - 1;
                            else
                                w.debugStatus.setting38 = 4;
                        }
                    }
                    else
                    {
                        int setting242 = w.debugStatus.setting24;
                        if (setting242 >= 0)
                            w.debugStatus.setting24 = setting242 - 1;
                        int setting243 = w.debugStatus.setting24;
                        if (setting243 != -1)
                        {
                            SndBgmLoad(setting243 * 10 + 100);
                            SndBgmPlay(0);
                        }
                        else
                            SndBgmStop();
                    }
                }
                else
                {
                    int setting2C = w.debugStatus.setting2C;
                    if (setting2C > 0)
                        w.debugStatus.setting2C = setting2C - 1;
                }
            }
            if (CGamePad_Down(0x1cbc540, 4))
            {
                int codes4 = Element(DebugInfoPages, codes, uint32_t((w.debugInfoPage << 2) + 0x26b0e0));
                if (codes4 != 130)
                {
                    if (codes4 != 100)
                    {
                        if (codes4 == 90)
                        {
                            int setting2C2 = w.debugStatus.setting2C;
                            if (setting2C2 > 0)
                                w.debugStatus.setting2C = setting2C2 - 10;
                            if (w.debugStatus.setting2C < 0)
                                w.debugStatus.setting2C = 0;
                        }
                    }
                    else
                    {
                        int setting3C = w.debugStatus.setting3C;
                        if (setting3C > 0)
                            w.debugStatus.setting3C = setting3C - 1;
                        else
                            w.debugStatus.setting3C = 16;
                    }
                }
                else
                {
                    int setting48 = w.debugStatus.setting48;
                    if (setting48 > 0)
                        w.debugStatus.setting48 = setting48 - 10;
                    if (w.debugStatus.setting48 < 0)
                        w.debugStatus.setting48 = 0;
                }
            }
            if (CGamePad_Down(0x1cbc540, 8))
            {
                int codes5 = Element(DebugInfoPages, codes, uint32_t((w.debugInfoPage << 2) + 0x26b0e0));
                if (codes5 != 130)
                {
                    if (codes5 != 100)
                    {
                        if (codes5 == 90)
                            w.debugStatus.setting2C += 10;
                    }
                    else
                    {
                        int setting3C2 = w.debugStatus.setting3C;
                        if (setting3C2 < 16)
                            w.debugStatus.setting3C = setting3C2 + 1;
                        else
                            w.debugStatus.setting3C = 0;
                    }
                }
                else
                    w.debugStatus.setting48 += 10;
            }
        }
        return 0;
    }

    // void DebugInfomationDraw(): the debug information drawn by its page.
    DC_FUNCTION(0x1b3780, "DebugInfomationDraw__Fv", void, DebugInfomationDraw, ())
    {
        Frame<0x170> frame;
        World &w = world();
        if (w.debugStatus.page != 1)
        {
            if (w.debugStatus.setting10)
            {
                dbgMsg().textLen = sprintf(int(0x1eb60ec), int(0x29b950));
                sceVu0CopyVector(frame + 0xb0, 0x1ea1d30);
                CObject_GetRotation2(0x1ea1d20, frame + 0xc0);
                CCamera_GetPos(w.dunCamera, frame + 0xd0);
                CCamera_GetRef(w.dunCamera, frame + 0xe0);
                *Pointer<uint32_t>(frame + 0xa8) = CCameraFollow_GetAngle(w.dunCamera).bits;
                *Pointer<uint32_t>(frame + 0xac) = CCameraFollow_GetDistance(w.dunCamera).bits;
                Float height = CCameraFollow_GetHeight(w.dunCamera);
                Float x = asFloat(Pointer<FVector>(frame + 0xb0)->x);
                int fptosi2 = fptosi((x - 80.0f) / 160.0f);
                int n = fptosi2 * 160;
                Float y = asFloat(Member(FVector, y, frame + 0xb4));
                Float z = asFloat(Member(FVector, z, frame + 0xb8));
                int fptosi3 = fptosi((z - 80.0f) / 160.0f);
                Float f = Float(fptosi3 * 160);
                Float f2 = Float(n);
                Float f3 = asFloat(Pointer<FVector>(frame + 0xd0)->x) - f2 - 160.0f;
                int n2 = frame + 0xd4;
                Float y2 = asFloat(Member(FVector, y, uint32_t(n2)));
                int n3 = frame + 0xd8;
                Float f4 = asFloat(Member(FVector, z, uint32_t(n3))) - f - 160.0f;
                Float f5 = asFloat(Pointer<FVector>(frame + 0xe0)->x) - f2 - 160.0f;
                int n4 = frame + 0xe4;
                Float y3 = asFloat(Member(FVector, y, uint32_t(n4)));
                int n5 = frame + 0xe8;
                Float f6 = asFloat(Member(FVector, z, uint32_t(n5))) - f - 160.0f;
                int fptodp2 = fptodp(x);
                int fptodp3 = fptodp(y);
                int fptodp4 = fptodp(z);
                int sprintf2 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(0x29b970), fptodp2, fptodp3, fptodp4);
                dbgMsg().textLen += sprintf2;
                int fptodp5 = fptodp(x - Float(n) - 160.0f);
                int fptodp6 = fptodp(y);
                int fptodp7 = fptodp(z - f - 160.0f);
                int sprintf3 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(0x29b990), fptodp5, fptodp6, fptodp7);
                dbgMsg().textLen += sprintf3;
                int fptodp8 = fptodp(asFloat(Pointer<FVector>(frame + 0xc0)->x));
                int fptodp9 = fptodp(asFloat(Member(FVector, y, frame + 0xc4)));
                int fptodp10 = fptodp(asFloat(Member(FVector, z, frame + 0xc8)));
                int sprintf4 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(0x29b9b0), fptodp8, fptodp9, fptodp10);
                dbgMsg().textLen += sprintf4;
                int sprintf5 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(0x29b9c8));
                dbgMsg().textLen += sprintf5;
                int fptodp11 = fptodp(asFloat(Pointer<FVector>(frame + 0xd0)->x));
                int fptodp12 = fptodp(asFloat(Member(FVector, y, uint32_t(n2))));
                int fptodp13 = fptodp(asFloat(Member(FVector, z, uint32_t(n3))));
                int sprintf6 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(0x29b9d0), fptodp11, fptodp12, fptodp13);
                dbgMsg().textLen += sprintf6;
                int fptodp14 = fptodp(asFloat(Pointer<FVector>(frame + 0xe0)->x));
                int fptodp15 = fptodp(asFloat(Member(FVector, y, uint32_t(n4))));
                int fptodp16 = fptodp(asFloat(Member(FVector, z, uint32_t(n5))));
                int sprintf7 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(0x29b9f0), fptodp14, fptodp15, fptodp16);
                dbgMsg().textLen += sprintf7;
                int fptodp17 = fptodp(f3);
                int fptodp18 = fptodp(y2);
                int fptodp19 = fptodp(f4);
                int sprintf8 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(0x29ba10), fptodp17, fptodp18, fptodp19);
                dbgMsg().textLen += sprintf8;
                int fptodp20 = fptodp(f5);
                int fptodp21 = fptodp(y3);
                int fptodp22 = fptodp(f6);
                int sprintf9 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(0x29ba30), fptodp20, fptodp21, fptodp22);
                dbgMsg().textLen += sprintf9;
                int fptodp23 = fptodp(asFloat(*Pointer<uint32_t>(frame + 0xa8)));
                int sprintf10 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(0x29ba48), fptodp23);
                dbgMsg().textLen += sprintf10;
                int fptodp24 = fptodp(asFloat(*Pointer<uint32_t>(frame + 0xac)));
                int sprintf11 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(0x29ba58), fptodp24);
                dbgMsg().textLen += sprintf11;
                int fptodp25 = fptodp(height);
                int sprintf12 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(0x29ba68), fptodp25);
                dbgMsg().textLen += sprintf12;
                int sprintf13 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(0x29ba80), int(Pointer<DngMap>(w.nowDngMap)->randomSeed));
                dbgMsg().textLen += sprintf13;
                int sprintf14 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(0x29baa0), int(*Pointer<uint32_t>(0x2a2c14)));
                dbgMsg().textLen += sprintf14;
                CDungeonEventMan_SearchDataSlotPos(w.dunEventMan, frame + 0xb0);
                int dataNum = CDungeonEventMan_GetDataNum(w.dunEventMan);
                int sprintf15 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(0x29bab8), dataNum);
                dbgMsg().textLen += sprintf15;
                Pointer<IntRect>(frame + 0x130)->x = Float(Float::raw(0x200)).bits;
                Member(IntRect, y, frame + 0x134) = Float(Float::raw(0x280)).bits;
                Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x1000)).bits;
                Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x700)).bits;
                MGFillBox(frame + 0x130, 8, 8, 8, 96);
                CDebugFont_Draw(0x1eb60d0);
            }
        }
        else
        {
            dbgMsg().textLen = sprintf(int(0x1eb60ec), int(0x29bac8));
            *Pointer<uint64_t>(frame + 0x150) = *Pointer<uint64_t>(0x2a1fa8);
            *Pointer<uint64_t>(frame + 0x158) = *Pointer<uint64_t>(0x2a1fb0);
            int n6 = frame + 0xf0;
            uint64_t names45 = debugSetting44Names().names45;
            *Pointer<Quad>(n6) = *Pointer<Quad>(0x26b160);
            *Pointer<uint64_t>(n6 + 16) = names45;
            int n7 = frame + 0x160;
            Float name2 = asFloat(debugSetting50Names().name2);
            *Pointer<uint64_t>(n7) = *Pointer<uint64_t>(0x26b178);
            Member(DebugInfoDrawFrame, setting50Names[2], uint32_t(n7 + 8)) = name2.bits;
            int i = 0;
            for (;;)
            {
                int n8 = i << 2;
                int n9 = n8 + 0x26b120;
                if (!*Pointer<uint32_t>(n9))
                    break;
                loopTurned();
                if (w.debugInfoPage == i)
                {
                    int sprintf16 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(0x29bad0));
                    dbgMsg().textLen += sprintf16;
                }
                else
                {
                    int sprintf17 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(0x29bad8));
                    dbgMsg().textLen += sprintf17;
                }
                int codes = Element(DebugInfoPages, codes, uint32_t(n8 + 0x26b0e0));
                if (codes != 140)
                {
                    if (codes != 130)
                    {
                        if (codes != 120)
                        {
                            if (codes != 90)
                            {
                                if (codes != 110)
                                {
                                    if (codes != 80)
                                    {
                                        if (codes != 100)
                                        {
                                            if (codes != 150)
                                            {
                                                if (codes != 10)
                                                {
                                                    if (codes != 30)
                                                    {
                                                        if (codes != 50)
                                                        {
                                                            if (codes != 20)
                                                            {
                                                                if (codes != 70)
                                                                {
                                                                    if (codes != 41)
                                                                    {
                                                                        if (codes != 40)
                                                                        {
                                                                            if (!codes)
                                                                            {
                                                                                int sprintf18 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(*Pointer<uint32_t>(n9)));
                                                                                dbgMsg().textLen += sprintf18;
                                                                            }
                                                                        }
                                                                        else
                                                                        {
                                                                            int sprintf19 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(*Pointer<uint32_t>(n9)), int(w.debugStatus.setting20));
                                                                            dbgMsg().textLen += sprintf19;
                                                                        }
                                                                    }
                                                                    else
                                                                    {
                                                                        int setting24 = w.debugStatus.setting24;
                                                                        if (setting24 == -1)
                                                                        {
                                                                            int sprintf20 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(*Pointer<uint32_t>(n9)), int(0x29b8c8));
                                                                            dbgMsg().textLen += sprintf20;
                                                                        }
                                                                        else
                                                                        {
                                                                            sprintf(int(frame + 0x110), int(0x29bae0), int(setting24 + 1));
                                                                            int sprintf21 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(*Pointer<uint32_t>(n9)), int(frame + 0x110));
                                                                            dbgMsg().textLen += sprintf21;
                                                                        }
                                                                    }
                                                                }
                                                                else
                                                                {
                                                                    int sprintf22 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(*Pointer<uint32_t>(n9)), int(Pointer<DebugInfoDrawFrame>(frame + 0)->switchNames[w.debugStatus.setting28]));
                                                                    dbgMsg().textLen += sprintf22;
                                                                }
                                                            }
                                                            else
                                                            {
                                                                int sprintf23 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(*Pointer<uint32_t>(n9)), int(Pointer<DebugInfoDrawFrame>(frame + 0)->switchNames[w.debugStatus.setting14]));
                                                                dbgMsg().textLen += sprintf23;
                                                            }
                                                        }
                                                        else
                                                        {
                                                            int sprintf24 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(*Pointer<uint32_t>(n9)), int(Pointer<DebugInfoDrawFrame>(frame + 0)->switchNames[w.debugStatus.setting10]));
                                                            dbgMsg().textLen += sprintf24;
                                                        }
                                                    }
                                                    else
                                                    {
                                                        int sprintf25 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(*Pointer<uint32_t>(n9)), int(Pointer<DebugInfoDrawFrame>(frame + 0)->switchNames[w.debugStatus.setting18]));
                                                        dbgMsg().textLen += sprintf25;
                                                    }
                                                }
                                                else
                                                {
                                                    int sprintf26 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(*Pointer<uint32_t>(n9)), int(Pointer<DebugInfoDrawFrame>(frame + 0)->switchNames[w.debugStatus.setting0C]));
                                                    dbgMsg().textLen += sprintf26;
                                                }
                                            }
                                            else
                                            {
                                                int sprintf27 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(*Pointer<uint32_t>(n9)), int(Pointer<DebugInfoDrawFrame>(frame + 0)->setting50Names[w.debugStatus.setting50]));
                                                dbgMsg().textLen += sprintf27;
                                            }
                                        }
                                        else
                                        {
                                            int sprintf28 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(*Pointer<uint32_t>(n9)), int(w.debugStatus.setting38), int(w.debugStatus.setting3C));
                                            dbgMsg().textLen += sprintf28;
                                        }
                                    }
                                    else
                                    {
                                        int sprintf29 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(*Pointer<uint32_t>(n9)));
                                        dbgMsg().textLen += sprintf29;
                                    }
                                }
                                else
                                {
                                    int sprintf30 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(*Pointer<uint32_t>(n9)), int(Pointer<DebugInfoDrawFrame>(frame + 0)->switchNames2[w.debugStatus.setting40]));
                                    dbgMsg().textLen += sprintf30;
                                }
                            }
                            else
                            {
                                int sprintf31 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(*Pointer<uint32_t>(n9)), int(w.debugStatus.setting2C));
                                dbgMsg().textLen += sprintf31;
                            }
                        }
                        else
                        {
                            int sprintf32 = sprintf(int(dbgMsg().textLen + 0x1eb60d0 + 28), int(*Pointer<uint32_t>(n9)), int(Pointer<DebugInfoDrawFrame>(frame + 0)->setting44Names[w.debugStatus.setting44]));
                            dbgMsg().textLen += sprintf32;
                        }
                    }
                    else
                    {
                        int sprintf33 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(*Pointer<uint32_t>(n9)), int(w.debugStatus.setting48));
                        dbgMsg().textLen += sprintf33;
                    }
                }
                else
                {
                    int sprintf34 = sprintf(int(dbgMsg().textLen + 0x1eb60ec), int(*Pointer<uint32_t>(n9)), int(w.debugStatus.setting4C));
                    dbgMsg().textLen += sprintf34;
                }
                i++;
            }
            Pointer<IntRect>(frame + 0x140)->x = Float(Float::raw(0x200)).bits;
            Member(IntRect, y, frame + 0x144) = Float(Float::raw(0x280)).bits;
            Member(IntRect, w, frame + 0x148) = Float(Float::raw(0x1000)).bits;
            Member(IntRect, h, frame + 0x14c) = Float(Float::raw(0x700)).bits;
            MGFillBox(frame + 0x140, 8, 8, 8, 96);
            CDebugFont_Draw(0x1eb60d0);
        }
    }

    // DebugInfomationInit(): a leaf (no calls).
    DC_FUNCTION(0x1b46f0, "DebugInfomationInit__Fv", void, DebugInfomationInit, ())
    {
        World &w = world();
        w.debugStatus.page = 0;
        w.debugStatus.setting04 = 0;
        w.debugStatus.setting08 = 0;
        w.debugStatus.setting0C = 0;
        w.debugStatus.setting14 = 1;
        w.debugStatus.setting18 = 0;
        w.debugStatus.setting10 = 0;
        w.debugStatus.setting1C = 0;
        w.debugStatus.setting20 = 150;
        w.debugStatus.setting24 = -1;
        w.debugStatus.setting28 = 0;
        w.debugStatus.setting2C = 100;
        w.debugStatus.setting30 = 0;
        w.debugStatus.setting34 = 16;
        w.debugStatus.setting38 = 0;
        w.debugStatus.setting3C = 16;
        w.debugStatus.setting40 = 0;
        w.debugStatus.setting44 = 0;
        w.debugStatus.setting48 = 400;
        w.debugStatus.setting4C = 1;
        w.debugStatus.setting50 = 0;
    }
}
