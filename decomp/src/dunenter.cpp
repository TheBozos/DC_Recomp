// The dungeon-entry menu's draw (DunEnterDraw). Not shown (0x1DA8B8C) or in mode 3 (0x1DA8D24): a black box
// (MGFillBox). Else its background and board at its alpha (fading in by 6 a frame while opening, mode 1, its frame at
// 0x1DA8D28), the menu's frame counter (gp - 0x6908), and while idle (mode 0) its cursor: four corners of the menu's
// texture (0x2941B0's rect) breathing out by 0.2 a frame over 30 frames round the floor picked (40 a row from 0x1DA8B81
// to 0x1DA8B82), two arrows beside it; then its help message (ClsMes at 0x1DA2350). Opening or closing (mode 2), a
// black box over it at 128 less 6 a frame, or 9 a frame. The cursor's frame (a function static with its started byte)
// left guest RAM for the native world (world.h: dunEnterCursorFrame). The menu's keys (DunEnterMenuKey: its texture
// block loaded on opening, the cursor and the list moved, a floor picked) and a floor's row (DrawDunEnterFloorName: the
// dungeon's name strip and the floor's number); the name strip's texture is native (world.h: dunEnterFloorTexture), the
// menu (0x1DA8B80..0x1DA8D28) and its board's texture (gp - 0x689C) stay in guest RAM.
// GS use, reported plainly: MGFillBox draws its box through the GS packet path (the port's 2D sprites run it natively).
#include "dc/decomp/routine.h"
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
        uint64_t sbyte(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(*Ptr<uint8_t>{call.ram, a})));
        }
        uint64_t shalf(const Call &call, uint32_t a)
        {
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(*Ptr<uint16_t>{call.ram, a})));
        }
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
        constexpr uint32_t kMode = 0x1da8d24, kFrame = 0x1da8d28, kShown = 0x1da8b8c, kBilinear = 0x15bc10,
                           kTextureReload = 0x22d0e0, kSprite = 0x22cf20, kVibe = 0x216d90, kFillBox = 0x12fa70,
                           kFptosi = 0x1110b0, kMes = 0x1da2350;
        constexpr int16_t kTexture = -0x689c;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto rect = [&](uint32_t at, uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
            local(at) = x;
            local(at + 4) = y;
            local(at + 8) = width;
            local(at + 0xc) = height;
        };
        // DrawMenu2DSprite(the menu's texture, sp + to, sp + from, alpha).
        const auto sprite = [&](uint32_t to, uint32_t from, uint32_t ret) {
            r[4].ud[0] = sx(gpWord(call, kTexture));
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
        r[4].ud[0] = shalf(call, kMode);
        r[2].ud[0] = 1;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sbyte(call, kShown);
            if (r[2].ud[0] != 0)
            {
                r[3].ud[0] = sx(word(call, kFrame));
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
        r[2].ud[0] = sbyte(call, kShown);
        if (r[2].ud[0] == 0)
            goto fillBlack;
        r[2].ud[0] = 3;
        if (r[4].ud[0] == r[2].ud[0])
            goto fillBlack;
        r[4].ud[0] = sbyte(call, 0x1da8b8d);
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
        r[2].ud[0] = sx(gpWord(call, -0x6908) + 1);
        gpWord(call, -0x6908) = r[2].uw[0];
        r[2].ud[0] = sx(gpWord(call, -0x6908));
        r[1].ud[0] = sd(r[2].ud[0]) < 0x107ac1 ? 1 : 0;
        if (r[1].ud[0] == 0)
            gpWord(call, -0x6908) = 0;
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = shalf(call, kMode);
        if (r[2].ud[0] != 0)
            goto help;
        r[3].ud[0] = sbyte(call, 0x1da8b82);
        r[2].ud[0] = sbyte(call, 0x1da8b81);
        r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[2].ud[0] = sx(((r[3].uw[0] << 2) + r[3].uw[0]) << 3);
        r[17].ud[0] = sx(r[2].uw[0] + 0x74);
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(w.dunEnterCursorStarted)));
        if (r[2].ud[0] == 0)
        {
            w.dunEnterCursorFrame = 0;
            r[2].ud[0] = 1;
            w.dunEnterCursorStarted = 1;
        }
        f[0] = static_cast<uint32_t>(w.dunEnterCursorFrame);
        f[1] = bozo::ps2f::fromInt(f[0]);
        f[0] = gpWord(call, -0x7ae4); // 0.2f
        f[20] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x42bc0000;
        f[0] = 0x42bc0000; // 94.0f
        f[12] = bozo::fadd(call.ctx, f[0], f[20]);
        if (fptosi(0x226ec0))
            return;
    x0:
        local(0xbc) = r[2].uw[0];
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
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
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[12] = bozo::fsub(call.ctx, f[0], f[20]);
        if (fptosi(0x226f18))
            return;
    y1:
        r[23] = r[2];
        r[2].ud[0] = 0x290000;
        r[2].ud[0] = sx(0x2941b0);
        r[3].ud[0] = sx(call.sp() + 0xd0);
        bozo::load128(call.ram, call.ctx, call.rt, r[2].uw[0], &r[2]);
        bozo::store128(call.ram, call.ctx, call.rt, r[3].uw[0], &r[2]);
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
        r[2].ud[0] = sx(static_cast<uint32_t>(w.dunEnterCursorFrame) + 1);
        w.dunEnterCursorFrame = static_cast<int32_t>(r[2].uw[0]);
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
        r[6].ud[0] = sx(gpWord(call, kTexture));
        r[7].ud[0] = sx(call.sp() + 0xe0);
        r[8] = {};
        r[9] = r[16];
        if (call.callGuest(8, kVibe, 0x227098)) // DrawObjectVibe
            return;
    arrow1:
        r[4].ud[0] = 0x46;
        r[5] = r[17];
        r[6].ud[0] = sx(gpWord(call, kTexture));
        r[7].ud[0] = sx(call.sp() + 0xe0);
        r[8].ud[0] = 0x80;
        r[9] = r[16];
        if (call.callGuest(8, kVibe, 0x2270b8))
            return;
    help:
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(word(call, 0x1da3a9c));
        if (call.callGuest(8, kTextureReload, 0x2270c8))
            return;
    helpReloaded:
        r[2].ud[0] = 1;
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da23e8) = 1;
        word(call, 0x1da3a24) = r[16].uw[0];
        r[2].ud[0] = 0x158;
        word(call, kMes + 4) = 0x158;
        r[2].ud[0] = sx(word(call, kMes + 8));
        r[3].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 1));
        r[2].ud[0] = 0x148;
        r[5].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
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
    fillBlack:
        r[8].ud[0] = 0x80;
        if (fill(0x227150))
            return;
    black:
        r[4].ud[0] = 0x80;
        r[1].ud[0] = 0x1db0000;
        r[5].ud[0] = shalf(call, kMode);
        r[2].ud[0] = 2;
        if (r[5].ud[0] == r[2].ud[0])
        {
            r[3].ud[0] = sx(word(call, kFrame));
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[4].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        }
        else
        {
            r[2].ud[0] = 1;
            if (r[5].ud[0] == r[2].ud[0])
            {
                r[3].ud[0] = sx(word(call, kFrame));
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
    // 0x1DA8B8D) reloaded with "dunenter.img", the "dunenter" (gp - 0x689C) and "kaisou" (world.h:
    // dunEnterFloorTexture) textures found, its messages (dunlog.bin) set, the message window made; while loading a
    // frame counted (gp - 0x68A0). Loaded, its frame counted (0x1DA8D28) to 31: mode 0, or 2 with the last floor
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
        constexpr uint32_t kMode = 0x1da8d24, kWait = 0x1da8d28, kLoaded = 0x1da8b8c, kBlock = 0x1da8b8d,
                           kShown = 0x1da8b8e, kTop = 0x1da8b81, kCursor = 0x1da8b82, kLast = 0x1da8b83,
                           kFloors = 0x1da8b8f, kPicked = 0x1da8b90, kTextures = 0x1c75870, kSe = 0x22cef0;
        // A menu byte (r1 its upper half, as the original reads them).
        const auto get = [&](uint32_t a) {
            r[1].ud[0] = 0x1db0000;
            return sbyte(call, a);
        };
        const auto put = [&](uint32_t a, uint64_t v) {
            r[1].ud[0] = 0x1db0000;
            *Ptr<uint8_t>{call.ram, a} = static_cast<uint8_t>(v);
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
        r[3].ud[0] = shalf(call, kMode);
        if (r[3].ud[0] == 0)
            goto keys;
        r[2].ud[0] = 2;
        if (r[3].ud[0] == r[2].ud[0])
            goto closing;
        r[2].ud[0] = 3;
        if (r[3].ud[0] == r[2].ud[0])
            goto opening;
        r[2].ud[0] = 1;
        if (r[3].ud[0] == r[2].ud[0])
            goto opening;
        goto out;
    opening:
        r[2].ud[0] = get(kLoaded);
        if (r[2].ud[0] != 0)
            goto counted;
        if (call.callGuest(8, 0x13ee30, 0x22668c)) // ReadBGSync
            return;
    synced:
        if (r[2].ud[0] != 0)
            goto counted;
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x294180);
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[3].ud[0] = 2;
    copy:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
        if (sd(r[3].ud[0]) > 0)
        {
            if (call.checkpoint(32, 0x2266a4))
                return;
            goto copy;
        }
        f[2] = word(call, r[5].uw[0]);
        word(call, r[4].uw[0]) = f[2];
        r[2].ud[0] = get(kBlock);
        word(call, call.sp() + 0x44) = r[2].uw[0];
        word(call, call.sp() + 0x50) = r[2].uw[0];
        r[4] = {};
        if (call.callGuest(8, 0x13ec60, 0x2266e4)) // GetReadBGFile
            return;
    read:
        r[17] = r[2];
        r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29ef10); // "dunenter.img"
        r[6] = {};
        if (call.callGuest(8, 0x13f720, 0x226700)) // GetPackFile
            return;
    packed:
        word(call, call.sp() + 0x4c) = r[2].uw[0];
        r[5].ud[0] = get(kBlock);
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
        r[6].ud[0] = get(kBlock);
        textures();
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29ef20); // "dunenter"
        if (call.callGuest(8, 0x1312d0, 0x226764)) // CTextureManager::GetTexture
            return;
    board:
        gpWord(call, -0x689c) = r[2].uw[0];
        r[6].ud[0] = get(kBlock);
        textures();
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = sx(0x29ef30); // "kaisou"
        if (call.callGuest(8, 0x1312d0, 0x226788))
            return;
    names:
        w.dunEnterFloorTexture = r[2].uw[0];
        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x8c));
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
        r[2].ud[0] = sx(0xffffffff);
        r[1].ud[0] = 0x1da0000;
        word(call, 0x1da3a0c) = r[2].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(0x1da2350);
        r[5].ud[0] = 0xa;
        if (call.callGuest(8, 0x150550, 0x2267d4)) // ClsMes::MakeMesWin
            return;
    window:
        r[2].ud[0] = 1;
        put(kLoaded, 1);
        put(kShown, 0);
        r[2].ud[0] = 0x2a0000;
        r[4].ud[0] = sx(0x29ef50); // "tex enter end \n"
        if (call.callGuest(8, 0x104698, 0x2267f8)) // printf
            return;
        goto wait;
    counted:
        r[2].ud[0] = sx(gpWord(call, -0x68a0));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        gpWord(call, -0x68a0) = r[2].uw[0];
    wait:
        r[2].ud[0] = get(kLoaded);
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(word(call, kWait));
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            word(call, kWait) = r[2].uw[0];
        }
        r[2].ud[0] = get(kLoaded);
        if (r[2].ud[0] == 0)
            goto out;
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(word(call, kWait));
        r[1].ud[0] = sd(r[2].ud[0]) < 31 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto out;
        r[1].ud[0] = 0x1db0000;
        *Ptr<uint16_t>{call.ram, kMode} = 0;
        word(call, kWait) = 0;
        r[2].ud[0] = get(kLast);
        if (sd(r[2].ud[0]) < 0)
            goto out;
        r[2].ud[0] = 2;
        *Ptr<uint16_t>{call.ram, kMode} = 2;
        r[2].ud[0] = get(kLast);
        put(kPicked, r[2].ud[0]);
        r[16].ud[0] = 1;
        goto out;
    closing:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(word(call, kWait));
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        word(call, kWait) = r[2].uw[0];
        r[2].ud[0] = sx(word(call, kWait));
        r[1].ud[0] = sd(r[2].ud[0]) < 47 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto out;
        r[16].ud[0] = 1;
        goto out;
    keys:
        r[17].ud[0] = get(kCursor);
        r[18].ud[0] = get(kTop);
        if (down(0x1000, 0x2268f4))
            return;
    up:
        if (r[2].ud[0] == 0)
        {
            if (down(0x4000, 0x226954))
                return;
            goto downed;
        }
        r[2].ud[0] = get(kCursor);
        r[2].ud[0] = sx(r[2].uw[0] - 1);
        put(kCursor, r[2].ud[0]);
        r[3].ud[0] = get(kCursor);
        r[2].ud[0] = get(kTop);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[2].uw[0] - 1);
            put(kTop, r[2].ud[0]);
        }
        goto clamp;
    downed:
        if (r[2].ud[0] == 0)
        {
            if (down(0x200a, 0x2269b8))
                return;
            goto paged;
        }
        r[2].ud[0] = get(kCursor);
        r[2].ud[0] = sx(r[2].uw[0] + 1);
        put(kCursor, r[2].ud[0]);
        r[4].ud[0] = get(kTop);
        r[3].ud[0] = sx(r[4].uw[0] + 4);
        r[2].ud[0] = get(kCursor);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = sx(r[4].uw[0] + 1);
            put(kTop, r[2].ud[0]);
        }
        goto clamp;
    paged:
        if (r[2].ud[0] == 0)
        {
            if (down(0x8005, 0x226a04))
                return;
            goto pagedBack;
        }
        r[2].ud[0] = get(kTop);
        r[2].ud[0] = sx(r[2].uw[0] + 5);
        put(kTop, r[2].ud[0]);
        r[2].ud[0] = get(kCursor);
        r[2].ud[0] = sx(r[2].uw[0] + 5);
        put(kCursor, r[2].ud[0]);
        goto clamp;
    pagedBack:
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = get(kTop);
            r[2].ud[0] = sx(r[2].uw[0] - 5);
            put(kTop, r[2].ud[0]);
            r[2].ud[0] = get(kCursor);
            r[2].ud[0] = sx(r[2].uw[0] - 5);
            put(kCursor, r[2].ud[0]);
        }
    clamp:
        r[2].ud[0] = get(kTop);
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = get(kCursor);
            if (sd(r[2].ud[0]) >= 0)
                goto clampEnd;
        }
        put(kCursor, 0);
        put(kTop, 0);
    clampEnd:
        r[2].ud[0] = get(kFloors);
        r[3].ud[0] = sx(r[2].uw[0] - 1);
        r[2].ud[0] = get(kCursor);
        r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            put(kCursor, r[3].ud[0]);
            r[2].ud[0] = get(kCursor);
            r[2].ud[0] = sx(r[2].uw[0] - 4);
            put(kTop, r[2].ud[0]);
            r[2].ud[0] = get(kTop);
            if (sd(r[2].ud[0]) < 0)
                put(kTop, 0);
        }
        r[3].ud[0] = get(kCursor);
        r[2].ud[0] = get(kFloors);
        r[2].ud[0] = sx(r[2].uw[0] - 1);
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
            put(kCursor, r[2].ud[0]);
        r[4].ud[0] = get(kFloors);
        r[1].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = get(kCursor);
            r[3].ud[0] = sx(r[4].uw[0] - 1);
            r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[2].ud[0] = get(kTop);
                r[1].ud[0] = sd(r[3].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0)
                    goto kept;
            }
            r[2].ud[0] = sx(r[4].uw[0] - 1);
            put(kCursor, r[2].ud[0]);
            put(kTop, 0);
            goto kept;
        }
        r[3].ud[0] = get(kTop);
        r[2].ud[0] = sx(r[4].uw[0] - 5);
        r[1].ud[0] = sd(r[2].ud[0]) < sd(r[3].ud[0]) ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            put(kTop, r[2].ud[0]);
            r[2].ud[0] = get(kTop);
            if (sd(r[2].ud[0]) < 0)
            {
                put(kTop, 0);
                put(kCursor, 0);
            }
        }
    kept:
        r[2].ud[0] = get(kTop);
        if (sd(r[2].ud[0]) >= 0)
        {
            r[2].ud[0] = get(kCursor);
            if (sd(r[2].ud[0]) >= 0)
                goto placed;
        }
        put(kTop, 0);
        put(kCursor, 0);
    placed:
        r[2].ud[0] = get(kTop);
        r[4].ud[0] = sx(r[2].uw[0] - r[18].uw[0]);
        if (call.callGuest(8, 0x1001c8, 0x226bc0)) // abs
            return;
    jumped:
        r[1].ud[0] = sd(r[2].ud[0]) < 5 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[2].ud[0] = 0x42200000; // 40.0
            f[1] = r[2].uw[0];
            r[2].ud[0] = get(kTop);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x42ec0000; // 118.0
            f[0] = r[2].uw[0];
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            r[1].ud[0] = 0x1db0000;
            word(call, 0x1da8b84) = f[0];
            r[2].ud[0] = 0x42d80000; // 108.0
            f[1] = r[2].uw[0];
            r[2].ud[0] = get(kTop);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fmul(call.ctx, f[1], f[0]);
            r[2].ud[0] = get(kFloors);
            f[0] = r[2].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
            r[2].ud[0] = 0x42f40000; // 122.0
            f[0] = r[2].uw[0];
            f[0] = bozo::fadd(call.ctx, f[0], f[1]);
            r[1].ud[0] = 0x1db0000;
            word(call, 0x1da8b88) = f[0];
        }
        r[2].ud[0] = get(kCursor);
        if (r[17].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = get(kTop);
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
            r[2].ud[0] = get(kCursor);
            put(kPicked, r[2].ud[0]);
            r[2].ud[0] = 2;
            r[1].ud[0] = 0x1db0000;
            *Ptr<uint16_t>{call.ram, kMode} = 2;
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
        constexpr uint32_t kDungeon = 0x1da8b80;
        const auto local = [&](uint32_t off) -> uint32_t & { return word(call, call.sp() + off); };
        const auto dungeon = [&] {
            r[1].ud[0] = 0x1db0000;
            return sbyte(call, kDungeon);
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
        r[2].ud[0] = sx(r[3].uw[0] << 5);
        local(0x10c) = r[2].uw[0];
        r[2].ud[0] = sd(r[3].ud[0]) < 6 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[21].ud[0] = 0x80;
            r[2].ud[0] = sx(r[3].uw[0] - 6);
            r[2].ud[0] = sx(r[2].uw[0] << 5);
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
        r[2].ud[0] = sx(r[4].uw[0] + r[3].uw[0]);
        r[2].ud[0] = sd(r[2].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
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
            goto level;
        }
        goto digits;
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
        if (r[2].ud[0] != 0)
            goto table;
        r[21] = {};
        r[2].ud[0] = 6;
        if (r[3].ud[0] != r[2].ud[0])
            goto table;
        if (call.callGuest(8, 0x22ba00, 0x228590)) // GetMenuLangFlag
            return;
    language:
        r[3].ud[0] = 1;
        if (r[2].ud[0] == r[3].ud[0])
            r[21].ud[0] = sx(r[21].uw[0] + 4);
    table:
        r[2].ud[0] = 0x290000;
        r[5].ud[0] = sx(0x2941e0);
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[3].ud[0] = 3;
    copy:
        bozo::load128(call.ram, call.ctx, call.rt, r[5].uw[0], &r[2]);
        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
        r[3].ud[0] = sx(r[3].uw[0] - 1);
        bozo::store128(call.ram, call.ctx, call.rt, r[4].uw[0], &r[2]);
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
        r[3].ud[0] = sx(r[2].uw[0] << 3);
        r[3].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
        r[4].ud[0] = sx(r[3].uw[0] + call.sp());
        r[3].ud[0] = dungeon();
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        r[3].ud[0] = sbyte(call, r[3].uw[0] + 0x90);
        r[3].ud[0] = sx(r[20].uw[0] + r[3].uw[0]);
        r[20].ud[0] = sx(r[21].uw[0] + r[3].uw[0]);
        local(0x104) = r[19].uw[0];
        r[3].ud[0] = 0x290000;
        r[3].ud[0] = sx(0x294220);
        r[7].ud[0] = sx(call.sp() + 0xd0);
        bozo::load128(call.ram, call.ctx, call.rt, r[3].uw[0], &r[3]);
        bozo::store128(call.ram, call.ctx, call.rt, r[7].uw[0], &r[3]);
        r[3].ud[0] = sx(local(0x108));
        r[3].ud[0] = sx(r[19].uw[0] + r[3].uw[0]);
        r[3].ud[0] = sd(r[3].ud[0]) < sd(r[17].ud[0]) ? 1 : 0;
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
}
