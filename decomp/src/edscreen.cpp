// The town editor's screen effects: its fade (a colour, 0x1D3D1C0: r, g, b, alpha as floats, drawn over the screen in
// 64x32 tiles) and the opened item box (two CFrameVu1s posed from a position and a rotation, opening over 40 frames).
// Their state left guest RAM for the native world (world.h: edFade..., itemBox...); every routine that reads or
// writes it is here, written register by register and resumable at each of its calls.
#include "dc/decomp/ps2float.h"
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
        constexpr uint32_t kFadeColour = 0x1d3d1c0;            // r, g, b, alpha (+ 0x0C): floats, 0..128
        constexpr uint32_t kOpaque = 0x43000000;               // 128.0f
        constexpr uint32_t kBoxPos = 0x1d19a80, kBoxRot = 0x1d19a90;
        constexpr uint32_t kCopyVector = 0x121830, kSetFramePosition = 0x127ee0, kSetFrameRotation = 0x128dc0;

        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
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
                f[0] = bozo::ps2f::fromInt(r[4].uw[0]);
                f[0] = fdiv(call, f[1], f[0]);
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
                r[2].ud[0] = sx(r[20].uw[0] << 4);
                word(call, call.sp() + 0x70) = r[2].uw[0];
                r[2].ud[0] = sx(r[21].uw[0] << 4);
                word(call, call.sp() + 0x74) = r[2].uw[0];
                r[2].ud[0] = 0x400;
                word(call, call.sp() + 0x78) = 0x400;
                r[2].ud[0] = 0x200;
                word(call, call.sp() + 0x7c) = 0x200;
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
            r[2].ud[0] = sx(r[3].uw[0] - 20);
            f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
            f[2] = gpFloat(-0x7f38);
            f[1] = fmul(f[2], f[0]);
            r[2].ud[0] = 0x41a00000;
            f[0] = 0x41a00000;
            f[0] = fdiv(call, f[1], f[0]);
            f[0] = fsub(f[2], f[0]);
            f[12] = f[0] ^ 0x80000000u;
        }
        else
        {
            r[3].ud[0] = get(w.itemBoxFrames);
            r[2].ud[0] = ((sd(r[3].ud[0]) < 6 ? 1 : 0) ^ 1) & 0xff;
            if (r[2].ud[0] != 0)
            {
                r[2].ud[0] = sx(r[3].uw[0] - 5);
                f[0] = bozo::ps2f::fromInt(r[2].uw[0]);
                f[2] = gpFloat(-0x7f38);
                f[1] = fmul(f[2], f[0]);
                r[2].ud[0] = 0x40a00000;
                f[0] = 0x40a00000;
                f[0] = fdiv(call, f[1], f[0]);
                f[0] = fsub(f[2], f[0]);
            }
            else
            {
                f[0] = r[3].uw[0];
                f[1] = bozo::ps2f::fromInt(f[0]);
                f[0] = gpFloat(-0x7f38);
                f[1] = fmul(f[0], f[1]);
                r[2].ud[0] = 0x40a00000;
                f[0] = 0x40a00000;
                f[0] = fdiv(call, f[1], f[0]);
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
            f[0] = bozo::ps2f::fromInt(r[3].uw[0]);
            f[1] = fmul(f[1], f[0]);
            r[2].ud[0] = 0x41a00000;
            f[0] = 0x41a00000;
            f[0] = fdiv(call, f[1], f[0]);
            word(call, call.sp() + 0x1c) = f[0];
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
}
