// The Atla menu's first page (the town's "Georama" parts menu): InitMenuAtora1 sets it up: the personal board, the
// texture blocks given (the village block, the parts block, the buffer aligned), its two message objects preset, the
// select slots emptied, the event flag off and the cursor (the save's menu cursor) restored. The village texture block
// left guest RAM for the native world (world.h: atoraVillageBlock); the rest of its record stays. MenuAtoraAfterFadeIn
// opens Atla's message window once the menu has faded in. The parts page (InitMenuAtoraSelect, MenuAtoraSelectKey): its
// village's pack read into the buffer InitMenuAtora1 aligned, which left guest RAM (world.h: atoraSelectBuffer).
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
        uint64_t sh(uint16_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(v))); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void InitMenuAtora1(int mode, int town, int *blocks, uchar *buffer): the mode and town kept, the personal
    // board (the save's dungeon status, town + 3, 2); the blocks (the village's, the parts'), the buffer (aligned),
    // nothing used of it; both message objects preset (4), the slots' marks -1, the third object's text 256 bytes
    // cleared, its colour the language's of gp - 0x76B0's, ten slots 999 / -1. The page's cursor from the save's
    // menu cursor when its first half is 0 (its + 0x1C: 0 or 1, the part at + 8 for 0, the row (+ 8) / 5 - 2 at
    // least 0 for 1), else all 0; with the event flag, the part from 0x1DA8268.
    DC_ROUTINE(0x21a130, "InitMenuAtora1__FiiPiP1", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21a164: goto status;
        case 0x21a180: goto board;
        case 0x21a1b0: goto aligned;
        case 0x21a1d4: goto preset1;
        case 0x21a20c: goto preset2;
        case 0x21a234: goto cleared;
        case 0x21a264: goto language;
        case 0x21a28c: goto slot;
        case 0x21a318: goto flagged;
        case 0x21a324: goto cursor;
        case 0x21a40c: goto eventFlag;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).mode = r[4].uw[0];
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x1581e0, 0x21a164)) // CSaveData::GetDngStatus
            return;
    status:
        r[7].ud[0] = sx(r[16].uw[0] + 3);
        r[4] = r[2];
        r[2].ud[0] = 0x1db0000;
        r[5].ud[0] = sx(0x1da80e4);
        r[6].ud[0] = 2;
        if (call.callGuest(8, 0x22e740, 0x21a180)) // InitPersonalBoardMode
            return;
    board:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(commonMenuMes2(call.ram).textBuf);
        menuAtoraSel(call.ram).savedMesBuff = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0]));
        w.atoraVillageBlock = r[2].uw[0];
        r[2].ud[0] = sx(word(call, r[18].uw[0] + 4));
        w.atoraPartsBlock = r[2].uw[0];
        w.atoraSelectBuffer = r[17].uw[0];
        r[4] = r[17];
        if (call.callGuest(8, 0x22bc00, 0x21a1b0)) // MenuCalcBufAlignment
            return;
    aligned:
        w.atoraSelectBuffer = r[2].uw[0];
        w.atoraSelectLoaded = 0;
        menuAtoraSel(call.ram).town = r[16].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da3b10);
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x14da60, 0x21a1d4)) // ClsMes::Preset
            return;
    preset1:
        r[1].ud[0] = 0x1da0000;
        commonMenuMes3(call.ram).frameStyle = 0;
        commonMenuMes3(call.ram).bottomMark = 0;
        r[2].ud[0] = sx(0xffffffffu);
        commonMenuMes3(call.ram).anchorMode = 0xffffffff;
        commonMenuMes3(call.ram).mesId = 0xffffffff;
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da52d0);
        r[5].ud[0] = 4;
        if (call.callGuest(8, 0x14da60, 0x21a20c))
            return;
    preset2:
        r[2].ud[0] = sx(0x1cf8e40);
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).glyphBuf = r[2].uw[0];
        r[4].ud[0] = sx(atoraNameMes(call.ram).glyphBuf);
        r[5] = {};
        r[6].ud[0] = 0x100;
        if (call.callGuest(8, 0x103568, 0x21a234)) // memset
            return;
    cleared:
        r[2].ud[0] = 4;
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).maxRows = 4;
        r[4].ud[0] = sx(call.sp() + 0x48);
        call.ctx->fu[0] = gpWord(call, -0x76b0);
        r[3].ud[0] = sh(half(call, call.gpRelative(-0x76ac)));
        r[2].ud[0] = *Ptr<uint8_t>{call.ram, call.gpRelative(-0x76aa)};
        word(call, r[4].uw[0]) = call.ctx->fu[0];
        half(call, r[4].uw[0] + 4) = static_cast<uint16_t>(r[3].uw[0]);
        *Ptr<uint8_t>{call.ram, r[4].uw[0] + 6} = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x22ba00, 0x21a264)) // GetMenuLangFlag
            return;
    language:
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(*Ptr<int8_t>{call.ram, r[2].uw[0] + 0x48}));
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).cellW = r[2].uw[0];
        r[2].ud[0] = 2;
        atoraNameMes(call.ram).glyphWidthMode = 2;
        r[4] = {};
        goto slotTest;
    slot:
        r[3].ud[0] = 0x3e7;
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(0x1da69b0 + r[5].uw[0]);
        word(call, r[2].uw[0]) = 0x3e7;
        r[3].ud[0] = sx(0xffffffffu);
        r[2].ud[0] = sx(0x1da69d8 + r[5].uw[0]);
        word(call, r[2].uw[0]) = 0xffffffff;
        r[4].ud[0] = sx(r[4].uw[0] + 1);
    slotTest:
        r[2].ud[0] = static_cast<int64_t>(r[4].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x21a28c))
                return;
            goto slot;
        }
        r[2].ud[0] = sx(0xffffffffu);
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).mesId = 0xffffffff;
        r[3].ud[0] = 1;
        atoraNameMes(call.ram).shiftPunct = 1;
        r[2].ud[0] = sx(0x1da8114);
        world().atoraTipInfo = r[2].uw[0];
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).choicePart = 0;
        menuAtoraSel(call.ram).row = 0;
        menuAtoraSel(call.ram).step = 1;
        menuAtoraSel(call.ram).frames = 0;
        r[4] = {};
        if (call.callGuest(8, 0x21a0a0, 0x21a318)) // SetMenuAtraEventFlag
            return;
    flagged:
        r[4].ud[0] = sx(world().saveDataPtr);
        if (call.callGuest(8, 0x157b40, 0x21a324)) // CSaveData::GetMenuCursor
            return;
    cursor:
        r[3].ud[0] = sh(half(call, r[2].uw[0]));
        if (r[3].ud[0] != 0)
        {
            menuAtoraSel(call.ram).page = 0;
            menuAtoraSel(call.ram).part = 0;
            menuAtoraSel(call.ram).row = 0;
        }
        else
        {
            r[3].ud[0] = sh(half(call, r[2].uw[0] + 0x1c));
            menuAtoraSel(call.ram).page = r[3].uw[0];
            r[3].ud[0] = sx(menuAtoraSel(call.ram).page);
            if (static_cast<int64_t>(r[3].ud[0]) < 0 || static_cast<int64_t>(r[3].ud[0]) >= 2)
                menuAtoraSel(call.ram).page = 0;
            r[4].ud[0] = sh(half(call, r[2].uw[0] + 8));
            r[3].ud[0] = sx(menuAtoraSel(call.ram).page);
            r[2].ud[0] = 1;
            if (r[3].ud[0] == 1)
            {
                menuAtoraSel(call.ram).row = r[4].uw[0];
                r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
                r[2].ud[0] = 5;
                bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
                r[2].ud[0] = call.ctx->lo;
                r[2].ud[0] = sx(r[2].uw[0] - 2);
                menuAtoraSel(call.ram).boardScroll = r[2].uw[0];
                r[2].ud[0] = sx(menuAtoraSel(call.ram).boardScroll);
                if (static_cast<int64_t>(r[2].ud[0]) < 0)
                    menuAtoraSel(call.ram).boardScroll = 0;
            }
            else if (r[3].ud[0] == 0)
                menuAtoraSel(call.ram).part = static_cast<uint16_t>(r[4].uw[0]);
        }
        r[1].ud[0] = 0x1db0000;
        if (call.callGuest(8, 0x21a090, 0x21a40c)) // GetMenuAtraEventFlag
            return;
    eventFlag:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sh(menuAtoraSel(call.ram).eventPart);
            menuAtoraSel(call.ram).part = static_cast<uint16_t>(r[3].uw[0]);
        }
        call.close(0x50, saves);
    }
    DC_RESUMES(0x21a130, 0x21a164, 0x21a180, 0x21a1b0, 0x21a1d4, 0x21a20c, 0x21a234, 0x21a264, 0x21a28c, 0x21a318,
               0x21a324, 0x21a40c);

    // void MenuAtoraAfterFadeIn(): Atla's message window (0x1DA2350) given Atla's messages (world.h: atoraMesFile),
    // 0x1DA3A0C -1, and opened on the message of the cursor's part (AtoraMsgNoGet of the halves at 0x1DA80DC, + 1000;
    // 0 when there is none).
    DC_ROUTINE(0x21a0b0, "MenuAtoraAfterFadeIn__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        constexpr uint32_t kWindow = 0x1da2350;
        switch (call.from)
        {
        case 0x21a0cc: goto set;
        case 0x21a0f4: goto got;
        case 0x21a11c: goto out;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(kWindow);
        r[5].ud[0] = sx(world().atoraMesFile);
        if (call.callGuest(8, 0x14da00, 0x21a0cc)) // ClsMes::SetBuff
            return;
    set:
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1db0000;
        commonMenuMes2(call.ram).mesId = 0xffffffff;
        r[4].ud[0] = sh(menuAtoraSel(call.ram).village);
        r[5].ud[0] = sh(menuAtoraSel(call.ram).part);
        r[6] = {};
        if (call.callGuest(8, 0x218da0, 0x21a0f4)) // AtoraMsgNoGet
            return;
    got:
        if (static_cast<int64_t>(r[2].ud[0]) < 0)
            r[5] = {};
        else
            r[5].ud[0] = sx(r[2].uw[0] + 0x3e8);
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(kWindow);
        if (call.callGuest(8, 0x150550, 0x21a11c)) // ClsMes::MakeMesWin
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x21a0b0, 0x21a0cc, 0x21a0f4, 0x21a11c);

    namespace
    {
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }

        // The Atla menu's record (0x1DA80D0..): its words and halves, r1 its upper half as the original addresses
        // them. + 0xD0 the page (0 the board, 1 the tips), + 0xD4 the mode, + 0xDC the village, + 0xDE the part,
        // + 0xE0 the list's y, + 0xE8 the village cursor, + 0xF0 the row, + 0x110 the village's elements,
        // + 0x25C the step, + 0x260 its frames.
        uint32_t &atoraWord(const Call &call, uint32_t off)
        {
            call.ctx->r[1].ud[0] = 0x1db0000;
            return word(call, 0x1da8000 + off);
        }
        uint16_t &atoraHalf(const Call &call, uint32_t off)
        {
            call.ctx->r[1].ud[0] = 0x1db0000;
            return half(call, 0x1da8000 + off);
        }
        constexpr uint32_t kSearchAtora = 0x218470, kFptosi = 0x1110b0, kMakeMesWin = 0x150550;
    }

    // void InitMenuAtoraSelect(int village): the village's parts page. Unless its textures are in (atoraSelectLoaded):
    // its "a%d.pak" by the language read in the background into the menu's buffer (world.h: atoraSelectBuffer).
    // The parts info: the town's own (0x1D19BF0) in the editor (modes 1 / 2) on its own map, else 0x1DA6AA0 loaded
    // from the save. The part kept below the board's count, the tips' row cleared when its part has none; the
    // list's y (146 - 130 x part), the cursor's place (a part to build: 38, 175; else by the row), the three parts
    // after it with their message numbers (1000 + 200 x village + the part's, 999 for none) at 0x1DA69B0, the
    // window (0x1DA52D0) made. s0 the village (then the next part), s1 the list's y, s2 the slot.
    DC_ROUTINE(0x21a440, "InitMenuAtoraSelect__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto slot = [&]() -> uint32_t & {
            r[3].ud[0] = sx(r[18].uw[0] << 2);
            r[2].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(0x1da69b0);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            return word(call, r[2].uw[0]);
        };
        switch (call.from)
        {
        case 0x21a47c: goto path;
        case 0x21a490: goto named;
        case 0x21a4a4: goto printed;
        case 0x21a4ac: goto synced;
        case 0x21a4bc: goto broken;
        case 0x21a4c4: goto started;
        case 0x21a4d8: goto reading;
        case 0x21a550: goto info;
        case 0x21a560: goto elements;
        case 0x21a578: goto next;
        case 0x21a584: goto tips;
        case 0x21a594: goto boardMax;
        case 0x21a5c4: goto searched;
        case 0x21a650: goto listY;
        case 0x21a780: goto slotsY;
        case 0x21a790: goto slotNext;
        case 0x21a79c: goto slotFound;
        case 0x21a818: goto slotY;
        case 0x21a870: goto out;
        default: break;
        }
        call.open(0x80, saves);
        atoraHalf(call, 0xdc) = static_cast<uint16_t>(r[4].uw[0]);
        r[16].ud[0] = sh(atoraHalf(call, 0xdc));
        r[2].ud[0] = sx(w.atoraSelectLoaded);
        if (r[2].ud[0] != 0)
            goto info;
        r[4].ud[0] = sx(call.sp() + 0x40);
        if (call.callGuest(8, 0x22ba50, 0x21a47c)) // GetPathReadDifferntLang
            return;
    path:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29ea00); // "a%d.pak"
        if (call.callGuest(8, 0x1052f0, 0x21a490)) // strcat
            return;
    named:
        r[6].ud[0] = sx(r[16].uw[0] + 1);
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = r[4];
        if (call.callGuest(8, 0x105058, 0x21a4a4)) // sprintf
            return;
    printed:
        if (call.callGuest(8, 0x13ee30, 0x21a4ac)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
        {
            if (call.callGuest(8, 0x13eec0, 0x21a4bc)) // BreakReadBG
                return;
        }
    broken:
        if (call.callGuest(8, 0x13ecc0, 0x21a4c4)) // StartReadBG
            return;
    started:
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5].ud[0] = sx(world().atoraSelectBuffer);
        r[6] = {};
        if (call.callGuest(8, 0x13eab0, 0x21a4d8)) // LoadFileBG
            return;
    reading:
        atoraHalf(call, 0x278) = 0;
        r[3].ud[0] = sx(atoraWord(call, 0xd4));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
                goto saved;
        }
        r[3].ud[0] = sh(atoraHalf(call, 0xdc));
        r[2].ud[0] = sx(world().mapNo);
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = 0x1d20000;
            r[2].ud[0] = sx(0x1d19bf0);
            w.edPartsInfo = r[2].uw[0];
            goto info;
        }
    saved:
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(0x1da6aa0);
        w.edPartsInfo = r[2].uw[0];
        r[5].ud[0] = sh(atoraHalf(call, 0xdc));
        r[4].ud[0] = sx(w.edPartsInfo);
        r[6].ud[0] = sx(world().saveDataPtr);
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x19a3f0, 0x21a550)) // CEditPartsInfo::Load
            return;
    info:
        r[4].ud[0] = sx(world().saveDataPtr);
        r[5] = r[16];
        if (call.callGuest(8, 0x1581a0, 0x21a560)) // CSaveData::GetElemData
            return;
    elements:
        atoraWord(call, 0x110) = r[2].uw[0];
        r[4].ud[0] = sx(w.edPartsInfo);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x19a180, 0x21a578)) // CEditPartsInfo::GetNextPartsNum
            return;
    next:
        r[16] = r[2];
        if (call.callGuest(8, 0x21a060, 0x21a584)) // AtoraTipInfoInit
            return;
    tips:
        r[4].ud[0] = sh(atoraHalf(call, 0xdc));
        if (call.callGuest(8, 0x218780, 0x21a594)) // AtraBoardMaxNum
            return;
    boardMax:
        r[3].ud[0] = sh(atoraHalf(call, 0xde));
        r[2].ud[0] = sx(r[2].uw[0] - 1);
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            atoraHalf(call, 0xde) = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = sh(atoraHalf(call, 0xde));
        if (call.callGuest(8, kSearchAtora, 0x21a5c4)) // SearchAtoraInfo
            return;
    searched:
        r[3].ud[0] = sx(atoraWord(call, 0xd0));
        if (r[3].ud[0] == 0)
        {
            if (r[2].ud[0] == 0)
                atoraWord(call, 0xf0) = 0;
            else
            {
                r[3].ud[0] = sx(atoraWord(call, 0xf0));
                if (sd(r[3].ud[0]) > 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] << 5);
                    r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 4));
                    if (sd(r[2].ud[0]) < 0)
                        atoraWord(call, 0xf0) = 0;
                }
            }
        }
        r[2].ud[0] = 0x43020000; // 130
        f[1] = r[2].uw[0];
        r[2].ud[0] = sh(atoraHalf(call, 0xde));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x43120000; // 146
        f[0] = r[2].uw[0];
        f[12] = bozo::fsub(call.ctx, f[0], f[1]);
        if (call.callGuest(8, kFptosi, 0x21a650))
            return;
    listY:
        atoraWord(call, 0xe0) = r[2].uw[0];
        r[1].ud[0] = 0 < sd(r[16].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = 0x42180000; // 38
            atoraWord(call, 0x250) = r[3].uw[0];
            r[3].ud[0] = 0x432f0000; // 175
            atoraWord(call, 0x254) = r[3].uw[0];
        }
        else
        {
            // The cursor by the row: x 334 + 58 x (row mod 4), y 118 + 50 x (row / 4 - the top, 0..3).
            r[3].ud[0] = sx(atoraWord(call, 0xf0));
            r[6].ud[0] = r[3].ud[0] & 3;
            if (sd(r[3].ud[0]) < 0 && r[6].ud[0] != 0)
                r[6].ud[0] = sx(r[6].uw[0] - 4);
            r[3].ud[0] = sx(r[6].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] - r[6].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + 0x14e);
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            atoraWord(call, 0x250) = f[0];
            r[3].ud[0] = sx(atoraWord(call, 0xf0));
            r[6].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[3].uw[0]) >> 2));
            r[3].ud[0] = sx(atoraWord(call, 0xfc));
            r[6].ud[0] = sx(r[6].uw[0] - r[3].uw[0]);
            if (sd(r[6].ud[0]) < 0)
                r[6] = {};
            r[1].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
                r[6].ud[0] = 3;
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[6].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 1);
            r[3].ud[0] = sx(r[3].uw[0] + 0x76);
            f[0] = r[3].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            atoraWord(call, 0x254) = f[0];
        }
        if (sd(r[16].ud[0]) <= 0)
            goto out;
        // The three parts after the chosen one: their message numbers and the y of the first.
        r[2].ud[0] = sh(atoraHalf(call, 0xde));
        r[16].ud[0] = sx(r[2].uw[0] - 1);
        r[2].ud[0] = sx(atoraWord(call, 0xe0));
        r[2].ud[0] = sx(r[2].uw[0] + 0x50);
        f[0] = r[2].uw[0];
        f[2] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x43020000;
        f[1] = r[2].uw[0];
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[12] = bozo::fadd(call.ctx, f[2], f[0]);
        if (call.callGuest(8, kFptosi, 0x21a780))
            return;
    slotsY:
        r[17] = r[2];
        r[18] = {};
        goto slotTest;
    slotNext:
        r[4] = r[16];
        if (call.callGuest(8, kSearchAtora, 0x21a79c))
            return;
    slotFound:
        if (r[2].ud[0] == 0)
        {
            r[4].ud[0] = 0x3e7;
            slot() = r[4].uw[0];
        }
        else
        {
            r[6].ud[0] = sh(atoraHalf(call, 0xdc));
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[6].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
            r[3].ud[0] = sx(r[6].uw[0] << 2);
            r[3].ud[0] = sx(r[6].uw[0] + r[3].uw[0]);
            r[3].ud[0] = sx(r[3].uw[0] << 3);
            r[3].ud[0] = sx(r[3].uw[0] + 0x3e8);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            r[6].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            slot() = r[6].uw[0];
            r[2].ud[0] = 0x86;
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).line0X = 0x86;
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).line0Y = r[17].uw[0];
            f[0] = r[17].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x43020000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, kFptosi, 0x21a818))
                return;
        slotY:
            r[17] = r[2];
        }
        r[16].ud[0] = sx(r[16].uw[0] + 1);
        r[18].ud[0] = sx(r[18].uw[0] + 1);
    slotTest:
        r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x21a790))
                return;
            goto slotNext;
        }
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).mesId = r[2].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da52d0);
        r[5].ud[0] = 0xd2;
        if (call.callGuest(8, kMakeMesWin, 0x21a870)) // ClsMes::MakeMesWin
            return;
    out:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x21a440, 0x21a47c, 0x21a490, 0x21a4a4, 0x21a4ac, 0x21a4bc, 0x21a4c4, 0x21a4d8, 0x21a550, 0x21a560,
               0x21a578, 0x21a584, 0x21a594, 0x21a5c4, 0x21a650, 0x21a780, 0x21a790, 0x21a79c, 0x21a818, 0x21a870);

    // int MenuAtoraSelectKey(): the parts page's frame. Its textures entered once the read is done; then by the step
    // (+ 0x25C, a table at 0x29EAA0): 0 the keys (the board's or the tips', then L1 / R1 change the village, a new
    // one: 20), 1 the fade in, 2 the exit, 3 a part chosen (the editor's build mode 5 with it, 110 back; the fifth
    // village: Atla's event), 4 / 6 / 10 waits, 7 / 8 / 9 the event's music and key; 100 the exit with the parts
    // saved, 20 the next village (saved, its page anew), 10 a part to build. Atla's message window by the part.
    // s0 the result, s1 the villages, s2 the cursor at the start.
    DC_ROUTINE(0x21c2e0, "MenuAtoraSelectKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kPad = 0x1cbc540, kDown = 0x12b870, kSe = 0x22cef0, kExit = 0x21a890, kSave = 0x19a2c0,
                           kSndStep = 0x159350, kTipMsgNo = 0x218fa0;
        uint32_t target = 0;
        const auto step = [&]() -> uint32_t & { return atoraWord(call, 0x25c); };
        const auto frames = [&]() -> uint32_t & { return atoraWord(call, 0x260); };
        const auto padDown = [&](uint32_t button, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = button;
            return call.callGuest(8, kDown, ret); // CGamePad::Down
        };
        const auto se = [&](uint32_t n, uint32_t ret) {
            r[4].ud[0] = n;
            return call.callGuest(8, kSe, ret); // ComMenuSePlay
        };
        const auto save = [&](uint32_t ret) {
            r[5].ud[0] = sh(atoraHalf(call, 0xdc));
            r[4].ud[0] = sx(w.edPartsInfo);
            r[6].ud[0] = sx(world().saveDataPtr);
            return call.callGuest(8, kSave, ret); // CEditPartsInfo::Save
        };
        // The tips' part (atoraTipInfo's + 0x10, a half).
        const auto tipPart = [&] {
            r[2].ud[0] = sx(world().atoraTipInfo);
            r[2].ud[0] = sh(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]));
        };
        const auto waited = [&](int64_t n) {
            r[2].ud[0] = sx(frames());
            r[1].ud[0] = sd(r[2].ud[0]) < n ? 1 : 0;
            return r[1].ud[0] == 0;
        };
        switch (call.from)
        {
        case 0x21c300: goto synced;
        case 0x21c31c: goto entered;
        case 0x21c654: goto keys;
        case 0x21c350: goto fadeIn;
        case 0x21c388: goto exitWait;
        case 0x21c3b4: goto chosen;
        case 0x21c5dc: goto wait4;
        case 0x21c924: goto mes;
        case 0x21c62c: goto wait6;
        case 0x21c490: goto music;
        case 0x21c560: goto event;
        case 0x21c5b0: goto eventEnd;
        case 0x21c600: goto wait10;
        case 0x21c380: goto mes;
        case 0x21c3a4: goto exited;
        case 0x21c3f8: goto info;
        case 0x21c42c: goto buildExit;
        case 0x21c43c: goto repeatOff;
        case 0x21c44c: goto menuOff;
        case 0x21c464: goto eventOn;
        case 0x21c478: goto volume;
        case 0x21c488: goto mes;
        case 0x21c4ac: goto stepped;
        case 0x21c4c8: goto stopped;
        case 0x21c4f4: goto musicSaved;
        case 0x21c524: goto eventPart;
        case 0x21c558: goto mes;
        case 0x21c568: goto eventKey;
        case 0x21c594: goto eventPage;
        case 0x21c5a0: goto eventOff;
        case 0x21c5b8: goto eventStepped;
        case 0x21c614: goto wait10Key;
        case 0x21c680: goto boardKey;
        case 0x21c694: goto tipKey;
        case 0x21c6a0: goto villages;
        case 0x21c6c0: goto nextKey;
        case 0x21c720: goto prev;
        case 0x21c734: goto prevKey;
        case 0x21c790: goto village;
        case 0x21c7e0: goto build;
        case 0x21c80c: goto buildExited;
        case 0x21c818: goto mes;
        case 0x21c83c: goto mes;
        case 0x21c85c: goto nextSaved;
        case 0x21c884: goto nextMax;
        case 0x21c8c0: goto nextPage;
        case 0x21c8e8: goto mes;
        case 0x21c91c: goto exitSaved;
        case 0x21c96c: goto boardMsg;
        case 0x21c9e4: goto tipMsg;
        case 0x21ca0c: goto tipMsg;
        case 0x21ca64: goto result;
        default: break;
        }
        call.open(0x50, saves);
        r[16] = {};
        if (call.callGuest(8, 0x13ee30, 0x21c300)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(w.atoraSelectLoaded);
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, 0x21be70, 0x21c31c)) // AtoraTextureEnter
                    return;
            entered:
                w.atoraSelectLoaded = r[2].uw[0];
            }
        }
        r[4].ud[0] = sx(step());
        r[1].ud[0] = r[4].ud[0] < 0xb ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = 0x2a0000;
            r[3].ud[0] = sx(0x29eaa0);
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(word(call, r[2].uw[0]));
            target = r[2].uw[0];
            if (call.checkpoint(8, target))
                return;
            if (call.jump(target))
                return;
            switch (target)
            {
            case 0x21c654: goto keys;
            case 0x21c350: goto fadeIn;
            case 0x21c388: goto exitWait;
            case 0x21c3b4: goto chosen;
            case 0x21c5dc: goto wait4;
            case 0x21c924: goto mes;
            case 0x21c62c: goto wait6;
            case 0x21c490: goto music;
            case 0x21c560: goto event;
            case 0x21c5b0: goto eventEnd;
            case 0x21c600: goto wait10;
            default: break;
            }
            call.tailCall(target); // none of the cases: dispatched (bozo_call_indirect)
            return;

        fadeIn:
            // 1: after 16 frames with the textures in, Atla's window.
            if (waited(16))
            {
                r[2].ud[0] = sx(w.atoraSelectLoaded);
                if (r[2].ud[0] != 0)
                {
                    step() = 0;
                    if (call.callGuest(8, 0x21a0b0, 0x21c380)) // MenuAtoraAfterFadeIn
                        return;
                    goto mes;
                exitWait:
                    // 2: after 19 frames, the exit.
                    if (waited(19))
                    {
                        if (call.callGuest(8, kExit, 0x21c3a4)) // ExitAtoraSelect
                            return;
                    exited:
                        step() = 0;
                        goto mes;
                    chosen:
                        // 3: the fifth village's part: Atla's event; else in mode 2 the part to build.
                        r[3].ud[0] = sh(atoraHalf(call, 0xdc));
                        r[2].ud[0] = 5;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            r[3].ud[0] = sx(atoraWord(call, 0xd4));
                            r[2].ud[0] = 2;
                            if (r[3].ud[0] != r[2].ud[0])
                                goto mes;
                            r[5].ud[0] = sh(atoraHalf(call, 0xde));
                            r[4].ud[0] = sx(w.edPartsInfo);
                            if (call.callGuest(8, 0x199fd0, 0x21c3f8)) // CEditPartsInfo::GetPartsInfo
                                return;
                        info:
                            step() = 0;
                            r[2].ud[0] = 5;
                            r[1].ud[0] = 0x1d20000;
                            world().editMenuStatus.mode = 5;
                            r[2].ud[0] = sh(atoraHalf(call, 0xde));
                            r[1].ud[0] = 0x1d20000;
                            world().editMenuStatus.atla = r[2].uw[0];
                            atoraHalf(call, 0x24e) = static_cast<uint16_t>(r[2].uw[0]);
                            if (call.callGuest(8, kExit, 0x21c42c))
                                return;
                        buildExit:
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = sx(kPad);
                            if (call.callGuest(8, 0x12b8f0, 0x21c43c)) // CGamePad::AutoRepeatOff
                                return;
                        repeatOff:
                            r[2].ud[0] = 0x1cc0000;
                            r[4].ud[0] = sx(kPad);
                            if (call.callGuest(8, 0x12b930, 0x21c44c)) // CGamePad::MenuModeOff
                                return;
                        menuOff:
                            r[2].ud[0] = 0x6e;
                            goto close;
                        }
                        r[4].ud[0] = 1;
                        if (call.callGuest(8, 0x21a0a0, 0x21c464)) // SetMenuAtraEventFlag
                            return;
                    eventOn:
                        r[2].ud[0] = 7;
                        step() = 7;
                        if (call.callGuest(8, 0x232e00, 0x21c478)) // GetPrevEastKingSndVol
                            return;
                    volume:
                        r[4].ud[0] = 0x2d;
                        r[5] = {};
                        if (call.callGuest(8, 0x159f10, 0x21c488)) // SndBgmFadeOut
                            return;
                        goto mes;
                    music:
                        // 7: the music faded (stopped at 50), after 71 frames the parts saved and Atla's event started.
                        if (!waited(50))
                        {
                            if (call.callGuest(8, kSndStep, 0x21c4ac)) // SndStep
                                return;
                        }
                    stepped:
                        r[3].ud[0] = sx(frames());
                        r[2].ud[0] = 0x32;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            if (call.callGuest(8, 0x159ba0, 0x21c4c8)) // SndBgmStop
                                return;
                        }
                    stopped:
                        if (waited(71))
                        {
                            if (save(0x21c4f4))
                                return;
                        musicSaved:
                            r[2].ud[0] = 8;
                            step() = 8;
                            r[2].ud[0] = sx(call.sp() + 0x4c);
                            f[0] = gpWord(call, -0x76a4);
                            word(call, r[2].uw[0]) = f[0];
                            r[2].ud[0] = sx(world().atoraPartsBlock);
                            word(call, call.sp() + 0x4c) = r[2].uw[0];
                            r[4].ud[0] = sh(atoraHalf(call, 0xde));
                            if (call.callGuest(8, kSearchAtora, 0x21c524))
                                return;
                        eventPart:
                            r[4].ud[0] = sx(word(call, r[2].uw[0]));
                            r[2].ud[0] = sh(atoraHalf(call, 0xde));
                            atoraHalf(call, 0x268) = static_cast<uint16_t>(r[2].uw[0]);
                            r[2].ud[0] = sh(atoraHalf(call, 0xde));
                            atoraHalf(call, 0x24e) = static_cast<uint16_t>(r[2].uw[0]);
                            r[5].ud[0] = sx(call.sp() + 0x4c);
                            r[6].ud[0] = sx(world().atoraSelectBuffer);
                            if (call.callGuest(8, 0x232e30, 0x21c558)) // InitEastKingEvent
                                return;
                            goto mes;
                        event:
                            // 8: Atla's event; done (1): the page anew.
                            if (call.callGuest(8, 0x232fe0, 0x21c568)) // EastKingEventKey
                                return;
                        eventKey:
                            r[3].ud[0] = 1;
                            if (r[2].ud[0] == r[3].ud[0])
                            {
                                r[2].ud[0] = 9;
                                step() = 9;
                                w.atoraSelectLoaded = 0;
                                r[4].ud[0] = sh(atoraHalf(call, 0xdc));
                                if (call.callGuest(8, 0x21a440, 0x21c594)) // InitMenuAtoraSelect
                                    return;
                            eventPage:
                                r[4] = {};
                                if (call.callGuest(8, 0x21a0a0, 0x21c5a0))
                                    return;
                            eventOff:
                                frames() = 0;
                                goto mes;
                            eventEnd:
                                // 9: the music on for 65 frames.
                                if (call.callGuest(8, kSndStep, 0x21c5b8))
                                    return;
                            eventStepped:
                                if (waited(65))
                                {
                                    step() = 0;
                                    goto mes;
                                wait4:
                                    if (waited(41))
                                    {
                                        step() = 0;
                                        goto mes;
                                    wait10:
                                        if (padDown(0x60, 0x21c614))
                                            return;
                                    wait10Key:
                                        if (r[2].ud[0] != 0)
                                        {
                                            step() = 0;
                                            goto mes;
                                        wait6:
                                            // 6: after 25 frames with the textures in, the keys again (this frame's too).
                                            if (waited(25))
                                            {
                                                r[2].ud[0] = sx(w.atoraSelectLoaded);
                                                if (r[2].ud[0] != 0)
                                                    step() = 0;
                                            }
                                        keys:
                                            r[3].ud[0] = sx(atoraWord(call, 0xd0));
                                            r[2].ud[0] = 1;
                                            if (r[3].ud[0] == r[2].ud[0])
                                            {
                                                if (call.callGuest(8, 0x21d4c0, 0x21c694)) // AtoraTipKey
                                                    return;
                                                goto tipKey;
                                            }
                                            if (r[3].ud[0] == 0)
                                            {
                                                if (call.callGuest(8, 0x21ca90, 0x21c680)) // AtoraBoardKey
                                                    return;
                                            boardKey:
                                                r[16] = r[2];
                                                goto maxVillage;
                                            tipKey:
                                                r[16] = r[2];
                                            }
                                        maxVillage:
                                            if (call.callGuest(8, 0x22bc40, 0x21c6a0)) // GetAtoraMaxVillage
                                                return;
                                        villages:
                                            // R1 / L1 (unless a tip's part is shown): the next / previous village, 3..the last, wrapping.
                                            r[17] = r[2];
                                            r[18].ud[0] = sx(atoraWord(call, 0xe8));
                                            if (padDown(0xa, 0x21c6c0))
                                                return;
                                        nextKey:
                                            if (r[2].ud[0] != 0)
                                            {
                                                tipPart();
                                                if (sd(r[2].ud[0]) >= 0)
                                                {
                                                    if (se(2, 0x21c720))
                                                        return;
                                                    goto prev;
                                                }
                                                r[2].ud[0] = sx(atoraWord(call, 0xe8));
                                                r[2].ud[0] = sx(r[2].uw[0] + 1);
                                                atoraWord(call, 0xe8) = r[2].uw[0];
                                                r[2].ud[0] = sx(atoraWord(call, 0xe8));
                                                r[1].ud[0] = sd(r[17].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                                if (r[1].ud[0] != 0)
                                                {
                                                    r[2].ud[0] = 3;
                                                    atoraWord(call, 0xe8) = 3;
                                                }
                                            }
                                        prev:
                                            if (padDown(5, 0x21c734))
                                                return;
                                        prevKey:
                                            if (r[2].ud[0] != 0)
                                            {
                                                tipPart();
                                                if (sd(r[2].ud[0]) >= 0)
                                                {
                                                    if (se(2, 0x21c790))
                                                        return;
                                                    goto village;
                                                }
                                                r[2].ud[0] = sx(atoraWord(call, 0xe8));
                                                r[2].ud[0] = sx(r[2].uw[0] - 1);
                                                atoraWord(call, 0xe8) = r[2].uw[0];
                                                r[2].ud[0] = sx(atoraWord(call, 0xe8));
                                                r[1].ud[0] = sd(r[2].ud[0]) < 3 ? 1 : 0;
                                                if (r[1].ud[0] != 0)
                                                    atoraWord(call, 0xe8) = r[17].uw[0];
                                            }
                                        village:
                                            r[2].ud[0] = sx(atoraWord(call, 0xe8));
                                            if (r[18].ud[0] != r[2].ud[0])
                                                r[16].ud[0] = 0x14;
                                            r[2].ud[0] = 0x64;
                                            if (r[16].ud[0] != r[2].ud[0])
                                            {
                                                r[2].ud[0] = 0x14;
                                                if (r[16].ud[0] != r[2].ud[0])
                                                {
                                                    r[2].ud[0] = 0xa;
                                                    if (r[16].ud[0] != r[2].ud[0])
                                                        goto mes;
                                                    // 10: a part to build: the editor's mode 0 with it.
                                                    r[4].ud[0] = sh(atoraHalf(call, 0xde));
                                                    if (call.callGuest(8, kSearchAtora, 0x21c7e0))
                                                        return;
                                                build:
                                                    r[1].ud[0] = 0x1d20000;
                                                    world().editMenuStatus.mode = 0;
                                                    r[2].ud[0] = sx(word(call, r[2].uw[0]));
                                                    r[1].ud[0] = 0x1d20000;
                                                    world().editMenuStatus.part = r[2].uw[0];
                                                    r[2].ud[0] = sh(atoraHalf(call, 0xde));
                                                    atoraHalf(call, 0x24e) = static_cast<uint16_t>(r[2].uw[0]);
                                                    if (call.callGuest(8, kExit, 0x21c80c))
                                                        return;
                                                buildExited:
                                                    if (se(1, 0x21c818))
                                                        return;
                                                    goto mes;
                                                }
                                                // 20: another village (not while a tip's part is shown): the parts saved, the page anew.
                                                tipPart();
                                                if (sd(r[2].ud[0]) >= 0)
                                                {
                                                    if (se(2, 0x21c83c))
                                                        return;
                                                    goto mes;
                                                }
                                                if (save(0x21c85c))
                                                    return;
                                            nextSaved:
                                                r[2].ud[0] = sh(atoraHalf(call, 0xe8));
                                                r[2].ud[0] = sx(r[2].uw[0] - 3);
                                                atoraHalf(call, 0xdc) = static_cast<uint16_t>(r[2].uw[0]);
                                                w.atoraSelectLoaded = 0;
                                                r[4].ud[0] = sh(atoraHalf(call, 0xdc));
                                                if (call.callGuest(8, 0x218780, 0x21c884)) // AtraBoardMaxNum
                                                    return;
                                            nextMax:
                                                r[3].ud[0] = sh(atoraHalf(call, 0xde));
                                                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                                                if (r[1].ud[0] == 0)
                                                    atoraHalf(call, 0xde) = static_cast<uint16_t>(r[2].uw[0]);
                                                r[2].ud[0] = sh(atoraHalf(call, 0xde));
                                                atoraHalf(call, 0x24e) = static_cast<uint16_t>(r[2].uw[0]);
                                                r[4].ud[0] = sh(atoraHalf(call, 0xdc));
                                                if (call.callGuest(8, 0x21a440, 0x21c8c0))
                                                    return;
                                            nextPage:
                                                r[2].ud[0] = 6;
                                                step() = 6;
                                                frames() = 0;
                                                atoraHalf(call, 0x264) = 0;
                                                if (se(1, 0x21c8e8))
                                                    return;
                                                goto mes;
                                            }
                                            // 100: the exit, the parts saved.
                                            r[2].ud[0] = 2;
                                            step() = 2;
                                            frames() = 0;
                                            if (save(0x21c91c))
                                                return;
                                        exitSaved:
                                            if (call.callGuest(8, kExit, 0x21c924))
                                                return;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    mes:
        // Atla's window: the board's part message (1000 +, -0x314: 212), the tip's (1000 + 200 x village +), none
        // until the textures are in or while the fade in waits.
        r[6] = {};
        r[3].ud[0] = sx(atoraWord(call, 0xd0));
        r[2].ud[0] = 1;
        if (r[3].ud[0] != r[2].ud[0])
        {
            if (r[3].ud[0] != 0)
                goto shown;
            r[4].ud[0] = sh(atoraHalf(call, 0xdc));
            r[5].ud[0] = sh(atoraHalf(call, 0xde));
            r[6].ud[0] = sx(atoraWord(call, 0xf0));
            if (call.callGuest(8, 0x218da0, 0x21c96c)) // AtoraMsgNoGet
                return;
        boardMsg:
            r[6].ud[0] = sx(r[2].uw[0] + 0x3e8);
            if (sd(r[2].ud[0]) < 0)
                r[6] = {};
            r[3].ud[0] = sx(0xfffffcec);
            if (r[2].ud[0] == r[3].ud[0])
                r[6].ud[0] = 0xd4;
        }
        else
        {
            r[2].ud[0] = sx(atoraWord(call, 0xf0));
            r[3].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(atoraWord(call, 0x110));
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[5].ud[0] = sh(half(call, r[2].uw[0]));
            r[4].ud[0] = sh(atoraHalf(call, 0xdc));
            r[2].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(r[2].uw[0] + r[4].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[17].ud[0] = sx(r[2].uw[0] + 0x3e8);
            {
                // The element's part, or (none) the tip's shown part.
                uint32_t ret = 0x21c9e4;
                r[1].ud[0] = sd(r[5].ud[0]) < 0 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(world().atoraTipInfo);
                    r[5].ud[0] = sh(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]));
                    r[1].ud[0] = sd(r[5].ud[0]) < 0 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                        goto tipChecked;
                    ret = 0x21ca0c;
                }
                if (call.callGuest(8, kTipMsgNo, ret)) // AtoraTipOnlyMsgNoGet
                    return;
            }
        tipMsg:
            r[6].ud[0] = sx(r[17].uw[0] + r[2].uw[0]);
        tipChecked:
            if (sd(r[6].ud[0]) < 0)
                r[6] = {};
        }
    shown:
        r[2].ud[0] = sx(w.atoraSelectLoaded);
        if (r[2].ud[0] != 0)
        {
            r[3].ud[0] = sx(step());
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
                goto mesWin;
        }
        r[6] = {};
    mesWin:
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(commonMenuMes2(call.ram).mesId);
        if (r[2].ud[0] != r[6].ud[0])
        {
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(0x1da2350);
            r[5] = r[6];
            if (call.callGuest(8, kMakeMesWin, 0x21ca64))
                return;
        }
    result:
        r[2] = r[16];
    close:
        call.close(0x50, saves);
    }
    DC_RESUMES(0x21c2e0, 0x21c300, 0x21c31c, 0x21c654, 0x21c350, 0x21c388, 0x21c3b4, 0x21c5dc, 0x21c924, 0x21c62c,
               0x21c490, 0x21c560, 0x21c5b0, 0x21c600, 0x21c380, 0x21c3a4, 0x21c3f8, 0x21c42c, 0x21c43c, 0x21c44c,
               0x21c464, 0x21c478, 0x21c488, 0x21c4ac, 0x21c4c8, 0x21c4f4, 0x21c524, 0x21c558, 0x21c568, 0x21c594,
               0x21c5a0, 0x21c5b8, 0x21c614, 0x21c680, 0x21c694, 0x21c6a0, 0x21c6c0, 0x21c720, 0x21c734, 0x21c790,
               0x21c7e0, 0x21c80c, 0x21c818, 0x21c83c, 0x21c85c, 0x21c884, 0x21c8c0, 0x21c8e8, 0x21c91c, 0x21c96c,
               0x21c9e4, 0x21ca0c, 0x21ca64);

    // void DrawAtoraSelect(int page): the Atla menu's select page drawn. The town's parts (SearchAtoraInfo, complete
    // or event: AtoraCompOrEvent, all tips: AtoraAllTipGet), its texture block (atoraPartsBlock) made current; the
    // board's rows (AtraBoardMaxNum, CEditPartsInfo::GetNextParts) each a plate (DrawAtora) or the "nothing" plate
    // (DrawAtoraNothing), the cursor and the "complete" marks (atoraCompleteTexture) by sprites; the frames counted
    // while the menu shows (atoraTalkFrame, back to 0 past 10000000); the board's fade effect, the personal board
    // (its draw, frame, scroll bar and count), the part's name (AtoraNameDraw), the villages' count, the chip's
    // texture (RetCTexAtora) and the plates' swaying, and the message (0x217B00).
    DC_ROUTINE(0x21ae80, "DrawAtoraSelect__Fi", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x21aec8: goto L21aec8;
        case 0x21af50: goto L21af50;
        case 0x21af70: goto L21af70;
        case 0x21af80: goto L21af80;
        case 0x21af90: goto L21af90;
        case 0x21afec: goto L21afec;
        case 0x21b03c: goto L21b03c;
        case 0x21b060: goto L21b060;
        case 0x21b06c: goto L21b06c;
        case 0x21b10c: goto L21b10c;
        case 0x21b120: goto L21b120;
        case 0x21b15c: goto L21b15c;
        case 0x21b174: goto L21b174;
        case 0x21b184: goto L21b184;
        case 0x21b150: goto L21b150;
        case 0x21b1bc: goto L21b1bc;
        case 0x21b1d0: goto L21b1d0;
        case 0x21b1b0: goto L21b1b0;
        case 0x21b274: goto L21b274;
        case 0x21b308: goto L21b308;
        case 0x21b344: goto L21b344;
        case 0x21b364: goto L21b364;
        case 0x21b388: goto L21b388;
        case 0x21b410: goto L21b410;
        case 0x21b440: goto L21b440;
        case 0x21b4b0: goto L21b4b0;
        case 0x21b4bc: goto L21b4bc;
        case 0x21b4c4: goto L21b4c4;
        case 0x21b4d4: goto L21b4d4;
        case 0x21b534: goto L21b534;
        case 0x21b548: goto L21b548;
        case 0x21b570: goto L21b570;
        case 0x21b588: goto L21b588;
        case 0x21b5b0: goto L21b5b0;
        case 0x21b5c0: goto L21b5c0;
        case 0x21b5e4: goto L21b5e4;
        case 0x21b5fc: goto L21b5fc;
        case 0x21b614: goto L21b614;
        case 0x21b640: goto L21b640;
        case 0x21b65c: goto L21b65c;
        case 0x21b668: goto L21b668;
        case 0x21b670: goto L21b670;
        case 0x21b6c8: goto L21b6c8;
        case 0x21b6f0: goto L21b6f0;
        case 0x21b740: goto L21b740;
        case 0x21b78c: goto L21b78c;
        case 0x21b7a4: goto L21b7a4;
        case 0x21b818: goto L21b818;
        case 0x21b82c: goto L21b82c;
        case 0x21b8c0: goto L21b8c0;
        case 0x21b8dc: goto L21b8dc;
        case 0x21b984: goto L21b984;
        case 0x21b994: goto L21b994;
        case 0x21bb4c: goto L21bb4c;
        case 0x21bb70: goto L21bb70;
        case 0x21bb94: goto L21bb94;
        case 0x21bbbc: goto L21bbbc;
        case 0x21bbf0: goto L21bbf0;
        case 0x21bc18: goto L21bc18;
        case 0x21bc74: goto L21bc74;
        case 0x21bc8c: goto L21bc8c;
        case 0x21bca4: goto L21bca4;
        case 0x21bccc: goto L21bccc;
        case 0x21bce0: goto L21bce0;
        case 0x21bd18: goto L21bd18;
        case 0x21bd44: goto L21bd44;
        case 0x21be28: goto L21be28;
        default: break;
        }
        call.open(0x1c0, saves);
        word(call, call.sp() + 0xc) = f[23];
        word(call, call.sp() + 0x8) = f[22];
        word(call, call.sp() + 0x4) = f[21];
        word(call, call.sp()) = f[20];
        r[17] = r[4];
        if (call.callGuest(8, 0x21a960, 0x21aec8))
            return;
    L21aec8:
        r[16].ud[0] = 0x80;
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(menuAtoraSel(call.ram).step);
        r[2].ud[0] = 6;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    goto L21af1c;
                }
            }
            r[16] = r[17];
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(menuAtoraSel(call.ram).frames);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        }
    L21af1c:
        r[1].ud[0] = sd(r[16].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[16].ud[0] = 0x80;
        }
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(menuAtoraSel(call.ram).mode);
        word(call, call.sp() + 0xb0) = r[2].uw[0];
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).plateAlpha = static_cast<uint16_t>(r[16].uw[0]);
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
        if (call.callGuest(8, 0x218470, 0x21af50)) // SearchAtoraInfo__Fi
            return;
    L21af50:
        r[17] = r[2];
        word(call, call.sp() + 0xcc) = 0;
        r[22] = {};
        if (r[17].ud[0] != 0)
        {
            r[4] = r[17];
            if (call.callGuest(8, 0x218610, 0x21af70)) // AtoraCompOrEvent__FP14EDITPARTS_INFO
                return;
        L21af70:
            word(call, call.sp() + 0xcc) = r[2].uw[0];
            r[4].ud[0] = sx(DC_FIELD(EditPartRecord, partNo, call.ram, r[17].uw[0]));
            if (call.callGuest(8, 0x218500, 0x21af80)) // AtoraAllTipGet__Fi
                return;
        L21af80:
            r[22] = r[2];
        }
        r[4].ud[0] = sx(w.atoraPartsBlock);
        if (call.callGuest(8, 0x22d0e0, 0x21af90))
            return;
    L21af90:
        r[2].ud[0] = 0x43020000;
        f[1] = r[2].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fmul(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x43120000;
        f[0] = r[2].uw[0];
        f[20] = bozo::fsub(call.ctx, f[0], f[1]);
        r[1].ud[0] = 0x1db0000;
        f[0] = menuAtoraSel(call.ram).listY;
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = bozo::fsub(call.ctx, f[20], f[0]);
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[23] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[12] = f[23];
        if (call.callGuest(8, 0x1110b0, 0x21afec)) // fptosi
            return;
    L21afec:
        r[3].ud[0] = r[2].ud[0] & 0x1;
        if (sd(r[2].ud[0]) < 0)
        {
            if (r[3].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[3].uw[0] - 0x2);
            }
        }
        r[2].ud[0] = 0x40000000;
        f[0] = r[2].uw[0];
        f[23] = bozo::fdiv(call.ctx, f[23], f[0]);
        f[0] = r[3].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[23] = bozo::fadd(call.ctx, f[23], f[0]);
        r[1].ud[0] = 0x1db0000;
        f[0] = menuAtoraSel(call.ram).listY;
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[23]);
        if (call.callGuest(8, 0x1110b0, 0x21b03c)) // fptosi
            return;
    L21b03c:
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).listY = r[2].uw[0];
        r[18].ud[0] = 1;
        r[1].ud[0] = 0x1db0000;
        f[0] = menuAtoraSel(call.ram).listY;
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fsub(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x21b060)) // fptosi
            return;
    L21b060:
        r[4] = r[2];
        if (call.callGuest(8, 0x1001c8, 0x21b06c)) // abs
            return;
    L21b06c:
        f[0] = r[2].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L21b0a0;
        }
        r[18] = {};
        word(call, call.sp() + 0xcc) = 0;
        r[22] = {};
    L21b0a0:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(menuAtoraSel(call.ram).page);
        if (r[2].ud[0] != 0)
            goto L21b0c0;
        r[3].ud[0] = 2;
        r[2].ud[0] = sx(word(call, call.sp() + 0xb0));
        if (r[2].ud[0] != r[3].ud[0])
        {
        L21b0c0:
            r[18] = {};
        }
        r[2].ud[0] = sx(world().edNowMap);
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
        if (r[2].ud[0] != r[4].ud[0])
        {
            r[18] = {};
        }
        if (r[17].ud[0] == 0)
            goto L21b100;
        r[3].ud[0] = sx(word(call, r[17].uw[0] + 0xc));
        r[2].ud[0] = sx(word(call, r[17].uw[0] + 0x18));
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[18] = {};
            goto L21b104;
        L21b100:
            r[18] = {};
        }
    L21b104:
        if (call.callGuest(8, 0x218780, 0x21b10c)) // AtraBoardMaxNum__Fi
            return;
    L21b10c:
        r[19] = r[2];
        r[4].ud[0] = sx(w.edPartsInfo);
        r[5].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x19a210, 0x21b120)) // GetNextParts__14CEditPartsInfoFi
            return;
    L21b120:
        r[20] = r[2];
        r[1].ud[0] = 0x1db0000;
        f[0] = menuAtoraSel(call.ram).listY;
        f[20] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = sx(w.atoraSelectLoaded);
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(w.atoraTalkFrame);
            r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            w.atoraTalkFrame = r[2].uw[0];
            goto L21b19c;
        L21b150:
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x21b15c)) // fptosi
                return;
        L21b15c:
            r[4].ud[0] = 0x38;
            r[5] = r[2];
            r[6] = r[20];
            r[7] = r[16];
            if (call.callGuest(8, 0x219460, 0x21b174))
                return;
        L21b174:
            r[4].ud[0] = sx(w.edPartsInfo);
            r[5] = r[20];
            if (call.callGuest(8, 0x19a210, 0x21b184)) // GetNextParts__14CEditPartsInfoFi
                return;
        L21b184:
            r[20] = r[2];
            r[2].ud[0] = 0x43020000;
            f[0] = r[2].uw[0];
            f[20] = bozo::fadd(call.ctx, f[20], f[0]);
            r[19].ud[0] = sx(r[19].uw[0] - 0x1);
        L21b19c:
            r[1].ud[0] = sd(r[20].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                if (call.checkpoint(32, 0x21b150))
                    return;
                goto L21b150;
            }
            goto L21b1e4;
        L21b1b0:
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x21b1bc)) // fptosi
                return;
        L21b1bc:
            r[4].ud[0] = 0x38;
            r[5] = r[2];
            r[6] = r[16];
            if (call.callGuest(8, 0x219cc0, 0x21b1d0)) // DrawAtoraNothing__Fiii
                return;
        L21b1d0:
            r[2].ud[0] = 0x43020000;
            f[0] = r[2].uw[0];
            f[20] = bozo::fadd(call.ctx, f[20], f[0]);
            r[19].ud[0] = sx(r[19].uw[0] - 0x1);
        L21b1e4:
            if (sd(r[19].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x21b1b0))
                    return;
                goto L21b1b0;
            }
            r[2].ud[0] = sx(w.atoraTalkFrame);
            r[1].ud[0] = 0x980000;
            r[1].ud[0] = r[1].ud[0] | 0x9681;
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[1].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                w.atoraTalkFrame = 0;
            }
            if (r[18].ud[0] == 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
                r[2].ud[0] = 5;
                if (r[3].ud[0] != r[2].ud[0])
                    goto L21b388;
                if (r[22].ud[0] == 0)
                    goto L21b388;
            }
            r[3].ud[0] = sx(world().cursorVibeCnt);
            r[2].ud[0] = 0x59;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = call.ctx->hi;
            f[0] = r[2].uw[0];
            f[2] = bozo::ps2f::fromInt(f[0]);
            r[2].ud[0] = 0x42340000;
            f[1] = r[2].uw[0];
            f[2] = bozo::fsub(call.ctx, f[2], f[1]);
            f[0] = gpWord(call, -0x7f50);
            f[0] = bozo::fmul(call.ctx, f[0], f[2]);
            f[12] = bozo::fdiv(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x11d8a0, 0x21b274)) // sinf
                return;
        L21b274:
            r[2].ud[0] = 0x41000000;
            f[1] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x43500000;
            f[0] = r[2].uw[0];
            f[20] = bozo::fadd(call.ctx, f[0], f[1]);
            word(call, call.sp() + 0xd0) = 0;
            word(call, call.sp() + 0xd4) = 0;
            r[3].ud[0] = 0x50;
            r[2].ud[0] = sx(call.sp() + 0xd8);
            word(call, r[2].uw[0]) = r[3].uw[0];
            r[2].ud[0] = 0x20;
            r[20].ud[0] = sx(call.sp() + 0xdc);
            word(call, r[20].uw[0]) = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
            r[2].ud[0] = 5;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (r[22].ud[0] != 0)
                {
                    r[2].ud[0] = sx(word(call, call.sp() + 0xd0));
                    r[2].ud[0] = sx(r[2].uw[0] + 0x50);
                    word(call, call.sp() + 0xd0) = r[2].uw[0];
                }
            }
            r[18].ud[0] = sx(word(call, r[20].uw[0]));
            r[2].ud[0] = sx(call.sp() + 0xd8);
            r[19].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = 0x83;
            word(call, call.sp() + 0xf0) = r[2].uw[0];
            r[2].ud[0] = 0x3f800000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[0], f[20]);
            if (call.callGuest(8, 0x1110b0, 0x21b308)) // fptosi
                return;
        L21b308:
            word(call, call.sp() + 0xf4) = r[2].uw[0];
            word(call, call.sp() + 0xf8) = r[19].uw[0];
            word(call, call.sp() + 0xfc) = r[18].uw[0];
            r[2].ud[0] = sx(r[16].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 4);
            r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 7));
            r[4].ud[0] = sx(w.atoraCompleteTexture);
            r[5].ud[0] = sx(call.sp() + 0xf0);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7].ud[0] = 6;
            r[8] = r[7];
            r[9] = r[7];
            if (call.callGuest(8, 0x22cf90, 0x21b344)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_UcUcUci
                return;
        L21b344:
            r[18].ud[0] = sx(word(call, r[20].uw[0]));
            r[2].ud[0] = sx(call.sp() + 0xd8);
            r[19].ud[0] = sx(word(call, r[2].uw[0]));
            r[2].ud[0] = 0x80;
            word(call, call.sp() + 0x100) = r[2].uw[0];
            f[12] = f[20];
            if (call.callGuest(8, 0x1110b0, 0x21b364)) // fptosi
                return;
        L21b364:
            word(call, call.sp() + 0x104) = r[2].uw[0];
            word(call, call.sp() + 0x108) = r[19].uw[0];
            word(call, call.sp() + 0x10c) = r[18].uw[0];
            r[4].ud[0] = sx(w.atoraCompleteTexture);
            r[5].ud[0] = sx(call.sp() + 0x100);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x21b388)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_i
                return;
        L21b388:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(menuAtoraSel(call.ram).step);
            r[2].ud[0] = 4;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[4].ud[0] = sx(call.sp() + 0x1b0);
                r[2].ud[0] = dword(call, call.gpRelative(-0x7408));
                DC_FIELD(GsAlphaReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
                r[3].ud[0] = byte(call, call.sp() + 0x1b0);
                r[6].ud[0] = 0 & 0x3;
                r[2].ud[0] = sx(0xfffffffc);
                r[2].ud[0] = r[3].ud[0] & r[2].ud[0];
                r[2].ud[0] = r[2].ud[0] | r[6].ud[0];
                byte(call, call.sp() + 0x1b0) = static_cast<uint8_t>(r[2].uw[0]);
                r[5].ud[0] = byte(call, call.sp() + 0x1b0);
                r[3].ud[0] = 0 + 0x8;
                r[2].ud[0] = sx(0xfffffff3);
                r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                byte(call, call.sp() + 0x1b0) = static_cast<uint8_t>(r[2].uw[0]);
                r[5].ud[0] = byte(call, call.sp() + 0x1b0);
                r[3].ud[0] = sx(r[6].uw[0] << 4);
                r[2].ud[0] = sx(0xffffffcf);
                r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                byte(call, call.sp() + 0x1b0) = static_cast<uint8_t>(r[2].uw[0]);
                r[5].ud[0] = byte(call, call.sp() + 0x1b0);
                r[3].ud[0] = 0 + 0x40;
                r[2].ud[0] = sx(0xffffff3f);
                r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
                r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
                byte(call, call.sp() + 0x1b0) = static_cast<uint8_t>(r[2].uw[0]);
                if (call.callGuest(8, 0x12ef90, 0x21b410))
                    return;
            L21b410:
                r[2].ud[0] = 0x40400000;
                f[1] = r[2].uw[0];
                r[1].ud[0] = 0x1db0000;
                f[0] = menuAtoraSel(call.ram).frames;
                f[0] = bozo::ps2f::fromInt(f[0]);
                f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x43000000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fsub(call.ctx, f[0], f[1]);
                if (call.callGuest(8, 0x1110b0, 0x21b440)) // fptosi
                    return;
            L21b440:
                r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2] = {};
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).step = 0;
                }
                r[3].ud[0] = 0x8c;
                word(call, call.sp() + 0x120) = r[3].uw[0];
                r[3].ud[0] = 0x1c0;
                word(call, call.sp() + 0x124) = r[3].uw[0];
                r[3].ud[0] = 0x74;
                word(call, call.sp() + 0x128) = r[3].uw[0];
                r[3].ud[0] = 0x40;
                word(call, call.sp() + 0x12c) = r[3].uw[0];
                r[3].ud[0] = 0x34;
                word(call, call.sp() + 0x110) = r[3].uw[0];
                r[3].ud[0] = 0x8b;
                word(call, call.sp() + 0x114) = r[3].uw[0];
                r[3].ud[0] = 0x10c;
                word(call, call.sp() + 0x118) = r[3].uw[0];
                r[3].ud[0] = 0x82;
                word(call, call.sp() + 0x11c) = r[3].uw[0];
                r[4].ud[0] = sx(w.atoraPlateTexture);
                r[5].ud[0] = sx(call.sp() + 0x110);
                r[6].ud[0] = sx(call.sp() + 0x120);
                r[7] = r[2];
                if (call.callGuest(8, 0x22cf20, 0x21b4b0)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_i
                    return;
            L21b4b0:
                r[4] = {};
                if (call.callGuest(8, 0x12ef90, 0x21b4bc))
                    return;
            }
        L21b4bc:
            if (call.callGuest(8, 0x21d890, 0x21b4c4)) // AtoraBoardFadeEffect__Fv
                return;
        }
    L21b4c4:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(menuAtoraSel(call.ram).boardKind);
        if (call.callGuest(8, 0x22f760, 0x21b4d4)) // PersonalRetMax__Fi
            return;
    L21b4d4:
        r[18] = r[2];
        r[6].ud[0] = 0x7f;
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(menuAtoraSel(call.ram).boardScroll);
        r[2].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] << 3);
        r[19].ud[0] = sx(r[6].uw[0] - r[2].uw[0]);
        f[0] = r[19].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = 0x1db0000;
        f[2] = menuAtoraSel(call.ram).boardListY;
        f[1] = bozo::fsub(call.ctx, f[0], f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = r[2].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[0] = bozo::fadd(call.ctx, f[2], f[0]);
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).boardListY = f[0];
        f[12] = f[0];
        if (call.callGuest(8, 0x1110b0, 0x21b534)) // fptosi
            return;
    L21b534:
        r[19] = r[2];
        r[2].ud[0] = sx(world().perBrdTexture);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x22d0e0, 0x21b548))
            return;
    L21b548:
        r[4] = {};
        r[5] = r[18];
        r[6].ud[0] = 0x168;
        r[7] = r[19];
        r[8].ud[0] = 0x81;
        r[9].ud[0] = 0x121;
        r[10].ud[0] = sx(world().perBrdTexture);
        r[11].ud[0] = 0x80;
        if (call.callGuest(8, 0x230dc0, 0x21b570)) // DrawPerBoardDraw__FiiiiiiP8CTexturei
            return;
    L21b570:
        r[2].ud[0] = sx(w.atoraSelectLoaded);
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(w.atoraPartsBlock);
            if (call.callGuest(8, 0x22d0e0, 0x21b588))
                return;
        L21b588:
            r[7].ud[0] = sx(r[19].uw[0] + 0x1);
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(menuAtoraSel(call.ram).boardKind);
            r[5] = r[18];
            r[6].ud[0] = 0x168;
            r[8].ud[0] = 0x81;
            r[9].ud[0] = 0x121;
            r[10] = r[16];
            if (call.callGuest(8, 0x22fad0, 0x21b5b0))
                return;
        }
    L21b5b0:
        r[2].ud[0] = sx(world().perBrdTexture);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x22d0e0, 0x21b5c0))
            return;
    L21b5c0:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(menuAtoraSel(call.ram).boardKind);
        r[5].ud[0] = 0x154;
        r[6].ud[0] = 0x78;
        r[7].ud[0] = sx(world().perBrdTexture);
        r[8] = {};
        r[9].ud[0] = 0x80;
        if (call.callGuest(8, 0x230210, 0x21b5e4))
            return;
    L21b5e4:
        r[2].ud[0] = sx(world().perBrdTexture);
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
            if (call.callGuest(8, 0x22d0e0, 0x21b5fc))
                return;
        L21b5fc:
            r[4].ud[0] = 0x154;
            r[5].ud[0] = 0x78;
            r[6].ud[0] = sx(world().perBrdTexture);
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x22ffc0, 0x21b614)) // PersonalBoardDrawWaku__FiiP8CTexturei
                return;
        L21b614:
            r[1].ud[0] = 0x1db0000;
            r[8].ud[0] = static_cast<uint8_t>(menuAtoraSel(call.ram).boardScroll);
            r[4] = r[18];
            r[5].ud[0] = 0x154;
            r[6].ud[0] = 0x78;
            r[2].ud[0] = 0x1db0000;
            r[7].ud[0] = 0x1da80f8;
            r[9].ud[0] = sx(world().perBrdTexture);
            r[10].ud[0] = 0x80;
            if (call.callGuest(8, 0x230720, 0x21b640)) // PersonalBoardScrlBarDraw__FiiiRfUcP8CTexturei
                return;
        L21b640:
            r[4] = r[18];
            r[5].ud[0] = 0x154;
            r[6].ud[0] = 0x78;
            r[7].ud[0] = sx(world().perBrdTexture);
            r[8].ud[0] = 0x80;
            if (call.callGuest(8, 0x2309c0, 0x21b65c)) // PersonalBoardMaxDraw__FiiiP8CTexturei
                return;
        }
    L21b65c:
        r[4] = {};
        if (call.callGuest(8, 0x21dc60, 0x21b668)) // AtoraNameDraw__Fi
            return;
    L21b668:
        if (call.callGuest(8, 0x22bc40, 0x21b670)) // GetAtoraMaxVillage__Fv
            return;
    L21b670:
        r[3].ud[0] = sx(r[2].uw[0] - 0x3);
        r[1].ud[0] = sd(r[0].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(world().cursorVibeCnt);
            r[2].ud[0] = 0x4f;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = call.ctx->hi;
            r[2].ud[0] = sx(r[2].uw[0] - 0x28);
            f[0] = r[2].uw[0];
            f[1] = bozo::ps2f::fromInt(f[0]);
            f[0] = gpWord(call, -0x7f50);
            f[1] = bozo::fmul(call.ctx, f[0], f[1]);
            r[2].ud[0] = 0x42200000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
            if (call.callGuest(8, 0x11d8a0, 0x21b6c8)) // sinf
                return;
        L21b6c8:
            r[2].ud[0] = 0x40800000;
            f[1] = r[2].uw[0];
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x42840000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[0], f[1]);
            if (call.callGuest(8, 0x1110b0, 0x21b6f0)) // fptosi
                return;
        L21b6f0:
            r[16] = r[2];
            r[2].ud[0] = 0x62;
            word(call, call.sp() + 0x140) = r[2].uw[0];
            r[2].ud[0] = 0x14;
            word(call, call.sp() + 0x144) = r[2].uw[0];
            r[4].ud[0] = 0x1a;
            word(call, call.sp() + 0x148) = r[4].uw[0];
            r[3].ud[0] = 0x18;
            word(call, call.sp() + 0x14c) = r[3].uw[0];
            r[2].ud[0] = 0x146;
            word(call, call.sp() + 0x130) = r[2].uw[0];
            word(call, call.sp() + 0x134) = r[16].uw[0];
            word(call, call.sp() + 0x138) = r[4].uw[0];
            word(call, call.sp() + 0x13c) = r[3].uw[0];
            r[4].ud[0] = sx(world().perBrdTexture);
            r[5].ud[0] = sx(call.sp() + 0x130);
            r[6].ud[0] = sx(call.sp() + 0x140);
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x22cf20, 0x21b740)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_i
                return;
        L21b740:
            r[2].ud[0] = 0x7c;
            word(call, call.sp() + 0x160) = r[2].uw[0];
            r[2].ud[0] = 0x14;
            word(call, call.sp() + 0x164) = r[2].uw[0];
            r[4].ud[0] = 0x1a;
            word(call, call.sp() + 0x168) = r[4].uw[0];
            r[3].ud[0] = 0x18;
            word(call, call.sp() + 0x16c) = r[3].uw[0];
            r[2].ud[0] = 0x20c;
            word(call, call.sp() + 0x150) = r[2].uw[0];
            word(call, call.sp() + 0x154) = r[16].uw[0];
            word(call, call.sp() + 0x158) = r[4].uw[0];
            word(call, call.sp() + 0x15c) = r[3].uw[0];
            r[4].ud[0] = sx(world().perBrdTexture);
            r[5].ud[0] = sx(call.sp() + 0x150);
            r[6].ud[0] = sx(call.sp() + 0x160);
            r[7].ud[0] = 0x80;
            if (call.callGuest(8, 0x22cf20, 0x21b78c)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_i
                return;
        }
    L21b78c:
        r[3].ud[0] = sx(world().perBrdTexture);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[3].uw[0])));
            if (call.callGuest(8, 0x22d0e0, 0x21b7a4))
                return;
        }
    L21b7a4:
        r[1].ud[0] = 0x1db0000;
        r[6].ud[0] = sx(menuAtoraSel(call.ram).page);
        r[3].ud[0] = 1;
        if (r[6].ud[0] != r[3].ud[0])
        {
            if (r[6].ud[0] != 0)
            {
                goto L21b99c;
            }
            if (r[17].ud[0] == 0)
            {
                r[3].ud[0] = 0x42980000;
                f[21] = r[3].uw[0];
                r[3].ud[0] = 0x43300000;
                f[22] = r[3].uw[0];
                goto L21b99c;
            }
            r[1].ud[0] = 0x1db0000;
            r[6].ud[0] = sx(menuAtoraSel(call.ram).row);
            if (r[6].ud[0] == 0)
            {
                r[2].ud[0] = 0x42600000;
                f[21] = r[2].uw[0];
                r[2].ud[0] = 0x43300000;
                f[22] = r[2].uw[0];
                r[2].ud[0] = 0x42680000;
                f[12] = r[2].uw[0];
                if (call.callGuest(8, 0x1110b0, 0x21b818)) // fptosi
                    return;
            L21b818:
                r[30] = r[2];
                r[2].ud[0] = 0x43210000;
                f[12] = r[2].uw[0];
                if (call.callGuest(8, 0x1110b0, 0x21b82c)) // fptosi
                    return;
            L21b82c:
                r[23] = r[2];
                r[21].ud[0] = 0x56;
                goto L21b99c;
            }
            r[21].ud[0] = 0x24;
            r[3].ud[0] = sx(r[6].uw[0] + 0x2);
            r[2].ud[0] = 3;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + 0x92);
            f[0] = r[2].uw[0];
            f[21] = bozo::ps2f::fromInt(f[0]);
            if (sd(r[6].ud[0]) > 0)
            {
                r[1].ud[0] = sd(r[6].ud[0]) < 4 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = 0x43270000;
                    f[22] = r[2].uw[0];
                    goto L21b8a8;
                }
            }
            r[2].ud[0] = 0x43520000;
            f[22] = r[2].uw[0];
        L21b8a8:
            r[2].ud[0] = 0x40400000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fadd(call.ctx, f[0], f[21]);
            if (call.callGuest(8, 0x1110b0, 0x21b8c0)) // fptosi
                return;
        L21b8c0:
            r[30] = r[2];
            r[2].ud[0] = 0x40a00000;
            f[0] = r[2].uw[0];
            f[12] = bozo::fsub(call.ctx, f[22], f[0]);
            if (call.callGuest(8, 0x1110b0, 0x21b8dc)) // fptosi
                return;
        L21b8dc:
            r[23] = r[2];
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[7].ud[0] = sx(menuAtoraSel(call.ram).row);
            r[6].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[6].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + 0x14e);
            f[0] = r[2].uw[0];
            f[21] = bozo::ps2f::fromInt(f[0]);
            bozo::div(call.ctx->hi, call.ctx->lo, r[7].uw[0], r[6].uw[0]);
            if (r[6].ud[0] == 0)
            {
                call.ctx->pc = 0x21b92c; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[3].ud[0] = call.ctx->lo;
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(menuAtoraSel(call.ram).boardScroll);
            r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            if (sd(r[3].ud[0]) < 0)
            {
                r[3] = {};
            }
            r[1].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = 3;
            }
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] + 0x8a);
            f[0] = r[2].uw[0];
            f[22] = bozo::ps2f::fromInt(f[0]);
            f[12] = f[21];
            if (call.callGuest(8, 0x1110b0, 0x21b984)) // fptosi
                return;
        L21b984:
            r[30] = r[2];
            f[12] = f[22];
            if (call.callGuest(8, 0x1110b0, 0x21b994)) // fptosi
                return;
        L21b994:
            r[23] = r[2];
            r[21].ud[0] = 0x24;
        }
    L21b99c:
        r[3].ud[0] = 0x40;
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).vibeSpriteX = r[3].uw[0];
        r[3].ud[0] = sx(world().atoraTipInfo);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
        r[1].ud[0] = sd(r[3].ud[0]) < 0 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = 0x80;
            r[1].ud[0] = 0x1db0000;
            menuAtoraSel(call.ram).vibeSpriteX = r[3].uw[0];
            r[3].ud[0] = 0x41c80000;
            f[0] = r[3].uw[0];
            f[21] = bozo::fadd(call.ctx, f[21], f[0]);
            r[3].ud[0] = 0x41400000;
            f[0] = r[3].uw[0];
            f[22] = bozo::fadd(call.ctx, f[22], f[0]);
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(menuAtoraSel(call.ram).page);
            r[3].ud[0] = 1;
            if (r[4].ud[0] != r[3].ud[0])
            {
                if (r[4].ud[0] != 0)
                {
                    goto L21baec;
                }
                if (r[17].ud[0] == 0)
                    goto L21baec;
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[3].ud[0] = sx(r[3].uw[0] << 5);
                    r[3].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                    r[3].ud[0] = sx(word(call, r[3].uw[0] + 0xc));
                    if (r[3].ud[0] != 0)
                    {
                        r[3].ud[0] = 0x41d80000;
                        f[0] = r[3].uw[0];
                        f[21] = bozo::fadd(call.ctx, f[21], f[0]);
                        r[3].ud[0] = 0x41400000;
                        f[0] = r[3].uw[0];
                        f[22] = bozo::fadd(call.ctx, f[22], f[0]);
                        r[3].ud[0] = 0x60;
                        r[1].ud[0] = 0x1db0000;
                        menuAtoraSel(call.ram).vibeSpriteX = r[3].uw[0];
                        goto L21baec;
                    }
                }
                r[3].ud[0] = 0x40;
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).vibeSpriteX = r[3].uw[0];
                goto L21baec;
            }
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
            r[1].ud[0] = sd(r[3].ud[0]) < 0 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4].ud[0] = sx(r[3].uw[0] << 1);
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(menuAtoraSel(call.ram).tipList);
                r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                r[1].ud[0] = sd(r[3].ud[0]) < 0 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[3].ud[0] = 0x41c80000;
                    f[0] = r[3].uw[0];
                    f[21] = bozo::fadd(call.ctx, f[21], f[0]);
                    r[3].ud[0] = 0x41400000;
                    f[0] = r[3].uw[0];
                    f[22] = bozo::fadd(call.ctx, f[22], f[0]);
                    r[3].ud[0] = 0x60;
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).vibeSpriteX = r[3].uw[0];
                }
            }
        }
    L21baec:
        r[1].ud[0] = 0x1db0000;
        f[1] = menuAtoraSel(call.ram).vibeX;
        f[0] = bozo::fsub(call.ctx, f[21], f[1]);
        r[3].ud[0] = 0x40800000;
        f[2] = r[3].uw[0];
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).vibeX = f[0];
        r[1].ud[0] = 0x1db0000;
        f[1] = menuAtoraSel(call.ram).vibeY;
        f[0] = bozo::fsub(call.ctx, f[22], f[1]);
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).vibeY = f[0];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(menuAtoraSel(call.ram).step);
        if (r[3].ud[0] == 0)
        {
            r[4].ud[0] = sx(w.atoraPartsBlock);
            if (call.callGuest(8, 0x22d0e0, 0x21bb4c))
                return;
        L21bb4c:
            r[3].ud[0] = sx(world().atoraTipInfo);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
            r[1].ud[0] = sd(r[4].ud[0]) < 0 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[5].ud[0] = sx(call.sp() + 0x1b8);
                r[6].ud[0] = sx(call.sp() + 0x1bc);
                if (call.callGuest(8, 0x2181e0, 0x21bb70))
                    return;
            L21bb70:
                r[16] = r[2];
                if (r[16].ud[0] != 0)
                {
                    f[0] = world().cursorVibeCnt;
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[0] = gpWord(call, -0x7e4c);
                    f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                    if (call.callGuest(8, 0x11d6b0, 0x21bb94)) // cosf
                        return;
                L21bb94:
                    r[2].ud[0] = 0x40e00000;
                    f[1] = r[2].uw[0];
                    f[20] = bozo::fmul(call.ctx, f[1], f[0]);
                    f[0] = world().cursorVibeCnt;
                    f[1] = bozo::ps2f::fromInt(f[0]);
                    f[0] = gpWord(call, -0x7cf0);
                    f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                    if (call.callGuest(8, 0x11d8a0, 0x21bbbc)) // sinf
                        return;
                L21bbbc:
                    r[2].ud[0] = 0x40a00000;
                    f[1] = r[2].uw[0];
                    f[21] = bozo::fmul(call.ctx, f[1], f[0]);
                    r[1].ud[0] = 0x1db0000;
                    f[0] = menuAtoraSel(call.ram).vibeX;
                    f[1] = bozo::fadd(call.ctx, f[0], f[20]);
                    r[2].ud[0] = 0x40000000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fadd(call.ctx, f[0], f[1]);
                    if (call.callGuest(8, 0x1110b0, 0x21bbf0)) // fptosi
                        return;
                L21bbf0:
                    r[19] = r[2];
                    r[1].ud[0] = 0x1db0000;
                    f[0] = menuAtoraSel(call.ram).vibeY;
                    f[1] = bozo::fadd(call.ctx, f[0], f[21]);
                    r[2].ud[0] = 0x41600000;
                    f[0] = r[2].uw[0];
                    f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                    if (call.callGuest(8, 0x1110b0, 0x21bc18)) // fptosi
                        return;
                L21bc18:
                    r[18] = r[2];
                    r[3].ud[0] = sx(word(call, call.sp() + 0x1bc));
                    r[2].ud[0] = sx(word(call, call.sp() + 0x1b8));
                    word(call, call.sp() + 0xe0) = r[2].uw[0];
                    word(call, call.sp() + 0xe4) = r[3].uw[0];
                    r[3].ud[0] = 0x24;
                    word(call, call.sp() + 0xe8) = r[3].uw[0];
                    word(call, call.sp() + 0xec) = r[3].uw[0];
                    r[2].ud[0] = sx(r[19].uw[0] + 0x5);
                    word(call, call.sp() + 0x170) = r[2].uw[0];
                    r[2].ud[0] = sx(r[18].uw[0] + 0x3);
                    word(call, call.sp() + 0x174) = r[2].uw[0];
                    word(call, call.sp() + 0x178) = r[3].uw[0];
                    word(call, call.sp() + 0x17c) = r[3].uw[0];
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0x170);
                    r[6].ud[0] = sx(call.sp() + 0xe0);
                    r[7].ud[0] = 0xa;
                    r[8] = r[7];
                    r[9] = r[7];
                    r[10].ud[0] = 0x50;
                    if (call.callGuest(8, 0x22cf90, 0x21bc74)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_UcUcUci
                        return;
                L21bc74:
                    r[1].ud[0] = 0x1db0000;
                    f[0] = menuAtoraSel(call.ram).vibeX;
                    f[20] = bozo::fadd(call.ctx, f[0], f[20]);
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x21bc8c)) // fptosi
                        return;
                L21bc8c:
                    r[1].ud[0] = 0x1db0000;
                    f[0] = menuAtoraSel(call.ram).vibeY;
                    f[21] = bozo::fadd(call.ctx, f[0], f[21]);
                    f[12] = f[21];
                    if (call.callGuest(8, 0x1110b0, 0x21bca4)) // fptosi
                        return;
                L21bca4:
                    r[2].ud[0] = 0x80;
                    word(call, call.sp() + 0x190) = r[2].uw[0];
                    r[2].ud[0] = 0x28;
                    word(call, call.sp() + 0x194) = r[2].uw[0];
                    r[2].ud[0] = 0x20;
                    word(call, call.sp() + 0x198) = r[2].uw[0];
                    word(call, call.sp() + 0x19c) = r[2].uw[0];
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x21bccc)) // fptosi
                        return;
                L21bccc:
                    r[2].ud[0] = sx(r[2].uw[0] + 0x6);
                    word(call, call.sp() + 0x180) = r[2].uw[0];
                    f[12] = f[21];
                    if (call.callGuest(8, 0x1110b0, 0x21bce0)) // fptosi
                        return;
                L21bce0:
                    r[2].ud[0] = sx(r[2].uw[0] + 0x3);
                    word(call, call.sp() + 0x184) = r[2].uw[0];
                    r[2].ud[0] = 0x20;
                    word(call, call.sp() + 0x188) = r[2].uw[0];
                    word(call, call.sp() + 0x18c) = r[2].uw[0];
                    r[4].ud[0] = sx(world().stayTexture);
                    r[5].ud[0] = sx(call.sp() + 0x180);
                    r[6].ud[0] = sx(call.sp() + 0x190);
                    r[7].ud[0] = 0xa;
                    r[8] = r[7];
                    r[9] = r[7];
                    r[10].ud[0] = 0x50;
                    if (call.callGuest(8, 0x22cf90, 0x21bd18)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_UcUcUci
                        return;
                L21bd18:
                    word(call, call.sp() + 0x1a0) = r[19].uw[0];
                    word(call, call.sp() + 0x1a4) = r[18].uw[0];
                    r[2].ud[0] = 0x24;
                    word(call, call.sp() + 0x1a8) = r[2].uw[0];
                    word(call, call.sp() + 0x1ac) = r[2].uw[0];
                    r[4] = r[16];
                    r[5].ud[0] = sx(call.sp() + 0x1a0);
                    r[6].ud[0] = sx(call.sp() + 0xe0);
                    r[7].ud[0] = 0x80;
                    if (call.callGuest(8, 0x22cf20, 0x21bd44)) // DrawMenu2DSprite__FP8CTexture8CRect_i_8CRect_i_i
                        return;
                }
            }
        L21bd44:
            r[5].ud[0] = 1;
            r[1].ud[0] = 0x1db0000;
            r[6].ud[0] = sx(menuAtoraSel(call.ram).page);
            if (r[6].ud[0] != 0)
            {
            }
            else
            {
                if (r[17].ud[0] == 0)
                {
                    r[5] = {};
                }
                r[4].ud[0] = 2;
                r[3].ud[0] = sx(word(call, call.sp() + 0xb0));
                if (r[3].ud[0] == r[4].ud[0])
                {
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
                    r[1].ud[0] = sd(r[0].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(word(call, call.sp() + 0xcc));
                        if (r[3].ud[0] != 0)
                        {
                            r[5] = {};
                        }
                    }
                }
            }
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(menuAtoraSel(call.ram).step);
            r[3].ud[0] = 3;
            if (r[4].ud[0] == r[3].ud[0])
                goto L21bde0;
            if (r[6].ud[0] == 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1db0000;
                    r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
                    r[3].ud[0] = 5;
                    if (r[4].ud[0] == r[3].ud[0])
                    {
                    L21bde0:
                        r[5] = {};
                    }
                }
            }
            if (r[5].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[30].uw[0] + 0x15);
                f[0] = r[2].uw[0];
                f[12] = bozo::ps2f::fromInt(f[0]);
                r[2].ud[0] = sx(r[23].uw[0] - 0xe);
                f[0] = r[2].uw[0];
                f[13] = bozo::ps2f::fromInt(f[0]);
                r[4] = r[21];
                r[5] = r[21];
                r[6] = {};
                r[7].ud[0] = sx(world().stayTexture);
                r[8].ud[0] = 0x80;
                if (call.callGuest(8, 0x217b00, 0x21be28))
                    return;
            }
        }
    L21be28:
        f[23] = word(call, call.sp() + 0xc);
        f[22] = word(call, call.sp() + 0x8);
        f[21] = word(call, call.sp() + 0x4);
        f[20] = word(call, call.sp());
        call.close(0x1c0, saves);
    }
    DC_RESUMES(0x21ae80, 0x21aec8, 0x21af50, 0x21af70, 0x21af80, 0x21af90, 0x21afec, 0x21b03c, 0x21b060, 0x21b06c,
               0x21b10c, 0x21b120, 0x21b15c, 0x21b174, 0x21b184, 0x21b150, 0x21b1bc, 0x21b1d0, 0x21b1b0, 0x21b274,
               0x21b308, 0x21b344, 0x21b364, 0x21b388, 0x21b410, 0x21b440, 0x21b4b0, 0x21b4bc, 0x21b4c4, 0x21b4d4,
               0x21b534, 0x21b548, 0x21b570, 0x21b588, 0x21b5b0, 0x21b5c0, 0x21b5e4, 0x21b5fc, 0x21b614, 0x21b640,
               0x21b65c, 0x21b668, 0x21b670, 0x21b6c8, 0x21b6f0, 0x21b740, 0x21b78c, 0x21b7a4, 0x21b818, 0x21b82c,
               0x21b8c0, 0x21b8dc, 0x21b984, 0x21b994, 0x21bb4c, 0x21bb70, 0x21bb94, 0x21bbbc, 0x21bbf0, 0x21bc18,
               0x21bc74, 0x21bc8c, 0x21bca4, 0x21bccc, 0x21bce0, 0x21bd18, 0x21bd44, 0x21be28);

    // void DrawMenuAtoraSelect(): the Atla menu's parts page (the town at 0x1DA825C, 0 none): the village's parts
    // (DrawAtoraSelect), the board's object shaking (DrawMenuObjectVibe at 0x1DA8250 / 54 / 58); once its textures are
    // in (atoraSelectLoaded) the cursor's blink (0x1DA8260) and the page's sprites (DrawMenu2DSprite between two
    // MGSetGsTEXA calls: a GS register setter the original calls, run as guest code here as there), the fade
    // (AllFadeForMenu), the warning message (DrawMsgAtraWarning) and the East King's event (EastKingEventDraw).
    DC_ROUTINE(0x21aa80, "DrawMenuAtoraSelect__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21ab0c: goto L21ab0c;
        case 0x21ab2c: goto L21ab2c;
        case 0x21ab40: goto L21ab40;
        case 0x21ab5c: goto L21ab5c;
        case 0x21abb8: goto L21abb8;
        case 0x21abe4: goto L21abe4;
        case 0x21aca0: goto L21aca0;
        case 0x21adbc: goto L21adbc;
        case 0x21adc8: goto L21adc8;
        case 0x21adf4: goto L21adf4;
        case 0x21ae38: goto L21ae38;
        case 0x21ae68: goto L21ae68;
        default: break;
        }
        call.open(0x90, saves);
        r[4].ud[0] = 0x80;
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = sx(menuAtoraSel(call.ram).step);
        r[3].ud[0] = 2;
        if (r[5].ud[0] != r[3].ud[0])
        {
            r[3].ud[0] = 1;
            if (r[5].ud[0] != r[3].ud[0])
            {
                goto L21aadc;
            }
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(menuAtoraSel(call.ram).frames);
            r[4].ud[0] = sx(r[3].uw[0] << 3);
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(menuAtoraSel(call.ram).frames);
            r[3].ud[0] = sx(r[3].uw[0] << 3);
            r[4].ud[0] = sx(r[4].uw[0] - r[3].uw[0]);
        }
    L21aadc:
        if (sd(r[4].ud[0]) < 0)
        {
            r[4] = {};
        }
        r[1].ud[0] = sd(r[4].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[4].ud[0] = 0x80;
        }
        r[3].ud[0] = 8;
        if (r[5].ud[0] != r[3].ud[0])
        {
            if (call.callGuest(8, 0x21ae80, 0x21ab0c)) // DrawAtoraSelect
                return;
        L21ab0c:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(menuAtoraSel(call.ram).step);
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = 0x1db0000;
                f[12] = menuAtoraSel(call.ram).vibeX;
                if (call.callGuest(8, 0x1110b0, 0x21ab2c)) // fptosi
                    return;
            L21ab2c:
                r[16] = r[2];
                r[1].ud[0] = 0x1db0000;
                f[12] = menuAtoraSel(call.ram).vibeY;
                if (call.callGuest(8, 0x1110b0, 0x21ab40)) // fptosi
                    return;
            L21ab40:
                r[4] = r[16];
                r[5] = r[2];
                r[6].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                r[7].ud[0] = sx(menuAtoraSel(call.ram).vibeSpriteX);
                if (call.callGuest(8, 0x216f40, 0x21ab5c)) // DrawMenuObjectVibe
                    return;
            }
        L21ab5c:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(menuAtoraSel(call.ram).step);
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(w.atoraSelectLoaded);
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(menuAtoraSel(call.ram).frames);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).frames = r[2].uw[0];
                    goto L21ab9c;
                }
            }
            r[1].ud[0] = 0x1db0000;
            menuAtoraSel(call.ram).frames = 0;
        L21ab9c:
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = 0x1c75870;
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = 0x29ea68;
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, 0x1312d0, 0x21abb8)) // CTextureManager::GetTexture
                return;
        L21abb8:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
            half(call, call.sp() + 0x20) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2)));
            half(call, call.sp() + 0x22) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4)));
            half(call, call.sp() + 0x24) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
            half(call, call.sp() + 0x26) = static_cast<uint16_t>(r[3].uw[0]);
            r[7].ud[0] = sx(r[2].uw[0] + 0x8);
            r[6].ud[0] = sx(call.sp() + 0x28);
            r[5].ud[0] = 4;
        L21abe4:
            r[4].ud[0] = sx(word(call, r[7].uw[0]));
            r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
            r[7].ud[0] = sx(r[7].uw[0] + 0x8);
            r[5].ud[0] = sx(r[5].uw[0] - 0x1);
            word(call, r[6].uw[0]) = r[4].uw[0];
            word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
            r[6].ud[0] = sx(r[6].uw[0] + 0x8);
            if (sd(r[5].ud[0]) > 0)
            {
                if (call.checkpoint(32, 0x21abe4))
                    return;
                goto L21abe4;
            }
            r[3].ud[0] = dword(call, r[2].uw[0] + 0x28);
            r[5].ud[0] = sx(call.sp() + 0x48);
            dword(call, r[5].uw[0]) = r[3].ud[0];
            r[3].ud[0] = dword(call, r[2].uw[0] + 0x30);
            dword(call, call.sp() + 0x50) = r[3].ud[0];
            r[3].ud[0] = sx(call.sp() + 0x58);
            f[3] = word(call, r[2].uw[0] + 0x38);
            f[2] = word(call, r[2].uw[0] + 0x3c);
            f[1] = word(call, r[2].uw[0] + 0x40);
            f[0] = word(call, r[2].uw[0] + 0x44);
            word(call, r[3].uw[0]) = f[3];
            word(call, r[3].uw[0] + 0x4) = f[2];
            word(call, r[3].uw[0] + 0x8) = f[1];
            word(call, r[3].uw[0] + 0xc) = f[0];
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x48));
            word(call, call.sp() + 0x68) = r[3].uw[0];
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x4c));
            word(call, call.sp() + 0x6c) = r[2].uw[0];
            r[4].ud[0] = byte(call, r[5].uw[0] + 0x4);
            r[2].ud[0] = 0 & 0x1;
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(0xfffffffb);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, r[5].uw[0] + 0x4) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x88);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7400));
            DC_FIELD(GsTexaReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
            r[5].ud[0] = byte(call, call.sp() + 0x89);
            r[3].ud[0] = 0 + 0x80;
            r[2].ud[0] = sx(0xffffff7f);
            r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x89) = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = 0x80;
            byte(call, call.sp() + 0x88) = static_cast<uint8_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x12f060, 0x21aca0)) // MGSetGsTEXA
                return;
        L21aca0:
            r[10] = {};
            r[16] = {};
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(menuAtoraSel(call.ram).step);
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 9;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 7;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 1;
                        if (r[3].ud[0] != r[2].ud[0])
                        {
                            goto L21ad4c;
                        }
                        r[4].ud[0] = 0x80;
                        r[1].ud[0] = 0x1db0000;
                        r[3].ud[0] = sx(menuAtoraSel(call.ram).frames);
                        r[2].ud[0] = sx(r[3].uw[0] << 3);
                        r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                        r[10].ud[0] = sx(r[4].uw[0] - r[2].uw[0]);
                        goto L21ad4c;
                    }
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(menuAtoraSel(call.ram).frames);
                    r[16].ud[0] = sx(r[2].uw[0] << 1);
                    goto L21ad4c;
                }
                r[3].ud[0] = 0x80;
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(menuAtoraSel(call.ram).frames);
                r[2].ud[0] = sx(r[2].uw[0] << 1);
                r[16].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            }
            else
            {
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(menuAtoraSel(call.ram).frames);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[10].ud[0] = sx(r[2].uw[0] + 0x40);
            }
        L21ad4c:
            if (sd(r[10].ud[0]) < 0)
            {
                r[10] = {};
            }
            r[1].ud[0] = sd(r[10].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[10].ud[0] = 0x80;
            }
            if (sd(r[16].ud[0]) < 0)
            {
                r[16] = {};
            }
            r[1].ud[0] = sd(r[16].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[16].ud[0] = 0x80;
            }
            r[2].ud[0] = 0x140;
            word(call, call.sp() + 0x70) = r[2].uw[0];
            word(call, call.sp() + 0x74) = 0;
            word(call, call.sp() + 0x78) = r[2].uw[0];
            r[2].ud[0] = 0x1c0;
            word(call, call.sp() + 0x7c) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0x20);
            r[5].ud[0] = sx(call.sp() + 0x70);
            r[6] = r[5];
            r[7].ud[0] = 0x40;
            r[8] = r[7];
            r[9] = r[7];
            if (call.callGuest(8, 0x22cf90, 0x21adbc)) // DrawMenu2DSprite
                return;
        L21adbc:
            r[4] = {};
            if (call.callGuest(8, 0x12f060, 0x21adc8)) // MGSetGsTEXA
                return;
        L21adc8:
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(menuAtoraSel(call.ram).step);
            r[3].ud[0] = 7;
            if (r[4].ud[0] != r[3].ud[0])
            {
                r[3].ud[0] = 9;
                if (r[4].ud[0] != r[3].ud[0])
                    goto L21adf4;
            }
            r[4] = r[16];
            if (call.callGuest(8, 0x22d280, 0x21adf4)) // AllFadeForMenu
                return;
        L21adf4:
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(menuAtoraSel(call.ram).step);
            r[3].ud[0] = 0xa;
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = 5;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).anchorMode = r[2].uw[0];
                r[2].ud[0] = 0x80;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes3(call.ram).alpha = r[2].uw[0];
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = 0x1da3b10;
                r[5].ud[0] = 0xb8;
                r[6].ud[0] = 0x96;
                if (call.callGuest(8, 0x219fc0, 0x21ae38)) // DrawMsgAtraWarning
                    return;
            L21ae38:
                goto L21ae4c;
            }
            r[3].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1da0000;
            commonMenuMes3(call.ram).mesId = r[3].uw[0];
        }
    L21ae4c:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = sx(menuAtoraSel(call.ram).step);
        r[3].ud[0] = 8;
        if (r[4].ud[0] == r[3].ud[0])
        {
            if (call.callGuest(8, 0x233340, 0x21ae68)) // EastKingEventDraw
                return;
        }
    L21ae68:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x21aa80, 0x21ab0c, 0x21ab2c, 0x21ab40, 0x21ab5c, 0x21abb8, 0x21abe4, 0x21aca0, 0x21adbc, 0x21adc8,
               0x21adf4, 0x21ae38, 0x21ae68);

    // void AtoraTipInfoInit(): the Atla tips' info set (atoraTipInfo).
    DC_ROUTINE(0x21a060, "AtoraTipInfoInit__Fv", leaf, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        r[3].ud[0] = sx(w.atoraTipInfo);
        DC_FIELD(HaveItem, word00, call.ram, r[3].uw[0]) = 0;
        r[4].ud[0] = sx(0xffffffff);
        r[3].ud[0] = sx(w.atoraTipInfo);
        DC_FIELD(HaveItem, word08, call.ram, r[3].uw[0]) = r[4].uw[0];
        r[3].ud[0] = sx(w.atoraTipInfo);
        DC_FIELD(HaveItem, fromSlot, call.ram, r[3].uw[0]) = r[4].uw[0];
        r[3].ud[0] = sx(w.atoraTipInfo);
        DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
        return;
    }

    // int AtoraBoardKey(): the Atla board's keys: the cursor, the tips, the choice.
    DC_ROUTINE(0x21ca90, "AtoraBoardKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21cacc: goto L21cacc;
        case 0x21cb00: goto L21cb00;
        case 0x21cbac: goto L21cbac;
        case 0x21cbdc: goto L21cbdc;
        case 0x21cc34: goto L21cc34;
        case 0x21cc84: goto L21cc84;
        case 0x21cd30: goto L21cd30;
        case 0x21cd4c: goto L21cd4c;
        case 0x21cd9c: goto L21cd9c;
        case 0x21cdcc: goto L21cdcc;
        case 0x21ce44: goto L21ce44;
        case 0x21ce60: goto L21ce60;
        case 0x21ceb0: goto L21ceb0;
        case 0x21cf10: goto L21cf10;
        case 0x21cf2c: goto L21cf2c;
        case 0x21cf44: goto L21cf44;
        case 0x21cf5c: goto L21cf5c;
        case 0x21d040: goto L21d040;
        case 0x21d058: goto L21d058;
        case 0x21d088: goto L21d088;
        case 0x21d0a0: goto L21d0a0;
        case 0x21d0d0: goto L21d0d0;
        case 0x21d0dc: goto L21d0dc;
        case 0x21d180: goto L21d180;
        case 0x21d1f4: goto L21d1f4;
        case 0x21d214: goto L21d214;
        case 0x21d268: goto L21d268;
        case 0x21d30c: goto L21d30c;
        case 0x21d378: goto L21d378;
        case 0x21d3b4: goto L21d3b4;
        case 0x21d3c8: goto L21d3c8;
        case 0x21d3f8: goto L21d3f8;
        case 0x21d420: goto L21d420;
        case 0x21d460: goto L21d460;
        case 0x21d490: goto L21d490;
        default: break;
        }
        call.open(0xa0, saves);
        r[1].ud[0] = 0x1db0000;
        r[22].ud[0] = sx(menuAtoraSel(call.ram).mode);
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
        if (call.callGuest(8, 0x218780, 0x21cacc)) // AtraBoardMaxNum
            return;
    L21cacc:
        r[16] = r[2];
        r[1].ud[0] = 0x1db0000;
        r[17].ud[0] = sx(menuAtoraSel(call.ram).row);
        r[1].ud[0] = 0x1db0000;
        r[18].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
        r[19] = {};
        r[20] = {};
        r[21].ud[0] = sx(0xffffffff);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        r[5].ud[0] = 0x1000;
        if (call.callGuest(8, 0x12b870, 0x21cb00)) // CGamePad::Down
            return;
    L21cb00:
        if (r[2].ud[0] != 0)
        {
            r[19].ud[0] = 1;
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).part = static_cast<uint16_t>(r[2].uw[0]);
                }
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).row = 0;
                goto L21d020;
            }
            r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[3].ud[0]) < 7 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[3].uw[0] - 0x3);
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).row = r[2].uw[0];
                    goto L21d020;
                }
            }
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
            r[1].ud[0] = sd(r[0].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
                goto L21d020;
            r[2].ud[0] = sx(r[2].uw[0] - 0x1);
            r[1].ud[0] = 0x1db0000;
            menuAtoraSel(call.ram).part = static_cast<uint16_t>(r[2].uw[0]);
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
            r[5].ud[0] = sx(call.sp() + 0x80);
            if (call.callGuest(8, 0x218b60, 0x21cbac)) // AtoraBoardEnableMovePos
                return;
        L21cbac:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
            r[2].ud[0] = sx(r[2].uw[0] + 0x3);
            r[1].ud[0] = 0x1db0000;
            menuAtoraSel(call.ram).row = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
            r[5].ud[0] = sx(r[2].uw[0] - 0x1);
            r[4].ud[0] = sx(call.sp() + 0x80);
            r[6].ud[0] = 3;
            if (call.callGuest(8, 0x218c70, 0x21cbdc)) // AtoraBoardGoToPos
                return;
        L21cbdc:
            r[5] = r[2];
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x80));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[5].uw[0] + 0x1);
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).row = r[2].uw[0];
                goto L21d020;
            }
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
            r[2].ud[0] = sx(r[2].uw[0] - 0x3);
            r[1].ud[0] = 0x1db0000;
            menuAtoraSel(call.ram).row = r[2].uw[0];
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
            r[5].ud[0] = sx(r[2].uw[0] - 0x1);
            r[6] = {};
            if (call.callGuest(8, 0x218c70, 0x21cc34)) // AtoraBoardGoToPos
                return;
        L21cc34:
            r[5] = r[2];
            r[2].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + call.sp());
            r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x80));
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[5].uw[0] + 0x1);
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).row = r[2].uw[0];
                goto L21d020;
            }
            r[1].ud[0] = 0x1db0000;
            menuAtoraSel(call.ram).row = 0;
        }
        else
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x4000;
            if (call.callGuest(8, 0x12b870, 0x21cc84)) // CGamePad::Down
                return;
        L21cc84:
            if (r[2].ud[0] != 0)
            {
                r[19].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
                if (r[3].ud[0] == 0)
                {
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                    r[2].ud[0] = sx(r[16].uw[0] - 0x1);
                    r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        goto L21d020;
                    r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).part = static_cast<uint16_t>(r[2].uw[0]);
                    goto L21d020;
                }
                r[2].ud[0] = sd(r[3].ud[0]) < 4 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[1].ud[0] = sd(r[3].ud[0]) < 7 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1db0000;
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                        r[2].ud[0] = sx(r[16].uw[0] - 0x1);
                        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] == 0)
                            goto L21d020;
                        r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                        r[1].ud[0] = 0x1db0000;
                        menuAtoraSel(call.ram).part = static_cast<uint16_t>(r[2].uw[0]);
                        r[1].ud[0] = 0x1db0000;
                        r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
                        r[2].ud[0] = sx(r[2].uw[0] - 0x3);
                        r[1].ud[0] = 0x1db0000;
                        menuAtoraSel(call.ram).row = r[2].uw[0];
                        r[1].ud[0] = 0x1db0000;
                        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                        r[5].ud[0] = sx(call.sp() + 0x80);
                        if (call.callGuest(8, 0x218b60, 0x21cd30)) // AtoraBoardEnableMovePos
                            return;
                    L21cd30:
                        r[1].ud[0] = 0x1db0000;
                        r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
                        r[5].ud[0] = sx(r[2].uw[0] - 0x1);
                        r[4].ud[0] = sx(call.sp() + 0x80);
                        r[6] = {};
                        if (call.callGuest(8, 0x218c70, 0x21cd4c)) // AtoraBoardGoToPos
                            return;
                    L21cd4c:
                        r[5] = r[2];
                        r[2].ud[0] = sx(r[2].uw[0] << 2);
                        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x80));
                        if (r[2].ud[0] != 0)
                        {
                            r[2].ud[0] = sx(r[5].uw[0] + 0x1);
                            r[1].ud[0] = 0x1db0000;
                            menuAtoraSel(call.ram).row = r[2].uw[0];
                            goto L21d020;
                        }
                        r[1].ud[0] = 0x1db0000;
                        menuAtoraSel(call.ram).row = 0;
                        goto L21d020;
                    }
                }
                r[1].ud[0] = 0x1db0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                r[5].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x218b60, 0x21cd9c)) // AtoraBoardEnableMovePos
                    return;
            L21cd9c:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
                r[2].ud[0] = sx(r[2].uw[0] + 0x3);
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).row = r[2].uw[0];
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
                r[5].ud[0] = sx(r[2].uw[0] - 0x1);
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[6].ud[0] = 3;
                if (call.callGuest(8, 0x218c70, 0x21cdcc)) // AtoraBoardGoToPos
                    return;
            L21cdcc:
                r[5] = r[2];
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x80));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[5].uw[0] + 0x1);
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).row = r[2].uw[0];
                    goto L21d020;
                }
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                r[2].ud[0] = sx(r[16].uw[0] - 0x1);
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto L21d020;
                r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).part = static_cast<uint16_t>(r[2].uw[0]);
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
                r[2].ud[0] = sx(r[2].uw[0] - 0x3);
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).row = r[2].uw[0];
                r[1].ud[0] = 0x1db0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                r[5].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x218b60, 0x21ce44)) // AtoraBoardEnableMovePos
                    return;
            L21ce44:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
                r[5].ud[0] = sx(r[2].uw[0] - 0x1);
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[6] = {};
                if (call.callGuest(8, 0x218c70, 0x21ce60)) // AtoraBoardGoToPos
                    return;
            L21ce60:
                r[5] = r[2];
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x80));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[5].uw[0] + 0x1);
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).row = r[2].uw[0];
                    goto L21d020;
                }
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).row = 0;
                goto L21d020;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x8000;
            if (call.callGuest(8, 0x12b870, 0x21ceb0)) // CGamePad::Down
                return;
        L21ceb0:
            if (r[2].ud[0] != 0)
            {
                r[19].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).row = r[2].uw[0];
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
                if (sd(r[3].ud[0]) > 0)
                {
                    r[2].ud[0] = 3;
                    if (r[3].ud[0] != r[2].ud[0])
                        goto L21d020;
                }
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).row = 0;
                goto L21d020;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x2000;
            if (call.callGuest(8, 0x12b870, 0x21cf10)) // CGamePad::Down
                return;
        L21cf10:
            if (r[2].ud[0] != 0)
            {
                r[19].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                if (call.callGuest(8, 0x218470, 0x21cf2c)) // SearchAtoraInfo
                    return;
            L21cf2c:
                r[16] = r[2];
                r[1].ud[0] = 0x1db0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                r[5].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x218b60, 0x21cf44)) // AtoraBoardEnableMovePos
                    return;
            L21cf44:
                r[2] = {};
                if (r[16].ud[0] != 0)
                {
                    r[4] = r[16];
                    if (call.callGuest(8, 0x218610, 0x21cf5c)) // AtoraCompOrEvent
                        return;
                }
            L21cf5c:
                r[4] = {};
                if (r[16].ud[0] != 0)
                {
                    if (r[2].ud[0] == 0)
                        goto L21cf7c;
                }
                r[4].ud[0] = 1;
                goto L21cfd4;
            L21cf7c:
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + call.sp());
                r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x80));
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[3].uw[0] + 0x1);
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).row = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
                    r[2].ud[0] = 4;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[2].ud[0] = 7;
                        if (r[3].ud[0] != r[2].ud[0])
                            goto L21cfd4;
                    }
                    r[4].ud[0] = 1;
                }
                else
                {
                    r[4].ud[0] = 1;
                }
            L21cfd4:
                if (r[4].ud[0] != 0)
                {
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).page = r[2].uw[0];
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(menuAtoraSel(call.ram).boardScroll);
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                    r[2].ud[0] = sx(r[2].uw[0] + 0x5);
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).row = r[2].uw[0];
                }
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(menuAtoraSel(call.ram).page);
                r[2].ud[0] = 1;
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).boardPage = r[2].uw[0];
                }
            }
        }
    L21d020:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(menuAtoraSel(call.ram).page);
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
            if (call.callGuest(8, 0x218470, 0x21d040)) // SearchAtoraInfo
                return;
        L21d040:
            r[3] = {};
            if (r[2].ud[0] != 0)
            {
                r[4] = r[2];
                if (call.callGuest(8, 0x218610, 0x21d058)) // AtoraCompOrEvent
                    return;
            L21d058:
                r[3] = r[2];
            }
            if (r[3].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).row = 0;
            }
        }
        if (r[19].ud[0] == 0)
        {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x21d088)) // CGamePad::Down
                return;
        L21d088:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                if (call.callGuest(8, 0x218470, 0x21d0a0)) // SearchAtoraInfo
                    return;
            L21d0a0:
                r[16] = r[2];
                if (r[16].ud[0] == 0)
                    goto L21d460;
                r[19] = {};
                r[3].ud[0] = sx(word(call, r[16].uw[0] + 0xc));
                r[2].ud[0] = sx(word(call, r[16].uw[0] + 0x18));
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[19].ud[0] = 1;
                }
                r[4] = r[16];
                if (call.callGuest(8, 0x218610, 0x21d0d0)) // AtoraCompOrEvent
                    return;
            L21d0d0:
                r[4].ud[0] = sx(word(call, r[16].uw[0]));
                if (call.callGuest(8, 0x218500, 0x21d0dc)) // AtoraAllTipGet
                    return;
            L21d0dc:
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(menuAtoraSel(call.ram).mode);
                r[4].ud[0] = 1;
                if (r[3].ud[0] == r[4].ud[0])
                {
                    r[2].ud[0] = 0xa;
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).step = r[2].uw[0];
                    r[21].ud[0] = 2;
                    goto L21d460;
                }
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = sx(w.atoraTipInfo);
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0])));
                    r[1].ud[0] = sd(r[3].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[21].ud[0] = 2;
                        goto L21d460;
                    }
                    if (r[19].ud[0] == 0)
                    {
                        if (sd(r[3].ud[0]) < 0)
                        {
                            r[3].ud[0] = 2;
                            if (r[22].ud[0] == r[3].ud[0])
                            {
                                r[5].ud[0] = sx(world().edNowMap);
                                r[1].ud[0] = 0x1db0000;
                                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
                                if (r[5].ud[0] == r[3].ud[0])
                                {
                                    r[1].ud[0] = 0x1db0000;
                                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                                    r[1].ud[0] = 0x1db0000;
                                    menuAtoraSel(call.ram).choicePart = static_cast<uint16_t>(r[2].uw[0]);
                                    if (call.callGuest(8, 0x22cef0, 0x21d180)) // ComMenuSePlay
                                        return;
                                L21d180:
                                    r[2].ud[0] = 0xa;
                                    goto L21d494;
                                }
                            }
                        }
                    }
                    if (r[2].ud[0] != 0)
                    {
                        r[1].ud[0] = 0x1db0000;
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
                        r[2].ud[0] = 5;
                        if (r[3].ud[0] == r[2].ud[0])
                        {
                            r[2].ud[0] = 3;
                            r[1].ud[0] = 0x1db0000;
                            menuAtoraSel(call.ram).step = r[2].uw[0];
                            r[1].ud[0] = 0x1db0000;
                            menuAtoraSel(call.ram).frames = 0;
                            r[1].ud[0] = 0x1db0000;
                            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                            r[1].ud[0] = 0x1db0000;
                            menuAtoraSel(call.ram).choicePart = static_cast<uint16_t>(r[2].uw[0]);
                            goto L21d460;
                        }
                    }
                    r[21].ud[0] = 2;
                    goto L21d460;
                }
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x21d1f4)) // ComMenuSePlay
                        return;
                L21d1f4:
                    r[2] = {};
                    goto L21d494;
                }
                r[1].ud[0] = 0x1db0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                r[5].ud[0] = sx(call.sp() + 0x80);
                if (call.callGuest(8, 0x218b60, 0x21d214)) // AtoraBoardEnableMovePos
                    return;
            L21d214:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
                r[19].ud[0] = sx(r[2].uw[0] - 0x1);
                r[2].ud[0] = sx(w.atoraTipInfo);
                r[7].ud[0] = sx(r[2].uw[0] + 0x10);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                if (sd(r[2].ud[0]) < 0)
                {
                    r[6].ud[0] = sx(r[19].uw[0] << 5);
                    r[2].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
                    r[8].ud[0] = sx(r[2].uw[0] + 0x2c);
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2c));
                    if (r[2].ud[0] == 0)
                    {
                        r[21].ud[0] = 2;
                        goto L21d460;
                    }
                    r[4].ud[0] = 1;
                    r[5] = r[19];
                    goto L21d290;
                L21d268:
                    r[2].ud[0] = sx(r[5].uw[0] << 5);
                    r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x28));
                    if (r[19].ud[0] == r[2].ud[0])
                    {
                        r[2].ud[0] = sx(word(call, r[3].uw[0] + 0x2c));
                        if (r[2].ud[0] != 0)
                        {
                            r[4] = {};
                        }
                    }
                    r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                L21d290:
                    r[2].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
                    if (r[2].ud[0] != 0)
                    {
                        if (call.checkpoint(32, 0x21d268))
                            return;
                        goto L21d268;
                    }
                    if (r[4].ud[0] != 0)
                    {
                        r[2].ud[0] = sx(r[6].uw[0] + r[16].uw[0]);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x24)));
                        half(call, r[7].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                        word(call, r[8].uw[0]) = 0;
                        r[2].ud[0] = sx(w.atoraTipInfo);
                        DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]) = r[19].uw[0];
                        r[2].ud[0] = sx(w.atoraTipInfo);
                        DC_FIELD(HaveItem, word00, call.ram, r[2].uw[0]) = 0;
                        r[1].ud[0] = 0x1db0000;
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                        r[2].ud[0] = sx(w.atoraTipInfo);
                        DC_FIELD(HaveItem, word08, call.ram, r[2].uw[0]) = r[3].uw[0];
                        r[21].ud[0] = 6;
                        goto L21d460;
                    }
                    r[21].ud[0] = 2;
                    goto L21d460;
                }
                r[2].ud[0] = sx(r[19].uw[0] << 5);
                r[2].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
                r[22].ud[0] = sx(r[2].uw[0] + 0x24);
                r[1].ud[0] = 0x1db0000;
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
                r[5].ud[0] = sx(word(call, r[16].uw[0]));
                if (call.callGuest(8, 0x158e00, 0x21d30c)) // GetEditAtraPartsData
                    return;
            L21d30c:
                r[3].ud[0] = sx(r[19].uw[0] << 3);
                r[3].ud[0] = sx(r[3].uw[0] - r[19].uw[0]);
                r[3].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[4].ud[0] = sx(r[2].uw[0] + 0x14);
                r[19].ud[0] = 1;
                r[2].ud[0] = sx(w.atoraTipInfo);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                r[2].ud[0] = sx(word(call, r[22].uw[0]));
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[19] = {};
                }
                r[2].ud[0] = sx(word(call, r[22].uw[0] + 0x8));
                if (r[2].ud[0] != 0)
                {
                    r[19] = {};
                }
                r[2].ud[0] = sx(word(call, r[22].uw[0] + 0x4));
                if (sd(r[2].ud[0]) >= 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] << 5);
                    r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                    r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x2c));
                    if (r[2].ud[0] == 0)
                    {
                        r[19] = {};
                    }
                }
                if (call.callGuest(8, 0x2188e0, 0x21d378)) // AtraTipCanDisplay
                    return;
            L21d378:
                if (r[2].ud[0] == 0)
                {
                    r[19] = {};
                }
                if (r[19].ud[0] != 0)
                {
                    r[2].ud[0] = 1;
                    word(call, r[22].uw[0] + 0x8) = r[2].uw[0];
                    if (r[16].ud[0] == 0)
                    {
                        r[2] = {};
                        goto L21d494;
                    }
                    r[4].ud[0] = sx(word(call, r[16].uw[0]));
                    if (call.callGuest(8, 0x218500, 0x21d3b4)) // AtoraAllTipGet
                        return;
                L21d3b4:
                    if (r[2].ud[0] != 0)
                    {
                        r[4].ud[0] = 0xf;
                        if (call.callGuest(8, 0x22cef0, 0x21d3c8)) // ComMenuSePlay
                            return;
                    L21d3c8:
                        r[2].ud[0] = 4;
                        r[1].ud[0] = 0x1db0000;
                        menuAtoraSel(call.ram).step = r[2].uw[0];
                        r[1].ud[0] = 0x1db0000;
                        menuAtoraSel(call.ram).row = 0;
                        r[1].ud[0] = 0x1db0000;
                        menuAtoraSel(call.ram).frames = 0;
                    }
                    else
                    {
                        r[21].ud[0] = 5;
                    }
                    if (call.callGuest(8, 0x21a060, 0x21d3f8)) // AtoraTipInfoInit
                        return;
                L21d3f8:
                    goto L21d460;
                }
                r[21].ud[0] = 2;
                goto L21d460;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x21d420)) // CGamePad::Down
                return;
        L21d420:
            if (r[2].ud[0] != 0)
            {
                r[21].ud[0] = 2;
                r[2].ud[0] = sx(w.atoraTipInfo);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                if (sd(r[2].ud[0]) < 0)
                {
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
                    r[1].ud[0] = 0x1db0000;
                    menuAtoraSel(call.ram).choicePart = static_cast<uint16_t>(r[2].uw[0]);
                    r[20].ud[0] = 0x64;
                    goto L21d460;
                }
                if (call.callGuest(8, 0x21d7c0, 0x21d460)) // AtoraMenuTipCancel
                    return;
            }
        }
    L21d460:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
        if (r[17].ud[0] != r[2].ud[0])
            goto L21d480;
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
        if (r[18].ud[0] != r[2].ud[0])
        {
        L21d480:
            r[21] = {};
        }
        r[4] = r[21];
        if (call.callGuest(8, 0x22cef0, 0x21d490)) // ComMenuSePlay
            return;
    L21d490:
        r[2] = r[20];
    L21d494:
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x21ca90, 0x21cacc, 0x21cb00, 0x21cbac, 0x21cbdc, 0x21cc34, 0x21cc84, 0x21cd30, 0x21cd4c, 0x21cd9c,
               0x21cdcc, 0x21ce44, 0x21ce60, 0x21ceb0, 0x21cf10, 0x21cf2c, 0x21cf44, 0x21cf5c, 0x21d040, 0x21d058,
               0x21d088, 0x21d0a0, 0x21d0d0, 0x21d0dc, 0x21d180, 0x21d1f4, 0x21d214, 0x21d268, 0x21d30c, 0x21d378,
               0x21d3b4, 0x21d3c8, 0x21d3f8, 0x21d420, 0x21d460, 0x21d490);

    // int AtoraTipKey(): the Atla tips' keys.
    DC_ROUTINE(0x21d4c0, "AtoraTipKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21d504: goto L21d504;
        case 0x21d528: goto L21d528;
        case 0x21d544: goto L21d544;
        case 0x21d55c: goto L21d55c;
        case 0x21d5cc: goto L21d5cc;
        case 0x21d608: goto L21d608;
        case 0x21d650: goto L21d650;
        case 0x21d664: goto L21d664;
        case 0x21d6a4: goto L21d6a4;
        case 0x21d6b8: goto L21d6b8;
        case 0x21d718: goto L21d718;
        case 0x21d72c: goto L21d72c;
        case 0x21d750: goto L21d750;
        case 0x21d76c: goto L21d76c;
        case 0x21d780: goto L21d780;
        case 0x21d788: goto L21d788;
        default: break;
        }
        call.open(0x90, saves);
        r[16] = {};
        r[1].ud[0] = 0x1db0000;
        r[17].ud[0] = sx(menuAtoraSel(call.ram).row);
        r[1].ud[0] = 0x1db0000;
        r[18].ud[0] = sx(menuAtoraSel(call.ram).page);
        r[1].ud[0] = 0x1db0000;
        r[19].ud[0] = sx(menuAtoraSel(call.ram).boardKind);
        if (call.callGuest(8, 0x22ef60, 0x21d504)) // PersonalBoardKey
            return;
    L21d504:
        r[3].ud[0] = 1;
        if (r[2].ud[0] != r[3].ud[0])
        {
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
            if (call.callGuest(8, 0x218470, 0x21d528)) // SearchAtoraInfo
                return;
        L21d528:
            r[20] = r[2];
            r[21] = {};
            if (r[20].ud[0] != 0)
            {
                r[4] = r[20];
                if (call.callGuest(8, 0x218610, 0x21d544)) // AtoraCompOrEvent
                    return;
            L21d544:
                r[21] = r[2];
            }
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
            r[5].ud[0] = sx(call.sp() + 0x70);
            if (call.callGuest(8, 0x218b60, 0x21d55c)) // AtoraBoardEnableMovePos
                return;
        L21d55c:
            r[1].ud[0] = 0x1db0000;
            menuAtoraSel(call.ram).page = 0;
            if (r[20].ud[0] != 0)
            {
                if (r[21].ud[0] == 0)
                    goto L21d584;
            }
            r[1].ud[0] = 0x1db0000;
            menuAtoraSel(call.ram).row = 0;
            goto L21d5fc;
        L21d584:
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(menuAtoraSel(call.ram).row);
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(menuAtoraSel(call.ram).boardScroll);
            r[2].ud[0] = sx(r[3].uw[0] << 2);
            r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] + 0xa);
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[5].ud[0] = 2;
            }
            else
            {
                r[5].ud[0] = 5;
            }
            r[4].ud[0] = sx(call.sp() + 0x70);
            r[6] = {};
            if (call.callGuest(8, 0x218c70, 0x21d5cc)) // AtoraBoardGoToPos
                return;
        L21d5cc:
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[3].ud[0] = sx(r[3].uw[0] + call.sp());
            r[3].ud[0] = sx(word(call, r[3].uw[0] + 0x70));
            if (r[3].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).row = r[2].uw[0];
            }
            else
            {
                r[1].ud[0] = 0x1db0000;
                menuAtoraSel(call.ram).row = 0;
            }
        L21d5fc:
            r[4] = {};
            if (call.callGuest(8, 0x22cef0, 0x21d608)) // ComMenuSePlay
                return;
        }
    L21d608:
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(menuAtoraSel(call.ram).page);
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
            if (r[17].ud[0] == r[2].ud[0])
            {
                if (r[18].ud[0] == r[3].ud[0])
                {
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(menuAtoraSel(call.ram).boardKind);
                    if (r[19].ud[0] == r[2].ud[0])
                        goto L21d650;
                }
            }
            r[4] = {};
            if (call.callGuest(8, 0x22cef0, 0x21d650)) // ComMenuSePlay
                return;
        L21d650:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x40;
            if (call.callGuest(8, 0x12b870, 0x21d664)) // CGamePad::Down
                return;
        L21d664:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(menuAtoraSel(call.ram).row);
                r[3].ud[0] = sx(r[2].uw[0] << 1);
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(menuAtoraSel(call.ram).tipList);
                r[16].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(w.atoraTipInfo);
                r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
                if (r[3].ud[0] == r[2].ud[0])
                {
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, 0x22cef0, 0x21d6a4)) // ComMenuSePlay
                        return;
                L21d6a4:
                }
                else
                {
                    r[4].ud[0] = 1;
                    if (call.callGuest(8, 0x22cef0, 0x21d6b8)) // ComMenuSePlay
                        return;
                L21d6b8:
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[16].uw[0])));
                    r[2].ud[0] = sx(w.atoraTipInfo);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                    half(call, r[16].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                    r[2].ud[0] = sx(w.atoraTipInfo);
                    DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
                    r[1].ud[0] = 0x1db0000;
                    r[3].ud[0] = sx(menuAtoraSel(call.ram).row);
                    r[2].ud[0] = sx(w.atoraTipInfo);
                    DC_FIELD(HaveItem, fromSlot, call.ram, r[2].uw[0]) = r[3].uw[0];
                    r[3].ud[0] = 1;
                    r[2].ud[0] = sx(w.atoraTipInfo);
                    DC_FIELD(HaveItem, word00, call.ram, r[2].uw[0]) = r[3].uw[0];
                    r[3].ud[0] = sx(0xffffffff);
                    r[2].ud[0] = sx(w.atoraTipInfo);
                    DC_FIELD(HaveItem, word08, call.ram, r[2].uw[0]) = r[3].uw[0];
                }
                r[2] = {};
                goto L21d78c;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x20;
            if (call.callGuest(8, 0x12b870, 0x21d718)) // CGamePad::Down
                return;
        L21d718:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 2;
                if (call.callGuest(8, 0x22cef0, 0x21d72c)) // ComMenuSePlay
                    return;
            L21d72c:
                r[2].ud[0] = sx(w.atoraTipInfo);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[2].uw[0])));
                if (sd(r[2].ud[0]) < 0)
                {
                    r[16].ud[0] = 0x64;
                    goto L21d788;
                }
                if (call.callGuest(8, 0x21d7c0, 0x21d750)) // AtoraMenuTipCancel
                    return;
            L21d750:
                goto L21d788;
            }
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x80;
            if (call.callGuest(8, 0x12b870, 0x21d76c)) // CGamePad::Down
                return;
        L21d76c:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 1;
                if (call.callGuest(8, 0x22cef0, 0x21d780)) // ComMenuSePlay
                    return;
            L21d780:
                if (call.callGuest(8, 0x21c270, 0x21d788)) // SeitonAtoraTipBoard
                    return;
            }
        }
    L21d788:
        r[2] = r[16];
    L21d78c:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x21d4c0, 0x21d504, 0x21d528, 0x21d544, 0x21d55c, 0x21d5cc, 0x21d608, 0x21d650, 0x21d664, 0x21d6a4,
               0x21d6b8, 0x21d718, 0x21d72c, 0x21d750, 0x21d76c, 0x21d780, 0x21d788);

    // void AtoraMenuTipCancel(): the tip chosen given back (its part -1).
    DC_ROUTINE(0x21d7c0, "AtoraMenuTipCancel__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x21d828: goto L21d828;
        default: break;
        }
        call.open(0x10, saves);
        r[5].ud[0] = sx(w.atoraTipInfo);
        r[4].ud[0] = sx(DC_FIELD(HaveItem, word00, call.ram, r[5].uw[0]));
        if (r[4].ud[0] != 0)
        {
            r[3].ud[0] = 1;
            if (r[4].ud[0] != r[3].ud[0])
            {
                goto L21d878;
            }
            r[3].ud[0] = sx(word(call, r[5].uw[0] + 0xc));
            r[4].ud[0] = sx(r[3].uw[0] << 1);
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = sx(menuAtoraSel(call.ram).tipList);
            r[6].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[6].uw[0])));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[5].uw[0] + 0x10)));
            half(call, r[6].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = sx(w.atoraTipInfo);
            DC_FIELD(HaveItem, itemId, call.ram, r[3].uw[0]) = static_cast<uint16_t>(r[4].uw[0]);
        }
        else
        {
            r[4].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
            if (call.callGuest(8, 0x218470, 0x21d828)) // SearchAtoraInfo
                return;
        L21d828:
            r[6].ud[0] = sx(w.atoraTipInfo);
            r[3].ud[0] = sx(DC_FIELD(HaveItem, fromSlot, call.ram, r[6].uw[0]));
            r[3].ud[0] = sx(r[3].uw[0] << 5);
            r[3].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
            r[5].ud[0] = sx(r[3].uw[0] + 0x24);
            r[4].ud[0] = sx(word(call, r[3].uw[0] + 0x24));
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(HaveItem, itemId, call.ram, r[6].uw[0])));
            if (r[4].ud[0] == r[3].ud[0])
            {
                r[3].ud[0] = sx(word(call, r[5].uw[0] + 0x8));
                if (r[3].ud[0] == 0)
                {
                    r[3].ud[0] = 1;
                    word(call, r[5].uw[0] + 0x8) = r[3].uw[0];
                }
            }
            r[4].ud[0] = sx(w.atoraTipInfo);
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(static_cast<uint16_t>(DC_FIELD(HaveItem, word08, call.ram, r[4].uw[0]))));
            r[1].ud[0] = 0x1db0000;
            menuAtoraSel(call.ram).part = static_cast<uint16_t>(r[3].uw[0]);
            r[3].ud[0] = sx(0xffffffff);
            DC_FIELD(HaveItem, itemId, call.ram, r[4].uw[0]) = static_cast<uint16_t>(r[3].uw[0]);
        }
    L21d878:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x21d7c0, 0x21d828);

    // DrawMsgAtraWarning(ClsMes *, int, int): it calls ClsMes::MakeMesWin, MenuTextureReload, ClsMes::Step,
    // ClsMes::DrawMesWin.
    DC_ROUTINE(0x219fc0, "DrawMsgAtraWarning__FP6ClsMesii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21a000: goto L21a000;
        case 0x21a010: goto L21a010;
        case 0x21a01c: goto L21a01c;
        case 0x21a038: goto L21a038;
        case 0x21a044: goto L21a044;
        default: break;
        }
        call.open(0x40, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        if (r[18].ud[0] != 0)
        {
            r[2].ud[0] = sx(DC_FIELD(ClsMes, mesId, call.ram, r[18].uw[0]));
            r[5].ud[0] = 0xc8;
            if (r[2].ud[0] != r[5].ud[0])
            {
                if (call.callGuest(8, 0x150550, 0x21a000)) // ClsMes::MakeMesWin
                    return;
            }
        L21a000:
            r[4] = r[18];
            r[5].ud[0] = 0xc8;
            if (call.callGuest(8, 0x150550, 0x21a010)) // ClsMes::MakeMesWin
                return;
        L21a010:
            r[4].ud[0] = sx(DC_FIELD(ClsMes, fontTexture, call.ram, r[18].uw[0]));
            if (call.callGuest(8, 0x22d0e0, 0x21a01c)) // MenuTextureReload
                return;
        L21a01c:
            r[2].ud[0] = 1;
            DC_FIELD(ClsMes, fitToText, call.ram, r[18].uw[0]) = r[2].uw[0];
            DC_FIELD(ClsMes, x, call.ram, r[18].uw[0]) = r[17].uw[0];
            DC_FIELD(ClsMes, y, call.ram, r[18].uw[0]) = r[16].uw[0];
            r[4] = r[18];
            if (call.callGuest(8, 0x14dd90, 0x21a038)) // ClsMes::Step
                return;
        L21a038:
            r[4] = r[18];
            if (call.callGuest(8, 0x153310, 0x21a044)) // ClsMes::DrawMesWin
                return;
        }
    L21a044:
        goto out;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x219fc0, 0x21a000, 0x21a010, 0x21a01c, 0x21a038, 0x21a044);

    // GetMenuAtraEventFlag(): a leaf (no calls).
    DC_ROUTINE(0x21a090, "GetMenuAtraEventFlag__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).eventFlag));
        return;
    }

    // SetMenuAtraEventFlag(int): a leaf (no calls).
    DC_ROUTINE(0x21a0a0, "SetMenuAtraEventFlag__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[1].ud[0] = 0x1db0000;
        menuAtoraSel(call.ram).eventFlag = static_cast<uint16_t>(r[4].uw[0]);
        return;
    }

    // AtoraBoardFadeEffect(): it calls CTextureManager::GetTexture, MGSetGsTEXA, set2DSprite.
    DC_ROUTINE(0x21d890, "AtoraBoardFadeEffect__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x21d8bc: goto L21d8bc;
        case 0x21d8e8: goto L21d8e8;
        case 0x21d9b0: goto L21d9b0;
        case 0x21da34: goto L21da34;
        case 0x21da90: goto L21da90;
        case 0x21dafc: goto L21dafc;
        case 0x21db6c: goto L21db6c;
        case 0x21dbd0: goto L21dbd0;
        case 0x21dc34: goto L21dc34;
        case 0x21dc40: goto L21dc40;
        default: break;
        }
        call.open(0x160, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29ea68;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x21d8bc)) // CTextureManager::GetTexture
            return;
    L21d8bc:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0])));
        half(call, call.sp() + 0x40) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x2)));
        half(call, call.sp() + 0x42) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x4)));
        half(call, call.sp() + 0x44) = static_cast<uint16_t>(r[3].uw[0]);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0x6)));
        half(call, call.sp() + 0x46) = static_cast<uint16_t>(r[3].uw[0]);
        r[7].ud[0] = sx(r[2].uw[0] + 0x8);
        r[6].ud[0] = sx(call.sp() + 0x48);
        r[5].ud[0] = 4;
    L21d8e8:
        r[4].ud[0] = sx(word(call, r[7].uw[0]));
        r[3].ud[0] = sx(word(call, r[7].uw[0] + 0x4));
        r[7].ud[0] = sx(r[7].uw[0] + 0x8);
        r[5].ud[0] = sx(r[5].uw[0] - 0x1);
        word(call, r[6].uw[0]) = r[4].uw[0];
        word(call, r[6].uw[0] + 0x4) = r[3].uw[0];
        r[6].ud[0] = sx(r[6].uw[0] + 0x8);
        if (sd(r[5].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x21d8e8))
                return;
            goto L21d8e8;
        }
        r[3].ud[0] = dword(call, r[2].uw[0] + 0x28);
        r[5].ud[0] = sx(call.sp() + 0x68);
        dword(call, r[5].uw[0]) = r[3].ud[0];
        r[3].ud[0] = dword(call, r[2].uw[0] + 0x30);
        dword(call, call.sp() + 0x70) = r[3].ud[0];
        r[3].ud[0] = sx(call.sp() + 0x78);
        f[3] = word(call, r[2].uw[0] + 0x38);
        f[2] = word(call, r[2].uw[0] + 0x3c);
        f[1] = word(call, r[2].uw[0] + 0x40);
        f[0] = word(call, r[2].uw[0] + 0x44);
        word(call, r[3].uw[0]) = f[3];
        word(call, r[3].uw[0] + 0x4) = f[2];
        word(call, r[3].uw[0] + 0x8) = f[1];
        word(call, r[3].uw[0] + 0xc) = f[0];
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x48));
        word(call, call.sp() + 0x88) = r[3].uw[0];
        r[3].ud[0] = sx(word(call, r[2].uw[0] + 0x4c));
        word(call, call.sp() + 0x8c) = r[3].uw[0];
        r[3].ud[0] = sx(call.sp() + 0x40);
        if (r[3].ud[0] != 0)
        {
            r[4].ud[0] = byte(call, r[5].uw[0] + 0x4);
            r[2].ud[0] = 0 & 0x1;
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            r[2].ud[0] = sx(0xfffffffb);
            r[2].ud[0] = r[4].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, r[5].uw[0] + 0x4) = static_cast<uint8_t>(r[2].uw[0]);
            r[4].ud[0] = sx(call.sp() + 0x150);
            r[2].ud[0] = dword(call, call.gpRelative(-0x7400));
            DC_FIELD(GsTexaReg, value, call.ram, r[4].uw[0]) = r[2].ud[0];
            r[5].ud[0] = byte(call, call.sp() + 0x151);
            r[3].ud[0] = 0 + 0x80;
            r[2].ud[0] = sx(0xffffff7f);
            r[2].ud[0] = r[5].ud[0] & r[2].ud[0];
            r[2].ud[0] = r[2].ud[0] | r[3].ud[0];
            byte(call, call.sp() + 0x151) = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = 0x80;
            byte(call, call.sp() + 0x150) = static_cast<uint8_t>(r[2].uw[0]);
            if (call.callGuest(8, 0x12f060, 0x21d9b0)) // MGSetGsTEXA
                return;
        L21d9b0:
            r[2].ud[0] = 0x40;
            byte(call, call.sp() + 0x15e) = static_cast<uint8_t>(r[2].uw[0]);
            byte(call, call.sp() + 0x15d) = static_cast<uint8_t>(r[2].uw[0]);
            byte(call, call.sp() + 0x15c) = static_cast<uint8_t>(r[2].uw[0]);
            byte(call, call.sp() + 0x15a) = static_cast<uint8_t>(r[2].uw[0]);
            byte(call, call.sp() + 0x159) = static_cast<uint8_t>(r[2].uw[0]);
            byte(call, call.sp() + 0x158) = static_cast<uint8_t>(r[2].uw[0]);
            r[2].ud[0] = 0x80;
            r[17].ud[0] = sx(call.sp() + 0x15f);
            byte(call, r[17].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            r[16].ud[0] = sx(call.sp() + 0x15b);
            byte(call, r[16].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            word(call, call.sp() + 0xa0) = 0;
            word(call, call.sp() + 0xa4) = 0;
            r[3].ud[0] = 0x140;
            word(call, call.sp() + 0xa8) = r[3].uw[0];
            r[2].ud[0] = 1;
            word(call, call.sp() + 0xac) = r[2].uw[0];
            word(call, call.sp() + 0x90) = 0;
            word(call, call.sp() + 0x94) = 0;
            word(call, call.sp() + 0x98) = r[3].uw[0];
            word(call, call.sp() + 0x9c) = r[2].uw[0];
            dword(call, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0x90);
            r[7].ud[0] = sx(call.sp() + 0xa0);
            r[8].ud[0] = sx(call.sp() + 0x158);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x15c);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x21da34)) // set2DSprite
                return;
        L21da34:
            word(call, call.sp() + 0xc0) = 0;
            word(call, call.sp() + 0xc4) = 0;
            r[4].ud[0] = 0x140;
            word(call, call.sp() + 0xc8) = r[4].uw[0];
            r[2].ud[0] = 0x3d;
            word(call, call.sp() + 0xcc) = r[2].uw[0];
            word(call, call.sp() + 0xb0) = 0;
            r[3].ud[0] = 1;
            word(call, call.sp() + 0xb4) = r[3].uw[0];
            word(call, call.sp() + 0xb8) = r[4].uw[0];
            r[2].ud[0] = 0x3c;
            word(call, call.sp() + 0xbc) = r[2].uw[0];
            dword(call, call.sp()) = r[3].ud[0];
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0xb0);
            r[7].ud[0] = sx(call.sp() + 0xc0);
            r[8].ud[0] = sx(call.sp() + 0x158);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x15c);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x21da90)) // set2DSprite
                return;
        L21da90:
            r[2].ud[0] = 0x80;
            byte(call, r[16].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            byte(call, r[17].uw[0]) = static_cast<uint8_t>(0);
            word(call, call.sp() + 0xe0) = 0;
            r[2].ud[0] = 0x3c;
            word(call, call.sp() + 0xe4) = r[2].uw[0];
            r[3].ud[0] = 0x140;
            word(call, call.sp() + 0xe8) = r[3].uw[0];
            word(call, call.sp() + 0xec) = r[2].uw[0];
            word(call, call.sp() + 0xd0) = 0;
            r[2].ud[0] = 0x3d;
            word(call, call.sp() + 0xd4) = r[2].uw[0];
            word(call, call.sp() + 0xd8) = r[3].uw[0];
            r[2].ud[0] = 0x3b;
            word(call, call.sp() + 0xdc) = r[2].uw[0];
            r[2].ud[0] = 1;
            dword(call, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0xd0);
            r[7].ud[0] = sx(call.sp() + 0xe0);
            r[8].ud[0] = sx(call.sp() + 0x158);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x15c);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x21dafc)) // set2DSprite
                return;
        L21dafc:
            byte(call, r[16].uw[0]) = static_cast<uint8_t>(0);
            r[2].ud[0] = 0x80;
            byte(call, r[17].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            word(call, call.sp() + 0x100) = 0;
            r[2].ud[0] = 0x114;
            word(call, call.sp() + 0x104) = r[2].uw[0];
            r[3].ud[0] = 0x140;
            word(call, call.sp() + 0x108) = r[3].uw[0];
            r[2].ud[0] = 0x5a;
            word(call, call.sp() + 0x10c) = r[2].uw[0];
            word(call, call.sp() + 0xf0) = 0;
            r[2].ud[0] = 0x115;
            word(call, call.sp() + 0xf4) = r[2].uw[0];
            word(call, call.sp() + 0xf8) = r[3].uw[0];
            r[2].ud[0] = 0x59;
            word(call, call.sp() + 0xfc) = r[2].uw[0];
            r[2].ud[0] = 1;
            dword(call, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0xf0);
            r[7].ud[0] = sx(call.sp() + 0x100);
            r[8].ud[0] = sx(call.sp() + 0x158);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x15c);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x21db6c)) // set2DSprite
                return;
        L21db6c:
            r[2].ud[0] = 0x80;
            byte(call, r[17].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            byte(call, r[16].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            word(call, call.sp() + 0x120) = 0;
            r[4].ud[0] = 0x16e;
            word(call, call.sp() + 0x124) = r[4].uw[0];
            r[3].ud[0] = 0x140;
            word(call, call.sp() + 0x128) = r[3].uw[0];
            r[2].ud[0] = 1;
            word(call, call.sp() + 0x12c) = r[2].uw[0];
            word(call, call.sp() + 0x110) = 0;
            word(call, call.sp() + 0x114) = r[4].uw[0];
            word(call, call.sp() + 0x118) = r[3].uw[0];
            word(call, call.sp() + 0x11c) = r[2].uw[0];
            dword(call, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0x110);
            r[7].ud[0] = sx(call.sp() + 0x120);
            r[8].ud[0] = sx(call.sp() + 0x158);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x15c);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x21dbd0)) // set2DSprite
                return;
        L21dbd0:
            word(call, call.sp() + 0x140) = 0;
            r[2].ud[0] = 0x16e;
            word(call, call.sp() + 0x144) = r[2].uw[0];
            r[3].ud[0] = 0x140;
            word(call, call.sp() + 0x148) = r[3].uw[0];
            r[2].ud[0] = 0x52;
            word(call, call.sp() + 0x14c) = r[2].uw[0];
            word(call, call.sp() + 0x130) = 0;
            r[2].ud[0] = 0x16f;
            word(call, call.sp() + 0x134) = r[2].uw[0];
            word(call, call.sp() + 0x138) = r[3].uw[0];
            r[2].ud[0] = 0x51;
            word(call, call.sp() + 0x13c) = r[2].uw[0];
            r[2].ud[0] = 1;
            dword(call, call.sp()) = r[2].ud[0];
            r[4].ud[0] = 0;
            r[5].ud[0] = sx(call.sp() + 0x40);
            r[6].ud[0] = sx(call.sp() + 0x130);
            r[7].ud[0] = sx(call.sp() + 0x140);
            r[8].ud[0] = sx(call.sp() + 0x158);
            r[9] = r[8];
            r[10].ud[0] = sx(call.sp() + 0x15c);
            r[11] = r[10];
            if (call.callGuest(8, 0x15c980, 0x21dc34)) // set2DSprite
                return;
        L21dc34:
            r[4] = {};
            if (call.callGuest(8, 0x12f060, 0x21dc40)) // MGSetGsTEXA
                return;
        }
    L21dc40:
        goto out;
    out:
        call.close(0x160, saves);
    }
    DC_RESUMES(0x21d890, 0x21d8bc, 0x21d8e8, 0x21d9b0, 0x21da34, 0x21da90, 0x21dafc, 0x21db6c, 0x21dbd0, 0x21dc34,
               0x21dc40);
}
