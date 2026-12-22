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
    DC_FUNCTION(0x125540, "PickUpNearPoly__13CCollisionMDTFP6CCPolyPff", int, CCollisionMDT_PickUpNearPoly3, (Pointer<CCollisionMDT> self, int a1, Pointer<FVector> vector, Float a3))
    {
        Frame<0x30> frame;
        Pointer<FVector> vector2(frame + 0x10);
        Pointer<FVector> vector3(frame + 0x20);
        int i = a1;
        int i2 = 0;
        Float x = vector->x;
        Float f = x + a3;
        Float y = vector->y;
        Float f2 = y + a3;
        Float z = vector->z;
        Float f3 = z + a3;
        Float f4 = x - a3;
        Float f5 = y - a3;
        Float f6 = z - a3;
        Pointer<MdtHeader> mdtData = self->mdtData;
        int vertexOffset = mdtData->vertexOffset;
        int polygonOffset = mdtData->polygonOffset;
        Pointer<int> words(mdtData.address + polygonOffset + 24);
        for (int i3 = 0; turn(uint32_t(i3) < *Pointer<uint32_t>(mdtData.address + polygonOffset + 20)); i3++)
        {
            *Pointer<Quad>(i) = *Pointer<Quad>(mdtData.address + vertexOffset + (*words << 4));
            *Pointer<Quad>(i + 16) = *Pointer<Quad>(mdtData.address + vertexOffset + (words[1] << 4));
            *Pointer<Quad>(i + 32) = *Pointer<Quad>(mdtData.address + vertexOffset + (words[2] << 4));
            words += 5;
            int n = i + 16;
            int n2 = i + 32;
            vu_maxmin3(vector2, vector3, i, n, n2);
            if (f4 <= vector2->x && f5 <= vector2->y && f6 <= vector2->z && f >= vector3->x && f2 >= vector3->y && f3 >= vector3->z)
            {
                vu_normal(i + 48, i, n, n2);
                i += 80;
                i2++;
            }
        }
        return i2;
    }

    // int CCollisionMDT::PickUpNearPoly(CCPoly *, const CBoxVu0 &): the polygons a box reaches gathered.
    DC_FUNCTION(0x1256c0, "PickUpNearPoly__13CCollisionMDTFP6CCPolyRC7CBoxVu0", int, CCollisionMDT_PickUpNearPoly2, (Pointer<CCollisionMDT> self, Pointer<Float> out, Pointer<BoxCorners> boxCorners))
    {
        Frame<0x20> frame;
        Pointer<uint32_t> values(frame + 0x0);
        Pointer<uint32_t> values2(frame + 0x10);
        R5900Context *ctx = g_machine.ctx;
        if (boxCorners->minX > self->bbox.maxX)
            return 0;
        if (boxCorners->minY > self->bbox.maxY)
            return 0;
        if (boxCorners->minZ > self->bbox.maxZ)
            return 0;
        Float maxX = boxCorners->maxX;
        if (maxX < self->bbox.minX)
            return 0;
        if (boxCorners->maxY < self->bbox.minY)
            return 0;
        if (boxCorners->maxZ < self->bbox.minZ)
            return 0;
        int i = 0;
        values[0] = maxX.bits;
        values[1] = boxCorners->maxY.bits;
        values[2] = boxCorners->maxZ.bits;
        values2[0] = boxCorners->minX.bits;
        values2[1] = boxCorners->minY.bits;
        values2[2] = boxCorners->minZ.bits;
        loadVector(ctx->vu0_vf[10], values.address);
        loadVector(ctx->vu0_vf[11], values2.address);
        Pointer<Float> polyList = self->polyList;
        int polyCount = 0;
        while (turn(polyCount < self->polyCount))
        {
            loadVector(ctx->vu0_vf[12], int((polyList + 20).address));
            loadVector(ctx->vu0_vf[13], int((polyList + 24).address));
            vu0::writeControl(ctx, g_machine.rt, 16, 0);
            vu0::sub(ctx, ctx->vu0_vf[25], ctx->vu0_vf[10], ctx->vu0_vf[13], 14);
            vu0::sub(ctx, ctx->vu0_vf[25], ctx->vu0_vf[12], ctx->vu0_vf[11], 14);
            if (!(vu0::readControl(ctx, g_machine.rt, 16) & 192))
            {
                *out.as<Quad>() = *polyList.as<Quad>();
                *(out + 4).as<Quad>() = *(polyList + 4).as<Quad>();
                *(out + 8).as<Quad>() = *(polyList + 8).as<Quad>();
                Float f = polyList[17];
                Float f2 = polyList[18];
                Float f3 = polyList[19];
                out[16] = polyList[16];
                out[17] = f;
                out[18] = f2;
                out[19] = f3;
                *(out + 12).as<Quad>() = *(polyList + 12).as<Quad>();
                out += 20;
                i++;
            }
            polyCount++;
            polyList += 28;
        }
        return i;
    }

    // int CCollisionMDT::PickUpNearPoly(CCPoly *): all the model's polygons gathered.
    DC_FUNCTION(0x1258b0, "PickUpNearPoly__13CCollisionMDTFP6CCPoly", int, CCollisionMDT_PickUpNearPoly, (Pointer<CCollisionMDT> self, int a1))
    {
        int i = 0;
        Pointer<MdtHeader> mdtData = self->mdtData;
        int vertexOffset = mdtData->vertexOffset;
        int polygonOffset = mdtData->polygonOffset;
        Pointer<int> words(mdtData.address + polygonOffset + 24);
        for (int i2 = 0; turn(uint32_t(i2) < *Pointer<uint32_t>(mdtData.address + polygonOffset + 20)); i2++)
        {
            *Pointer<Quad>(a1) = *Pointer<Quad>(mdtData.address + vertexOffset + (*words << 4));
            *Pointer<Quad>(a1 + 16) = *Pointer<Quad>(mdtData.address + vertexOffset + (words[1] << 4));
            *Pointer<Quad>(a1 + 32) = *Pointer<Quad>(mdtData.address + vertexOffset + (words[2] << 4));
            words += 5;
            vu_normal(a1 + 48, a1, a1 + 16, a1 + 32);
            a1 += 80;
            i++;
        }
        return i;
    }

    // CCollisionMDT::Intersection(float *, float *, float *): it calls vu_maxmin3, sceVu0OuterProduct,
    // sceVu0InnerProduct, IntersectionPoint_line_poly3, sceVu0CopyVector.
    DC_FUNCTION(0x125120, "Intersection__13CCollisionMDTFPfPfPf", int, CCollisionMDT_Intersection, (Pointer<CCollisionMDT> self, Pointer<FVector> vector, Pointer<FVector> q, Pointer<Float> a3))
    {
        Frame<0x130> frame;
        Pointer<FVector> a(frame + 0xa0);
        Pointer<FVector> b(frame + 0xb0);
        Pointer<FVector> c(frame + 0xc0);
        Pointer<FVector> out(frame + 0xd0);
        Pointer<FVector> vector2(frame + 0xe0);
        Pointer<FVector> normal(frame + 0x100);
        Pointer<FVector> vector3(frame + 0x110);
        Pointer<FVector> vector4(frame + 0x120);
        int flag = 0;
        Pointer<MdtHeader> mdtData = self->mdtData;
        int vertexOffset = mdtData->vertexOffset;
        int polygonOffset = mdtData->polygonOffset;
        Pointer<int> words(mdtData.address + polygonOffset + 24);
        Float f = 0;
        for (int i = 0; turn(uint32_t(i) < *Pointer<uint32_t>(mdtData.address + polygonOffset + 20)); i++)
        {
            *a = *Pointer<FVector>(mdtData.address + vertexOffset + (*words << 4));
            *b = *Pointer<FVector>(mdtData.address + vertexOffset + (words[1] << 4));
            *c = *Pointer<FVector>(mdtData.address + vertexOffset + (words[2] << 4));
            words += 5;
            vu_maxmin3(vector3, vector4, a, b, c);
            Float x = vector->x;
            Float x2 = vector4->x;
            if (x >= x2 || q->x >= x2)
            {
                Float x3 = vector3->x;
                if (x <= x3 || q->x <= x3)
                {
                    Float y = vector->y;
                    if ((y >= vector4->y || q->y >= x2) && (y <= vector3->y || q->y <= x3))
                    {
                        Float z = vector->z;
                        Float z2 = vector4->z;
                        if (z >= z2 || q->z >= z2)
                        {
                            Float z3 = vector3->z;
                            if (z <= z3 || q->z <= z3)
                            {
                                Float x4 = a->x;
                                vector2->x = b->x - x4;
                                Float y2 = a->y;
                                vector2->y = b->y - y2;
                                Float z4 = a->z;
                                vector2->z = b->z - z4;
                                vector2->w = 0.0f;
                                sceVu0OuterProduct(normal, vector2, Vector(c->x - x4, c->y - y2, c->z - z4, 0.0f));
                                normal->w = 0.0f;
                                Float sceVu0InnerProduct2 = sceVu0InnerProduct(normal, a);
                                Float sceVu0InnerProduct3 = sceVu0InnerProduct(normal, vector);
                                Float sceVu0InnerProduct4 = sceVu0InnerProduct(normal, q);
                                Float f2 = sceVu0InnerProduct2 - sceVu0InnerProduct3;
                                if ((f2 <= 0.0f || sceVu0InnerProduct2 - sceVu0InnerProduct4 <= 0.0f) && (f2 >= 0.0f || sceVu0InnerProduct2 - sceVu0InnerProduct4 >= 0.0f) && IntersectionPoint_line_poly3(vector, q, a, b, c, normal, out))
                                {
                                    Float x5 = out->x - vector->x;
                                    Float y3 = out->y - vector->y;
                                    Float z5 = out->z - vector->z;
                                    Float f3 = x5 * x5 + y3 * y3 + z5 * z5;
                                    if (!flag)
                                    {
                                        f = f3;
                                        sceVu0CopyVector(a3, out);
                                        flag = 1;
                                    }
                                    else
                                    {
                                        if (f3 < f)
                                        {
                                            f = f3;
                                            sceVu0CopyVector(a3, out);
                                        }
                                        flag = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        return flag;
    }

    // CCollisionMDT::GetVertexAddress(int *): a leaf (no calls).
    DC_FUNCTION(0x1254f0, "GetVertexAddress__13CCollisionMDTFPi", int, CCollisionMDT_GetVertexAddress, (Pointer<CCollisionMDT> self, Pointer<int> a1))
    {
        Pointer<MdtHeader> mdtData = self->mdtData;
        if (!mdtData)
            return 0;
        *a1 = mdtData->vertexCount;
        if (*a1 <= 0)
            return 0;
        Pointer<MdtHeader> mdtData2 = self->mdtData;
        return mdtData2.address + mdtData2->vertexOffset;
    }
}
