// The town editor's screen effects: its fade (a colour, 0x1D3D1C0: r, g, b, alpha as floats, drawn over the screen in
// 64x32 tiles) and the opened item box (two CFrameVu1s posed from a position and a rotation, opening over 40 frames).
// Their state left guest RAM for the native world (world.h: edFade..., itemBox...); every routine that reads or
// writes it is here, written register by register and resumable at each of its calls.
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
                fadeColour(call.ram).alpha = from;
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
    DC_FUNCTION(0x1896d0, "EdFadeInit__Fv", void, EdFadeInit, ())
    {
        World &w = world();
        uint32_t n = 4;
        for (;;)
        {
            uint32_t n2 = n;
            n--;
            if (!n2)
            {
                w.edFadeDir = 0;
                w.edFadeStep = 0;
                w.edFadeDone = 0;
                return;
            }
            *Pointer<uint32_t>(4 * n + kFadeColour) = 0;
        }
    }

    // void EdFadeIn(int frames, float r, float g, float b): from opaque (128) down. v1 as the original leaves it.
    DC_ROUTINE(0x189710, "EdFadeIn__Fifff", leaf, none) { fadeStart(call, 1, kOpaque); }
    // void EdFadeOut(int frames, float r, float g, float b): from clear (0) up.
    DC_ROUTINE(0x189790, "EdFadeOut__Fifff", leaf, none) { fadeStart(call, -1, 0); }

    // int EdFadeOutCheck(): the fade has ended.
    DC_FUNCTION(0x189810, "EdFadeOutCheck__Fv", int, EdFadeOutCheck, ())
    {
        return world().edFadeDone;
    }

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
        f[1] = fadeColour(call.ram).alpha;
        f[0] = w.edFadeStep;
        if (sd(r[20].ud[0]) > 0)
        {
            f[1] = fsub(f[1], f[0]);
            fadeColour(call.ram).alpha = f[1];
            f[0] = 0;
            if (cond(bozo::ps2f::le(f[1], f[0])))
            {
                fadeColour(call.ram).alpha = 0;
                w.edFadeDir = 0;
                r[3].ud[0] = 1;
                w.edFadeDone = 1;
            }
        }
        else
        {
            f[1] = fadd(f[1], f[0]);
            fadeColour(call.ram).alpha = f[1];
            r[3].ud[0] = kOpaque;
            f[0] = kOpaque;
            if (!cond(bozo::ps2f::lt(f[1], f[0])))
            {
                fadeColour(call.ram).alpha = kOpaque;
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
    DC_FUNCTION(0x173aa0, "EdInitOpenItemBox__FP9CFrameVu1P9CFrameVu1", void, EdInitOpenItemBox, (int box, int item))
    {
        World &w = world();
        w.itemBoxShut = 0;
        w.itemBoxOpening = 0;
        w.itemBoxFrames = 0;
        w.itemBoxFrame = box;
        w.itemBoxItem = item;
    }

    // void EdSetOpenItemBox(float *pos, float *rot): the box opens (40 frames) at pos, turned rot (both copied).
    // a2 pos, s0 rot.
    DC_FUNCTION(0x173ac0, "EdSetOpenItemBox__FPfPf", void, EdSetOpenItemBox, (int pos, int rot))
    {
        World &w = world();
        if (!w.itemBoxFrame)
            return;
        w.itemBoxOpening = 1;
        w.itemBoxShut = 0;
        w.itemBoxFrames = 40;
        sceVu0CopyVector(kBoxPos, pos);
        sceVu0CopyVector(kBoxRot, rot);
    }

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
        f[12] = itemBoxRot(call.ram).x, f[13] = itemBoxRot(call.ram).y, f[14] = itemBoxRot(call.ram).z;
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
        f[12] = itemBoxRot(call.ram).x, f[13] = itemBoxRot(call.ram).y, f[14] = itemBoxRot(call.ram).z;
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
    DC_FUNCTION(0x188d50, "EdSetLightParam__FfiP13EDIT_MAP_INFOP9CFrameVu1", void, EdSetLightParam, (Float a0, int a1, Pointer<EditMapInfo> a2, Pointer<CFrameVu1> a3))
    {
        Frame<0x2f0> frame;
        int fptosi2 = fptosi(a0);
        int n = fptosi(a0) + 1;
        if (a2->timeStop)
            n = fptosi2;
        Float f = Float(n) - a0;
        Float f2 = 1.0f - f;
        if (n >= 12)
            n = 0;
        Pointer<EditFog> editFog;
        Pointer<EditFog> editFog2;
        if (a1)
        {
            MGSetBGColor2(0.0f, 0.0f, 0.0f, 0.0f);
            int i = (((fptosi2 << 2) + fptosi2) << 2) + a2.address + 2224;
            int i2 = frame + 0xb0;
            int i3 = 5;
            do
            {
                int n2 = *Pointer<uint32_t>(i);
                i += 4;
                i3--;
                *Pointer<uint32_t>(i2) = n2;
                i2 += 4;
            } while (turn(i3 > 0));
            Member(EdSetLightParamFrame, fog.farZ, frame + 0xb4) = (asFloat(Member(EdSetLightParamFrame, fog.farZ, frame + 0xb4)) * 10.0f).bits;
            Member(EdSetLightParamFrame, fog.nearZ, frame + 0xb0) = (asFloat(Member(EdSetLightParamFrame, fog.nearZ, frame + 0xb0)) * 10.0f).bits;
            editFog = Pointer<EditFog>(frame + 0xb0);
            editFog2 = editFog;
        }
        else
        {
            editFog = Pointer<EditFog>(a2.address + (((fptosi2 << 2) + fptosi2) << 2) + 2224);
            editFog2 = Pointer<EditFog>(a2.address + (((n << 2) + n) << 2) + 2224);
            sceVu0CopyVector(frame + 0xe0, a2.address + (fptosi2 << 4) + 1840);
            sceVu0CopyVector(frame + 0xf0, a2.address + (n << 4) + 1840);
            int n3 = frame + 0xe0;
            sceVu0ScaleVector(n3, n3, f);
            int n4 = frame + 0xf0;
            sceVu0ScaleVector(n4, n4, f2);
            sceVu0AddVector(frame + 0xd0, frame + 0xe0, frame + 0xf0);
            MGSetBGColor2(asFloat(Pointer<FVector>(frame + 0xd0)->x), asFloat(Member(FVector, y, frame + 0xd4)), asFloat(Member(FVector, z, frame + 0xd8)), asFloat(Member(FVector, w, frame + 0xdc)));
        }
        Float f3 = asFloat(editFog->nearZ) * f + asFloat(editFog2->nearZ) * f2;
        Float f4 = asFloat(editFog->farZ) * f + asFloat(editFog2->farZ) * f2;
        int rgb = editFog->rgb[0];
        Float f5;
        if (rgb >= 0)
            f5 = Float(rgb);
        else
        {
            Float f6 = Float(int((uint32_t(rgb) >> 1) | (rgb & 1)));
            f5 = f6 + f6;
        }
        Float f7 = f5 * f;
        int rgb2 = editFog2->rgb[0];
        Float f8;
        if (rgb2 >= 0)
            f8 = Float(rgb2);
        else
        {
            Float f9 = Float(int((uint32_t(rgb2) >> 1) | (rgb2 & 1)));
            f8 = f9 + f9;
        }
        Float f10 = f7 + f8 * f2;
        int rgb3 = editFog->rgb[1];
        Float f11;
        if (rgb3 >= 0)
            f11 = Float(rgb3);
        else
        {
            Float f12 = Float(int((uint32_t(rgb3) >> 1) | (rgb3 & 1)));
            f11 = f12 + f12;
        }
        Float f13 = f11 * f;
        int rgb4 = editFog2->rgb[1];
        Float f14;
        if (rgb4 >= 0)
            f14 = Float(rgb4);
        else
        {
            Float f15 = Float(int((uint32_t(rgb4) >> 1) | (rgb4 & 1)));
            f14 = f15 + f15;
        }
        Float f16 = f13 + f14 * f2;
        int rgb5 = editFog->rgb[2];
        Float f17;
        if (rgb5 >= 0)
            f17 = Float(rgb5);
        else
        {
            Float f18 = Float(int((uint32_t(rgb5) >> 1) | (rgb5 & 1)));
            f17 = f18 + f18;
        }
        Float f19 = f17 * f;
        int rgb6 = editFog2->rgb[2];
        Float f20;
        if (rgb6 >= 0)
            f20 = Float(rgb6);
        else
        {
            Float f21 = Float(int((uint32_t(rgb6) >> 1) | (rgb6 & 1)));
            f20 = f21 + f21;
        }
        Float f22 = f19 + f20 * f2;
        fptoui(f10);
        fptoui(f16);
        fptoui(f22);
        Float f23 = asFloat(editFog->value0C) * f + asFloat(editFog2->value0C) * f2;
        Float f24 = asFloat(editFog->value10) * f + asFloat(editFog2->value10) * f2;
        int fptoui2 = fptoui(f10);
        int fptoui3 = fptoui(f16);
        MGSetFogParm(f3, f4, fptoui2, fptoui3, fptoui(f22), f23, f24);
        int n5 = a2.address + (fptosi2 << 4);
        sceVu0CopyVector(frame + 0x110, n5 + 112);
        int n6 = a2.address + (n << 4);
        sceVu0CopyVector(frame + 0x120, n6 + 112);
        int n7 = frame + 0x110;
        sceVu0ScaleVector(n7, n7, f);
        int n8 = frame + 0x120;
        Float f25 = f2;
        sceVu0ScaleVector(n8, n8, f25);
        sceVu0AddVector(frame + 0x100, frame + 0x110, frame + 0x120);
        MGSetAmbient(frame + 0x100);
        int n9 = a2.address + (fptosi2 << 6);
        sceVu0CopyMatrix(frame + 0x230, n9 + 1072);
        int n10 = a2.address + (n << 6);
        sceVu0CopyMatrix(frame + 0x270, n10 + 1072);
        sceVu0TransposeMatrix(frame + 0x170, n9 + 304);
        sceVu0TransposeMatrix(frame + 0x1b0, n10 + 304);
        for (int i4 = 0; turn(i4 < 4); i4++)
        {
            int n11 = i4 << 4;
            int n12 = n11 + (frame + 0) + 560;
            sceVu0ScaleVector(n12, n12, f);
            int n13 = n11 + (frame + 0) + 624;
            sceVu0ScaleVector(n13, n13, f2);
            sceVu0AddVector(n11 + (frame + 0) + 496, n12, n13);
            int n14 = n11 + (frame + 0) + 368;
            sceVu0ScaleVector(n14, n14, f);
            int n15 = n11 + (frame + 0) + 432;
            f25 = f2;
            sceVu0ScaleVector(n15, n15, f25);
            sceVu0AddVector(n11 + (frame + 0) + 304, n14, n15);
        }
        int n16 = frame + 0x130;
        sceVu0Normalize(n16, n16);
        int n17 = frame + 0x140;
        sceVu0Normalize(n17, n17);
        int n18 = frame + 0x150;
        sceVu0Normalize(n18, n18);
        int n19 = frame + 0x160;
        sceVu0Normalize(n19, n19);
        int n20 = frame + 0x130;
        sceVu0TransposeMatrix(n20, n20);
        MGSetPLight(frame + 0x130, frame + 0x1f0);
        if (a3)
        {
            Pointer<CVisualVu1> visual(CFrameVu1_GetVisual(a3));
            if (visual)
            {
                Pointer<MdtHeader> mdtHeader(callAt<int>(Pointer<CVisualVu1Vtbl>(visual->vtable)->getMDTDataAddress, int(visual.address), Float(f25), Float(f4), Float(f23), Float(f24)));
                if (mdtHeader && mdtHeader->colourCount)
                {
                    int n21 = mdtHeader.address + mdtHeader->colourOffset;
                    MGGetBGColor(frame + 0x2b0);
                    sceVu0CopyVector(frame + 0x2d0, n5 + 2032);
                    sceVu0CopyVector(frame + 0x2e0, n6 + 2032);
                    int n22 = frame + 0x2d0;
                    sceVu0ScaleVector(n22, n22, f);
                    int n23 = frame + 0x2e0;
                    sceVu0ScaleVector(n23, n23, f2);
                    sceVu0AddVector(frame + 0x2c0, frame + 0x2d0, frame + 0x2e0);
                    Pointer<FVector>(frame + 0x2b0)->x = (asFloat(Pointer<FVector>(frame + 0x2b0)->x) / 128.0f).bits;
                    int n24 = frame + 0x2b4;
                    Member(FVector, y, uint32_t(n24)) = (asFloat(Member(FVector, y, uint32_t(n24))) / 128.0f).bits;
                    int n25 = frame + 0x2b8;
                    Member(FVector, z, uint32_t(n25)) = (asFloat(Member(FVector, z, uint32_t(n25))) / 128.0f).bits;
                    Pointer<FVector>(frame + 0x2c0)->x = (asFloat(Pointer<FVector>(frame + 0x2c0)->x) / 128.0f).bits;
                    int n26 = frame + 0x2c4;
                    Member(FVector, y, uint32_t(n26)) = (asFloat(Member(FVector, y, uint32_t(n26))) / 128.0f).bits;
                    int n27 = frame + 0x2c8;
                    Member(FVector, z, uint32_t(n27)) = (asFloat(Member(FVector, z, uint32_t(n27))) / 128.0f).bits;
                    for (int i5 = 0; turn(i5 < 32); i5++)
                    {
                        int i6 = i5 & 3;
                        if (i5 < 0 && i6)
                            i6 -= 4;
                        if (i6 < 2)
                        {
                            Pointer<FVector> fVector(n21 + (i5 << 4));
                            fVector->x = Pointer<FVector>(frame + 0x2b0)->x;
                            fVector->y = Member(FVector, y, uint32_t(n24));
                            fVector->z = Member(FVector, z, uint32_t(n25));
                            fVector->w = Float(1.0f).bits;
                        }
                        else
                        {
                            Pointer<FVector> fVector2(n21 + (i5 << 4));
                            fVector2->x = Pointer<FVector>(frame + 0x2c0)->x;
                            fVector2->y = Member(FVector, y, uint32_t(n26));
                            fVector2->z = Member(FVector, z, uint32_t(n27));
                            fVector2->w = Float(1.0f).bits;
                        }
                    }
                    a3->frame.attr.visualDirty = 1;
                }
            }
        }
    }

    // EdInitToEPInfo(INIT_PARTSINFO *, EPARTS_INFO_HEADER *): it calls strcpy, strlen.
    DC_FUNCTION(0x189570, "EdInitToEPInfo__FP14INIT_PARTSINFOP18EPARTS_INFO_HEADER", int, EdInitToEPInfo, (Pointer<InitPartsInfo> a0, Pointer<EditPartsInfoHeader> a1))
    {
        a1->headerSize = 120;
        a1->width = a0->width;
        a1->depth = a0->depth;
        a1->word10 = a0->word48;
        a1->cellMap = 0;
        for (int i = 0; turn(i < 6); i++)
        {
            int n = i << 2;
            int n2 = n + a1.address;
            *Pointer<uint32_t>(n2 + 64) = *Pointer<uint32_t>(n + a0.address + 76);
            *Pointer<uint32_t>(n2 + 88) = 0;
        }
        int i2 = a1.address + a1->headerSize;
        a1->cellMap = i2;
        for (int i3 = 0; turn(i3 < int(a1->width * a1->depth)); i3++)
        {
            *Pointer<uint8_t>(i2) = *Pointer<uint8_t>((i3 << 1) + a0.address + 8);
            i2++;
        }
        int i4 = 0;
        for (;;)
        {
            if (i4 >= 6)
            {
                a1->totalSize = i2 - a1.address;
                return a1->totalSize;
            }
            loopTurned();
            *Pointer<uint32_t>((i4 << 2) + a1.address + 88) = i2;
            at_105568(i2);
            int n3 = i2 + at_105680(a0.address + (i4 << 5) + 100);
            *Pointer<uint8_t>(n3) = 0;
            *Pointer<uint8_t>(n3 + 1) = 0;
            i2 = n3 + 2;
            i4++;
        }
    }

    // EdGetFadeColor(float *): a leaf (no calls).
    DC_FUNCTION(0x189820, "EdGetFadeColor__FPf", void, EdGetFadeColor, (Pointer<FVector> a0))
    {
        a0->x = fadeColour().red;
        a0->y = fadeColour().green;
        a0->z = fadeColour().blue;
        a0->w = fadeColour().alpha;
    }

    // GetMaxHeightCursor(float *): it calls fptosi.
    DC_FUNCTION(0x189a10, "GetMaxHeightCursor__FPf", Float, GetMaxHeightCursor, (Pointer<FVector> a0))
    {
        World &w = world();
        int fptosi2 = 0;
        int i;
        for (i = 0; turn(i < 8); i++)
        {
            Pointer<EditAreaRect> editAreaRect(w.editMapList + (i << 5) + 0x182d0);
            Float x = asFloat(editAreaRect->min.x);
            if (asFloat(editAreaRect->max.x) == x || asFloat(editAreaRect->max.z) == x)
                break;
        }
        if (!i)
            return Float(0.0f);
        int i2 = 0;
        for (;;)
        {
            if (i2 >= i)
                return Float(fptosi2);
            loopTurned();
            Pointer<EditAreaRect> editAreaRect2(w.editMapList + (i2 << 5) + 0x182d0);
            Float x2 = asFloat(a0->x);
            if (x2 <= asFloat(editAreaRect2->max.x))
            {
                Float z = asFloat(a0->z);
                if (z <= asFloat(editAreaRect2->max.z) && x2 >= asFloat(editAreaRect2->min.x) && z >= asFloat(editAreaRect2->min.z))
                {
                    Float y = asFloat(editAreaRect2->min.y);
                    if (Float(fptosi2) < y)
                        fptosi2 = fptosi(y);
                }
            }
            i2++;
        }
    }

    // LimitEditCursorPos(float *, float *): it calls sceVu0CopyVector, sceVu0AddVector, GetMaxHeightCursor, VectorMin,
    // VectorMax, sceVu0SubVector, DistVector.
    DC_FUNCTION(0x189b80, "LimitEditCursorPos__FPfPf", void, LimitEditCursorPos, (Pointer<FVector> a0, int a1))
    {
        Frame<0xa0> frame;
        World &w = world();
        sceVu0CopyVector(frame + 0x70, a0.address);
        sceVu0AddVector(a0.address, a0.address, a1);
        int i;
        for (i = 0; turn(i < 8); i++)
        {
            Pointer<EditAreaRect> editAreaRect(w.editMapList + (i << 5) + 0x182d0);
            Float x = asFloat(editAreaRect->min.x);
            if (asFloat(editAreaRect->max.x) == x || asFloat(editAreaRect->max.z) == x)
                break;
        }
        if (!i)
        {
            a0->y = 0;
            return;
        }
        for (int i2 = 0; turn(i2 < i); i2++)
        {
            Pointer<EditAreaRect> editAreaRect2(w.editMapList + (i2 << 5) + 0x182d0);
            Float x2 = asFloat(a0->x);
            if (x2 <= asFloat(editAreaRect2->max.x))
            {
                Float z = asFloat(a0->z);
                if (z <= asFloat(editAreaRect2->max.z) && x2 >= asFloat(editAreaRect2->min.x) && z >= asFloat(editAreaRect2->min.z))
                {
                    a0->y = GetMaxHeightCursor(a0).bits;
                    return;
                }
            }
        }
        Float f = -1.0f;
        int n = -1;
        for (int i3 = 0; turn(i3 < i); i3++)
        {
            Pointer<EditAreaRect> editAreaRect3(w.editMapList + (i3 << 5) + 0x182d0);
            Float x3 = asFloat(Pointer<FVector>(frame + 0x70)->x);
            if (x3 <= asFloat(editAreaRect3->max.x))
            {
                Float z2 = asFloat(Member(FVector, z, frame + 0x78));
                if (z2 <= asFloat(editAreaRect3->max.z) && x3 >= asFloat(editAreaRect3->min.x) && z2 >= asFloat(editAreaRect3->min.z))
                {
                    VectorMin(frame + 0x80, a0, editAreaRect3);
                    int n2 = frame + 0x80;
                    VectorMax(n2, n2, editAreaRect3.address + 16);
                    sceVu0SubVector(frame + 0x90, frame + 0x80, a0.address);
                    Member(FVector, y, frame + 0x94) = 0;
                    Float distVector = DistVector(frame + 0x90);
                    if (n < 0)
                    {
                        n = i3;
                        f = distVector;
                    }
                    else if (distVector < f)
                    {
                        n = i3;
                        f = distVector;
                    }
                }
            }
        }
        if (n >= 0)
        {
            int n3 = w.editMapList + (n << 5) + 0x182d0;
            VectorMin(a0, a0, n3);
            VectorMax(a0, a0, n3 + 16);
            a0->y = GetMaxHeightCursor(a0).bits;
            return;
        }
        int n4 = 0;
        int editMapList = w.editMapList;
        int n5 = editMapList + 0x182d0;
        Float x4 = asFloat(a0->x);
        Float f2 = x4 - asFloat(Member(EditMapInfo, areaRects[0].max.x, uint32_t(n5)));
        if (f2 < 0.0f)
            f2 = -f2;
        Float f3 = x4 - asFloat(Member(EditMapInfo, areaRects[0].min.x, uint32_t(n5 + 16)));
        if (f3 < 0.0f)
            f3 = -f3;
        Float z3 = asFloat(a0->z);
        Float f4 = z3 - asFloat(Member(EditMapInfo, areaRects[0].max.z, uint32_t(n5 + 8)));
        if (f4 < 0.0f)
            f4 = -f4;
        Float f5 = z3 - asFloat(Member(EditMapInfo, areaRects[0].min.z, uint32_t(n5 + 24)));
        if (f5 < 0.0f)
            f5 = -f5;
        if (f4 >= f5)
            f4 = f5;
        if (f2 >= f3)
            f2 = f3;
        Float f6 = f2 + f4;
        for (int i4 = 1; turn(i4 < i); i4++)
        {
            Pointer<EditAreaRect> editAreaRect4(editMapList + (i4 << 5) + 0x182d0);
            Float f7 = x4 - asFloat(editAreaRect4->max.x);
            if (f7 < 0.0f)
                f7 = -f7;
            Float f8 = x4 - asFloat(editAreaRect4->min.x);
            if (f8 < 0.0f)
                f8 = -f8;
            Float f9 = z3 - asFloat(editAreaRect4->max.z);
            if (f9 < 0.0f)
                f9 = -f9;
            Float f10 = z3 - asFloat(editAreaRect4->min.z);
            if (f10 < 0.0f)
                f10 = -f10;
            if (f9 >= f10)
                f9 = f10;
            if (f7 >= f8)
                f7 = f8;
            Float f11 = f7 + f9;
            if (f11 < f6)
            {
                f6 = f11;
                n4 = i4;
            }
        }
        int n6 = editMapList + (n4 << 5) + 0x182d0;
        VectorMin(a0, a0, n6);
        VectorMax(a0, a0, n6 + 16);
        a0->y = GetMaxHeightCursor(a0).bits;
    }

    // EdItemGetMes(int, int, int, int): it calls ItemGetMes.
    DC_FUNCTION(0x173a70, "EdItemGetMes__Fiiii", void, EdItemGetMes, (int a0, int a1, int a2, int a3))
    {
        ItemGetMes(a0, a2, a3, 1);
    }
}
