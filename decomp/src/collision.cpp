// Collision tests against triangles: whether a point is inside one, where a line meets one. Both are runs of calls to
// the VU0 vector helpers (sceVu0SubVector, OuterProduct, InnerProduct...: guest code, decompiled in vector.cpp), kept
// as the original makes them, on vectors in its frame.
#include "dc/decomp/ps2float.h"
#include "dc/decomp/functions.h"
#include "dc/decomp/globals.h"
#include "dc/decomp/routine.h"
#include "dc/decomp/records.h"

#include "bozo/recomp.h"

#include <cstdint>
#include <initializer_list>

namespace dc::game
{
    using namespace decomp;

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
    DC_FUNCTION(0x123180, "ReflectionPlane__FPfPfPfPf", int, ReflectionPlane, (Pointer<Float> direction, Pointer<Float> hitPoint, Pointer<Float> origin, Pointer<Float> delta))
    {
        Frame<0x70> frame;
        Pointer<FVector> scaled(frame + 0x60);
        sceVu0ScaleVector(scaled, direction, -(2.0f * DistPlanePoint(direction, hitPoint, origin)));
        sceVu0SubVector(delta, hitPoint, origin);
        sceVu0SubVector(delta, delta, scaled);
        return 0x40000000;
    }
}
