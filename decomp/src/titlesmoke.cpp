// The title overlay's (module "title") smoke and scrolling textures. The title has two copies of each, from two source
// files: SmokeProcess sends a smoke puff into an effect group every 8th frame and steps and draws the group;
// setTexScroll scrolls one texture through another: two MoveImageTest copies a frame, between the textures' GS base
// pointers (their TEX0 words). The port runs MoveImageTest natively (runtime/dc_native.cpp maps each base to its native
// texture record and copies there; no GS); set2DSprite and GetVif1Packet are native too. Their frame counters, scroll
// positions and first-call bytes left guest RAM for the native world (world.h: titleSmoke..., titleScroll...); these
// are their only readers and writers. The effect groups (gp - 0x6728, gp - 0x6618) stay in guest RAM: their addresses
// are passed.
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
    DC_OVERLAY_ROUTINE(title, 0x1db6940, "SmokeProcess__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        // The puff (sp + 0x20 of its frame): the frame opened first on a call, opened before on a resume.
        const uint32_t group = call.gpRelative(-0x6728);
        uint32_t p = call.sp() + 0x20;
        switch (call.from)
        {
        case 0x1db69a4: goto initialized;
        case 0x1db69f8: goto placed;
        case 0x1db6a10: goto placed;
        case 0x1db6a20: goto first;
        case 0x1db6a58: goto second;
        case 0x1db6ab8: goto third;
        case 0x1db6b20: goto textured;
        case 0x1db6b6c: goto entered;
        case 0x1db6b7c: goto stepped;
        case 0x1db6b88: goto drawn;
        case 0x1db6bb4: goto placedAgain;
        case 0x1db6bc4: goto enteredAgain;
        case 0x1db6bd0: goto out;
        default: break;
        }
        call.open(0x140, saves);
        p = call.sp() + 0x20;
        countFrame(call, w.titleSmokeCount, w.titleSmokeStarted);
        puffClear(call, p);
        if (call.callGuest(8, kParamInit, 0x1db69a4))
            return;
    initialized:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.titleSmokeCount));
        if (r[2].ud[0] != 0)
            goto entered;
        r[5].ud[0] = sx(call.sp() + 0x100);
        copy128(call, 2, 0x1dd6670, call.sp() + 0x100);
        r[6].ud[0] = sx(call.sp() + 0x110);
        copy128(call, 2, 0x1dd6680, call.sp() + 0x110);
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(opScript(call.ram).step);
        r[2].ud[0] = 0x13;
        r[4].ud[0] = sx(p + 0x20);
        if (r[3].ud[0] == r[2].ud[0])
        {
            r[5] = r[6];
            if (call.callGuest(8, kCopyVector, 0x1db6a10))
                return;
        }
        else if (call.callGuest(8, kCopyVector, 0x1db69f8))
            return;
    placed:
        r[2].ud[0] = 1;
        word(call, p + 4) = 1;
        if (call.callGuest(8, kRand, 0x1db6a20))
            return;
    first:
        puffFirst(call, p);
        if (call.callGuest(8, kRand, 0x1db6a58))
            return;
    second:
        puffSecond(call, p, 2, -0x7c18);
        if (call.callGuest(8, kRand, 0x1db6ab8))
            return;
    third:
        puffThird(call, p, 0x1ddddb8);
        if (call.callGuest(8, kGetTexture, 0x1db6b20))
            return;
    textured:
        word(call, p + 0xbc) = r[2].uw[0];
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x130) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x134) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x138) = 0x80;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x13c) = 0x80;
        r[2].ud[0] = sx(call.sp() + 0x130);
        copy128(call, 2, call.sp() + 0x130, r[16].uw[0]);
        r[2].ud[0] = 0x41f00000;
        word(call, p + 8) = 0x41f00000; // 30.0f
        r[2].ud[0] = 0x41500000;
        word(call, p + 0xc) = 0x41500000; // 13.0f
        r[2].ud[0] = 0x3c;
        DC_MEMBER(CEffectParam, texAnimeLoop, call.ram, p + 0xd4) = 0x3c;
        r[4].ud[0] = sx(group);
        r[5].ud[0] = sx(p);
        if (call.callGuest(8, kEnter, 0x1db6b6c))
            return;
    entered:
        r[4].ud[0] = sx(group);
        r[5].ud[0] = 1;
        if (call.callGuest(8, kStep, 0x1db6b7c))
            return;
    stepped:
        r[4].ud[0] = sx(group);
        if (call.callGuest(8, kDraw, 0x1db6b88))
            return;
    drawn:
        r[2].ud[0] = sx(static_cast<uint32_t>(w.titleSmokeCount));
        if (r[2].ud[0] == 0)
        {
            r[5].ud[0] = sx(call.sp() + 0x120);
            copy128(call, 2, 0x1dd6690, call.sp() + 0x120);
            r[4].ud[0] = sx(p + 0x20);
            if (call.callGuest(8, kCopyVector, 0x1db6bb4))
                return;
        placedAgain:
            r[4].ud[0] = sx(group);
            r[5].ud[0] = sx(p);
            if (call.callGuest(8, kEnter, 0x1db6bc4))
                return;
        }
    enteredAgain:
        r[4].ud[0] = sx(group);
        if (call.callGuest(8, kDraw, 0x1db6bd0))
            return;
    out:
        call.close(0x140, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db6940, 0x1db69a4, 0x1db69f8, 0x1db6a10, 0x1db6a20, 0x1db6a58, 0x1db6ab8, 0x1db6b20,
                       0x1db6b6c, 0x1db6b7c, 0x1db6b88, 0x1db6bb4, 0x1db6bc4, 0x1db6bd0);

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
    DC_OVERLAY_ROUTINE(title, 0x1db82d0, "setTexScroll__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0x60}, {19, 0x50}, {18, 0x40}, {17, 0x30}, {16, 0x20}};
        switch (call.from)
        {
        case 0x1db833c: goto dead1;
        case 0x1db834c: goto dead2;
        case 0x1db8360: goto dead3;
        case 0x1db8374: goto dead4;
        case 0x1db8380: goto dead5;
        case 0x1db838c: goto dead6;
        case 0x1db8398: goto scroll;
        case 0x1db83e4: goto rounded;
        case 0x1db8404: goto source;
        case 0x1db8424: goto destination;
        case 0x1db84cc: goto moved;
        case 0x1db8524: goto out;
        default: break;
        }
        call.open(0xa0, saves);
        r[2].ud[0] = sbyte(w.titleScrollOffsetStarted);
        if (r[2].ud[0] == 0)
        {
            w.titleScrollOffset = 0;
            r[2].ud[0] = 1;
            w.titleScrollOffsetStarted = 1;
        }
        r[2].ud[0] = sbyte(w.titleScrollStarted);
        if (r[2].ud[0] == 0)
        {
            w.titleScroll = 0;
            r[2].ud[0] = 1;
            w.titleScrollStarted = 1;
        }
        r[2].ud[0] = sx(0x1dd67c0);
        r[3].ud[0] = sx(call.sp() + 0x70);
        copy128(call, 2, 0x1dd67c0, call.sp() + 0x70);
        goto scroll;
        // Never run (the jump above skips it): a VIF1 packet for the copy (sceVif1Pk*, which the port retires: reaching
        // one throws), kept only for the resumes.
        if (call.callGuest(8, 0x120c80, 0x1db833c)) // sceVif1PkCnt
            return;
    dead1:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5] = r[0];
        if (call.callGuest(8, 0x120e38, 0x1db834c)) // sceVif1PkOpenDirectCode
            return;
    dead2:
        r[2].ud[0] = sx(call.sp() + 0x70);
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        for (uint32_t i = 0; i < 4; ++i)
            r[5].uw[i] = word(call, call.sp() + 0x70 + i * 4);
        if (call.callGuest(8, 0x120ec0, 0x1db8360)) // sceVif1PkOpenGifTag
            return;
    dead3:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        r[5].ud[0] = 0x3f;
        r[6] = r[0];
        if (call.callGuest(8, 0x121028, 0x1db8374)) // sceVif1PkAddGsAD
            return;
    dead4:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120ed8, 0x1db8380)) // sceVif1PkCloseGifTag
            return;
    dead5:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120e90, 0x1db838c)) // sceVif1PkCloseDirectCode
            return;
    dead6:
        r[4].ud[0] = sx(gpWord(call, -0x742c));
        if (call.callGuest(8, 0x120c28, 0x1db8398)) // sceVif1PkTerminate
            return;
    scroll:
        f[1] = w.titleScroll;
        f[0] = 0;
        call.leaveCondition(bozo::ps2f::le(f[1], f[0]));
        if (bozo::ps2f::le(f[1], f[0]))
        {
            r[2].ud[0] = 0x42fc0000;
            w.titleScroll = 0x42fc0000; // 126.0f
        }
        else
        {
            r[2].ud[0] = 0x3f000000;
            f[0] = bozo::fsub(call.ctx, f[1], 0x3f000000u);
            w.titleScroll = f[0];
        }
        f[12] = w.titleScroll;
        if (call.callGuest(8, kFptosi, 0x1db83e4))
            return;
    rounded:
        w.titleScrollOffset = static_cast<int32_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0x1dddf80);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kGetTexture, 0x1db8404))
            return;
    source:
        r[16] = r[2];
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0x1dddf88);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kGetTexture, 0x1db8424))
            return;
    destination:
        if (r[16].ud[0] == 0 || r[2].ud[0] == 0)
            goto out;
        texture(call, r[16].uw[0], 17, 16);
        texture(call, r[2].uw[0], 18, 19);
        r[4].ud[0] = sx(static_cast<uint32_t>(w.titleScrollOffset));
        r[3].ud[0] = 0x80;
        if (r[4].ud[0] == r[3].ud[0])
            goto moved;
        r[2].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        DC_MEMBER(TexScrollFrame, lower.x, call.ram, call.sp() + 0x80) = 0;
        DC_MEMBER(TexScrollFrame, lower.y, call.ram, call.sp() + 0x84) = r[4].uw[0];
        DC_MEMBER(TexScrollFrame, lower.w, call.ram, call.sp() + 0x88) = r[3].uw[0];
        DC_MEMBER(TexScrollFrame, lower.h, call.ram, call.sp() + 0x8c) = r[2].uw[0];
        stacked(call, 0);
        moveImage(call, 0x80, 0);
        if (call.callGuest(8, kMoveImage, 0x1db84cc))
            return;
    moved:
        r[3].ud[0] = sx(static_cast<uint32_t>(w.titleScrollOffset));
        if (r[3].ud[0] == 0)
            goto out;
        DC_MEMBER(TexScrollFrame, upper.x, call.ram, call.sp() + 0x90) = 0;
        DC_MEMBER(TexScrollFrame, upper.y, call.ram, call.sp() + 0x94) = 0;
        DC_MEMBER(TexScrollFrame, upper.w, call.ram, call.sp() + 0x98) = 0x80;
        DC_MEMBER(TexScrollFrame, upper.h, call.ram, call.sp() + 0x9c) = r[3].uw[0];
        r[2].ud[0] = sx(0x80u - r[3].uw[0]);
        stacked(call, 0);
        *Ptr<uint64_t>{call.ram, call.sp() + 8} = r[2].ud[0];
        moveImage(call, 0x90, 0);
        if (call.callGuest(8, kMoveImage, 0x1db8524))
            return;
    out:
        call.close(0xa0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1db82d0, 0x1db833c, 0x1db834c, 0x1db8360, 0x1db8374, 0x1db8380, 0x1db838c, 0x1db8398,
                       0x1db83e4, 0x1db8404, 0x1db8424, 0x1db84cc, 0x1db8524);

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
    DC_OVERLAY_ROUTINE(title, 0x1dc3880, "setTexScroll__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {
            {31, 0x60}, {19, 0x50}, {18, 0x40}, {17, 0x30}, {16, 0x20}};
        // A 64-bit word's base (bits 0..13) and width (14..19) fields set from a texture's, at sp + at.
        const auto fields = [&](uint32_t at, int base, int width) {
            auto half = Ptr<uint16_t>{call.ram, call.sp() + at};
            r[3].ud[0] = *half;
            r[4].ud[0] = r[base].ud[0] & 0x3fff;
            r[9].ud[0] = sx(0xffffc000);
            r[3].ud[0] &= r[9].ud[0];
            r[3].ud[0] |= r[4].ud[0];
            *half = static_cast<uint16_t>(r[3].uw[0]);
            auto dword = Ptr<uint64_t>{call.ram, call.sp() + at};
            r[5].ud[0] = *dword;
            r[3].ud[0] = r[width].ud[0] & 0x3f;
            r[4].ud[0] = r[3].ud[0] << 14;
            r[3].ud[0] = 0xfffffffffff00000ull;
            r[8].ud[0] = r[3].ud[0] | 0x3fff;
            r[3].ud[0] = r[5].ud[0] & r[8].ud[0];
            r[3].ud[0] |= r[4].ud[0];
            *dword = r[3].ud[0];
            auto format = Ptr<uint16_t>{call.ram, call.sp() + at + 2};
            r[3].ud[0] = *format;
            r[7].ud[0] = 0x130;
            r[6].ud[0] = sx(0xfffffc0f);
            r[3].ud[0] &= r[6].ud[0];
            r[3].ud[0] |= r[7].ud[0];
            *format = static_cast<uint16_t>(r[3].uw[0]);
        };
        switch (call.from)
        {
        case 0x1dc38e4: goto rounded;
        case 0x1dc3904: goto source;
        case 0x1dc3924: goto destination;
        case 0x1dc3a58: goto moved;
        case 0x1dc3ab0: goto out;
        default: break;
        }
        call.open(0xa0, saves);
        f[1] = w.titleScroll2;
        r[2].ud[0] = 0x42fc0000;
        f[0] = 0x42fc0000; // 126.0f
        call.leaveCondition(bozo::ps2f::lt(f[1], f[0]));
        if (bozo::ps2f::lt(f[1], f[0]))
        {
            r[2].ud[0] = 0x3f000000;
            f[0] = bozo::fadd(call.ctx, f[1], 0x3f000000u);
            w.titleScroll2 = f[0];
        }
        else
            w.titleScroll2 = 0;
        f[12] = w.titleScroll2;
        if (call.callGuest(8, kFptosi, 0x1dc38e4))
            return;
    rounded:
        w.titleScroll2Offset = static_cast<int32_t>(r[2].uw[0]);
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0x1ddf9d8);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kGetTexture, 0x1dc3904))
            return;
    source:
        r[16] = r[2];
        r[2].ud[0] = 0x1de0000;
        r[4].ud[0] = sx(kTextures);
        r[5].ud[0] = sx(0x1ddf9e0);
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, kGetTexture, 0x1dc3924))
            return;
    destination:
        if (r[16].ud[0] == 0 || r[2].ud[0] == 0)
            goto out;
        texture(call, r[16].uw[0], 17, 16);
        texture(call, r[2].uw[0], 18, 19);
        fields(0x90, 17, 16);
        fields(0x98, 18, 19);
        r[4].ud[0] = sx(static_cast<uint32_t>(w.titleScroll2Offset));
        r[3].ud[0] = 0x80;
        if (r[4].ud[0] == r[3].ud[0])
            goto moved;
        r[2].ud[0] = sx(r[3].uw[0] - r[4].uw[0]);
        DC_MEMBER(TexScroll2Frame, right.x, call.ram, call.sp() + 0x70) = r[4].uw[0];
        DC_MEMBER(TexScroll2Frame, right.y, call.ram, call.sp() + 0x74) = 0;
        DC_MEMBER(TexScroll2Frame, right.w, call.ram, call.sp() + 0x78) = r[2].uw[0];
        DC_MEMBER(TexScroll2Frame, right.h, call.ram, call.sp() + 0x7c) = r[3].uw[0];
        stacked(call, 0);
        moveImage(call, 0x70, 0x13);
        if (call.callGuest(8, kMoveImage, 0x1dc3a58))
            return;
    moved:
        r[3].ud[0] = sx(static_cast<uint32_t>(w.titleScroll2Offset));
        if (r[3].ud[0] == 0)
            goto out;
        DC_MEMBER(TexScroll2Frame, left.x, call.ram, call.sp() + 0x80) = 0;
        DC_MEMBER(TexScroll2Frame, left.y, call.ram, call.sp() + 0x84) = 0;
        DC_MEMBER(TexScroll2Frame, left.w, call.ram, call.sp() + 0x88) = r[3].uw[0];
        DC_MEMBER(TexScroll2Frame, left.h, call.ram, call.sp() + 0x8c) = 0x80;
        r[2].ud[0] = sx(0x80u - r[3].uw[0]);
        stacked(call, r[2].ud[0]);
        moveImage(call, 0x80, 0x13);
        if (call.callGuest(8, kMoveImage, 0x1dc3ab0))
            return;
    out:
        call.close(0xa0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc3880, 0x1dc38e4, 0x1dc3904, 0x1dc3924, 0x1dc3a58, 0x1dc3ab0);

    // WaterProcess(): it calls setTexScroll, setTexAnim, MGGetFBuffTex, CTextureManager::GetTexture, MGMoveImage,
    // CCamera::GetRef, CFrame::SetPosition, MGSetGsZBUF and others.
    DC_OVERLAY_ROUTINE(title, 0x1dc32a0, "WaterProcess__Fv", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1dc32b4: goto L1dc32b4;
        case 0x1dc32bc: goto L1dc32bc;
        case 0x1dc32c8: goto L1dc32c8;
        case 0x1dc32fc: goto L1dc32fc;
        case 0x1dc3324: goto L1dc3324;
        case 0x1dc3338: goto L1dc3338;
        case 0x1dc3354: goto L1dc3354;
        case 0x1dc3380: goto L1dc3380;
        case 0x1dc3388: goto L1dc3388;
        case 0x1dc33bc: goto L1dc33bc;
        case 0x1dc33c8: goto L1dc33c8;
        case 0x1dc33fc: goto L1dc33fc;
        case 0x1dc341c: goto L1dc341c;
        case 0x1dc342c: goto L1dc342c;
        case 0x1dc3434: goto L1dc3434;
        case 0x1dc3454: goto L1dc3454;
        case 0x1dc3460: goto L1dc3460;
        default: break;
        }
        call.open(0x60, saves);
        if (call.callGuest(8, 0x1dc3880, 0x1dc32b4)) // setTexScroll
            return;
    L1dc32b4:
        if (call.callGuest(8, 0x1dc3ad0, 0x1dc32bc)) // setTexAnim
            return;
    L1dc32bc:
        r[4].ud[0] = sx(call.sp() + 0x48);
        if (call.callGuest(8, 0x12f130, 0x1dc32c8)) // MGGetFBuffTex
            return;
    L1dc32c8:
        DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x20) = 0;
        DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x24) = 0;
        DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x28) = 0x280;
        DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x2c) = 0xe0;
        r[2].ud[0] = 0x1c70000;
        r[4].ud[0] = 0x1c75870;
        r[2].ud[0] = 0x1de0000;
        r[5].ud[0] = 0x1ddf9c8;
        r[6].ud[0] = sx(0xffffffff);
        if (call.callGuest(8, 0x1312d0, 0x1dc32fc)) // CTextureManager::GetTexture
            return;
    L1dc32fc:
        r[6].ud[0] = sx(call.sp() + 0x50);
        r[2].ud[0] = DC_FIELD(CTexture, tex0, call.ram, r[2].uw[0]);
        DC_FIELD(GsTex0Reg, value, call.ram, r[6].uw[0]) = r[2].ud[0];
        r[4].ud[0] = sx(call.sp() + 0x48);
        r[5].ud[0] = sx(call.sp() + 0x20);
        r[7] = {};
        r[8] = {};
        r[9] = {};
        if (call.callGuest(8, 0x12f210, 0x1dc3324)) // MGMoveImage
            return;
    L1dc3324:
        r[2].ud[0] = 0x1e10000;
        r[4].ud[0] = 0x1e095e0;
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x1246a0, 0x1dc3338)) // CCamera::GetRef
            return;
    L1dc3338:
        r[2].ud[0] = 0xffffffffc1500000ull;
        word(call, call.sp() + 0x34) = r[2].uw[0];
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b460;
        r[5].ud[0] = sx(call.sp() + 0x30);
        if (call.callGuest(8, 0x127ee0, 0x1dc3354)) // CFrame::SetPosition
            return;
    L1dc3354:
        r[4].ud[0] = sx(call.sp() + 0x58);
        DC_FIELD(GsZbufReg, value, call.ram, r[4].uw[0]) = dword(call, call.gpRelative(-0x7410));
        r[5].ud[0] = DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0x5c);
        r[3].ud[0] = 0 + 0x1;
        r[2].ud[0] = (r[5].ud[0] & sx(0xfffffffe)) | r[3].ud[0];
        DC_MEMBER(GsZbufFields, mask, call.ram, call.sp() + 0x5c) = static_cast<uint8_t>(r[2].uw[0]);
        if (call.callGuest(8, 0x12eec0, 0x1dc3380)) // MGSetGsZBUF
            return;
    L1dc3380:
        if (call.callGuest(8, 0x1046f8, 0x1dc3388)) // rand
            return;
    L1dc3388:
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[1] = bozo::fmul(call.ctx, 0x42000000u, f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1dc33bc)) // fptosi
            return;
    L1dc33bc:
        r[16] = r[2];
        if (call.callGuest(8, 0x1046f8, 0x1dc33c8)) // rand
            return;
    L1dc33c8:
        f[1] = bozo::ps2f::fromInt(r[2].uw[0]);
        f[1] = bozo::fmul(call.ctx, 0x42000000u, f[1]);
        r[2].ud[0] = 0x4f000000;
        f[0] = r[2].uw[0];
        f[12] = bozo::fdiv(call.ctx, f[1], f[0]);
        if (call.callGuest(8, 0x1110b0, 0x1dc33fc)) // fptosi
            return;
    L1dc33fc:
        r[3].ud[0] = 0xffffffffbf000000ull;
        f[12] = r[3].uw[0];
        r[3].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b3b0;
        r[5] = r[16];
        r[6] = r[2];
        if (call.callGuest(8, 0x161370, 0x1dc341c)) // CWater::Shake
            return;
    L1dc341c:
        r[2].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b3b0;
        if (call.callGuest(8, 0x1611d0, 0x1dc342c)) // CWater::Hamon
            return;
    L1dc342c:
        if (call.callGuest(8, 0x12e280, 0x1dc3434)) // GetVif1Packet
            return;
    L1dc3434:
        r[3].ud[0] = 0x1e30000;
        r[4].ud[0] = 0x1e2b3b0;
        r[3].ud[0] = 0x1c70000;
        r[5].ud[0] = 0x1c75520;
        r[6] = r[2];
        r[7] = {};
        if (call.callGuest(8, 0x160f20, 0x1dc3454)) // CWater::DrawVu1
            return;
    L1dc3454:
        r[4].ud[0] = sx(call.gpRelative(-0x7410));
        if (call.callGuest(8, 0x12eec0, 0x1dc3460)) // MGSetGsZBUF
            return;
    L1dc3460:
    out:
        call.close(0x60, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc32a0, 0x1dc32b4, 0x1dc32bc, 0x1dc32c8, 0x1dc32fc, 0x1dc3324, 0x1dc3338, 0x1dc3354,
                              0x1dc3380, 0x1dc3388, 0x1dc33bc, 0x1dc33c8, 0x1dc33fc, 0x1dc341c, 0x1dc342c, 0x1dc3434,
                              0x1dc3454, 0x1dc3460);

    // KageCheck(int): a leaf (no calls).
    DC_OVERLAY_ROUTINE(title, 0x1dc3480, "KageCheck__Fi", leaf, v0)
    {
        auto &r = call.ctx->r;
        r[2].ud[0] = 1;
        if (r[4].ud[0] == r[2].ud[0])
        {
            r[2] = {};
        }
        else
        {
            r[2].ud[0] = 3;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L1dc35a0;
            }
            r[2].ud[0] = 4;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L1dc35a0;
            }
            r[2].ud[0] = 5;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L1dc35a0;
            }
            r[2].ud[0] = 0xe;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L1dc35a0;
            }
            r[2].ud[0] = 0xf;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L1dc35a0;
            }
            r[2].ud[0] = 0x10;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L1dc35a0;
            }
            r[1].ud[0] = 0x1de0000;
            r[2].ud[0] = sx(opScript(call.ram).act);
            r[1].ud[0] = sd(r[2].ud[0]) < 7 ? 1 : 0;
            if (r[1].ud[0] != 0)
            {
                r[2].ud[0] = 0x12;
                if (r[4].ud[0] == r[2].ud[0])
                {
                    r[2] = {};
                    goto L1dc35a0;
                }
            }
            r[2].ud[0] = 0x11;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L1dc35a0;
            }
            r[2].ud[0] = 0x13;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L1dc35a0;
            }
            r[2].ud[0] = 0x14;
            if (r[4].ud[0] == r[2].ud[0])
            {
                r[2] = {};
                goto L1dc35a0;
            }
            r[2].ud[0] = 1;
        }
    L1dc35a0:
        return;
    }

    // LightSet(float, float, float, int): it calls sceVu0Normalize, sceVu0CopyMatrix, DistVector, fptosi, rand,
    // MGSetPLight, sceVu0CopyVector, MGSetAmbient.
    DC_OVERLAY_ROUTINE(title, 0x1dc35b0, "LightSet__Ffffi", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x1dc3620: goto L1dc3620;
        case 0x1dc3670: goto L1dc3670;
        case 0x1dc36a8: goto L1dc36a8;
        case 0x1dc36dc: goto L1dc36dc;
        case 0x1dc36e8: goto L1dc36e8;
        case 0x1dc3730: goto L1dc3730;
        case 0x1dc3774: goto L1dc3774;
        case 0x1dc3788: goto L1dc3788;
        case 0x1dc37ac: goto L1dc37ac;
        case 0x1dc37b8: goto L1dc37b8;
        case 0x1dc3850: goto L1dc3850;
        default: break;
        }
        call.open(0xc0, saves);
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[22] = f[12];
        f[21] = f[13];
        f[20] = f[14];
        f[0] = f[22] ^ 0x80000000;
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40) = f[0];
        if (r[4].ud[0] == 0)
        {
            f[0] = gpWord(call, -0x7c10);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x44) = f[0];
        }
        else
        {
            f[0] = gpWord(call, -0x7c0c);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0x44) = f[0];
        }
        f[0] = bozo::fsub(call.ctx, gpWord(call, -0x7c08), f[20]);
        r[16].ud[0] = sx(call.sp() + 0x48);
        DC_MEMBER(FVector, z, call.ram, r[16].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dc3620)) // sceVu0Normalize
            return;
    L1dc3620:
        r[1].ud[0] = 0x250000;
        titleLightMatrix(call.ram).m00 = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40);
        r[17].ud[0] = sx(call.sp() + 0x44);
        r[1].ud[0] = 0x250000;
        titleLightMatrix(call.ram).m10 = DC_MEMBER(FVector, y, call.ram, r[17].uw[0]);
        r[1].ud[0] = 0x250000;
        titleLightMatrix(call.ram).m20 = DC_MEMBER(FVector, z, call.ram, r[16].uw[0]);
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40) = f[22];
        DC_MEMBER(FVector, y, call.ram, r[17].uw[0]) = gpWord(call, -0x7c04);
        f[0] = bozo::fsub(call.ctx, f[20], gpWord(call, -0x7c08));
        DC_MEMBER(FVector, z, call.ram, r[16].uw[0]) = f[0];
        r[4].ud[0] = sx(call.sp() + 0x40);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x1dc3670)) // sceVu0Normalize
            return;
    L1dc3670:
        r[1].ud[0] = 0x250000;
        titleLightMatrix(call.ram).m01 = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x40);
        r[1].ud[0] = 0x250000;
        titleLightMatrix(call.ram).m11 = DC_MEMBER(FVector, y, call.ram, r[17].uw[0]);
        f[0] = DC_MEMBER(FVector, z, call.ram, r[16].uw[0]);
        r[1].ud[0] = 0x250000;
        titleLightMatrix(call.ram).m21 = f[0];
        r[4].ud[0] = sx(call.sp() + 0x50);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x251bc0;
        if (call.callGuest(8, 0x121840, 0x1dc36a8)) // sceVu0CopyMatrix
            return;
    L1dc36a8:
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x90) = f[22];
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94) = f[21];
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0x98) = f[20];
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0x9c) = 0;
        DC_MEMBER(FVector, x, call.ram, call.sp() + 0xa0) = 0;
        DC_MEMBER(FVector, y, call.ram, call.sp() + 0xa4) = 0;
        f[0] = gpWord(call, -0x7c08);
        DC_MEMBER(FVector, z, call.ram, call.sp() + 0xa8) = f[0];
        DC_MEMBER(FVector, w, call.ram, call.sp() + 0xac) = 0;
        r[4].ud[0] = sx(call.sp() + 0x90);
        r[5].ud[0] = sx(call.sp() + 0xa0);
        if (call.callGuest(8, 0x123590, 0x1dc36dc)) // DistVector
            return;
    L1dc36dc:
        f[12] = f[0];
        if (call.callGuest(8, 0x1110b0, 0x1dc36e8)) // fptosi
            return;
    L1dc36e8:
        r[3].ud[0] = 0x14;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        if (r[3].ud[0] == 0)
        {
            call.ctx->pc = 0x1dc36f8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
        }
        r[3].ud[0] = call.ctx->lo;
        r[1].ud[0] = sd(r[3].ud[0]) < 61 ? 1 : 0;
        if (r[1].ud[0] == 0)
        {
            r[3].ud[0] = 0x3c;
        }
        f[1] = DC_MEMBER(FMatrix, m00, call.ram, call.sp() + 0x50);
        f[0] = bozo::fsub(call.ctx, f[1], bozo::ps2f::fromInt(r[3].uw[0]));
        DC_MEMBER(FMatrix, m00, call.ram, call.sp() + 0x50) = f[0];
        if (call.callGuest(8, 0x1046f8, 0x1dc3730)) // rand
            return;
    L1dc3730:
        r[3].ud[0] = 0x14;
        bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
        r[2].ud[0] = call.ctx->hi;
        f[1] = bozo::ps2f::fromInt(r[2].uw[0] - 0xa);
        f[0] = bozo::fadd(call.ctx, DC_MEMBER(FMatrix, m00, call.ram, call.sp() + 0x50), f[1]);
        DC_MEMBER(FMatrix, m00, call.ram, call.sp() + 0x50) = f[0];
        r[2].ud[0] = 0x250000;
        r[4].ud[0] = 0x251b80;
        r[5].ud[0] = sx(call.sp() + 0x50);
        if (call.callGuest(8, 0x12dc20, 0x1dc3774)) // MGSetPLight
            return;
    L1dc3774:
        r[4].ud[0] = sx(call.sp() + 0xb0);
        r[2].ud[0] = 0x250000;
        r[5].ud[0] = 0x251c00;
        if (call.callGuest(8, 0x121830, 0x1dc3788)) // sceVu0CopyVector
            return;
    L1dc3788:
        r[1].ud[0] = 0x1de0000;
        r[3].ud[0] = sx(opScript(call.ram).act);
        r[2].ud[0] = 7;
        if (r[3].ud[0] != r[2].ud[0])
        {
            r[4].ud[0] = sx(call.sp() + 0x90);
            r[5].ud[0] = sx(call.sp() + 0xa0);
            if (call.callGuest(8, 0x123590, 0x1dc37ac)) // DistVector
                return;
        L1dc37ac:
            f[12] = f[0];
            if (call.callGuest(8, 0x1110b0, 0x1dc37b8)) // fptosi
                return;
        L1dc37b8:
            r[3].ud[0] = 0xa;
            bozo::div(call.ctx->hi, call.ctx->lo, r[2].uw[0], r[3].uw[0]);
            if (r[3].ud[0] == 0)
            {
                call.ctx->pc = 0x1dc37c8; bozo_break(call.ram, call.ctx, call.rt, 0x7);
            }
            r[3].ud[0] = call.ctx->lo;
            r[1].ud[0] = sd(r[3].ud[0]) < 21 ? 1 : 0;
            if (r[1].ud[0] == 0)
            {
                r[3].ud[0] = 0x14;
            }
            r[2].ud[0] = 0x41a00000;
            f[1] = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0), r[2].uw[0]);
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = f[1];
            f[0] = bozo::fsub(call.ctx, f[1], bozo::ps2f::fromInt(r[3].uw[0]));
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = f[0];
        }
        else
        {
            DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0) = bozo::fadd(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0xb0), 0x41c80000u);
            f[1] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4);
            r[2].ud[0] = 0x41200000;
            f[0] = bozo::fadd(call.ctx, f[1], r[2].uw[0]);
            DC_MEMBER(FVector, y, call.ram, call.sp() + 0xb4) = f[0];
        }
        r[4].ud[0] = sx(call.sp() + 0xb0);
        if (call.callGuest(8, 0x12dd00, 0x1dc3850)) // MGSetAmbient
            return;
    L1dc3850:
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
    out:
        call.close(0xc0, saves);
    }
    DC_OVERLAY_RESUMES(title, 0x1dc35b0, 0x1dc3620, 0x1dc3670, 0x1dc36a8, 0x1dc36dc, 0x1dc36e8, 0x1dc3730, 0x1dc3774,
                              0x1dc3788, 0x1dc37ac, 0x1dc37b8, 0x1dc3850);
}
