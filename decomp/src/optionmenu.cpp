// The main menu's options: their keys (MenuOptionKey), their table (OptionMenuDraw), the left/right cursor
// (DrawOptionLRCur) and the whole screen (DrawMenuOption). What they keep in globals (the options' texture and the
// cursor's two animation counters, each with its first-call byte) left guest RAM for the native world (world.h:
// option...); these are its only readers and writers. The options' own state (0x1DA8A40.., below kB) stays in guest
// memory.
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
        constexpr uint32_t kA = 0x1da0000, kB = 0x1db0000; // the upper halves the original loads into at (r1)
        // The options' state, as kB's (signed) low halves.
        constexpr uint32_t kHelpOff = 0x8a40, kColumn = 0x8a44, kCursor = 0x8a4c, kMode = 0x8a50, kTimer = 0x8a54,
                           kCursorX = 0x8a58, kCursorY = 0x8a5c, kScroll = 0x8a60, kLoaded = 0x8ac4,
                           kTextureId = 0x8ac6;
        constexpr uint32_t kValues = 0x1da8a60; // the options' values, a word each (index cursor / 10)
        constexpr uint32_t kPad = 0x1cbc540, kTextures = 0x1c75870, kMes = 0x1da2350;
        constexpr uint32_t kSprite = 0x22cf20, kSpriteRGB = 0x22cf90, kReadBG = 0x13ece0, kReadBGSync = 0x13ee30,
                           kGetReadBGFile = 0x13ec60, kGetPackFile = 0x13f720, kDeleteTextureBlock = 0x133700,
                           kTextureBlockSync = 0x133a60, kLoadTextureBlockEX = 0x1340c0, kGetTexture = 0x1312d0,
                           kInitMenuMesSet = 0x22c140, kMakeMesWin = 0x150550, kPadPushed = 0x12b870,
                           kSePlay = 0x22cef0, kOptionLeave = 0x21e780, kInitOptionFlag = 0x21e910,
                           kPrevOptionSetFunc = 0x21e960, kFptosi = 0x1110b0, kCosf = 0x11d6b0, kSinf = 0x11d8a0,
                           kMenuDrawMode = 0x15bc10, kMenuWindow = 0x22d0e0, kOptionMenuDraw = 0x21e020,
                           kDrawOptionLRCur = 0x21e450, kHelpWinOffset = 0x22e310, kHelpWindow = 0x217a60,
                           kHelpMsgOffset = 0x22e3c0, kDrawMenuClsMes = 0x22cea0;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        uint64_t sh(int16_t v) { return static_cast<uint64_t>(static_cast<int64_t>(v)); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t lo(uint32_t base, uint32_t low)
        {
            return base + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(low)));
        }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint16_t &half(const Call &call, uint32_t a) { return *Ptr<uint16_t>{call.ram, a}; }
        uint32_t &wA(const Call &call, uint32_t low) { call.ctx->r[1].ud[0] = kA; return word(call, lo(kA, low)); }
        uint32_t &wB(const Call &call, uint32_t low) { call.ctx->r[1].ud[0] = kB; return word(call, lo(kB, low)); }
        int16_t &hB(const Call &call, uint32_t low)
        {
            call.ctx->r[1].ud[0] = kB;
            return *Ptr<int16_t>{call.ram, lo(kB, low)};
        }
        uint32_t &stack(const Call &call, uint32_t off) { return word(call, call.sp() + off); }
        void load128(const Call &call, int n, uint32_t a)
        {
            for (uint32_t i = 0; i < 4; ++i)
                call.ctx->r[n].uw[i] = word(call, a + i * 4);
        }
        void store128(const Call &call, uint32_t a, int n)
        {
            for (uint32_t i = 0; i < 4; ++i)
                word(call, a + i * 4) = call.ctx->r[n].uw[i];
        }
        void pad(const Call &call, uint32_t buttons)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = 0x1cc0000;
            r[4].ud[0] = sx(kPad);
            r[5].ud[0] = buttons;
        }
        void mes(const Call &call)
        {
            call.ctx->r[2].ud[0] = kA;
            call.ctx->r[4].ud[0] = sx(kMes);
        }
        void textures(const Call &call)
        {
            call.ctx->r[2].ud[0] = 0x1c70000;
            call.ctx->r[4].ud[0] = sx(kTextures);
        }
        // hi, lo = register a / register b (signed; b is 10 here, never 0).
        void div(const Call &call, int a, int b)
        {
            bozo::div(call.ctx->hi, call.ctx->lo, call.ctx->r[a].uw[0], call.ctx->r[b].uw[0]);
        }
        // a0 the options' texture, a1/a2 the screen and texture rectangles at sp + a, sp + b, a3 alpha (register).
        void sprite(const Call &call, uint32_t screen, uint32_t texture, int alpha)
        {
            auto &r = call.ctx->r;
            r[4].ud[0] = sx(world().optionTexture);
            r[5].ud[0] = sx(call.sp() + screen);
            r[6].ud[0] = sx(call.sp() + texture);
            r[7] = r[alpha];
        }
        void rect(const Call &call, uint32_t off, uint32_t x, uint32_t y, uint32_t w, uint32_t h)
        {
            stack(call, off) = x, stack(call, off + 4) = y, stack(call, off + 8) = w, stack(call, off + 12) = h;
        }
        // v0 = register s * 24 (as shifts and an add).
        void times24(const Call &call, int s)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = sx(r[s].uw[0] << 1);
            r[2].ud[0] = sx(r[2].uw[0] + r[s].uw[0]);
            r[2].ud[0] = sx(r[2].uw[0] << 3);
        }
        // Three quads from a (the original's lq/sq) to sp + to, a do-while with its back edge checkpointed.
        bool copy3(const Call &call, uint32_t from, uint32_t to, uint32_t head, bool resumed)
        {
            auto &r = call.ctx->r;
            if (!resumed)
            {
                r[2].ud[0] = 0x290000;
                r[6].ud[0] = sx(from);
                r[5].ud[0] = sx(call.sp() + to);
                r[3].ud[0] = 3;
            }
            for (;;)
            {
                load128(call, 2, r[6].uw[0]);
                r[6].ud[0] = sx(r[6].uw[0] + 0x10);
                r[3].ud[0] = sx(r[3].uw[0] - 1);
                store128(call, r[5].uw[0], 2);
                r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                if (sd(r[3].ud[0]) <= 0)
                    return false;
                if (call.checkpoint(32, head))
                    return true;
            }
        }
    }

    // void OptionMenuDraw(int x, int y, int helpX, int helpY, int alpha): the options' twelve rows (two columns of
    // six, 0x1E apart, the second 0x230 right): each its name (from 0x293EC0's table: row 0..6 of the first strip
    // of names, else the second), and by its kind (0x293EF0's table) its value: 0..2, two choices (0x40 wide, the
    // chosen one bright); 3, three (0x20 wide, the chosen one dimmer) and a fourth box; then the help's frame.
    DC_ROUTINE(0x21e020, "OptionMenuDraw__Fiiiii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x90}, {30, 0x80}, {23, 0x70}, {22, 0x60},
            {21, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21e06c: goto names;
        case 0x21e098: goto kinds;
        case 0x21e0c8: goto row;
        case 0x21e170: goto named;
        case 0x21e220: goto firstChoice;
        case 0x21e29c: goto rowDone;
        case 0x21e2c8: goto box;
        case 0x21e324: goto boxed;
        case 0x21e39c: goto rowDone;
        case 0x21e418: goto out;
        default: break;
        }
        call.open(0x1d0, saves);
        stack(call, 0xac) = r[5].uw[0];
        stack(call, 0xa8) = r[6].uw[0];
        stack(call, 0xa4) = r[7].uw[0];
        r[21] = r[8];
        if (copy3(call, 0x293ec0, 0xb0, 0x21e06c, false))
            return;
        goto kindsStart;
    names:
        if (copy3(call, 0, 0, 0x21e06c, true))
            return;
    kindsStart:
        if (copy3(call, 0x293ef0, 0xe0, 0x21e098, false))
            return;
        goto rows;
    kinds:
        if (copy3(call, 0, 0, 0x21e098, true))
            return;
    rows:
        r[18] = r[4];
        r[19].ud[0] = sx(stack(call, 0xac));
        r[22] = r[0];
        for (;;)
        {
            r[2].ud[0] = sd(r[22].ud[0]) < 12 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x21e0c8))
                return;
        row:
            stack(call, 0x110) = 0;
            r[6].ud[0] = sx(call.sp() + 0x114);
            word(call, r[6].uw[0]) = 0;
            r[3].ud[0] = 0xd2;
            stack(call, 0x118) = 0xd2;
            r[2].ud[0] = 0x18;
            stack(call, 0x11c) = 0x18;
            stack(call, 0x120) = 0;
            r[4].ud[0] = sx(call.sp() + 0x124);
            word(call, r[4].uw[0]) = 0;
            r[5].ud[0] = sx(call.sp() + 0x128);
            word(call, r[5].uw[0]) = r[3].uw[0];
            stack(call, 0x12c) = r[2].uw[0];
            r[16].ud[0] = sx(r[22].uw[0] << 2);
            r[2].ud[0] = sx(r[16].uw[0] + call.sp());
            r[3].ud[0] = sx(word(call, r[2].uw[0] + 0xb0));
            r[1].ud[0] = sd(r[3].ud[0]) < 7 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                stack(call, 0x120) = 0;
                times24(call, 3);
                word(call, r[4].uw[0]) = r[2].uw[0];
            }
            else
            {
                r[2].ud[0] = sx(word(call, r[5].uw[0]));
                stack(call, 0x120) = r[2].uw[0];
                r[3].ud[0] = sx(r[3].uw[0] - 7);
                times24(call, 3);
                word(call, r[4].uw[0]) = r[2].uw[0];
            }
            stack(call, 0x110) = r[18].uw[0];
            r[2].ud[0] = sx(r[19].uw[0] + 1);
            word(call, r[6].uw[0]) = r[2].uw[0];
            sprite(call, 0x110, 0x120, 21);
            if (call.callGuest(8, kSprite, 0x21e170))
                return;
        named:
            r[2].ud[0] = sx(r[16].uw[0] + call.sp());
            r[20].ud[0] = sx(word(call, r[2].uw[0] + 0xe0));
            r[2].ud[0] = 3;
            if (r[20].ud[0] != 3)
            {
                r[2].ud[0] = 2;
                if (r[20].ud[0] != 2)
                {
                    r[2].ud[0] = 1;
                    if (r[20].ud[0] != 1 && r[20].ud[0] != 0)
                        goto rowDone;
                }
                // Two choices: the chosen one (its value * 0x40 as the texture's x: 0 or 0x40) and the other.
                r[2].ud[0] = sx(kValues + 4);
                r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[2].ud[0] = sx(word(call, r[2].uw[0]));
                r[16].ud[0] = sx(r[2].uw[0] << 6);
                r[2].ud[0] = sx(r[20].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[20].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 4);
                r[17].ud[0] = sx(r[2].uw[0] + 0xb0);
                stack(call, 0x140) = r[16].uw[0];
                r[2].ud[0] = sx(r[17].uw[0] + 1);
                stack(call, 0x144) = r[2].uw[0];
                r[3].ud[0] = 0x40;
                stack(call, 0x148) = 0x40;
                r[2].ud[0] = 0x18;
                stack(call, 0x14c) = 0x18;
                r[2].ud[0] = sx(r[18].uw[0] + 0xee);
                stack(call, 0x130) = r[2].uw[0];
                r[2].ud[0] = sx(r[19].uw[0] + 1);
                stack(call, 0x134) = r[2].uw[0];
                stack(call, 0x138) = r[3].uw[0];
                r[2].ud[0] = 0x17;
                stack(call, 0x13c) = 0x17;
                sprite(call, 0x130, 0x140, 21);
                if (call.callGuest(8, kSprite, 0x21e220))
                    return;
            firstChoice:
                r[1].ud[0] = sd(r[16].ud[0]) < 64 ? 1 : 0;
                r[16].ud[0] = 0x40;
                if (r[1].ud[0] == 0)
                    r[16] = r[0];
                r[2].ud[0] = sx(r[20].uw[0] << 1);
                r[3].ud[0] = sx(r[2].uw[0] + 1);
                r[2].ud[0] = sx(r[3].uw[0] << 1);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 3);
                r[17].ud[0] = sx(r[2].uw[0] + 0xb0);
                stack(call, 0x160) = r[16].uw[0];
                r[2].ud[0] = sx(r[17].uw[0] + 1);
                stack(call, 0x164) = r[2].uw[0];
                r[3].ud[0] = 0x40;
                stack(call, 0x168) = 0x40;
                r[2].ud[0] = 0x18;
                stack(call, 0x16c) = 0x18;
                r[2].ud[0] = sx(r[18].uw[0] + 0x136);
                stack(call, 0x150) = r[2].uw[0];
                r[2].ud[0] = sx(r[19].uw[0] + 1);
                stack(call, 0x154) = r[2].uw[0];
                stack(call, 0x158) = r[3].uw[0];
                r[2].ud[0] = 0x17;
                stack(call, 0x15c) = 0x17;
                sprite(call, 0x150, 0x160, 21);
                if (call.callGuest(8, kSprite, 0x21e29c))
                    return;
                goto rowDone;

            }
            r[17].ud[0] = 0xb0;
            r[23].ud[0] = sx(r[18].uw[0] + 0xee);
            r[2].ud[0] = sx(kValues + 4);
            r[2].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
            r[30].ud[0] = sx(word(call, r[2].uw[0]));
            r[20] = r[0];
            for (;;)
            {
                r[2].ud[0] = sd(r[20].ud[0]) < 3 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x21e2c8))
                    return;
            box:
                r[16].ud[0] = 0xa0;
                if (r[20].ud[0] == r[30].ud[0])
                    r[16].ud[0] = sx(r[16].uw[0] - 0x20);
                stack(call, 0x180) = r[16].uw[0];
                r[2].ud[0] = sx(r[17].uw[0] + 1);
                stack(call, 0x184) = r[2].uw[0];
                r[3].ud[0] = 0x20;
                stack(call, 0x188) = 0x20;
                r[2].ud[0] = 0x18;
                stack(call, 0x18c) = 0x18;
                stack(call, 0x170) = r[23].uw[0];
                r[2].ud[0] = sx(r[19].uw[0] + 1);
                stack(call, 0x174) = r[2].uw[0];
                stack(call, 0x178) = r[3].uw[0];
                r[2].ud[0] = 0x17;
                stack(call, 0x17c) = 0x17;
                sprite(call, 0x170, 0x180, 21);
                if (call.callGuest(8, kSprite, 0x21e324))
                    return;
            boxed:
                r[17].ud[0] = sx(r[17].uw[0] + 0x18);
                r[23].ud[0] = sx(r[23].uw[0] + 0x24);
                r[20].ud[0] = sx(r[20].uw[0] + 1);
            }
            r[3] = r[0];
            r[2].ud[0] = 3;
            if (r[30].ud[0] != 3)
                r[3].ud[0] = sx(r[3].uw[0] + 0x40);
            stack(call, 0x1a0) = r[3].uw[0];
            r[2].ud[0] = 0xc7;
            stack(call, 0x1a4) = 0xc7;
            r[3].ud[0] = 0x40;
            stack(call, 0x1a8) = 0x40;
            r[2].ud[0] = 0x18;
            stack(call, 0x1ac) = 0x18;
            stack(call, 0x190) = r[23].uw[0];
            r[2].ud[0] = sx(r[19].uw[0] + 1);
            stack(call, 0x194) = r[2].uw[0];
            stack(call, 0x198) = r[3].uw[0];
            r[2].ud[0] = 0x17;
            stack(call, 0x19c) = 0x17;
            sprite(call, 0x190, 0x1a0, 21);
            if (call.callGuest(8, kSprite, 0x21e39c))
                return;
        rowDone:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1e);
            r[2].ud[0] = 5;
            if (r[22].ud[0] == 5)
            {
                r[18].ud[0] = sx(r[18].uw[0] + 0x230);
                r[19].ud[0] = sx(stack(call, 0xac));
            }
            r[22].ud[0] = sx(r[22].uw[0] + 1);
        }
        r[2].ud[0] = 0x1c4;
        stack(call, 0x1c0) = 0x1c4;
        r[2].ud[0] = 0xe2;
        stack(call, 0x1c4) = 0xe2;
        r[4].ud[0] = 0x3c;
        stack(call, 0x1c8) = 0x3c;
        r[3].ud[0] = 0x1d;
        stack(call, 0x1cc) = 0x1d;
        r[2].ud[0] = sx(stack(call, 0xa8));
        stack(call, 0x1b0) = r[2].uw[0];
        r[2].ud[0] = sx(stack(call, 0xa4));
        stack(call, 0x1b4) = r[2].uw[0];
        stack(call, 0x1b8) = r[4].uw[0];
        stack(call, 0x1bc) = r[3].uw[0];
        sprite(call, 0x1b0, 0x1c0, 21);
        if (call.callGuest(8, kSprite, 0x21e418))
            return;
    out:
        call.close(0x1d0, saves);
    }
    DC_RESUMES(0x21e020, 0x21e06c, 0x21e098, 0x21e0c8, 0x21e170, 0x21e220, 0x21e29c, 0x21e2c8, 0x21e324, 0x21e39c,
        0x21e418);

    // void DrawOptionLRCur(int which, int alpha): the left or right arrow (0x2A2150's pair of x), at 0xB4.
    DC_ROUTINE(0x21e450, "DrawOptionLRCur__Fii", calls, none)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        if (call.from == 0x21e4c0)
            goto out;
        call.open(0x40, saves);
        r[7] = r[5];
        r[3].ud[0] = sx(call.sp() + 0x38);
        r[2].ud[0] = *Ptr<uint64_t>{call.ram, call.gpRelative(-0x76a0)};
        *Ptr<uint64_t>{call.ram, r[3].uw[0]} = r[2].ud[0];
        r[2].ud[0] = sx(r[4].uw[0] << 5);
        r[3].ud[0] = sx(r[2].uw[0] + 0x100);
        r[2].ud[0] = 0x1a0;
        stack(call, 0x20) = 0x1a0;
        stack(call, 0x24) = r[3].uw[0];
        r[5].ud[0] = 0x60;
        stack(call, 0x28) = 0x60;
        r[3].ud[0] = 0x20;
        stack(call, 0x2c) = 0x20;
        r[2].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = sx(r[2].uw[0] + call.sp());
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x38));
        stack(call, 0x10) = r[2].uw[0];
        r[2].ud[0] = 0xb4;
        stack(call, 0x14) = 0xb4;
        stack(call, 0x18) = r[5].uw[0];
        stack(call, 0x1c) = r[3].uw[0];
        r[4].ud[0] = sx(world().optionTexture);
        r[5].ud[0] = sx(call.sp() + 0x10);
        r[6].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, kSprite, 0x21e4c0))
            return;
    out:
        call.close(0x40, saves);
    }
    DC_RESUMES(0x21e450, 0x21e4c0);

    // int MenuOptionKey(): by mode: 1, the options' screen loaded once (its texture block, the options' texture,
    // their help messages unless off), then after 12 frames mode 0; 2, after 24 frames the options left (1
    // returned); 0, the keys: the cursor (tens the row 1..12, units the choice) moved by the d-pad between and
    // within the two columns and the help column, o (0x40) setting the row's value (cursor % 10), x (0x80) the
    // defaults, 0x10 the previous, triangle/start (0x20) mode 2; a sound when it moved, the help message
    // (0x15D + row, or 0x171 in the help column) made when it changed. 0, or 1 when left.
    DC_ROUTINE(0x21e9b0, "MenuOptionKey__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        // a4c += delta, as the original rereads and stores it.
        const auto add = [&](uint32_t delta) {
            r[2].ud[0] = sx(wB(call, kCursor));
            r[2].ud[0] = sx(r[2].uw[0] + delta);
            wB(call, kCursor) = r[2].uw[0];
        };
        // v0 = cursor / 10 (lo), its divisor in v0 first; register t the cursor.
        const auto row = [&](int t) {
            r[t].ud[0] = sx(wB(call, kCursor));
            r[2].ud[0] = 0xa;
            div(call, t, 2);
            r[2].ud[0] = call.ctx->lo;
        };
        switch (call.from)
        {
        case 0x21ea08: goto served;
        case 0x21ea10: goto synced;
        case 0x21ea28: goto copy;
        case 0x21ea68: goto file;
        case 0x21ea84: goto packed;
        case 0x21eaa0: goto deleted;
        case 0x21eab0: goto blockSynced;
        case 0x21eac8: goto loaded;
        case 0x21eae4: goto textured;
        case 0x21eb10: goto helpPacked;
        case 0x21eb20: goto helpSet;
        case 0x21eb34: goto made;
        case 0x21eb98: goto left;
        case 0x21ebd4: goto anyPad;
        case 0x21ec74: goto downPushed;
        case 0x21ecfc: goto upPushed;
        case 0x21ed80: goto rightPushed;
        case 0x21eeac: goto leftPushed;
        case 0x21eff0: goto okPushed;
        case 0x21f004: goto okPlayed;
        case 0x21f064: goto helpDown;
        case 0x21f0d8: goto helpUp;
        case 0x21f14c: goto helpOk;
        case 0x21f170: goto keysDone;
        case 0x21f18c: goto helpCrossPushed;
        case 0x21f19c: goto keysDone;
        case 0x21f1b8: goto helpSquarePushed;
        case 0x21f1c8: goto keysDone;
        case 0x21f1f4: goto movedPlayed;
        case 0x21f208: goto backPushed;
        case 0x21f22c: goto helpMessage;
        case 0x21f288: goto out;
        default: break;
        }
        call.open(0x70, saves);
        r[16] = r[0];
        r[3].ud[0] = sx(wB(call, kMode));
        r[2].ud[0] = 2;
        if (r[3].ud[0] != 2)
        {
            r[2].ud[0] = 1;
            if (r[3].ud[0] != 1)
                goto keys;

            r[2].ud[0] = sh(hB(call, kLoaded));
            if (r[2].ud[0] == 0)
            {
                if (call.callGuest(8, kReadBG, 0x21ea08))
                    return;
            served:
                if (call.callGuest(8, kReadBGSync, 0x21ea10))
                    return;
            synced:
                if (r[2].ud[0] == 0)
                {
                    r[2].ud[0] = 0x290000;
                    r[5].ud[0] = sx(0x293f20);
                    r[4].ud[0] = sx(call.sp() + 0x40);
                    r[3].ud[0] = 2;
                    for (;;)
                    {
                    copy:
                        load128(call, 2, r[5].uw[0]);
                        r[5].ud[0] = sx(r[5].uw[0] + 0x10);
                        r[3].ud[0] = sx(r[3].uw[0] - 1);
                        store128(call, r[4].uw[0], 2);
                        r[4].ud[0] = sx(r[4].uw[0] + 0x10);
                        if (sd(r[3].ud[0]) <= 0)
                            break;
                        if (call.checkpoint(32, 0x21ea28))
                            return;
                    }
                    f[2] = word(call, r[5].uw[0]);
                    word(call, r[4].uw[0]) = f[2];
                    r[2].ud[0] = sh(hB(call, kTextureId));
                    stack(call, 0x44) = r[2].uw[0];
                    stack(call, 0x50) = r[2].uw[0];
                    r[4] = r[0];
                    if (call.callGuest(8, kGetReadBGFile, 0x21ea68))
                        return;
                file:
                    r[17] = r[2];
                    r[4].ud[0] = sx(word(call, r[2].uw[0] + 0x8c));
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = sx(0x29eb00);
                    r[6] = r[0];
                    if (call.callGuest(8, kGetPackFile, 0x21ea84))
                        return;
                packed:
                    stack(call, 0x4c) = r[2].uw[0];
                    r[5].ud[0] = sh(hB(call, kTextureId));
                    textures(call);
                    if (call.callGuest(8, kDeleteTextureBlock, 0x21eaa0))
                        return;
                deleted:
                    textures(call);
                    if (call.callGuest(8, kTextureBlockSync, 0x21eab0))
                        return;
                blockSynced:
                    textures(call);
                    r[5].ud[0] = sx(0xffffffff);
                    r[6].ud[0] = sx(call.sp() + 0x40);
                    if (call.callGuest(8, kLoadTextureBlockEX, 0x21eac8))
                        return;
                loaded:
                    textures(call);
                    r[2].ud[0] = 0x2a0000;
                    r[5].ud[0] = sx(0x29eb10);
                    r[6].ud[0] = sx(0xffffffff);
                    if (call.callGuest(8, kGetTexture, 0x21eae4))
                        return;
                textured:
                    world().optionTexture = r[2].uw[0];
                    r[2].ud[0] = sx(wB(call, kHelpOff));
                    if (r[2].ud[0] == 0)
                    {
                        r[4].ud[0] = sx(word(call, r[17].uw[0] + 0x8c));
                        r[2].ud[0] = 0x2a0000;
                        r[5].ud[0] = sx(0x29eb18);
                        r[6] = r[0];
                        if (call.callGuest(8, kGetPackFile, 0x21eb10))
                            return;
                    helpPacked:
                        r[4] = r[0];
                        r[5] = r[2];
                        if (call.callGuest(8, kInitMenuMesSet, 0x21eb20))
                            return;
                    helpSet:
                        mes(call);
                        r[5].ud[0] = 0x15e;
                        if (call.callGuest(8, kMakeMesWin, 0x21eb34))
                            return;
                    }
                made:
                    r[2].ud[0] = 1;
                    hB(call, kLoaded) = 1;
                }
            }
            r[2].ud[0] = sh(hB(call, kLoaded));
            if (r[2].ud[0] == 0)
                goto out;
            r[2].ud[0] = sx(wB(call, kTimer));
            r[1].ud[0] = sd(r[2].ud[0]) < 13 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto out;
            wB(call, kMode) = 0;
            wB(call, kTimer) = 0;
            goto out;

        }
        r[2].ud[0] = sx(wB(call, kTimer));
        r[1].ud[0] = sd(r[2].ud[0]) < 25 ? 1 : 0;
        if (r[1].ud[0] != 0)
            goto out;
        if (call.callGuest(8, kOptionLeave, 0x21eb98))
            return;
    left:
        r[2].ud[0] = sx(0xffffffff);
        wA(call, 0x3a0c) = r[2].uw[0];
        r[16].ud[0] = 1;
        goto out;

    keys:
        r[17].ud[0] = sx(wB(call, kCursor));
        r[18].ud[0] = sx(wB(call, kColumn));
        pad(call, 0xf);
        if (call.callGuest(8, kPadPushed, 0x21ebd4))
            return;
    anyPad:
        // L1/L2/R1/R2: to the other column (rows 1..6 and 7..12).
        if (r[2].ud[0] != 0)
        {
            row(3);
            r[2].ud[0] = sx(r[2].uw[0] - 1);
            r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
            add(r[1].ud[0] != 0 ? 0x3c : 0xffffffc4);
        }
        r[3].ud[0] = sx(wB(call, kColumn));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == 1)
            goto helpColumn;
        if (r[3].ud[0] == 0)
        {
            pad(call, 0x4000);
            if (call.callGuest(8, kPadPushed, 0x21ec74))
                return;
        downPushed:
            if (r[2].ud[0] != 0)
            {
                row(3);
                r[3].ud[0] = sx(r[2].uw[0] - 1);
                r[2].ud[0] = 0xb;
                if (r[3].ud[0] != 0xb)
                {
                    r[2].ud[0] = 5;
                    if (r[3].ud[0] != 5)
                    {
                        add(0xa);
                        goto down;
                    }
                }
                r[2].ud[0] = 1;
                wB(call, kColumn) = 1;
            }
        down:
            pad(call, 0x1000);
            if (call.callGuest(8, kPadPushed, 0x21ecfc))
                return;
        upPushed:
            if (r[2].ud[0] != 0)
            {
                row(3);
                r[3].ud[0] = sx(r[2].uw[0] - 1);
                r[2].ud[0] = 6;
                if (r[3].ud[0] != 6 && r[3].ud[0] != 0)
                    add(0xfffffff6);
                else
                {
                    r[2].ud[0] = 1;
                    wB(call, kColumn) = 1;
                }
            }
            pad(call, 0x2000);
            if (call.callGuest(8, kPadPushed, 0x21ed80))
                return;
        rightPushed:
            if (r[2].ud[0] != 0)
            {
                add(1);
                r[5].ud[0] = sx(wB(call, kCursor));
                r[2].ud[0] = 0xa;
                div(call, 5, 2);
                r[2].ud[0] = call.ctx->lo;
                r[3].ud[0] = sx(r[2].uw[0] - 1);
                r[2].ud[0] = 6;
                if (r[3].ud[0] == 6)
                {
                    r[2].ud[0] = 0xa;
                    div(call, 5, 2);
                    r[3].ud[0] = call.ctx->hi;
                    r[2].ud[0] = 4;
                    if (r[3].ud[0] == 4)
                        add(0xffffffc0);
                }
                else
                {
                    r[4].ud[0] = 0xa;
                    div(call, 5, 4);
                    r[3].ud[0] = call.ctx->hi;
                    r[2].ud[0] = 2;
                    if (r[3].ud[0] == 2)
                    {
                        add(0xfffffffe);
                        add(0x3c);
                        r[2].ud[0] = sx(wB(call, kCursor));
                        div(call, 2, 4);
                        r[2].ud[0] = call.ctx->lo;
                        r[2].ud[0] = sx(r[2].uw[0] - 1);
                        r[2].ud[0] = sd(r[2].ud[0]) < 12 ? 1 : 0;
                        if (r[2].ud[0] == 0)
                            add(0xffffff88);
                    }
                }
            }
            pad(call, 0x8000);
            if (call.callGuest(8, kPadPushed, 0x21eeac))
                return;
        leftPushed:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = sx(wB(call, kCursor));
                r[3].ud[0] = 0xa;
                div(call, 4, 3);
                r[2].ud[0] = call.ctx->hi;
                if (r[2].ud[0] != 0)
                {
                    r[2].ud[0] = sx(r[4].uw[0] - 1);
                    wB(call, kCursor) = r[2].uw[0];
                }
                else
                {
                    div(call, 4, 3);
                    r[2].ud[0] = call.ctx->lo;
                    r[2].ud[0] = sx(r[2].uw[0] - 1);
                    if (r[2].ud[0] == 0)
                    {
                        r[2].ud[0] = 0x49;
                        wB(call, kCursor) = 0x49;
                    }
                    else
                    {
                        r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
                        add(r[1].ud[0] != 0 ? 0x3c : 0xffffffc4);
                        add(1);
                    }
                }
            }
            // A choice past the row's (the choices of row 7's second column: 0..1 only... as the original keeps it).
            r[4].ud[0] = sx(wB(call, kCursor));
            r[2].ud[0] = 0xa;
            div(call, 4, 2);
            r[2].ud[0] = call.ctx->lo;
            r[3].ud[0] = sx(r[2].uw[0] - 1);
            r[2].ud[0] = 6;
            if (r[3].ud[0] != 6)
            {
                r[2].ud[0] = 0xa;
                div(call, 4, 2);
                r[2].ud[0] = call.ctx->hi;
                r[2].ud[0] = sd(r[2].ud[0]) < 2 ? 1 : 0;
                if (r[2].ud[0] == 0)
                    add(0xffffffff);
            }
            pad(call, 0x40);
            if (call.callGuest(8, kPadPushed, 0x21eff0))
                return;
        okPushed:
            if (r[2].ud[0] != 0)
            {
                r[4].ud[0] = 1;
                if (call.callGuest(8, kSePlay, 0x21f004))
                    return;
            okPlayed:
                r[3].ud[0] = sx(wB(call, kCursor));
                r[2].ud[0] = 0xa;
                div(call, 3, 2);
                r[4].ud[0] = call.ctx->hi;
                div(call, 3, 2);
                r[2].ud[0] = call.ctx->lo;
                r[3].ud[0] = sx(r[2].uw[0] << 2);
                r[2].ud[0] = kB;
                r[2].ud[0] = sx(kValues);
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                word(call, r[2].uw[0]) = r[4].uw[0];
                goto keysDone;

            helpColumn:
                pad(call, 0x4000);
                if (call.callGuest(8, kPadPushed, 0x21f064))
                    return;
            helpDown:
                if (r[2].ud[0] != 0)
                {
                    wB(call, kColumn) = 0;
                    row(3);
                    r[2].ud[0] = sx(r[2].uw[0] - 1);
                    r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
                    r[2].ud[0] = r[1].ud[0] != 0 ? 0xa : 0x3c;
                    wB(call, kCursor) = r[2].uw[0];
                }
                pad(call, 0x1000);
                if (call.callGuest(8, kPadPushed, 0x21f0d8))
                    return;
            helpUp:
                if (r[2].ud[0] != 0)
                {
                    wB(call, kColumn) = 0;
                    row(3);
                    r[2].ud[0] = sx(r[2].uw[0] - 1);
                    r[1].ud[0] = sd(r[2].ud[0]) < 6 ? 1 : 0;
                    r[2].ud[0] = r[1].ud[0] != 0 ? 0x3c : 0x78;
                    wB(call, kCursor) = r[2].uw[0];
                }
                pad(call, 0x40);
                if (call.callGuest(8, kPadPushed, 0x21f14c))
                    return;
            helpOk:
                if (r[2].ud[0] != 0)
                {
                    r[4].ud[0] = 2;
                    wB(call, kMode) = 2;
                    wB(call, kTimer) = 0;
                    if (call.callGuest(8, kSePlay, 0x21f170))
                        return;
                    goto keysDone;
                }
                pad(call, 0x80);
                if (call.callGuest(8, kPadPushed, 0x21f18c))
                    return;
            helpCrossPushed:
                if (r[2].ud[0] != 0)
                {
                    if (call.callGuest(8, kInitOptionFlag, 0x21f19c))
                        return;
                    goto keysDone;
                }
                pad(call, 0x10);
                if (call.callGuest(8, kPadPushed, 0x21f1b8))
                    return;
            helpSquarePushed:
                if (r[2].ud[0] != 0)
                {
                    if (call.callGuest(8, kPrevOptionSetFunc, 0x21f1c8))
                        return;
                }
            }
        }
    keysDone:
        r[2].ud[0] = sx(wB(call, kCursor));
        if (r[17].ud[0] == r[2].ud[0])
        {
            r[2].ud[0] = sx(wB(call, kColumn));
            if (r[18].ud[0] == r[2].ud[0])
                goto movedPlayed;
        }
        r[4] = r[0];
        if (call.callGuest(8, kSePlay, 0x21f1f4))
            return;
    movedPlayed:
        pad(call, 0x20);
        if (call.callGuest(8, kPadPushed, 0x21f208))
            return;
    backPushed:
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = 2;
            wB(call, kMode) = 2;
            wB(call, kTimer) = 0;
            if (call.callGuest(8, kSePlay, 0x21f22c))
                return;
        }
    helpMessage:
        row(3);
        r[5].ud[0] = sx(r[2].uw[0] + 0x15d);
        r[3].ud[0] = sx(wB(call, kColumn));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == 1)
            r[5].ud[0] = 0x171;
        r[2].ud[0] = sx(wA(call, 0x3a0c));
        if (r[2].ud[0] == r[5].ud[0])
            goto out;
        mes(call);
        if (call.callGuest(8, kMakeMesWin, 0x21f288))
            return;
    out:
        r[2] = r[16];
        call.close(0x70, saves);
    }
    DC_RESUMES(0x21e9b0, 0x21ea08, 0x21ea10, 0x21ea28, 0x21ea68, 0x21ea84, 0x21eaa0, 0x21eab0, 0x21eac8, 0x21eae4,
        0x21eb10, 0x21eb20, 0x21eb34, 0x21eb98, 0x21ebd4, 0x21ec74, 0x21ecfc, 0x21ed80, 0x21eeac, 0x21eff0, 0x21f004,
        0x21f064, 0x21f0d8, 0x21f14c, 0x21f170, 0x21f18c, 0x21f19c, 0x21f1b8, 0x21f1c8, 0x21f1f4, 0x21f208, 0x21f22c,
        0x21f288);

    // void DrawMenuOption(): with the options loaded, their frame, their table (sliding in: x eased by a quarter of
    // the way each frame, its alpha by the mode's fade), the arrows, the cursor (eased to its row's place, a box of
    // four corners breathing with a 30-frame counter, and a spinning mark) and, unless off, the help window and its
    // message.
    DC_ROUTINE(0x21f2b0, "DrawMenuOption__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {30, 0x90}, {23, 0x80}, {22, 0x70},
            {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
        const auto gpFloat = [&](int32_t off) { return word(call, call.gpRelative(off)); };
        // f12 = from + f20 (or - f20), the fptosi's argument, from = register s + k as a float.
        const auto offset = [&](uint32_t value, bool minus) {
            f[0] = value;
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = minus ? bozo::fsub(call.ctx, f[0], f[20]) : bozo::fadd(call.ctx, f[0], f[20]);
        };
        // An eased coordinate: at kB + low, a quarter of the way to target (an int, as a float in f0).
        const auto ease = [&](uint32_t low, int target) {
            f[0] = r[target].uw[0];
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[1] = wB(call, low);
            f[0] = bozo::fsub(call.ctx, f[0], f[1]);
            f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            wB(call, low) = f[0];
        };
        switch (call.from)
        {
        case 0x21f2f0: goto modeSet;
        case 0x21f310: goto framed;
        case 0x21f424: goto scrolled;
        case 0x21f444: goto tableDrawn;
        case 0x21f464: goto arrowDrawn;
        case 0x21f62c: goto left;
        case 0x21f64c: goto top;
        case 0x21f670: goto right;
        case 0x21f690: goto bottom;
        case 0x21f6f0: goto corner1;
        case 0x21f730: goto corner2;
        case 0x21f770: goto corner3;
        case 0x21f7a8: goto corner4;
        case 0x21f7e8: goto cosDone;
        case 0x21f81c: goto sinDone;
        case 0x21f860: goto markX;
        case 0x21f87c: goto markY;
        case 0x21f8c4: goto shadowDrawn;
        case 0x21f8d0: goto spinX;
        case 0x21f8e0: goto spinY;
        case 0x21f908: goto spinDrawn;
        case 0x21f9d0: goto helpFrame;
        case 0x21f9e8: goto helpOffsets;
        case 0x21f9f4: goto helpX;
        case 0x21fa04: goto helpY;
        case 0x21fa20: goto helpWindow;
        case 0x21fa30: goto msgOffsets;
        case 0x21fa48: goto msgFramed;
        case 0x21fa60: goto msgX;
        case 0x21fa7c: goto msgY;
        case 0x21fa94: goto helpDrawn;
        case 0x21faa0: goto out;
        default: break;
        }
        call.open(0x1b0, saves);
        stack(call, 4) = f[21];
        stack(call, 0) = f[20];
        r[4] = r[0];
        if (call.callGuest(8, kMenuDrawMode, 0x21f2f0))
            return;
    modeSet:
        r[3].ud[0] = sh(hB(call, kLoaded));
        if (r[3].ud[0] == 0)
            goto out;
        r[4].ud[0] = sh(hB(call, kTextureId));
        if (call.callGuest(8, kMenuWindow, 0x21f310))
            return;
    framed:
        // The alpha (s0): 0x80, fading in (mode 1: 7 a frame) or out (mode 2), kept in 0..0x80.
        r[16].ud[0] = 0x80;
        r[3].ud[0] = sx(wB(call, kMode));
        if (r[3].ud[0] != 0)
        {
            r[2].ud[0] = 2;
            if (r[3].ud[0] == 2)
            {
                r[3].ud[0] = sx(wB(call, kTimer));
                r[2].ud[0] = sx(r[3].uw[0] << 3);
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                r[16].ud[0] = sx(r[16].uw[0] - r[2].uw[0]);
            }
            else
            {
                r[2].ud[0] = 1;
                if (r[3].ud[0] == 1)
                {
                    r[3].ud[0] = sx(wB(call, kTimer));
                    r[2].ud[0] = sx(r[3].uw[0] << 3);
                    r[16].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
                }
            }
        }
        r[2].ud[0] = sd(r[16].ud[0]) < 128 ? 1 : 0;
        if (r[2].ud[0] == 0)
            r[16].ud[0] = 0x80;
        if (sd(r[16].ud[0]) <= 0)
            r[16] = r[0];
        // The row (s4 = cursor / 10 - 1) and the choice (s5 = cursor % 10); the table's x eased to 0x88 for rows
        // 0..5, -0x1A8 for the second column.
        r[3].ud[0] = sx(wB(call, kCursor));
        r[2].ud[0] = 0xa;
        div(call, 3, 2);
        r[2].ud[0] = call.ctx->lo;
        r[20].ud[0] = sx(r[2].uw[0] - 1);
        r[2].ud[0] = 0xa;
        div(call, 3, 2);
        r[21].ud[0] = call.ctx->hi;
        r[1].ud[0] = sd(r[20].ud[0]) < 6 ? 1 : 0;
        r[2].ud[0] = r[1].ud[0] != 0 ? 0x88 : sx(0xfffffe58);
        f[0] = r[2].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[2] = wB(call, kScroll);
        f[1] = bozo::fsub(call.ctx, f[0], f[2]);
        r[2].ud[0] = 0x40800000;
        f[0] = 0x40800000;
        f[0] = bozo::fdiv(call.ctx, f[1], f[0]);
        f[12] = bozo::fadd(call.ctx, f[2], f[0]);
        wB(call, kScroll) = f[12];
        if (call.callGuest(8, kFptosi, 0x21f424))
            return;
    scrolled:
        r[17] = r[2];
        r[4] = r[17];
        r[5].ud[0] = 0x5a;
        r[6].ud[0] = 0x1ae;
        r[7].ud[0] = 0x122;
        r[8] = r[16];
        if (call.callGuest(8, kOptionMenuDraw, 0x21f444))
            return;
    tableDrawn:
        r[4].ud[0] = 1;
        r[1].ud[0] = sd(r[17].ud[0]) < -144 ? 1 : 0;
        if (r[1].ud[0] != 0)
            r[4] = r[0];
        r[5] = r[16];
        if (call.callGuest(8, kDrawOptionLRCur, 0x21f464))
            return;
    arrowDrawn:
        // The cursor's target (s1 x, s2 y): the help column's, or its row's and choice's.
        r[3].ud[0] = sx(wB(call, kColumn));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == 1)
        {
            r[17].ud[0] = 0x192;
            r[18].ud[0] = 0x126;
        }
        else
        {
            r[2].ud[0] = sx(r[21].uw[0] << 3);
            r[3].ud[0] = sx(r[2].uw[0] + r[21].uw[0]);
            r[2].ud[0] = sx(r[3].uw[0] << 3);
            r[2].ud[0] = sx(r[2].uw[0] - r[21].uw[0]);
            r[17].ud[0] = sx(r[2].uw[0] + 0x15c);
            r[2].ud[0] = 6;
            if (r[20].ud[0] == 6)
            {
                r[2].ud[0] = 3;
                if (r[21].ud[0] == 3)
                    r[17].ud[0] = 0x1c8;
                else
                {
                    r[2].ud[0] = sx(r[3].uw[0] << 2);
                    r[17].ud[0] = sx(r[2].uw[0] + 0x15c);
                }
            }
            r[1].ud[0] = sd(r[20].ud[0]) < 6 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[20].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] - r[20].uw[0]);
            }
            else
            {
                r[3].ud[0] = sx(r[20].uw[0] - 6);
                r[2].ud[0] = sx(r[3].uw[0] << 4);
                r[2].ud[0] = sx(r[2].uw[0] - r[3].uw[0]);
            }
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[18].ud[0] = sx(r[2].uw[0] + 0x5a);
        }
        f[0] = r[17].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[1] = wB(call, kCursorX);
        f[0] = bozo::fsub(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x40800000;
        f[2] = 0x40800000;
        f[0] = bozo::fdiv(call.ctx, f[0], f[2]);
        f[0] = bozo::fadd(call.ctx, f[1], f[0]);
        wB(call, kCursorX) = f[0];
        ease(kCursorY, 18);
        // Its width (s3).
        r[3].ud[0] = sx(wB(call, kColumn));
        r[2].ud[0] = 1;
        if (r[3].ud[0] == 1)
            r[19].ud[0] = 0x40;
        else
        {
            r[19].ud[0] = 0x3c;
            r[2].ud[0] = 6;
            if (r[20].ud[0] == 6)
            {
                r[2].ud[0] = 3;
                if (r[21].ud[0] != 3)
                    r[19].ud[0] = 0x24;
            }
        }
        r[6].ud[0] = sx(wB(call, kMode));
        r[2].ud[0] = 2;
        if (r[6].ud[0] != 2)
        {
            r[3].ud[0] = 1;
            if (r[6].ud[0] != 1)
            {
                // The cursor: its four corners, f20 = 0x2A188C * the breathing counter apart.
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(w.optionBlinkStarted))));
                if (r[2].ud[0] == 0)
                {
                    w.optionBlink = 0;
                    w.optionBlinkStarted = static_cast<uint8_t>(r[3].uw[0]);
                }
                r[2].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(w.optionSpinStarted))));
                if (r[2].ud[0] == 0)
                {
                    w.optionSpin = 0;
                    r[2].ud[0] = 1;
                    w.optionSpinStarted = 1;
                }
                r[2].ud[0] = sx(r[17].uw[0] + 0x14);
                f[0] = r[2].uw[0];
                f[2] = bozo::ps2f::fromInt(f[0]);
                f[0] = static_cast<uint32_t>(w.optionBlink);
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpFloat(-0x7f64);
                f[20] = bozo::fmul(call.ctx, f[0], f[1]);
                f[12] = bozo::fadd(call.ctx, f[2], f[20]);
                if (call.callGuest(8, kFptosi, 0x21f62c))
                    return;
            left:
                r[30] = r[2];
                r[2].ud[0] = sx(r[18].uw[0] - 9);
                offset(r[2].uw[0], false);
                if (call.callGuest(8, kFptosi, 0x21f64c))
                    return;
            top:
                r[22] = r[2];
                r[2].ud[0] = sx(r[17].uw[0] + 0x14);
                r[2].ud[0] = sx(r[2].uw[0] + r[19].uw[0]);
                offset(r[2].uw[0], true);
                if (call.callGuest(8, kFptosi, 0x21f670))
                    return;
            right:
                r[23] = r[2];
                r[2].ud[0] = sx(r[18].uw[0] + 0x11);
                offset(r[2].uw[0], true);
                if (call.callGuest(8, kFptosi, 0x21f690))
                    return;
            bottom:
                r[17] = r[2];
                r[2].ud[0] = 0x290000;
                r[2].ud[0] = sx(0x293f50);
                r[3].ud[0] = sx(call.sp() + 0xb0);
                load128(call, 2, r[2].uw[0]);
                store128(call, r[3].uw[0], 2);
                r[19].ud[0] = sx(stack(call, 0xbc));
                r[18].ud[0] = sx(stack(call, 0xb8));
                r[20].ud[0] = sx(stack(call, 0xb4));
                r[2].ud[0] = sx(stack(call, 0xb0));
                rect(call, 0xe0, r[2].uw[0], r[20].uw[0], r[18].uw[0], r[19].uw[0]);
                rect(call, 0xd0, r[30].uw[0], r[22].uw[0], r[18].uw[0], r[19].uw[0]);
                sprite(call, 0xd0, 0xe0, 16);
                if (call.callGuest(8, kSprite, 0x21f6f0))
                    return;
            corner1:
                r[2].ud[0] = sx(stack(call, 0xb0));
                r[21].ud[0] = sx(r[2].uw[0] + r[18].uw[0]);
                rect(call, 0x100, r[21].uw[0], r[20].uw[0], r[18].uw[0], r[19].uw[0]);
                rect(call, 0xf0, r[23].uw[0], r[22].uw[0], r[18].uw[0], r[19].uw[0]);
                sprite(call, 0xf0, 0x100, 16);
                if (call.callGuest(8, kSprite, 0x21f730))
                    return;
            corner2:
                r[20].ud[0] = sx(r[20].uw[0] + r[19].uw[0]);
                r[2].ud[0] = sx(stack(call, 0xb0));
                rect(call, 0x120, r[2].uw[0], r[20].uw[0], r[18].uw[0], r[19].uw[0]);
                rect(call, 0x110, r[30].uw[0], r[17].uw[0], r[18].uw[0], r[19].uw[0]);
                sprite(call, 0x110, 0x120, 16);
                if (call.callGuest(8, kSprite, 0x21f770))
                    return;
            corner3:
                rect(call, 0x140, r[21].uw[0], r[20].uw[0], r[18].uw[0], r[19].uw[0]);
                rect(call, 0x130, r[23].uw[0], r[17].uw[0], r[18].uw[0], r[19].uw[0]);
                sprite(call, 0x130, 0x140, 16);
                if (call.callGuest(8, kSprite, 0x21f7a8))
                    return;
            corner4:
                r[2].ud[0] = sx(static_cast<uint32_t>(w.optionBlink));
                r[2].ud[0] = sx(r[2].uw[0] + 1);
                w.optionBlink = static_cast<int32_t>(r[2].uw[0]);
                r[2].ud[0] = sx(static_cast<uint32_t>(w.optionBlink));
                if (sd(r[2].ud[0]) < 0)
                    w.optionBlink = 0;
                else
                {
                    r[2].ud[0] = sd(r[2].ud[0]) < 30 ? 1 : 0;
                    if (r[2].ud[0] == 0)
                        w.optionBlink = 0;
                }
                // The mark, circling the cursor (7 by 5) with the spin counter.
                f[0] = static_cast<uint32_t>(w.optionSpin);
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpFloat(-0x7e4c);
                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                if (call.callGuest(8, kCosf, 0x21f7e8))
                    return;
            cosDone:
                r[2].ud[0] = 0x40e00000;
                f[1] = 0x40e00000;
                f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                f[0] = wB(call, kCursorX);
                f[20] = bozo::fadd(call.ctx, f[0], f[1]);
                f[0] = static_cast<uint32_t>(w.optionSpin);
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpFloat(-0x7e48);
                f[12] = bozo::fmul(call.ctx, f[0], f[1]);
                if (call.callGuest(8, kSinf, 0x21f81c))
                    return;
            sinDone:
                r[2].ud[0] = 0x40a00000;
                f[2] = 0x40a00000;
                f[1] = bozo::fmul(call.ctx, f[2], f[0]);
                f[0] = wB(call, kCursorY);
                f[21] = bozo::fadd(call.ctx, f[0], f[1]);
                rect(call, 0xc0, 0xd2, 0xf8, 0x20, 0x20);
                r[2].ud[0] = 0x20;
                f[12] = bozo::fadd(call.ctx, f[2], f[20]);
                if (call.callGuest(8, kFptosi, 0x21f860))
                    return;
            markX:
                stack(call, 0x150) = r[2].uw[0];
                r[2].ud[0] = 0x40400000;
                f[0] = 0x40400000;
                f[12] = bozo::fadd(call.ctx, f[0], f[21]);
                if (call.callGuest(8, kFptosi, 0x21f87c))
                    return;
            markY:
                stack(call, 0x154) = r[2].uw[0];
                r[2].ud[0] = 0x20;
                stack(call, 0x158) = 0x20;
                stack(call, 0x15c) = 0x20;
                // Its shadow, black at alpha * 100 / 128.
                r[2].ud[0] = sx(r[16].uw[0] << 2);
                r[3].ud[0] = sx(r[2].uw[0] + r[16].uw[0]);
                r[2].ud[0] = sx(r[3].uw[0] << 2);
                r[2].ud[0] = sx(r[3].uw[0] + r[2].uw[0]);
                r[2].ud[0] = sx(r[2].uw[0] << 2);
                r[10].ud[0] = sx(static_cast<uint32_t>(static_cast<int32_t>(r[2].uw[0]) >> 7));
                r[4].ud[0] = sx(w.optionTexture);
                r[5].ud[0] = sx(call.sp() + 0x150);
                r[6].ud[0] = sx(call.sp() + 0xc0);
                r[7] = r[0], r[8] = r[0], r[9] = r[0];
                if (call.callGuest(8, kSpriteRGB, 0x21f8c4))
                    return;
            shadowDrawn:
                f[12] = f[20];
                if (call.callGuest(8, kFptosi, 0x21f8d0))
                    return;
            spinX:
                stack(call, 0x160) = r[2].uw[0];
                f[12] = f[21];
                if (call.callGuest(8, kFptosi, 0x21f8e0))
                    return;
            spinY:
                stack(call, 0x164) = r[2].uw[0];
                r[2].ud[0] = 0x20;
                stack(call, 0x168) = 0x20;
                stack(call, 0x16c) = 0x20;
                sprite(call, 0x160, 0xc0, 16);
                if (call.callGuest(8, kSprite, 0x21f908))
                    return;
            spinDrawn:
                r[2].ud[0] = sx(static_cast<uint32_t>(w.optionSpin));
                r[2].ud[0] = sx(r[2].uw[0] + 1);
                w.optionSpin = static_cast<int32_t>(r[2].uw[0]);
                r[2].ud[0] = sx(static_cast<uint32_t>(w.optionSpin));
                r[1].ud[0] = 0x100000;
                r[1].ud[0] = r[1].ud[0] | 0x7ac1;
                r[1].ud[0] = sd(r[2].ud[0]) < sd(r[1].ud[0]) ? 1 : 0;
                if (r[1].ud[0] == 0 || sd(r[2].ud[0]) < 0)
                    w.optionSpin = 0;
            }
        }
        r[2].ud[0] = sx(wB(call, kMode));
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(wB(call, kTimer));
            r[2].ud[0] = sx(r[2].uw[0] + 1);
            wB(call, kTimer) = r[2].uw[0];
        }
        else
            wB(call, kTimer) = 0;
        r[2].ud[0] = sx(wB(call, kHelpOff));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0xb3;
            stack(call, 0x180) = 0xb3;
            r[2].ud[0] = 0x118;
            stack(call, 0x184) = 0x118;
            r[4].ud[0] = 0xaa;
            stack(call, 0x188) = 0xaa;
            r[3].ud[0] = 0x28;
            stack(call, 0x18c) = 0x28;
            r[2].ud[0] = 0x50;
            rect(call, 0x170, 0x50, 0x28, 0xaa, 0x28);
            sprite(call, 0x170, 0x180, 16);
            if (call.callGuest(8, kSprite, 0x21f9d0))
                return;
        helpFrame:
            r[4].ud[0] = sx(call.sp() + 0x198);
            r[5].ud[0] = sx(call.sp() + 0x19c);
            r[6].ud[0] = sx(call.sp() + 0x1a0);
            r[7].ud[0] = sx(call.sp() + 0x1a4);
            if (call.callGuest(8, kHelpWinOffset, 0x21f9e8))
                return;
        helpOffsets:
            f[12] = stack(call, 0x198);
            if (call.callGuest(8, kFptosi, 0x21f9f4))
                return;
        helpX:
            r[17] = r[2];
            f[12] = stack(call, 0x19c);
            if (call.callGuest(8, kFptosi, 0x21fa04))
                return;
        helpY:
            r[4] = r[17];
            r[5] = r[2];
            f[12] = stack(call, 0x1a0);
            f[13] = stack(call, 0x1a4);
            r[6] = r[16];
            if (call.callGuest(8, kHelpWindow, 0x21fa20))
                return;
        helpWindow:
            r[4].ud[0] = sx(call.sp() + 0x1a8);
            r[5].ud[0] = sx(call.sp() + 0x1ac);
            if (call.callGuest(8, kHelpMsgOffset, 0x21fa30))
                return;
        msgOffsets:
            wA(call, 0x3a24) = r[16].uw[0];
            r[4].ud[0] = sx(wA(call, 0x3a9c));
            if (call.callGuest(8, kMenuWindow, 0x21fa48))
                return;
        msgFramed:
            f[1] = stack(call, 0x198);
            f[0] = stack(call, 0x1a8);
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, kFptosi, 0x21fa60))
                return;
        msgX:
            r[16] = r[2];
            f[1] = stack(call, 0x19c);
            f[0] = stack(call, 0x1ac);
            f[0] = bozo::ps2f::fromInt(f[0]);
            f[12] = bozo::fadd(call.ctx, f[1], f[0]);
            if (call.callGuest(8, kFptosi, 0x21fa7c))
                return;
        msgY:
            r[3].ud[0] = kA;
            r[4].ud[0] = sx(kMes);
            r[5] = r[16];
            r[6] = r[2];
            if (call.callGuest(8, kDrawMenuClsMes, 0x21fa94))
                return;
        }
    helpDrawn:
        r[4].ud[0] = 1;
        if (call.callGuest(8, kMenuDrawMode, 0x21faa0))
            return;
    out:
        f[21] = stack(call, 4);
        f[20] = stack(call, 0);
        call.close(0x1b0, saves);
    }
    DC_RESUMES(0x21f2b0, 0x21f2f0, 0x21f310, 0x21f424, 0x21f444, 0x21f464, 0x21f62c, 0x21f64c, 0x21f670, 0x21f690,
        0x21f6f0, 0x21f730, 0x21f770, 0x21f7a8, 0x21f7e8, 0x21f81c, 0x21f860, 0x21f87c, 0x21f8c4, 0x21f8d0, 0x21f8e0,
        0x21f908, 0x21f9d0, 0x21f9e8, 0x21f9f4, 0x21fa04, 0x21fa20, 0x21fa30, 0x21fa48, 0x21fa60, 0x21fa7c, 0x21fa94,
        0x21faa0);

    // AtoraNameDraw(int): it calls MenuTextureReload, fptosi, SearchAtoraInfo, GetAtraMsgNo, GetMsgLengthMenu,
    // GetMenuLangFlag, GetMsgLengthCharaName, ClsMes::MakeMesWin and others.
    DC_ROUTINE(0x21dc60, "AtoraNameDraw__Fi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x21dc8c: goto L21dc8c;
        case 0x21dca4: goto L21dca4;
        case 0x21dd0c: goto L21dd0c;
        case 0x21dd4c: goto L21dd4c;
        case 0x21dd68: goto L21dd68;
        case 0x21dda0: goto L21dda0;
        case 0x21ddac: goto L21ddac;
        case 0x21ddcc: goto L21ddcc;
        case 0x21de14: goto L21de14;
        case 0x21de20: goto L21de20;
        case 0x21dea4: goto L21dea4;
        case 0x21dd1c: goto L21dd1c;
        case 0x21df14: goto L21df14;
        case 0x21dec8: goto L21dec8;
        case 0x21dfd0: goto L21dfd0;
        case 0x21dfe0: goto L21dfe0;
        case 0x21dfe8: goto L21dfe8;
        case 0x21dff8: goto L21dff8;
        default: break;
        }
        call.open(0x70, saves);
        r[1].ud[0] = 0x1da0000;
        r[4].ud[0] = sx(atoraNameMes(call.ram).fontTexture);
        if (call.callGuest(8, 0x22d0e0, 0x21dc8c)) // MenuTextureReload
            return;
    L21dc8c:
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).part));
        r[16].ud[0] = sx(r[2].uw[0] - 0x1);
        r[6] = {};
        goto L21dcc4;
    L21dca4:
        r[7].ud[0] = sx(r[6].uw[0] << 2);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = 0x1da69b0;
        r[2].ud[0] = sx(r[2].uw[0] + r[7].uw[0]);
        r[3].ud[0] = sx(word(call, r[2].uw[0]));
        r[2].ud[0] = sx(r[7].uw[0] + call.sp());
        word(call, r[2].uw[0] + 0x60) = r[3].uw[0];
        r[6].ud[0] = sx(r[6].uw[0] + 0x1);
    L21dcc4:
        r[2].ud[0] = sd(r[6].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x21dca4))
                return;
            goto L21dca4;
        }
        r[1].ud[0] = 0x1db0000;
        r[2].ud[0] = sx(menuAtoraSel(call.ram).listY);
        r[2].ud[0] = sx(r[2].uw[0] + 0x5c);
        f[0] = r[2].uw[0];
        f[2] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x43020000;
        f[1] = r[2].uw[0];
        f[0] = r[16].uw[0];
        f[0] = bozo::ps2f::fromInt(f[0]);
        f[0] = bozo::fmul(call.ctx, f[1], f[0]);
        f[12] = bozo::fadd(call.ctx, f[2], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x21dd0c)) // fptosi
            return;
    L21dd0c:
        r[17] = r[2];
        r[18] = {};
        goto L21deb0;
    L21dd1c:
        r[2].ud[0] = sd(r[17].ud[0]) < 96 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[1].ud[0] = sd(r[17].ud[0]) < 342 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto L21dd40;
        }
        r[19].ud[0] = 0x3e7;
        goto L21dd78;
    L21dd40:
        r[4] = r[16];
        if (call.callGuest(8, 0x218470, 0x21dd4c)) // SearchAtoraInfo
            return;
    L21dd4c:
        if (r[2].ud[0] != 0)
        {
            r[1].ud[0] = 0x1db0000;
            r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).village));
            r[5].ud[0] = sx(word(call, r[2].uw[0]));
            if (call.callGuest(8, 0x218cc0, 0x21dd68)) // GetAtraMsgNo
                return;
        L21dd68:
            r[19] = r[2];
        }
        else
        {
            r[19].ud[0] = 0x3e7;
        }
    L21dd78:
        r[3].ud[0] = sx(r[18].uw[0] << 2);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = 0x1da69b0;
        r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
        word(call, r[2].uw[0]) = r[19].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        r[5] = r[19];
        if (call.callGuest(8, 0x218170, 0x21dda0)) // GetMsgLengthMenu
            return;
    L21dda0:
        r[20] = r[2];
        if (call.callGuest(8, 0x22ba00, 0x21ddac)) // GetMenuLangFlag
            return;
    L21ddac:
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = 0x3e8;
            if (r[19].ud[0] == r[2].ud[0])
            {
                r[4] = {};
                if (call.callGuest(8, 0x23cde0, 0x21ddcc)) // GetMsgLengthCharaName
                    return;
            L21ddcc:
                r[20].ud[0] = sx(r[2].uw[0] + 0x3);
            }
        }
        f[0] = r[20].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x41200000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fdiv(call.ctx, f[1], f[0]);
        r[2].ud[0] = 0x42680000;
        f[0] = r[2].uw[0];
        f[1] = bozo::fmul(call.ctx, f[0], f[1]);
        r[2].ud[0] = 0x433a0000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fsub(call.ctx, f[0], f[1]);
        if (call.callGuest(8, 0x1110b0, 0x21de14)) // fptosi
            return;
    L21de14:
        r[20] = r[2];
        if (call.callGuest(8, 0x22ba00, 0x21de20)) // GetMenuLangFlag
            return;
    L21de20:
        if (sd(r[2].ud[0]) > 0)
        {
            r[2].ud[0] = 0x7d1;
            if (r[19].ud[0] == r[2].ud[0])
            {
                r[20].ud[0] = sx(r[20].uw[0] + 0x6);
            }
            r[2].ud[0] = 0x7d2;
            if (r[19].ud[0] == r[2].ud[0])
            {
                r[20].ud[0] = sx(r[20].uw[0] + 0x8);
            }
        }
        if (sd(r[18].ud[0]) >= 0)
        {
            r[1].ud[0] = sd(r[18].ud[0]) < 10 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[3].ud[0] = sx(r[18].uw[0] << 3);
                r[2].ud[0] = 0x1da0000;
                r[2].ud[0] = 0x1da6a20;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                word(call, r[2].uw[0]) = r[20].uw[0];
                r[2].ud[0] = 0x1da0000;
                r[2].ud[0] = 0x1da6a24;
                r[2].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                word(call, r[2].uw[0]) = r[17].uw[0];
            }
        }
        f[0] = r[17].uw[0];
        f[1] = bozo::ps2f::fromInt(f[0]);
        r[2].ud[0] = 0x43020000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fadd(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x21dea4)) // fptosi
            return;
    L21dea4:
        r[17] = r[2];
        r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        r[18].ud[0] = sx(r[18].uw[0] + 0x1);
    L21deb0:
        r[2].ud[0] = sd(r[18].ud[0]) < 3 ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x21dd1c))
                return;
            goto L21dd1c;
        }
        r[4] = {};
        goto L21df20;
    L21dec8:
        r[5].ud[0] = sx(r[4].uw[0] << 2);
        r[2].ud[0] = 0x1da0000;
        r[2].ud[0] = 0x1da69b0;
        r[3].ud[0] = sx(r[2].uw[0] + r[5].uw[0]);
        r[2].ud[0] = sx(r[5].uw[0] + call.sp());
        r[3].ud[0] = sx(word(call, r[3].uw[0]));
        r[2].ud[0] = sx(word(call, r[2].uw[0] + 0x60));
        r[2].ud[0] = r[3].ud[0] ^ r[2].ud[0];
        r[2].ud[0] = 0 < r[2].ud[0] ? 1 : 0;
        if (r[2].ud[0] != 0)
        {
            r[2].ud[0] = sx(0xffffffff);
            r[1].ud[0] = 0x1da0000;
            atoraNameMes(call.ram).mesId = r[2].uw[0];
            r[2].ud[0] = 0x1da0000;
            r[4].ud[0] = 0x1da52d0;
            r[5].ud[0] = 0xd2;
            if (call.callGuest(8, 0x150550, 0x21df14)) // ClsMes::MakeMesWin
                return;
        L21df14:
        }
        else
        {
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L21df20:
            r[2].ud[0] = sd(r[4].ud[0]) < 3 ? 1 : 0;
            if (r[2].ud[0] != 0)
            {
                if (call.checkpoint(32, 0x21dec8))
                    return;
                goto L21dec8;
            }
        }
        r[1].ud[0] = 0x1db0000;
        r[4].ud[0] = static_cast<uint64_t>(static_cast<int16_t>(menuAtoraSel(call.ram).plateAlpha));
        r[1].ud[0] = 0x1db0000;
        r[3].ud[0] = sx(menuAtoraSel(call.ram).step);
        r[2].ud[0] = 8;
        if (r[3].ud[0] == r[2].ud[0])
            goto L21dfb4;
        r[2].ud[0] = 9;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[2].ud[0] = 7;
            if (r[3].ud[0] != r[2].ud[0])
            {
                goto L21dfb8;
            }
            r[3].ud[0] = 0x80;
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(menuAtoraSel(call.ram).frames);
            r[2].ud[0] = sx(r[2].uw[0] << 1);
            r[4].ud[0] = sx(r[3].uw[0] - r[2].uw[0]);
            if (sd(r[4].ud[0]) >= 0)
                goto L21dfb8;
            r[4] = {};
        }
        else
        {
            r[1].ud[0] = 0x1db0000;
            r[2].ud[0] = sx(menuAtoraSel(call.ram).frames);
            r[4].ud[0] = sx(r[2].uw[0] << 1);
            r[1].ud[0] = sd(r[4].ud[0]) < 129 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[4].ud[0] = 0x80;
                goto L21dfb8;
            L21dfb4:
                r[4] = {};
            }
        }
    L21dfb8:
        r[1].ud[0] = 0x1da0000;
        atoraNameMes(call.ram).alpha = r[4].uw[0];
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        if (call.callGuest(8, 0x14dd90, 0x21dfd0)) // ClsMes::Step
            return;
    L21dfd0:
        r[2].ud[0] = 0x1da0000;
        r[4].ud[0] = 0x1da52d0;
        if (call.callGuest(8, 0x153310, 0x21dfe0)) // ClsMes::DrawMesWin
            return;
    L21dfe0:
        if (call.callGuest(8, 0x21a090, 0x21dfe8)) // GetMenuAtraEventFlag
            return;
    L21dfe8:
        if (r[2].ud[0] == 0)
        {
            if (call.callGuest(8, 0x21d890, 0x21dff8)) // AtoraBoardFadeEffect
                return;
        }
    L21dff8:
        goto out;
    out:
        call.close(0x70, saves);
    }
    DC_RESUMES(0x21dc60, 0x21dc8c, 0x21dca4, 0x21dd0c, 0x21dd4c, 0x21dd68, 0x21dda0, 0x21ddac, 0x21ddcc, 0x21de14,
               0x21de20, 0x21dea4, 0x21dd1c, 0x21df14, 0x21dec8, 0x21dfd0, 0x21dfe0, 0x21dfe8, 0x21dff8);

    // InitOptionFlag(): a leaf (no calls).
    DC_ROUTINE(0x21e910, "InitOptionFlag__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x21e91c: goto L21e91c;
        default: break;
        }
        r[5] = {};
        goto L21e934;
    L21e91c:
        r[4].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = 0x1db0000;
        r[3].ud[0] = 0x1da8a64;
        r[3].ud[0] = sx(r[3].uw[0] + r[4].uw[0]);
        word(call, r[3].uw[0]) = 0;
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L21e934:
        r[3].ud[0] = sd(r[5].ud[0]) < 12 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x21e91c))
                return;
            goto L21e91c;
        }
        r[3].ud[0] = 1;
        r[1].ud[0] = 0x1db0000;
        optionMenu(call.ram).minimapMode = r[3].uw[0];
        return;
    }
    DC_RESUMES(0x21e910, 0x21e91c);

    // PrevOptionSetFunc(): a leaf (no calls).
    DC_ROUTINE(0x21e960, "PrevOptionSetFunc__Fv", leaf, v0)
    {
        auto &r = call.ctx->r;
        switch (call.from)
        {
        case 0x21e96c: goto L21e96c;
        default: break;
        }
        r[5] = {};
        goto L21e994;
    L21e96c:
        r[6].ud[0] = sx(r[5].uw[0] << 2);
        r[3].ud[0] = 0x1db0000;
        r[3].ud[0] = 0x1da8a94;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        r[4].ud[0] = sx(word(call, r[3].uw[0]));
        r[3].ud[0] = 0x1db0000;
        r[3].ud[0] = 0x1da8a64;
        r[3].ud[0] = sx(r[3].uw[0] + r[6].uw[0]);
        word(call, r[3].uw[0]) = r[4].uw[0];
        r[5].ud[0] = sx(r[5].uw[0] + 0x1);
    L21e994:
        r[3].ud[0] = sd(r[5].ud[0]) < 12 ? 1 : 0;
        if (r[3].ud[0] != 0)
        {
            if (call.checkpoint(32, 0x21e96c))
                return;
            goto L21e96c;
        }
        return;
    }
    DC_RESUMES(0x21e960, 0x21e96c);
}
