// The event and fishing item list's set-up (InitEventItemSelect, the town's "give an item" menu): the pad's repeat and
// menu mode, the cursor ("stayframe"), the list's place by the language, the bag's goods counted (those from 132), up
// to 13 wanted item numbers copied (printed, "itemno = %d"; a negative one ends them), whether a given item vanishes
// (printed), the menu's texture block reloaded and eventmnu2.pak read, then the cursor, the list's scroll and its rows'
// places. DrawEventAndFishMenuBoard draws the list's board (by kind: its sides, top and bottom, the scroll bar's slot)
// and the scroll bar easing a quarter of the way to the chosen row each frame. EventItemSelectDraw draws the list (its
// board, the goods, the cursor), EventItemSelectKey loads its textures and messages and takes its keys (the cursor,
// sorting, giving a wanted item, backing out), EventItemSelectLoop runs a frame of it and EventItemSelectExit closes
// it. The list's state left guest RAM for the native world (world.h: eventItemScroll, eventItemX..., eventItemBoard,
// eventItemPack, eventItemBlock, eventItemLoaded).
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
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }

        constexpr uint32_t kFtoi = 0x1110b0, kBoardVer = 0x224910;
    }

    // void InitEventItemSelect(int block, int *wanted, ITEM_PACK *pack, int x, int y, int vanish, int kind).
    DC_ROUTINE(0x223c60, "InitEventItemSelect__FiPiP9ITEM_PACKiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto textures = [&] {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(0x1c75870);
        };
        const auto print = [&](uint32_t format, uint32_t ret) {
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = sx(format);
            return call.callGuest(8, 0x104698, ret); // printf
        };
        switch (call.from)
        {
        case 0x223cc0: goto repeatSet;
        case 0x223cd4: goto menuMode;
        case 0x223cf0: goto cursor;
        case 0x223d08: goto language;
        case 0x223d84: goto count;
        case 0x223dd4: goto wanted;
        case 0x223e14: goto printed;
        case 0x223e84: goto vanish;
        case 0x223e9c: goto vanish;
        case 0x223ed0: goto deleted;
        case 0x223ee0: goto reset;
        case 0x223ef8: goto loaded;
        case 0x223f00: goto reading;
        case 0x223f10: goto aligned;
        case 0x223f24: goto menuRead;
        case 0x223f2c: goto readDone;
        case 0x223f78: goto cursorY;
        case 0x223fc8: goto scrolled;
        default: break;
        }
        call.open(0xb0, saves);
        local(0) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[16] = r[9];
        r[22] = r[10];
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(0x1cbc540);
        r[5].ud[0] = 0xf000;
        r[6].ud[0] = 0x1e;
        r[7].ud[0] = 5;
        if (call.callGuest(8, 0x12b560, 0x223cc0)) // CGamePad::SetAutoRepeat
            return;
    repeatSet:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(0x1cbc540);
        r[5].ud[0] = 0x78;
        if (call.callGuest(8, 0x12b920, 0x223cd4)) // CGamePad::MenuModeOn
            return;
    menuMode:
        textures();
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29e9f0);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x223cf0)) // CTextureManager::GetTexture "stayframe"
            return;
    cursor:
        world().stayTexture = r[2].uw[0];
        r[1].ud[0] = 0x1db0000;
        eventItemSelect(call.ram).kind = static_cast<uint16_t>(r[22].uw[0]);
        w.eventItemBlock = r[21].uw[0];
        if (call.callGuest(8, 0x22ba00, 0x223d08)) // GetMenuLangFlag
            return;
    language:
        r[1].ud[0] = 0x1db0000;
        eventItemSelect(call.ram).language = static_cast<uint16_t>(r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0xa8);
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, call.gpRelative(-0x767c))));
        r[2].ud[0] = byte(call, call.gpRelative(-0x767a));
        word(call, r[4].uw[0]) = gpWord(call, -0x7680);
        half(call, r[4].uw[0] + 4) = static_cast<uint16_t>(r[3].uw[0]);
        byte(call, r[4].uw[0] + 6) = static_cast<uint8_t>(r[2].uw[0]);
        w.eventItemX = bozo::ps2f::fromInt(r[18].uw[0]);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(eventItemSelect(call.ram).language));
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(InitEventItemSelectFrame, langYs, call.ram, (r[2].uw[0] + call.sp()) + 0xa8)));
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[0] = bozo::fadd(call.ctx, bozo::ps2f::fromInt(r[17].uw[0]), f[1]);
        w.eventItemY = f[0];
        w.eventItemPack = r[19].uw[0];
        r[1].ud[0] = 0x1db0000;
        eventItemSelect(call.ram).usable = 0;
        r[3] = {};
        goto countTest;
        for (;;)
        {
        count:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, items, call.ram, ((r[3].uw[0] << 1) + r[19].uw[0]) + 0xe))));
            r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(eventItemSelect(call.ram).usable));
                r[2].ud[0] = sx(r[2].uw[0] + 1);
                r[1].ud[0] = 0x1db0000;
                eventItemSelect(call.ram).usable = static_cast<uint16_t>(r[2].uw[0]);
            }
            r[3].ud[0] = sx(r[3].uw[0] + 1);
        countTest:
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[19].uw[0]))));
            r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x223d84))
                return;
        }
        r[1].ud[0] = 0x1db0000;
        eventItemSelect(call.ram).wantedCount = 0;
        goto wantedTest;
    wanted:
        r[4].ud[0] = sx(r[3].uw[0] << 2);
        r[2].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(kEventItemSelect + 0xc + r[4].uw[0]);
        DC_ELEMENT(EventItemSelect, wanted, call.ram, r[2].uw[0]) = word(call, r[20].uw[0] + r[4].uw[0]);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<uint64_t>(static_cast<int8_t>(eventItemSelect(call.ram).wantedCount))) << 2);
        r[3].ud[0] = sx(r[20].uw[0] + r[2].uw[0]);
        r[5].ud[0] = sx(word(call, r[3].uw[0]));
        if (print(0x29ed38, 0x223e14)) // "itemno = %d\n"
            return;
    printed:
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(eventItemSelect(call.ram).wantedCount));
        r[2].ud[0] = sx(word(call, r[20].uw[0] + (r[3].uw[0] << 2)));
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = sx(r[3].uw[0] + 1);
            r[1].ud[0] = 0x1db0000;
            eventItemSelect(call.ram).wantedCount = static_cast<uint8_t>(r[2].uw[0]);
        wantedTest:
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(eventItemSelect(call.ram).wantedCount));
            r[2].ud[0] = sd(r[3].ud[0]) < 13 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x223dd4))
                    return;
                goto wanted;
            }
        }
        r[1].ud[0] = 0x1db0000;
        eventItemSelect(call.ram).choice = 0xffffffff;
        r[1].ud[0] = 0x1db0000;
        eventItemSelect(call.ram).vanish = r[16].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(eventItemSelect(call.ram).vanish);
        if (r[2].ud[0] != 0)
        {
            if (print(0x29ed50, 0x223e84)) // "vanish after use !\n"
                return;
        }
        else if (print(0x29ed70, 0x223e9c)) // "exist after use \n"
            return;
    vanish:
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x2940f0);
        r[4].ud[0] = sx(call.sp() + 0x90);
        lq(call.ram, r[2].uw[0], &r[3]);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0] + 0x10};
        sq(call.ram, r[4].uw[0], &r[3]);
        *Ptr<uint64_t>{call.ram, r[4].uw[0] + 0x10} = r[2].ud[0];
        r[5].ud[0] = sx(w.eventItemBlock);
        local(0x94) = r[5].uw[0];
        textures();
        if (call.callGuest(8, 0x133700, 0x223ed0)) // CTextureManager::DeleteTextureBlock
            return;
    deleted:
        textures();
        if (call.callGuest(8, 0x133a60, 0x223ee0))
            return;
    reset:
        textures();
        r[5].ud[0] = sx(0xffffffff);
        r[6].ud[0] = sx(call.sp() + 0x90);
        if (call.callGuest(8, 0x1340c0, 0x223ef8)) // CTextureManager::LoadTextureBlockEX
            return;
    loaded:
        if (call.callGuest(8, 0x13ecc0, 0x223f00)) // StartReadBG
            return;
    reading:
        r[2].ud[0] = sx(world().readBuffer);
        r[4] = r[2];
        if (call.callGuest(8, 0x22bc00, 0x223f10)) // MenuCalcBufAlignment
            return;
    aligned:
        r[3].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29ed88);
        r[5] = r[2];
        if (call.callGuest(8, 0x22bab0, 0x223f24)) // LoadFileBGMenuData "eventmnu2.pak"
            return;
    menuRead:
        if (call.callGuest(8, 0x13ece0, 0x223f2c))
            return;
    readDone:
        r[1].ud[0] = 0x1db0000;
        eventItemSelect(call.ram).cursor = 0;
        r[1].ud[0] = 0x1db0000;
        eventItemSelect(call.ram).topRow = 0;
        r[1].ud[0] = 0x1db0000;
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(eventItemSelect(call.ram).topRow));
        f[1] = bozo::ps2f::fromInt(r[16].uw[0] * 40);
        r[2].ud[0] = 0x42600000;
        f[0] = 0x42600000; // 56.0f
        f[20] = w.eventItemY;
        f[0] = bozo::fadd(call.ctx, f[0], f[20]);
        f[12] = bozo::fsub(call.ctx, f[0], f[1]);
        if (call.callGuest(8, kFtoi, 0x223f78))
            return;
    cursorY:
        w.eventItemRows = r[2].uw[0];
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, w.eventItemPack))));
        r[2].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[17].ud[0] = call.ctx->lo;
        if (sd(r[17].ud[0]) <= 0)
            r[17].ud[0] = 1;
        r[2].ud[0] = 0x42880000;
        f[1] = 0x42880000; // 68.0f
        f[0] = bozo::ps2f::fromInt(r[16].uw[0]);
        f[12] = bozo::fmul(call.ctx, f[1], f[0]);
        if (call.callGuest(8, kFtoi, 0x223fc8))
            return;
    scrolled:
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[17].uw[0]);
        r[3].ud[0] = call.ctx->lo;
        f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
        r[3].ud[0] = 0x42700000;
        f[0] = 0x42700000; // 60.0f
        f[3] = bozo::fadd(call.ctx, f[0], f[20]);
        f[0] = bozo::fadd(call.ctx, f[3], f[1]);
        w.eventItemScroll = f[0];
        r[1].ud[0] = 0x1db0000;
        r[6].ud[0] = sx(eventItemSelect(call.ram).cursor);
        r[3].ud[0] = sx(r[6].uw[0] + 5);
        r[5].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[5].uw[0]);
        r[4].ud[0] = sx(static_cast<uint32_t>(call.ctx->hi) * 7);
        f[2] = bozo::ps2f::fromInt(r[4].uw[0] * 6);
        r[3].ud[0] = 0x40c00000;
        f[1] = 0x40c00000; // 6.0f
        f[0] = bozo::fadd(call.ctx, bozo::fadd(call.ctx, f[1], w.eventItemX), f[2]);
        w.eventItemCursorX = f[0];
        r[3].ud[0] = sx(r[6].uw[0] - (r[16].uw[0] * 5));
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[5].uw[0]);
        r[4].ud[0] = call.ctx->lo;
        f[0] = bozo::fadd(call.ctx, f[3], bozo::ps2f::fromInt(r[4].uw[0] * 40));
        w.eventItemCursorY = f[0];
        r[3].ud[0] = 2;
        r[1].ud[0] = 0x1db0000;
        eventItemSelect(call.ram).fade = 2;
        w.eventItemLoaded = 0;
        f[20] = local(0);
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x223c60, 0x223cc0, 0x223cd4, 0x223cf0, 0x223d08, 0x223d84, 0x223dd4, 0x223e14, 0x223e84, 0x223e9c,
               0x223ed0, 0x223ee0, 0x223ef8, 0x223f00, 0x223f10, 0x223f24, 0x223f2c, 0x223f78, 0x223fc8);

    // void DrawEventAndFishMenuBoard(CTexture *tex, int x, int y, int alpha, int kind): s0 the board's top (by
    // kind), s1 its sides' width (by kind, then + 6), s2 the alpha, s3 y, s4 x, s5 the texture, s6 the kind.
    DC_ROUTINE(0x224a60, "DrawEventAndFishMenuBoard__FP8CTextureiiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                    {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto rect = [&](uint32_t off, uint32_t x, uint32_t width) {
            local(off) = x;
            local(off + 4) = r[19].uw[0];
            local(off + 8) = width;
            local(off + 0xc) = r[16].uw[0];
        };
        // DrawEventAndFishMenuBoard_Ver(tex, sp + to, u, width, kind, alpha).
        const auto side = [&](uint32_t to, uint32_t u, uint32_t width, uint32_t ret) {
            r[4] = r[21];
            r[5].ud[0] = sx(call.sp() + to);
            r[6].ud[0] = u;
            r[7].ud[0] = width;
            r[8] = r[22];
            r[9] = r[18];
            return call.callGuest(8, kBoardVer, ret);
        };
        switch (call.from)
        {
        case 0x224ae4: goto middle;
        case 0x224b38: goto left;
        case 0x224b58: goto leftDrawn;
        case 0x224ba4: goto right;
        case 0x224bc4: goto rightDrawn;
        case 0x224c7c: goto target;
        case 0x224cb4: goto barX;
        case 0x224ce0: goto barY;
        case 0x224cf8: goto barHeight;
        case 0x224d14: goto out;
        default: break;
        }
        call.open(0x100, saves);
        local(4) = f[21];
        local(0) = f[20];
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[22] = r[8];
        r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.gpRelative(-0x7678) + r[8].uw[0])));
        r[17].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, call.gpRelative(-0x7670) + r[8].uw[0])));
        r[2].ud[0] = sx(r[20].uw[0] + 0x1c);
        r[7].ud[0] = 0xd2;
        rect(0x90, r[2].uw[0], 0xd2);
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = 0x1c;
        r[9] = r[18];
        if (call.callGuest(8, kBoardVer, 0x224ae4)) // DrawEventAndFishMenuBoard_Ver
            return;
    middle:
        r[17].ud[0] = sx(r[17].uw[0] + 6);
        r[2].ud[0] = sx(r[20].uw[0] + 0x1c - r[17].uw[0]);
        rect(0xa0, r[2].uw[0], r[17].uw[0]);
        r[2].ud[0] = sx(r[20].uw[0] + 8 - r[17].uw[0]);
        r[6].ud[0] = 0x14;
        rect(0xb0, r[2].uw[0], 0x14);
        if (side(0xa0, 0x14, 6, 0x224b38))
            return;
    left:
        if (side(0xb0, 0, 0x14, 0x224b58))
            return;
    leftDrawn:
        r[2].ud[0] = sx(r[20].uw[0] + 0xee);
        rect(0xc0, r[2].uw[0], r[17].uw[0]);
        r[2].ud[0] = sx(r[2].uw[0] + r[17].uw[0]);
        rect(0xd0, r[2].uw[0], 0x20);
        r[2].ud[0] = 0x20;
        if (side(0xc0, 0xec, 6, 0x224ba4))
            return;
    right:
        if (side(0xd0, 0xf4, 0x20, 0x224bc4))
            return;
    rightDrawn:
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, w.eventItemPack))));
        r[2].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[3].ud[0] = call.ctx->lo;
        if (sd(r[3].ud[0]) <= 0)
            r[3].ud[0] = 1;
        r[2].ud[0] = 0x43080000;
        f[1] = 0x43080000; // 136.0f
        f[20] = bozo::fdiv(call.ctx, f[1], bozo::ps2f::fromInt(r[3].uw[0]));
        r[2].ud[0] = 0x42880000;
        f[0] = 0x42880000; // 68.0f
        {
            const bool lt = bozo::ps2f::lt(f[0], f[20]);
            call.leaveCondition(lt);
            if (lt)
                f[20] = f[0];
        }
        r[16].ud[0] = sx((r[20].uw[0] + 0xf6) + r[17].uw[0]);
        r[2].ud[0] = 0x42880000;
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(eventItemSelect(call.ram).topRow));
        f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x42880000u, bozo::ps2f::fromInt(r[2].uw[0])), bozo::ps2f::fromInt(r[3].uw[0]));
        r[2].ud[0] = sx(r[19].uw[0] + 0x3c);
        f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (call.callGuest(8, kFtoi, 0x224c7c))
            return;
    target:
        f[2] = w.eventItemScroll;
        f[1] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[2].uw[0]), f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = 0x40800000; // 4.0f
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[21] = bozo::fadd(call.ctx, f[2], f[0]);
        w.eventItemScroll = f[21];
        f[12] = f[21];
        if (call.callGuest(8, kFtoi, 0x224cb4))
            return;
    barX:
        local(0xf0) = 0;
        local(0xf4) = 0xe4;
        local(0xf8) = 8;
        r[2].ud[0] = 0xc;
        local(0xfc) = 0xc;
        local(0xe0) = r[16].uw[0];
        f[12] = f[21];
        if (call.callGuest(8, kFtoi, 0x224ce0))
            return;
    barY:
        local(0xe4) = r[2].uw[0];
        r[2].ud[0] = 8;
        local(0xe8) = 8;
        f[12] = f[20];
        if (call.callGuest(8, kFtoi, 0x224cf8))
            return;
    barHeight:
        local(0xec) = r[2].uw[0];
        r[4] = r[21];
        r[5].ud[0] = sx(call.sp() + 0xe0);
        r[6].ud[0] = sx(call.sp() + 0xf0);
        r[7] = r[18];
        if (call.callGuest(8, 0x22cf20, 0x224d14)) // DrawMenu2DSprite
            return;
    out:
        f[21] = local(4);
        f[20] = local(0);
        call.close(0x100, saves);
    }
    DC_RESUMES(0x224a60, 0x224ae4, 0x224b38, 0x224b58, 0x224ba4, 0x224bc4, 0x224c7c, 0x224cb4, 0x224ce0, 0x224cf8,
               0x224d14);

    // void EventItemSelectDraw(): the event and fishing item list, while shown (gp - 0x68B0): its alpha (128, or
    // by the work's frame count x 8 while it fades in (mode 2, back to mode 0 at 128) or out (mode 3)), the list's
    // place, the rows' scroll easing a quarter of the way to the chosen row's (snapping when within 4), the boards
    // (one per 5 goods, DrawEventItemBoard), the goods from item 132 on (memset of a 100-entry list) and their icons,
    // 5 to a board, the board's frame (DrawEventAndFishMenuBoard), the cursor's frame (DrawMenuWaku) at the chosen
    // row, the cursor easing a quarter of the way to it (DrawMenuObjectVibe, its pulse to 0x405F7E00), the item's
    // message (by the language's offset, 0x294140) and, once faded in, the help window; the frame count on, then
    // setbilinear(1). The list's place, its rows' scroll and the cursor's place left guest RAM (world.h:
    // eventItemX, eventItemY, eventItemRows, eventItemCursorX, eventItemCursorY).
    DC_ROUTINE(0x224d50, "EventItemSelectDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
            {17, 0x20}, {16, 0x10}};
        constexpr uint32_t kDrawMenuClsMes = 0x22cea0;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto ftoi = [&](uint32_t ret) { return call.callGuest(8, kFtoi, ret); }; // fptosi
        const auto toFloat = [&](uint32_t v) { return bozo::ps2f::fromInt(v); };
        // The eased place: from to the place (an int, as a float) by a quarter.
        const auto ease = [&](uint32_t &at, uint32_t to) {
            f[0] = toFloat(to);
            f[1] = at;
            f[0] = bozo::fadd(call.ctx, f[1], bozo::fdiv(call.ctx, bozo::fsub(call.ctx, f[0], f[1]), f[2]));
            at = f[0];
        };
        switch (call.from)
        {
        case 0x224e20: goto x;
        case 0x224e2c: goto y;
        case 0x224e70: goto top;
        case 0x224e8c: goto bottom;
        case 0x224eac: goto left;
        case 0x224ecc: goto boardX;
        case 0x224efc: goto rowsTo;
        case 0x224f24: goto eased;
        case 0x224f44: goto board;
        case 0x224f64: goto boardDrawn;
        case 0x224fac: goto cleared;
        case 0x224fbc: goto good;
        case 0x22500c: goto icon;
        case 0x225048: goto iconDrawn;
        case 0x22507c: goto nextBoard;
        case 0x2250a0: goto frameX;
        case 0x2250b0: goto frameY;
        case 0x2250d0: goto framed;
        case 0x22512c: goto cursorX;
        case 0x225190: goto cursorY;
        case 0x2251d0: goto waku;
        case 0x225228: goto vibeX;
        case 0x225238: goto vibeY;
        case 0x225250: goto vibed;
        case 0x2252e0: goto mesX;
        case 0x225314: goto mesY;
        case 0x22532c: goto mesDrawn;
        case 0x225360: goto made;
        case 0x22536c: goto faded;
        case 0x225390: goto helpDrawn;
        case 0x2253d0: goto out;
        default: break;
        }
        call.open(0x1a0, saves);
        local(0xc) = f[23];
        local(8) = f[22];
        local(4) = f[21];
        local(0) = f[20];
        r[3].ud[0] = sx(w.eventItemLoaded);
        if (r[3].ud[0] == 0)
            goto out;
        r[16].ud[0] = 0x80;
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(eventItemSelect(call.ram).fade));
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(eventItemSelect(call.ram).fadeFrames << 3);
            r[16].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
            if (sd(r[16].ud[0]) < 0)
                r[16] = {};
        }
        else
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = sx(eventItemSelect(call.ram).fadeFrames);
                r[16].ud[0] = sx(r[2].uw[0] << 3);
                r[1].ud[0] = sd(r[16].ud[0]) < 129 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[16].ud[0] = 0x80;
                    r[1].ud[0] = 0x1db0000;
                    eventItemSelect(call.ram).fade = 0;
                }
            }
        }
        f[12] = w.eventItemX;
        f[20] = f[12];
        f[21] = w.eventItemY;
        if (ftoi(0x224e20))
            return;
    x:
        f[12] = f[21];
        if (ftoi(0x224e2c))
            return;
    y:
        r[18] = r[2];
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(eventItemSelect(call.ram).kind));
        r[22].ud[0] = sx(r[2].ud[0] != 0 ? w.eventItemFishBoard : w.eventItemBoard); // the board's texture
        r[2].ud[0] = 0x42600000;
        f[0] = 0x42600000; // 56.0f
        f[23] = bozo::fadd(call.ctx, f[0], f[21]);
        f[12] = f[23];
        if (ftoi(0x224e70))
            return;
    top:
        r[30] = r[2];
        r[2].ud[0] = 0x43080000;
        f[0] = 0x43080000; // 136.0f
        f[12] = bozo::fadd(call.ctx, f[0], f[21]);
        if (ftoi(0x224e8c))
            return;
    bottom:
        r[19] = r[2];
        r[2].ud[0] = 0x42000000;
        f[0] = 0x42000000; // 32.0f
        f[22] = bozo::fadd(call.ctx, f[0], f[20]);
        f[12] = f[22];
        if (ftoi(0x224eac))
            return;
    left:
        r[17] = r[2];
        r[23] = {};
        r[2].ud[0] = 0x41e00000;
        f[0] = 0x41e00000; // 28.0f
        f[12] = bozo::fadd(call.ctx, f[0], f[20]);
        if (ftoi(0x224ecc))
            return;
    boardX:
        local(0xbc) = r[2].uw[0];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(eventItemSelect(call.ram).topRow));
        r[2].ud[0] = sx(r[3].uw[0] * 40);
        f[0] = toFloat(r[2].uw[0]);
        f[12] = bozo::fsub(call.ctx, f[23], f[0]);
        if (ftoi(0x224efc))
            return;
    rowsTo:
        r[20] = r[2];
        r[3].ud[0] = sx(w.eventItemRows);
        r[2].ud[0] = sx(r[3].uw[0] + static_cast<uint32_t>(static_cast<int32_t>(r[20].uw[0] - r[3].uw[0]) >> 2));
        w.eventItemRows = r[2].uw[0];
        r[4].ud[0] = sx(r[2].uw[0] - r[20].uw[0]);
        if (call.callGuest(8, 0x1001c8, 0x224f24)) // abs
            return;
    eased:
        r[1].ud[0] = sd(r[2].ud[0]) < 4 ? 1 : 0;
        if (r[1].ud[0] != 0)
            w.eventItemRows = r[20].uw[0];
        r[20].ud[0] = sx(w.eventItemRows);
        r[21] = {};
        goto boardsTest;
        for (;;)
        {
        board:
            r[4].ud[0] = sx(local(0xbc));
            r[5] = r[20];
            r[6] = r[30];
            r[7] = r[19];
            r[8] = r[16];
            r[9] = r[22];
            if (call.callGuest(8, 0x225420, 0x224f64)) // DrawEventItemBoard
                return;
        boardDrawn:
            r[20].ud[0] = sx(r[20].uw[0] + 0x28);
            r[21].ud[0] = sx(r[21].uw[0] + 1);
        boardsTest:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, w.eventItemPack))));
            r[2].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = call.ctx->lo;
            r[2].ud[0] = sd(r[21].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x224f44))
                return;
        }
        r[4].ud[0] = sx(call.sp() + 0xc0);
        r[5] = {};
        r[6].ud[0] = 0xc8;
        if (call.callGuest(8, 0x103568, 0x224fac)) // memset
            return;
    cleared:
        r[21] = {};
        r[6] = {};
        goto goodsTest;
        for (;;)
        {
        good:
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(ItemPack, items, call.ram, ((r[6].uw[0] << 1) + r[3].uw[0]) + 0xe)));
            r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx((r[21].uw[0] << 1) + call.sp());
                DC_ELEMENT(EventItemSelectDrawFrame, goods, call.ram, r[2].uw[0] + 0xc0) = static_cast<uint16_t>(r[3].uw[0]);
                r[21].ud[0] = sx(r[21].uw[0] + 1);
            }
            r[6].ud[0] = sx(r[6].uw[0] + 1);
        goodsTest:
            r[3].ud[0] = sx(w.eventItemPack);
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[3].uw[0]))));
            r[2].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x224fbc))
                return;
        }
        r[20].ud[0] = sx(w.eventItemRows);
        r[21] = {};
        goto iconsTest;
    icon:
        r[2].ud[0] = sd(r[19].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[18].ud[0] = sx(r[20].uw[0] + 4);
            r[2].ud[0] = sx((r[21].uw[0] << 1) + call.sp());
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(EventItemSelectDrawFrame, goods, call.ram, r[2].uw[0] + 0xc0)));
            r[5] = r[17];
            r[6] = r[18];
            r[7] = r[30];
            r[8] = r[19];
            r[9] = r[16];
            r[10] = {};
            if (call.callGuest(8, 0x22d5a0, 0x225048)) // DrawIconParts
                return;
        iconDrawn:
            r[17].ud[0] = sx(r[17].uw[0] + 0x2a);
            r[23].ud[0] = sx(r[23].uw[0] + 1);
            r[2].ud[0] = 5;
            bozo::div(call.ctx->hi, call.ctx->lo, r[21].uw[0], r[2].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[2].ud[0] = 4;
            if (r[3].ud[0] == r[2].ud[0])
            {
                f[12] = f[22];
                if (ftoi(0x22507c))
                    return;
            nextBoard:
                r[17] = r[2];
                r[20].ud[0] = sx(r[20].uw[0] + 0x28);
            }
            r[21].ud[0] = sx(r[21].uw[0] + 1);
        iconsTest:
            r[2].ud[0] = sd(r[21].ud[0]) < 100 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x22500c))
                    return;
                goto icon;
            }
        }
        f[12] = f[20];
        if (ftoi(0x2250a0))
            return;
    frameX:
        r[17] = r[2];
        f[12] = f[21];
        if (ftoi(0x2250b0))
            return;
    frameY:
        r[1].ud[0] = 0x1db0000;
        r[8].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(eventItemSelect(call.ram).language));
        r[4] = r[22];
        r[5] = r[17];
        r[6] = r[2];
        r[7] = r[16];
        if (call.callGuest(8, 0x224a60, 0x2250d0)) // DrawEventAndFishMenuBoard
            return;
    framed:
        r[1].ud[0] = 0x1db0000;
        r[18].ud[0] = sx(eventItemSelect(call.ram).cursor);
        r[3].ud[0] = sx(r[18].uw[0] + 5);
        r[2].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[3].ud[0] = sx(static_cast<uint32_t>(call.ctx->hi) * 7);
        f[1] = toFloat(r[3].uw[0] * 6);
        r[2].ud[0] = 0x40c00000;
        f[0] = 0x40c00000; // 6.0f
        f[0] = bozo::fadd(call.ctx, f[0], f[20]);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (ftoi(0x22512c))
            return;
    cursorX:
        r[17] = r[2];
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(eventItemSelect(call.ram).topRow));
        r[3].ud[0] = sx(r[18].uw[0] - (r[3].uw[0] * 5));
        r[2].ud[0] = 5;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[3].ud[0] = call.ctx->lo;
        f[1] = toFloat(r[3].uw[0] * 40);
        r[2].ud[0] = 0x42700000;
        f[0] = 0x42700000; // 60.0f
        f[0] = bozo::fadd(call.ctx, f[0], f[21]);
        f[12] = bozo::fadd(call.ctx, f[0], f[1]);
        if (ftoi(0x225190))
            return;
    cursorY:
        r[18] = r[2];
        f[12] = toFloat(r[17].uw[0] + 0x10);
        r[2].ud[0] = sx(r[18].uw[0] - 9);
        f[0] = r[2].uw[0];
        f[13] = toFloat(f[0]);
        r[4].ud[0] = 0x24;
        r[5] = r[4];
        r[6] = {};
        r[7].ud[0] = sx(world().stayTexture);
        r[8] = r[16];
        if (call.callGuest(8, 0x217b00, 0x2251d0)) // DrawMenuWaku
            return;
    waku:
        r[2].ud[0] = 0x40800000;
        f[2] = 0x40800000; // 4.0f
        ease(w.eventItemCursorX, r[17].uw[0]);
        ease(w.eventItemCursorY, r[18].uw[0]);
        f[12] = w.eventItemCursorX;
        if (ftoi(0x225228))
            return;
    vibeX:
        r[17] = r[2];
        f[12] = w.eventItemCursorY;
        if (ftoi(0x225238))
            return;
    vibeY:
        r[4] = r[17];
        r[5] = r[2];
        r[6].ud[0] = 1;
        r[7].ud[0] = 0x40;
        if (call.callGuest(8, 0x216f40, 0x225250)) // DrawMenuObjectVibe
            return;
    vibed:
        world().cursorVibeCnt = world().cursorVibeCnt + 1;
        r[3].ud[0] = sx(world().cursorVibeCnt);
        r[2].ud[0] = 0x405f7e00;
        r[2].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
            world().cursorVibeCnt = 0;
        r[1].ud[0] = 0x1da0000;
        commonMenuMes2(call.ram).alpha = r[16].uw[0];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x294140); // the message's offsets by the language, (x, y) bytes
        r[6].ud[0] = sx(call.sp() + 0x190);
        r[3].ud[0] = *Ptr<uint64_t>{call.ram, r[2].uw[0]};
        f[0] = word(call, r[2].uw[0] + 8);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[2].uw[0] + 0xc)));
        *Ptr<uint64_t>{call.ram, r[6].uw[0]} = r[3].ud[0];
        word(call, r[6].uw[0] + 8) = f[0];
        half(call, r[6].uw[0] + 0xc) = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(eventItemSelect(call.ram).language));
        r[17].ud[0] = sx(r[2].uw[0] << 1);
        r[2].ud[0] = 0x41a00000;
        f[0] = 0x41a00000; // 20.0f
        f[1] = bozo::fadd(call.ctx, f[0], f[20]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(EventItemSelectDrawFrame, mesOffsets, call.ram, (r[17].uw[0] + call.sp()) + 0x190)));
        f[0] = toFloat(r[2].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (ftoi(0x2252e0))
            return;
    mesX:
        r[16] = r[2];
        r[2].ud[0] = 0x43120000;
        f[0] = 0x43120000; // 146.0f
        f[1] = bozo::fadd(call.ctx, f[0], f[21]);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_ELEMENT(EventItemSelectDrawFrame, mesOffsets, call.ram, (r[17].uw[0] + call.sp()) + 0x191)));
        f[0] = toFloat(r[2].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (ftoi(0x225314))
            return;
    mesY:
        r[3].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da2350);
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, kDrawMenuClsMes, 0x22532c)) // DrawMenuClsMes
            return;
    mesDrawn:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(eventItemSelect(call.ram).fade));
        r[5].ud[0] = 1;
        if (r[2].ud[0] == r[5].ud[0])
        {
            r[1].ud[0] = 0x1da0000;
            r[2].ud[0] = sx(commonMenuMes1(call.ram).mesId);
            if (r[2].ud[0] != r[5].ud[0])
            {
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(0x1da0b90);
                if (call.callGuest(8, 0x150550, 0x225360)) // ClsMes::MakeMesWin
                    return;
            }
        made:
            r[4] = {};
            if (call.callGuest(8, 0x22d280, 0x22536c)) // AllFadeForMenu
                return;
        faded:
            r[2].ud[0] = 1;
            r[1].ud[0] = 0x1da0000;
            commonMenuMes1(call.ram).fitToText = 1;
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(0x1da0b90);
            r[5].ud[0] = 0xdc;
            r[6].ud[0] = 0xa0;
            if (call.callGuest(8, kDrawMenuClsMes, 0x225390))
                return;
        }
    helpDrawn:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(eventItemSelect(call.ram).fade));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(eventItemSelect(call.ram).fadeFrames + 1);
            r[1].ud[0] = 0x1db0000;
            eventItemSelect(call.ram).fadeFrames = r[2].uw[0];
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            eventItemSelect(call.ram).fadeFrames = 0;
        }
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x15bc10, 0x2253d0)) // setbilinear
            return;
    out:
        f[23] = local(0xc);
        f[22] = local(8);
        f[21] = local(4);
        f[20] = local(0);
        call.close(0x1a0, saves);
    }
    DC_RESUMES(0x224d50, 0x224e20, 0x224e2c, 0x224e70, 0x224e8c, 0x224eac, 0x224ecc, 0x224efc, 0x224f24, 0x224f44,
               0x224f64, 0x224fac, 0x224fbc, 0x22500c, 0x225048, 0x22507c, 0x2250a0, 0x2250b0, 0x2250d0, 0x22512c,
               0x225190, 0x2251d0, 0x225228, 0x225238, 0x225250, 0x2252e0, 0x225314, 0x22532c, 0x225360, 0x22536c,
               0x225390, 0x2253d0);

    namespace
    {
        constexpr uint32_t kTextureManager = 0x1c75870, kPad = 0x1cbc540, kDown = 0x12b870, kSePlay = 0x22cef0;
        constexpr uint32_t kMesWin = 0x1da2350, kMakeMesWin = 0x150550, kGetPackFile = 0x13f720;
    }

    // void EventItemSelectExit(): the list's texture block deleted and the textures cleaned up, the pad's repeat
    // and menu mode off.
    DC_ROUTINE(0x2240e0, "EventItemSelectExit__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x2240fc: goto deleted;
        case 0x22410c: goto cleaned;
        case 0x22411c: goto repeatOff;
        case 0x22412c: goto out;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextureManager);
        r[5].ud[0] = sx(world().eventItemBlock);
        if (call.callGuest(8, 0x133700, 0x2240fc)) // CTextureManager::DeleteTextureBlock
            return;
    deleted:
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = sx(kTextureManager);
        if (call.callGuest(8, 0x133a60, 0x22410c)) // CTextureManager::CleanUpTextureList
            return;
    cleaned:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        if (call.callGuest(8, 0x12b8f0, 0x22411c)) // CGamePad::AutoRepeatOff
            return;
    repeatOff:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = sx(kPad);
        if (call.callGuest(8, 0x12b930, 0x22412c)) // CGamePad::MenuModeOff
            return;
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x2240e0, 0x2240fc, 0x22410c, 0x22411c, 0x22412c);

    // int EventItemSelectLoop(int *chosen): a frame of the list: the background read, the frame's fade (in by state
    // 3, out by 2, four steps a frame from 64 to 128), its keys (EventItemSelectKey), its board
    // (EventItemSelectDraw) without bilinear filtering; once done, its exit. Returns the keys' answer.
    DC_ROUTINE(0x224140, "EventItemSelectLoop__FPi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22415c: goto read;
        case 0x2241f0: goto filter;
        case 0x224200: goto framed;
        case 0x22420c: goto reloaded;
        case 0x224218: goto keyed;
        case 0x224224: goto drawn;
        case 0x224230: goto filtered;
        case 0x224240: goto out;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        if (call.callGuest(8, 0x13ece0, 0x22415c)) // ReadBG
            return;
    read:
        r[17].ud[0] = 0x40;
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(eventItemSelect(call.ram).fade));
        if (r[3].ud[0] == 3)
        {
            r[2].ud[0] = 3;
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(eventItemSelect(call.ram).fadeFrames << 2);
            r[17].ud[0] = sx(r[2].uw[0] + 0x40);
            r[1].ud[0] = sd(r[17].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
                r[17].ud[0] = 0x80;
        }
        else
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] == 2)
            {
                r[3].ud[0] = 0x80;
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(eventItemSelect(call.ram).fadeFrames << 2);
                r[17].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                r[1].ud[0] = sd(r[17].ud[0]) < 64 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    r[17].ud[0] = 0x40;
            }
        }
        r[4] = {};
        if (call.callGuest(8, 0x15bc10, 0x2241f0)) // SetBilinear
            return;
    filter:
        r[4] = r[17];
        r[5].ud[0] = 0x80;
        if (call.callGuest(8, 0x22d2b0, 0x224200)) // FrameImageDraw
            return;
    framed:
        r[4].ud[0] = sx(world().eventItemBlock);
        if (call.callGuest(8, 0x22d0e0, 0x22420c)) // MenuTextureReload
            return;
    reloaded:
        r[4] = r[16];
        if (call.callGuest(8, 0x224260, 0x224218)) // EventItemSelectKey
            return;
    keyed:
        r[16] = r[2];
        if (call.callGuest(8, 0x224d50, 0x224224)) // EventItemSelectDraw
            return;
    drawn:
        r[4].ud[0] = 1;
        if (call.callGuest(8, 0x15bc10, 0x224230))
            return;
    filtered:
        if (r[16].ud[0] != 0)
        {
            if (call.callGuest(8, 0x2240e0, 0x224240)) // EventItemSelectExit
                return;
        }
    out:
        r[2] = r[16];
        call.close(0x30, saves);
    }
    DC_RESUMES(0x224140, 0x22415c, 0x2241f0, 0x224200, 0x22420c, 0x224218, 0x224224, 0x224230, 0x224240);

    // int EventItemSelectKey(int *chosen): once the background read is in (else 0), the list's textures loaded
    // (eventmnu.img and fishmnu.img from the read's pack into its texture block; "eventmnu", "fishmnu" and "itemicon"
    // found) and its messages (eventuse.bin). Then by its state: 1 waits for a key (0x60) to go back to 0; in 0 the
    // cursor moves (rows of five; the list scrolled to keep it in two rows; a sound when it moved), square sorts the
    // bag, cross picks the item under it: a wanted one (13 at most, from 132) is given (and taken from the bag if it
    // vanishes), else "Miss" (printed) and, for the event's list, state 1; triangle backs out (-1). The message for
    // the item under the cursor (500 + its number) shown. Returns 1 once picked or backed out.
    DC_ROUTINE(0x224260, "EventItemSelectKey__FPi", calls, v0)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto textures = [&] {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextureManager);
        };
        const auto down = [&](uint32_t mask, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = sx(mask);
            return call.callGuest(8, kDown, ret); // CGamePad::Down
        };
        const auto texture = [&](uint32_t name, uint32_t ret) {
            textures();
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            r[6].ud[0] = sx(0xffffffff);
            return call.callGuest(8, 0x1312d0, ret); // CTextureManager::GetTexture
        };
        const auto pack = [&](uint32_t name, uint32_t ret) {
            r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[16].uw[0]));
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(name);
            r[6] = {};
            return call.callGuest(8, kGetPackFile, ret);
        };
        const auto cursor = [&]() -> uint32_t & { return eventItemSelect(call.ram).cursor; };
        switch (call.from)
        {
        case 0x224294: goto synced;
        case 0x2242ac: goto copy;
        case 0x2242e4: goto readFile;
        case 0x224300: goto eventImg;
        case 0x22431c: goto fishImg;
        case 0x224334: goto deleted;
        case 0x22434c: goto loaded;
        case 0x224368: goto eventTex;
        case 0x224388: goto fishTex;
        case 0x2243a8: goto iconTex;
        case 0x2243c4: goto mesFile;
        case 0x2243d4: goto mesSet;
        case 0x2243e8: goto mesMade;
        case 0x2243f8: goto mesStepped;
        case 0x224460: goto waited;
        case 0x22448c: goto up;
        case 0x2244c8: goto downKey;
        case 0x224508: goto left;
        case 0x224544: goto right;
        case 0x2245f4: goto moved;
        case 0x224608: goto square;
        case 0x22461c: goto sorted;
        case 0x224628: goto message;
        case 0x224644: goto cross;
        case 0x224684: goto findItem;
        case 0x2246e4: goto wanted;
        case 0x224784: goto message;
        case 0x2247a4: goto message;
        case 0x2247c0: goto missed;
        case 0x2247cc: goto missSound;
        case 0x22480c: goto triangle;
        case 0x224820: goto backed;
        case 0x224864: goto mesItem;
        case 0x2248dc: goto done;
        default: break;
        }
        call.open(0x90, saves);
        r[20] = r[4];
        r[2].ud[0] = sx(w.eventItemLoaded);
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x13ee30, 0x224294)) // ReadBGSync
                return;
        synced:
            if (r[2].ud[0] != 0)
            {
                r[2] = {};
                goto out;
            }
            r[2].ud[0] = 0x290000;
            r[5].ud[0] = sx(0x294110);
            r[4].ud[0] = sx(call.sp() + 0x60);
            r[3].ud[0] = 3;
            for (;;)
            {
            copy:
                lq(call.ram, r[5].uw[0], &r[2]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 1);
                sq(call.ram, r[4].uw[0], &r[2]);
                r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x2242ac))
                    return;
            }
            r[2].ud[0] = sx(w.eventItemBlock);
            local(0x64) = r[2].uw[0];
            local(0x70) = r[2].uw[0];
            local(0x7c) = r[2].uw[0];
            r[4] = {};
            if (call.callGuest(8, 0x13ec60, 0x2242e4)) // GetReadBGFile
                return;
        readFile:
            r[16] = r[2];
            r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[2].uw[0]));
            r[2].ud[0] = 0x2a0000;
            r[5].ud[0] = sx(0x29ed98); // "eventmnu.img"
            r[6] = {};
            if (call.callGuest(8, kGetPackFile, 0x224300))
                return;
        eventImg:
            local(0x6c) = r[2].uw[0];
            if (pack(0x29eda8, 0x22431c)) // "fishmnu.img"
                return;
        fishImg:
            local(0x78) = r[2].uw[0];
            textures();
            r[5].ud[0] = sx(w.eventItemBlock);
            if (call.callGuest(8, 0x133700, 0x224334)) // CTextureManager::DeleteTextureBlock
                return;
        deleted:
            textures();
            r[5].ud[0] = sx(0xffffffff);
            r[6].ud[0] = sx(call.sp() + 0x60);
            if (call.callGuest(8, 0x1340c0, 0x22434c)) // CTextureManager::LoadTextureBlockEX
                return;
        loaded:
            if (texture(0x29edb8, 0x224368)) // "eventmnu"
                return;
        eventTex:
            w.eventItemBoard = r[2].uw[0];
            if (texture(0x29edc8, 0x224388)) // "fishmnu"
                return;
        fishTex:
            w.eventItemFishBoard = r[2].uw[0];
            if (texture(0x29edd0, 0x2243a8)) // "itemicon"
                return;
        iconTex:
            w.itemIconTexture = r[2].uw[0];
            if (pack(0x29ede0, 0x2243c4)) // "eventuse.bin"
                return;
        mesFile:
            r[4].ud[0] = 1;
            r[5] = r[2];
            if (call.callGuest(8, 0x22c140, 0x2243d4)) // InitMenuMesSet
                return;
        mesSet:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(kMesWin);
            r[5] = {};
            if (call.callGuest(8, kMakeMesWin, 0x2243e8)) // ClsMes::MakeMesWin
                return;
        mesMade:
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(kMesWin);
            if (call.callGuest(8, 0x14dd90, 0x2243f8)) // ClsMes::Step
                return;
        mesStepped:
            r[2].ud[0] = 1;
            w.eventItemLoaded = 1;
        }
        r[16] = {};
        r[1].ud[0] = 0x1db0000;
        r[17].ud[0] = sx(cursor());
        r[2].ud[0] = sx(w.eventItemPack);
        r[18].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[2].uw[0]))));
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(eventItemSelect(call.ram).fade));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != r[2].ud[0])
                goto message;
            if (down(0x60, 0x224460))
                return;
        waited:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                eventItemSelect(call.ram).fade = 0;
            }
        }
        else
        {
            if (down(0x1000, 0x22448c))
                return;
        up:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(cursor());
                r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 5);
                    r[1].ud[0] = 0x1db0000;
                    cursor() = r[2].uw[0];
                }
            }
            if (down(0x4000, 0x2244c8))
                return;
        downKey:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(cursor());
                r[2].ud[0] = sx(r[18].uw[0] - 5);
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[3].uw[0] + 5);
                    r[1].ud[0] = 0x1db0000;
                    cursor() = r[2].uw[0];
                }
            }
            if (down(0x8000, 0x224508))
                return;
        left:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(cursor());
                r[1].ud[0] = 0 < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[2].uw[0] - 1);
                    r[1].ud[0] = 0x1db0000;
                    cursor() = r[2].uw[0];
                }
            }
            if (down(0x2000, 0x224544))
                return;
        right:
            if (r[2].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(cursor());
                r[2].ud[0] = sx(r[18].uw[0] - 1);
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[3].uw[0] + 1);
                    r[1].ud[0] = 0x1db0000;
                    cursor() = r[2].uw[0];
                }
            }
            // The list's top row (eventItemSelect.topRow) kept so the cursor is in its two rows.
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = sx(cursor());
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(eventItemSelect(call.ram).topRow));
            r[2].ud[0] = sx(r[3].uw[0] * 5);
            r[1].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[3].uw[0] - 1);
                r[1].ud[0] = 0x1db0000;
                eventItemSelect(call.ram).topRow = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(eventItemSelect(call.ram).topRow));
            r[3].ud[0] = sx(((r[4].uw[0] + 2) * 5) - 1);
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(cursor());
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[4].uw[0] + 1);
                r[1].ud[0] = 0x1db0000;
                eventItemSelect(call.ram).topRow = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(cursor());
            if (r[17].ud[0] != r[2].ud[0])
            {
                r[4] = {};
                if (call.callGuest(8, kSePlay, 0x2245f4)) // ComMenuSePlay
                    return;
            }
        moved:
            if (down(0x80, 0x224608))
                return;
        square:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(w.eventItemPack);
                if (call.callGuest(8, 0x231a40, 0x22461c)) // SeitonItemBoard
                    return;
            sorted:
                r[4].ud[0] = 1;
                if (call.callGuest(8, kSePlay, 0x224628))
                    return;
                goto message;
            }
            if (down(0x40, 0x224644))
                return;
        cross:
            if (r[2].ud[0] != 0)
            {
                // The item under the cursor: the bag's goods (132 on) counted to it.
                r[4].ud[0] = sx(0xffffffff);
                r[1].ud[0] = 0x1db0000;
                r[6].ud[0] = sx(cursor());
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(eventItemSelect(call.ram).usable));
                r[1].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[5] = {};
                    r[8].ud[0] = sx(w.eventItemPack);
                    r[19].ud[0] = sx(r[8].uw[0] + 0xe);
                    r[4] = {};
                    goto findTest;
                    for (;;)
                    {
                    findItem:
                        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[19].uw[0])));
                        r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                        {
                            if (r[6].ud[0] == r[5].ud[0])
                            {
                                word(call, r[20].uw[0]) = r[3].uw[0];
                                goto wantedStart;
                            }
                            r[5].ud[0] = sx(r[5].uw[0] + 1);
                        }
                        r[19].ud[0] = sx(r[19].uw[0] + 2);
                        r[2].ud[0] = sx(r[7].uw[0] - 1);
                        if (r[4].ud[0] == r[2].ud[0])
                            r[4] = r[7];
                        r[4].ud[0] = sx(r[4].uw[0] + 1);
                    findTest:
                        r[7].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[8].uw[0]))));
                        r[2].ud[0] = sd(r[4].ud[0]) < sd(r[7].ud[0]) ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            break;
                        if (call.checkpoint(32, 0x224684))
                            return;
                    }
                }
            wantedStart:
                // Is it one of the wanted ones (s3 the bag's slot's item, 0 if none)?
                r[5] = {};
                r[6] = {};
                goto wantedTest;
            wanted:
                r[2].ud[0] = sx(word(call, r[20].uw[0]));
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[6].ud[0] = sx(r[6].uw[0] + 1);
                    goto wantedTest;
                }
                r[5].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(eventItemSelect(call.ram).vanish);
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = sd(r[4].ud[0]) < 0 ? 1 : 0;
                    if (r[1].ud[0] == 0)
                    {
                        r[3].ud[0] = sx(w.eventItemPack);
                        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[3].uw[0]))));
                        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2].ud[0] = sx((r[4].uw[0] << 1) + r[3].uw[0]);
                            DC_ELEMENT(ItemPack, items, call.ram, r[2].uw[0] + 0xe) = 0;
                            goto given;
                        wantedTest:
                            if (r[19].ud[0] != 0)
                            {
                                r[2].ud[0] = sx(kEventItemSelect + 0xc + (r[6].uw[0] << 2));
                                r[3].ud[0] = sx(DC_ELEMENT(EventItemSelect, wanted, call.ram, r[2].uw[0]));
                                r[2].ud[0] = sd(r[3].ud[0]) < 132 ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                {
                                    r[2].ud[0] = sd(r[6].ud[0]) < 13 ? 1 : 0;
                                    if (r[2].ud[0] != 0)
                                    {
                                        if (call.checkpoint(32, 0x2246e4))
                                            return;
                                        goto wanted;
                                    }
                                }
                            }
                        }
                    }
                }
            given:
                if (r[19].ud[0] == 0)
                {
                    r[4].ud[0] = 2;
                    if (call.callGuest(8, kSePlay, 0x224784))
                        return;
                    goto message;
                }
                if (r[5].ud[0] != 0)
                {
                    r[16].ud[0] = 1;
                    r[4] = r[16];
                    if (call.callGuest(8, kSePlay, 0x2247a4))
                        return;
                    goto message;
                }
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = sx(0x29edf0); // "Miss\tselected itemNo = %d\n"
                r[5].ud[0] = sx(word(call, r[20].uw[0]));
                if (call.callGuest(8, 0x104698, 0x2247c0)) // printf
                    return;
            missed:
                r[4].ud[0] = 1;
                if (call.callGuest(8, kSePlay, 0x2247cc))
                    return;
            missSound:
                r[16].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(eventItemSelect(call.ram).kind));
                if (r[2].ud[0] != 0)
                {
                    r[16] = {};
                    r[2].ud[0] = 1;
                    r[1].ud[0] = 0x1db0000;
                    eventItemSelect(call.ram).fade = 1;
                }
                goto message;
            }
            if (down(0x20, 0x22480c))
                return;
        triangle:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 2;
                if (call.callGuest(8, kSePlay, 0x224820))
                    return;
            backed:
                r[2].ud[0] = sx(0xffffffff);
                word(call, r[20].uw[0]) = 0xffffffff;
                r[16].ud[0] = 1;
            }
        }
    message:
        // The message for the item under the cursor.
        r[3] = {};
        r[1].ud[0] = 0x1db0000;
        r[6].ud[0] = sx(cursor());
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(eventItemSelect(call.ram).usable));
        r[1].ud[0] = sd(r[6].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[4] = {};
            r[7].ud[0] = sx(w.eventItemPack);
            r[3].ud[0] = sx(r[7].uw[0] + 0xe);
            r[5] = {};
            goto mesTest;
            for (;;)
            {
            mesItem:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
                r[2].ud[0] = sd(r[2].ud[0]) < 132 ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    if (r[6].ud[0] == r[4].ud[0])
                        goto mesFound;
                    r[4].ud[0] = sx(r[4].uw[0] + 1);
                }
                r[3].ud[0] = sx(r[3].uw[0] + 2);
                r[5].ud[0] = sx(r[5].uw[0] + 1);
            mesTest:
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(DC_FIELD(ItemPack, size, call.ram, r[7].uw[0]))));
                r[2].ud[0] = sd(r[5].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x224864))
                    return;
            }
        }
    mesFound:
        if (r[3].ud[0] == 0)
            r[5] = {};
        else
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(half(call, r[3].uw[0])));
            r[1].ud[0] = 0 < sd(r[2].ud[0]) ? 1 : 0;
            r[5].ud[0] = sx(r[2].uw[0] + 0x1f4);
            if (r[1].ud[0] == 0)
                r[5] = {};
        }
        r[1].ud[0] = 0x1da0000;
        r[2].ud[0] = sx(commonMenuMes2(call.ram).mesId);
        if (r[2].ud[0] != r[5].ud[0])
        {
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = sx(kMesWin);
            if (call.callGuest(8, kMakeMesWin, 0x2248dc))
                return;
        }
    done:
        r[2] = r[16];
    out:
        call.close(0x90, saves);
    }
    DC_RESUMES(0x224260, 0x224294, 0x2242ac, 0x2242e4, 0x224300, 0x22431c, 0x224334, 0x22434c, 0x224368, 0x224388,
               0x2243a8, 0x2243c4, 0x2243d4, 0x2243e8, 0x2243f8, 0x224460, 0x22448c, 0x2244c8, 0x224508, 0x224544,
               0x2245f4, 0x224608, 0x22461c, 0x224628, 0x224644, 0x224684, 0x2246e4, 0x224784, 0x2247a4, 0x2247c0,
               0x2247cc, 0x22480c, 0x224820, 0x224864, 0x2248dc);

    // DrawEventAndFishMenuBoard_Ver(CTexture *, CRect<i>, int, int, int, int): it calls DrawMenu2DSprite.
    DC_ROUTINE(0x224910, "DrawEventAndFishMenuBoard_Ver__FP8CTexture8CRect<i>iiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x70}, {22, 0x60}, {21, 0x50}, {20, 0x40},
                                                                    {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x224994: goto L224994;
        case 0x2249e4: goto L2249e4;
        case 0x224a2c: goto L224a2c;
        default: break;
        }
        call.open(0xf0, saves);
        r[22] = r[4];
        r[21] = r[6];
        r[20] = r[7];
        r[19] = r[9];
        r[3].ud[0] = sx(call.sp() + 0x80);
        lq(call.ram, r[5].uw[0], &r[2]);
        sq(call.ram, r[3].uw[0], &r[2]);
        r[16].ud[0] = sx(word(call, call.sp() + 0x84));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[21].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[20].uw[0];
        r[3].ud[0] = 0x94;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[3].uw[0];
        r[17].ud[0] = sx(word(call, call.sp() + 0x88));
        r[2].ud[0] = sx(word(call, call.sp() + 0x80));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[16].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[17].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[3].uw[0];
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x224994)) // DrawMenu2DSprite
            return;
    L224994:
        r[16].ud[0] = sx(r[16].uw[0] + 0x94);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = r[21].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = 0x94;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[20].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = 0x14;
        r[18].ud[0] = sx(word(call, call.sp() + 0x8c) + 0x32);
        r[2].ud[0] = sx(word(call, call.sp() + 0x80));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[16].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[17].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[18].uw[0];
        r[4] = r[22];
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(call.sp() + 0xc0);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x2249e4)) // DrawMenu2DSprite
            return;
    L2249e4:
        r[16].ud[0] = sx(r[16].uw[0] + r[18].uw[0]);
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[21].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = 0xc6;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = r[20].uw[0];
        r[3].ud[0] = 0x1e;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[3].uw[0];
        r[2].ud[0] = sx(word(call, call.sp() + 0x80));
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[16].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[17].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[3].uw[0];
        r[4] = r[22];
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7] = r[19];
        if (call.callGuest(8, 0x22cf20, 0x224a2c)) // DrawMenu2DSprite
            return;
    L224a2c:
    out:
        call.close(0xf0, saves);
    }
    DC_RESUMES(0x224910, 0x224994, 0x2249e4, 0x224a2c);
}
