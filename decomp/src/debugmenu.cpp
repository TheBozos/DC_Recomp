// The debug start menu (MenuLoop): "Dark Cloud Ver2.17 2001/05/11" and nine rows (0x251F50's names: game start,
// a town e01..e05, a dungeon floor, the interior, dungeon and opening starts, an event, the memory card's slot, the
// language), moved through with the pad and printed with the debug font (its text at 0x1CE735C, its length at
// 0x1CE7358, drawn through GetVif1Packet's packet, ReloadTexture and CDebugFont::Draw, which the port runs natively).
// Its cursor, the town, the floor, the event and its first-call byte are native (world.h: debugMenu...), as are the
// memory card's slot (saveMenuMode) and main's mode and floor it sets (mainMode, mainSubMap); the language (gp -
// 0x7968) and main's map words (gp - 0x72D8, gp - 0x72DC) stay in guest RAM.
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
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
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
        constexpr int16_t kMode = -0x72dc, kCount = -0x72d8;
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
            default: return reinterpret_cast<int32_t &>(gpWord(call, -0x7968));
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
            r[2].ud[0] = sx(gpWord(call, -0x7968));
            if (sd(r[2].ud[0]) < 0)
                gpWord(call, -0x7968) = 0;
            r[2].ud[0] = sx(gpWord(call, -0x7968));
            r[1].ud[0] = sd(r[2].ud[0]) < 7 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = 6;
                gpWord(call, -0x7968) = 6;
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
        r[7].ud[0] = sx(gpWord(call, -0x7968));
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
        if (r[2].ud[0] != 0)
            goto pick;
        if (down(0x10, 0x1425f0))
            return;
    cancel:
        if (r[2].ud[0] == 0)
        {
            r[2] = {};
            goto out;
        }
    pick:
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
        gpWord(call, -0x7960) = r[2].uw[0];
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
        gpWord(call, kMode) = r[2].uw[0];
        r[2].ud[0] = 2;
        w.mainMode = 2;
        r[2].ud[0] = 1;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(w.debugMenuTown));
            gpWord(call, kMode) = r[2].uw[0];
            w.mainSubMap = r[2].uw[0];
        }
        r[2].ud[0] = 2;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(static_cast<uint32_t>(w.debugMenuFloor));
            r[2].ud[0] = sx(r[2].uw[0] + 0xb);
            gpWord(call, kMode) = r[2].uw[0];
            r[2].ud[0] = sx(gpWord(call, kMode));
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
            goto picked;
        }
        r[2].ud[0] = 7;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0xd;
            w.mainMode = 0xd;
            goto picked;
        }
        r[3].ud[0] = sx(gpWord(call, kMode));
        gpWord(call, kCount) = r[3].uw[0];
        r[2].ud[0] = 0xc8;
        if (r[3].ud[0] == r[2].ud[0])
        {
            gpWord(call, kMode) = 0;
            r[2].ud[0] = 9;
            w.mainMode = 9;
        }
        r[3].ud[0] = sx(gpWord(call, kMode));
        r[2].ud[0] = 0x320;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(gpWord(call, kCount));
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            gpWord(call, kCount) = r[2].uw[0];
            gpWord(call, kMode) = 0;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(0x1cbc440);
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x2993e0); // "title"
            if (call.callGuest(8, 0x105568, 0x142758)) // strcpy
                return;
            goto titled;
        }
        goto last;
    titled:
        r[2].ud[0] = 1;
        w.mainMode = 1;
    last:
        r[3].ud[0] = sx(gpWord(call, kMode));
        r[2].ud[0] = 0x190;
        if (r[3].ud[0] == r[2].ud[0])
        {
            gpWord(call, kMode) = 0;
            r[2].ud[0] = 5;
            w.mainMode = 5;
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
}
