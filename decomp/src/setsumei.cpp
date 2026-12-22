// The title overlay's (module "title") instructions screen, Setsumei: one frame of it. Two blink clocks (30 frames a
// step, 2 and 3 steps) fade sprite groups in and out (alpha 128, then down by 8 a frame); eleven sprites are drawn on
// every page; page 5 (0x1DE1B14) adds six, the other pages three objects that home in on a point above the screen,
// turning toward it, fading as they rise and starting again from the bottom; two more such objects fly on every page;
// page 6 adds one sprite. Its 22 statics and their first-call bytes left guest RAM for the native world (world.h:
// setsumei...); this is their only reader and writer.
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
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
        constexpr uint32_t kTextures = 0x1c75870, kSheet = 0x1ddfe40;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }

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
            Float World::*x;
            Float World::*y;
            Float World::*angle;
            Float target, start;
            uint32_t at;
        };
        constexpr Homing kHoming[] = {
            {&World::setsumeiX1, &World::setsumeiY1, &World::setsumeiAngle1, -100.0f, 6.0f, 0x260},
            {&World::setsumeiX2, &World::setsumeiY2, &World::setsumeiAngle2, 500.0f, 184.0f, 0x280},
            {&World::setsumeiX3, &World::setsumeiY3, &World::setsumeiAngle3, 900.0f, 362.0f, 0x2a0},
        };

        // The two flying objects: x, y; the point they head for (x, y), computed y first for the first one; where
        // they start again; the sprite at sp + at. The second's code is the first's moved by 0x1F0 (0x1FC after its
        // longer restart).
        struct Flying
        {
            Float World::*x;
            Float World::*y;
            Float toX, toY;
            bool yFirst;
            uint32_t at;
        };
        constexpr Flying kFlying[] = {
            {&World::setsumeiX4, &World::setsumeiY4, 40.0f, 180.0f, true, 0x2c0},
            {&World::setsumeiX5, &World::setsumeiY5, 240.0f, 180.0f, false, 0x2e0},
        };

    }

    // void Setsumei()
    DC_OVERLAY_FUNCTION(title, 0x1dc6e70, "Setsumei__Fv", void, Setsumei, ())
    {
        World &w = world();
        const auto start = [](uint8_t &started, auto &field, auto value) {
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
            start(w.setsumeiX1Started, w.setsumeiX1, 6.0f);
            start(w.setsumeiY1Started, w.setsumeiY1, 229.0f);
            start(w.setsumeiAngle1Started, w.setsumeiAngle1, -1.57f);
            start(w.setsumeiX2Started, w.setsumeiX2, 184.0f);
            start(w.setsumeiY2Started, w.setsumeiY2, 229.0f);
            start(w.setsumeiAngle2Started, w.setsumeiAngle2, 1.57f);
            start(w.setsumeiX3Started, w.setsumeiX3, 362.0f);
            start(w.setsumeiY3Started, w.setsumeiY3, 229.0f);
            start(w.setsumeiAngle3Started, w.setsumeiAngle3, 1.57f);
            for (const Homing &o : kHoming)
            {
                Float &x = w.*o.x, &y = w.*o.y, &angle = w.*o.angle;
                // It turns toward its point by a step, and goes on by 4.
                const Float turned = 0.05f, toward = atan2f(o.target - x, Float(-100.0f) - y);
                if (toward < angle)
                    angle = angle - turned;
                if (toward > angle)
                    angle = angle + turned;
                x = x + along(sin, angle, 0x4010000000000000);
                y = y + along(cos, angle, 0x4010000000000000);
                // Its alpha: down by 4 a line above line 32. Off the top it starts again.
                int alpha = 128;
                if (y < 32.0f)
                    alpha = fptosi(Float(128.0f) - Float(4.0f) * (Float(32.0f) - y));
                if (alpha < 0)
                    alpha = 0;
                if (y <= 0.0f)
                {
                    x = o.start;
                    y = 229.0f;
                }
                const int cut = fptosi((Float(229.0f) - y) / 2.0f);
                *picture = {0xd2, 0, 0xb2, 0xb2};
                fptosi(y);
                fptosi(x);
                screen->x = fptosi(x);
                screen->y = fptosi(y);
                screen->w = screen->h = 0xb2 - cut;
                draw(kSheet, alpha & 0xff);
            }
        }
        start(w.setsumeiX4Started, w.setsumeiX4, 426.0f);
        start(w.setsumeiY4Started, w.setsumeiY4, -206.0f);
        start(w.setsumeiX5Started, w.setsumeiX5, 726.0f);
        start(w.setsumeiY5Started, w.setsumeiY5, -306.0f);
        for (const Flying &o : kFlying)
        {
            Float &x = w.*o.x, &y = w.*o.y;
            const Float angle = atan2f(o.toX - x, o.toY - y);
            x = x + along(sin, angle, 0x4008000000000000); // 3 a frame
            y = y + along(cos, angle, 0x4008000000000000);
            // Its alpha: down by 4 a line below line 148. Past line 178 it starts again.
            int alpha = 128;
            if (y > 148.0f)
                alpha = fptosi(Float(128.0f) - Float(4.0f) * (y - 148.0f));
            if (alpha < 0)
                alpha = 0;
            if (y >= 178.0f)
            {
                x = &o == kFlying ? 426.0f : 726.0f;
                y = &o == kFlying ? -206.0f : -306.0f;
            }
            *picture = {0, 0, 0xd2, 0xce};
            fptosi(y);
            fptosi(x);
            screen->x = fptosi(x);
            screen->y = fptosi(y);
            screen->w = 0xd2;
            screen->h = 0xce;
            draw(kSheet, alpha & 0xff);
        }
        if (opScript().cue == 6)
            sprites(kPage5, kPage6);
    }
}
