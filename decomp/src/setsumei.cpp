// The title overlay's (module "title") instructions screen, Setsumei: one frame of it. Two blink clocks (30 frames a
// step, 2 and 3 steps) fade sprite groups in and out (alpha 128, then down by 8 a frame); eleven sprites are drawn on
// every page; page 5 (0x1DE1B14) adds six, the other pages three objects that home in on a point above the screen,
// turning toward it, fading as they rise and starting again from the bottom; two more such objects fly on every page;
// page 6 adds one sprite. Its 22 statics and their first-call bytes left guest RAM for the native world (world.h:
// setsumei...); this is their only reader and writer.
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
        constexpr uint32_t kDpMul = 0x10fe78, kDpToFp = 0x110648, kFpToDp = 0x111240, kFptosi = 0x1110b0,
                           kCos = 0x11cfd0, kSin = 0x11d310, kAtan2f = 0x11dd40, kPacket = 0x12e280,
                           kGetTexture = 0x1312d0, kSet2DSprite = 0x15c310;
        constexpr uint32_t kTextures = 0x1c75870, kSheet = 0x1ddfe40;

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
            count = static_cast<int32_t>(static_cast<uint32_t>(count) + 1);
            r[2].ud[0] = sx(static_cast<uint32_t>(count));
            r[1].ud[0] = sd(r[2].ud[0]) < 31 ? 1 : 0;
            if (r[1].ud[0] != 0)
                return;
            count = 0;
            step = static_cast<int32_t>(static_cast<uint32_t>(step) + 1);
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
    DC_OVERLAY_FUNCTION(title, 0x1dc6e70, "Setsumei__Fv", void, Setsumei, ())
    {
        World &w = world();
        const auto start = [](uint8_t &started, auto &field, uint32_t value) {
            if (!started)
            {
                field = value;
                started = 1;
            }
        };
        // A blink clock: count to 31, then the next step of steps.
        const auto blink = [](int32_t &count, int32_t &step, int steps) {
            if (++count >= 31)
            {
                count = 0;
                if (++step >= steps)
                    step = 0;
            }
        };
        const auto fade = [](int32_t &alpha) {
            if (alpha > 0)
                alpha -= 8;
        };
        start(w.setsumeiBlinkAStarted, w.setsumeiBlinkA, 0);
        start(w.setsumeiBlinkAStepStarted, w.setsumeiBlinkAStep, 0);
        blink(w.setsumeiBlinkA, w.setsumeiBlinkAStep, 2);
        start(w.setsumeiBlinkBStarted, w.setsumeiBlinkB, 0);
        start(w.setsumeiBlinkBStepStarted, w.setsumeiBlinkBStep, 0);
        blink(w.setsumeiBlinkB, w.setsumeiBlinkBStep, 3);
        start(w.setsumeiAlphaAStarted, w.setsumeiAlphaA, 128);
        start(w.setsumeiAlphaBStarted, w.setsumeiAlphaB, 0);
        (w.setsumeiBlinkAStep == 0 ? w.setsumeiAlphaA : w.setsumeiAlphaB) = 128;
        fade(w.setsumeiBlinkAStep == 0 ? w.setsumeiAlphaB : w.setsumeiAlphaA);
        start(w.setsumeiAlphaC0Started, w.setsumeiAlphaC0, 128);
        start(w.setsumeiAlphaC1Started, w.setsumeiAlphaC1, 0);
        start(w.setsumeiAlphaC2Started, w.setsumeiAlphaC2, 0);
        int32_t *const group[] = {&w.setsumeiAlphaC0, &w.setsumeiAlphaC1, &w.setsumeiAlphaC2};
        for (int i = 0; i < 3; ++i)
        {
            if (i == w.setsumeiBlinkBStep)
                *group[i] = 128;
            else
                fade(*group[i]);
        }

        // The rectangles: on the screen, and in the texture.
        Local<IntRect> screen, picture;
        const auto draw = [&](uint32_t name, int alpha) {
            const int packet = GetVif1Packet();
            const int texture = CTextureManager_GetTexture2(kTextures, name, -1);
            set2DSprite3(packet, texture, &screen, &picture, alpha);
        };
        const auto sprites = [&](int from, int to) {
            const int32_t *const alphas[] = {&w.setsumeiAlphaA, &w.setsumeiAlphaB, group[0], group[1], group[2]};
            for (int i = from; i < to; ++i)
            {
                const Sprite &s = kSprites[i];
                *screen = {s.words[0], s.words[1], s.words[2], s.words[3]};
                *picture = {s.words[4], s.words[5], s.words[6], s.words[7]};
                draw(s.name, s.alpha ? *alphas[s.alpha - 1] & 0xff : 128);
            }
        };
        // The sine or the cosine of an angle, `far` times.
        const auto along = [](auto wave, Float angle, uint64_t far) { return dptofp(dpmul(far, wave(fptodp(angle)))); };
        sprites(0, kEvery);
        if (opScript().cue == 5)
            sprites(kEvery, kPage5);
        else
        {
            start(w.setsumeiX1Started, w.setsumeiX1, 0x40c00000); // 6
            start(w.setsumeiY1Started, w.setsumeiY1, 0x43650000); // 229
            start(w.setsumeiAngle1Started, w.setsumeiAngle1, *Pointer<uint32_t>(0x2a1c10));
            start(w.setsumeiX2Started, w.setsumeiX2, 0x43380000); // 184
            start(w.setsumeiY2Started, w.setsumeiY2, 0x43650000);
            start(w.setsumeiAngle2Started, w.setsumeiAngle2, *Pointer<uint32_t>(0x2a1c14));
            start(w.setsumeiX3Started, w.setsumeiX3, 0x43b50000); // 362
            start(w.setsumeiY3Started, w.setsumeiY3, 0x43650000);
            start(w.setsumeiAngle3Started, w.setsumeiAngle3, *Pointer<uint32_t>(0x2a1c14));
            for (const Homing &o : kHoming)
            {
                uint32_t &x = w.*o.x, &y = w.*o.y, &angle = w.*o.angle;
                // It turns toward its point by a step, and goes on by 4.
                const Float turned = asFloat(*Pointer<uint32_t>(0x2a1bd0)), toward = atan2f(asFloat(o.target) - asFloat(x), Float(-100.0f) - asFloat(y));
                if (toward < asFloat(angle))
                    angle = (asFloat(angle) - turned).bits;
                if (toward > asFloat(angle))
                    angle = (asFloat(angle) + turned).bits;
                x = (asFloat(x) + along(sin, asFloat(angle), 0x4010000000000000)).bits;
                y = (asFloat(y) + along(cos, asFloat(angle), 0x4010000000000000)).bits;
                // Its alpha: down by 4 a line above line 32. Off the top it starts again.
                int alpha = 128;
                if (asFloat(y) < 32.0f)
                    alpha = fptosi(Float(128.0f) - Float(4.0f) * (Float(32.0f) - asFloat(y)));
                if (alpha < 0)
                    alpha = 0;
                if (asFloat(y) <= 0.0f)
                {
                    x = o.start;
                    y = 0x43650000;
                }
                const int cut = fptosi((Float(229.0f) - asFloat(y)) / 2.0f);
                *picture = {0xd2, 0, 0xb2, 0xb2};
                fptosi(asFloat(y));
                fptosi(asFloat(x));
                screen->x = fptosi(asFloat(x));
                screen->y = fptosi(asFloat(y));
                screen->w = screen->h = 0xb2 - cut;
                draw(kSheet, alpha & 0xff);
            }
        }
        start(w.setsumeiX4Started, w.setsumeiX4, 0x43d50000); // 426
        start(w.setsumeiY4Started, w.setsumeiY4, 0xc34e0000); // -206
        start(w.setsumeiX5Started, w.setsumeiX5, Float(726).bits);
        start(w.setsumeiY5Started, w.setsumeiY5, 0xc3990000); // -306
        for (const Flying &o : kFlying)
        {
            uint32_t &x = w.*o.x, &y = w.*o.y;
            const Float angle = atan2f(asFloat(o.toX) - asFloat(x), asFloat(o.toY) - asFloat(y));
            x = (asFloat(x) + along(sin, angle, 0x4008000000000000)).bits; // 3 a frame
            y = (asFloat(y) + along(cos, angle, 0x4008000000000000)).bits;
            // Its alpha: down by 4 a line below line 148. Past line 178 it starts again.
            int alpha = 128;
            if (asFloat(y) > 148.0f)
                alpha = fptosi(Float(128.0f) - Float(4.0f) * (asFloat(y) - 148.0f));
            if (alpha < 0)
                alpha = 0;
            if (asFloat(y) >= 178.0f)
            {
                x = &o == kFlying ? 0x43d50000 : Float(726).bits;
                y = &o == kFlying ? 0xc34e0000 : 0xc3990000;
            }
            *picture = {0, 0, 0xd2, 0xce};
            fptosi(asFloat(y));
            fptosi(asFloat(x));
            screen->x = fptosi(asFloat(x));
            screen->y = fptosi(asFloat(y));
            screen->w = 0xd2;
            screen->h = 0xce;
            draw(kSheet, alpha & 0xff);
        }
        if (opScript().cue == 6)
            sprites(kPage5, kPage6);
    }
}
