// Collision tests against triangles: whether a point is inside one, where a line meets one. Both are runs of calls to
// the VU0 vector helpers (sceVu0SubVector, OuterProduct, InnerProduct...: guest code, decompiled in vector.cpp), kept
// as the original makes them, on vectors in its frame.
#include "chain.h"

#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

    namespace
    {
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
        constexpr uint32_t kSub = 0x1217b8, kAdd = 0x1217a0, kScale = 0x1217e8, kCross = 0x121600, kDot = 0x121620;
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        void args(const Call &call, std::initializer_list<int> from) // a0, a1... = 128-bit copies of these registers
        {
            int r = 4;
            for (int f : from)
                call.ctx->r[r++] = call.ctx->r[f];
        }
        void frameArg(const Call &call, int r, uint32_t offset) { call.ctx->r[r].ud[0] = sx(call.sp() + offset); }

        // Check_Point_Poly3_XYZ's frame: s4 p, s3 a, s2 b, s1 c, s0 the normal; f20, f21 the first two dot products
        // (saved as words at + 0x0, + 0x4).
        constexpr Step kInside[] = {
            {kSub, 0x1233cc, [](const Call &c) { frameArg(c, 4, 0x70), c.ctx->r[5] = c.ctx->r[20], c.ctx->r[6] = c.ctx->r[19]; }},
            {kSub, 0x1233e0, [](const Call &c) { frameArg(c, 4, 0x80), c.ctx->r[5] = c.ctx->r[20], c.ctx->r[6] = c.ctx->r[18]; }},
            {kSub, 0x1233f4, [](const Call &c) { frameArg(c, 4, 0x90), c.ctx->r[5] = c.ctx->r[20], c.ctx->r[6] = c.ctx->r[17]; }},
            {kSub, 0x123408, [](const Call &c) { frameArg(c, 4, 0xa0), c.ctx->r[5] = c.ctx->r[18], c.ctx->r[6] = c.ctx->r[19]; }},
            {kSub, 0x12341c, [](const Call &c) { frameArg(c, 4, 0xb0), c.ctx->r[5] = c.ctx->r[17], c.ctx->r[6] = c.ctx->r[18]; }},
            {kSub, 0x123430, [](const Call &c) { frameArg(c, 4, 0xc0), c.ctx->r[5] = c.ctx->r[19], c.ctx->r[6] = c.ctx->r[17]; }},
            {kCross, 0x123444, [](const Call &c) { frameArg(c, 4, 0xd0), frameArg(c, 5, 0xa0), frameArg(c, 6, 0x70); }},
            {kCross, 0x123458, [](const Call &c) { frameArg(c, 4, 0xe0), frameArg(c, 5, 0xb0), frameArg(c, 6, 0x80); }},
            {kCross, 0x12346c, [](const Call &c) { frameArg(c, 4, 0xf0), frameArg(c, 5, 0xc0), frameArg(c, 6, 0x90); }},
            {kDot, 0x12347c, [](const Call &c) { frameArg(c, 4, 0xd0), c.ctx->r[5] = c.ctx->r[16]; }},
            {kDot, 0x123490, [](const Call &c) { c.ctx->fu[20] = c.ctx->fu[0], frameArg(c, 4, 0xe0), c.ctx->r[5] = c.ctx->r[16]; }},
            {kDot, 0x1234a4, [](const Call &c) { c.ctx->fu[21] = c.ctx->fu[0], frameArg(c, 4, 0xf0), c.ctx->r[5] = c.ctx->r[16]; }},
        };
        constexpr std::initializer_list<Call::Save> kInsideSaves = {{31, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
    }

    // bool Check_Point_Poly3_XYZ(float *p, float *a, float *b, float *c, float *normal): p inside the triangle abc
    // (seen along the normal): the three edges' cross products with p all on the normal's side, or all on the
    // other (a zero counts for both). v0 1, or cleared whole; f1 0, FCR31.C the last compare.
    void insidePoly3(const Call &call, uint32_t from)
    {
        auto &r = call.ctx->r;
        if (from == 0)
        {
            call.open(0x100, kInsideSaves);
            *Ptr<uint32_t>{call.ram, call.sp() + 4} = call.ctx->fu[21];
            *Ptr<uint32_t>{call.ram, call.sp()} = call.ctx->fu[20];
            r[20] = r[4], r[19] = r[5], r[18] = r[6], r[17] = r[7], r[16] = r[8];
        }
        if (!chain(call, kInside, from))
            return;
        const float d[3] = {ps2::value(call.ctx->fu[20]), ps2::value(call.ctx->fu[21]), ps2::value(call.ctx->fu[0])};
        call.leaveFBits(1, 0);
        bool inside = true;
        for (float x : d) // all >= 0 (the first negative ends it)
        {
            const bool negative = ps2::less(x, 0.0f);
            call.leaveCondition(negative);
            if (negative)
            {
                inside = false;
                break;
            }
        }
        if (!inside)
        {
            inside = true;
            for (float x : d) // all <= 0 (the first positive ends it)
            {
                const bool atMost = ps2::lessEqual(x, 0.0f);
                call.leaveCondition(atMost);
                if (!atMost)
                {
                    inside = false;
                    break;
                }
            }
        }
        if (inside)
            r[2].ud[0] = 1;
        else
            r[2] = {};
        call.ctx->fu[21] = *Ptr<uint32_t>{call.ram, call.sp() + 4};
        call.ctx->fu[20] = *Ptr<uint32_t>{call.ram, call.sp()};
        call.close(0x100, kInsideSaves);
    }
    DC_FUNCTION(0x123380, "Check_Point_Poly3_XYZ__FPfPfPfPfPf", int, Check_Point_Poly3_XYZ, (int p, int a, int b, int c, int normal))
    {
        // Seen along the normal, the three edges' cross products with p all point its way, or all the other
        // (a zero counts for both).
        Frame<0x100> frame;
        const int fromA = frame + 0x70, fromB = frame + 0x80, fromC = frame + 0x90;
        const int ab = frame + 0xa0, bc = frame + 0xb0, ca = frame + 0xc0;
        const int crossA = frame + 0xd0, crossB = frame + 0xe0, crossC = frame + 0xf0;
        sceVu0SubVector(fromA, p, a);
        sceVu0SubVector(fromB, p, b);
        sceVu0SubVector(fromC, p, c);
        sceVu0SubVector(ab, b, a);
        sceVu0SubVector(bc, c, b);
        sceVu0SubVector(ca, a, c);
        sceVu0OuterProduct(crossA, ab, fromA);
        sceVu0OuterProduct(crossB, bc, fromB);
        sceVu0OuterProduct(crossC, ca, fromC);
        const Float sideA = sceVu0InnerProduct(crossA, normal);
        const Float sideB = sceVu0InnerProduct(crossB, normal);
        const Float sideC = sceVu0InnerProduct(crossC, normal);
        if (!(sideA < 0.0f) && !(sideB < 0.0f) && !(sideC < 0.0f))
            return 1;
        return sideA <= 0.0f && sideB <= 0.0f && sideC <= 0.0f;
    }

    namespace
    {
        // IntersectionPoint_line_poly3's registers: s5 p, s4 s3 s2 the triangle (a, b, c), s1 the normal, s0 out (q,
        // in a1, is only read by the first call); f20 -n.(a - p), saved as a word at the frame's bottom.
        constexpr Step kMeet[] = {
            {kSub, 0x12327c, [](const Call &c) { frameArg(c, 4, 0x80), c.ctx->r[6] = c.ctx->r[21]; }},
            {kSub, 0x123290, [](const Call &c) { frameArg(c, 4, 0x90), c.ctx->r[5] = c.ctx->r[20], c.ctx->r[6] = c.ctx->r[21]; }},
            {kSub, 0x1232a4, [](const Call &c) { frameArg(c, 4, 0xa0), c.ctx->r[5] = c.ctx->r[19], c.ctx->r[6] = c.ctx->r[21]; }},
            {kSub, 0x1232b8, [](const Call &c) { frameArg(c, 4, 0xb0), c.ctx->r[5] = c.ctx->r[18], c.ctx->r[6] = c.ctx->r[21]; }},
            {kDot, 0x1232c8, [](const Call &c) { c.ctx->r[4] = c.ctx->r[17], frameArg(c, 5, 0x90); }},
            {kDot, 0x1232dc, [](const Call &c) { c.ctx->fu[20] = c.ctx->fu[0] ^ 0x80000000u, c.ctx->r[4] = c.ctx->r[17], frameArg(c, 5, 0x80); }},
        };
        constexpr Step kMeetPoint[] = {
            {kScale, 0x123318, [](const Call &c) { c.ctx->r[4] = c.ctx->r[16], frameArg(c, 5, 0x80); }},
            {kAdd, 0x12332c, [](const Call &c) { c.ctx->r[4] = c.ctx->r[16], c.ctx->r[5] = c.ctx->r[16], c.ctx->r[6] = c.ctx->r[21]; }},
        };
        constexpr std::initializer_list<Call::Save> kMeetSaves = {{31, 0x70}, {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30}, {17, 0x20}, {16, 0x10}};
    }

    // bool IntersectionPoint_line_poly3(float *p, float *q, float *a, float *b, float *c, float *normal, float *out):
    // where the line from p through q meets the triangle's plane (out = p + (q - p) * t, t = n.(a - p) / n.(q - p);
    // none when the line is parallel: v0 cleared whole, f1 0), then whether that point is inside the triangle.
    DC_FUNCTION(0x123230, "IntersectionPoint_line_poly3__FPfPfPfPfPfPfPf", int, IntersectionPoint_line_poly3, (int p, int q, int a, int b, int c, int normal, int out))
    {
        // out = p + (q - p) * t, where t = n.(a - p) / n.(q - p); a parallel line meets nothing.
        Frame<0xc0> frame;
        const int direction = frame + 0x80, toA = frame + 0x90, toB = frame + 0xa0, toC = frame + 0xb0;
        sceVu0SubVector(direction, q, p);
        sceVu0SubVector(toA, a, p);
        sceVu0SubVector(toB, b, p);
        sceVu0SubVector(toC, c, p);
        const Float toPlane = -sceVu0InnerProduct(normal, toA);
        const Float along = sceVu0InnerProduct(normal, direction);
        if (along == 0.0f)
            return 0;
        sceVu0ScaleVector(out, direction, -toPlane / along);
        sceVu0AddVector(out, out, p);
        return Check_Point_Poly3_XYZ(out, a, b, c, normal);
    }

    // ReflectionPlane(float *, float *, float *, float *): it calls DistPlanePoint, sceVu0ScaleVector, sceVu0SubVector.
    DC_FUNCTION(0x123180, "ReflectionPlane__FPfPfPfPf", int, ReflectionPlane, (int a0, int a1, int a2, int a3))
    {
        Frame<0x70> frame;
        sceVu0ScaleVector(frame + 0x60, a0, -(2.0f * DistPlanePoint(a0, a1, a2)));
        sceVu0SubVector(a3, a1, a2);
        sceVu0SubVector(a3, a3, frame + 0x60);
        return 0x40000000;
    }
}
