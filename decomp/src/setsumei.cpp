// The title overlay's (module "title") instructions screen, Setsumei: one frame of it. Two blink clocks (30 frames a
// step, 2 and 3 steps) fade sprite groups in and out (alpha 128, then down by 8 a frame); eleven sprites are drawn on
// every page; page 5 (0x1DE1B14) adds six, the other pages three objects that home in on a point above the screen,
// turning toward it, fading as they rise and starting again from the bottom; two more such objects fly on every page;
// page 6 adds one sprite. Its 22 statics and their first-call bytes left guest RAM for the native world (world.h:
// setsumei...); this is their only reader and writer.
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
        constexpr uint32_t kDpMul = 0x10fe78, kDpToFp = 0x110648, kFpToDp = 0x111240, kFptosi = 0x1110b0,
                           kCos = 0x11cfd0, kSin = 0x11d310, kAtan2f = 0x11dd40, kPacket = 0x12e280,
                           kGetTexture = 0x1312d0, kSet2DSprite = 0x15c310;
        constexpr uint32_t kTextures = 0x1c75870, kSheet = 0x1ddfe40, kPage = 0x1de1b14;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t sbyte(uint8_t v) { return sx(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(v)))); }

        // A static: set to its first value on the first call.
        template <typename T> void first(const Call &call, uint8_t &started, T &field, uint32_t value)
        {
            call.ctx->r[2].ud[0] = sbyte(started);
            if (call.ctx->r[2].ud[0] != 0)
                return;
            field = static_cast<T>(value);
            call.ctx->r[2].ud[0] = 1;
            started = 1;
        }
        // A blink clock: count to 31, then the next step of steps.
        void blink(const Call &call, int32_t &count, int32_t &step, int64_t steps)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = sx(static_cast<uint32_t>(count) + 1);
            count = static_cast<int32_t>(r[2].uw[0]);
            r[2].ud[0] = sx(static_cast<uint32_t>(count));
            r[1].ud[0] = sd(r[2].ud[0]) < 31 ? 1 : 0;
            if (r[1].ud[0] != 0)
                return;
            count = 0;
            r[2].ud[0] = sx(static_cast<uint32_t>(step) + 1);
            step = static_cast<int32_t>(r[2].uw[0]);
            r[2].ud[0] = sx(static_cast<uint32_t>(step));
            r[1].ud[0] = sd(r[2].ud[0]) < steps ? 1 : 0;
            if (r[1].ud[0] == 0)
                step = 0;
        }
        // An alpha fading out: down by 8 while above 0.
        void fade(const Call &call, int32_t &alpha)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = sx(static_cast<uint32_t>(alpha));
            if (sd(r[2].ud[0]) <= 0)
                return;
            r[2].ud[0] = sx(r[2].uw[0] - 8);
            alpha = static_cast<int32_t>(r[2].uw[0]);
        }
        void lit(const Call &call, int32_t &alpha)
        {
            call.ctx->r[2].ud[0] = 0x80;
            alpha = 0x80;
        }

        // The fixed sprites: the screen rectangle at sp + at, the texture's at sp + at + 0x10 (set2DSprite's two
        // CRects), what r2..r4 hold after the original stores them (kKeep: untouched), the texture's name, the alpha
        // (0: 128, else 1 + its index in the alphas) and the return address of the first of its three calls.
        constexpr int32_t kKeep = -1;
        struct Sprite
        {
            uint16_t at;
            uint16_t words[8];
            int32_t r2, r3, r4;
            uint32_t name;
            int alpha;
            uint32_t ret;
        };
        constexpr Sprite kSprites[] = {
            {0x40, {0, 0, 0x280, 0x1c0, 0, 0, 0x280, 0x1c0}, 0x1c0, 0x280, kKeep, 0x1ddfe38, 0, 0x1dc7130},
            {0x60, {0x21c, 0xed, 0x58, 0x77, 0x59, 0xce, 0x58, 0x77}, 0xed, 0x77, 0x58, kSheet, 1, 0x1dc71ac},
            {0x80, {0x21c, 0xed, 0x58, 0x77, 0, 0xce, 0x58, 0x77}, 0xed, 0x77, 0x58, kSheet, 2, 0x1dc7224},
            {0xa0, {0x1c2, 0x19, 0x69, 0x69, 0x75, 0x1c0, 0x69, 0x69}, 0x19, 0x69, kKeep, kSheet, 3, 0x1dc729c},
            {0xc0, {0x1c2, 0x19, 0x69, 0x69, 0xde, 0x1c0, 0x69, 0x69}, 0x19, 0x69, kKeep, kSheet, 4, 0x1dc7314},
            {0xe0, {0x1c2, 0x19, 0x69, 0x69, 0x147, 0x1c0, 0x69, 0x69}, 0x19, 0x69, kKeep, kSheet, 5, 0x1dc738c},
            {0x100, {0x15e, 0x82, 0xd0, 0x3a, 0x1b0, 0x1c0, 0xd0, 0x3a}, 0x82, 0x3a, 0xd0, kSheet, 3, 0x1dc7408},
            {0x120, {0x15e, 0x82, 0xd0, 0x3a, 0x1b0, 0x1fa, 0xd0, 0x3a}, 0x82, 0x3a, 0xd0, kSheet, 4, 0x1dc7484},
            {0x140, {0x15e, 0x82, 0xd0, 0x3a, 0x1b0, 0x234, 0xd0, 0x3a}, 0x82, 0x3a, 0xd0, kSheet, 5, 0x1dc7500},
            {0x160, {0x64, 0xaf, 0x75, 0x38, 0, 0x145, 0x75, 0x38}, 0xaf, 0x38, 0x75, kSheet, 1, 0x1dc7578},
            {0x180, {0x64, 0xaf, 0x75, 0x38, 0, 0x17d, 0x75, 0x38}, 0xaf, 0x38, 0x75, kSheet, 2, 0x1dc75f0},
            // Page 5.
            {0x1a0, {6, 0xe5, 0xb2, 0xb2, 0x184, 0, 0xb2, 0xb2}, 0xe5, 0xb2, kKeep, kSheet, 1, 0x1dc7678},
            {0x1c0, {0xb8, 0xe5, 0xb2, 0xb2, 0x184, 0, 0xb2, 0xb2}, 0xe5, 0xb2, kKeep, kSheet, 1, 0x1dc76ec},
            {0x1e0, {0x16a, 0xe5, 0xb2, 0xb2, 0x184, 0, 0xb2, 0xb2}, 0xe5, 0xb2, kKeep, kSheet, 1, 0x1dc7760},
            {0x200, {6, 0xe5, 0xb2, 0xb2, 0xd2, 0, 0xb2, 0xb2}, 0xe5, 0xb2, kKeep, kSheet, 2, 0x1dc77d4},
            {0x220, {0xb8, 0xe5, 0xb2, 0xb2, 0xd2, 0, 0xb2, 0xb2}, 0xe5, 0xb2, kKeep, kSheet, 2, 0x1dc7848},
            {0x240, {0x16a, 0xe5, 0xb2, 0xb2, 0xd2, 0, 0xb2, 0xb2}, 0xe5, 0xb2, kKeep, kSheet, 2, 0x1dc78bc},
            // Page 6.
            {0x300, {0x28, 0xb4, 0x1cf, 0xce, 0xb1, 0xce, 0x1cf, 0xf2}, 0xb4, 0x1cf, 0xce, kSheet, 1, 0x1dc85a0},
        };
        constexpr int kEvery = 11, kPage5 = 17, kPage6 = 18;

        // The homing objects: their fields, the point they head for (x; y is -100), where they start again, the
        // sprite's rectangles at sp + at. Each one's code is the first's moved by 0x250.
        struct Homing
        {
            uint32_t World::*x;
            uint32_t World::*y;
            uint32_t World::*angle;
            uint32_t target, start;
            uint32_t at;
        };
        constexpr Homing kHoming[] = {
            {&World::setsumeiX1, &World::setsumeiY1, &World::setsumeiAngle1, 0xc2c80000, 0x40c00000, 0x260},
            {&World::setsumeiX2, &World::setsumeiY2, &World::setsumeiAngle2, 0x43fa0000, 0x43380000, 0x280},
            {&World::setsumeiX3, &World::setsumeiY3, &World::setsumeiAngle3, 0x44610000, 0x43b50000, 0x2a0},
        };
        constexpr uint32_t kHomingRet[18] = {0x1dc7a1c, 0x1dc7a68, 0x1dc7a74, 0x1dc7a88, 0x1dc7a94, 0x1dc7aac,
                                             0x1dc7ab8, 0x1dc7acc, 0x1dc7ad8, 0x1dc7b2c, 0x1dc7b98, 0x1dc7bc0,
                                             0x1dc7bd0, 0x1dc7bdc, 0x1dc7bec, 0x1dc7c08, 0x1dc7c28, 0x1dc7c44};
        uint32_t homingRet(int k, int step) { return kHomingRet[step] + 0x250 * static_cast<uint32_t>(k); }

        // The two flying objects: x, y; the point they head for (x, y), computed y first for the first one; where
        // they start again; the sprite at sp + at. The second's code is the first's moved by 0x1F0 (0x1FC after its
        // longer restart).
        struct Flying
        {
            uint32_t World::*x;
            uint32_t World::*y;
            uint32_t toX, toY;
            bool yFirst;
            uint32_t at;
        };
        constexpr Flying kFlying[] = {
            {&World::setsumeiX4, &World::setsumeiY4, 0x42200000, 0x43340000, true, 0x2c0},
            {&World::setsumeiX5, &World::setsumeiY5, 0x43700000, 0x43340000, false, 0x2e0},
        };
        constexpr uint32_t kFlyingRet[17] = {0x1dc8188, 0x1dc8198, 0x1dc81a4, 0x1dc81b8, 0x1dc81c4, 0x1dc81dc,
                                             0x1dc81e8, 0x1dc81fc, 0x1dc8208, 0x1dc825c, 0x1dc82cc, 0x1dc82dc,
                                             0x1dc82e8, 0x1dc82f8, 0x1dc8314, 0x1dc8334, 0x1dc8350};
        uint32_t flyingRet(int k, int step) { return kFlyingRet[step] + (k ? (step < 10 ? 0x1f0u : 0x1fcu) : 0u); }

        // f12 to an int (fptosi), and the double steps: fptodp, then sin or cos, times a double, back to a float.
        void times(const Call &call, uint32_t high)
        {
            auto &r = call.ctx->r;
            r[3].ud[0] = high;
            r[4].ud[0] = r[3].ud[0] << 32;
            r[5] = r[2];
        }
    }

    // void Setsumei()
    DC_OVERLAY_ROUTINE(title, 0x1dc6e70, "Setsumei__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        int32_t *const alphas[] = {&w.setsumeiAlphaA, &w.setsumeiAlphaB, &w.setsumeiAlphaC0, &w.setsumeiAlphaC1,
                                   &w.setsumeiAlphaC2};
        int i = 0, end = 0, k = 0, step = -1;
        uint32_t at = 0;
        bool c = false;

        // Resuming: which sprite, object and step the return address belongs to.
        for (int s = 0; s < kPage6 && step < 0; ++s)
            for (int n = 0; n < 3; ++n)
                if (call.from == kSprites[s].ret + (n == 0 ? 0 : n == 1 ? 0x20 : 0x3c))
                {
                    i = s;
                    end = s < kEvery ? kEvery : s < kPage5 ? kPage5 : kPage6;
                    step = n;
                    break;
                }
        if (step >= 0)
        {
            at = kSprites[i].at;
            switch (step)
            {
            case 0: goto packet;
            case 1: goto texture;
            default: goto drawn;
            }
        }
        for (int j = 0; j < 3 && step < 0; ++j)
            for (int s = 0; s < 18; ++s)
                if (call.from == homingRet(j, s))
                {
                    k = j;
                    step = s;
                    break;
                }
        if (step >= 0)
        {
            at = kHoming[k].at;
            switch (step)
            {
            case 0: goto h0;
            case 1: goto h1;
            case 2: goto h2;
            case 3: goto h3;
            case 4: goto h4;
            case 5: goto h5;
            case 6: goto h6;
            case 7: goto h7;
            case 8: goto h8;
            case 9: goto h9;
            case 10: goto h10;
            case 11: goto h11;
            case 12: goto h12;
            case 13: goto h13;
            case 14: goto h14;
            case 15: goto h15;
            case 16: goto h16;
            default: goto h17;
            }
        }
        for (int j = 0; j < 2 && step < 0; ++j)
            for (int s = 0; s < 17; ++s)
                if (call.from == flyingRet(j, s))
                {
                    k = j;
                    step = s;
                    break;
                }
        if (step >= 0)
        {
            at = kFlying[k].at;
            switch (step)
            {
            case 0: goto o0;
            case 1: goto o1;
            case 2: goto o2;
            case 3: goto o3;
            case 4: goto o4;
            case 5: goto o5;
            case 6: goto o6;
            case 7: goto o7;
            case 8: goto o8;
            case 9: goto o9;
            case 10: goto o10;
            case 11: goto o11;
            case 12: goto o12;
            case 13: goto o13;
            case 14: goto o14;
            case 15: goto o15;
            default: goto o16;
            }
        }

        call.open(0x320, saves);
        word(call, call.sp() + 4) = f[21];
        word(call, call.sp()) = f[20];
        first(call, w.setsumeiBlinkAStarted, w.setsumeiBlinkA, 0);
        first(call, w.setsumeiBlinkAStepStarted, w.setsumeiBlinkAStep, 0);
        blink(call, w.setsumeiBlinkA, w.setsumeiBlinkAStep, 2);
        first(call, w.setsumeiBlinkBStarted, w.setsumeiBlinkB, 0);
        first(call, w.setsumeiBlinkBStepStarted, w.setsumeiBlinkBStep, 0);
        blink(call, w.setsumeiBlinkB, w.setsumeiBlinkBStep, 3);
        first(call, w.setsumeiAlphaAStarted, w.setsumeiAlphaA, 0x80);
        first(call, w.setsumeiAlphaBStarted, w.setsumeiAlphaB, 0);
        r[2].ud[0] = sx(static_cast<uint32_t>(w.setsumeiBlinkAStep));
        if (r[2].ud[0] == 0)
        {
            lit(call, w.setsumeiAlphaA);
            fade(call, w.setsumeiAlphaB);
        }
        else
        {
            lit(call, w.setsumeiAlphaB);
            fade(call, w.setsumeiAlphaA);
        }
        first(call, w.setsumeiAlphaC0Started, w.setsumeiAlphaC0, 0x80);
        first(call, w.setsumeiAlphaC1Started, w.setsumeiAlphaC1, 0);
        first(call, w.setsumeiAlphaC2Started, w.setsumeiAlphaC2, 0);
        r[3].ud[0] = sx(static_cast<uint32_t>(w.setsumeiBlinkBStep));
        r[2].ud[0] = 2;
        if (r[3].ud[0] == 2)
        {
            lit(call, w.setsumeiAlphaC2);
            fade(call, w.setsumeiAlphaC0);
            fade(call, w.setsumeiAlphaC1);
        }
        else if (r[2].ud[0] = 1, r[3].ud[0] == 1)
        {
            lit(call, w.setsumeiAlphaC1);
            fade(call, w.setsumeiAlphaC0);
            fade(call, w.setsumeiAlphaC2);
        }
        else if (r[3].ud[0] == 0)
        {
            lit(call, w.setsumeiAlphaC0);
            fade(call, w.setsumeiAlphaC1);
            fade(call, w.setsumeiAlphaC2);
        }
        i = 0;
        end = kEvery;

        // The fixed sprites i..end - 1.
    sprites:
        for (; i < end; ++i)
        {
            {
                const Sprite &s = kSprites[i];
                at = s.at;
                for (uint32_t n = 0; n < 8; ++n)
                    word(call, call.sp() + at + (n < 4 ? n * 4 : 0x10 + (n - 4) * 4)) = s.words[n];
                if (s.r2 != kKeep)
                    r[2].ud[0] = sx(static_cast<uint32_t>(s.r2));
                if (s.r3 != kKeep)
                    r[3].ud[0] = sx(static_cast<uint32_t>(s.r3));
                if (s.r4 != kKeep)
                    r[4].ud[0] = sx(static_cast<uint32_t>(s.r4));
                if (call.callGuest(8, kPacket, s.ret))
                    return;
            }
        packet:
            r[16] = r[2];
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = sx(kTextures);
            r[5].ud[0] = sx(kSprites[i].name);
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, kGetTexture, kSprites[i].ret + 0x20))
                return;
        texture:
            r[8].ud[0] = kSprites[i].alpha ? static_cast<uint32_t>(*alphas[kSprites[i].alpha - 1]) & 0xff : 0x80;
            r[4] = r[16];
            r[5] = r[2];
            r[6].ud[0] = sx(call.sp() + at);
            r[7].ud[0] = sx(call.sp() + at + 0x10);
            if (call.callGuest(8, kSet2DSprite, kSprites[i].ret + 0x3c))
                return;
        drawn:;
        }
        if (end != kPage5)
        {
            if (end == kPage6)
                goto out;

            r[1].ud[0] = 0x1de0000;
            r[3].ud[0] = sx(word(call, kPage));
            r[2].ud[0] = 5;
            if (r[3].ud[0] == r[2].ud[0])
            {
                i = kEvery;
                end = kPage5;
                goto sprites;
            }

            // The homing objects.
            first(call, w.setsumeiX1Started, w.setsumeiX1, 0x40c00000);       // 6
            first(call, w.setsumeiY1Started, w.setsumeiY1, 0x43650000);       // 229
            if (!w.setsumeiAngle1Started)
                f[0] = word(call, call.gpRelative(-0x7be0));
            first(call, w.setsumeiAngle1Started, w.setsumeiAngle1, f[0]);
            first(call, w.setsumeiX2Started, w.setsumeiX2, 0x43380000);       // 184
            first(call, w.setsumeiY2Started, w.setsumeiY2, 0x43650000);
            if (!w.setsumeiAngle2Started)
                f[0] = word(call, call.gpRelative(-0x7bdc));
            first(call, w.setsumeiAngle2Started, w.setsumeiAngle2, f[0]);
            first(call, w.setsumeiX3Started, w.setsumeiX3, 0x43b50000);       // 362
            first(call, w.setsumeiY3Started, w.setsumeiY3, 0x43650000);
            if (!w.setsumeiAngle3Started)
                f[0] = word(call, call.gpRelative(-0x7bdc));
            first(call, w.setsumeiAngle3Started, w.setsumeiAngle3, f[0]);
            for (k = 0; k < 3; ++k)
            {
                at = kHoming[k].at;
                r[2].ud[0] = sx(kHoming[k].target);
                f[1] = r[2].uw[0];
                f[0] = w.*kHoming[k].x;
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                r[2].ud[0] = sx(0xc2c80000); // -100
                f[1] = r[2].uw[0];
                f[0] = w.*kHoming[k].y;
                f[13] = bozo::fsub(call.ctx, f[1], f[0]);
                if (call.callGuest(8, kAtan2f, homingRet(k, 0)))
                    return;
            h0: // Turn toward the point by gp - 0x7C20's step.
                f[2] = w.*kHoming[k].angle;
                c = bozo::ps2f::lt(f[0], f[2]);
                call.leaveCondition(c);
                if (c)
                {
                    f[1] = word(call, call.gpRelative(-0x7c20));
                    f[1] = bozo::fsub(call.ctx, f[2], f[1]);
                    w.*kHoming[k].angle = f[1];
                }
                f[1] = w.*kHoming[k].angle;
                c = bozo::ps2f::le(f[0], f[1]);
                call.leaveCondition(c);
                if (!c)
                {
                    f[0] = word(call, call.gpRelative(-0x7c20));
                    f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                    w.*kHoming[k].angle = f[0];
                }
                f[12] = w.*kHoming[k].angle;
                if (call.callGuest(8, kFpToDp, homingRet(k, 1)))
                    return;
            h1: // x += 4 sin(angle)
                r[4] = r[2];
                if (call.callGuest(8, kSin, homingRet(k, 2)))
                    return;
            h2:
                times(call, 0x40100000);
                if (call.callGuest(8, kDpMul, homingRet(k, 3)))
                    return;
            h3:
                r[4] = r[2];
                if (call.callGuest(8, kDpToFp, homingRet(k, 4)))
                    return;
            h4:
                f[1] = w.*kHoming[k].x;
                f[0] = bozo::fadd(call.ctx, f[1], f[0]);
                w.*kHoming[k].x = f[0];
                f[12] = w.*kHoming[k].angle;
                if (call.callGuest(8, kFpToDp, homingRet(k, 5)))
                    return;
            h5: // y += 4 cos(angle)
                r[4] = r[2];
                if (call.callGuest(8, kCos, homingRet(k, 6)))
                    return;
            h6:
                times(call, 0x40100000);
                if (call.callGuest(8, kDpMul, homingRet(k, 7)))
                    return;
            h7:
                r[4] = r[2];
                if (call.callGuest(8, kDpToFp, homingRet(k, 8)))
                    return;
            h8: // Its alpha: 128 - 4 (32 - y) above y 32, else 128.
                f[1] = w.*kHoming[k].y;
                f[20] = bozo::fadd(call.ctx, f[1], f[0]);
                w.*kHoming[k].y = f[20];
                r[2].ud[0] = 0x42000000;
                f[0] = 0x42000000;
                c = bozo::ps2f::lt(f[20], f[0]);
                call.leaveCondition(c);
                if (!c)
                {
                    r[2].ud[0] = 0x80;
                }
                else
                {
                    r[2].ud[0] = 0x40800000;
                    f[1] = 0x40800000;
                    f[0] = bozo::fsub(call.ctx, f[0], f[20]);
                    f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                    r[2].ud[0] = 0x43000000;
                    f[0] = 0x43000000;
                    f[12] = bozo::fsub(call.ctx, f[0], f[1]);
                    if (call.callGuest(8, kFptosi, homingRet(k, 9)))
                        return;
                }
            h9:
                r[16] = r[2];
                if (sd(r[16].ud[0]) < 0)
                    r[16] = r[0];
                f[0] = 0;
                c = bozo::ps2f::le(f[20], f[0]);
                call.leaveCondition(c);
                if (c) // Off the top: start again.
                {
                    r[2].ud[0] = sx(kHoming[k].start);
                    w.*kHoming[k].x = kHoming[k].start;
                    r[2].ud[0] = 0x43650000;
                    w.*kHoming[k].y = 0x43650000;
                }
                r[2].ud[0] = 0x43650000;
                f[0] = 0x43650000;
                f[20] = w.*kHoming[k].y;
                f[1] = bozo::fsub(call.ctx, f[0], f[20]);
                r[2].ud[0] = 0x40000000;
                f[0] = 0x40000000;
                f[12] = bozo::fdiv(call.ctx, f[1], f[0]); // its height cut: (229 - y) / 2
                if (call.callGuest(8, kFptosi, homingRet(k, 10)))
                    return;
            h10:
                r[17] = r[2];
                r[2].ud[0] = 0xd2;
                word(call, call.sp() + at + 0x10) = 0xd2;
                word(call, call.sp() + at + 0x14) = 0;
                r[2].ud[0] = 0xb2;
                word(call, call.sp() + at + 0x18) = 0xb2;
                word(call, call.sp() + at + 0x1c) = 0xb2;
                f[12] = f[20];
                if (call.callGuest(8, kFptosi, homingRet(k, 11)))
                    return;
            h11:
                f[21] = w.*kHoming[k].x;
                f[12] = f[21];
                if (call.callGuest(8, kFptosi, homingRet(k, 12)))
                    return;
            h12:
                f[12] = f[21];
                if (call.callGuest(8, kFptosi, homingRet(k, 13)))
                    return;
            h13:
                word(call, call.sp() + at) = r[2].uw[0];
                f[12] = f[20];
                if (call.callGuest(8, kFptosi, homingRet(k, 14)))
                    return;
            h14:
                word(call, call.sp() + at + 4) = r[2].uw[0];
                r[2].ud[0] = 0xb2;
                r[2].ud[0] = sx(r[2].uw[0] - r[17].uw[0]);
                word(call, call.sp() + at + 8) = r[2].uw[0];
                word(call, call.sp() + at + 0xc) = r[2].uw[0];
                if (call.callGuest(8, kPacket, homingRet(k, 15)))
                    return;
            h15:
                r[17] = r[2];
                r[2].ud[0] = 0x1de0000;
                r[4].ud[0] = sx(kTextures);
                r[5].ud[0] = sx(kSheet);
                r[6].ud[0] = sx(0xffffffff);
                if (call.callGuest(8, kGetTexture, homingRet(k, 16)))
                    return;
            h16:
                r[8].ud[0] = r[16].ud[0] & 0xff;
                r[4] = r[17];
                r[5] = r[2];
                r[6].ud[0] = sx(call.sp() + at);
                r[7].ud[0] = sx(call.sp() + at + 0x10);
                if (call.callGuest(8, kSet2DSprite, homingRet(k, 17)))
                    return;
            h17:;
            }

            // The flying objects.
        }
        first(call, w.setsumeiX4Started, w.setsumeiX4, 0x43d50000); // 426
        first(call, w.setsumeiY4Started, w.setsumeiY4, 0xc34e0000); // -206
        if (!w.setsumeiX5Started)
        {
            r[2].ud[0] = 0x2d6;
            f[0] = 0x2d6;
            f[0] = bozo::ps2f::fromInt(f[0]); // 726
        }
        first(call, w.setsumeiX5Started, w.setsumeiX5, f[0]);
        first(call, w.setsumeiY5Started, w.setsumeiY5, 0xc3990000); // -306
        for (k = 0; k < 2; ++k)
        {
            {
                const Flying &o = kFlying[k];
                at = o.at;
                const auto toY = [&] {
                    r[2].ud[0] = sx(o.toY);
                    f[1] = o.toY;
                    f[0] = w.*o.y;
                    f[13] = bozo::fsub(call.ctx, f[1], f[0]);
                };
                if (o.yFirst)
                    toY();
                r[2].ud[0] = sx(o.toX);
                f[1] = o.toX;
                f[0] = w.*o.x;
                f[12] = bozo::fsub(call.ctx, f[1], f[0]);
                if (!o.yFirst)
                    toY();
                if (call.callGuest(8, kAtan2f, flyingRet(k, 0)))
                    return;
            }
        o0:
            f[20] = f[0];
            f[12] = f[20];
            if (call.callGuest(8, kFpToDp, flyingRet(k, 1)))
                return;
        o1: // x += 3 sin(angle)
            r[4] = r[2];
            if (call.callGuest(8, kSin, flyingRet(k, 2)))
                return;
        o2:
            times(call, 0x40080000);
            if (call.callGuest(8, kDpMul, flyingRet(k, 3)))
                return;
        o3:
            r[4] = r[2];
            if (call.callGuest(8, kDpToFp, flyingRet(k, 4)))
                return;
        o4:
            f[1] = w.*kFlying[k].x;
            f[0] = bozo::fadd(call.ctx, f[1], f[0]);
            w.*kFlying[k].x = f[0];
            f[12] = f[20];
            if (call.callGuest(8, kFpToDp, flyingRet(k, 5)))
                return;
        o5: // y += 3 cos(angle)
            r[4] = r[2];
            if (call.callGuest(8, kCos, flyingRet(k, 6)))
                return;
        o6:
            times(call, 0x40080000);
            if (call.callGuest(8, kDpMul, flyingRet(k, 7)))
                return;
        o7:
            r[4] = r[2];
            if (call.callGuest(8, kDpToFp, flyingRet(k, 8)))
                return;
        o8: // Its alpha: 128 - 4 (y - 148) below y 148, else 128.
            f[1] = w.*kFlying[k].y;
            f[20] = bozo::fadd(call.ctx, f[1], f[0]);
            w.*kFlying[k].y = f[20];
            r[2].ud[0] = 0x43140000;
            f[0] = 0x43140000;
            c = bozo::ps2f::le(f[20], f[0]);
            call.leaveCondition(c);
            if (c)
            {
                r[16].ud[0] = 0x80;
            }
            else
            {
                r[2].ud[0] = 0x40800000;
                f[1] = 0x40800000;
                f[0] = bozo::fsub(call.ctx, f[20], f[0]);
                f[1] = bozo::fmul(call.ctx, f[1], f[0]);
                r[2].ud[0] = 0x43000000;
                f[0] = 0x43000000;
                f[12] = bozo::fsub(call.ctx, f[0], f[1]);
                if (call.callGuest(8, kFptosi, flyingRet(k, 9)))
                    return;
            o9:
                r[16] = r[2];
                if (sd(r[16].ud[0]) < 0)
                    r[16] = r[0];
            }
            r[2].ud[0] = 0x43320000;
            f[0] = 0x43320000;
            c = bozo::ps2f::lt(f[20], f[0]);
            call.leaveCondition(c);
            if (!c) // Past y 178: start again.
            {
                if (k == 0)
                {
                    r[2].ud[0] = 0x43d50000;
                    w.setsumeiX4 = 0x43d50000;
                    r[2].ud[0] = sx(0xc34e0000);
                    w.setsumeiY4 = 0xc34e0000;
                }
                else
                {
                    r[2].ud[0] = 0x2d6;
                    f[0] = 0x2d6;
                    f[0] = bozo::ps2f::fromInt(f[0]);
                    w.setsumeiX5 = f[0];
                    r[2].ud[0] = sx(0xc3990000);
                    w.setsumeiY5 = 0xc3990000;
                }
            }
            at = kFlying[k].at;
            word(call, call.sp() + at + 0x10) = 0;
            word(call, call.sp() + at + 0x14) = 0;
            r[2].ud[0] = 0xd2;
            word(call, call.sp() + at + 0x18) = 0xd2;
            r[2].ud[0] = 0xce;
            word(call, call.sp() + at + 0x1c) = 0xce;
            f[21] = w.*kFlying[k].y;
            f[12] = f[21];
            if (call.callGuest(8, kFptosi, flyingRet(k, 10)))
                return;
        o10:
            f[20] = w.*kFlying[k].x;
            f[12] = f[20];
            if (call.callGuest(8, kFptosi, flyingRet(k, 11)))
                return;
        o11:
            f[12] = f[20];
            if (call.callGuest(8, kFptosi, flyingRet(k, 12)))
                return;
        o12:
            word(call, call.sp() + at) = r[2].uw[0];
            f[12] = f[21];
            if (call.callGuest(8, kFptosi, flyingRet(k, 13)))
                return;
        o13:
            word(call, call.sp() + at + 4) = r[2].uw[0];
            r[2].ud[0] = 0xd2;
            word(call, call.sp() + at + 8) = 0xd2;
            r[2].ud[0] = 0xce;
            word(call, call.sp() + at + 0xc) = 0xce;
            if (call.callGuest(8, kPacket, flyingRet(k, 14)))
                return;
        o14:
            r[17] = r[2];
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = sx(kTextures);
            r[5].ud[0] = sx(kSheet);
            r[6].ud[0] = sx(0xffffffff);
            if (call.callGuest(8, kGetTexture, flyingRet(k, 15)))
                return;
        o15:
            r[8].ud[0] = r[16].ud[0] & 0xff;
            r[4] = r[17];
            r[5] = r[2];
            r[6].ud[0] = sx(call.sp() + at);
            r[7].ud[0] = sx(call.sp() + at + 0x10);
            if (call.callGuest(8, kSet2DSprite, flyingRet(k, 16)))
                return;
        o16:;
        }

        r[1].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(word(call, kPage));
        r[3].ud[0] = 6;
        if (r[4].ud[0] == r[3].ud[0])
        {
            i = kPage5;
            end = kPage6;
            goto sprites;
        }
    out:
        f[21] = word(call, call.sp() + 4);
        f[20] = word(call, call.sp());
        call.close(0x320, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc6e70, 0x1dc7130, 0x1dc7150, 0x1dc716c, 0x1dc71ac, 0x1dc71cc, 0x1dc71e8, 0x1dc7224,
                       0x1dc7244, 0x1dc7260, 0x1dc729c, 0x1dc72bc, 0x1dc72d8, 0x1dc7314, 0x1dc7334, 0x1dc7350,
                       0x1dc738c, 0x1dc73ac, 0x1dc73c8, 0x1dc7408, 0x1dc7428, 0x1dc7444, 0x1dc7484, 0x1dc74a4,
                       0x1dc74c0, 0x1dc7500, 0x1dc7520, 0x1dc753c, 0x1dc7578, 0x1dc7598, 0x1dc75b4, 0x1dc75f0,
                       0x1dc7610, 0x1dc762c, 0x1dc7678, 0x1dc7698, 0x1dc76b4, 0x1dc76ec, 0x1dc770c, 0x1dc7728,
                       0x1dc7760, 0x1dc7780, 0x1dc779c, 0x1dc77d4, 0x1dc77f4, 0x1dc7810, 0x1dc7848, 0x1dc7868,
                       0x1dc7884, 0x1dc78bc, 0x1dc78dc, 0x1dc78f8, 0x1dc7a1c, 0x1dc7a68, 0x1dc7a74, 0x1dc7a88,
                       0x1dc7a94, 0x1dc7aac, 0x1dc7ab8, 0x1dc7acc, 0x1dc7ad8, 0x1dc7b2c, 0x1dc7b98, 0x1dc7bc0,
                       0x1dc7bd0, 0x1dc7bdc, 0x1dc7bec, 0x1dc7c08, 0x1dc7c28, 0x1dc7c44, 0x1dc7c6c, 0x1dc7cb8,
                       0x1dc7cc4, 0x1dc7cd8, 0x1dc7ce4, 0x1dc7cfc, 0x1dc7d08, 0x1dc7d1c, 0x1dc7d28, 0x1dc7d7c,
                       0x1dc7de8, 0x1dc7e10, 0x1dc7e20, 0x1dc7e2c, 0x1dc7e3c, 0x1dc7e58, 0x1dc7e78, 0x1dc7e94,
                       0x1dc7ebc, 0x1dc7f08, 0x1dc7f14, 0x1dc7f28, 0x1dc7f34, 0x1dc7f4c, 0x1dc7f58, 0x1dc7f6c,
                       0x1dc7f78, 0x1dc7fcc, 0x1dc8038, 0x1dc8060, 0x1dc8070, 0x1dc807c, 0x1dc808c, 0x1dc80a8,
                       0x1dc80c8, 0x1dc80e4, 0x1dc8188, 0x1dc8198, 0x1dc81a4, 0x1dc81b8, 0x1dc81c4, 0x1dc81dc,
                       0x1dc81e8, 0x1dc81fc, 0x1dc8208, 0x1dc825c, 0x1dc82cc, 0x1dc82dc, 0x1dc82e8, 0x1dc82f8,
                       0x1dc8314, 0x1dc8334, 0x1dc8350, 0x1dc8378, 0x1dc8388, 0x1dc8394, 0x1dc83a8, 0x1dc83b4,
                       0x1dc83cc, 0x1dc83d8, 0x1dc83ec, 0x1dc83f8, 0x1dc844c, 0x1dc84c8, 0x1dc84d8, 0x1dc84e4,
                       0x1dc84f4, 0x1dc8510, 0x1dc8530, 0x1dc854c, 0x1dc85a0, 0x1dc85c0, 0x1dc85dc);
}
