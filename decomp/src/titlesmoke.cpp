// The title overlay's (module "title") smoke and scrolling textures. The title has two copies of each, from two source
// files: SmokeProcess sends a smoke puff into an effect group every 8th frame and steps and draws the group;
// setTexScroll scrolls one texture through another: two MoveImageTest copies a frame, between the textures' GS base
// pointers (their TEX0 words). The port runs MoveImageTest natively (runtime/dc_native.cpp maps each base to its native
// texture record and copies there; no GS); set2DSprite and GetVif1Packet are native too. Their frame counters, scroll
// positions and first-call bytes left guest RAM for the native world (world.h: titleSmoke..., titleScroll...); these
// are their only readers and writers. The effect groups (gp - 0x6728, gp - 0x6618) stay in guest RAM: their addresses
// are passed.
#include "dc/decomp/ps2float.h"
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
        constexpr uint32_t kRand = 0x1046f8, kFptosi = 0x1110b0, kCopyVector = 0x121830, kGetTexture = 0x1312d0;
        constexpr uint32_t kMoveImage = 0x140660, kParamInit = 0x164770, kEnter = 0x164980, kStep = 0x1649f0,
                           kDraw = 0x164a60;
        constexpr uint32_t kTextures = 0x1c75870; // the CTextureManager

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint64_t &dword(const Call &call, uint32_t a) { return *Ptr<uint64_t>{call.ram, a}; }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t sbyte(uint8_t v) { return sx(static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(v)))); }
        uint32_t gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        void copy128(const Call &call, int n, uint32_t from, uint32_t to)
        {
            for (uint32_t i = 0; i < 4; ++i)
                call.ctx->r[n].uw[i] = word(call, from + i * 4);
            for (uint32_t i = 0; i < 4; ++i)
                word(call, to + i * 4) = call.ctx->r[n].uw[i];
        }

        // The frame counter: started at 0, counting 0..7.
        void countFrame(const Call &call, int32_t &count, uint8_t &started)
        {
            auto &r = call.ctx->r;
            r[2].ud[0] = sbyte(started);
            if (r[2].ud[0] == 0)
            {
                count = 0;
                r[2].ud[0] = 1;
                started = 1;
            }
            count = static_cast<int32_t>(static_cast<uint32_t>(count) + 1);
            r[2].ud[0] = sx(static_cast<uint32_t>(count));
            r[1].ud[0] = sd(r[2].ud[0]) < 8 ? 1 : 0;
            if (r[1].ud[0] == 0)
                count = 0;
        }

        // A puff's CEffectParam p (on the stack): its fields from rand's three draws, in steps between the calls.
        // After the first: p + 0x50 = rand * 0.5 / 2^31.
        void puffFirst(const Call &call, uint32_t p)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
            r[2].ud[0] = 0x3f000000;
            f[1] = bozo::fmul(call.ctx, 0x3f000000u, f[1]);
            r[2].ud[0] = 0x4f000000;
            f[0] = bozo::fdiv(call.ctx, f[1], 0x4f000000u);
            DC_MEMBER(CEffectParam, waveAmpX, call.ram, p + 0x50) = f[0];
        }
        // After the second: p + 0x60 = gp - 0x7F50's float / (20 + rand * 10 / 2^31), its kind words 2 and kind, and
        // p + 0xB8 the float at gp + life.
        void puffSecond(const Call &call, uint32_t p, uint32_t kind, int16_t life)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            r[3].ud[0] = sx(r[2].uw[0] << 2);
            f[1] = bozo::ps2f::fromInt((r[3].uw[0] + r[2].uw[0]) << 1);
            r[2].ud[0] = 0x4f000000;
            r[2].ud[0] = 0x41a00000;
            f[1] = bozo::fadd(call.ctx, 0x41a00000u, bozo::fdiv(call.ctx, f[1], 0x4f000000u));
            f[0] = bozo::fdiv(call.ctx, gpWord(call, -0x7f50), f[1]);
            DC_MEMBER(CEffectParam, waveFreqX, call.ram, p + 0x60) = f[0];
            r[2].ud[0] = 2;
            DC_MEMBER(CEffectParam, fadeMode, call.ram, p + 0xb0) = 2;
            if (kind != 2)
                r[2].ud[0] = kind;
            DC_MEMBER(CEffectParam, blend, call.ram, p + 0xb4) = kind;
            f[0] = gpWord(call, life);
            DC_MEMBER(CEffectParam, alpha, call.ram, p + 0xb8) = f[0];
        }
        // After the third: p + 0x34 = 1.5 + gp - 0x7D64's float * rand / 2^31, p + 0x80 and + 0x84 gp - 0x7DFC's,
        // p = 0x78; then GetTexture(name)'s arguments.
        void puffThird(const Call &call, uint32_t p, uint32_t name)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            f[1] = bozo::fmul(call.ctx, gpWord(call, -0x7d64), bozo::ps2f::fromInt(r[2].uw[0]));
            r[2].ud[0] = 0x4f000000;
            f[1] = bozo::fdiv(call.ctx, f[1], 0x4f000000u);
            r[2].ud[0] = 0x3fc00000;
            DC_MEMBER(CEffectParam, velY, call.ram, p + 0x34) = bozo::fadd(call.ctx, 0x3fc00000u, f[1]);
            f[0] = gpWord(call, -0x7dfc);
            DC_MEMBER(CEffectParam, scaleVelX, call.ram, p + 0x80) = f[0];
            DC_MEMBER(CEffectParam, scaleVelY, call.ram, p + 0x84) = f[0];
            r[2].ud[0] = 0x78;
            DC_MEMBER(CEffectParam, life, call.ram, p) = 0x78;
            r[2].ud[0] = 0x1de0000;
            r[4].ud[0] = sx(kTextures);
            r[5].ud[0] = sx(name);
            r[6].ud[0] = sx(0xffffffff);
        }
        // The puff's colour (p + 0xC0, through the stack's scratch at colour + 0x10 * pick) from rand & 3 (as C's %
        // gives it): grey-blue, magenta, cyan or grey, each a quarter bright.
        void puffColour(const Call &call, uint32_t p, uint32_t colour)
        {
            auto &r = call.ctx->r;
            r[3].ud[0] = r[2].ud[0] & 3;
            if (sd(r[2].ud[0]) < 0 && r[3].ud[0] != 0)
                r[3].ud[0] = sx(r[3].uw[0] - 4);
            const int64_t pick = sd(r[3].ud[0]);
            r[2].ud[0] = sx(static_cast<uint32_t>(pick == 3 ? 3 : pick == 2 ? 2 : 1));
            if (pick < 0 || pick > 3)
                return;
            static constexpr uint32_t kColours[4][4] = {
                {0, 0, 0x40, 0x40}, {0x40, 0, 0x40, 0x40}, {0, 0x40, 0x40, 0x40}, {0x40, 0x40, 0x40, 0x40}};
            const uint32_t at = colour + 0x10 * static_cast<uint32_t>(pick);
            for (uint32_t i = 0; i < 4; ++i)
                word(call, at + i * 4) = kColours[pick][i];
            r[2].ud[0] = sx(at);
            copy128(call, 2, at, p + 0xc0);
        }
        // The CEffectParam's colour word block (p + 0xC0..0xCC) cleared and s0 at it.
        void puffClear(const Call &call, uint32_t p)
        {
            auto &r = call.ctx->r;
            word(call, p + 0xcc) = 0;
            word(call, p + 0xc8) = 0;
            word(call, p + 0xc4) = 0;
            r[16].ud[0] = sx(p + 0xc0);
            word(call, p + 0xc0) = 0;
            r[4].ud[0] = sx(p);
        }

        // A texture's base pointer (its TEX0's low 14 bits) and width (6 bits from bit 14), from its word at + 0x28.
        void texture(const Call &call, uint32_t tex, int base, int width)
        {
            auto &r = call.ctx->r;
            r[3].ud[0] = sx(word(call, tex + 0x28));
            r[base].ud[0] = r[3].ud[0] & 0x3fff;
            r[3].ud[0] = *Ptr<uint64_t>{call.ram, tex + 0x28};
            r[3].ud[0] >>= 14;
            r[3].ud[0] &= 0x3f;
            r[width].ud[0] = sx(r[3].uw[0]);
        }
    }

    // void SmokeProcess() (the first): every 8th frame a puff from 0x1DD6670 (or 0x1DD6680 when 0x1DE1B00 is 0x13)
    // into the group at gp - 0x6728, which is stepped and drawn; on those frames a second puff from 0x1DD6690 after
    // the draw, drawn again.
    DC_OVERLAY_FUNCTION(title, 0x1db6940, "SmokeProcess__Fv", void, SmokeProcess, ())
    {
        Frame<0x140> frame;
        World &w = world();
        if (!w.titleSmokeStarted)
        {
            w.titleSmokeCount = 0;
            w.titleSmokeStarted = 1;
        }
        w.titleSmokeCount++;
        if (w.titleSmokeCount >= 8)
            w.titleSmokeCount = 0;
        *Pointer<uint32_t>(frame + 0xec) = 0;
        *Pointer<uint32_t>(frame + 0xe8) = 0;
        *Pointer<uint32_t>(frame + 0xe4) = 0;
        int n = frame + 0xe0;
        *Pointer<uint32_t>(frame + 0xe0) = 0;
        CEffectParam_Initialize(frame + 0x20);
        if (!w.titleSmokeCount)
        {
            int n2 = frame + 0x100;
            *Pointer<Quad>(frame + 0x100) = *Pointer<Quad>(0x1dd6670);
            int n3 = frame + 0x110;
            *Pointer<Quad>(frame + 0x110) = *Pointer<Quad>(0x1dd6680);
            int n4 = frame + 0x40;
            if (opScript().step == 19)
                sceVu0CopyVector(n4, n3);
            else
                sceVu0CopyVector(n4, n2);
            *Pointer<uint32_t>(frame + 0x24) = 1;
            Member(CEffectParam, waveAmpX, frame + 0x70) = (0.5f * Float(rand()) / 2.1474836e+09f).bits;
            int rand2 = rand();
            Member(CEffectParam, waveFreqX, frame + 0x80) = (asFloat(*Pointer<uint32_t>(0x2a18a0)) / (20.0f + Float(rand2 * 10) / 2.1474836e+09f)).bits;
            Member(CEffectParam, fadeMode, frame + 0xd0) = 2;
            Member(CEffectParam, blend, frame + 0xd4) = 2;
            Member(CEffectParam, alpha, frame + 0xd8) = *Pointer<uint32_t>(0x2a1bd8);
            int rand3 = rand();
            Member(CEffectParam, velY, frame + 0x54) = (1.5f + asFloat(*Pointer<uint32_t>(0x2a1a8c)) * Float(rand3) / 2.1474836e+09f).bits;
            Float f = asFloat(*Pointer<uint32_t>(0x2a19f4));
            Member(CEffectParam, scaleVelX, frame + 0xa0) = f.bits;
            Member(CEffectParam, scaleVelY, frame + 0xa4) = f.bits;
            Pointer<CEffectParam>(frame + 0x20)->life = 120;
            *Pointer<uint32_t>(frame + 0xdc) = CTextureManager_GetTexture2(kTextures, 0x1ddddb8, -1);
            Pointer<IntRect>(frame + 0x130)->x = 0;
            Member(IntRect, y, frame + 0x134) = 0;
            Member(IntRect, w, frame + 0x138) = Float(Float::raw(0x80)).bits;
            Member(IntRect, h, frame + 0x13c) = Float(Float::raw(0x80)).bits;
            *Pointer<Quad>(n) = *Pointer<Quad>(frame + 0x130);
            *Pointer<uint32_t>(frame + 0x28) = 0x41f00000;
            *Pointer<uint32_t>(frame + 0x2c) = 0x41500000;
            Member(CEffectParam, texAnimeLoop, frame + 0xf4) = 60;
            CEffectGroup_EnterEffect(2765000, frame + 0x20);
        }
        CEffectGroup_Step(2765000, 1);
        CEffectGroup_Draw(2765000);
        if (!w.titleSmokeCount)
        {
            *Pointer<Quad>(frame + 0x120) = *Pointer<Quad>(0x1dd6690);
            sceVu0CopyVector(frame + 0x40, frame + 0x120);
            CEffectGroup_EnterEffect(2765000, frame + 0x20);
        }
        CEffectGroup_Draw(2765000);
    }

    // The scroll's two image moves: the source texture's rows from offset (moved by 128 - offset), then the rest.
    // Arguments of MoveImageTest(0, dst base, dst width, psm, rect, src base, src width, psm): the bases and widths in
    // s1/s0 (source) and s2/s3 (destination), the rectangle at sp + rect, the three stacked words at sp.
    namespace
    {
        void moveImage(const Call &call, uint32_t rect, int psm)
        {
            auto &r = call.ctx->r;
            r[4].ud[0] = 0;
            r[5] = r[18];
            r[6] = r[19];
            if (psm == 0)
                r[7] = r[0];
            else
                r[7].ud[0] = sx(static_cast<uint32_t>(psm));
            r[8].ud[0] = sx(call.sp() + rect);
            r[9] = r[17];
            r[10] = r[16];
            r[11] = r[7];
        }
        void stacked(const Call &call, uint64_t first)
        {
            *Ptr<uint64_t>{call.ram, call.sp()} = first;
            *Ptr<uint64_t>{call.ram, call.sp() + 8} = 0;
            *Ptr<uint64_t>{call.ram, call.sp() + 0x10} = 0;
        }
    }

    // void setTexScroll() (the first): the scroll position steps down by 0.5 from 126 to 0 and wraps; the texture
    // 0x1DDDF80 names is copied into 0x1DDDF88's, its rows from the position first. The packet-building tail after the
    // jump is never run (resume-only, as the original has it).
    DC_OVERLAY_FUNCTION(title, 0x1db82d0, "setTexScroll__Fv", void, setTexScroll, ())
    {
        Frame<0xa0> frame;
        World &w = world();
        if (!w.titleScrollOffsetStarted)
        {
            w.titleScrollOffset = 0;
            w.titleScrollOffsetStarted = 1;
        }
        if (!w.titleScrollStarted)
        {
            w.titleScroll = 0;
            w.titleScrollStarted = 1;
        }
        *Pointer<Quad>(frame + 0x70) = *Pointer<Quad>(0x1dd67c0);
        Float titleScroll = asFloat(w.titleScroll);
        if (titleScroll <= 0.0f)
            w.titleScroll = Float(126.0f).bits;
        else
            w.titleScroll = (titleScroll - 0.5f).bits;
        w.titleScrollOffset = fptosi(asFloat(w.titleScroll));
        int texture2 = CTextureManager_GetTexture2(kTextures, 0x1dddf80, -1);
        int texture22 = CTextureManager_GetTexture2(kTextures, 0x1dddf88, -1);
        if (!texture2)
            return;
        if (!texture22)
            return;
        uint32_t n = texture2;
        int n2 = *Pointer<uint32_t>(n + 40) & 16383;
        int n3 = int(*Pointer<uint64_t>(n + 40) >> 14) & 63;
        uint32_t n4 = texture22;
        int n5 = *Pointer<uint32_t>(n4 + 40) & 16383;
        int n6 = int(*Pointer<uint64_t>(n4 + 40) >> 14) & 63;
        int titleScrollOffset = w.titleScrollOffset;
        if (titleScrollOffset != 128)
        {
            Member(TexScrollFrame, lower.x, frame + 0x80) = 0;
            Member(TexScrollFrame, lower.y, frame + 0x84) = titleScrollOffset;
            Member(TexScrollFrame, lower.w, frame + 0x88) = Float(Float::raw(0x80)).bits;
            Member(TexScrollFrame, lower.h, frame + 0x8c) = 128 - titleScrollOffset;
            MoveImageTest(0, n5, n6, 0, frame + 0x80, n2, n3, 0, 0, 0, 0);
        }
        int titleScrollOffset2 = w.titleScrollOffset;
        if (!titleScrollOffset2)
            return;
        Member(TexScrollFrame, upper.x, frame + 0x90) = 0;
        Member(TexScrollFrame, upper.y, frame + 0x94) = 0;
        Member(TexScrollFrame, upper.w, frame + 0x98) = Float(Float::raw(0x80)).bits;
        Member(TexScrollFrame, upper.h, frame + 0x9c) = titleScrollOffset2;
        MoveImageTest(0, n5, n6, 0, frame + 0x90, n2, n3, 0, 0, 128 - titleScrollOffset2, 0);
    }

    // void SmokeProcess() (the second): every 8th frame two puffs into the group at gp - 0x6618, from 0x1DDA9B0's
    // point and from (-550, 0, 300), each a random colour; the group is stepped and drawn every frame.
    DC_OVERLAY_ROUTINE(title, 0x1dc2d30, "SmokeProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        // The puff (sp + 0x20 of its frame): the frame opened first on a call, opened before on a resume.
        const uint32_t group = call.gpRelative(-0x6618);
        uint32_t point = call.sp() + 0x20;
        uint32_t p = 0, colour = 0;
        int puff = 0;
        // Resuming inside a puff: which one, from the return address.
        if (call.from >= 0x1dc2db4 && call.from <= 0x1dc2fec)
            p = call.sp() + 0x30, colour = call.sp() + 0x1f0, puff = 0;
        else if (call.from >= 0x1dc302c && call.from <= 0x1dc3264)
            p = call.sp() + 0x110, colour = call.sp() + 0x230, puff = 1;
        switch (call.from)
        {
        case 0x1dc2db4: case 0x1dc302c: goto initialized;
        case 0x1dc2dc4: case 0x1dc303c: goto placed;
        case 0x1dc2dd4: case 0x1dc304c: goto first;
        case 0x1dc2e0c: case 0x1dc3084: goto second;
        case 0x1dc2e70: case 0x1dc30e8: goto third;
        case 0x1dc2ed8: case 0x1dc3150: goto textured;
        case 0x1dc2ee4: case 0x1dc315c: goto coloured;
        case 0x1dc2fec: goto entered;
        case 0x1dc3264: goto steps;
        case 0x1dc3274: goto stepped;
        case 0x1dc3280: goto out;
        default: break;
        }
        call.open(0x270, saves);
        point = call.sp() + 0x20;
        countFrame(call, w.titleSmoke2Count, w.titleSmoke2Started);
        r[2].ud[0] = sx(static_cast<uint32_t>(w.titleSmoke2Count));
        if (r[2].ud[0] == 0)
        {
            r[2].ud[0] = sx(0x1dda9b0);
            r[3].ud[0] = sx(point);
            copy128(call, 2, 0x1dda9b0, point);
            for (puff = 0; puff < 2; ++puff)
            {
                p = call.sp() + (puff ? 0x110 : 0x30);
                colour = call.sp() + (puff ? 0x230 : 0x1f0);
                puffClear(call, p);
                if (call.callGuest(8, kParamInit, puff ? 0x1dc302c : 0x1dc2db4))
                    return;
            initialized:
                r[4].ud[0] = sx(p + 0x20);
                r[5].ud[0] = sx(point);
                if (call.callGuest(8, kCopyVector, puff ? 0x1dc303c : 0x1dc2dc4))
                    return;
            placed:
                r[2].ud[0] = 1;
                word(call, p + 4) = 1;
                if (call.callGuest(8, kRand, puff ? 0x1dc304c : 0x1dc2dd4))
                    return;
            first:
                puffFirst(call, p);
                if (call.callGuest(8, kRand, puff ? 0x1dc3084 : 0x1dc2e0c))
                    return;
            second:
                puffSecond(call, p, 1, -0x7db8);
                if (call.callGuest(8, kRand, puff ? 0x1dc30e8 : 0x1dc2e70))
                    return;
            third:
                puffThird(call, p, 0x1ddf9b8);
                if (call.callGuest(8, kGetTexture, puff ? 0x1dc3150 : 0x1dc2ed8))
                    return;
            textured:
                word(call, p + 0xbc) = r[2].uw[0];
                if (call.callGuest(8, kRand, puff ? 0x1dc315c : 0x1dc2ee4))
                    return;
            coloured:
                puffColour(call, p, colour);
                r[2].ud[0] = 0x41a00000;
                word(call, p + 8) = 0x41a00000; // 20.0f
                word(call, p + 0xc) = 0x41a00000;
                r[2].ud[0] = 0x3c;
                word(call, p + 0xd4) = 0x3c;
                r[4].ud[0] = sx(group);
                r[5].ud[0] = sx(p);
                if (puff)
                    goto entering;
                if (call.callGuest(8, kEnter, 0x1dc2fec))
                    return;
            entered:
                r[2].ud[0] = sx(0xfffffdda); // -550
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                word(call, point) = f[0];
                word(call, point + 4) = 0;
                r[2].ud[0] = 0x43960000;
                word(call, point + 8) = 0x43960000; // 300.0f
            }
        entering:
            if (call.callGuest(8, kEnter, 0x1dc3264))
                return;
        }
    steps:
        r[4].ud[0] = sx(group);
        r[5].ud[0] = 1;
        if (call.callGuest(8, kStep, 0x1dc3274))
            return;
    stepped:
        r[4].ud[0] = sx(group);
        if (call.callGuest(8, kDraw, 0x1dc3280))
            return;
    out:
        call.close(0x270, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc2d30, 0x1dc2db4, 0x1dc2dc4, 0x1dc2dd4, 0x1dc2e0c, 0x1dc2e70, 0x1dc2ed8, 0x1dc2ee4,
                       0x1dc2fec, 0x1dc302c, 0x1dc303c, 0x1dc304c, 0x1dc3084, 0x1dc30e8, 0x1dc3150, 0x1dc315c,
                       0x1dc3264, 0x1dc3274, 0x1dc3280);

    // void setTexScroll() (the second): the scroll position steps up by 0.5 from 0 below 126, then back to 0; the
    // texture 0x1DDF9D8 names is copied into 0x1DDF9E0's (pixel format 0x13, both rectangles' fields set at sp + 0x90
    // and + 0x98 as the original does, though they are unused), its columns from the position first.
    DC_OVERLAY_FUNCTION(title, 0x1dc3880, "setTexScroll__Fv", void, setTexScroll_title, ())
    {
        World &w = world();
        const Float position = asFloat(w.titleScroll2);
        w.titleScroll2 = position < 126.0f ? (position + 0.5f).bits : 0;
        w.titleScroll2Offset = fptosi(asFloat(w.titleScroll2));
        const Pointer<CTexture> source(CTextureManager_GetTexture2(kTextures, 0x1ddf9d8, -1));
        const Pointer<CTexture> target(CTextureManager_GetTexture2(kTextures, 0x1ddf9e0, -1));
        if (!source || !target)
            return;
        const auto base = [](Pointer<CTexture> t) { return int(t->tex0 & 0x3fff); };
        const auto width = [](Pointer<CTexture> t) { return int(t->tex0 >> 14 & 0x3f); };
        const int fromBase = base(source), fromWidth = width(source), toBase = base(target), toWidth = width(target);
        Local<IntRect> columns;
        if (const uint32_t x = w.titleScroll2Offset; x != 128)
        {
            *columns = {x, 0, 128 - x, 128};
            MoveImageTest(0, toBase, toWidth, 0x13, &columns, fromBase, fromWidth, 0x13, 0, 0, 0);
        }
        if (const uint32_t x = w.titleScroll2Offset; x != 0)
        {
            *columns = {0, 0, x, 128};
            MoveImageTest(0, toBase, toWidth, 0x13, &columns, fromBase, fromWidth, 0x13, 128 - x, 0, 0);
        }
    }

    // WaterProcess(): it calls setTexScroll, setTexAnim, MGGetFBuffTex, CTextureManager::GetTexture, MGMoveImage,
    // CCamera::GetRef, CFrame::SetPosition, MGSetGsZBUF and others.
    DC_OVERLAY_FUNCTION(title, 0x1dc32a0, "WaterProcess__Fv", void, WaterProcess, ())
    {
        Frame<0x60> frame;
        setTexScroll_title();
        setTexAnim_title();
        MGGetFBuffTex(frame + 0x48);
        Pointer<IntRect>(frame + 0x20)->x = 0;
        Member(IntRect, y, frame + 0x24) = 0;
        Member(IntRect, w, frame + 0x28) = Float(Float::raw(0x280)).bits;
        Member(IntRect, h, frame + 0x2c) = Float(Float::raw(0xe0)).bits;
        Pointer<CTexture> texture2(CTextureManager_GetTexture2(0x1c75870, 0x1ddf9c8, -1));
        Pointer<GsTex0Reg> gsTex0Reg(frame + 0x50);
        gsTex0Reg->value = texture2->tex0;
        MGMoveImage(frame + 0x48, frame + 0x20, gsTex0Reg, 0, 0, 0);
        CCamera_GetRef(0x1e095e0, frame + 0x30);
        *Pointer<uint32_t>(frame + 0x34) = 0xc1500000;
        CFrame_SetPosition(0x1e2b460, frame + 0x30);
        Pointer<GsZbufReg> gsZbufReg(frame + 0x58);
        gsZbufReg->value = *Pointer<uint64_t>(0x2a23e0);
        Member(GsZbufFields, mask, frame + 0x5c) = (Member(GsZbufFields, mask, frame + 0x5c) & -2) | 1;
        MGSetGsZBUF(gsZbufReg);
        int fptosi2 = fptosi(32.0f * Float(rand()) / 2.1474836e+09f);
        CWater_Shake(0x1e2b3b0, fptosi2, fptosi(32.0f * Float(rand()) / 2.1474836e+09f), -0.5f);
        CWater_Hamon(0x1e2b3b0);
        CWater_DrawVu1(0x1e2b3b0, 0x1c75520, GetVif1Packet(), 0);
        MGSetGsZBUF(0x2a23e0);
    }

    // KageCheck(int): a leaf (no calls).
    DC_OVERLAY_FUNCTION(title, 0x1dc3480, "KageCheck__Fi", int, KageCheck, (int a0))
    {
        if (a0 == 1)
            return 0;
        if (a0 == 3)
            return 0;
        if (a0 == 4)
            return 0;
        if (a0 == 5)
            return 0;
        if (a0 == 14)
            return 0;
        if (a0 == 15)
            return 0;
        if (a0 == 16)
            return 0;
        if (int(opScript().act) < 7 && a0 == 18)
            return 0;
        if (a0 == 17)
            return 0;
        if (a0 == 19)
            return 0;
        if (a0 == 20)
            return 0;
        return 1;
    }

    // LightSet(float, float, float, int): it calls sceVu0Normalize, sceVu0CopyMatrix, DistVector, fptosi, rand,
    // MGSetPLight, sceVu0CopyVector, MGSetAmbient.
    DC_OVERLAY_FUNCTION(title, 0x1dc35b0, "LightSet__Ffffi", void, LightSet, (Float a0, Float a1, Float a2, int a3))
    {
        Frame<0xc0> frame;
        Pointer<FVector>(frame + 0x40)->x = (-a0).bits;
        if (!a3)
            Member(FVector, y, frame + 0x44) = *Pointer<uint32_t>(0x2a1be0);
        else
            Member(FVector, y, frame + 0x44) = *Pointer<uint32_t>(0x2a1be4);
        int n = frame + 0x48;
        Member(FVector, z, uint32_t(n)) = (asFloat(*Pointer<uint32_t>(0x2a1be8)) - a2).bits;
        int n2 = frame + 0x40;
        sceVu0Normalize(n2, n2);
        titleLightMatrix().m00 = Pointer<FVector>(frame + 0x40)->x;
        int n3 = frame + 0x44;
        titleLightMatrix().m10 = Member(FVector, y, uint32_t(n3));
        titleLightMatrix().m20 = Member(FVector, z, uint32_t(n));
        Pointer<FVector>(frame + 0x40)->x = a0.bits;
        Member(FVector, y, uint32_t(n3)) = *Pointer<uint32_t>(0x2a1bec);
        Member(FVector, z, uint32_t(n)) = (a2 - asFloat(*Pointer<uint32_t>(0x2a1be8))).bits;
        int n4 = frame + 0x40;
        sceVu0Normalize(n4, n4);
        titleLightMatrix().m01 = Pointer<FVector>(frame + 0x40)->x;
        titleLightMatrix().m11 = Member(FVector, y, uint32_t(n3));
        titleLightMatrix().m21 = Member(FVector, z, uint32_t(n));
        sceVu0CopyMatrix(frame + 0x50, 0x251bc0);
        Pointer<FVector>(frame + 0x90)->x = a0.bits;
        Member(FVector, y, frame + 0x94) = a1.bits;
        Member(FVector, z, frame + 0x98) = a2.bits;
        Member(FVector, w, frame + 0x9c) = 0;
        Pointer<FVector>(frame + 0xa0)->x = 0;
        Member(FVector, y, frame + 0xa4) = 0;
        Member(FVector, z, frame + 0xa8) = *Pointer<uint32_t>(0x2a1be8);
        Member(FVector, w, frame + 0xac) = 0;
        int n5 = fptosi(DistVector2(frame + 0x90, frame + 0xa0)) / 20;
        if (n5 >= 61)
            n5 = 60;
        Pointer<FMatrix>(frame + 0x50)->m00 = (asFloat(Pointer<FMatrix>(frame + 0x50)->m00) - Float(n5)).bits;
        int rand2 = rand();
        Pointer<FMatrix>(frame + 0x50)->m00 = (asFloat(Pointer<FMatrix>(frame + 0x50)->m00) + Float(rand2 % 20 - 10)).bits;
        MGSetPLight(0x251b80, frame + 0x50);
        sceVu0CopyVector(frame + 0xb0, 2432000);
        if (opScript().act != 7)
        {
            int n6 = fptosi(DistVector2(frame + 0x90, frame + 0xa0)) / 10;
            if (n6 >= 21)
                n6 = 20;
            Float f = asFloat(Pointer<FVector>(frame + 0xb0)->x) + 20.0f;
            Pointer<FVector>(frame + 0xb0)->x = f.bits;
            Pointer<FVector>(frame + 0xb0)->x = (f - Float(n6)).bits;
        }
        else
        {
            Pointer<FVector>(frame + 0xb0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) + 25.0f).bits;
            Member(FVector, y, frame + 0xb4) = (asFloat(Member(FVector, y, frame + 0xb4)) + 10.0f).bits;
        }
        MGSetAmbient(frame + 0xb0);
    }
}
