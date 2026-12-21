// The dungeon-entry menu's draw (DunEnterDraw). Not shown (0x1DA8B8C) or in mode 3 (0x1DA8D24): a black box
// (MGFillBox). Else its background and board at its alpha (fading in by 6 a frame while opening, mode 1, its frame at
// 0x1DA8D28), the menu's frame counter (gp - 0x6908), and while idle (mode 0) its cursor: four corners of the menu's
// texture (0x2941B0's rect) breathing out by 0.2 a frame over 30 frames round the floor picked (40 a row from 0x1DA8B81
// to 0x1DA8B82), two arrows beside it; then its help message (ClsMes at 0x1DA2350). Opening or closing (mode 2), a
// black box over it at 128 less 6 a frame, or 9 a frame. The cursor's frame (a function static with its started byte)
// left guest RAM for the native world (world.h: dunEnterCursorFrame). The menu's keys (DunEnterMenuKey: its texture
// block loaded on opening, the cursor and the list moved, a floor picked) and a floor's row (DrawDunEnterFloorName: the
// dungeon's name strip and the floor's number); the name strip's and the board's textures are native (world.h:
// dunEnterFloorTexture, dunEnterTexture); the menu (0x1DA8B80..0x1DA8D28) stays in guest RAM. GS use, reported plainly:
// MGFillBox draws its box through the GS packet path (the port's 2D sprites run it natively).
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
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
    }

    // void DunEnterDraw(): s0 the alpha, s1 the cursor's row y, s2/s3 a corner's width and height, s4 the corners'
    // texture y, s5 their right texture x, s6/s7/s8 the corners' screen y (top), y (bottom) and x (right), f20 the
    // breath.
    DC_ROUTINE(0x226d10, "DunEnterDraw__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        constexpr uint32_t kBilinear = 0x15bc10,
                           kTextureReload = 0x22d0e0, kSprite = 0x22cf20, kVibe = 0x216d90, kFillBox = 0x12fa70,
                           kFptosi = 0x1110b0, kMes = 0x1da2350;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto rect = [&](uint32_t at, uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
            local(at) = x;
            local(at + 4) = y;
            local(at + 8) = width;
            local(at + 0xc) = height;
        };
        // DrawMenu2DSprite(the menu's texture, sp + to, sp + from, alpha).
        const auto sprite = [&](uint32_t to, uint32_t from, uint32_t ret) {
            r[4].ud[0] = sx(world().dunEnterTexture);
            r[5].ud[0] = sx(call.sp() + to);
            r[6].ud[0] = sx(call.sp() + from);
            r[7] = r[16];
            return call.callGuest(8, kSprite, ret);
        };
        const auto fptosi = [&](uint32_t ret) { return call.callGuest(8, kFptosi, ret); };
        // MGFillBox(sp + 0xC0, 0, 0, 0, alpha).
        const auto fill = [&](uint32_t ret) {
            r[4].ud[0] = sx(call.sp() + 0xc0);
            r[5] = {};
            r[6] = {};
            r[7] = {};
            return call.callGuest(8, kFillBox, ret);
        };
        switch (call.from)
        {
        case 0x226d4c: goto bilinearOff;
        case 0x226e04: goto reloaded;
        case 0x226e10: goto backDrawn;
        case 0x226e24: goto boardDrawn;
        case 0x226ec0: goto x0;
        case 0x226edc: goto y0;
        case 0x226ef8: goto x1;
        case 0x226f18: goto y1;
        case 0x226f7c: goto corner1;
        case 0x226fbc: goto corner2;
        case 0x227000: goto corner3;
        case 0x227038: goto corner4;
        case 0x227098: goto arrow1;
        case 0x2270b8: goto help;
        case 0x2270c8: goto helpReloaded;
        case 0x22710c: goto placed;
        case 0x22711c: goto stepped;
        case 0x22712c: case 0x227150: goto black;
        case 0x227204: goto faded;
        case 0x227210: goto out;
        default: break;
        }
        call.open(0x170, saves);
        local(0) = f[20];
        r[4] = {};
        if (call.callGuest(8, kBilinear, 0x226d4c)) // setbilinear
            return;
    bilinearOff:
        rect(0xc0, 0, 0, 0x2800, 0x1c00);
        r[2].ud[0] = 0x1c00;
        r[16].ud[0] = 0x80;
        r[3] = r[16];
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(dEnterMenu(call.ram).mode));
        r[2].ud[0] = 1;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).loaded));
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(dEnterMenu(call.ram).frame);
                r[2].ud[0] = sx((r[3].uw[0] << 1) + r[3].uw[0]);
                r[3].ud[0] = sx(r[2].uw[0] << 1);
                r[16] = r[3];
            }
        }
        if (sd(r[16].ud[0]) < 0)
            r[16] = {};
        r[1].ud[0] = sd(r[3].ud[0]) < 129 ? 1 : 0;
        r[1].ud[0] = sd(r[16].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[16].ud[0] = 0x80;
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).loaded));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = 3;
            if (r[4].ud[0] != r[2].ud[0])
            {
                r[4].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(dEnterMenu(call.ram).textureBlock)));
                if (call.callGuest(8, kTextureReload, 0x226e04)) // MenuTextureReload
                    return;
            reloaded:
                r[4] = r[16];
                if (call.callGuest(8, 0x228350, 0x226e10)) // DrawDunEnterBack
                    return;
            backDrawn:
                r[4].ud[0] = 0x46;
                r[5].ud[0] = 0x5a;
                r[6] = r[16];
                if (call.callGuest(8, 0x227700, 0x226e24)) // DunEnterBoard
                    return;
            boardDrawn:
                world().cursorVibeCnt = world().cursorVibeCnt + 1;
                r[2].ud[0] = sx(world().cursorVibeCnt);
                r[1].ud[0] = sd(r[2].ud[0]) < 0x107ac1 ? 1 : 0;
                if (r[1].ud[0] == 0)
                    world().cursorVibeCnt = 0;
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(dEnterMenu(call.ram).mode));
                if (r[2].ud[0] == 0)
                {
                    r[3].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(dEnterMenu(call.ram).cursor)));
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(dEnterMenu(call.ram).top)));
                    r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                    r[17].ud[0] = sx((((r[3].uw[0] << 2) + r[3].uw[0]) << 3) + 0x74);
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.dunEnterCursorStarted)));
                    if (r[2].ud[0] == 0)
                    {
                        w.dunEnterCursorFrame = 0;
                        r[2].ud[0] = 1;
                        w.dunEnterCursorStarted = 1;
                    }
                    f[1] = bozo::ps2f::fromInt(static_cast<uint32_t>(w.dunEnterCursorFrame));
                    f[0] = gpWord(call, -0x7ae4); // 0.2f
                    f[20] = bozo::fmul(call.ctx, f[0], f[1]);
                    r[2].ud[0] = 0x42bc0000;
                    f[0] = 0x42bc0000; // 94.0f
                    f[12] = bozo::fadd(call.ctx, f[0], f[20]);
                    if (fptosi(0x226ec0))
                        return;
                x0:
                    local(0xbc) = r[2].uw[0];
                    f[0] = bozo::ps2f::fromInt(r[17].uw[0]);
                    f[12] = bozo::fadd(call.ctx, f[0], f[20]);
                    if (fptosi(0x226edc))
                        return;
                y0:
                    r[22] = r[2];
                    r[2].ud[0] = 0x434c0000;
                    f[0] = 0x434c0000; // 204.0f
                    f[12] = bozo::fsub(call.ctx, f[0], f[20]);
                    if (fptosi(0x226ef8))
                        return;
                x1:
                    r[30] = r[2];
                    r[2].ud[0] = sx(r[17].uw[0] + 0x18);
                    f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                    f[12] = bozo::fsub(call.ctx, f[0], f[20]);
                    if (fptosi(0x226f18))
                        return;
                y1:
                    r[23] = r[2];
                    r[2].ud[0] = 0x290000;
                    r[2].ud[0] = sx(0x2941b0);
                    r[3].ud[0] = sx(call.sp() + 0xd0);
                    lq(call.ram, r[2].uw[0], &r[2]);
                    sq(call.ram, r[3].uw[0], &r[2]);
                    r[19].ud[0] = sx(local(0xdc));
                    r[18].ud[0] = sx(local(0xd8));
                    r[20].ud[0] = sx(local(0xd4));
                    r[2].ud[0] = sx(local(0xd0));
                    rect(0x100, r[2].uw[0], r[20].uw[0], r[18].uw[0], r[19].uw[0]);
                    r[2].ud[0] = sx(local(0xbc));
                    rect(0xf0, r[2].uw[0], r[22].uw[0], r[18].uw[0], r[19].uw[0]);
                    if (sprite(0xf0, 0x100, 0x226f7c))
                        return;
                corner1:
                    r[2].ud[0] = sx(local(0xd0));
                    r[21].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                    rect(0x120, r[21].uw[0], r[20].uw[0], r[18].uw[0], r[19].uw[0]);
                    rect(0x110, r[30].uw[0], r[22].uw[0], r[18].uw[0], r[19].uw[0]);
                    if (sprite(0x110, 0x120, 0x226fbc))
                        return;
                corner2:
                    r[20].ud[0] = sx(r[20].uw[0] + r[19].uw[0]);
                    r[2].ud[0] = sx(local(0xd0));
                    rect(0x140, r[2].uw[0], r[20].uw[0], r[18].uw[0], r[19].uw[0]);
                    r[2].ud[0] = sx(local(0xbc));
                    rect(0x130, r[2].uw[0], r[23].uw[0], r[18].uw[0], r[19].uw[0]);
                    if (sprite(0x130, 0x140, 0x227000))
                        return;
                corner3:
                    rect(0x160, r[21].uw[0], r[20].uw[0], r[18].uw[0], r[19].uw[0]);
                    rect(0x150, r[30].uw[0], r[23].uw[0], r[18].uw[0], r[19].uw[0]);
                    if (sprite(0x150, 0x160, 0x227038))
                        return;
                corner4:
                    w.dunEnterCursorFrame = static_cast<int32_t>(static_cast<uint32_t>(w.dunEnterCursorFrame) + 1);
                    r[2].ud[0] = sx(static_cast<uint32_t>(w.dunEnterCursorFrame));
                    if (sd(r[2].ud[0]) < 0)
                        w.dunEnterCursorFrame = 0;
                    else
                    {
                        r[2].ud[0] = sd(r[2].ud[0]) < 30 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            w.dunEnterCursorFrame = 0;
                    }
                    r[3].ud[0] = 0x20;
                    r[2].ud[0] = 0x60;
                    rect(0xe0, 0x20, 0x60, 0x20, 0x20);
                    r[5].ud[0] = sx(r[17].uw[0] + 2);
                    r[4].ud[0] = 0x49;
                    r[6].ud[0] = sx(world().dunEnterTexture);
                    r[7].ud[0] = sx(call.sp() + 0xe0);
                    r[8] = {};
                    r[9] = r[16];
                    if (call.callGuest(8, kVibe, 0x227098)) // DrawObjectVibe
                        return;
                arrow1:
                    r[4].ud[0] = 0x46;
                    r[5] = r[17];
                    r[6].ud[0] = sx(world().dunEnterTexture);
                    r[7].ud[0] = sx(call.sp() + 0xe0);
                    r[8].ud[0] = 0x80;
                    r[9] = r[16];
                    if (call.callGuest(8, kVibe, 0x2270b8))
                        return;
                }
            help:
                r[1].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(commonMenuMes2(call.ram).fontTexture);
                if (call.callGuest(8, kTextureReload, 0x2270c8))
                    return;
            helpReloaded:
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1da0000;
                commonMenuMes2(call.ram).fitToText = 1;
                commonMenuMes2(call.ram).alpha = r[16].uw[0];
                r[2].ud[0] = 0x158;
                commonMenuMes2(call.ram).y = 0x158;
                r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(commonMenuMes2(call.ram).cellW) >> 1));
                r[5].ud[0] = sx(0x148u - r[3].uw[0]);
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(kMes);
                if (call.callGuest(8, 0x22c0d0, 0x22710c)) // GetMenuCommonPutXY
                    return;
            placed:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(kMes);
                if (call.callGuest(8, 0x14dd90, 0x22711c)) // ClsMes::Step
                    return;
            stepped:
                r[2].ud[0] = 0x1da0000;
                r[4].ud[0] = sx(kMes);
                if (call.callGuest(8, 0x153310, 0x22712c)) // ClsMes::DrawMesWin
                    return;
                goto black;
            }
        }
        r[8].ud[0] = 0x80;
        if (fill(0x227150))
            return;
    black:
        r[4].ud[0] = 0x80;
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(dEnterMenu(call.ram).mode));
        r[2].ud[0] = 2;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = sx(dEnterMenu(call.ram).frame);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        }
        else
        {
            r[2].ud[0] = 1;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(dEnterMenu(call.ram).frame);
                r[2].ud[0] = sx(((r[3].uw[0] << 1) + r[3].uw[0]) << 1);
                r[4].ud[0] = sx(r[4].uw[0] - r[2].uw[0]);
            }
        }
        if (sd(r[4].ud[0]) < 0)
            r[4] = {};
        r[1].ud[0] = sd(r[4].ud[0]) < 129 ? 1 : 0;
        if (r[1].ud[0] == 0)
            r[4].ud[0] = 0x80;
        r[2].ud[0] = 2;
        if (r[5].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 1;
            if (r[5].ud[0] != r[2].ud[0])
                goto bilinearOn;
        }
        r[8].ud[0] = r[4].ud[0] & 0xff;
        if (fill(0x227204))
            return;
    faded:
    bilinearOn:
        r[4].ud[0] = 1;
        if (call.callGuest(8, kBilinear, 0x227210))
            return;
    out:
        f[20] = local(0);
        call.close(0x170, saves);
    }
    DC_RESUMES(0x226d10, 0x226d4c, 0x226e04, 0x226e10, 0x226e24, 0x226ec0, 0x226edc, 0x226ef8, 0x226f18, 0x226f7c,
               0x226fbc, 0x227000, 0x227038, 0x227098, 0x2270b8, 0x2270c8, 0x22710c, 0x22711c, 0x22712c, 0x227150,
               0x227204, 0x227210);

    // int DunEnterMenuKey(): the dungeon-entry menu's keys by its mode (0x1DA8D24). 1 and 3 (opening): once the
    // background read is in (ReadBGSync) and not yet loaded (0x1DA8B8C), its texture block (0x294180's entry, block
    // 0x1DA8B8D) reloaded with "dunenter.img", the "dunenter" (dunEnterTexture) and "kaisou" (world.h:
    // dunEnterFloorTexture) textures found, its messages (dunlog.bin) set, the message window made; while loading a
    // frame counted (dunEnterLoadFrame). Loaded, its frame counted (0x1DA8D28) to 31: mode 0, or 2 with the last floor
    // (0x1DA8B83) picked (0x1DA8B90) when there is one (1). 2 (closing): 47 frames, then 1. 0: the cursor's floor
    // (0x1DA8B82) and the list's top (0x1DA8B81) moved by up / down (0x1000 / 0x4000) or five at a time (0x200A /
    // 0x8005), kept in the floors (0x1DA8B8F) with five shown; a jump of five or more rows resets the scroll bar's
    // place (0x1DA8B84, 0x1DA8B88); the cursor's sound on a move; 0x40 picks the floor (mode 2, its sound), 0x20 its
    // cancel sound. -1 unless the menu closes on a pick.
    DC_ROUTINE(0x226620, "DunEnterMenuKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        constexpr uint32_t kTextures = 0x1c75870, kSe = 0x22cef0;
        // A menu byte (r1 its upper half, as the original reads them).
        DEnterMenu &menu = dEnterMenu(call.ram);
        const auto get = [&](const uint8_t &v) {
            r[1].ud[0] = 0x1db0000;
            return static_cast<uint64_t>(static_cast<int8_t>(v));
        };
        const auto put = [&](uint8_t &v, uint64_t x) {
            r[1].ud[0] = 0x1db0000;
            v = static_cast<uint8_t>(x);
        };
        const auto down = [&](uint32_t bit, uint32_t ret) {
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(0x1cbc540);
            r[5].ud[0] = bit;
            return call.callGuest(8, 0x12b870, ret); // CGamePad::Down
        };
        const auto textures = [&] {
            r[2].ud[0] = 0x1c70000;
            r[4].ud[0] = sx(kTextures);
        };
        switch (call.from)
        {
        case 0x22668c: goto synced;
        case 0x2266a4: goto copy;
        case 0x2266e4: goto read;
        case 0x226700: goto packed;
        case 0x22671c: goto deleted;
        case 0x22672c: goto cleaned;
        case 0x226744: goto loaded;
        case 0x226764: goto board;
        case 0x226788: goto names;
        case 0x2267a4: goto log;
        case 0x2267b4: goto mesSet;
        case 0x2267d4: goto window;
        case 0x2267f8: goto wait;
        case 0x2268f4: goto up;
        case 0x226954: goto downed;
        case 0x2269b8: goto paged;
        case 0x226a04: goto pagedBack;
        case 0x226bc0: goto jumped;
        case 0x226c80: goto sounded;
        case 0x226c94: goto pick;
        case 0x226cc4: goto picked;
        case 0x226cd8: goto cancel;
        case 0x226cec: goto out;
        default: break;
        }
        call.open(0x70, saves);
        r[16].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menu.mode));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] != r[2].ud[0])
            {
                r[2].ud[0] = 3;
                if (r[3].ud[0] != r[2].ud[0])
                {
                    r[2].ud[0] = 1;
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        goto out;
                    }
                }
                r[2].ud[0] = get(menu.loaded);
                if (r[2].ud[0] == 0)
                {
                    if (call.callGuest(8, 0x13ee30, 0x22668c)) // ReadBGSync
                        return;
                synced:
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x290000;
                        r[5].ud[0] = sx(0x294180);
                        r[4].ud[0] = sx(call.sp() + 0x40);
                        r[3].ud[0] = 2;
                    copy:
                        lq(call.ram, r[5].uw[0], &r[2]);
                        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                        r[3].ud[0] = sx(r[3].uw[0] - 1);
                        sq(call.ram, r[4].uw[0], &r[2]);
                        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                        if (sd(r[3].ud[0]) > 0)
                        {
                            if (call.checkpoint(32, 0x2266a4))
                                return;
                            goto copy;
                        }
                        f[2] = word(call, r[5].uw[0]);
                        word(call, r[4].uw[0]) = f[2];
                        r[2].ud[0] = get(menu.textureBlock);
                        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x44) = r[2].uw[0];
                        DC_MEMBER(TextureFileEntry, slot, call.ram, call.sp() + 0x50) = r[2].uw[0];
                        r[4] = {};
                        if (call.callGuest(8, 0x13ec60, 0x2266e4)) // GetReadBGFile
                            return;
                    read:
                        r[17] = r[2];
                        r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[2].uw[0]));
                        r[2].ud[0] = 0x2a0000;
                        r[5].ud[0] = sx(0x29ef10); // "dunenter.img"
                        r[6] = {};
                        if (call.callGuest(8, 0x13f720, 0x226700)) // GetPackFile
                            return;
                    packed:
                        DC_MEMBER(TextureFileEntry, name, call.ram, call.sp() + 0x4c) = r[2].uw[0];
                        r[5].ud[0] = get(menu.textureBlock);
                        textures();
                        if (call.callGuest(8, 0x133700, 0x22671c)) // CTextureManager::DeleteTextureBlock
                            return;
                    deleted:
                        textures();
                        if (call.callGuest(8, 0x133a60, 0x22672c)) // CTextureManager::CleanUpTextureList
                            return;
                    cleaned:
                        textures();
                        r[5].ud[0] = sx(0xffffffff);
                        r[6].ud[0] = sx(call.sp() + 0x40);
                        if (call.callGuest(8, 0x1340c0, 0x226744)) // CTextureManager::LoadTextureBlockEX
                            return;
                    loaded:
                        r[6].ud[0] = get(menu.textureBlock);
                        textures();
                        r[2].ud[0] = 0x2a0000;
                        r[5].ud[0] = sx(0x29ef20); // "dunenter"
                        if (call.callGuest(8, 0x1312d0, 0x226764)) // CTextureManager::GetTexture
                            return;
                    board:
                        world().dunEnterTexture = r[2].uw[0];
                        r[6].ud[0] = get(menu.textureBlock);
                        textures();
                        r[2].ud[0] = 0x2a0000;
                        r[5].ud[0] = sx(0x29ef30); // "kaisou"
                        if (call.callGuest(8, 0x1312d0, 0x226788))
                            return;
                    names:
                        w.dunEnterFloorTexture = r[2].uw[0];
                        r[4].ud[0] = sx(DC_FIELD(ReadBGRequest, data, call.ram, r[17].uw[0]));
                        r[2].ud[0] = 0x2a0000;
                        r[5].ud[0] = sx(0x29ef38); // "dunlog.bin"
                        r[6] = {};
                        if (call.callGuest(8, 0x13f720, 0x2267a4))
                            return;
                    log:
                        r[4].ud[0] = 7;
                        r[5] = r[2];
                        if (call.callGuest(8, 0x22c140, 0x2267b4)) // InitMenuMesSet
                            return;
                    mesSet:
                        r[1].ud[0] = 0x1da0000;
                        commonMenuMes2(call.ram).mesId = 0xffffffff;
                        r[2].ud[0] = 0x1da0000;
                        r[4].ud[0] = sx(0x1da2350);
                        r[5].ud[0] = 0xa;
                        if (call.callGuest(8, 0x150550, 0x2267d4)) // ClsMes::MakeMesWin
                            return;
                    window:
                        r[2].ud[0] = 1;
                        put(menu.loaded, 1);
                        put(menu.shown, 0);
                        r[2].ud[0] = 0x2a0000;
                        r[4].ud[0] = sx(0x29ef50); // "tex enter end \n"
                        if (call.callGuest(8, 0x104698, 0x2267f8)) // printf
                            return;
                        goto wait;
                    }
                }
                r[2].ud[0] = sx(world().dunEnterLoadFrame + 1);
                world().dunEnterLoadFrame = r[2].uw[0];
            wait:
                r[2].ud[0] = get(menu.loaded);
                if (r[2].ud[0] != 0)
                {
                    r[1].ud[0] = 0x1db0000;
                    r[2].ud[0] = sx(menu.frame + 1);
                    menu.frame = r[2].uw[0];
                }
                r[2].ud[0] = get(menu.loaded);
                if (r[2].ud[0] == 0)
                    goto out;
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = sx(menu.frame);
                r[1].ud[0] = sd(r[2].ud[0]) < 31 ? 1 : 0;
                if (r[1].ud[0] != 0)
                    goto out;
                r[1].ud[0] = 0x1db0000;
                menu.mode = 0;
                menu.frame = 0;
                r[2].ud[0] = get(menu.lastFloor);
                if (sd(r[2].ud[0]) < 0)
                    goto out;
                r[2].ud[0] = 2;
                menu.mode = 2;
                r[2].ud[0] = get(menu.lastFloor);
                put(menu.picked, r[2].ud[0]);
                r[16].ud[0] = 1;
                goto out;
            }
            r[1].ud[0] = 0x1db0000;
            menu.frame = menu.frame + 1;
            r[2].ud[0] = sx(menu.frame);
            r[1].ud[0] = sd(r[2].ud[0]) < 47 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto out;
            r[16].ud[0] = 1;
            goto out;
        }
        r[17].ud[0] = get(menu.cursor);
        r[18].ud[0] = get(menu.top);
        if (down(0x1000, 0x2268f4))
            return;
    up:
        if (r[2].ud[0] == 0)
        {
            if (down(0x4000, 0x226954))
                return;
        }
        else
        {
            r[2].ud[0] = get(menu.cursor);
            r[2].ud[0] = sx(r[2].uw[0] - 1);
            put(menu.cursor, r[2].ud[0]);
            r[3].ud[0] = get(menu.cursor);
            r[2].ud[0] = get(menu.top);
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[2].uw[0] - 1);
                put(menu.top, r[2].ud[0]);
            }
            goto clamp;
        }
    downed:
        if (r[2].ud[0] == 0)
        {
            if (down(0x200a, 0x2269b8))
                return;
        }
        else
        {
            r[2].ud[0] = get(menu.cursor);
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            put(menu.cursor, r[2].ud[0]);
            r[4].ud[0] = get(menu.top);
            r[3].ud[0] = sx(r[4].uw[0] + 4);
            r[2].ud[0] = get(menu.cursor);
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[4].uw[0] + 1);
                put(menu.top, r[2].ud[0]);
            }
            goto clamp;
        }
    paged:
        if (r[2].ud[0] == 0)
        {
            if (down(0x8005, 0x226a04))
                return;
        }
        else
        {
            r[2].ud[0] = get(menu.top);
            r[2].ud[0] = sx(r[2].uw[0] + 5);
            put(menu.top, r[2].ud[0]);
            r[2].ud[0] = get(menu.cursor);
            r[2].ud[0] = sx(r[2].uw[0] + 5);
            put(menu.cursor, r[2].ud[0]);
            goto clamp;
        }
    pagedBack:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = get(menu.top);
            r[2].ud[0] = sx(r[2].uw[0] - 5);
            put(menu.top, r[2].ud[0]);
            r[2].ud[0] = get(menu.cursor);
            r[2].ud[0] = sx(r[2].uw[0] - 5);
            put(menu.cursor, r[2].ud[0]);
        }
    clamp:
        r[2].ud[0] = get(menu.top);
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = get(menu.cursor);
            if (sd(r[2].ud[0]) >= 0)
                goto clampEnd;
        }
        put(menu.cursor, 0);
        put(menu.top, 0);
    clampEnd:
        r[2].ud[0] = get(menu.floors);
        r[3].ud[0] = sx(r[2].uw[0] - 1);
        r[2].ud[0] = get(menu.cursor);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            put(menu.cursor, r[3].ud[0]);
            r[2].ud[0] = get(menu.cursor);
            r[2].ud[0] = sx(r[2].uw[0] - 4);
            put(menu.top, r[2].ud[0]);
            r[2].ud[0] = get(menu.top);
            if (sd(r[2].ud[0]) < 0)
                put(menu.top, 0);
        }
        r[3].ud[0] = get(menu.cursor);
        r[2].ud[0] = get(menu.floors);
        r[2].ud[0] = sx(r[2].uw[0] - 1);
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            put(menu.cursor, r[2].ud[0]);
        r[4].ud[0] = get(menu.floors);
        r[1].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = get(menu.cursor);
            r[3].ud[0] = sx(r[4].uw[0] - 1);
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = get(menu.top);
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto kept;
            }
            r[2].ud[0] = sx(r[4].uw[0] - 1);
            put(menu.cursor, r[2].ud[0]);
            put(menu.top, 0);
        }
        else
        {
            r[3].ud[0] = get(menu.top);
            r[2].ud[0] = sx(r[4].uw[0] - 5);
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                put(menu.top, r[2].ud[0]);
                r[2].ud[0] = get(menu.top);
                if (sd(r[2].ud[0]) < 0)
                {
                    put(menu.top, 0);
                    put(menu.cursor, 0);
                }
            }
        }
    kept:
        r[2].ud[0] = get(menu.top);
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = get(menu.cursor);
            if (sd(r[2].ud[0]) >= 0)
                goto placed;
        }
        put(menu.top, 0);
        put(menu.cursor, 0);
    placed:
        r[2].ud[0] = get(menu.top);
        r[4].ud[0] = sx(r[2].uw[0] - r[18].uw[0]);
        if (call.callGuest(8, 0x1001c8, 0x226bc0)) // abs
            return;
    jumped:
        r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x42200000; // 40.0
            f[1] = r[2].uw[0];
            r[2].ud[0] = get(menu.top);
            f[1] = bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[2].uw[0]));
            r[2].ud[0] = 0x42ec0000; // 118.0
            r[1].ud[0] = 0x1db0000;
            dEnterMenu(call.ram).listY = bozo::fsub(call.ctx, r[2].uw[0], f[1]);
            r[2].ud[0] = 0x42d80000; // 108.0
            f[1] = r[2].uw[0];
            r[2].ud[0] = get(menu.top);
            f[1] = bozo::fmul(call.ctx, f[1], bozo::ps2f::fromInt(r[2].uw[0]));
            r[2].ud[0] = get(menu.floors);
            f[1] = bozo::fdiv(call.ctx, f[1], bozo::ps2f::fromInt(r[2].uw[0]));
            r[2].ud[0] = 0x42f40000; // 122.0
            f[0] = bozo::fadd(call.ctx, r[2].uw[0], f[1]);
            r[1].ud[0] = 0x1db0000;
            dEnterMenu(call.ram).thumbY = f[0];
        }
        r[2].ud[0] = get(menu.cursor);
        if (r[17].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = get(menu.top);
            if (r[18].ud[0] == r[2].ud[0])
                goto sounded;
        }
        r[4] = {};
        if (call.callGuest(8, kSe, 0x226c80)) // ComMenuSePlay
            return;
    sounded:
        if (down(0x40, 0x226c94))
            return;
    pick:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = get(menu.cursor);
            put(menu.picked, r[2].ud[0]);
            r[2].ud[0] = 2;
            r[1].ud[0] = 0x1db0000;
            menu.mode = 2;
            r[4].ud[0] = 1;
            if (call.callGuest(8, kSe, 0x226cc4))
                return;
        }
    picked:
        if (down(0x20, 0x226cd8))
            return;
    cancel:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 2;
            if (call.callGuest(8, kSe, 0x226cec))
                return;
        }
    out:
        r[2] = r[16];
        call.close(0x70, saves);
    }
    DC_RESUMES(0x226620, 0x22668c, 0x2266a4, 0x2266e4, 0x226700, 0x22671c, 0x22672c, 0x226744, 0x226764, 0x226788,
               0x2267a4, 0x2267b4, 0x2267d4, 0x2267f8, 0x2268f4, 0x226954, 0x2269b8, 0x226a04, 0x226bc0, 0x226c80,
               0x226c94, 0x226cc4, 0x226cd8, 0x226cec);

    // void DrawDunEnterFloorName(int x, int y, int floor, int top, int bottom, int alpha): a floor's row in the
    // dungeon-entry menu, clipped to the list (MenuTextureClip): the dungeon's name (the "kaisou" texture, world.h:
    // dunEnterFloorTexture, its 112 x 28 strip by the dungeon 0x1DA8B80, the second column from the sixth) and the
    // floor's number (DrawMenuNumber), its x by the digits, the dungeon and the language (0x2941E0's offsets, 7 a
    // language); the fifth dungeon's floors by their level (BtGetFloorLevel).
    DC_ROUTINE(0x2283f0, "DrawDunEnterFloorName__Fiiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {22, 0x70}, {21, 0x60}, {20, 0x50},
                                                                     {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto dungeon = [&] {
            r[1].ud[0] = 0x1db0000;
            return static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).dungeon));
        };
        switch (call.from)
        {
        case 0x228490: goto clipped;
        case 0x2284e8: goto number;
        case 0x228508: goto level;
        case 0x228590: goto language;
        case 0x2285b0: goto copy;
        case 0x2285dc: goto offsets;
        case 0x228654: goto out;
        default: break;
        }
        call.open(0x110, saves);
        r[20] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        r[17] = r[7];
        r[16] = r[8];
        r[22] = r[9];
        local(0x104) = r[19].uw[0];
        r[1].ud[0] = sd(r[19].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto out;
        r[2].ud[0] = 0x1c;
        local(0x108) = 0x1c;
        r[21] = {};
        r[3].ud[0] = dungeon();
        local(0x10c) = r[3].uw[0] << 5;
        r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[21].ud[0] = 0x80;
            r[2].ud[0] = sx((r[3].uw[0] - 6) << 5);
            local(0x10c) = r[2].uw[0];
        }
        r[4].ud[0] = sx(call.sp() + 0x104);
        r[5].ud[0] = sx(call.sp() + 0x10c);
        r[6].ud[0] = sx(call.sp() + 0x108);
        r[7] = r[17];
        r[8] = r[16];
        if (call.callGuest(8, 0x22de80, 0x228490)) // MenuTextureClip
            return;
    clipped:
        r[4].ud[0] = sx(local(0x104));
        r[3].ud[0] = sx(local(0x108));
        r[2].ud[0] = sd(sx(r[4].uw[0] + r[3].uw[0])) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(local(0x10c));
            local(0xf0) = r[21].uw[0];
            local(0xf4) = r[2].uw[0];
            r[2].ud[0] = 0x70;
            local(0xf8) = 0x70;
            local(0xfc) = r[3].uw[0];
            local(0xe0) = r[20].uw[0];
            local(0xe4) = r[4].uw[0];
            local(0xe8) = r[2].uw[0];
            local(0xec) = r[3].uw[0];
            r[4].ud[0] = sx(w.dunEnterFloorTexture);
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[6].ud[0] = sx(call.sp() + 0xf0);
            r[7] = r[22];
            if (call.callGuest(8, 0x22cf20, 0x2284e8)) // DrawMenu2DSprite
                return;
        }
    number:
        r[3].ud[0] = dungeon();
        r[2].ud[0] = 5;
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[4].ud[0] = sx(r[18].uw[0] - 1);
            if (call.callGuest(8, 0x1b77c0, 0x228508)) // BtGetFloorLevel
                return;
        }
        else
        {
            goto digits;
        }
    level:
        r[18] = r[2];
    digits:
        r[21] = {};
        r[1].ud[0] = sd(r[18].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] != 0)
            r[21].ud[0] = sx(0xfffffffa);
        r[3].ud[0] = dungeon();
        r[2].ud[0] = 5;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 6;
            if (r[3].ud[0] != r[2].ud[0])
                goto table;
        }
        r[1].ud[0] = sd(r[18].ud[0]) < 10 ? 1 : 0;
        if (r[1].ud[0] != 0)
            r[21].ud[0] = sx(0xfffffff4);
        r[2].ud[0] = sd(r[18].ud[0]) < 10 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[18].ud[0]) < 100 ? 1 : 0;
            if (r[1].ud[0] != 0)
                r[21].ud[0] = sx(0xfffffffa);
        }
        r[2].ud[0] = sd(r[18].ud[0]) < 100 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[21] = {};
            r[2].ud[0] = 6;
            if (r[3].ud[0] == r[2].ud[0])
            {
                if (call.callGuest(8, 0x22ba00, 0x228590)) // GetMenuLangFlag
                    return;
            language:
                r[3].ud[0] = 1;
                if (r[2].ud[0] == r[3].ud[0])
                    r[21].ud[0] = sx(r[21].uw[0] + 4);
            }
        }
    table:
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x2941e0);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[3].ud[0] = 3;
    copy:
        lq(call.ram, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        sq(call.ram, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x2285b0))
                return;
            goto copy;
        }
        r[2].ud[0] = *Ptr<uint8_t>{call.ram, r[5].uw[0]};
        *Ptr<uint8_t>{call.ram, r[4].uw[0]} = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x22ba00, 0x2285dc)) // GetMenuLangFlag
            return;
    offsets:
        r[4].ud[0] = sx(((r[2].uw[0] << 3) - r[2].uw[0]) + call.sp());
        r[3].ud[0] = dungeon();
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[3].uw[0] + r[4].uw[0]) + 0x90)));
        r[20].ud[0] = sx(r[21].uw[0] + (r[20].uw[0] + r[3].uw[0]));
        local(0x104) = r[19].uw[0];
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = sx(0x294220);
        r[7].ud[0] = sx(call.sp() + 0xd0);
        lq(call.ram, r[3].uw[0], &r[3]);
        sq(call.ram, r[7].uw[0], &r[3]);
        r[3].ud[0] = sx(local(0x108));
        r[3].ud[0] = sd(sx(r[19].uw[0] + r[3].uw[0])) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[3].ud[0] != 0)
            goto out;
        *Ptr<uint64_t>{call.ram, call.sp()} = r[22].ud[0];
        r[4] = r[18];
        r[5] = r[20];
        r[6] = r[19];
        r[8].ud[0] = sx(w.dunEnterFloorTexture);
        r[9] = {};
        r[10] = r[17];
        r[11] = r[16];
        if (call.callGuest(8, 0x217fd0, 0x228654)) // DrawMenuNumber
            return;
    out:
        call.close(0x110, saves);
    }
    DC_RESUMES(0x2283f0, 0x228490, 0x2284e8, 0x228508, 0x228590, 0x2285b0, 0x2285dc, 0x228654);

    // void DunEnterBoardWaku(int, int, int): the dungeon entry board's frame drawn.
    DC_ROUTINE(0x227250, "DunEnterBoardWaku__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2272c4: goto L2272c4;
        case 0x22730c: goto L22730c;
        case 0x22735c: goto L22735c;
        case 0x2273ac: goto L2273ac;
        case 0x22741c: goto L22741c;
        case 0x227458: goto L227458;
        case 0x22747c: goto L22747c;
        case 0x227488: goto L227488;
        case 0x2274e8: goto L2274e8;
        case 0x227534: goto L227534;
        case 0x227584: goto L227584;
        case 0x22763c: goto L22763c;
        case 0x22768c: goto L22768c;
        case 0x2276d4: goto L2276d4;
        default: break;
        }
        call.open(0x1b0, saves);
        r[18] = r[4];
        r[17] = r[5];
        r[16] = r[6];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = 0;
        r[3].ud[0] = 0x20;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = 0xf8;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = r[18].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = r[17].uw[0] - 0x1;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[3].uw[0];
        r[2].ud[0] = 0xfa;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[2].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0x70);
        r[6].ud[0] = sx(call.sp() + 0x80);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x2272c4)) // DrawMenu2DSprite
            return;
    L2272c4:
        r[3].ud[0] = 0x20;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[3].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = 0x1b8;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[18].uw[0] + 0x20;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[17].uw[0];
        r[2].ud[0] = 0x1cc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[3].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0x90);
        r[6].ud[0] = sx(call.sp() + 0xa0);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x22730c)) // DrawMenu2DSprite
            return;
    L22730c:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xc0) = 0x1d8;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xc4) = 0;
        r[3].ud[0] = 0x28;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xc8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xcc) = 0xf8;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xb0) = r[18].uw[0] + 0x1ec;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xb4) = r[17].uw[0] - 0x1;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xb8) = r[3].uw[0];
        r[2].ud[0] = 0xfa;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xbc) = r[2].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0xb0);
        r[6].ud[0] = sx(call.sp() + 0xc0);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x22735c)) // DrawMenu2DSprite
            return;
    L22735c:
        r[3].ud[0] = 0x20;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xe0) = r[3].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xe4) = 0xd8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xe8) = 0x1b8;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xec) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xd0) = r[18].uw[0] + 0x20;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xd4) = r[17].uw[0] + 0xd9;
        r[2].ud[0] = 0x1cc;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xd8) = r[2].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xdc) = r[3].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0xd0);
        r[6].ud[0] = sx(call.sp() + 0xe0);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x2273ac)) // DrawMenu2DSprite
            return;
    L2273ac:
        r[1].ud[0] = 0x1db0000;
        r[21].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).floors));
        r[1].ud[0] = sd(r[21].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[21].ud[0] = 5;
        }
        r[19].ud[0] = sx(r[18].uw[0] + 0x1fc);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).top));
        f[2] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x42d80000u, bozo::ps2f::fromInt(r[2].uw[0])), bozo::ps2f::fromInt(r[21].uw[0]));
        r[2].ud[0] = 0x42000000;
        f[1] = r[2].uw[0];
        f[0] = bozo::fadd(call.ctx, f[1], bozo::ps2f::fromInt(r[17].uw[0]));
        f[12] = bozo::fadd(call.ctx, f[0], f[2]);
        if (call.callGuest(8, 0x1110b0, 0x22741c)) // fptosi
            return;
    L22741c:
        r[1].ud[0] = 0x1db0000;
        f[2] = dEnterMenu(call.ram).thumbY;
        f[1] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[2].uw[0]), f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = bozo::fdiv(call.ctx, f[1], r[2].uw[0]);
        f[12] = bozo::fadd(call.ctx, f[2], f[0]);
        r[1].ud[0] = 0x1db0000;
        dEnterMenu(call.ram).thumbY = f[12];
        if (call.callGuest(8, 0x1110b0, 0x227458)) // fptosi
            return;
    L227458:
        r[20] = r[2];
        r[2].ud[0] = 0x44070000;
        f[1] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(r[21].uw[0]);
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x22747c)) // fptosi
            return;
    L22747c:
        r[21] = r[2];
        goto L22748c;
        for (;;)
        {
        L227488:
            r[21].ud[0] = sx(r[21].uw[0] - 0x1);
        L22748c:
            r[3].ud[0] = sx(r[17].uw[0] + 0x98);
            r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(r[20].uw[0] + (r[21].uw[0] + 0x8))) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x227488))
                return;
        }
        r[2].ud[0] = 0x60;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x100) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x104) = r[2].uw[0];
        r[3].ud[0] = 8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x108) = r[3].uw[0];
        r[2].ud[0] = 4;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x10c) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xf0) = r[19].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xf4) = r[20].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xf8) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xfc) = r[2].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0xf0);
        r[6].ud[0] = sx(call.sp() + 0x100);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x2274e8)) // DrawMenu2DSprite
            return;
    L2274e8:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x120) = 0x60;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x124) = 0x64;
        r[3].ud[0] = 8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x128) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x12c) = 4;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x110) = r[19].uw[0];
        r[2].ud[0] = sx(r[20].uw[0] + 0x4);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x114) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x118) = r[3].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x11c) = r[21].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = sx(call.sp() + 0x120);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x227534)) // DrawMenu2DSprite
            return;
    L227534:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = 0x60;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = 0x68;
        r[4].ud[0] = 8;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = r[4].uw[0];
        r[3].ud[0] = 4;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = r[3].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = r[19].uw[0];
        r[2].ud[0] = sx((r[20].uw[0] + r[21].uw[0]) + 0x4);
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = r[4].uw[0];
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = r[3].uw[0];
        r[4].ud[0] = sx(w.dunEnterTexture);
        r[5].ud[0] = sx(call.sp() + 0x130);
        r[6].ud[0] = sx(call.sp() + 0x140);
        r[7] = r[16];
        if (call.callGuest(8, 0x22cf20, 0x227584)) // DrawMenu2DSprite
            return;
    L227584:
        r[19].ud[0] = sx(r[18].uw[0] + 0x28);
        r[20].ud[0] = sx(r[17].uw[0] - 0x14);
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).dungeon));
        r[3] = r[5];
        r[1].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = 5;
        }
        r[2].ud[0] = 3;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        if (r[2].ud[0] == 0)
        {
            call.ctx->pc = 0x2275b8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[2].ud[0] = call.ctx->lo;
        r[4].ud[0] = sx(r[2].uw[0] << 8);
        r[2].ud[0] = 3;
        bozo::div(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
        r[3].ud[0] = call.ctx->hi;
        r[3].ud[0] = sx((((r[3].uw[0] << 2) + r[3].uw[0]) << 3) + 0x100);
        r[2].ud[0] = 6;
        if (r[5].ud[0] == r[2].ud[0])
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x160) = 0x20;
            r[3].ud[0] = 0x80;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x164) = r[3].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x168) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x16c) = 0x24;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = r[19].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = r[3].uw[0];
            r[2].ud[0] = 0x23;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[2].uw[0];
            r[4].ud[0] = sx(w.dunEnterTexture);
            r[5].ud[0] = sx(call.sp() + 0x150);
            r[6].ud[0] = sx(call.sp() + 0x160);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x22763c)) // DrawMenu2DSprite
                return;
        L22763c:
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = 0x20;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = 0xa4;
            r[3].ud[0] = 0x80;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = 0x24;
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x170) = r[19].uw[0] + 0x80;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x174) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x178) = r[3].uw[0];
            r[2].ud[0] = 0x23;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x17c) = r[2].uw[0];
            r[4].ud[0] = sx(w.dunEnterTexture);
            r[5].ud[0] = sx(call.sp() + 0x170);
            r[6].ud[0] = sx(call.sp() + 0x180);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x22768c)) // DrawMenu2DSprite
                return;
        L22768c:
        }
        else
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1a0) = r[4].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1a4) = r[3].uw[0];
            r[3].ud[0] = 0x100;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1a8) = r[3].uw[0];
            r[2].ud[0] = 0x28;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ac) = r[2].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x190) = r[19].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x194) = r[20].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x198) = r[3].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x19c) = r[2].uw[0];
            r[4].ud[0] = sx(w.dunEnterTexture);
            r[5].ud[0] = sx(call.sp() + 0x190);
            r[6].ud[0] = sx(call.sp() + 0x1a0);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x2276d4)) // DrawMenu2DSprite
                return;
        }
    L2276d4:
        call.close(0x1b0, saves);
    }
    DC_RESUMES(0x227250, 0x2272c4, 0x22730c, 0x22735c, 0x2273ac, 0x22741c, 0x227458, 0x22747c, 0x227488, 0x2274e8,
               0x227534, 0x227584, 0x22763c, 0x22768c, 0x2276d4);

    // void DunEnterBoard(int, int, int): the dungeon entry board drawn: the floors, the monsters left, the Atla got.
    DC_ROUTINE(0x227700, "DunEnterBoard__Fiii", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
                                                                    {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x2277a0: goto L2277a0;
        case 0x2277d0: goto L2277d0;
        case 0x227800: goto L227800;
        case 0x227848: goto L227848;
        case 0x227894: goto L227894;
        case 0x2278d4: goto L2278d4;
        case 0x2278a0: goto L2278a0;
        case 0x22791c: goto L22791c;
        case 0x2279a8: goto L2279a8;
        case 0x2279e8: goto L2279e8;
        case 0x227a18: goto L227a18;
        case 0x227a60: goto L227a60;
        case 0x227a94: goto L227a94;
        case 0x227a24: goto L227a24;
        case 0x227acc: goto L227acc;
        case 0x227afc: goto L227afc;
        case 0x227b48: goto L227b48;
        case 0x227bd0: goto L227bd0;
        case 0x227c28: goto L227c28;
        case 0x227c6c: goto L227c6c;
        case 0x227d04: goto L227d04;
        case 0x227cb8: goto L227cb8;
        case 0x227d80: goto L227d80;
        case 0x227d34: goto L227d34;
        case 0x227944: goto L227944;
        case 0x227dcc: goto L227dcc;
        case 0x227ddc: goto L227ddc;
        case 0x227e60: goto L227e60;
        case 0x227df0: goto L227df0;
        case 0x227e88: goto L227e88;
        default: break;
        }
        call.open(0x260, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        DC_MEMBER(DunEnterBoardFrame, x, call.ram, call.sp() + 0x13c) = r[4].uw[0];
        r[30] = r[5];
        r[21] = r[6];
        f[0] = r[4].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        r[22].ud[0] = sx(r[30].uw[0] + 0x19);
        r[17].ud[0] = sx(r[30].uw[0] + 0xef);
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).floors));
        r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L227764;
    L227764:
        r[6].ud[0] = sx(r[30].uw[0] + 0x1c);
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).top));
        r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
        r[16].ud[0] = sx(r[6].uw[0] - r[2].uw[0]);
        f[1] = bozo::ps2f::fromInt(r[16].uw[0]);
        r[1].ud[0] = 0x1db0000;
        f[0] = dEnterMenu(call.ram).listY;
        f[12] = bozo::fsub(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x2277a0)) // fptosi
            return;
    L2277a0:
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 2));
        f[1] = bozo::ps2f::fromInt(r[3].uw[0]);
        r[1].ud[0] = 0x1db0000;
        f[0] = bozo::fadd(call.ctx, dEnterMenu(call.ram).listY, f[1]);
        r[1].ud[0] = 0x1db0000;
        dEnterMenu(call.ram).listY = f[0];
        r[4] = r[2];
        if (call.callGuest(8, 0x1001c8, 0x2277d0)) // abs
            return;
    L2277d0:
        r[1].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            f[0] = bozo::ps2f::fromInt(r[16].uw[0]);
            r[1].ud[0] = 0x1db0000;
            dEnterMenu(call.ram).listY = f[0];
        }
        r[1].ud[0] = 0x1db0000;
        f[12] = dEnterMenu(call.ram).listY;
        if (call.callGuest(8, 0x1110b0, 0x227800)) // fptosi
            return;
    L227800:
        r[16] = r[2];
        r[2].ud[0] = 0x20;
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x140) = r[2].uw[0];
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x144) = r[2].uw[0];
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x148) = 0x28;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x14c) = 7;
        r[18].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(((r[21].uw[0] << 2) + r[21].uw[0]) << 4) >> 7));
        r[2].ud[0] = 0x42000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fadd(call.ctx, f[0], f[20]);
        if (call.callGuest(8, 0x1110b0, 0x227848)) // fptosi
            return;
    L227848:
        r[19] = r[2];
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).top));
        if (r[2].ud[0] == 0)
        {
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x180) = r[19].uw[0] - 0xa;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x184) = 0x73;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x188) = 0xa;
            r[2].ud[0] = 3;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x18c) = r[2].uw[0];
            r[4].ud[0] = sx(w.dunEnterTexture);
            r[5].ud[0] = sx(call.sp() + 0x180);
            r[6].ud[0] = sx(call.sp() + 0x140);
            r[7] = r[18];
            if (call.callGuest(8, 0x22cf20, 0x227894)) // DrawMenu2DSprite
                return;
        L227894:
            r[20] = {};
            goto L2278dc;
            for (;;)
            {
            L2278a0:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x190) = r[19].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x194) = 0x73;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x198) = 0x28;
                r[2].ud[0] = 3;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x19c) = r[2].uw[0];
                r[4].ud[0] = sx(w.dunEnterTexture);
                r[5].ud[0] = sx(call.sp() + 0x190);
                r[6].ud[0] = sx(call.sp() + 0x140);
                r[7] = r[18];
                if (call.callGuest(8, 0x22cf20, 0x2278d4)) // DrawMenu2DSprite
                    return;
            L2278d4:
                r[19].ud[0] = sx(r[19].uw[0] + 0x28);
                r[20].ud[0] = sx(r[20].uw[0] + 0x1);
            L2278dc:
                r[2].ud[0] = sd(r[20].ud[0]) < 11 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x2278a0))
                    return;
            }
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1a0) = r[19].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1a4) = 0x73;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1a8) = 0xa;
            r[2].ud[0] = 3;
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ac) = r[2].uw[0];
            r[4].ud[0] = sx(w.dunEnterTexture);
            r[5].ud[0] = sx(call.sp() + 0x1a0);
            r[6].ud[0] = sx(call.sp() + 0x140);
            r[7] = r[18];
            if (call.callGuest(8, 0x22cf20, 0x22791c)) // DrawMenu2DSprite
                return;
        }
    L22791c:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).dungeon));
        r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto L227930;
    L227930:
        r[2].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, x, call.ram, call.sp() + 0x13c));
        r[23].ud[0] = sx(r[2].uw[0] + 0x20);
        r[19] = {};
        goto L227db0;
    L227944:
        DC_MEMBER(DunEnterBoardFrame, clipV, call.ram, call.sp() + 0x254) = 0x20;
        r[2].ud[0] = 0x28;
        DC_MEMBER(DunEnterBoardFrame, clipHeight, call.ram, call.sp() + 0x258) = r[2].uw[0];
        DC_MEMBER(DunEnterBoardFrame, clipY, call.ram, call.sp() + 0x25c) = r[16].uw[0];
        f[0] = r[23].uw[0];
        f[20] = bozo::ps2f::fromInt(f[0]);
        r[1].ud[0] = sd(r[16].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[16].uw[0] + 0x28);
            r[1].ud[0] = sd(r[22].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[16].ud[0] = sx(r[16].uw[0] + 0x28);
            }
            else
            {
                r[4].ud[0] = sx(call.sp() + 0x25c);
                r[5].ud[0] = sx(call.sp() + 0x254);
                r[6].ud[0] = sx(call.sp() + 0x258);
                r[7] = r[22];
                r[8] = r[17];
                if (call.callGuest(8, 0x22de80, 0x2279a8)) // MenuTextureClip
                    return;
            L2279a8:
                r[20].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipHeight, call.ram, call.sp() + 0x258));
                r[3].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipV, call.ram, call.sp() + 0x254));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x150) = 0x20;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x154) = r[3].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x158) = 0xa;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x15c) = r[20].uw[0];
                DC_MEMBER(DunEnterBoardFrame, firstClipY, call.ram, call.sp() + 0xe0) = DC_MEMBER(DunEnterBoardFrame, clipY, call.ram, call.sp() + 0x25c);
                r[2].ud[0] = 0x41200000;
                f[0] = r[2].uw[0];
                f[12] = bozo::fsub(call.ctx, f[20], f[0]);
                if (call.callGuest(8, 0x1110b0, 0x2279e8)) // fptosi
                    return;
            L2279e8:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1b0) = r[2].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1b4) = DC_MEMBER(DunEnterBoardFrame, firstClipY, call.ram, call.sp() + 0xe0);
                r[2].ud[0] = 0xa;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1b8) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1bc) = r[20].uw[0];
                r[4].ud[0] = sx(w.dunEnterTexture);
                r[5].ud[0] = sx(call.sp() + 0x1b0);
                r[6].ud[0] = sx(call.sp() + 0x150);
                r[7] = r[18];
                if (call.callGuest(8, 0x22cf20, 0x227a18)) // DrawMenu2DSprite
                    return;
            L227a18:
                r[20] = {};
                goto L227aa8;
                for (;;)
                {
                L227a24:
                    DC_MEMBER(DunEnterBoardFrame, secondClipHeight, call.ram, call.sp() + 0xf0) = DC_MEMBER(DunEnterBoardFrame, clipHeight, call.ram, call.sp() + 0x258);
                    r[3].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipV, call.ram, call.sp() + 0x254));
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1d0) = 0x20;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1d4) = r[3].uw[0];
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1d8) = 0x28;
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1dc) = DC_MEMBER(DunEnterBoardFrame, secondClipHeight, call.ram, call.sp() + 0xf0);
                    r[2].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipY, call.ram, call.sp() + 0x25c));
                    DC_MEMBER(DunEnterBoardFrame, secondClipY, call.ram, call.sp() + 0x100) = r[2].uw[0];
                    f[12] = f[20];
                    if (call.callGuest(8, 0x1110b0, 0x227a60)) // fptosi
                        return;
                L227a60:
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1c0) = r[2].uw[0];
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1c4) = DC_MEMBER(DunEnterBoardFrame, secondClipY, call.ram, call.sp() + 0x100);
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1c8) = 0x28;
                    r[2].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, secondClipHeight, call.ram, call.sp() + 0xf0));
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1cc) = r[2].uw[0];
                    r[4].ud[0] = sx(w.dunEnterTexture);
                    r[5].ud[0] = sx(call.sp() + 0x1c0);
                    r[6].ud[0] = sx(call.sp() + 0x1d0);
                    r[7] = r[18];
                    if (call.callGuest(8, 0x22cf20, 0x227a94)) // DrawMenu2DSprite
                        return;
                L227a94:
                    r[2].ud[0] = 0x42200000;
                    f[0] = r[2].uw[0];
                    f[20] = bozo::fadd(call.ctx, f[20], f[0]);
                    r[20].ud[0] = sx(r[20].uw[0] + 0x1);
                L227aa8:
                    r[2].ud[0] = sd(r[20].ud[0]) < 12 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        break;
                    if (call.checkpoint(32, 0x227a24))
                        return;
                }
                r[20].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipHeight, call.ram, call.sp() + 0x258));
                r[2].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipY, call.ram, call.sp() + 0x25c));
                DC_MEMBER(DunEnterBoardFrame, thirdClipY, call.ram, call.sp() + 0x110) = r[2].uw[0];
                f[12] = f[20];
                if (call.callGuest(8, 0x1110b0, 0x227acc)) // fptosi
                    return;
            L227acc:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1e0) = r[2].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1e4) = DC_MEMBER(DunEnterBoardFrame, thirdClipY, call.ram, call.sp() + 0x110);
                r[2].ud[0] = 0xa;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1e8) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1ec) = r[20].uw[0];
                r[4].ud[0] = sx(w.dunEnterTexture);
                r[5].ud[0] = sx(call.sp() + 0x1e0);
                r[6].ud[0] = sx(call.sp() + 0x150);
                r[7] = r[18];
                if (call.callGuest(8, 0x22cf20, 0x227afc)) // DrawMenu2DSprite
                    return;
            L227afc:
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).floors));
                r[2].ud[0] = sx(r[2].uw[0] - 0x1);
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[19].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[16].ud[0] = sx(r[16].uw[0] + 0x28);
                    goto L227dac;
                }
                r[2].ud[0] = sx(r[16].uw[0] + 0x4);
                DC_MEMBER(DunEnterBoardFrame, clipY, call.ram, call.sp() + 0x25c) = r[2].uw[0];
                r[6].ud[0] = sx(r[19].uw[0] + 0x1);
                r[4] = r[23];
                r[5].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipY, call.ram, call.sp() + 0x25c));
                r[7] = r[22];
                r[8] = r[17];
                r[9] = r[21];
                if (call.callGuest(8, 0x2283f0, 0x227b48)) // DrawDunEnterFloorName
                    return;
            L227b48:
                r[1].ud[0] = 0x1db0000;
                r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).dungeon));
                r[3].ud[0] = sx(r[5].uw[0] << 2);
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = sx(0x294150u + r[3].uw[0]);
                r[2].ud[0] = sx(DC_ELEMENT(DunFloorCounts, counts, call.ram, r[2].uw[0]) - 0x1);
                if (r[19].ud[0] == r[2].ud[0])
                {
                    r[2].ud[0] = 0x290000;
                    r[2].ud[0] = 0x2941c0;
                    r[4].ud[0] = sx(call.sp() + 0x160);
                    lq(call.ram, r[2].uw[0], &r[3]);
                    r[2].ud[0] = dunEnterBoardInit(call.ram).dword10;
                    sq(call.ram, r[4].uw[0], &r[3]);
                    dword(call, r[4].uw[0] + 0x10) = r[2].ud[0];
                    r[20].ud[0] = sx(r[23].uw[0] + 0x82);
                    DC_MEMBER(DunEnterBoardFrame, clipY, call.ram, call.sp() + 0x25c) = r[16].uw[0] + 0x6;
                    DC_MEMBER(DunEnterBoardFrame, clipHeight, call.ram, call.sp() + 0x258) = 0x18;
                    r[2].ud[0] = sx((((r[5].uw[0] << 1) + r[5].uw[0]) << 3) + 0x20);
                    DC_MEMBER(DunEnterBoardFrame, clipV, call.ram, call.sp() + 0x254) = r[2].uw[0];
                    r[4].ud[0] = sx(call.sp() + 0x25c);
                    r[5].ud[0] = sx(call.sp() + 0x254);
                    r[6].ud[0] = sx(call.sp() + 0x258);
                    r[7] = r[22];
                    r[8] = r[17];
                    if (call.callGuest(8, 0x22de80, 0x227bd0)) // MenuTextureClip
                        return;
                L227bd0:
                    r[5].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipY, call.ram, call.sp() + 0x25c));
                    r[1].ud[0] = sd(r[5].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                    if (r[1].ud[0] == 0)
                        goto L227da8;
                    r[4].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipHeight, call.ram, call.sp() + 0x258));
                    r[3].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipV, call.ram, call.sp() + 0x254));
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x200) = 0xfc;
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x204) = r[3].uw[0];
                    r[2].ud[0] = 0xdc;
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x208) = r[2].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x20c) = r[4].uw[0];
                    DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x1f0) = r[20].uw[0];
                    DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x1f4) = r[5].uw[0];
                    DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x1f8) = r[2].uw[0];
                    DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x1fc) = r[4].uw[0];
                    r[4].ud[0] = sx(w.dunEnterTexture);
                    r[5].ud[0] = sx(call.sp() + 0x1f0);
                    r[6].ud[0] = sx(call.sp() + 0x200);
                    r[7] = r[21];
                    if (call.callGuest(8, 0x22cf20, 0x227c28)) // DrawMenu2DSprite
                        return;
                L227c28:
                }
                else
                {
                    r[1].ud[0] = sd(r[5].ud[0]) < 6 ? 1 : 0;
                    if (r[1].ud[0] != 0)
                    {
                        r[20].ud[0] = sx(r[23].uw[0] + 0x72);
                        DC_MEMBER(DunEnterBoardFrame, clipY, call.ram, call.sp() + 0x25c) = r[16].uw[0];
                        r[2].ud[0] = 0x20;
                        DC_MEMBER(DunEnterBoardFrame, clipHeight, call.ram, call.sp() + 0x258) = r[2].uw[0];
                        DC_MEMBER(DunEnterBoardFrame, clipV, call.ram, call.sp() + 0x254) = r[2].uw[0];
                        r[7].ud[0] = sx(r[22].uw[0] - 0xa);
                        r[4].ud[0] = sx(call.sp() + 0x25c);
                        r[5].ud[0] = sx(call.sp() + 0x254);
                        r[6].ud[0] = sx(call.sp() + 0x258);
                        r[8] = r[17];
                        if (call.callGuest(8, 0x22de80, 0x227c6c)) // MenuTextureClip
                            return;
                    L227c6c:
                        r[2].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipY, call.ram, call.sp() + 0x25c));
                        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                        if (r[1].ud[0] != 0)
                        {
                            r[2].ud[0] = 0x1db0000;
                            r[2].ud[0] = sx(0x1da8b91u + r[19].uw[0]);
                            r[3].ud[0] = DC_ELEMENT(DEnterMenu, maxAtla, call.ram, r[2].uw[0]);
                            r[2].ud[0] = 0x1db0000;
                            r[2].ud[0] = sx(0x1da8bf5u + r[19].uw[0]);
                            DC_MEMBER(DunEnterBoardFrame, atlaFound, call.ram, call.sp() + 0x120) = r[2].uw[0];
                            r[2].ud[0] = DC_ELEMENT(DEnterMenu, atla, call.ram, DC_MEMBER(DunEnterBoardFrame, atlaFound, call.ram, call.sp() + 0x120));
                            r[2].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
                            DC_MEMBER(DunEnterBoardFrame, atlaLeft, call.ram, call.sp() + 0xb0) = r[2].uw[0];
                            DC_MEMBER(DunEnterBoardFrame, atlaIcon, call.ram, call.sp() + 0xc0) = 0;
                            goto L227d14;
                            for (;;)
                            {
                            L227cb8:
                                r[4].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipHeight, call.ram, call.sp() + 0x258));
                                r[3].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipV, call.ram, call.sp() + 0x254));
                                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x220) = 0x48;
                                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x224) = r[3].uw[0];
                                r[2].ud[0] = 0x20;
                                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x228) = r[2].uw[0];
                                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x22c) = r[4].uw[0];
                                r[3].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipY, call.ram, call.sp() + 0x25c));
                                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x210) = r[20].uw[0];
                                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x214) = r[3].uw[0];
                                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x218) = r[2].uw[0];
                                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x21c) = r[4].uw[0];
                                r[4].ud[0] = sx(w.dunEnterTexture);
                                r[5].ud[0] = sx(call.sp() + 0x210);
                                r[6].ud[0] = sx(call.sp() + 0x220);
                                r[7] = r[21];
                                if (call.callGuest(8, 0x22cf20, 0x227d04)) // DrawMenu2DSprite
                                    return;
                            L227d04:
                                r[20].ud[0] = sx(r[20].uw[0] + 0x1a);
                                r[2].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, atlaIcon, call.ram, call.sp() + 0xc0) + 0x1);
                                DC_MEMBER(DunEnterBoardFrame, atlaIcon, call.ram, call.sp() + 0xc0) = r[2].uw[0];
                            L227d14:
                                r[3].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, atlaIcon, call.ram, call.sp() + 0xc0));
                                r[2].ud[0] = sd(r[3].ud[0]) < sd(sx(DC_MEMBER(DunEnterBoardFrame, atlaLeft, call.ram, call.sp() + 0xb0))) ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x227cb8))
                                    return;
                            }
                            DC_MEMBER(DunEnterBoardFrame, foundIcon, call.ram, call.sp() + 0xd0) = 0;
                            goto L227d90;
                            for (;;)
                            {
                            L227d34:
                                r[4].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipHeight, call.ram, call.sp() + 0x258));
                                r[3].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipV, call.ram, call.sp() + 0x254));
                                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x240) = 0x68;
                                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x244) = r[3].uw[0];
                                r[2].ud[0] = 0x20;
                                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x248) = r[2].uw[0];
                                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x24c) = r[4].uw[0];
                                r[3].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, clipY, call.ram, call.sp() + 0x25c));
                                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x230) = r[20].uw[0];
                                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x234) = r[3].uw[0];
                                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x238) = r[2].uw[0];
                                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x23c) = r[4].uw[0];
                                r[4].ud[0] = sx(w.dunEnterTexture);
                                r[5].ud[0] = sx(call.sp() + 0x230);
                                r[6].ud[0] = sx(call.sp() + 0x240);
                                r[7] = r[21];
                                if (call.callGuest(8, 0x22cf20, 0x227d80)) // DrawMenu2DSprite
                                    return;
                            L227d80:
                                r[20].ud[0] = sx(r[20].uw[0] + 0x1a);
                                r[2].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, foundIcon, call.ram, call.sp() + 0xd0) + 0x1);
                                DC_MEMBER(DunEnterBoardFrame, foundIcon, call.ram, call.sp() + 0xd0) = r[2].uw[0];
                            L227d90:
                                r[3].ud[0] = byte(call, DC_MEMBER(DunEnterBoardFrame, atlaFound, call.ram, call.sp() + 0x120));
                                r[2].ud[0] = sd(sx(DC_MEMBER(DunEnterBoardFrame, foundIcon, call.ram, call.sp() + 0xd0))) < sd(r[3].ud[0]) ? 1 : 0;
                                if (r[2].ud[0] == 0)
                                    break;
                                if (call.checkpoint(32, 0x227d34))
                                    return;
                            }
                        }
                    }
                }
            L227da8:
                r[16].ud[0] = sx(r[16].uw[0] + 0x28);
            }
        L227dac:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L227db0:
            r[2].ud[0] = sd(r[19].ud[0]) < 100 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x227944))
                    return;
                goto L227944;
            }
        }
        r[2].ud[0] = sx(w.dunEnterTexture);
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(CTexture, group, call.ram, r[2].uw[0])));
        if (call.callGuest(8, 0x22d0e0, 0x227dcc)) // MenuTextureReload
            return;
    L227dcc:
        r[1].ud[0] = 0x1db0000;
        f[12] = dEnterMenu(call.ram).listY;
        if (call.callGuest(8, 0x1110b0, 0x227ddc)) // fptosi
            return;
    L227ddc:
        r[16] = r[2];
        r[16].ud[0] = sx(r[16].uw[0] - 0x1);
        r[18] = {};
        goto L227e68;
    L227df0:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).dungeon));
        r[3].ud[0] = sx(r[2].uw[0] << 2);
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x294150u + r[3].uw[0]);
        r[2].ud[0] = sx(DC_ELEMENT(DunFloorCounts, counts, call.ram, r[2].uw[0]) - 0x1);
        if (r[18].ud[0] != r[2].ud[0])
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).floors));
            r[2].ud[0] = sd(sx(r[2].uw[0] - 0x1)) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
            {
                r[2].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, x, call.ram, call.sp() + 0x13c));
                r[5].ud[0] = sx(r[2].uw[0] + 0x16e);
                r[1].ud[0] = sd(r[16].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[4] = r[18];
                    r[6] = r[16];
                    r[7] = r[22];
                    r[8] = r[17];
                    r[9] = r[21];
                    if (call.callGuest(8, 0x228020, 0x227e60)) // DrawGetAtoraNumBoard
                        return;
                }
            L227e60:
                r[16].ud[0] = sx(r[16].uw[0] + 0x28);
            }
            r[18].ud[0] = sx(r[18].uw[0] + 0x1);
        L227e68:
            r[2].ud[0] = sd(r[18].ud[0]) < 100 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x227df0))
                    return;
                goto L227df0;
            }
        }
        r[4].ud[0] = sx(DC_MEMBER(DunEnterBoardFrame, x, call.ram, call.sp() + 0x13c));
        r[5] = r[30];
        r[6] = r[21];
        if (call.callGuest(8, 0x227250, 0x227e88)) // DunEnterBoardWaku
            return;
    L227e88:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x260, saves);
    }
    DC_RESUMES(0x227700, 0x2277a0, 0x2277d0, 0x227800, 0x227848, 0x227894, 0x2278d4, 0x2278a0, 0x22791c, 0x2279a8,
               0x2279e8, 0x227a18, 0x227a60, 0x227a94, 0x227a24, 0x227acc, 0x227afc, 0x227b48, 0x227bd0, 0x227c28,
               0x227c6c, 0x227d04, 0x227cb8, 0x227d80, 0x227d34, 0x227944, 0x227dcc, 0x227ddc, 0x227e60, 0x227df0,
               0x227e88);

    // void DrawEnemyNum(int, int, int, int, int, int): a number drawn with the board's digits.
    DC_ROUTINE(0x227ec0, "DrawEnemyNum__Fiiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x80}, {23, 0x70}, {22, 0x60}, {21, 0x50},
                                                                    {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x227f0c: goto L227f0c;
        case 0x227f70: goto L227f70;
        case 0x227fbc: goto L227fbc;
        case 0x227f18: goto L227f18;
        default: break;
        }
        call.open(0xc0, saves);
        r[21] = r[4];
        r[20] = r[5];
        r[19] = r[6];
        r[18] = r[7];
        r[17] = r[8];
        r[22] = r[9];
        r[4] = r[17];
        if (call.callGuest(8, 0x22df00, 0x227f0c)) // GetNumberKeta
            return;
    L227f0c:
        r[16] = r[2];
        goto L227fd8;
        for (;;)
        {
        L227f18:
            DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4) = r[20].uw[0];
            r[2].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[2].uw[0]);
            r[3].ud[0] = call.ctx->hi;
            r[21].ud[0] = sx(r[21].uw[0] - 0xb);
            r[23].ud[0] = sx((((r[3].uw[0] << 1) + r[3].uw[0]) << 2) + 0x20);
            DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xb8) = 0x48;
            r[2].ud[0] = 0xc;
            DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xbc) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0xb4);
            r[5].ud[0] = sx(call.sp() + 0xb8);
            r[6].ud[0] = sx(call.sp() + 0xbc);
            r[7] = r[19];
            r[8] = r[18];
            if (call.callGuest(8, 0x22de80, 0x227f70)) // MenuTextureClip
                return;
        L227f70:
            r[3].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xbc));
            r[2].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xb8));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = r[23].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[2].uw[0];
            r[2].ud[0] = 0xc;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[3].uw[0];
            r[4].ud[0] = sx(r[3].uw[0] - 0x1);
            r[3].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[3].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[4].uw[0];
            r[4].ud[0] = sx(w.dunEnterTexture);
            r[5].ud[0] = sx(call.sp() + 0x90);
            r[6].ud[0] = sx(call.sp() + 0xa0);
            r[7] = r[22];
            if (call.callGuest(8, 0x22cf20, 0x227fbc)) // DrawMenu2DSprite
                return;
        L227fbc:
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[17].uw[0], r[3].uw[0]);
            if (r[3].ud[0] == 0)
            {
                call.ctx->pc = 0x227fcc; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[17].ud[0] = call.ctx->lo;
            r[16].ud[0] = sx(r[16].uw[0] - 0x1);
        L227fd8:
            r[3].ud[0] = sd(r[0].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x227f18))
                return;
        }
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x227ec0, 0x227f0c, 0x227f70, 0x227fbc, 0x227f18);

    // void DrawGetAtoraNumBoard(int, int, int, int, int, int): the Atla got on a floor drawn.
    DC_ROUTINE(0x228020, "DrawGetAtoraNumBoard__Fiiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2280a4: goto L2280a4;
        case 0x2280f0: goto L2280f0;
        case 0x228130: goto L228130;
        case 0x228164: goto L228164;
        case 0x2281b0: goto L2281b0;
        case 0x228208: goto L228208;
        case 0x228240: goto L228240;
        default: break;
        }
        call.open(0xc0, saves);
        r[16] = r[4];
        r[21] = r[5];
        r[20] = r[6];
        r[19] = r[7];
        r[18] = r[8];
        r[17] = r[9];
        DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4) = r[20].uw[0];
        DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xb8) = 0x20;
        DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xbc) = 0x24;
        r[3].ud[0] = sx(r[20].uw[0] + 0x24);
        r[1].ud[0] = sd(r[19].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
            goto L228088;
        r[1].ud[0] = sd(r[20].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
        L228088:
        }
        else
        {
            r[4].ud[0] = sx(call.sp() + 0xb4);
            r[5].ud[0] = sx(call.sp() + 0xb8);
            r[6].ud[0] = sx(call.sp() + 0xbc);
            if (call.callGuest(8, 0x22de80, 0x2280a4)) // MenuTextureClip
                return;
        L2280a4:
            r[4].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xbc));
            r[3].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xb8));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x80) = 0x88;
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x84) = r[3].uw[0];
            r[2].ud[0] = 0x2b;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x88) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x8c) = r[4].uw[0];
            r[3].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = r[21].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = r[3].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = r[4].uw[0];
            r[4].ud[0] = sx(w.dunEnterTexture);
            r[5].ud[0] = sx(call.sp() + 0x70);
            r[6].ud[0] = sx(call.sp() + 0x80);
            r[7] = r[17];
            if (call.callGuest(8, 0x22cf20, 0x2280f0)) // DrawMenu2DSprite
                return;
        L2280f0:
            DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4) = r[20].uw[0] + 0x8;
            r[2].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(0x1da8bf5u + r[16].uw[0]);
            r[8].ud[0] = DC_ELEMENT(DEnterMenu, atla, call.ram, r[2].uw[0]);
            r[5].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4));
            r[1].ud[0] = sd(r[19].ud[0]) < sd(r[5].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[21].uw[0] + 0x5);
                r[6] = r[19];
                r[7] = r[18];
                r[9] = r[17];
                if (call.callGuest(8, 0x228270, 0x228130)) // DrawDunNumberClip
                    return;
            }
        L228130:
            DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4) = r[20].uw[0] + 0x10;
            r[2].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(0x1da8b91u + r[16].uw[0]);
            r[8].ud[0] = DC_ELEMENT(DEnterMenu, maxAtla, call.ram, r[2].uw[0]);
            r[4].ud[0] = sx(r[21].uw[0] + 0x1b);
            r[5].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4));
            r[6] = r[19];
            r[7] = r[18];
            r[9] = r[17];
            if (call.callGuest(8, 0x228270, 0x228164)) // DrawDunNumberClip
                return;
        L228164:
            r[3].ud[0] = sx(r[16].uw[0] << 1);
            r[2].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(0x1da8c5au + r[3].uw[0]);
            r[16].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(DEnterMenu, kills, call.ram, r[2].uw[0])));
            r[21].ud[0] = sx(r[21].uw[0] + 0x36);
            DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4) = r[20].uw[0] + 0x1;
            DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xb8) = 0x20;
            r[2].ud[0] = 0x23;
            DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xbc) = r[2].uw[0];
            r[4].ud[0] = sx(call.sp() + 0xb4);
            r[5].ud[0] = sx(call.sp() + 0xb8);
            r[6].ud[0] = sx(call.sp() + 0xbc);
            r[7] = r[19];
            r[8] = r[18];
            if (call.callGuest(8, 0x22de80, 0x2281b0)) // MenuTextureClip
                return;
        L2281b0:
            r[5].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4));
            r[1].ud[0] = sd(r[5].ud[0]) < sd(r[18].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0xbc));
                r[3].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0xb8));
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0xa0) = 0xb3;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0xa4) = r[3].uw[0];
                r[2].ud[0] = 0x1e;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0xa8) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0xac) = r[4].uw[0];
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x90) = r[21].uw[0];
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x94) = r[5].uw[0];
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x98) = r[2].uw[0];
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x9c) = r[4].uw[0];
                r[4].ud[0] = sx(w.dunEnterTexture);
                r[5].ud[0] = sx(call.sp() + 0x90);
                r[6].ud[0] = sx(call.sp() + 0xa0);
                r[7] = r[17];
                if (call.callGuest(8, 0x22cf20, 0x228208)) // DrawMenu2DSprite
                    return;
            }
        L228208:
            DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4) = r[20].uw[0] + 0x10;
            r[5].ud[0] = sx(DC_MEMBER(MenuClipY, y, call.ram, call.sp() + 0xb4));
            r[3].ud[0] = sx(r[18].uw[0] - 0x4);
            r[1].ud[0] = sd(r[5].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[4].ud[0] = sx(r[21].uw[0] + 0x44);
                r[7].ud[0] = sx(r[18].uw[0] - 0x6);
                r[6] = r[19];
                r[8] = r[16];
                r[9] = r[17];
                if (call.callGuest(8, 0x227ec0, 0x228240)) // DrawEnemyNum
                    return;
            }
        }
    L228240:
        call.close(0xc0, saves);
    }
    DC_RESUMES(0x228020, 0x2280a4, 0x2280f0, 0x228130, 0x228164, 0x2281b0, 0x228208, 0x228240);

    // void DrawDunNumberClip(int, int, int, int, int, int): a floor's number drawn, clipped.
    DC_ROUTINE(0x228270, "DrawDunNumberClip__Fiiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10},
                                                                    {16, 0}};
        switch (call.from)
        {
        case 0x2282d8: goto L2282d8;
        case 0x22832c: goto L22832c;
        default: break;
        }
        call.open(0x80, saves);
        r[18] = r[4];
        r[3] = r[6];
        r[17] = r[7];
        r[16] = r[9];
        DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x74) = r[5].uw[0];
        r[19].ud[0] = sx((((r[8].uw[0] << 1) + r[8].uw[0]) << 2) + 0x20);
        DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0x78) = 0x48;
        r[2].ud[0] = 0xc;
        DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0x7c) = r[2].uw[0];
        r[4].ud[0] = sx(call.sp() + 0x74);
        r[5].ud[0] = sx(call.sp() + 0x78);
        r[6].ud[0] = sx(call.sp() + 0x7c);
        r[7] = r[3];
        r[8] = r[17];
        if (call.callGuest(8, 0x22de80, 0x2282d8)) // MenuTextureClip
            return;
    L2282d8:
        r[4].ud[0] = sx(DC_MEMBER(ArgSpills, r5, call.ram, call.sp() + 0x74));
        r[1].ud[0] = sd(r[4].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[3].ud[0] = sx(DC_MEMBER(MenuClipHeight, height, call.ram, call.sp() + 0x7c));
            r[2].ud[0] = sx(DC_MEMBER(MenuClipV, v, call.ram, call.sp() + 0x78));
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x60) = r[19].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x64) = r[2].uw[0];
            r[2].ud[0] = 0xc;
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x68) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x6c) = r[3].uw[0];
            DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x50) = r[18].uw[0];
            DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x54) = r[4].uw[0];
            DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x58) = r[2].uw[0];
            DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x5c) = r[3].uw[0];
            r[4].ud[0] = sx(w.dunEnterTexture);
            r[5].ud[0] = sx(call.sp() + 0x50);
            r[6].ud[0] = sx(call.sp() + 0x60);
            r[7] = r[16];
            if (call.callGuest(8, 0x22cf20, 0x22832c)) // DrawMenu2DSprite
                return;
        }
    L22832c:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x228270, 0x2282d8, 0x22832c);

    // int InitDunEnterMenu(int, int, int): the dungeon-entry menu set up: its status (dunEnterStatus), the floors'
    // Atlas and kills, its background and messages read (dunEnterLoadFrame cleared).
    DC_ROUTINE(0x226110, "InitDunEnterMenu__Fiii", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x226148: goto L226148;
        case 0x226158: goto L226158;
        case 0x226168: goto L226168;
        case 0x226180: goto L226180;
        case 0x226194: goto L226194;
        case 0x2261ac: goto L2261ac;
        case 0x2261c0: goto L2261c0;
        case 0x2261c8: goto L2261c8;
        case 0x226270: goto L226270;
        case 0x2262b8: goto L2262b8;
        case 0x2262dc: goto L2262dc;
        case 0x226300: goto L226300;
        case 0x2262a4: goto L2262a4;
        case 0x226410: goto L226410;
        case 0x226428: goto L226428;
        case 0x2264dc: goto L2264dc;
        case 0x2264f0: goto L2264f0;
        default: break;
        }
        call.open(0xb0, saves);
        r[18] = r[4];
        r[20] = r[5];
        r[17] = r[6];
        r[4].ud[0] = sx(world().saveDataPtr);
        r[6].ud[0] = 1;
        if (call.callGuest(8, 0x158870, 0x226148)) // CSaveData::QuestDungeon
            return;
    L226148:
        r[2].ud[0] = sx(world().dunStatus);
        w.dunEnterStatus = r[2].uw[0];
        if (call.callGuest(8, 0x13ecc0, 0x226158)) // StartReadBG
            return;
    L226158:
        r[16].ud[0] = sx(world().readBuffer);
        r[4] = r[16];
        if (call.callGuest(8, 0x22bc00, 0x226168)) // MenuCalcBufAlignment
            return;
    L226168:
        r[16] = r[2];
        r[1].ud[0] = 0x1db0000;
        dEnterMenu(call.ram).dungeon = static_cast<uint8_t>(r[20].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x60);
        if (call.callGuest(8, 0x22ba50, 0x226180)) // GetPathReadDifferntLang
            return;
    L226180:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29ee80;
        if (call.callGuest(8, 0x1052f0, 0x226194)) // strcat
            return;
    L226194:
        r[1].ud[0] = 0x1db0000;
        r[6].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).dungeon));
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[4];
        if (call.callGuest(8, 0x105058, 0x2261ac)) // sprintf
            return;
    L2261ac:
        r[4].ud[0] = sx(call.sp() + 0x60);
        r[5] = r[16];
        r[6].ud[0] = sx(call.sp() + 0xac);
        if (call.callGuest(8, 0x13eab0, 0x2261c0)) // LoadFileBG
            return;
    L2261c0:
        if (call.callGuest(8, 0x13ece0, 0x2261c8)) // ReadBG
            return;
    L2261c8:
        w.dunEnterLoadFrame = 0;
        r[1].ud[0] = 0x1db0000;
        dEnterMenu(call.ram).textureBlock = static_cast<uint8_t>(r[18].uw[0]);
        r[1].ud[0] = 0x1db0000;
        dEnterMenu(call.ram).loaded = static_cast<uint8_t>(0);
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1db0000;
        dEnterMenu(call.ram).shown = static_cast<uint8_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1db0000;
        dEnterMenu(call.ram).frame = 0;
        r[1].ud[0] = 0x1db0000;
        dEnterMenu(call.ram).mode = static_cast<uint16_t>(r[2].uw[0]);
        r[1].ud[0] = 0x1db0000;
        dEnterMenu(call.ram).lastFloor = static_cast<uint8_t>(r[17].uw[0]);
        if (sd(r[17].ud[0]) >= 0)
        {
            r[3].ud[0] = 3;
            r[1].ud[0] = 0x1db0000;
            dEnterMenu(call.ram).mode = static_cast<uint16_t>(r[3].uw[0]);
        }
        else
        {
            r[16].ud[0] = sx(0xffffffff);
            r[17].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(byte(call, (r[20].uw[0] + w.dunEnterStatus) + 0x42bf)));
            r[2].ud[0] = 5;
            if (r[20].ud[0] == r[2].ud[0])
            {
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = sx(0x294150u + (r[20].uw[0] << 2));
                r[3].ud[0] = sx(DC_ELEMENT(DunFloorCounts, counts, call.ram, r[2].uw[0]));
                r[2].ud[0] = sd(r[17].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                {
                    r[17].ud[0] = sx(r[3].uw[0] - 0x1);
                }
                r[2].ud[0] = 0x2a0000;
                r[4].ud[0] = 0x29ee98;
                r[5] = r[17];
                if (call.callGuest(8, 0x104698, 0x226270)) // printf
                    return;
            }
        L226270:
            if (sd(r[17].ud[0]) >= 0)
            {
                r[2].ud[0] = sx(r[17].uw[0] + 0x1);
                r[1].ud[0] = 0x1db0000;
                dEnterMenu(call.ram).floors = static_cast<uint8_t>(r[2].uw[0]);
            }
            else
            {
                r[2].ud[0] = 1;
                r[1].ud[0] = 0x1db0000;
                dEnterMenu(call.ram).floors = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[17] = {};
            goto L226350;
            for (;;)
            {
            L2262a4:
                r[4].ud[0] = sx(w.dunEnterStatus);
                r[5] = r[20];
                r[6] = r[17];
                if (call.callGuest(8, 0x1bf7f0, 0x2262b8)) // CDngStatusData::GetMaxAtraNum
                    return;
            L2262b8:
                r[3].ud[0] = 0x1db0000;
                r[3].ud[0] = 0x1da8b91;
                r[19].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                DC_ELEMENT(DEnterMenu, maxAtla, call.ram, r[19].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                r[4].ud[0] = sx(w.dunEnterStatus);
                r[5] = r[20];
                r[6] = r[17];
                if (call.callGuest(8, 0x1bf770, 0x2262dc)) // CDngStatusData::GetAtraNum
                    return;
            L2262dc:
                r[3].ud[0] = 0x1db0000;
                r[3].ud[0] = 0x1da8bf5;
                r[18].ud[0] = sx(r[3].uw[0] + r[17].uw[0]);
                DC_ELEMENT(DEnterMenu, atla, call.ram, r[18].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
                r[4].ud[0] = sx(w.dunEnterStatus);
                r[5] = r[20];
                r[6] = r[17];
                if (call.callGuest(8, 0x1bf740, 0x226300)) // CDngStatusData::ChkKills
                    return;
            L226300:
                r[4].ud[0] = sx(r[17].uw[0] << 1);
                r[3].ud[0] = 0x1db0000;
                r[3].ud[0] = sx(0x1da8c5au + r[4].uw[0]);
                DC_ELEMENT(DEnterMenu, kills, call.ram, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(DEnterMenu, kills, call.ram, r[3].uw[0])));
                r[1].ud[0] = sd(r[2].ud[0]) < 1000 ? 1 : 0;
                if (r[1].ud[0] == 0)
                {
                    r[2].ud[0] = 0x3e7;
                    DC_ELEMENT(DEnterMenu, kills, call.ram, r[3].uw[0]) = static_cast<uint16_t>(r[2].uw[0]);
                }
                r[2].ud[0] = sx(0xffffffff);
                if (r[16].ud[0] == r[2].ud[0])
                {
                    r[3].ud[0] = DC_ELEMENT(DEnterMenu, maxAtla, call.ram, r[19].uw[0]);
                    r[2].ud[0] = DC_ELEMENT(DEnterMenu, atla, call.ram, r[18].uw[0]);
                    if (r[3].ud[0] != r[2].ud[0])
                    {
                        r[16] = r[17];
                    }
                }
                r[17].ud[0] = sx(r[17].uw[0] + 0x1);
            L226350:
                r[3].ud[0] = sx(r[20].uw[0] << 2);
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = sx(0x294150u + r[3].uw[0]);
                r[2].ud[0] = sd(r[17].ud[0]) < sd(sx(DC_ELEMENT(DunFloorCounts, counts, call.ram, r[2].uw[0]))) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x2262a4))
                    return;
            }
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).floors));
            r[1].ud[0] = 0x1db0000;
            dEnterMenu(call.ram).cursor = static_cast<uint8_t>(r[2].uw[0] - 0x1);
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).cursor));
            r[1].ud[0] = 0x1db0000;
            dEnterMenu(call.ram).top = static_cast<uint8_t>(r[2].uw[0]);
            r[1].ud[0] = sd(r[16].ud[0]) < 0 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[1].ud[0] = 0x1db0000;
                dEnterMenu(call.ram).cursor = static_cast<uint8_t>(r[16].uw[0]);
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).cursor));
                r[1].ud[0] = 0x1db0000;
                dEnterMenu(call.ram).top = static_cast<uint8_t>(r[2].uw[0]);
            }
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).top));
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).floors));
            r[2].ud[0] = sx(r[2].uw[0] - 0x5);
            r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[1].ud[0] = 0x1db0000;
                dEnterMenu(call.ram).top = static_cast<uint8_t>(r[2].uw[0]);
                r[1].ud[0] = 0x1db0000;
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).top));
                if (sd(r[2].ud[0]) < 0)
                {
                    r[1].ud[0] = 0x1db0000;
                    dEnterMenu(call.ram).top = static_cast<uint8_t>(0);
                }
            }
            r[1].ud[0] = 0x1db0000;
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).cursor));
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29eeb0;
            if (call.callGuest(8, 0x104698, 0x226410)) // printf
                return;
        L226410:
            r[1].ud[0] = 0x1db0000;
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).top));
            r[2].ud[0] = 0x2a0000;
            r[4].ud[0] = 0x29eed0;
            if (call.callGuest(8, 0x104698, 0x226428)) // printf
                return;
        L226428:
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).top));
            f[1] = bozo::fmul(call.ctx, 0x42200000u, bozo::ps2f::fromInt(r[2].uw[0]));
            r[2].ud[0] = 0x42ec0000;
            f[0] = bozo::fsub(call.ctx, r[2].uw[0], f[1]);
            r[1].ud[0] = 0x1db0000;
            dEnterMenu(call.ram).listY = f[0];
            r[1].ud[0] = 0x1db0000;
            r[3].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).floors));
            r[1].ud[0] = sd(r[3].ud[0]) < 5 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = 5;
            }
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).top));
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[1] = bozo::fdiv(call.ctx, bozo::fmul(call.ctx, 0x42d80000u, bozo::ps2f::fromInt(r[2].uw[0])), f[0]);
            f[0] = bozo::fadd(call.ctx, 0x42f40000u, f[1]);
            r[1].ud[0] = 0x1db0000;
            dEnterMenu(call.ram).thumbY = f[0];
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0xf00f;
            r[6].ud[0] = 0x1e;
            r[7].ud[0] = 5;
            if (call.callGuest(8, 0x12b560, 0x2264dc)) // CGamePad::SetAutoRepeat
                return;
        L2264dc:
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = 0x1cbc540;
            r[5].ud[0] = 0x78;
            if (call.callGuest(8, 0x12b920, 0x2264f0)) // CGamePad::MenuModeOn
                return;
        L2264f0:
            r[2].ud[0] = 1;
        }
        call.close(0xb0, saves);
    }
    DC_RESUMES(0x226110, 0x226148, 0x226158, 0x226168, 0x226180, 0x226194, 0x2261ac, 0x2261c0, 0x2261c8, 0x226270,
               0x2262b8, 0x2262dc, 0x226300, 0x2262a4, 0x226410, 0x226428, 0x2264dc, 0x2264f0);

    // GetAttachVolumeForMsg(ATTACH_LIST *): a leaf (no calls).
    DC_ROUTINE(0x2260b0, "GetAttachVolumeForMsg__FP11ATTACH_LIST", leaf, v0)
    {
        auto &r = call.ctx->r;
        if (r[4].ud[0] == 0)
        {
            r[2] = {};
        }
        else
        {
            r[2] = {};
            r[5].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_FIELD(AttachList, itemId, call.ram, r[4].uw[0])));
            r[3].ud[0] = sd(r[5].ud[0]) < 91 ? 1 : 0;
            if (r[3].ud[0] == 0)
            {
                r[1].ud[0] = sd(r[5].ud[0]) < 95 ? 1 : 0;
                if (r[1].ud[0] != 0)
                {
                    r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(DC_ELEMENT(AttachList, values, call.ram, ((r[5].uw[0] << 1) + r[4].uw[0]) - 0xae)));
                }
            }
            r[3].ud[0] = 0x5a;
            if (r[5].ud[0] == r[3].ud[0])
            {
                r[2].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(DC_FIELD(AttachList, weaponLevel, call.ram, r[4].uw[0])));
            }
        }
        return;
    }

    // ExitDunEnterMenu(): it calls CGamePad::AutoRepeatOff, CGamePad::MenuModeOff, MenuTextureReload,
    // DngActiveItemTextureCopy, DngActiveWeaponTextureCopy, CTextureManager::DeleteTextureBlock.
    DC_ROUTINE(0x226520, "ExitDunEnterMenu__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x226538: goto L226538;
        case 0x226548: goto L226548;
        case 0x226558: goto L226558;
        case 0x226560: goto L226560;
        case 0x226568: goto L226568;
        case 0x226580: goto L226580;
        default: break;
        }
        call.open(0x10, saves);
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b8f0, 0x226538)) // CGamePad::AutoRepeatOff
            return;
    L226538:
        r[2].ud[0] = 0x1cc0000;
        r[4].ud[0] = 0x1cbc540;
        if (call.callGuest(8, 0x12b930, 0x226548)) // CGamePad::MenuModeOff
            return;
    L226548:
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).textureBlock));
        if (call.callGuest(8, 0x22d0e0, 0x226558)) // MenuTextureReload
            return;
    L226558:
        if (call.callGuest(8, 0x22a5a0, 0x226560)) // DngActiveItemTextureCopy
            return;
    L226560:
        if (call.callGuest(8, 0x22a6b0, 0x226568)) // DngActiveWeaponTextureCopy
            return;
    L226568:
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).textureBlock));
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        if (call.callGuest(8, 0x133700, 0x226580)) // CTextureManager::DeleteTextureBlock
            return;
    L226580:
    out:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x226520, 0x226538, 0x226548, 0x226558, 0x226560, 0x226568, 0x226580);

    // DunEnterMenuLoop(): it calls rand, ReadBG, DunEnterMenuKey, DunEnterDraw, CMenuItemStep::LoopStep,
    // ExitDunEnterMenu, CMenuItemStep::CheckItemVolume.
    DC_ROUTINE(0x226590, "DunEnterMenuLoop__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x2265a4: goto L2265a4;
        case 0x2265ac: goto L2265ac;
        case 0x2265b4: goto L2265b4;
        case 0x2265c0: goto L2265c0;
        case 0x2265d4: goto L2265d4;
        case 0x2265e8: goto L2265e8;
        case 0x2265f8: goto L2265f8;
        default: break;
        }
        call.open(0x20, saves);
        if (call.callGuest(8, 0x1046f8, 0x2265a4)) // rand
            return;
    L2265a4:
        if (call.callGuest(8, 0x13ece0, 0x2265ac)) // ReadBG
            return;
    L2265ac:
        if (call.callGuest(8, 0x226620, 0x2265b4)) // DunEnterMenuKey
            return;
    L2265b4:
        r[16] = r[2];
        if (call.callGuest(8, 0x226d10, 0x2265c0)) // DunEnterDraw
            return;
    L2265c0:
        r[2].ud[0] = 0x1db0000;
        r[4].ud[0] = 0x1dabc10;
        r[5].ud[0] = 0x3c;
        if (call.callGuest(8, 0x2356d0, 0x2265d4)) // CMenuItemStep::LoopStep
            return;
    L2265d4:
        r[1].ud[0] = sd(r[16].ud[0]) < sd(r[0].ud[0]) ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            if (call.callGuest(8, 0x226520, 0x2265e8)) // ExitDunEnterMenu
                return;
        L2265e8:
            r[2].ud[0] = 0x1db0000;
            r[4].ud[0] = 0x1dabc10;
            if (call.callGuest(8, 0x235720, 0x2265f8)) // CMenuItemStep::CheckItemVolume
                return;
        L2265f8:
            r[1].ud[0] = 0x1db0000;
            r[16].ud[0] = static_cast<uint64_t>(static_cast<int8_t>(dEnterMenu(call.ram).picked));
        }
        r[2] = r[16];
    out:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x226590, 0x2265a4, 0x2265ac, 0x2265b4, 0x2265c0, 0x2265d4, 0x2265e8, 0x2265f8);

    // DrawDunEnterBack(int): it calls CTextureManager::GetTexture, DrawMenu2DSprite, MGFillBox.
    DC_ROUTINE(0x228350, "DrawDunEnterBack__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x22837c: goto L22837c;
        case 0x22839c: goto L22839c;
        case 0x2283d8: goto L2283d8;
        default: break;
        }
        call.open(0x30, saves);
        r[16] = r[4];
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29ef60;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x22837c)) // CTextureManager::GetTexture
            return;
    L22837c:
        r[4] = r[2];
        r[2].ud[0] = 0x1da0000;
        r[5].ud[0] = 0x1da6a90;
        r[2].ud[0] = 0x1da0000;
        r[6].ud[0] = 0x1da6a90;
        r[7].ud[0] = 0x80;
        if (call.callGuest(8, 0x22cf20, 0x22839c)) // DrawMenu2DSprite
            return;
    L22839c:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x20) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x24) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x28) = 0x2800;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2c) = 0x1c00;
        r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[16].uw[0] << 2) >> 7));
        r[8].ud[0] = r[2].ud[0] & 0xff;
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = 0xa;
        r[6] = r[5];
        r[7] = r[5];
        if (call.callGuest(8, 0x12fa70, 0x2283d8)) // MGFillBox
            return;
    L2283d8:
    out:
        call.close(0x30, saves);
    }
    DC_RESUMES(0x228350, 0x22837c, 0x22839c, 0x2283d8);
}
