// The town editor's screen effects: its fade (a colour, 0x1D3D1C0: r, g, b, alpha as floats, drawn over the screen in
// 64x32 tiles) and the opened item box (two CFrameVu1s posed from a position and a rotation, opening over 40 frames).
// Their state left guest RAM for the native world (world.h: edFade..., itemBox...); every routine that reads or
// writes it is here, written register by register and resumable at each of its calls.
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
        constexpr uint32_t kFadeColour = 0x1d3d1c0;            // r, g, b, alpha (+ 0x0C): floats, 0..128
        constexpr uint32_t kOpaque = 0x43000000;               // 128.0f
        constexpr uint32_t kBoxPos = 0x1d19a80, kBoxRot = 0x1d19a90;
        constexpr uint32_t kCopyVector = 0x121830, kSetFramePosition = 0x127ee0, kSetFrameRotation = 0x128dc0;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        uint32_t &gpWord(const Call &call, int16_t off) { return word(call, call.gpRelative(off)); }
        uint8_t &byte(const Call &call, uint32_t a) { return *Ptr<uint8_t>{call.ram, a}; }
        uint64_t get(int32_t v) { return sx(static_cast<uint32_t>(v)); }
        int32_t as(uint32_t v) { return static_cast<int32_t>(v); }

        uint32_t fdiv(const Call &call, uint32_t a, uint32_t b)
        {
            if (bozo::ps2f::isZero(b))
                call.ctx->fcr31 |= bozo::ps2f::kFlagDivZeroSeen;
            return ps2::bits(ps2::div(ps2::value(a), ps2::value(b)));
        }
        uint32_t fmul(uint32_t a, uint32_t b) { return ps2::bits(ps2::mul(ps2::value(a), ps2::value(b))); }
        uint32_t fadd(uint32_t a, uint32_t b) { return ps2::bits(ps2::add(ps2::value(a), ps2::value(b))); }
        uint32_t fsub(uint32_t a, uint32_t b) { return ps2::bits(ps2::sub(ps2::value(a), ps2::value(b))); }

        // EdFadeIn / EdFadeOut(int frames, float r, float g, float b): the alpha starts at `from` unless a fade runs
        // and frames >= 0; the direction set, not done; the step 128 / frames (0 for frames < 0); the colour set.
        void fadeStart(const Call &call, int32_t dir, uint32_t from)
        {
            auto &r = call.ctx->r;
            auto &f = call.ctx->fu;
            World &w = world();
            r[3].ud[0] = get(w.edFadeDir);
            if (r[3].ud[0] == 0 || sd(r[4].ud[0]) < 0)
            {
                if (from)
                    r[3].ud[0] = from;
                r[1].ud[0] = 0x1d40000;
                word(call, kFadeColour + 0xc) = from;
            }
            r[3].ud[0] = sx(static_cast<uint32_t>(dir));
            w.edFadeDir = dir, w.edFadeDone = 0;
            if (sd(r[4].ud[0]) < 0)
                w.edFadeStep = 0;
            else
            {
                r[3].ud[0] = kOpaque;
                f[1] = kOpaque;
                f[0] = fdiv(call, f[1], bozo::ps2f::fromInt(r[4].uw[0]));
                w.edFadeStep = f[0];
            }
            r[1].ud[0] = 0x1d40000;
            for (uint32_t i = 0; i < 3; ++i)
                word(call, kFadeColour + 4 * i) = f[12 + i];
        }
    }

    // void EdFadeInit(): no fade, the colour cleared.
    DC_ROUTINE(0x1896d0, "EdFadeInit__Fv", leaf, none)
    {
        call.ctx->r[1].ud[0] = 0x1d40000;
        for (uint32_t i = 4; i-- > 0;)
            word(call, kFadeColour + 4 * i) = 0;
        world().edFadeDir = 0, world().edFadeStep = 0, world().edFadeDone = 0;
    }

    // void EdFadeIn(int frames, float r, float g, float b): from opaque (128) down. v1 as the original leaves it.
    DC_ROUTINE(0x189710, "EdFadeIn__Fifff", leaf, none) { fadeStart(call, 1, kOpaque); }
    // void EdFadeOut(int frames, float r, float g, float b): from clear (0) up.
    DC_ROUTINE(0x189790, "EdFadeOut__Fifff", leaf, none) { fadeStart(call, -1, 0); }

    // int EdFadeOutCheck(): the fade has ended.
    DC_ROUTINE(0x189810, "EdFadeOutCheck__Fv", leaf, v0) { call.ret(static_cast<uint32_t>(world().edFadeDone)); }

    // void EdFadeInOut(): a frame of the fade: the colour as bytes (fptosi each: s0..s3); a fade in (dir 1) steps the
    // alpha down to 0 and ends (dir 0), a fade out (-1) steps it up to 128 (dir stays); both mark it done. Then the
    // screen covered: 640x224 in 64x32 tiles (0x12FA70 with the rectangle at sp + 0x70: x, y, 0x400, 0x200 and the
    // colour). s4 x, s5 y.
    DC_ROUTINE(0x189860, "EdFadeInOut__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {21, 0x50}, {20, 0x40}, {19, 0x30},
                                                                    {18, 0x20}, {17, 0x10}, {16, 0}};
        static constexpr uint32_t kByte[] = {0x18989c, 0x1898b0, 0x1898c4, 0x1898d8};
        uint32_t channel = 0;
        auto cond = [&](bool c) { call.leaveCondition(c); return c; };
        switch (call.from)
        {
        case 0x18989c: channel = 0; goto byte;
        case 0x1898b0: channel = 1; goto byte;
        case 0x1898c4: channel = 2; goto byte;
        case 0x1898d8: channel = 3; goto byte;
        case 0x189980: goto column;
        case 0x18998c: goto tile;
        case 0x1899c8: goto drawn;
        default: break;
        }
        call.open(0x80, saves);
        r[20].ud[0] = get(w.edFadeDir);
        if (r[20].ud[0] == 0)
            goto done;
        for (; channel < 4; ++channel)
        {
            r[1].ud[0] = 0x1d40000;
            f[12] = word(call, kFadeColour + 4 * channel);
            if (call.callGuest(8, 0x1110b0, kByte[channel])) // fptosi
                return;
        byte:
            r[16 + channel] = r[2];
        }
        r[1].ud[0] = 0x1d40000;
        f[1] = word(call, kFadeColour + 0xc);
        f[0] = w.edFadeStep;
        if (sd(r[20].ud[0]) > 0)
        {
            f[1] = fsub(f[1], f[0]);
            word(call, kFadeColour + 0xc) = f[1];
            f[0] = 0;
            if (cond(bozo::ps2f::le(f[1], f[0])))
            {
                word(call, kFadeColour + 0xc) = 0;
                w.edFadeDir = 0;
                r[3].ud[0] = 1;
                w.edFadeDone = 1;
            }
        }
        else
        {
            f[1] = fadd(f[1], f[0]);
            word(call, kFadeColour + 0xc) = f[1];
            r[3].ud[0] = kOpaque;
            f[0] = kOpaque;
            if (!cond(bozo::ps2f::lt(f[1], f[0])))
            {
                word(call, kFadeColour + 0xc) = kOpaque;
                r[3].ud[0] = 1;
                w.edFadeDone = 1;
            }
        }
        r[20] = {};
        for (;;)
        {
            r[3].ud[0] = sd(r[20].ud[0]) < 640 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x189980))
                return;
        column:
            r[21] = {};
            for (;;)
            {
                r[3].ud[0] = sd(r[21].ud[0]) < 224 ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x18998c))
                    return;
            tile:
                DC_MEMBER(IntRect, x, call.ram, call.sp() + 0x70) = r[20].uw[0] << 4;
                DC_MEMBER(IntRect, y, call.ram, call.sp() + 0x74) = r[21].uw[0] << 4;
                r[2].ud[0] = 0x400;
                DC_MEMBER(IntRect, w, call.ram, call.sp() + 0x78) = 0x400;
                r[2].ud[0] = 0x200;
                DC_MEMBER(IntRect, h, call.ram, call.sp() + 0x7c) = 0x200;
                r[5].ud[0] = r[16].ud[0] & 0xff, r[6].ud[0] = r[17].ud[0] & 0xff;
                r[7].ud[0] = r[18].ud[0] & 0xff, r[8].ud[0] = r[19].ud[0] & 0xff;
                r[4].ud[0] = sx(call.sp() + 0x70);
                if (call.callGuest(8, 0x12fa70, 0x1899c8))
                    return;
            drawn:
                r[21].ud[0] = sx(r[21].uw[0] + 0x20);
            }
            r[20].ud[0] = sx(r[20].uw[0] + 0x40);
        }
    done:
        call.close(0x80, saves);
    }
    DC_RESUMES(0x189860, 0x18989c, 0x1898b0, 0x1898c4, 0x1898d8, 0x189980, 0x18998c, 0x1899c8);

    // The opened item box: frame (the box) posed at the position and rotation EdSetOpenItemBox copies, its "FUTA"
    // (lid, 0x29A310) swung open over the last 20 of 40 frames; frame2 drawn with the ambient raised while it opens.

    // void EdInitOpenItemBox(CFrameVu1 *box, CFrameVu1 *item): not open, the frames kept.
    DC_ROUTINE(0x173aa0, "EdInitOpenItemBox__FP9CFrameVu1P9CFrameVu1", leaf, none)
    {
        World &w = world();
        w.itemBoxShut = 0, w.itemBoxOpening = 0, w.itemBoxFrames = 0;
        w.itemBoxFrame = as(call.ctx->r[4].uw[0]);
        w.itemBoxItem = as(call.ctx->r[5].uw[0]);
    }

    // void EdSetOpenItemBox(float *pos, float *rot): the box opens (40 frames) at pos, turned rot (both copied).
    // a2 pos, s0 rot.
    DC_ROUTINE(0x173ac0, "EdSetOpenItemBox__FPfPf", calls, none)
    {
        auto &r = call.ctx->r;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x173b08: goto copied;
        case 0x173b1c: goto done;
        default: break;
        }
        call.open(0x20, saves);
        r[6] = r[4], r[16] = r[5];
        r[3].ud[0] = get(w.itemBoxFrame);
        if (r[3].ud[0] == 0)
            goto done;
        r[2].ud[0] = 1;
        w.itemBoxOpening = 1, w.itemBoxShut = 0;
        r[2].ud[0] = 0x28;
        w.itemBoxFrames = 0x28;
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = kBoxPos, r[5] = r[6];
        if (call.callGuest(8, kCopyVector, 0x173b08))
            return;
    copied:
        r[2].ud[0] = 0x1d20000;
        r[4].ud[0] = kBoxRot, r[5] = r[16];
        if (call.callGuest(8, kCopyVector, 0x173b1c))
            return;
    done:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x173ac0, 0x173b08, 0x173b1c);

    // void EdStepOpenItemBox(): a frame of the box: the count down (below 0: over); the box posed, its lid (SearchFrame
    // "FUTA", rotation type 2) turned: opening, -(c - c (n - 20) / 20) about x for the last 20 frames (c the
    // .sdata angle at gp - 0x7F38); shutting (never set), k * -(c (n - 5) / 5 ...) as the original. s0 the lid.
    DC_ROUTINE(0x173b30, "EdStepOpenItemBox__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x10}, {16, 0}};
        auto gpFloat = [&](int16_t o) { return word(call, call.gpRelative(o)); };
        switch (call.from)
        {
        case 0x173b98: goto posed;
        case 0x173bbc: goto turned;
        case 0x173bd0: goto lid;
        case 0x173be4: goto typed;
        case 0x173c48:
        case 0x173ce4: goto done;
        default: break;
        }
        call.open(0x20, saves);
        r[3].ud[0] = get(w.itemBoxOpening);
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = get(w.itemBoxShut);
            if (r[3].ud[0] == 0)
                goto done;
        }
        w.itemBoxFrames -= 1;
        r[3].ud[0] = get(w.itemBoxFrames);
        if (sd(r[3].ud[0]) < 0)
        {
            w.itemBoxOpening = 0, w.itemBoxShut = 0;
            goto done;
        }
        r[4].ud[0] = get(w.itemBoxFrame);
        if (r[4].ud[0] == 0)
            goto done;
        r[2].ud[0] = 0x1d20000;
        r[5].ud[0] = kBoxPos;
        if (call.callGuest(8, kSetFramePosition, 0x173b98))
            return;
    posed:
        r[4].ud[0] = get(w.itemBoxFrame);
        r[1].ud[0] = 0x1d20000;
        f[12] = word(call, kBoxRot), f[13] = word(call, kBoxRot + 4), f[14] = word(call, kBoxRot + 8);
        if (call.callGuest(8, kSetFrameRotation, 0x173bbc))
            return;
    turned:
        r[4].ud[0] = get(w.itemBoxFrame);
        r[2].ud[0] = 0x2a0000;
        r[5].ud[0] = 0x29a310;
        if (call.callGuest(8, 0x128700, 0x173bd0)) // CFrame::SearchFrame
            return;
    lid:
        r[16] = r[2];
        r[4] = r[16];
        r[5].ud[0] = 2;
        if (call.callGuest(8, 0x128e80, 0x173be4)) // CFrame::SetRotType
            return;
    typed:
        r[3].ud[0] = get(w.itemBoxOpening);
        if (r[3].ud[0] != 0)
        {
            r[3].ud[0] = get(w.itemBoxFrames);
            r[1].ud[0] = sd(r[3].ud[0]) < 21 ? 1 : 0;
            if (r[1].ud[0] != 0)
                goto done;
            f[2] = gpFloat(-0x7f38);
            f[1] = fmul(f[2], bozo::ps2f::fromInt(r[3].uw[0] - 20));
            r[2].ud[0] = 0x41a00000;
            f[0] = fdiv(call, f[1], 0x41a00000u);
            f[0] = fsub(f[2], f[0]);
            f[12] = f[0] ^ 0x80000000u;
        }
        else
        {
            r[3].ud[0] = get(w.itemBoxFrames);
            r[2].ud[0] = ((sd(r[3].ud[0]) < 6 ? 1 : 0) ^ 1) & 0xff;
            if (r[2].ud[0] != 0)
            {
                f[2] = gpFloat(-0x7f38);
                f[1] = fmul(f[2], bozo::ps2f::fromInt(r[3].uw[0] - 5));
                r[2].ud[0] = 0x40a00000;
                f[0] = fdiv(call, f[1], 0x40a00000u);
                f[0] = fsub(f[2], f[0]);
            }
            else
            {
                f[0] = gpFloat(-0x7f38);
                f[1] = fmul(f[0], bozo::ps2f::fromInt(r[3].uw[0]));
                r[2].ud[0] = 0x40a00000;
                f[0] = fdiv(call, f[1], 0x40a00000u);
            }
            f[1] = f[0] ^ 0x80000000u;
            f[0] = gpFloat(-0x7d64);
            f[12] = fmul(f[0], f[1]);
        }
        f[13] = 0, f[14] = 0;
        r[4] = r[16];
        if (call.callGuest(8, kSetFrameRotation, w.itemBoxOpening != 0 ? 0x173c48 : 0x173ce4))
            return;
    done:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x173b30, 0x173b98, 0x173bbc, 0x173bd0, 0x173be4, 0x173c48, 0x173ce4);

    // void EdDrawOpenItemBox(): while the box opens: the box posed again, the ambient kept (MGGetAmbient to sp + 0x10,
    // copied to sp + 0x20), its alpha 128 n / 20 for the last 20 frames, set while opening; the item drawn
    // (CFrameVu1 0x12ED80); the ambient put back.
    DC_ROUTINE(0x173d00, "EdDrawOpenItemBox__Fv", calls, none)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        World &w = world();
        switch (call.from)
        {
        case 0x173d3c: goto posed;
        case 0x173d60: goto turned;
        case 0x173d6c: goto ambient;
        case 0x173d7c: goto kept;
        case 0x173dd0: goto lit;
        case 0x173ddc: goto drawn;
        case 0x173de8: goto done;
        default: break;
        }
        call.open(0x30, {{31, 0}});
        r[3].ud[0] = get(w.itemBoxOpening);
        if (r[3].ud[0] == 0)
        {
            r[3].ud[0] = get(w.itemBoxShut);
            if (r[3].ud[0] == 0)
                goto done;
        }
        r[4].ud[0] = get(w.itemBoxFrame);
        if (r[4].ud[0] == 0)
            goto turned;
        r[2].ud[0] = 0x1d20000;
        r[5].ud[0] = kBoxPos;
        if (call.callGuest(8, kSetFramePosition, 0x173d3c))
            return;
    posed:
        r[4].ud[0] = get(w.itemBoxFrame);
        r[1].ud[0] = 0x1d20000;
        f[12] = word(call, kBoxRot), f[13] = word(call, kBoxRot + 4), f[14] = word(call, kBoxRot + 8);
        if (call.callGuest(8, kSetFrameRotation, 0x173d60))
            return;
    turned:
        r[4].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, 0x12dd30, 0x173d6c)) // MGGetAmbient
            return;
    ambient:
        r[4].ud[0] = sx(call.sp() + 0x20);
        r[5].ud[0] = sx(call.sp() + 0x10);
        if (call.callGuest(8, kCopyVector, 0x173d7c))
            return;
    kept:
        r[3].ud[0] = get(w.itemBoxFrames);
        r[1].ud[0] = sd(r[3].ud[0]) < 20 ? 1 : 0;
        if (r[1].ud[0] != 0)
        {
            r[2].ud[0] = kOpaque;
            f[1] = kOpaque;
            f[1] = fmul(f[1], bozo::ps2f::fromInt(r[3].uw[0]));
            r[2].ud[0] = 0x41a00000;
            f[0] = fdiv(call, f[1], 0x41a00000u);
            DC_MEMBER(FVector, w, call.ram, call.sp() + 0x1c) = f[0];
        }
        r[2].ud[0] = get(w.itemBoxOpening);
        if (r[2].ud[0] != 0)
        {
            r[4].ud[0] = sx(call.sp() + 0x10);
            if (call.callGuest(8, 0x12dd00, 0x173dd0)) // MGSetAmbient
                return;
        }
    lit:
        r[4].ud[0] = get(w.itemBoxItem);
        if (call.callGuest(8, 0x12ed80, 0x173ddc)) // CFrameVu1 draw
            return;
    drawn:
        r[4].ud[0] = sx(call.sp() + 0x20);
        if (call.callGuest(8, 0x12dd00, 0x173de8)) // MGSetAmbient
            return;
    done:
        call.close(0x30, {{31, 0}});
    }
    DC_RESUMES(0x173d00, 0x173d3c, 0x173d60, 0x173d6c, 0x173d7c, 0x173dd0, 0x173ddc, 0x173de8);

    // EdSetLightParam(float, int, EDIT_MAP_INFO *, CFrameVu1 *): it calls fptosi, MGSetBGColor, sceVu0CopyVector,
    // sceVu0ScaleVector, sceVu0AddVector, fptoui, MGSetFogParm, MGSetAmbient and others.
    DC_ROUTINE(0x188d50, "EdSetLightParam__FfiP13EDIT_MAP_INFOP9CFrameVu1", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0xa0}, {22, 0x90}, {21, 0x80}, {20, 0x70},
                                                                    {19, 0x60}, {18, 0x50}, {17, 0x40}, {16, 0x30}};
        switch (call.from)
        {
        case 0x188db0: goto L188db0;
        case 0x188dc0: goto L188dc0;
        case 0x188e28: goto L188e28;
        case 0x188e44: goto L188e44;
        case 0x188ed0: goto L188ed0;
        case 0x188ee8: goto L188ee8;
        case 0x188efc: goto L188efc;
        case 0x188f10: goto L188f10;
        case 0x188f24: goto L188f24;
        case 0x188f3c: goto L188f3c;
        case 0x1890f4: goto L1890f4;
        case 0x189100: goto L189100;
        case 0x18910c: goto L18910c;
        case 0x189138: goto L189138;
        case 0x189148: goto L189148;
        case 0x189158: goto L189158;
        case 0x18917c: goto L18917c;
        case 0x189194: goto L189194;
        case 0x1891ac: goto L1891ac;
        case 0x1891c0: goto L1891c0;
        case 0x1891d4: goto L1891d4;
        case 0x1891e8: goto L1891e8;
        case 0x1891f4: goto L1891f4;
        case 0x18920c: goto L18920c;
        case 0x189224: goto L189224;
        case 0x189234: goto L189234;
        case 0x189244: goto L189244;
        case 0x189270: goto L189270;
        case 0x18928c: goto L18928c;
        case 0x1892a4: goto L1892a4;
        case 0x1892c0: goto L1892c0;
        case 0x1892dc: goto L1892dc;
        case 0x1892f4: goto L1892f4;
        case 0x189250: goto L189250;
        case 0x189314: goto L189314;
        case 0x189324: goto L189324;
        case 0x189334: goto L189334;
        case 0x189344: goto L189344;
        case 0x189354: goto L189354;
        case 0x189364: goto L189364;
        case 0x189378: goto L189378;
        case 0x189394: goto L189394;
        case 0x1893bc: goto L1893bc;
        case 0x1893cc: goto L1893cc;
        case 0x1893dc: goto L1893dc;
        case 0x1893f0: goto L1893f0;
        case 0x189404: goto L189404;
        case 0x189418: goto L189418;
        case 0x189484: goto L189484;
        default: break;
        }
        call.open(0x2f0, saves);
        DC_MEMBER(FloatSaves, f28, call.ram, call.sp() + 0x20) = f[28];
        DC_MEMBER(FloatSaves, f27, call.ram, call.sp() + 0x1c) = f[27];
        DC_MEMBER(FloatSaves, f26, call.ram, call.sp() + 0x18) = f[26];
        DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x14) = f[25];
        DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10) = f[24];
        DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc) = f[23];
        DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8) = f[22];
        DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4) = f[21];
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        f[20] = f[12];
        r[16] = r[4];
        r[19] = r[5];
        r[18] = r[6];
        if (call.callGuest(8, 0x1110b0, 0x188db0)) // fptosi
            return;
    L188db0:
        r[20] = r[2];
        f[12] = f[20];
        if (call.callGuest(8, 0x1110b0, 0x188dc0)) // fptosi
            return;
    L188dc0:
        r[21].ud[0] = sx(r[2].uw[0] + 0x1);
        r[2].ud[0] = sx(DC_FIELD(EditMapInfo, timeStop, call.ram, r[19].uw[0]));
        if (r[2].ud[0] != 0)
        {
            r[21] = r[20];
        }
        f[20] = bozo::fsub(call.ctx, bozo::ps2f::fromInt(r[21].uw[0]), f[20]);
        f[0] = 0x3f800000;
        f[21] = bozo::fsub(call.ctx, f[0], f[20]);
        r[2].ud[0] = sd(r[21].ud[0]) < 12 ? 1 : 0;
        if (r[2].ud[0] == 0)
        {
            r[21] = {};
        }
        if (r[16].ud[0] != 0)
        {
            f[15] = 0;
            f[12] = f[15];
            f[13] = f[15];
            f[14] = f[15];
            if (call.callGuest(8, 0x12e090, 0x188e28)) // MGSetBGColor
                return;
        L188e28:
            r[2].ud[0] = sx((((r[20].uw[0] << 2) + r[20].uw[0]) << 2) + r[19].uw[0]);
            r[7].ud[0] = sx(r[2].uw[0] + 0x8b0);
            r[6].ud[0] = sx(call.sp() + 0xb0);
            r[3].ud[0] = 5;
            for (;;)
            {
            L188e44:
                r[2].ud[0] = sx(word(call, r[7].uw[0]));
                r[7].ud[0] = sx(r[7].uw[0] + 0x4);
                r[3].ud[0] = sx(r[3].uw[0] - 0x1);
                word(call, r[6].uw[0]) = r[2].uw[0];
                r[6].ud[0] = sx(r[6].uw[0] + 0x4);
                if (sd(r[3].ud[0]) <= 0)
                    break;
                if (call.checkpoint(32, 0x188e44))
                    return;
            }
            r[2].ud[0] = 0x41200000;
            f[1] = r[2].uw[0];
            DC_MEMBER(EdSetLightParamFrame, fog.farZ, call.ram, call.sp() + 0xb4) = bozo::fmul(call.ctx, DC_MEMBER(EdSetLightParamFrame, fog.farZ, call.ram, call.sp() + 0xb4), f[1]);
            f[0] = bozo::fmul(call.ctx, DC_MEMBER(EdSetLightParamFrame, fog.nearZ, call.ram, call.sp() + 0xb0), f[1]);
            DC_MEMBER(EdSetLightParamFrame, fog.nearZ, call.ram, call.sp() + 0xb0) = f[0];
            r[16].ud[0] = sx(call.sp() + 0xb0);
            r[17] = r[16];
        }
        else
        {
            r[16].ud[0] = sx((r[19].uw[0] + (((r[20].uw[0] << 2) + r[20].uw[0]) << 2)) + 0x8b0);
            r[17].ud[0] = sx((r[19].uw[0] + (((r[21].uw[0] << 2) + r[21].uw[0]) << 2)) + 0x8b0);
            r[2].ud[0] = sx(r[19].uw[0] + (r[20].uw[0] << 4));
            r[4].ud[0] = sx(call.sp() + 0xe0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x730);
            if (call.callGuest(8, 0x121830, 0x188ed0)) // sceVu0CopyVector
                return;
        L188ed0:
            r[2].ud[0] = sx(r[19].uw[0] + (r[21].uw[0] << 4));
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5].ud[0] = sx(r[2].uw[0] + 0x730);
            if (call.callGuest(8, 0x121830, 0x188ee8)) // sceVu0CopyVector
                return;
        L188ee8:
            r[4].ud[0] = sx(call.sp() + 0xe0);
            r[5] = r[4];
            f[12] = f[20];
            if (call.callGuest(8, 0x1217e8, 0x188efc)) // sceVu0ScaleVector
                return;
        L188efc:
            r[4].ud[0] = sx(call.sp() + 0xf0);
            r[5] = r[4];
            f[12] = f[21];
            if (call.callGuest(8, 0x1217e8, 0x188f10)) // sceVu0ScaleVector
                return;
        L188f10:
            r[4].ud[0] = sx(call.sp() + 0xd0);
            r[5].ud[0] = sx(call.sp() + 0xe0);
            r[6].ud[0] = sx(call.sp() + 0xf0);
            if (call.callGuest(8, 0x1217a0, 0x188f24)) // sceVu0AddVector
                return;
        L188f24:
            f[12] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0xd0);
            f[13] = DC_MEMBER(FVector, y, call.ram, call.sp() + 0xd4);
            f[14] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0xd8);
            f[15] = DC_MEMBER(FVector, w, call.ram, call.sp() + 0xdc);
            if (call.callGuest(8, 0x12e090, 0x188f3c)) // MGSetBGColor
                return;
        }
    L188f3c:
        f[0] = DC_FIELD(EditFog, nearZ, call.ram, r[16].uw[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[0], f[20]);
        f[0] = DC_FIELD(EditFog, nearZ, call.ram, r[17].uw[0]);
        f[25] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[21]);
        f[0] = DC_FIELD(EditFog, farZ, call.ram, r[16].uw[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[0], f[20]);
        f[0] = DC_FIELD(EditFog, farZ, call.ram, r[17].uw[0]);
        f[24] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[21]);
        r[2].ud[0] = DC_FIELD(EditFog, rgb[0], call.ram, r[16].uw[0]);
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        f[1] = bozo::fmul(call.ctx, f[0], f[20]);
        r[2].ud[0] = DC_FIELD(EditFog, rgb[0], call.ram, r[17].uw[0]);
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        f[0] = bozo::fmul(call.ctx, f[0], f[21]);
        f[22] = bozo::fadd(call.ctx, f[1], f[0]);
        r[2].ud[0] = DC_FIELD(EditFog, rgb[1], call.ram, r[16].uw[0]);
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        f[1] = bozo::fmul(call.ctx, f[0], f[20]);
        r[2].ud[0] = DC_FIELD(EditFog, rgb[1], call.ram, r[17].uw[0]);
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        f[0] = bozo::fmul(call.ctx, f[0], f[21]);
        f[23] = bozo::fadd(call.ctx, f[1], f[0]);
        r[2].ud[0] = DC_FIELD(EditFog, rgb[2], call.ram, r[16].uw[0]);
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        f[1] = bozo::fmul(call.ctx, f[0], f[20]);
        r[2].ud[0] = DC_FIELD(EditFog, rgb[2], call.ram, r[17].uw[0]);
        if (sd(r[2].ud[0]) >= 0)
        {
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        }
        else
        {
            r[3].ud[0] = sx(r[2].uw[0] >> 1);
            r[2].ud[0] = r[2].ud[0] & 0x1;
            r[3].ud[0] = r[3].ud[0] | r[2].ud[0];
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[0] = bozo::fadd(call.ctx, f[0], f[0]);
        }
        f[0] = bozo::fmul(call.ctx, f[0], f[21]);
        f[26] = bozo::fadd(call.ctx, f[1], f[0]);
        f[12] = f[22];
        if (call.callGuest(8, 0x111140, 0x1890f4)) // fptoui
            return;
    L1890f4:
        f[12] = f[23];
        if (call.callGuest(8, 0x111140, 0x189100)) // fptoui
            return;
    L189100:
        f[12] = f[26];
        if (call.callGuest(8, 0x111140, 0x18910c)) // fptoui
            return;
    L18910c:
        f[0] = DC_FIELD(EditFog, value0C, call.ram, r[16].uw[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[0], f[20]);
        f[0] = DC_FIELD(EditFog, value0C, call.ram, r[17].uw[0]);
        f[28] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[21]);
        f[0] = DC_FIELD(EditFog, value10, call.ram, r[16].uw[0]);
        call.ctx->facc = bozo::fmul(call.ctx, f[0], f[20]);
        f[0] = DC_FIELD(EditFog, value10, call.ram, r[17].uw[0]);
        f[27] = bozo::fmadd(call.ctx, call.ctx->facc, f[0], f[21]);
        f[12] = f[22];
        if (call.callGuest(8, 0x111140, 0x189138)) // fptoui
            return;
    L189138:
        r[17] = r[2];
        f[12] = f[23];
        if (call.callGuest(8, 0x111140, 0x189148)) // fptoui
            return;
    L189148:
        r[16] = r[2];
        f[12] = f[26];
        if (call.callGuest(8, 0x111140, 0x189158)) // fptoui
            return;
    L189158:
        f[12] = f[25];
        f[13] = f[24];
        r[4] = r[17];
        r[5] = r[16];
        r[6] = r[2];
        f[14] = f[28];
        f[15] = f[27];
        if (call.callGuest(8, 0x12e010, 0x18917c)) // MGSetFogParm
            return;
    L18917c:
        r[2].ud[0] = sx(r[20].uw[0] << 4);
        r[16].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5].ud[0] = sx(r[16].uw[0] + 0x70);
        if (call.callGuest(8, 0x121830, 0x189194)) // sceVu0CopyVector
            return;
    L189194:
        r[2].ud[0] = sx(r[21].uw[0] << 4);
        r[17].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[5].ud[0] = sx(r[17].uw[0] + 0x70);
        if (call.callGuest(8, 0x121830, 0x1891ac)) // sceVu0CopyVector
            return;
    L1891ac:
        r[4].ud[0] = sx(call.sp() + 0x110);
        r[5] = r[4];
        f[12] = f[20];
        if (call.callGuest(8, 0x1217e8, 0x1891c0)) // sceVu0ScaleVector
            return;
    L1891c0:
        r[4].ud[0] = sx(call.sp() + 0x120);
        r[5] = r[4];
        f[12] = f[21];
        if (call.callGuest(8, 0x1217e8, 0x1891d4)) // sceVu0ScaleVector
            return;
    L1891d4:
        r[4].ud[0] = sx(call.sp() + 0x100);
        r[5].ud[0] = sx(call.sp() + 0x110);
        r[6].ud[0] = sx(call.sp() + 0x120);
        if (call.callGuest(8, 0x1217a0, 0x1891e8)) // sceVu0AddVector
            return;
    L1891e8:
        r[4].ud[0] = sx(call.sp() + 0x100);
        if (call.callGuest(8, 0x12dd00, 0x1891f4)) // MGSetAmbient
            return;
    L1891f4:
        r[2].ud[0] = sx(r[20].uw[0] << 6);
        r[20].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x230);
        r[5].ud[0] = sx(r[20].uw[0] + 0x430);
        if (call.callGuest(8, 0x121840, 0x18920c)) // sceVu0CopyMatrix
            return;
    L18920c:
        r[2].ud[0] = sx(r[21].uw[0] << 6);
        r[19].ud[0] = sx(r[19].uw[0] + r[2].uw[0]);
        r[4].ud[0] = sx(call.sp() + 0x270);
        r[5].ud[0] = sx(r[19].uw[0] + 0x430);
        if (call.callGuest(8, 0x121840, 0x189224)) // sceVu0CopyMatrix
            return;
    L189224:
        r[4].ud[0] = sx(call.sp() + 0x170);
        r[5].ud[0] = sx(r[20].uw[0] + 0x130);
        if (call.callGuest(8, 0x121680, 0x189234)) // sceVu0TransposeMatrix
            return;
    L189234:
        r[4].ud[0] = sx(call.sp() + 0x1b0);
        r[5].ud[0] = sx(r[19].uw[0] + 0x130);
        if (call.callGuest(8, 0x121680, 0x189244)) // sceVu0TransposeMatrix
            return;
    L189244:
        r[19] = {};
        goto L1892f8;
        for (;;)
        {
        L189250:
            r[21].ud[0] = sx(r[19].uw[0] << 4);
            r[2].ud[0] = sx(r[21].uw[0] + call.sp());
            r[20].ud[0] = sx(r[2].uw[0] + 0x230);
            r[4] = r[20];
            r[5] = r[20];
            f[12] = f[20];
            if (call.callGuest(8, 0x1217e8, 0x189270)) // sceVu0ScaleVector
                return;
        L189270:
            r[2].ud[0] = sx(r[21].uw[0] + call.sp());
            r[22].ud[0] = sx(r[2].uw[0] + 0x270);
            r[4] = r[22];
            r[5] = r[22];
            f[12] = f[21];
            if (call.callGuest(8, 0x1217e8, 0x18928c)) // sceVu0ScaleVector
                return;
        L18928c:
            r[2].ud[0] = sx(r[21].uw[0] + call.sp());
            r[4].ud[0] = sx(r[2].uw[0] + 0x1f0);
            r[5] = r[20];
            r[6] = r[22];
            if (call.callGuest(8, 0x1217a0, 0x1892a4)) // sceVu0AddVector
                return;
        L1892a4:
            r[2].ud[0] = sx(r[21].uw[0] + call.sp());
            r[20].ud[0] = sx(r[2].uw[0] + 0x170);
            r[4] = r[20];
            r[5] = r[20];
            f[12] = f[20];
            if (call.callGuest(8, 0x1217e8, 0x1892c0)) // sceVu0ScaleVector
                return;
        L1892c0:
            r[2].ud[0] = sx(r[21].uw[0] + call.sp());
            r[22].ud[0] = sx(r[2].uw[0] + 0x1b0);
            r[4] = r[22];
            r[5] = r[22];
            f[12] = f[21];
            if (call.callGuest(8, 0x1217e8, 0x1892dc)) // sceVu0ScaleVector
                return;
        L1892dc:
            r[2].ud[0] = sx(r[21].uw[0] + call.sp());
            r[4].ud[0] = sx(r[2].uw[0] + 0x130);
            r[5] = r[20];
            r[6] = r[22];
            if (call.callGuest(8, 0x1217a0, 0x1892f4)) // sceVu0AddVector
                return;
        L1892f4:
            r[19].ud[0] = sx(r[19].uw[0] + 0x1);
        L1892f8:
            r[2].ud[0] = sd(r[19].ud[0]) < 4 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x189250))
                return;
        }
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x189314)) // sceVu0Normalize
            return;
    L189314:
        r[4].ud[0] = sx(call.sp() + 0x140);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x189324)) // sceVu0Normalize
            return;
    L189324:
        r[4].ud[0] = sx(call.sp() + 0x150);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x189334)) // sceVu0Normalize
            return;
    L189334:
        r[4].ud[0] = sx(call.sp() + 0x160);
        r[5] = r[4];
        if (call.callGuest(8, 0x121648, 0x189344)) // sceVu0Normalize
            return;
    L189344:
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[5] = r[4];
        if (call.callGuest(8, 0x121680, 0x189354)) // sceVu0TransposeMatrix
            return;
    L189354:
        r[4].ud[0] = sx(call.sp() + 0x130);
        r[5].ud[0] = sx(call.sp() + 0x1f0);
        if (call.callGuest(8, 0x12dc20, 0x189364)) // MGSetPLight
            return;
    L189364:
        if (r[18].ud[0] != 0)
        {
            r[4] = r[18];
            if (call.callGuest(8, 0x12a220, 0x189378)) // CFrameVu1::GetVisual
                return;
        L189378:
            r[4] = r[2];
            if (r[4].ud[0] != 0)
            {
                r[25].ud[0] = sx(DC_MEMBER(CVisualVu1Vtbl, getMDTDataAddress, call.ram, DC_FIELD(CVisualVu1, vtable, call.ram, r[4].uw[0]) + 0x10));
                if (call.callGuest(8, r[25].uw[0], 0x189394))
                    return;
            L189394:
                if (r[2].ud[0] != 0)
                {
                    r[3].ud[0] = sx(DC_FIELD(MdtHeader, colourCount, call.ram, r[2].uw[0]));
                    if (r[3].ud[0] != 0)
                    {
                        r[3].ud[0] = sx(DC_FIELD(MdtHeader, colourOffset, call.ram, r[2].uw[0]));
                        r[19].ud[0] = sx(r[2].uw[0] + r[3].uw[0]);
                        r[4].ud[0] = sx(call.sp() + 0x2b0);
                        if (call.callGuest(8, 0x12e240, 0x1893bc)) // MGGetBGColor
                            return;
                    L1893bc:
                        r[4].ud[0] = sx(call.sp() + 0x2d0);
                        r[5].ud[0] = sx(r[16].uw[0] + 0x7f0);
                        if (call.callGuest(8, 0x121830, 0x1893cc)) // sceVu0CopyVector
                            return;
                    L1893cc:
                        r[4].ud[0] = sx(call.sp() + 0x2e0);
                        r[5].ud[0] = sx(r[17].uw[0] + 0x7f0);
                        if (call.callGuest(8, 0x121830, 0x1893dc)) // sceVu0CopyVector
                            return;
                    L1893dc:
                        r[4].ud[0] = sx(call.sp() + 0x2d0);
                        r[5] = r[4];
                        f[12] = f[20];
                        if (call.callGuest(8, 0x1217e8, 0x1893f0)) // sceVu0ScaleVector
                            return;
                    L1893f0:
                        r[4].ud[0] = sx(call.sp() + 0x2e0);
                        r[5] = r[4];
                        f[12] = f[21];
                        if (call.callGuest(8, 0x1217e8, 0x189404)) // sceVu0ScaleVector
                            return;
                    L189404:
                        r[4].ud[0] = sx(call.sp() + 0x2c0);
                        r[5].ud[0] = sx(call.sp() + 0x2d0);
                        r[6].ud[0] = sx(call.sp() + 0x2e0);
                        if (call.callGuest(8, 0x1217a0, 0x189418)) // sceVu0AddVector
                            return;
                    L189418:
                        r[3].ud[0] = 0x43000000;
                        f[1] = r[3].uw[0];
                        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2b0) = bozo::fdiv(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2b0), f[1]);
                        r[6].ud[0] = sx(call.sp() + 0x2b4);
                        DC_MEMBER(FVector, y, call.ram, r[6].uw[0]) = bozo::fdiv(call.ctx, DC_MEMBER(FVector, y, call.ram, r[6].uw[0]), f[1]);
                        r[7].ud[0] = sx(call.sp() + 0x2b8);
                        DC_MEMBER(FVector, z, call.ram, r[7].uw[0]) = bozo::fdiv(call.ctx, DC_MEMBER(FVector, z, call.ram, r[7].uw[0]), f[1]);
                        DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2c0) = bozo::fdiv(call.ctx, DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2c0), f[1]);
                        r[8].ud[0] = sx(call.sp() + 0x2c4);
                        DC_MEMBER(FVector, y, call.ram, r[8].uw[0]) = bozo::fdiv(call.ctx, DC_MEMBER(FVector, y, call.ram, r[8].uw[0]), f[1]);
                        r[9].ud[0] = sx(call.sp() + 0x2c8);
                        f[0] = bozo::fdiv(call.ctx, DC_MEMBER(FVector, z, call.ram, r[9].uw[0]), f[1]);
                        DC_MEMBER(FVector, z, call.ram, r[9].uw[0]) = f[0];
                        r[5] = {};
                        goto L189504;
                        for (;;)
                        {
                        L189484:
                            r[3].ud[0] = r[5].ud[0] & 0x3;
                            if (sd(r[5].ud[0]) < 0)
                            {
                                if (r[3].ud[0] != 0)
                                {
                                    r[3].ud[0] = sx(r[3].uw[0] - 0x4);
                                }
                            }
                            r[1].ud[0] = sd(r[3].ud[0]) < 2 ? 1 : 0;
                            if (r[1].ud[0] != 0)
                            {
                                r[4].ud[0] = sx(r[19].uw[0] + (r[5].uw[0] << 4));
                                DC_MEMBER(FVector, x, call.ram, r[4].uw[0]) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2b0);
                                DC_MEMBER(FVector, y, call.ram, r[4].uw[0] + 0x4) = DC_MEMBER(FVector, y, call.ram, r[6].uw[0]);
                                f[0] = DC_MEMBER(FVector, z, call.ram, r[7].uw[0]);
                                DC_MEMBER(FVector, z, call.ram, r[4].uw[0] + 0x8) = f[0];
                                r[3].ud[0] = 0x3f800000;
                                DC_MEMBER(FVector, w, call.ram, r[4].uw[0] + 0xc) = r[3].uw[0];
                            }
                            else
                            {
                                r[4].ud[0] = sx(r[19].uw[0] + (r[5].uw[0] << 4));
                                DC_MEMBER(FVector, x, call.ram, r[4].uw[0]) = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x2c0);
                                DC_MEMBER(FVector, y, call.ram, r[4].uw[0] + 0x4) = DC_MEMBER(FVector, y, call.ram, r[8].uw[0]);
                                f[0] = DC_MEMBER(FVector, z, call.ram, r[9].uw[0]);
                                DC_MEMBER(FVector, z, call.ram, r[4].uw[0] + 0x8) = f[0];
                                r[3].ud[0] = 0x3f800000;
                                DC_MEMBER(FVector, w, call.ram, r[4].uw[0] + 0xc) = r[3].uw[0];
                            }
                            r[5].ud[0] = sx(r[5].uw[0] + 0x1);
                        L189504:
                            r[3].ud[0] = sd(r[5].ud[0]) < 32 ? 1 : 0;
                            if (r[3].ud[0] == 0)
                                break;
                            if (call.checkpoint(32, 0x189484))
                                return;
                        }
                        r[3].ud[0] = 1;
                        DC_FIELD(CFrameVu1, frame.attr.visualDirty, call.ram, r[18].uw[0]) = static_cast<uint8_t>(r[3].uw[0]);
                    }
                }
            }
        }
        f[28] = DC_MEMBER(FloatSaves, f28, call.ram, call.sp() + 0x20);
        f[27] = DC_MEMBER(FloatSaves, f27, call.ram, call.sp() + 0x1c);
        f[26] = DC_MEMBER(FloatSaves, f26, call.ram, call.sp() + 0x18);
        f[25] = DC_MEMBER(FloatSaves, f25, call.ram, call.sp() + 0x14);
        f[24] = DC_MEMBER(FloatSaves, f24, call.ram, call.sp() + 0x10);
        f[23] = DC_MEMBER(FloatSaves, f23, call.ram, call.sp() + 0xc);
        f[22] = DC_MEMBER(FloatSaves, f22, call.ram, call.sp() + 0x8);
        f[21] = DC_MEMBER(FloatSaves, f21, call.ram, call.sp() + 0x4);
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0x2f0, saves);
    }
    DC_RESUMES(0x188d50, 0x188db0, 0x188dc0, 0x188e28, 0x188e44, 0x188ed0, 0x188ee8, 0x188efc, 0x188f10, 0x188f24,
               0x188f3c, 0x1890f4, 0x189100, 0x18910c, 0x189138, 0x189148, 0x189158, 0x18917c, 0x189194, 0x1891ac,
               0x1891c0, 0x1891d4, 0x1891e8, 0x1891f4, 0x18920c, 0x189224, 0x189234, 0x189244, 0x189270, 0x18928c,
               0x1892a4, 0x1892c0, 0x1892dc, 0x1892f4, 0x189250, 0x189314, 0x189324, 0x189334, 0x189344, 0x189354,
               0x189364, 0x189378, 0x189394, 0x1893bc, 0x1893cc, 0x1893dc, 0x1893f0, 0x189404, 0x189418, 0x189484);

    // EdInitToEPInfo(INIT_PARTSINFO *, EPARTS_INFO_HEADER *): it calls strcpy, strlen.
    DC_ROUTINE(0x189570, "EdInitToEPInfo__FP14INIT_PARTSINFOP18EPARTS_INFO_HEADER", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x50}, {20, 0x40}, {19, 0x30}, {18, 0x20},
                                                                    {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x1895c4: goto L1895c4;
        case 0x189604: goto L189604;
        case 0x189668: goto L189668;
        case 0x189674: goto L189674;
        case 0x189640: goto L189640;
        default: break;
        }
        call.open(0x60, saves);
        r[19] = r[4];
        r[18] = r[5];
        DC_FIELD(EditPartsInfoHeader, headerSize, call.ram, r[5].uw[0]) = 0x78;
        DC_FIELD(EditPartsInfoHeader, width, call.ram, r[5].uw[0]) = DC_FIELD(InitPartsInfo, width, call.ram, r[4].uw[0]);
        DC_FIELD(EditPartsInfoHeader, depth, call.ram, r[5].uw[0]) = DC_FIELD(InitPartsInfo, depth, call.ram, r[4].uw[0]);
        r[2].ud[0] = sx(DC_FIELD(InitPartsInfo, word48, call.ram, r[4].uw[0]));
        DC_FIELD(EditPartsInfoHeader, word10, call.ram, r[5].uw[0]) = r[2].uw[0];
        DC_FIELD(EditPartsInfoHeader, cellMap, call.ram, r[5].uw[0]) = 0;
        r[4] = {};
        goto L1895e0;
        for (;;)
        {
        L1895c4:
            r[5].ud[0] = sx(r[4].uw[0] << 2);
            r[3].ud[0] = sx(word(call, (r[5].uw[0] + r[19].uw[0]) + 0x4c));
            r[2].ud[0] = sx(r[5].uw[0] + r[18].uw[0]);
            word(call, r[2].uw[0] + 0x40) = r[3].uw[0];
            word(call, r[2].uw[0] + 0x58) = 0;
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L1895e0:
            r[2].ud[0] = sd(r[4].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1895c4))
                return;
        }
        r[2].ud[0] = sx(DC_FIELD(EditPartsInfoHeader, headerSize, call.ram, r[18].uw[0]));
        r[16].ud[0] = sx(r[18].uw[0] + r[2].uw[0]);
        DC_FIELD(EditPartsInfoHeader, cellMap, call.ram, r[18].uw[0]) = r[16].uw[0];
        r[4] = {};
        goto L18961c;
        for (;;)
        {
        L189604:
            r[2].ud[0] = byte(call, ((r[4].uw[0] << 1) + r[19].uw[0]) + 0x8);
            byte(call, r[16].uw[0]) = static_cast<uint8_t>(r[2].uw[0]);
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
            r[4].ud[0] = sx(r[4].uw[0] + 0x1);
        L18961c:
            r[3].ud[0] = sx(DC_FIELD(EditPartsInfoHeader, width, call.ram, r[18].uw[0]));
            r[2].ud[0] = sx(DC_FIELD(EditPartsInfoHeader, depth, call.ram, r[18].uw[0]));
            r[2].ud[0] = bozo::mult(call.ctx->hi, call.ctx->lo, r[3].uw[0], r[2].uw[0]);
            r[2].ud[0] = sd(r[4].ud[0]) < sd(r[2].ud[0]) ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x189604))
                return;
        }
        r[17] = {};
        goto L189688;
        for (;;)
        {
        L189640:
            word(call, ((r[17].uw[0] << 2) + r[18].uw[0]) + 0x58) = r[16].uw[0];
            r[2].ud[0] = sx(r[19].uw[0] + (r[17].uw[0] << 5));
            r[20].ud[0] = sx(r[2].uw[0] + 0x64);
            r[4] = r[16];
            r[5] = r[20];
            if (call.callGuest(8, 0x105568, 0x189668)) // strcpy
                return;
        L189668:
            r[4] = r[20];
            if (call.callGuest(8, 0x105680, 0x189674)) // strlen
                return;
        L189674:
            r[16].ud[0] = sx(r[16].uw[0] + r[2].uw[0]);
            byte(call, r[16].uw[0]) = static_cast<uint8_t>(0);
            byte(call, r[16].uw[0] + 0x1) = static_cast<uint8_t>(0);
            r[16].ud[0] = sx(r[16].uw[0] + 0x2);
            r[17].ud[0] = sx(r[17].uw[0] + 0x1);
        L189688:
            r[2].ud[0] = sd(r[17].ud[0]) < 6 ? 1 : 0;
            if (r[2].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x189640))
                return;
        }
        DC_FIELD(EditPartsInfoHeader, totalSize, call.ram, r[18].uw[0]) = r[16].uw[0] - r[18].uw[0];
        r[2].ud[0] = sx(DC_FIELD(EditPartsInfoHeader, totalSize, call.ram, r[18].uw[0]));
        call.close(0x60, saves);
    }
    DC_RESUMES(0x189570, 0x1895c4, 0x189604, 0x189668, 0x189674, 0x189640);

    // EdGetFadeColor(float *): a leaf (no calls).
    DC_ROUTINE(0x189820, "EdGetFadeColor__FPf", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        r[1].ud[0] = 0x1d40000;
        DC_FIELD(FVector, x, call.ram, r[4].uw[0]) = fadeColour(call.ram).red;
        r[1].ud[0] = 0x1d40000;
        DC_FIELD(FVector, y, call.ram, r[4].uw[0]) = fadeColour(call.ram).green;
        r[1].ud[0] = 0x1d40000;
        DC_FIELD(FVector, z, call.ram, r[4].uw[0]) = fadeColour(call.ram).blue;
        r[1].ud[0] = 0x1d40000;
        f[0] = fadeColour(call.ram).alpha;
        DC_FIELD(FVector, w, call.ram, r[4].uw[0]) = f[0];
        return;
    }

    // GetMaxHeightCursor(float *): it calls fptosi.
    DC_ROUTINE(0x189a10, "GetMaxHeightCursor__FPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x30}, {18, 0x20}, {17, 0x10}, {16, 0}};
        switch (call.from)
        {
        case 0x189a38: goto L189a38;
        case 0x189b44: goto L189b44;
        case 0x189aac: goto L189aac;
        default: break;
        }
        call.open(0x40, saves);
        r[17] = r[4];
        r[2] = {};
        r[16] = {};
        goto L189a80;
        for (;;)
        {
        L189a38:
            r[6].ud[0] = sx(r[16].uw[0] << 5);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x82d0;
            r[3].ud[0] = sx((world().editMapList + r[6].uw[0]) + r[1].uw[0]);
            f[1] = DC_MEMBER(EditAreaRect, min.x, call.ram, r[3].uw[0] + 0x10);
            f[0] = DC_MEMBER(EditAreaRect, max.x, call.ram, r[3].uw[0]);
            {
                const bool c = bozo::ps2f::eq(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L189a8c;
            }
            f[0] = DC_MEMBER(EditAreaRect, max.z, call.ram, r[3].uw[0] + 0x8);
            {
                const bool c = bozo::ps2f::eq(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L189a8c;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L189a80:
            r[3].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x189a38))
                return;
        }
    L189a8c:
        if (r[16].ud[0] == 0)
        {
            f[0] = 0;
        }
        else
        {
            r[18] = {};
            goto L189b48;
            for (;;)
            {
            L189aac:
                r[6].ud[0] = sx(r[18].uw[0] << 5);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0x82d0;
                r[3].ud[0] = sx((world().editMapList + r[6].uw[0]) + r[1].uw[0]);
                f[1] = DC_FIELD(FVector, x, call.ram, r[17].uw[0]);
                f[0] = DC_MEMBER(EditAreaRect, max.x, call.ram, r[3].uw[0]);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L189b44;
                }
                f[2] = DC_FIELD(FVector, z, call.ram, r[17].uw[0]);
                f[0] = DC_MEMBER(EditAreaRect, max.z, call.ram, r[3].uw[0] + 0x8);
                {
                    const bool c = bozo::ps2f::le(f[2], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L189b44;
                }
                f[0] = DC_MEMBER(EditAreaRect, min.x, call.ram, r[3].uw[0] + 0x10);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L189b44;
                }
                f[0] = DC_MEMBER(EditAreaRect, min.z, call.ram, r[3].uw[0] + 0x18);
                {
                    const bool c = bozo::ps2f::lt(f[2], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L189b44;
                }
                f[12] = DC_MEMBER(EditAreaRect, min.y, call.ram, r[3].uw[0] + 0x14);
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                {
                    const bool c = bozo::ps2f::lt(f[0], f[12]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L189b44;
                }
                if (call.callGuest(8, 0x1110b0, 0x189b44)) // fptosi
                    return;
            L189b44:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L189b48:
                r[3].ud[0] = sd(r[18].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[3].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x189aac))
                    return;
            }
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
        }
        call.close(0x40, saves);
    }
    DC_RESUMES(0x189a10, 0x189a38, 0x189b44, 0x189aac);

    // LimitEditCursorPos(float *, float *): it calls sceVu0CopyVector, sceVu0AddVector, GetMaxHeightCursor, VectorMin,
    // VectorMax, sceVu0SubVector, DistVector.
    DC_ROUTINE(0x189b80, "LimitEditCursorPos__FPfPf", calls, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30},
                                                                    {17, 0x20}, {16, 0x10}};
        switch (call.from)
        {
        case 0x189bb8: goto L189bb8;
        case 0x189bcc: goto L189bcc;
        case 0x189bd8: goto L189bd8;
        case 0x189cc8: goto L189cc8;
        case 0x189c4c: goto L189c4c;
        case 0x189d80: goto L189d80;
        case 0x189d94: goto L189d94;
        case 0x189da8: goto L189da8;
        case 0x189db8: goto L189db8;
        case 0x189cfc: goto L189cfc;
        case 0x189e2c: goto L189e2c;
        case 0x189e40: goto L189e40;
        case 0x189e4c: goto L189e4c;
        case 0x189f6c: goto L189f6c;
        case 0x18a0bc: goto L18a0bc;
        case 0x18a0d0: goto L18a0d0;
        case 0x18a0dc: goto L18a0dc;
        default: break;
        }
        call.open(0xa0, saves);
        DC_MEMBER(FloatSaves, f20, call.ram, call.sp()) = f[20];
        r[19] = r[4];
        r[16] = r[5];
        r[4].ud[0] = sx(call.sp() + 0x70);
        r[5] = r[19];
        if (call.callGuest(8, 0x121830, 0x189bb8)) // sceVu0CopyVector
            return;
    L189bb8:
        r[4] = r[19];
        r[5] = r[19];
        r[6] = r[16];
        if (call.callGuest(8, 0x1217a0, 0x189bcc)) // sceVu0AddVector
            return;
    L189bcc:
        r[16] = {};
        goto L189c20;
        for (;;)
        {
        L189bd8:
            r[4].ud[0] = sx(r[16].uw[0] << 5);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x82d0;
            r[3].ud[0] = sx((world().editMapList + r[4].uw[0]) + r[1].uw[0]);
            f[1] = DC_MEMBER(EditAreaRect, min.x, call.ram, r[3].uw[0] + 0x10);
            f[0] = DC_MEMBER(EditAreaRect, max.x, call.ram, r[3].uw[0]);
            {
                const bool c = bozo::ps2f::eq(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L189c2c;
            }
            f[0] = DC_MEMBER(EditAreaRect, max.z, call.ram, r[3].uw[0] + 0x8);
            {
                const bool c = bozo::ps2f::eq(f[0], f[1]);
                call.leaveCondition(c);
                if (c)
                    goto L189c2c;
            }
            r[16].ud[0] = sx(r[16].uw[0] + 0x1);
        L189c20:
            r[3].ud[0] = sd(r[16].ud[0]) < 8 ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x189bd8))
                return;
        }
    L189c2c:
        if (r[16].ud[0] == 0)
        {
            DC_FIELD(FVector, y, call.ram, r[19].uw[0]) = 0;
        }
        else
        {
            r[4] = {};
            goto L189cd8;
            for (;;)
            {
            L189c4c:
                r[3].ud[0] = sx(r[4].uw[0] << 5);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0x82d0;
                r[2].ud[0] = sx((world().editMapList + r[3].uw[0]) + r[1].uw[0]);
                f[1] = DC_FIELD(FVector, x, call.ram, r[19].uw[0]);
                f[0] = DC_MEMBER(EditAreaRect, max.x, call.ram, r[2].uw[0]);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L189cd4;
                }
                f[2] = DC_FIELD(FVector, z, call.ram, r[19].uw[0]);
                f[0] = DC_MEMBER(EditAreaRect, max.z, call.ram, r[2].uw[0] + 0x8);
                {
                    const bool c = bozo::ps2f::le(f[2], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L189cd4;
                }
                f[0] = DC_MEMBER(EditAreaRect, min.x, call.ram, r[2].uw[0] + 0x10);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L189cd4;
                }
                f[0] = DC_MEMBER(EditAreaRect, min.z, call.ram, r[2].uw[0] + 0x18);
                {
                    const bool c = bozo::ps2f::lt(f[2], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L189cd4;
                }
                r[4] = r[19];
                if (call.callGuest(8, 0x189a10, 0x189cc8)) // GetMaxHeightCursor
                    return;
            L189cc8:
                DC_FIELD(FVector, y, call.ram, r[19].uw[0]) = f[0];
                goto L18a0e0;
            L189cd4:
                r[4].ud[0] = sx(r[4].uw[0] + 0x1);
            L189cd8:
                r[2].ud[0] = sd(r[4].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x189c4c))
                    return;
            }
            r[2].ud[0] = 0xffffffffbf800000ull;
            f[20] = r[2].uw[0];
            r[17].ud[0] = sx(0xffffffff);
            r[18] = {};
            goto L189dec;
            for (;;)
            {
            L189cfc:
                r[3].ud[0] = sx(r[18].uw[0] << 5);
                r[2].ud[0] = sx(world().editMapList + r[3].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0x82d0;
                r[20].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                f[1] = DC_MEMBER(FVector, x, call.ram, call.sp() + 0x70);
                f[0] = DC_MEMBER(EditAreaRect, max.x, call.ram, r[20].uw[0]);
                {
                    const bool c = bozo::ps2f::le(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L189de8;
                }
                f[2] = DC_MEMBER(FVector, z, call.ram, call.sp() + 0x78);
                f[0] = DC_MEMBER(EditAreaRect, max.z, call.ram, r[20].uw[0] + 0x8);
                {
                    const bool c = bozo::ps2f::le(f[2], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L189de8;
                }
                f[0] = DC_MEMBER(EditAreaRect, min.x, call.ram, r[20].uw[0] + 0x10);
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L189de8;
                }
                f[0] = DC_MEMBER(EditAreaRect, min.z, call.ram, r[20].uw[0] + 0x18);
                {
                    const bool c = bozo::ps2f::lt(f[2], f[0]);
                    call.leaveCondition(c);
                    if (c)
                        goto L189de8;
                }
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5] = r[19];
                r[6] = r[20];
                if (call.callGuest(8, 0x123020, 0x189d80)) // VectorMin
                    return;
            L189d80:
                r[4].ud[0] = sx(call.sp() + 0x80);
                r[5] = r[4];
                r[6].ud[0] = sx(r[20].uw[0] + 0x10);
                if (call.callGuest(8, 0x122fb0, 0x189d94)) // VectorMax
                    return;
            L189d94:
                r[4].ud[0] = sx(call.sp() + 0x90);
                r[5].ud[0] = sx(call.sp() + 0x80);
                r[6] = r[19];
                if (call.callGuest(8, 0x1217b8, 0x189da8)) // sceVu0SubVector
                    return;
            L189da8:
                DC_MEMBER(FVector, y, call.ram, call.sp() + 0x94) = 0;
                r[4].ud[0] = sx(call.sp() + 0x90);
                if (call.callGuest(8, 0x123560, 0x189db8)) // DistVector
                    return;
            L189db8:
                if (sd(r[17].ud[0]) < 0)
                {
                    r[17] = r[18];
                    f[20] = f[0];
                }
                else
                {
                    {
                        const bool c = bozo::ps2f::lt(f[0], f[20]);
                        call.leaveCondition(c);
                        if (!c)
                            goto L189de8;
                    }
                    r[17] = r[18];
                    f[20] = f[0];
                }
            L189de8:
                r[18].ud[0] = sx(r[18].uw[0] + 0x1);
            L189dec:
                r[2].ud[0] = sd(r[18].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x189cfc))
                    return;
            }
            if (sd(r[17].ud[0]) >= 0)
            {
                r[3].ud[0] = sx(r[17].uw[0] << 5);
                r[2].ud[0] = sx(world().editMapList + r[3].uw[0]);
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0x82d0;
                r[16].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                r[4] = r[19];
                r[5] = r[19];
                r[6] = r[16];
                if (call.callGuest(8, 0x123020, 0x189e2c)) // VectorMin
                    return;
            L189e2c:
                r[4] = r[19];
                r[5] = r[19];
                r[6].ud[0] = sx(r[16].uw[0] + 0x10);
                if (call.callGuest(8, 0x122fb0, 0x189e40)) // VectorMax
                    return;
            L189e40:
                r[4] = r[19];
                if (call.callGuest(8, 0x189a10, 0x189e4c)) // GetMaxHeightCursor
                    return;
            L189e4c:
                DC_FIELD(FVector, y, call.ram, r[19].uw[0]) = f[0];
                goto L18a0e0;
            }
            r[17] = {};
            r[4].ud[0] = sx(world().editMapList);
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x82d0;
            r[18].ud[0] = sx(r[4].uw[0] + r[1].uw[0]);
            f[5] = DC_FIELD(FVector, x, call.ram, r[19].uw[0]);
            f[1] = bozo::fsub(call.ctx, f[5], DC_MEMBER(EditMapInfo, areaRects[0].max.x, call.ram, r[18].uw[0]));
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[1], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L189e9c;
            }
            f[1] = f[1] ^ 0x80000000;
        L189e9c:
            f[2] = bozo::fsub(call.ctx, f[5], DC_MEMBER(EditMapInfo, areaRects[0].min.x, call.ram, r[18].uw[0] + 0x10));
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[2], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L189ec8;
            }
            f[2] = f[2] ^ 0x80000000;
        L189ec8:
            f[6] = DC_FIELD(FVector, z, call.ram, r[19].uw[0]);
            f[4] = bozo::fsub(call.ctx, f[6], DC_MEMBER(EditMapInfo, areaRects[0].max.z, call.ram, r[18].uw[0] + 0x8));
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[4], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L189ef8;
            }
            f[4] = f[4] ^ 0x80000000;
        L189ef8:
            f[3] = bozo::fsub(call.ctx, f[6], DC_MEMBER(EditMapInfo, areaRects[0].min.z, call.ram, r[18].uw[0] + 0x18));
            f[0] = 0;
            {
                const bool c = bozo::ps2f::lt(f[3], f[0]);
                call.leaveCondition(c);
                if (!c)
                    goto L189f24;
            }
            f[3] = f[3] ^ 0x80000000;
        L189f24:
            {
                const bool c = bozo::ps2f::lt(f[4], f[3]);
                call.leaveCondition(c);
                if (!c)
                    goto L189f3c;
            }
            goto L189f40;
        L189f3c:
            f[4] = f[3];
        L189f40:
            {
                const bool c = bozo::ps2f::lt(f[1], f[2]);
                call.leaveCondition(c);
                if (!c)
                    goto L189f58;
            }
            goto L189f5c;
        L189f58:
            f[1] = f[2];
        L189f5c:
            f[20] = bozo::fadd(call.ctx, f[1], f[4]);
            r[3].ud[0] = 1;
            goto L18a088;
            for (;;)
            {
            L189f6c:
                r[2].ud[0] = sx(r[4].uw[0] + (r[3].uw[0] << 5));
                r[1].ud[0] = 0x10000;
                r[1].ud[0] = r[1].ud[0] | 0x82d0;
                r[18].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
                f[1] = bozo::fsub(call.ctx, f[5], DC_MEMBER(EditAreaRect, max.x, call.ram, r[18].uw[0]));
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[1], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L189fac;
                }
                f[1] = f[1] ^ 0x80000000;
            L189fac:
                f[2] = bozo::fsub(call.ctx, f[5], DC_MEMBER(EditAreaRect, min.x, call.ram, r[18].uw[0] + 0x10));
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[2], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L189fd8;
                }
                f[2] = f[2] ^ 0x80000000;
            L189fd8:
                f[4] = bozo::fsub(call.ctx, f[6], DC_MEMBER(EditAreaRect, max.z, call.ram, r[18].uw[0] + 0x8));
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[4], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L18a004;
                }
                f[4] = f[4] ^ 0x80000000;
            L18a004:
                f[3] = bozo::fsub(call.ctx, f[6], DC_MEMBER(EditAreaRect, min.z, call.ram, r[18].uw[0] + 0x18));
                f[0] = 0;
                {
                    const bool c = bozo::ps2f::lt(f[3], f[0]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L18a030;
                }
                f[3] = f[3] ^ 0x80000000;
            L18a030:
                {
                    const bool c = bozo::ps2f::lt(f[4], f[3]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L18a048;
                }
                goto L18a04c;
            L18a048:
                f[4] = f[3];
            L18a04c:
                {
                    const bool c = bozo::ps2f::lt(f[1], f[2]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L18a064;
                }
                goto L18a068;
            L18a064:
                f[1] = f[2];
            L18a068:
                f[0] = bozo::fadd(call.ctx, f[1], f[4]);
                {
                    const bool c = bozo::ps2f::lt(f[0], f[20]);
                    call.leaveCondition(c);
                    if (!c)
                        goto L18a084;
                }
                f[20] = f[0];
                r[17] = r[3];
            L18a084:
                r[3].ud[0] = sx(r[3].uw[0] + 0x1);
            L18a088:
                r[2].ud[0] = sd(r[3].ud[0]) < sd(r[16].ud[0]) ? 1 : 0;
                if (r[2].ud[0] == 0)
                    break;
                if (call.checkpoint(32, 0x189f6c))
                    return;
            }
            r[2].ud[0] = sx(r[4].uw[0] + (r[17].uw[0] << 5));
            r[1].ud[0] = 0x10000;
            r[1].ud[0] = r[1].ud[0] | 0x82d0;
            r[18].ud[0] = sx(r[2].uw[0] + r[1].uw[0]);
            r[4] = r[19];
            r[5] = r[19];
            r[6] = r[18];
            if (call.callGuest(8, 0x123020, 0x18a0bc)) // VectorMin
                return;
        L18a0bc:
            r[4] = r[19];
            r[5] = r[19];
            r[6].ud[0] = sx(r[18].uw[0] + 0x10);
            if (call.callGuest(8, 0x122fb0, 0x18a0d0)) // VectorMax
                return;
        L18a0d0:
            r[4] = r[19];
            if (call.callGuest(8, 0x189a10, 0x18a0dc)) // GetMaxHeightCursor
                return;
        L18a0dc:
            DC_FIELD(FVector, y, call.ram, r[19].uw[0]) = f[0];
        }
    L18a0e0:
        f[20] = DC_MEMBER(FloatSaves, f20, call.ram, call.sp());
        call.close(0xa0, saves);
    }
    DC_RESUMES(0x189b80, 0x189bb8, 0x189bcc, 0x189bd8, 0x189cc8, 0x189c4c, 0x189d80, 0x189d94, 0x189da8, 0x189db8,
               0x189cfc, 0x189e2c, 0x189e40, 0x189e4c, 0x189f6c, 0x18a0bc, 0x18a0d0, 0x18a0dc);

    // EdItemGetMes(int, int, int, int): it calls ItemGetMes.
    DC_ROUTINE(0x173a70, "EdItemGetMes__Fiiii", calls, v0)
    {
        auto &r = call.ctx->r;
        static constexpr std::initializer_list<Call::Save> saves = {{31, 0}};
        switch (call.from)
        {
        case 0x173a8c: goto L173a8c;
        default: break;
        }
        call.open(0x10, saves);
        r[5] = r[6];
        r[6] = r[7];
        r[7].ud[0] = 1;
        if (call.callGuest(8, 0x160290, 0x173a8c)) // ItemGetMes
            return;
    L173a8c:
        call.close(0x10, saves);
    }
    DC_RESUMES(0x173a70, 0x173a8c);
}
