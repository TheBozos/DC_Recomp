// CCollisionMDT: a map model's collision polygons; PickUpNearPoly gathers the ones near a point (a radius, or a box)
// into a CCPoly list for the moves' and the camera's checks.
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

    // int CCollisionMDT::PickUpNearPoly(CCPoly *, float *, float): the polygons within a radius of a point gathered.
    DC_FUNCTION(0x125540, "PickUpNearPoly__13CCollisionMDTFP6CCPolyPff", int, CCollisionMDT_PickUpNearPoly3, (Pointer<CCollisionMDT> self, int a1, Pointer<FVector> a2, Float a3))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector(frame + 0x10);
        Pointer<FVector> vector2(frame + 0x20);
        int i = a1;
        int i2 = 0;
        Float x4 = a2->x;
        Float f2 = x4 + a3;
        Float y4 = a2->y;
        Float f3 = y4 + a3;
        Float z = a2->z;
        Float f4 = z + a3;
        Float f5 = x4 - a3;
        Float f6 = y4 - a3;
        Float f7 = z - a3;
        Pointer<MdtHeader> mdtData = self->mdtData;
        int n = mdtData.address + mdtData->vertexOffset;
        int n2 = mdtData.address + mdtData->polygonOffset + 16;
        int i3 = n2 + 8;
        for (int i4 = 0; turn(uint32_t(i4) < *Pointer<uint32_t>(n2 + 4)); i4++)
        {
            *Pointer<Quad>(i) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i3) << 4));
            *Pointer<Quad>(i + 16) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i3 + 4) << 4));
            *Pointer<Quad>(i + 32) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i3 + 8) << 4));
            i3 += 20;
            int n3 = i + 16;
            int n4 = i + 32;
            vu_maxmin3(vector, vector2, i, n3, n4);
            if (f5 <= vector->x && f6 <= vector->y && f7 <= vector->z && f2 >= vector2->x && f3 >= vector2->y && f4 >= vector2->z)
            {
                vu_normal(i + 48, i, n3, n4);
                i += 80;
                i2++;
            }
        }
        return i2;
    }

    // int CCollisionMDT::PickUpNearPoly(CCPoly *, const CBoxVu0 &): the polygons a box reaches gathered.
    DC_FUNCTION(0x1256c0, "PickUpNearPoly__13CCollisionMDTFP6CCPolyRC7CBoxVu0", int, CCollisionMDT_PickUpNearPoly2, (Pointer<CCollisionMDT> self, int a1, Pointer<BoxCorners> a2))
    {
        Frame<0x20> frame;
        R5900Context *ctx = g_machine.ctx;
        if (a2->minX > self->bbox.maxX)
            return 0;
        if (a2->minY > self->bbox.maxY)
            return 0;
        if (a2->minZ > self->bbox.maxZ)
            return 0;
        Float maxX = a2->maxX;
        if (maxX < self->bbox.minX)
            return 0;
        if (a2->maxY < self->bbox.minY)
            return 0;
        if (a2->maxZ < self->bbox.minZ)
            return 0;
        int i = 0;
        *Pointer<uint32_t>(frame + 0) = maxX.bits;
        *Pointer<uint32_t>(frame + 0x4) = a2->maxY.bits;
        *Pointer<uint32_t>(frame + 0x8) = a2->maxZ.bits;
        *Pointer<uint32_t>(frame + 0x10) = a2->minX.bits;
        *Pointer<uint32_t>(frame + 0x14) = a2->minY.bits;
        *Pointer<uint32_t>(frame + 0x18) = a2->minZ.bits;
        loadVector(ctx->vu0_vf[10], frame + 0);
        loadVector(ctx->vu0_vf[11], frame + 0x10);
        int polyList = self->polyList;
        int i2 = 0;
        while (turn(i2 < self->polyCount))
        {
            loadVector(ctx->vu0_vf[12], uint32_t(polyList + 80));
            loadVector(ctx->vu0_vf[13], uint32_t(polyList + 96));
            vu0::writeControl(ctx, g_machine.rt, 16, 0);
            vu0::sub(ctx, ctx->vu0_vf[25], ctx->vu0_vf[10], ctx->vu0_vf[13], 14);
            vu0::sub(ctx, ctx->vu0_vf[25], ctx->vu0_vf[12], ctx->vu0_vf[11], 14);
            if (!(vu0::readControl(ctx, g_machine.rt, 16) & 192))
            {
                *Pointer<Quad>(a1) = *Pointer<Quad>(polyList);
                *Pointer<Quad>(a1 + 16) = *Pointer<Quad>(polyList + 16);
                *Pointer<Quad>(a1 + 32) = *Pointer<Quad>(polyList + 32);
                Float f2 = asFloat(*Pointer<uint32_t>(polyList + 68));
                Float f3 = asFloat(*Pointer<uint32_t>(polyList + 72));
                Float f4 = asFloat(*Pointer<uint32_t>(polyList + 76));
                *Pointer<uint32_t>(a1 + 64) = *Pointer<uint32_t>(polyList + 64);
                *Pointer<uint32_t>(a1 + 68) = f2.bits;
                *Pointer<uint32_t>(a1 + 72) = f3.bits;
                *Pointer<uint32_t>(a1 + 76) = f4.bits;
                *Pointer<Quad>(a1 + 48) = *Pointer<Quad>(polyList + 48);
                a1 += 80;
                i++;
            }
            i2++;
            polyList += 112;
        }
        return i;
    }

    // int CCollisionMDT::PickUpNearPoly(CCPoly *): all the model's polygons gathered.
    DC_FUNCTION(0x1258b0, "PickUpNearPoly__13CCollisionMDTFP6CCPoly", int, CCollisionMDT_PickUpNearPoly, (Pointer<CCollisionMDT> self, int a1))
    {
        int i = 0;
        Pointer<MdtHeader> mdtData = self->mdtData;
        int n = mdtData.address + mdtData->vertexOffset;
        int n2 = mdtData.address + mdtData->polygonOffset + 16;
        int i2 = n2 + 8;
        for (int i3 = 0; turn(uint32_t(i3) < *Pointer<uint32_t>(n2 + 4)); i3++)
        {
            *Pointer<Quad>(a1) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i2) << 4));
            *Pointer<Quad>(a1 + 16) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i2 + 4) << 4));
            *Pointer<Quad>(a1 + 32) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i2 + 8) << 4));
            i2 += 20;
            vu_normal(a1 + 48, a1, a1 + 16, a1 + 32);
            a1 += 80;
            i++;
        }
        return i;
    }

    // CCollisionMDT::Intersection(float *, float *, float *): it calls vu_maxmin3, sceVu0OuterProduct,
    // sceVu0InnerProduct, IntersectionPoint_line_poly3, sceVu0CopyVector.
    DC_FUNCTION(0x125120, "Intersection__13CCollisionMDTFPfPfPf", int, CCollisionMDT_Intersection, (Pointer<CCollisionMDT> self, Pointer<FVector> a1, Pointer<FVector> a2, int a3))
    {
        Frame<0x130> frame;
        Pointer<FVector> vector(frame + 0xa0);
        Pointer<FVector> vector2(frame + 0xb0);
        Pointer<FVector> vector3(frame + 0xc0);
        Pointer<FVector> vector4(frame + 0xd0);
        Pointer<FVector> vector5(frame + 0xe0);
        Pointer<FVector> vector6(frame + 0xf0);
        Pointer<FVector> vector7(frame + 0x100);
        Pointer<FVector> vector8(frame + 0x110);
        Pointer<FVector> vector9(frame + 0x120);
        int n = 0;
        Pointer<MdtHeader> mdtData = self->mdtData;
        int n2 = mdtData.address + mdtData->vertexOffset;
        int n3 = mdtData.address + mdtData->polygonOffset + 16;
        int i = n3 + 8;
        Float f2 = 0;
        for (int i2 = 0; turn(uint32_t(i2) < *Pointer<uint32_t>(n3 + 4)); i2++)
        {
            *Pointer<Quad>(vector.address) = *Pointer<Quad>(n2 + (*Pointer<uint32_t>(i) << 4));
            *Pointer<Quad>(vector2.address) = *Pointer<Quad>(n2 + (*Pointer<uint32_t>(i + 4) << 4));
            *Pointer<Quad>(vector3.address) = *Pointer<Quad>(n2 + (*Pointer<uint32_t>(i + 8) << 4));
            i += 20;
            vu_maxmin3(vector8, vector9, vector, vector2, vector3);
            Float x4 = a1->x;
            Float x5 = vector9->x;
            if (x4 >= x5 || a2->x >= x5)
            {
                Float x6 = vector8->x;
                if (x4 <= x6 || a2->x <= x6)
                {
                    Float y4 = a1->y;
                    if ((y4 >= vector9->y || a2->y >= x5) && (y4 <= vector8->y || a2->y <= x6))
                    {
                        Float z = a1->z;
                        Float z2 = vector9->z;
                        if (z >= z2 || a2->z >= z2)
                        {
                            Float z3 = vector8->z;
                            if (z <= z3 || a2->z <= z3)
                            {
                                Float x7 = vector->x;
                                vector5->x = vector2->x - x7;
                                Float y5 = vector->y;
                                vector5->y = vector2->y - y5;
                                Float z4 = vector->z;
                                vector5->z = vector2->z - z4;
                                vector5->w = 0.0f;
                                vector6->x = vector3->x - x7;
                                vector6->y = vector3->y - y5;
                                vector6->z = vector3->z - z4;
                                vector6->w = 0.0f;
                                sceVu0OuterProduct(vector7.address, vector5.address, vector6.address);
                                vector7->w = 0.0f;
                                Float sceVu0InnerProduct2 = sceVu0InnerProduct(vector7.address, vector.address);
                                Float sceVu0InnerProduct3 = sceVu0InnerProduct(vector7.address, a1.address);
                                Float sceVu0InnerProduct4 = sceVu0InnerProduct(vector7.address, a2.address);
                                Float f3 = sceVu0InnerProduct2 - sceVu0InnerProduct3;
                                if ((f3 <= 0.0f || sceVu0InnerProduct2 - sceVu0InnerProduct4 <= 0.0f) && (f3 >= 0.0f || sceVu0InnerProduct2 - sceVu0InnerProduct4 >= 0.0f) && IntersectionPoint_line_poly3(a1, a2, vector, vector2, vector3, vector7, vector4))
                                {
                                    Float f4 = vector4->x - a1->x;
                                    Float f5 = vector4->y - a1->y;
                                    Float f6 = vector4->z - a1->z;
                                    Float f7 = f4 * f4 + f5 * f5 + f6 * f6;
                                    if (!n)
                                    {
                                        f2 = f7;
                                        sceVu0CopyVector(a3, vector4.address);
                                        n = 1;
                                    }
                                    else
                                    {
                                        if (f7 < f2)
                                        {
                                            f2 = f7;
                                            sceVu0CopyVector(a3, vector4.address);
                                        }
                                        n = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return n;
    }

    // CCollisionMDT::GetVertexAddress(int *): a leaf (no calls).
    DC_FUNCTION(0x1254f0, "GetVertexAddress__13CCollisionMDTFPi", int, CCollisionMDT_GetVertexAddress, (Pointer<CCollisionMDT> self, int a1))
    {
        Pointer<MdtHeader> mdtData = self->mdtData;
        if (!mdtData)
            return 0;
        *Pointer<uint32_t>(a1) = mdtData->vertexCount;
        if (int(*Pointer<uint32_t>(a1)) <= 0)
            return 0;
        Pointer<MdtHeader> mdtData2 = self->mdtData;
        return mdtData2.address + mdtData2->vertexOffset;
    }
}
