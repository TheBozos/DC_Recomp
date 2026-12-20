// The debug start menu (MenuLoop): "Dark Cloud Ver2.17 2001/05/11" and nine rows (0x251F50's names: game start,
// a town e01..e05, a dungeon floor, the interior, dungeon and opening starts, an event, the memory card's slot, the
// language), moved through with the pad and printed with the debug font (its text at 0x1CE735C, its length at
// 0x1CE7358, drawn through GetVif1Packet's packet, ReloadTexture and CDebugFont::Draw, which the port runs natively).
// Its cursor, the town, the floor, the event and its first-call byte are native (world.h: debugMenu...), as are the
// memory card's slot (saveMenuMode) and main's mode and floor it sets (mainMode, mainSubMap); the language (gp -
// 0x7968) and main's map word (mapNo) stay in guest RAM; its dungeon word is native (mainDungeon).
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
        constexpr uint32_t kFont = 0x1ce7340, kLength = 0x1ce7358, kNames = 0x251f50, kSprintf = 0x105058;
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
            r[3].ud[0] = sx(word(call, kLength));
            r[2].ud[0] = 0x1ce0000;
            r[2].ud[0] = sx(kFont);
            r[reg].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        };
        // The length grown by sprintf's count.
        const auto grow = [&] {
            r[1].ud[0] = 0x1ce0000;
            r[3].ud[0] = sx(word(call, kLength));
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            word(call, kLength) = r[2].uw[0];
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
            r[3].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = sx(kNames);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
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
        word(call, kLength) = 0;
        r[16] = {};
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.debugMenuStarted)));
        if (r[2].ud[0] == 0)
        {
            w.debugMenuCursor = 0;
            r[2].ud[0] = 1;
            w.debugMenuStarted = 1;
        }
        goto countTest;
    count:
        r[16].ud[0] = sx(r[16].uw[0] + 1);
    countTest:
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = sx(kNames);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0]}));
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x141e98))
                return;
            goto count;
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
            r[2].ud[0] = sx(cursor());
            r[2].ud[0] = sd(r[2].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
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
    row:
        end(4);
        mark(r[16].uw[0]);
        r[6].ud[0] = sx(r[2].uw[0] + call.sp());
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = sx(kNames);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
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
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x1423e4))
                return;
            goto row;
        }
        end(4);
        r[3].ud[0] = sx(r[16].uw[0] << 2);
        r[2].ud[0] = 0x250000;
        r[2].ud[0] = sx(kNames);
        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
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
        r[2].ud[0] = sx(0x251f80);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(word(call, r[2].uw[0]));
        world().mainDungeon = r[2].uw[0];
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
            r[2].ud[0] = sx(static_cast<uint32_t>(w.debugMenuFloor));
            r[2].ud[0] = sx(r[2].uw[0] + 0xb);
            world().mainDungeon = r[2].uw[0];
            r[2].ud[0] = sx(world().mainDungeon);
            w.mainSubMap = r[2].uw[0];
        }
        r[2].ud[0] = 6;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(w.debugMenuEvent));
            r[4].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = sx(0x251fa8);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = 0x250000;
            r[2].ud[0] = sx(0x251fb8);
            r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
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
                r[2].ud[0] = sx(r[2].uw[0] + 1);
                world().mapNo = r[2].uw[0];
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
    DC_ROUTINE(0x1b47c0, "DebugInfomationIF__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1b47e0: goto L1b47e0;
        case 0x1b4800: goto L1b4800;
        case 0x1b4810: goto L1b4810;
        case 0x1b4830: goto L1b4830;
        case 0x1b4888: goto L1b4888;
        case 0x1b4898: goto L1b4898;
        case 0x1b48b8: goto L1b48b8;
        case 0x1b4958: goto L1b4958;
        case 0x1b4968: goto L1b4968;
        case 0x1b498c: goto L1b498c;
        case 0x1b499c: goto L1b499c;
        case 0x1b49c0: goto L1b49c0;
        case 0x1b49d0: goto L1b49d0;
        case 0x1b49f4: goto L1b49f4;
        case 0x1b4a04: goto L1b4a04;
        case 0x1b4a30: goto L1b4a30;
        case 0x1b4a40: goto L1b4a40;
        case 0x1b4a64: goto L1b4a64;
        case 0x1b4a74: goto L1b4a74;
        case 0x1b4a98: goto L1b4a98;
        case 0x1b4ab8: goto L1b4ab8;
        case 0x1b4ac8: goto L1b4ac8;
        case 0x1b4ad8: goto L1b4ad8;
        case 0x1b4b1c: goto L1b4b1c;
        case 0x1b4b30: goto L1b4b30;
        case 0x1b4b40: goto L1b4b40;
        case 0x1b4b88: goto L1b4b88;
        case 0x1b4bdc: goto L1b4bdc;
        case 0x1b4c18: goto L1b4c18;
        case 0x1b4c60: goto L1b4c60;
        case 0x1b4c78: goto L1b4c78;
        case 0x1b4cc8: goto L1b4cc8;
        case 0x1b4d08: goto L1b4d08;
        case 0x1b4d48: goto L1b4d48;
        case 0x1b4fc0: goto L1b4fc0;
        case 0x1b4fcc: goto L1b4fcc;
        case 0x1b4fdc: goto L1b4fdc;
        case 0x1b50cc: goto L1b50cc;
        case 0x1b5350: goto L1b5350;
        case 0x1b535c: goto L1b535c;
        case 0x1b536c: goto L1b536c;
        case 0x1b5464: goto L1b5464;
        case 0x1b556c: goto L1b556c;
        default: break;
        }
        call.open(0x20, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x400;
        if (call.callGuest(8, 0x12b870, 0x1b47e0)) // CGamePad::Down
            return;
    L1b47e0:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1d50000;
            world().debugStatus.page = 0;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b8f0, 0x1b4800)) // CGamePad::AutoRepeatOff
                return;
        L1b4800:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            if (call.callGuest(8, 0x12b930, 0x1b4810)) // CGamePad::MenuModeOff
                return;
        L1b4810:
            r[2].ud[0] = 1;
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x10;
            if (call.callGuest(8, 0x12b870, 0x1b4830)) // CGamePad::Down
                return;
        L1b4830:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.debugInfoPage);
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = 0x26b0e0;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(word(call, r[2].uw[0]));
                r[2].ud[0] = 0x5a;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L1b48a4;
                }
                r[1].ud[0] = 0x1d50000;
                world().debugStatus.page = 0;
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1d50000;
                world().debugStatus.setting30 = r[2].uw[0];
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                if (call.callGuest(8, 0x12b8f0, 0x1b4888)) // CGamePad::AutoRepeatOff
                    return;
            L1b4888:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                if (call.callGuest(8, 0x12b930, 0x1b4898)) // CGamePad::MenuModeOff
                    return;
            L1b4898:
                r[2].ud[0] = 0x28;
                goto L1b5624;
            }
        L1b48a4:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x1b48b8)) // CGamePad::Down
                return;
        L1b48b8:
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.debugInfoPage);
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = 0x270000;
                r[2].ud[0] = 0x26b0e0;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(word(call, r[2].uw[0]));
                r[2].ud[0] = 0x8c;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x82;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0x78;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x5a;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 0x50;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 0x64;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 0x3c;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 0x28;
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                goto L1b4c6c;
                                            }
                                            r[1].ud[0] = 0x1d50000;
                                            world().debugStatus.page = 0;
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            if (call.callGuest(8, 0x12b8f0, 0x1b4958)) // CGamePad::AutoRepeatOff
                                                return;
                                        L1b4958:
                                            r[2].ud[0] = 0x1cc0000;
                                            r[4].ud[0] = 0x1cbc540;
                                            if (call.callGuest(8, 0x12b930, 0x1b4968)) // CGamePad::MenuModeOff
                                                return;
                                        L1b4968:
                                            r[2].ud[0] = 0x28;
                                            goto L1b5624;
                                        }
                                        r[1].ud[0] = 0x1d50000;
                                        world().debugStatus.page = 0;
                                        r[2].ud[0] = 0x1cc0000;
                                        r[4].ud[0] = 0x1cbc540;
                                        if (call.callGuest(8, 0x12b8f0, 0x1b498c)) // CGamePad::AutoRepeatOff
                                            return;
                                    L1b498c:
                                        r[2].ud[0] = 0x1cc0000;
                                        r[4].ud[0] = 0x1cbc540;
                                        if (call.callGuest(8, 0x12b930, 0x1b499c)) // CGamePad::MenuModeOff
                                            return;
                                    L1b499c:
                                        r[2].ud[0] = 0x3c;
                                        goto L1b5624;
                                    }
                                    r[1].ud[0] = 0x1d50000;
                                    world().debugStatus.page = 0;
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    if (call.callGuest(8, 0x12b8f0, 0x1b49c0)) // CGamePad::AutoRepeatOff
                                        return;
                                L1b49c0:
                                    r[2].ud[0] = 0x1cc0000;
                                    r[4].ud[0] = 0x1cbc540;
                                    if (call.callGuest(8, 0x12b930, 0x1b49d0)) // CGamePad::MenuModeOff
                                        return;
                                L1b49d0:
                                    r[2].ud[0] = 0x64;
                                    goto L1b5624;
                                }
                                r[1].ud[0] = 0x1d50000;
                                world().debugStatus.page = 0;
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                if (call.callGuest(8, 0x12b8f0, 0x1b49f4)) // CGamePad::AutoRepeatOff
                                    return;
                            L1b49f4:
                                r[2].ud[0] = 0x1cc0000;
                                r[4].ud[0] = 0x1cbc540;
                                if (call.callGuest(8, 0x12b930, 0x1b4a04)) // CGamePad::MenuModeOff
                                    return;
                            L1b4a04:
                                r[2].ud[0] = 0x50;
                                goto L1b5624;
                            }
                            r[1].ud[0] = 0x1d50000;
                            world().debugStatus.page = 0;
                            r[1].ud[0] = 0x1d50000;
                            world().debugStatus.setting30 = 0;
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            if (call.callGuest(8, 0x12b8f0, 0x1b4a30)) // CGamePad::AutoRepeatOff
                                return;
                        L1b4a30:
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = 0x1cbc540;
                            if (call.callGuest(8, 0x12b930, 0x1b4a40)) // CGamePad::MenuModeOff
                                return;
                        L1b4a40:
                            r[2].ud[0] = 0x5a;
                            goto L1b5624;
                        }
                        r[1].ud[0] = 0x1d50000;
                        world().debugStatus.page = 0;
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        if (call.callGuest(8, 0x12b8f0, 0x1b4a64)) // CGamePad::AutoRepeatOff
                            return;
                    L1b4a64:
                        r[2].ud[0] = 0x1cc0000;
                        r[4].ud[0] = 0x1cbc540;
                        if (call.callGuest(8, 0x12b930, 0x1b4a74)) // CGamePad::MenuModeOff
                            return;
                    L1b4a74:
                        r[2].ud[0] = 0x78;
                        goto L1b5624;
                    }
                    r[1].ud[0] = 0x1d50000;
                    r[4].ud[0] = sx(world().debugStatus.setting48);
                    r[5].ud[0] = sx(0xffffffff);
                    r[6] = {};
                    if (call.callGuest(8, 0x15a6b0, 0x1b4a98)) // SndSePlay
                        return;
                L1b4a98:
                    goto L1b4c6c;
                }
                r[1].ud[0] = 0x1d50000;
                world().debugStatus.page = 0;
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                if (call.callGuest(8, 0x12b8f0, 0x1b4ab8)) // CGamePad::AutoRepeatOff
                    return;
            L1b4ab8:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                if (call.callGuest(8, 0x12b930, 0x1b4ac8)) // CGamePad::MenuModeOff
                    return;
            L1b4ac8:
                r[5].ud[0] = sx(w.dunEventMan);
                r[4] = {};
                goto L1b4afc;
            L1b4ad8:
                r[2].ud[0] = sx(r[4].uw[0] << 6);
                r[3].ud[0] = sx(r[5].uw[0] + r[2].uw[0]);
                word(call, r[3].uw[0] + 0x1000) = 0;
                word(call, r[3].uw[0] + 0x1034) = 0;
                word(call, r[3].uw[0] + 0x1038) = 0;
                word(call, r[3].uw[0] + 0x1030) = 0;
                r[2].ud[0] = sx(0xffffffff);
                word(call, r[3].uw[0] + 0x103c) = r[2].uw[0];
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1b4afc:
                r[2].ud[0] = sd(r[4].ud[0]) < 96 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1b4ad8))
                        return;
                    goto L1b4ad8;
                }
                r[4].ud[0] = sx(world().nowDngMap);
                r[1].ud[0] = 0x1d50000;
                r[5].ud[0] = sx(world().debugStatus.setting4C);
                if (call.callGuest(8, 0x1cb230, 0x1b4b1c)) // CDungeonMap::SetCharaDoor
                    return;
            L1b4b1c:
                r[3].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29bae8;
                r[5] = r[2];
                if (call.callGuest(8, 0x104698, 0x1b4b30)) // printf
                    return;
            L1b4b30:
                r[5].ud[0] = sx(world().nowDngMap);
                r[4] = {};
                goto L1b4b70;
            L1b4b40:
                r[3].ud[0] = sx(0xffffffff);
                r[2].ud[0] = sx(r[4].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x72a8) = r[3].uw[0];
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x7284) = 0;
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1b4b70:
                r[2].ud[0] = sd(r[4].ud[0]) < 48 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1b4b40))
                        return;
                    goto L1b4b40;
                }
                r[4] = {};
                goto L1b4bb8;
            L1b4b88:
                r[2].ud[0] = sx(r[4].uw[0] << 6);
                r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x49a0) = 0;
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x4974) = 0;
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x4970) = 0;
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1b4bb8:
                r[2].ud[0] = sd(r[4].ud[0]) < 24 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1b4b88))
                        return;
                    goto L1b4b88;
                }
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x43a0) = 0;
                r[4] = {};
                goto L1b4bf4;
            L1b4bdc:
                r[2].ud[0] = sx(r[4].uw[0] << 5);
                r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x436c) = 0;
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1b4bf4:
                r[2].ud[0] = sd(r[4].ud[0]) < 8 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1b4bdc))
                        return;
                    goto L1b4bdc;
                }
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x4280) = 0;
                r[4] = {};
                goto L1b4c38;
            L1b4c18:
                r[2].ud[0] = sx(r[4].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                word(call, r[1].uw[0] - 0x4264) = 0;
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L1b4c38:
                r[2].ud[0] = sd(r[4].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] != 0)
                {
                    if (call.checkpoint(32, 0x1b4c18))
                        return;
                    goto L1b4c18;
                }
                r[5].ud[0] = sx(world().nowDngMap);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = sx(r[5].uw[0] + r[1].uw[0]);
                r[6].ud[0] = sx(word(call, r[1].uw[0] - 0x4214));
                r[4].ud[0] = sx(w.dunEventMan);
                if (call.callGuest(8, 0x1ccf40, 0x1b4c60)) // CDungeonEventMan::SetupEvent
                    return;
            L1b4c60:
                r[2].ud[0] = 0x8c;
                goto L1b5624;
            }
        L1b4c6c:
            r[16] = {};
            goto L1b4c7c;
        L1b4c78:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1b4c7c:
            r[3].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x26b0e0;
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = sx(0xffffffff);
            if (r[3].ud[0] != r[2].ud[0])
            {
                if (call.checkpoint(32, 0x1b4c78))
                    return;
                goto L1b4c78;
            }
            r[1].ud[0] = 0x1d50000;
            r[2].ud[0] = sx(world().debugStatus.setting08);
            if (r[2].ud[0] != 0)
            {
            }
            else
            {
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x4000;
                if (call.callGuest(8, 0x12b870, 0x1b4cc8)) // CGamePad::Down
                    return;
            L1b4cc8:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(w.debugInfoPage);
                    r[2].ud[0] = sx(r[16].uw[0] - 0x1);
                    if (r[3].ud[0] == r[2].ud[0])
                    {
                        w.debugInfoPage = 0;
                        goto L1b4cf4;
                    }
                    r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                    w.debugInfoPage = r[2].uw[0];
                }
            L1b4cf4:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x1000;
                if (call.callGuest(8, 0x12b870, 0x1b4d08)) // CGamePad::Down
                    return;
            L1b4d08:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(w.debugInfoPage);
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = sx(r[16].uw[0] - 0x1);
                        w.debugInfoPage = r[2].uw[0];
                        goto L1b4d34;
                    }
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    w.debugInfoPage = r[2].uw[0];
                }
            L1b4d34:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x2000;
                if (call.callGuest(8, 0x12b870, 0x1b4d48)) // CGamePad::Down
                    return;
            L1b4d48:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(w.debugInfoPage);
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = 0x270000;
                    r[2].ud[0] = 0x26b0e0;
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(word(call, r[2].uw[0]));
                    r[2].ud[0] = 0x8c;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0x82;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x78;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 0x6e;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 0x5a;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 0x29;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 0x64;
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 0x96;
                                                if (r[3].ud[0] != r[2].ud[0])
                                                {
                                                    r[2].ud[0] = 0x46;
                                                    if (r[3].ud[0] != r[2].ud[0])
                                                    {
                                                        r[2].ud[0] = 0x32;
                                                        if (r[3].ud[0] != r[2].ud[0])
                                                        {
                                                            r[2].ud[0] = 0x1e;
                                                            if (r[3].ud[0] != r[2].ud[0])
                                                            {
                                                                r[2].ud[0] = 0x14;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                {
                                                                    r[2].ud[0] = 0xa;
                                                                    if (r[3].ud[0] != r[2].ud[0])
                                                                    {
                                                                        goto L1b50b8;
                                                                    }
                                                                    r[1].ud[0] = 0x1d50000;
                                                                    r[2].ud[0] = sx(world().debugStatus.setting0C);
                                                                    if (r[2].ud[0] == 0)
                                                                    {
                                                                        r[2].ud[0] = 1;
                                                                        r[1].ud[0] = 0x1d50000;
                                                                        world().debugStatus.setting0C = r[2].uw[0];
                                                                        goto L1b50b8;
                                                                    }
                                                                    r[1].ud[0] = 0x1d50000;
                                                                    world().debugStatus.setting0C = 0;
                                                                    goto L1b50b8;
                                                                }
                                                                r[1].ud[0] = 0x1d50000;
                                                                r[2].ud[0] = sx(world().debugStatus.setting14);
                                                                if (r[2].ud[0] == 0)
                                                                {
                                                                    r[2].ud[0] = 1;
                                                                    r[1].ud[0] = 0x1d50000;
                                                                    world().debugStatus.setting14 = r[2].uw[0];
                                                                    goto L1b50b8;
                                                                }
                                                                r[1].ud[0] = 0x1d50000;
                                                                world().debugStatus.setting14 = 0;
                                                                goto L1b50b8;
                                                            }
                                                            r[1].ud[0] = 0x1d50000;
                                                            r[2].ud[0] = sx(world().debugStatus.setting18);
                                                            if (r[2].ud[0] == 0)
                                                            {
                                                                r[2].ud[0] = 1;
                                                                r[1].ud[0] = 0x1d50000;
                                                                world().debugStatus.setting18 = r[2].uw[0];
                                                                goto L1b50b8;
                                                            }
                                                            r[1].ud[0] = 0x1d50000;
                                                            world().debugStatus.setting18 = 0;
                                                            goto L1b50b8;
                                                        }
                                                        r[1].ud[0] = 0x1d50000;
                                                        r[2].ud[0] = sx(world().debugStatus.setting10);
                                                        if (r[2].ud[0] == 0)
                                                        {
                                                            r[2].ud[0] = 1;
                                                            r[1].ud[0] = 0x1d50000;
                                                            world().debugStatus.setting10 = r[2].uw[0];
                                                            goto L1b50b8;
                                                        }
                                                        r[1].ud[0] = 0x1d50000;
                                                        world().debugStatus.setting10 = 0;
                                                        goto L1b50b8;
                                                    }
                                                    r[1].ud[0] = 0x1d50000;
                                                    r[2].ud[0] = sx(world().debugStatus.setting28);
                                                    if (r[2].ud[0] == 0)
                                                    {
                                                        r[2].ud[0] = 1;
                                                        r[1].ud[0] = 0x1d50000;
                                                        world().debugStatus.setting28 = r[2].uw[0];
                                                        goto L1b50b8;
                                                    }
                                                    r[1].ud[0] = 0x1d50000;
                                                    world().debugStatus.setting28 = 0;
                                                    goto L1b50b8;
                                                }
                                                r[1].ud[0] = 0x1d50000;
                                                r[3].ud[0] = sx(world().debugStatus.setting50);
                                                r[2].ud[0] = 2;
                                                if (r[3].ud[0] == r[2].ud[0])
                                                {
                                                    r[1].ud[0] = 0x1d50000;
                                                    world().debugStatus.setting50 = 0;
                                                    goto L1b50b8;
                                                }
                                                r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                                                r[1].ud[0] = 0x1d50000;
                                                world().debugStatus.setting50 = r[2].uw[0];
                                                goto L1b50b8;
                                            }
                                            r[1].ud[0] = 0x1d50000;
                                            r[2].ud[0] = sx(world().debugStatus.setting38);
                                            r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
                                            if (r[1].ud[0] != 0)
                                            {
                                                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                                r[1].ud[0] = 0x1d50000;
                                                world().debugStatus.setting38 = r[2].uw[0];
                                                goto L1b50b8;
                                            }
                                            r[1].ud[0] = 0x1d50000;
                                            world().debugStatus.setting38 = 0;
                                            goto L1b50b8;
                                        }
                                        r[1].ud[0] = 0x1d50000;
                                        r[2].ud[0] = sx(world().debugStatus.setting24);
                                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                        r[1].ud[0] = 0x1d50000;
                                        world().debugStatus.setting24 = r[2].uw[0];
                                        r[1].ud[0] = 0x1d50000;
                                        r[3].ud[0] = sx(world().debugStatus.setting24);
                                        r[2].ud[0] = sx(0xffffffff);
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                            r[2].ud[0] = sx(r[2].uw[0] << 1);
                                            r[4].ud[0] = sx(r[2].uw[0] + 0x64);
                                            if (call.callGuest(8, 0x159960, 0x1b4fc0)) // SndBgmLoad
                                                return;
                                        L1b4fc0:
                                            r[4] = {};
                                            if (call.callGuest(8, 0x159b30, 0x1b4fcc)) // SndBgmPlay
                                                return;
                                        L1b4fcc:
                                            goto L1b50b8;
                                        }
                                        if (call.callGuest(8, 0x159ba0, 0x1b4fdc)) // SndBgmStop
                                            return;
                                    L1b4fdc:
                                        goto L1b50b8;
                                    }
                                    r[1].ud[0] = 0x1d50000;
                                    r[2].ud[0] = sx(world().debugStatus.setting2C);
                                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                                    r[1].ud[0] = 0x1d50000;
                                    world().debugStatus.setting2C = r[2].uw[0];
                                    goto L1b50b8;
                                }
                                r[1].ud[0] = 0x1d50000;
                                r[2].ud[0] = sx(world().debugStatus.setting40);
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = 1;
                                    r[1].ud[0] = 0x1d50000;
                                    world().debugStatus.setting40 = r[2].uw[0];
                                    goto L1b50b8;
                                }
                                r[1].ud[0] = 0x1d50000;
                                world().debugStatus.setting40 = 0;
                                goto L1b50b8;
                            }
                            r[1].ud[0] = 0x1d50000;
                            r[3].ud[0] = sx(world().debugStatus.setting44);
                            r[2].ud[0] = 5;
                            if (r[3].ud[0] == r[2].ud[0])
                            {
                                r[1].ud[0] = 0x1d50000;
                                world().debugStatus.setting44 = 0;
                                goto L1b50b8;
                            }
                            r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                            r[1].ud[0] = 0x1d50000;
                            world().debugStatus.setting44 = r[2].uw[0];
                            goto L1b50b8;
                        }
                        r[1].ud[0] = 0x1d50000;
                        r[2].ud[0] = sx(world().debugStatus.setting48);
                        r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                        r[1].ud[0] = 0x1d50000;
                        world().debugStatus.setting48 = r[2].uw[0];
                        goto L1b50b8;
                    }
                    r[1].ud[0] = 0x1d50000;
                    r[3].ud[0] = sx(world().debugStatus.setting4C);
                    r[2].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                    {
                        r[1].ud[0] = 0x1d50000;
                        world().debugStatus.setting4C = 0;
                        goto L1b50b8;
                    }
                    r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                    r[1].ud[0] = 0x1d50000;
                    world().debugStatus.setting4C = r[2].uw[0];
                }
            L1b50b8:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 0x8000;
                if (call.callGuest(8, 0x12b870, 0x1b50cc)) // CGamePad::Down
                    return;
            L1b50cc:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(w.debugInfoPage);
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = 0x270000;
                    r[2].ud[0] = 0x26b0e0;
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(word(call, r[2].uw[0]));
                    r[2].ud[0] = 0x8c;
                    if (r[3].ud[0] == r[2].ud[0])
                        goto L1b5420;
                    r[2].ud[0] = 0x82;
                    if (r[3].ud[0] == r[2].ud[0])
                        goto L1b5404;
                    r[2].ud[0] = 0x78;
                    if (r[3].ud[0] == r[2].ud[0])
                        goto L1b53cc;
                    r[2].ud[0] = 0x6e;
                    if (r[3].ud[0] == r[2].ud[0])
                        goto L1b5398;
                    r[2].ud[0] = 0x5a;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0x29;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x64;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 0x96;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 0x46;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 0x32;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 0x1e;
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 0x14;
                                                if (r[3].ud[0] != r[2].ud[0])
                                                {
                                                    r[2].ud[0] = 0xa;
                                                    if (r[3].ud[0] != r[2].ud[0])
                                                    {
                                                        goto L1b5450;
                                                    }
                                                    r[1].ud[0] = 0x1d50000;
                                                    r[2].ud[0] = sx(world().debugStatus.setting0C);
                                                    if (r[2].ud[0] == 0)
                                                    {
                                                        r[2].ud[0] = 1;
                                                        r[1].ud[0] = 0x1d50000;
                                                        world().debugStatus.setting0C = r[2].uw[0];
                                                        goto L1b5450;
                                                    }
                                                    r[1].ud[0] = 0x1d50000;
                                                    world().debugStatus.setting0C = 0;
                                                    goto L1b5450;
                                                }
                                                r[1].ud[0] = 0x1d50000;
                                                r[2].ud[0] = sx(world().debugStatus.setting14);
                                                if (r[2].ud[0] == 0)
                                                {
                                                    r[2].ud[0] = 1;
                                                    r[1].ud[0] = 0x1d50000;
                                                    world().debugStatus.setting14 = r[2].uw[0];
                                                    goto L1b5450;
                                                }
                                                r[1].ud[0] = 0x1d50000;
                                                world().debugStatus.setting14 = 0;
                                                goto L1b5450;
                                            }
                                            r[1].ud[0] = 0x1d50000;
                                            r[2].ud[0] = sx(world().debugStatus.setting18);
                                            if (r[2].ud[0] == 0)
                                            {
                                                r[2].ud[0] = 1;
                                                r[1].ud[0] = 0x1d50000;
                                                world().debugStatus.setting18 = r[2].uw[0];
                                                goto L1b5450;
                                            }
                                            r[1].ud[0] = 0x1d50000;
                                            world().debugStatus.setting18 = 0;
                                            goto L1b5450;
                                        }
                                        r[1].ud[0] = 0x1d50000;
                                        r[2].ud[0] = sx(world().debugStatus.setting10);
                                        if (r[2].ud[0] == 0)
                                        {
                                            r[2].ud[0] = 1;
                                            r[1].ud[0] = 0x1d50000;
                                            world().debugStatus.setting10 = r[2].uw[0];
                                            goto L1b5450;
                                        }
                                        r[1].ud[0] = 0x1d50000;
                                        world().debugStatus.setting10 = 0;
                                        goto L1b5450;
                                    }
                                    r[1].ud[0] = 0x1d50000;
                                    r[2].ud[0] = sx(world().debugStatus.setting28);
                                    if (r[2].ud[0] == 0)
                                    {
                                        r[2].ud[0] = 1;
                                        r[1].ud[0] = 0x1d50000;
                                        world().debugStatus.setting28 = r[2].uw[0];
                                        goto L1b5450;
                                    }
                                    r[1].ud[0] = 0x1d50000;
                                    world().debugStatus.setting28 = 0;
                                    goto L1b5450;
                                }
                                r[1].ud[0] = 0x1d50000;
                                r[2].ud[0] = sx(world().debugStatus.setting50);
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = 2;
                                    r[1].ud[0] = 0x1d50000;
                                    world().debugStatus.setting50 = r[2].uw[0];
                                    goto L1b5450;
                                }
                                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                r[1].ud[0] = 0x1d50000;
                                world().debugStatus.setting50 = r[2].uw[0];
                                goto L1b5450;
                            }
                            r[1].ud[0] = 0x1d50000;
                            r[2].ud[0] = sx(world().debugStatus.setting38);
                            if (sd(r[2].ud[0]) > 0)
                            {
                                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                                r[1].ud[0] = 0x1d50000;
                                world().debugStatus.setting38 = r[2].uw[0];
                                goto L1b5450;
                            }
                            r[2].ud[0] = 4;
                            r[1].ud[0] = 0x1d50000;
                            world().debugStatus.setting38 = r[2].uw[0];
                            goto L1b5450;
                        }
                        r[1].ud[0] = 0x1d50000;
                        r[2].ud[0] = sx(world().debugStatus.setting24);
                        r[1].ud[0] = sd(r[2].ud[0]) < 0 ? 1 : 0;
                        if (r[1].ud[0] == 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                            r[1].ud[0] = 0x1d50000;
                            world().debugStatus.setting24 = r[2].uw[0];
                        }
                        r[1].ud[0] = 0x1d50000;
                        r[3].ud[0] = sx(world().debugStatus.setting24);
                        r[2].ud[0] = sx(0xffffffff);
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = sx(r[3].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[2].ud[0] = sx(r[2].uw[0] << 1);
                            r[4].ud[0] = sx(r[2].uw[0] + 0x64);
                            if (call.callGuest(8, 0x159960, 0x1b5350)) // SndBgmLoad
                                return;
                        L1b5350:
                            r[4] = {};
                            if (call.callGuest(8, 0x159b30, 0x1b535c)) // SndBgmPlay
                                return;
                        L1b535c:
                            goto L1b5450;
                        }
                        if (call.callGuest(8, 0x159ba0, 0x1b536c)) // SndBgmStop
                            return;
                    L1b536c:
                        goto L1b5450;
                    }
                    r[1].ud[0] = 0x1d50000;
                    r[2].ud[0] = sx(world().debugStatus.setting2C);
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[1].ud[0] = 0x1d50000;
                        world().debugStatus.setting2C = r[2].uw[0];
                        goto L1b5450;
                    L1b5398:
                        r[1].ud[0] = 0x1d50000;
                        r[2].ud[0] = sx(world().debugStatus.setting40);
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 1;
                            r[1].ud[0] = 0x1d50000;
                            world().debugStatus.setting40 = r[2].uw[0];
                            goto L1b5450;
                        }
                        r[1].ud[0] = 0x1d50000;
                        world().debugStatus.setting40 = 0;
                        goto L1b5450;
                    L1b53cc:
                        r[1].ud[0] = 0x1d50000;
                        r[2].ud[0] = sx(world().debugStatus.setting44);
                        if (r[2].ud[0] == 0)
                        {
                            r[2].ud[0] = 5;
                            r[1].ud[0] = 0x1d50000;
                            world().debugStatus.setting44 = r[2].uw[0];
                            goto L1b5450;
                        }
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[1].ud[0] = 0x1d50000;
                        world().debugStatus.setting44 = r[2].uw[0];
                        goto L1b5450;
                    L1b5404:
                        r[1].ud[0] = 0x1d50000;
                        r[2].ud[0] = sx(world().debugStatus.setting48);
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[1].ud[0] = 0x1d50000;
                        world().debugStatus.setting48 = r[2].uw[0];
                        goto L1b5450;
                    L1b5420:
                        r[1].ud[0] = 0x1d50000;
                        r[2].ud[0] = sx(world().debugStatus.setting4C);
                        if (sd(r[2].ud[0]) <= 0)
                        {
                            r[2].ud[0] = 5;
                            r[1].ud[0] = 0x1d50000;
                            world().debugStatus.setting4C = r[2].uw[0];
                            goto L1b5450;
                        }
                        r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[1].ud[0] = 0x1d50000;
                        world().debugStatus.setting4C = r[2].uw[0];
                    }
                }
            L1b5450:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 4;
                if (call.callGuest(8, 0x12b870, 0x1b5464)) // CGamePad::Down
                    return;
            L1b5464:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(w.debugInfoPage);
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = 0x270000;
                    r[2].ud[0] = 0x26b0e0;
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(word(call, r[2].uw[0]));
                    r[2].ud[0] = 0x82;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0x64;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x5a;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                goto L1b5558;
                            }
                            r[1].ud[0] = 0x1d50000;
                            r[2].ud[0] = sx(world().debugStatus.setting2C);
                            if (sd(r[2].ud[0]) > 0)
                            {
                                r[2].ud[0] = sx(r[2].uw[0] - 0xa);
                                r[1].ud[0] = 0x1d50000;
                                world().debugStatus.setting2C = r[2].uw[0];
                            }
                            r[1].ud[0] = 0x1d50000;
                            r[2].ud[0] = sx(world().debugStatus.setting2C);
                            if (sd(r[2].ud[0]) >= 0)
                                goto L1b5558;
                            r[1].ud[0] = 0x1d50000;
                            world().debugStatus.setting2C = 0;
                            goto L1b5558;
                        }
                        r[1].ud[0] = 0x1d50000;
                        r[2].ud[0] = sx(world().debugStatus.setting3C);
                        if (sd(r[2].ud[0]) > 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                            r[1].ud[0] = 0x1d50000;
                            world().debugStatus.setting3C = r[2].uw[0];
                            goto L1b5558;
                        }
                        r[2].ud[0] = 0x10;
                        r[1].ud[0] = 0x1d50000;
                        world().debugStatus.setting3C = r[2].uw[0];
                        goto L1b5558;
                    }
                    r[1].ud[0] = 0x1d50000;
                    r[2].ud[0] = sx(world().debugStatus.setting48);
                    if (sd(r[2].ud[0]) > 0)
                    {
                        r[2].ud[0] = sx(r[2].uw[0] - 0xa);
                        r[1].ud[0] = 0x1d50000;
                        world().debugStatus.setting48 = r[2].uw[0];
                    }
                    r[1].ud[0] = 0x1d50000;
                    r[2].ud[0] = sx(world().debugStatus.setting48);
                    if (sd(r[2].ud[0]) < 0)
                    {
                        r[1].ud[0] = 0x1d50000;
                        world().debugStatus.setting48 = 0;
                    }
                }
            L1b5558:
                r[2].ud[0] = 0x1cc0000;
                r[4].ud[0] = 0x1cbc540;
                r[5].ud[0] = 8;
                if (call.callGuest(8, 0x12b870, 0x1b556c)) // CGamePad::Down
                    return;
            L1b556c:
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(w.debugInfoPage);
                    r[3].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = 0x270000;
                    r[2].ud[0] = 0x26b0e0;
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[3].ud[0] = sx(word(call, r[2].uw[0]));
                    r[2].ud[0] = 0x82;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0x64;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x5a;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                goto L1b5620;
                            }
                            r[1].ud[0] = 0x1d50000;
                            r[2].ud[0] = sx(world().debugStatus.setting2C);
                            r[2].ud[0] = sx(r[2].uw[0] + 0xa);
                            r[1].ud[0] = 0x1d50000;
                            world().debugStatus.setting2C = r[2].uw[0];
                            goto L1b5620;
                        }
                        r[1].ud[0] = 0x1d50000;
                        r[2].ud[0] = sx(world().debugStatus.setting3C);
                        r[1].ud[0] = sd(r[2].ud[0]) < 16 ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                            r[1].ud[0] = 0x1d50000;
                            world().debugStatus.setting3C = r[2].uw[0];
                            goto L1b5620;
                        }
                        r[1].ud[0] = 0x1d50000;
                        world().debugStatus.setting3C = 0;
                        goto L1b5620;
                    }
                    r[1].ud[0] = 0x1d50000;
                    r[2].ud[0] = sx(world().debugStatus.setting48);
                    r[2].ud[0] = sx(r[2].uw[0] + 0xa);
                    r[1].ud[0] = 0x1d50000;
                    world().debugStatus.setting48 = r[2].uw[0];
                }
            }
        L1b5620:
            r[2] = {};
        }
    L1b5624:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1b47c0, 0x1b47e0, 0x1b4800, 0x1b4810, 0x1b4830, 0x1b4888, 0x1b4898, 0x1b48b8, 0x1b4958, 0x1b4968,
               0x1b498c, 0x1b499c, 0x1b49c0, 0x1b49d0, 0x1b49f4, 0x1b4a04, 0x1b4a30, 0x1b4a40, 0x1b4a64, 0x1b4a74,
               0x1b4a98, 0x1b4ab8, 0x1b4ac8, 0x1b4ad8, 0x1b4b1c, 0x1b4b30, 0x1b4b40, 0x1b4b88, 0x1b4bdc, 0x1b4c18,
               0x1b4c60, 0x1b4c78, 0x1b4cc8, 0x1b4d08, 0x1b4d48, 0x1b4fc0, 0x1b4fcc, 0x1b4fdc, 0x1b50cc, 0x1b5350,
               0x1b535c, 0x1b536c, 0x1b5464, 0x1b556c);

    // void DebugInfomationDraw(): the debug information drawn by its page.
    DC_ROUTINE(0x1b3780, "DebugInfomationDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {21, 0x80}, {20, 0x70}, {19, 0x60},
                                                                    {18, 0x50}, {17, 0x40}, {16, 0x30}};
        switch (call.from)
        {
        case 0x1b380c: goto L1b380c;
        case 0x1b3828: goto L1b3828;
        case 0x1b383c: goto L1b383c;
        case 0x1b384c: goto L1b384c;
        case 0x1b385c: goto L1b385c;
        case 0x1b3868: goto L1b3868;
        case 0x1b3878: goto L1b3878;
        case 0x1b3888: goto L1b3888;
        case 0x1b38b8: goto L1b38b8;
        case 0x1b3908: goto L1b3908;
        case 0x1b3994: goto L1b3994;
        case 0x1b39a4: goto L1b39a4;
        case 0x1b39b4: goto L1b39b4;
        case 0x1b39e8: goto L1b39e8;
        case 0x1b3a08: goto L1b3a08;
        case 0x1b3a18: goto L1b3a18;
        case 0x1b3a28: goto L1b3a28;
        case 0x1b3a5c: goto L1b3a5c;
        case 0x1b3a7c: goto L1b3a7c;
        case 0x1b3a8c: goto L1b3a8c;
        case 0x1b3a9c: goto L1b3a9c;
        case 0x1b3ad0: goto L1b3ad0;
        case 0x1b3b0c: goto L1b3b0c;
        case 0x1b3b2c: goto L1b3b2c;
        case 0x1b3b3c: goto L1b3b3c;
        case 0x1b3b4c: goto L1b3b4c;
        case 0x1b3b80: goto L1b3b80;
        case 0x1b3ba0: goto L1b3ba0;
        case 0x1b3bb0: goto L1b3bb0;
        case 0x1b3bc0: goto L1b3bc0;
        case 0x1b3bf4: goto L1b3bf4;
        case 0x1b3c14: goto L1b3c14;
        case 0x1b3c24: goto L1b3c24;
        case 0x1b3c34: goto L1b3c34;
        case 0x1b3c68: goto L1b3c68;
        case 0x1b3c88: goto L1b3c88;
        case 0x1b3c98: goto L1b3c98;
        case 0x1b3ca8: goto L1b3ca8;
        case 0x1b3cdc: goto L1b3cdc;
        case 0x1b3cfc: goto L1b3cfc;
        case 0x1b3d28: goto L1b3d28;
        case 0x1b3d48: goto L1b3d48;
        case 0x1b3d74: goto L1b3d74;
        case 0x1b3d94: goto L1b3d94;
        case 0x1b3dc0: goto L1b3dc0;
        case 0x1b3e04: goto L1b3e04;
        case 0x1b3e44: goto L1b3e44;
        case 0x1b3e68: goto L1b3e68;
        case 0x1b3e7c: goto L1b3e7c;
        case 0x1b3ea8: goto L1b3ea8;
        case 0x1b3ef8: goto L1b3ef8;
        case 0x1b3f08: goto L1b3f08;
        case 0x1b3f28: goto L1b3f28;
        case 0x1b3fc0: goto L1b3fc0;
        case 0x1b4004: goto L1b4004;
        case 0x1b4110: goto L1b4110;
        case 0x1b4158: goto L1b4158;
        case 0x1b41b4: goto L1b41b4;
        case 0x1b41e8: goto L1b41e8;
        case 0x1b4210: goto L1b4210;
        case 0x1b4264: goto L1b4264;
        case 0x1b42b8: goto L1b42b8;
        case 0x1b430c: goto L1b430c;
        case 0x1b4360: goto L1b4360;
        case 0x1b43b4: goto L1b43b4;
        case 0x1b4408: goto L1b4408;
        case 0x1b4458: goto L1b4458;
        case 0x1b4498: goto L1b4498;
        case 0x1b44ec: goto L1b44ec;
        case 0x1b4534: goto L1b4534;
        case 0x1b4588: goto L1b4588;
        case 0x1b45d0: goto L1b45d0;
        case 0x1b4618: goto L1b4618;
        case 0x1b3f8c: goto L1b3f8c;
        case 0x1b4688: goto L1b4688;
        case 0x1b4698: goto L1b4698;
        default: break;
        }
        call.open(0x170, saves);
        word(call, call.sp() + 0x2c) = f[31];
        word(call, call.sp() + 0x28) = f[30];
        word(call, call.sp() + 0x24) = f[29];
        word(call, call.sp() + 0x20) = f[28];
        word(call, call.sp() + 0x1c) = f[27];
        word(call, call.sp() + 0x18) = f[26];
        word(call, call.sp() + 0x14) = f[25];
        word(call, call.sp() + 0x10) = f[24];
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[1].ud[0] = 0x1d50000;
        r[4].ud[0] = sx(world().debugStatus.page);
        r[3].ud[0] = 1;
        if (r[4].ud[0] != r[3].ud[0])
        {
            r[1].ud[0] = 0x1d50000;
            r[3].ud[0] = sx(world().debugStatus.setting10);
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = 0x1eb60ec;
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b950;
                if (call.callGuest(8, 0x105058, 0x1b380c)) // sprintf
                    return;
            L1b380c:
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0xb0);
                r[2].ud[0] = 0x1ea0000;
                r[5].ud[0] = 0x1ea1d30;
                if (call.callGuest(8, 0x121830, 0x1b3828)) // sceVu0CopyVector
                    return;
            L1b3828:
                r[2].ud[0] = 0x1ea0000;
                r[4].ud[0] = 0x1ea1d20;
                r[5].ud[0] = sx(call.sp() + 0xc0);
                if (call.callGuest(8, 0x156ef0, 0x1b383c)) // CObject::GetRotation
                    return;
            L1b383c:
                r[4].ud[0] = sx(w.dunCamera);
                r[5].ud[0] = sx(call.sp() + 0xd0);
                if (call.callGuest(8, 0x124670, 0x1b384c)) // CCamera::GetPos
                    return;
            L1b384c:
                r[4].ud[0] = sx(w.dunCamera);
                r[5].ud[0] = sx(call.sp() + 0xe0);
                if (call.callGuest(8, 0x1246a0, 0x1b385c)) // CCamera::GetRef
                    return;
            L1b385c:
                r[4].ud[0] = sx(w.dunCamera);
                if (call.callGuest(8, 0x124b40, 0x1b3868)) // CCameraFollow::GetAngle
                    return;
            L1b3868:
                word(call, call.sp() + 0xa8) = f[0];
                r[4].ud[0] = sx(w.dunCamera);
                if (call.callGuest(8, 0x124b80, 0x1b3878)) // CCameraFollow::GetDistance
                    return;
            L1b3878:
                word(call, call.sp() + 0xac) = f[0];
                r[4].ud[0] = sx(w.dunCamera);
                if (call.callGuest(8, 0x124bc0, 0x1b3888)) // CCameraFollow::GetHeight
                    return;
            L1b3888:
                f[20] = f[0];
                f[28] = word(call, call.sp() + 0xb0);
                r[2].ud[0] = 0x42a00000;
                f[0] = r[2].uw[0];
                f[1] = bozo::fsub(call.ctx, f[28], f[0]);
                r[2].ud[0] = 0x43200000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x1b38b8)) // fptosi
                    return;
            L1b38b8:
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[16].ud[0] = sx(r[2].uw[0] << 5);
                f[0] = r[16].uw[0];
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[0] = bozo::fsub(call.ctx, f[28], f[0]);
                r[2].ud[0] = 0x43200000;
                f[1] = r[2].uw[0];
                f[21] = bozo::fsub(call.ctx, f[0], f[1]);
                f[30] = word(call, call.sp() + 0xb4);
                f[29] = word(call, call.sp() + 0xb8);
                r[2].ud[0] = 0x42a00000;
                f[0] = r[2].uw[0];
                f[0] = bozo::fsub(call.ctx, f[29], f[0]);
                f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
                if (call.callGuest(8, 0x1110b0, 0x1b3908)) // fptosi
                    return;
            L1b3908:
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 5);
                f[0] = r[2].uw[0];
                f[4] = bozo::ps2f::fromInt(f[0]);
                f[0] = bozo::fsub(call.ctx, f[29], f[4]);
                r[2].ud[0] = 0x43200000;
                f[3] = r[2].uw[0];
                f[22] = bozo::fsub(call.ctx, f[0], f[3]);
                f[2] = word(call, call.sp() + 0xd0);
                f[0] = r[16].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = bozo::fsub(call.ctx, f[2], f[1]);
                f[23] = bozo::fsub(call.ctx, f[0], f[3]);
                r[17].ud[0] = sx(call.sp() + 0xd4);
                f[24] = word(call, r[17].uw[0]);
                r[16].ud[0] = sx(call.sp() + 0xd8);
                f[0] = word(call, r[16].uw[0]);
                f[0] = bozo::fsub(call.ctx, f[0], f[4]);
                f[25] = bozo::fsub(call.ctx, f[0], f[3]);
                f[0] = word(call, call.sp() + 0xe0);
                f[0] = bozo::fsub(call.ctx, f[0], f[1]);
                f[26] = bozo::fsub(call.ctx, f[0], f[3]);
                r[19].ud[0] = sx(call.sp() + 0xe4);
                f[27] = word(call, r[19].uw[0]);
                r[18].ud[0] = sx(call.sp() + 0xe8);
                f[0] = word(call, r[18].uw[0]);
                f[0] = bozo::fsub(call.ctx, f[0], f[4]);
                f[31] = bozo::fsub(call.ctx, f[0], f[3]);
                f[12] = f[28];
                if (call.callGuest(8, 0x111240, 0x1b3994)) // fptodp
                    return;
            L1b3994:
                r[21] = r[2];
                f[12] = f[30];
                if (call.callGuest(8, 0x111240, 0x1b39a4)) // fptodp
                    return;
            L1b39a4:
                r[20] = r[2];
                f[12] = f[29];
                if (call.callGuest(8, 0x111240, 0x1b39b4)) // fptodp
                    return;
            L1b39b4:
                r[1].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[3].ud[0] = 0x1eb0000;
                r[3].ud[0] = 0x1eb60d0;
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                r[3].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b970;
                r[6] = r[21];
                r[7] = r[20];
                r[8] = r[2];
                if (call.callGuest(8, 0x105058, 0x1b39e8)) // sprintf
                    return;
            L1b39e8:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                f[12] = f[21];
                if (call.callGuest(8, 0x111240, 0x1b3a08)) // fptodp
                    return;
            L1b3a08:
                r[21] = r[2];
                f[12] = f[30];
                if (call.callGuest(8, 0x111240, 0x1b3a18)) // fptodp
                    return;
            L1b3a18:
                r[20] = r[2];
                f[12] = f[22];
                if (call.callGuest(8, 0x111240, 0x1b3a28)) // fptodp
                    return;
            L1b3a28:
                r[1].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[3].ud[0] = 0x1eb0000;
                r[3].ud[0] = 0x1eb60d0;
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                r[3].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b990;
                r[6] = r[21];
                r[7] = r[20];
                r[8] = r[2];
                if (call.callGuest(8, 0x105058, 0x1b3a5c)) // sprintf
                    return;
            L1b3a5c:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                f[12] = word(call, call.sp() + 0xc0);
                if (call.callGuest(8, 0x111240, 0x1b3a7c)) // fptodp
                    return;
            L1b3a7c:
                r[21] = r[2];
                f[12] = word(call, call.sp() + 0xc4);
                if (call.callGuest(8, 0x111240, 0x1b3a8c)) // fptodp
                    return;
            L1b3a8c:
                r[20] = r[2];
                f[12] = word(call, call.sp() + 0xc8);
                if (call.callGuest(8, 0x111240, 0x1b3a9c)) // fptodp
                    return;
            L1b3a9c:
                r[1].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[3].ud[0] = 0x1eb0000;
                r[3].ud[0] = 0x1eb60d0;
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                r[3].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b9b0;
                r[6] = r[21];
                r[7] = r[20];
                r[8] = r[2];
                if (call.callGuest(8, 0x105058, 0x1b3ad0)) // sprintf
                    return;
            L1b3ad0:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = 0x1eb0000;
                r[2].ud[0] = 0x1eb60d0;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b9c8;
                if (call.callGuest(8, 0x105058, 0x1b3b0c)) // sprintf
                    return;
            L1b3b0c:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                f[12] = word(call, call.sp() + 0xd0);
                if (call.callGuest(8, 0x111240, 0x1b3b2c)) // fptodp
                    return;
            L1b3b2c:
                r[20] = r[2];
                f[12] = word(call, r[17].uw[0]);
                if (call.callGuest(8, 0x111240, 0x1b3b3c)) // fptodp
                    return;
            L1b3b3c:
                r[17] = r[2];
                f[12] = word(call, r[16].uw[0]);
                if (call.callGuest(8, 0x111240, 0x1b3b4c)) // fptodp
                    return;
            L1b3b4c:
                r[1].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[3].ud[0] = 0x1eb0000;
                r[3].ud[0] = 0x1eb60d0;
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                r[3].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b9d0;
                r[6] = r[20];
                r[7] = r[17];
                r[8] = r[2];
                if (call.callGuest(8, 0x105058, 0x1b3b80)) // sprintf
                    return;
            L1b3b80:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                f[12] = word(call, call.sp() + 0xe0);
                if (call.callGuest(8, 0x111240, 0x1b3ba0)) // fptodp
                    return;
            L1b3ba0:
                r[17] = r[2];
                f[12] = word(call, r[19].uw[0]);
                if (call.callGuest(8, 0x111240, 0x1b3bb0)) // fptodp
                    return;
            L1b3bb0:
                r[16] = r[2];
                f[12] = word(call, r[18].uw[0]);
                if (call.callGuest(8, 0x111240, 0x1b3bc0)) // fptodp
                    return;
            L1b3bc0:
                r[1].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[3].ud[0] = 0x1eb0000;
                r[3].ud[0] = 0x1eb60d0;
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                r[3].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29b9f0;
                r[6] = r[17];
                r[7] = r[16];
                r[8] = r[2];
                if (call.callGuest(8, 0x105058, 0x1b3bf4)) // sprintf
                    return;
            L1b3bf4:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                f[12] = f[23];
                if (call.callGuest(8, 0x111240, 0x1b3c14)) // fptodp
                    return;
            L1b3c14:
                r[17] = r[2];
                f[12] = f[24];
                if (call.callGuest(8, 0x111240, 0x1b3c24)) // fptodp
                    return;
            L1b3c24:
                r[16] = r[2];
                f[12] = f[25];
                if (call.callGuest(8, 0x111240, 0x1b3c34)) // fptodp
                    return;
            L1b3c34:
                r[1].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[3].ud[0] = 0x1eb0000;
                r[3].ud[0] = 0x1eb60d0;
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                r[3].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29ba10;
                r[6] = r[17];
                r[7] = r[16];
                r[8] = r[2];
                if (call.callGuest(8, 0x105058, 0x1b3c68)) // sprintf
                    return;
            L1b3c68:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                f[12] = f[26];
                if (call.callGuest(8, 0x111240, 0x1b3c88)) // fptodp
                    return;
            L1b3c88:
                r[17] = r[2];
                f[12] = f[27];
                if (call.callGuest(8, 0x111240, 0x1b3c98)) // fptodp
                    return;
            L1b3c98:
                r[16] = r[2];
                f[12] = f[31];
                if (call.callGuest(8, 0x111240, 0x1b3ca8)) // fptodp
                    return;
            L1b3ca8:
                r[1].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[3].ud[0] = 0x1eb0000;
                r[3].ud[0] = 0x1eb60d0;
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                r[3].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29ba30;
                r[6] = r[17];
                r[7] = r[16];
                r[8] = r[2];
                if (call.callGuest(8, 0x105058, 0x1b3cdc)) // sprintf
                    return;
            L1b3cdc:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                f[12] = word(call, call.sp() + 0xa8);
                if (call.callGuest(8, 0x111240, 0x1b3cfc)) // fptodp
                    return;
            L1b3cfc:
                r[1].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[3].ud[0] = 0x1eb0000;
                r[3].ud[0] = 0x1eb60d0;
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                r[3].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29ba48;
                r[6] = r[2];
                if (call.callGuest(8, 0x105058, 0x1b3d28)) // sprintf
                    return;
            L1b3d28:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                f[12] = word(call, call.sp() + 0xac);
                if (call.callGuest(8, 0x111240, 0x1b3d48)) // fptodp
                    return;
            L1b3d48:
                r[1].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[3].ud[0] = 0x1eb0000;
                r[3].ud[0] = 0x1eb60d0;
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                r[3].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29ba58;
                r[6] = r[2];
                if (call.callGuest(8, 0x105058, 0x1b3d74)) // sprintf
                    return;
            L1b3d74:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                f[12] = f[20];
                if (call.callGuest(8, 0x111240, 0x1b3d94)) // fptodp
                    return;
            L1b3d94:
                r[1].ud[0] = 0x1eb0000;
                r[4].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[3].ud[0] = 0x1eb0000;
                r[3].ud[0] = 0x1eb60d0;
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                r[3].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29ba68;
                r[6] = r[2];
                if (call.callGuest(8, 0x105058, 0x1b3dc0)) // sprintf
                    return;
            L1b3dc0:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = 0x1eb0000;
                r[2].ud[0] = 0x1eb60d0;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[3].ud[0] = sx(world().nowDngMap);
                r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29ba80;
                r[6].ud[0] = sx(DC_FIELD(DngMap, randomSeed, call.ram, r[3].uw[0]));
                if (call.callGuest(8, 0x105058, 0x1b3e04)) // sprintf
                    return;
            L1b3e04:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = 0x1eb0000;
                r[2].ud[0] = 0x1eb60d0;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29baa0;
                r[6].ud[0] = sx(gpWord(call, -0x6bdc));
                if (call.callGuest(8, 0x105058, 0x1b3e44)) // sprintf
                    return;
            L1b3e44:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                r[4].ud[0] = sx(w.dunEventMan);
                r[5].ud[0] = sx(call.sp() + 0xb0);
                if (call.callGuest(8, 0x1cccd0, 0x1b3e68)) // CDungeonEventMan::SearchDataSlotPos
                    return;
            L1b3e68:
                if (r[2].ud[0] == 0)
                    goto L1b3e70;
            L1b3e70:
                r[4].ud[0] = sx(w.dunEventMan);
                if (call.callGuest(8, 0x1ccad0, 0x1b3e7c)) // CDungeonEventMan::GetDataNum
                    return;
            L1b3e7c:
                r[6] = r[2];
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = 0x1eb0000;
                r[2].ud[0] = 0x1eb60d0;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29bab8;
                if (call.callGuest(8, 0x105058, 0x1b3ea8)) // sprintf
                    return;
            L1b3ea8:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
                r[2].ud[0] = 0x200;
                word(call, call.sp() + 0x130) = r[2].uw[0];
                r[2].ud[0] = 0x280;
                word(call, call.sp() + 0x134) = r[2].uw[0];
                r[2].ud[0] = 0x1000;
                word(call, call.sp() + 0x138) = r[2].uw[0];
                r[2].ud[0] = 0x700;
                word(call, call.sp() + 0x13c) = r[2].uw[0];
                r[4].ud[0] = sx(call.sp() + 0x130);
                r[5].ud[0] = 8;
                r[6] = r[5];
                r[7] = r[5];
                r[8].ud[0] = 0x60;
                if (call.callGuest(8, 0x12fa70, 0x1b3ef8)) // MGFillBox
                    return;
            L1b3ef8:
                r[2].ud[0] = 0x1eb0000;
                r[4].ud[0] = 0x1eb60d0;
                if (call.callGuest(8, 0x13df40, 0x1b3f08)) // CDebugFont::Draw
                    return;
            }
        L1b3f08:
        }
        else
        {
            r[2].ud[0] = 0x1eb0000;
            r[4].ud[0] = 0x1eb60ec;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29bac8;
            if (call.callGuest(8, 0x105058, 0x1b3f28)) // sprintf
                return;
        L1b3f28:
            r[1].ud[0] = 0x1eb0000;
            dbgMsg(call.ram).textLen = r[2].uw[0];
            r[3].ud[0] = sx(call.sp() + 0x150);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7848));
            dword(call, r[3].uw[0]) = r[2].ud[0];
            r[3].ud[0] = sx(call.sp() + 0x158);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7840));
            dword(call, r[3].uw[0]) = r[2].ud[0];
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x26b160;
            r[4].ud[0] = sx(call.sp() + 0xf0);
            lq(call.ram, r[2].uw[0], &r[3]);
            r[2].ud[0] = debugSetting44Names(call.ram).names45;
            sq(call.ram, r[4].uw[0], &r[3]);
            dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
            r[2].ud[0] = 0x270000;
            r[4].ud[0] = 0x26b178;
            r[3].ud[0] = sx(call.sp() + 0x160);
            r[2].ud[0] = dword(call, r[4].uw[0]);
            f[0] = debugSetting50Names(call.ram).name2;
            dword(call, r[3].uw[0]) = r[2].ud[0];
            word(call, r[3].uw[0] + 0x8) = f[0];
            r[16] = {};
            goto L1b4630;
        L1b3f8c:
            r[2].ud[0] = sx(w.debugInfoPage);
            if (r[2].ud[0] == r[16].ud[0])
            {
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = 0x1eb0000;
                r[2].ud[0] = 0x1eb60d0;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29bad0;
                if (call.callGuest(8, 0x105058, 0x1b3fc0)) // sprintf
                    return;
            L1b3fc0:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
            }
            else
            {
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = 0x1eb0000;
                r[2].ud[0] = 0x1eb60d0;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                r[2].ud[0] = 0x2a0000;
                r[5].ud[0] = 0x29bad8;
                if (call.callGuest(8, 0x105058, 0x1b4004)) // sprintf
                    return;
            L1b4004:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
            }
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x26b0e0;
            r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[3].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = 0x8c;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 0x82;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 0x78;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 0x5a;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[2].ud[0] = 0x6e;
                            if (r[3].ud[0] != r[2].ud[0])
                            {
                                r[2].ud[0] = 0x50;
                                if (r[3].ud[0] != r[2].ud[0])
                                {
                                    r[2].ud[0] = 0x64;
                                    if (r[3].ud[0] != r[2].ud[0])
                                    {
                                        r[2].ud[0] = 0x96;
                                        if (r[3].ud[0] != r[2].ud[0])
                                        {
                                            r[2].ud[0] = 0xa;
                                            if (r[3].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 0x1e;
                                                if (r[3].ud[0] != r[2].ud[0])
                                                {
                                                    r[2].ud[0] = 0x32;
                                                    if (r[3].ud[0] != r[2].ud[0])
                                                    {
                                                        r[2].ud[0] = 0x14;
                                                        if (r[3].ud[0] != r[2].ud[0])
                                                        {
                                                            r[2].ud[0] = 0x46;
                                                            if (r[3].ud[0] != r[2].ud[0])
                                                            {
                                                                r[2].ud[0] = 0x29;
                                                                if (r[3].ud[0] != r[2].ud[0])
                                                                {
                                                                    r[2].ud[0] = 0x28;
                                                                    if (r[3].ud[0] != r[2].ud[0])
                                                                    {
                                                                        if (r[3].ud[0] != 0)
                                                                        {
                                                                            goto L1b462c;
                                                                        }
                                                                        r[1].ud[0] = 0x1eb0000;
                                                                        r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                                        r[2].ud[0] = 0x1eb0000;
                                                                        r[2].ud[0] = 0x1eb60d0;
                                                                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                        r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                                                                        r[5].ud[0] = sx(word(call, r[18].uw[0]));
                                                                        if (call.callGuest(8, 0x105058, 0x1b4110)) // sprintf
                                                                            return;
                                                                    L1b4110:
                                                                        r[1].ud[0] = 0x1eb0000;
                                                                        r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                                        r[1].ud[0] = 0x1eb0000;
                                                                        dbgMsg(call.ram).textLen = r[2].uw[0];
                                                                        goto L1b462c;
                                                                    }
                                                                    r[1].ud[0] = 0x1eb0000;
                                                                    r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                                    r[2].ud[0] = 0x1eb0000;
                                                                    r[2].ud[0] = 0x1eb60d0;
                                                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                    r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                                                                    r[5].ud[0] = sx(word(call, r[18].uw[0]));
                                                                    r[1].ud[0] = 0x1d50000;
                                                                    r[6].ud[0] = sx(world().debugStatus.setting20);
                                                                    if (call.callGuest(8, 0x105058, 0x1b4158)) // sprintf
                                                                        return;
                                                                L1b4158:
                                                                    r[1].ud[0] = 0x1eb0000;
                                                                    r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                                    r[1].ud[0] = 0x1eb0000;
                                                                    dbgMsg(call.ram).textLen = r[2].uw[0];
                                                                    goto L1b462c;
                                                                }
                                                                r[1].ud[0] = 0x1d50000;
                                                                r[3].ud[0] = sx(world().debugStatus.setting24);
                                                                r[2].ud[0] = sx(0xffffffff);
                                                                if (r[3].ud[0] == r[2].ud[0])
                                                                {
                                                                    r[1].ud[0] = 0x1eb0000;
                                                                    r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                                    r[2].ud[0] = 0x1eb0000;
                                                                    r[2].ud[0] = 0x1eb60d0;
                                                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                    r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                                                                    r[5].ud[0] = sx(word(call, r[18].uw[0]));
                                                                    r[2].ud[0] = 0x2a0000;
                                                                    r[6].ud[0] = 0x29b8c8;
                                                                    if (call.callGuest(8, 0x105058, 0x1b41b4)) // sprintf
                                                                        return;
                                                                L1b41b4:
                                                                    r[1].ud[0] = 0x1eb0000;
                                                                    r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                                    r[1].ud[0] = 0x1eb0000;
                                                                    dbgMsg(call.ram).textLen = r[2].uw[0];
                                                                    goto L1b462c;
                                                                }
                                                                r[6].ud[0] = sx(r[3].uw[0] + 0x1);
                                                                r[4].ud[0] = sx(call.sp() + 0x110);
                                                                r[2].ud[0] = 0x2a0000;
                                                                r[5].ud[0] = 0x29bae0;
                                                                if (call.callGuest(8, 0x105058, 0x1b41e8)) // sprintf
                                                                    return;
                                                            L1b41e8:
                                                                r[1].ud[0] = 0x1eb0000;
                                                                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                                r[2].ud[0] = 0x1eb0000;
                                                                r[2].ud[0] = 0x1eb60d0;
                                                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                                r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                                                                r[5].ud[0] = sx(word(call, r[18].uw[0]));
                                                                r[6].ud[0] = sx(call.sp() + 0x110);
                                                                if (call.callGuest(8, 0x105058, 0x1b4210)) // sprintf
                                                                    return;
                                                            L1b4210:
                                                                r[1].ud[0] = 0x1eb0000;
                                                                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                                r[1].ud[0] = 0x1eb0000;
                                                                dbgMsg(call.ram).textLen = r[2].uw[0];
                                                                goto L1b462c;
                                                            }
                                                            r[1].ud[0] = 0x1eb0000;
                                                            r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                            r[2].ud[0] = 0x1eb0000;
                                                            r[2].ud[0] = 0x1eb60d0;
                                                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                            r[1].ud[0] = 0x1d50000;
                                                            r[2].ud[0] = sx(world().debugStatus.setting28);
                                                            r[2].ud[0] = sx(r[2].uw[0] << 2);
                                                            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                                                            r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                                                            r[5].ud[0] = sx(word(call, r[18].uw[0]));
                                                            r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x150));
                                                            if (call.callGuest(8, 0x105058, 0x1b4264)) // sprintf
                                                                return;
                                                        L1b4264:
                                                            r[1].ud[0] = 0x1eb0000;
                                                            r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                            r[1].ud[0] = 0x1eb0000;
                                                            dbgMsg(call.ram).textLen = r[2].uw[0];
                                                            goto L1b462c;
                                                        }
                                                        r[1].ud[0] = 0x1eb0000;
                                                        r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                        r[2].ud[0] = 0x1eb0000;
                                                        r[2].ud[0] = 0x1eb60d0;
                                                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                        r[1].ud[0] = 0x1d50000;
                                                        r[2].ud[0] = sx(world().debugStatus.setting14);
                                                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                                                        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                                                        r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                                                        r[5].ud[0] = sx(word(call, r[18].uw[0]));
                                                        r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x150));
                                                        if (call.callGuest(8, 0x105058, 0x1b42b8)) // sprintf
                                                            return;
                                                    L1b42b8:
                                                        r[1].ud[0] = 0x1eb0000;
                                                        r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                        r[1].ud[0] = 0x1eb0000;
                                                        dbgMsg(call.ram).textLen = r[2].uw[0];
                                                        goto L1b462c;
                                                    }
                                                    r[1].ud[0] = 0x1eb0000;
                                                    r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                    r[2].ud[0] = 0x1eb0000;
                                                    r[2].ud[0] = 0x1eb60d0;
                                                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                    r[1].ud[0] = 0x1d50000;
                                                    r[2].ud[0] = sx(world().debugStatus.setting10);
                                                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                                                    r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                                                    r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                                                    r[5].ud[0] = sx(word(call, r[18].uw[0]));
                                                    r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x150));
                                                    if (call.callGuest(8, 0x105058, 0x1b430c)) // sprintf
                                                        return;
                                                L1b430c:
                                                    r[1].ud[0] = 0x1eb0000;
                                                    r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                    r[1].ud[0] = 0x1eb0000;
                                                    dbgMsg(call.ram).textLen = r[2].uw[0];
                                                    goto L1b462c;
                                                }
                                                r[1].ud[0] = 0x1eb0000;
                                                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                r[2].ud[0] = 0x1eb0000;
                                                r[2].ud[0] = 0x1eb60d0;
                                                r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                                r[1].ud[0] = 0x1d50000;
                                                r[2].ud[0] = sx(world().debugStatus.setting18);
                                                r[2].ud[0] = sx(r[2].uw[0] << 2);
                                                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                                                r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                                                r[5].ud[0] = sx(word(call, r[18].uw[0]));
                                                r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x150));
                                                if (call.callGuest(8, 0x105058, 0x1b4360)) // sprintf
                                                    return;
                                            L1b4360:
                                                r[1].ud[0] = 0x1eb0000;
                                                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                                r[1].ud[0] = 0x1eb0000;
                                                dbgMsg(call.ram).textLen = r[2].uw[0];
                                                goto L1b462c;
                                            }
                                            r[1].ud[0] = 0x1eb0000;
                                            r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                            r[2].ud[0] = 0x1eb0000;
                                            r[2].ud[0] = 0x1eb60d0;
                                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                            r[1].ud[0] = 0x1d50000;
                                            r[2].ud[0] = sx(world().debugStatus.setting0C);
                                            r[2].ud[0] = sx(r[2].uw[0] << 2);
                                            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                                            r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                                            r[5].ud[0] = sx(word(call, r[18].uw[0]));
                                            r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x150));
                                            if (call.callGuest(8, 0x105058, 0x1b43b4)) // sprintf
                                                return;
                                        L1b43b4:
                                            r[1].ud[0] = 0x1eb0000;
                                            r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                            r[1].ud[0] = 0x1eb0000;
                                            dbgMsg(call.ram).textLen = r[2].uw[0];
                                            goto L1b462c;
                                        }
                                        r[1].ud[0] = 0x1eb0000;
                                        r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                        r[2].ud[0] = 0x1eb0000;
                                        r[2].ud[0] = 0x1eb60d0;
                                        r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                        r[1].ud[0] = 0x1d50000;
                                        r[2].ud[0] = sx(world().debugStatus.setting50);
                                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                                        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                                        r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                                        r[5].ud[0] = sx(word(call, r[18].uw[0]));
                                        r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x160));
                                        if (call.callGuest(8, 0x105058, 0x1b4408)) // sprintf
                                            return;
                                    L1b4408:
                                        r[1].ud[0] = 0x1eb0000;
                                        r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                        r[1].ud[0] = 0x1eb0000;
                                        dbgMsg(call.ram).textLen = r[2].uw[0];
                                        goto L1b462c;
                                    }
                                    r[1].ud[0] = 0x1eb0000;
                                    r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                    r[2].ud[0] = 0x1eb0000;
                                    r[2].ud[0] = 0x1eb60d0;
                                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                    r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                                    r[5].ud[0] = sx(word(call, r[18].uw[0]));
                                    r[1].ud[0] = 0x1d50000;
                                    r[6].ud[0] = sx(world().debugStatus.setting38);
                                    r[1].ud[0] = 0x1d50000;
                                    r[7].ud[0] = sx(world().debugStatus.setting3C);
                                    if (call.callGuest(8, 0x105058, 0x1b4458)) // sprintf
                                        return;
                                L1b4458:
                                    r[1].ud[0] = 0x1eb0000;
                                    r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                    r[1].ud[0] = 0x1eb0000;
                                    dbgMsg(call.ram).textLen = r[2].uw[0];
                                    goto L1b462c;
                                }
                                r[1].ud[0] = 0x1eb0000;
                                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                r[2].ud[0] = 0x1eb0000;
                                r[2].ud[0] = 0x1eb60d0;
                                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                                r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                                r[5].ud[0] = sx(word(call, r[18].uw[0]));
                                if (call.callGuest(8, 0x105058, 0x1b4498)) // sprintf
                                    return;
                            L1b4498:
                                r[1].ud[0] = 0x1eb0000;
                                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                                r[1].ud[0] = 0x1eb0000;
                                dbgMsg(call.ram).textLen = r[2].uw[0];
                                goto L1b462c;
                            }
                            r[1].ud[0] = 0x1eb0000;
                            r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                            r[2].ud[0] = 0x1eb0000;
                            r[2].ud[0] = 0x1eb60d0;
                            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                            r[1].ud[0] = 0x1d50000;
                            r[2].ud[0] = sx(world().debugStatus.setting40);
                            r[2].ud[0] = sx(r[2].uw[0] << 2);
                            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                            r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                            r[5].ud[0] = sx(word(call, r[18].uw[0]));
                            r[6].ud[0] = sx(word(call, r[2].uw[0] + 0x158));
                            if (call.callGuest(8, 0x105058, 0x1b44ec)) // sprintf
                                return;
                        L1b44ec:
                            r[1].ud[0] = 0x1eb0000;
                            r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                            r[1].ud[0] = 0x1eb0000;
                            dbgMsg(call.ram).textLen = r[2].uw[0];
                            goto L1b462c;
                        }
                        r[1].ud[0] = 0x1eb0000;
                        r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                        r[2].ud[0] = 0x1eb0000;
                        r[2].ud[0] = 0x1eb60d0;
                        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                        r[5].ud[0] = sx(word(call, r[18].uw[0]));
                        r[1].ud[0] = 0x1d50000;
                        r[6].ud[0] = sx(world().debugStatus.setting2C);
                        if (call.callGuest(8, 0x105058, 0x1b4534)) // sprintf
                            return;
                    L1b4534:
                        r[1].ud[0] = 0x1eb0000;
                        r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                        r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                        r[1].ud[0] = 0x1eb0000;
                        dbgMsg(call.ram).textLen = r[2].uw[0];
                        goto L1b462c;
                    }
                    r[1].ud[0] = 0x1eb0000;
                    r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                    r[2].ud[0] = 0x1eb0000;
                    r[2].ud[0] = 0x1eb60d0;
                    r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[1].ud[0] = 0x1d50000;
                    r[2].ud[0] = sx(world().debugStatus.setting44);
                    r[2].ud[0] = sx(r[2].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                    r[4].ud[0] = sx(r[3].uw[0] + 0x1c);
                    r[5].ud[0] = sx(word(call, r[18].uw[0]));
                    r[6].ud[0] = sx(word(call, r[2].uw[0] + 0xf0));
                    if (call.callGuest(8, 0x105058, 0x1b4588)) // sprintf
                        return;
                L1b4588:
                    r[1].ud[0] = 0x1eb0000;
                    r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[1].ud[0] = 0x1eb0000;
                    dbgMsg(call.ram).textLen = r[2].uw[0];
                    goto L1b462c;
                }
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = 0x1eb0000;
                r[2].ud[0] = 0x1eb60d0;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                r[5].ud[0] = sx(word(call, r[18].uw[0]));
                r[1].ud[0] = 0x1d50000;
                r[6].ud[0] = sx(world().debugStatus.setting48);
                if (call.callGuest(8, 0x105058, 0x1b45d0)) // sprintf
                    return;
            L1b45d0:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
            }
            else
            {
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = 0x1eb0000;
                r[2].ud[0] = 0x1eb60d0;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x1c);
                r[5].ud[0] = sx(word(call, r[18].uw[0]));
                r[1].ud[0] = 0x1d50000;
                r[6].ud[0] = sx(world().debugStatus.setting4C);
                if (call.callGuest(8, 0x105058, 0x1b4618)) // sprintf
                    return;
            L1b4618:
                r[1].ud[0] = 0x1eb0000;
                r[3].ud[0] = sx(dbgMsg(call.ram).textLen);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[1].ud[0] = 0x1eb0000;
                dbgMsg(call.ram).textLen = r[2].uw[0];
            }
        L1b462c:
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L1b4630:
            r[17].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = 0x270000;
            r[2].ud[0] = 0x26b120;
            r[18].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
            r[2].ud[0] = sx(word(call, r[18].uw[0]));
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x1b3f8c))
                    return;
                goto L1b3f8c;
            }
            r[2].ud[0] = 0x200;
            word(call, call.sp() + 0x140) = r[2].uw[0];
            r[2].ud[0] = 0x280;
            word(call, call.sp() + 0x144) = r[2].uw[0];
            r[2].ud[0] = 0x1000;
            word(call, call.sp() + 0x148) = r[2].uw[0];
            r[2].ud[0] = 0x700;
            word(call, call.sp() + 0x14c) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x140);
            r[5].ud[0] = 8;
            r[6] = r[5];
            r[7] = r[5];
            r[8].ud[0] = 0x60;
            if (call.callGuest(8, 0x12fa70, 0x1b4688)) // MGFillBox
                return;
        L1b4688:
            r[2].ud[0] = 0x1eb0000;
            r[4].ud[0] = 0x1eb60d0;
            if (call.callGuest(8, 0x13df40, 0x1b4698)) // CDebugFont::Draw
                return;
        }
    L1b4698:
        f[31] = word(call, call.sp() + 0x2c);
        f[30] = word(call, call.sp() + 0x28);
        f[29] = word(call, call.sp() + 0x24);
        f[28] = word(call, call.sp() + 0x20);
        f[27] = word(call, call.sp() + 0x1c);
        f[26] = word(call, call.sp() + 0x18);
        f[25] = word(call, call.sp() + 0x14);
        f[24] = word(call, call.sp() + 0x10);
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x170, saves);
    }
    DC_RESUMES(0x1b3780, 0x1b380c, 0x1b3828, 0x1b383c, 0x1b384c, 0x1b385c, 0x1b3868, 0x1b3878, 0x1b3888, 0x1b38b8,
               0x1b3908, 0x1b3994, 0x1b39a4, 0x1b39b4, 0x1b39e8, 0x1b3a08, 0x1b3a18, 0x1b3a28, 0x1b3a5c, 0x1b3a7c,
               0x1b3a8c, 0x1b3a9c, 0x1b3ad0, 0x1b3b0c, 0x1b3b2c, 0x1b3b3c, 0x1b3b4c, 0x1b3b80, 0x1b3ba0, 0x1b3bb0,
               0x1b3bc0, 0x1b3bf4, 0x1b3c14, 0x1b3c24, 0x1b3c34, 0x1b3c68, 0x1b3c88, 0x1b3c98, 0x1b3ca8, 0x1b3cdc,
               0x1b3cfc, 0x1b3d28, 0x1b3d48, 0x1b3d74, 0x1b3d94, 0x1b3dc0, 0x1b3e04, 0x1b3e44, 0x1b3e68, 0x1b3e7c,
               0x1b3ea8, 0x1b3ef8, 0x1b3f08, 0x1b3f28, 0x1b3fc0, 0x1b4004, 0x1b4110, 0x1b4158, 0x1b41b4, 0x1b41e8,
               0x1b4210, 0x1b4264, 0x1b42b8, 0x1b430c, 0x1b4360, 0x1b43b4, 0x1b4408, 0x1b4458, 0x1b4498, 0x1b44ec,
               0x1b4534, 0x1b4588, 0x1b45d0, 0x1b4618, 0x1b3f8c, 0x1b4688, 0x1b4698);

    // DebugInfomationInit(): a leaf (no calls).
    DC_ROUTINE(0x1b46f0, "DebugInfomationInit__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.page = 0;
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting04 = 0;
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting08 = 0;
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting0C = 0;
        r[4].ud[0] = 1;
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting14 = r[4].uw[0];
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting18 = 0;
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting10 = 0;
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting1C = 0;
        r[3].ud[0] = 0x96;
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting20 = r[3].uw[0];
        r[3].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting24 = r[3].uw[0];
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting28 = 0;
        r[3].ud[0] = 0x64;
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting2C = r[3].uw[0];
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting30 = 0;
        r[3].ud[0] = 0x10;
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting34 = r[3].uw[0];
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting38 = 0;
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting3C = r[3].uw[0];
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting40 = 0;
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting44 = 0;
        r[3].ud[0] = 0x190;
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting48 = r[3].uw[0];
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting4C = r[4].uw[0];
        r[1].ud[0] = 0x1d50000;
        world().debugStatus.setting50 = 0;
        return;
    }
}
