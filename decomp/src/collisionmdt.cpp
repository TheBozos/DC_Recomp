// CCollisionMDT: a map model's collision polygons; PickUpNearPoly gathers the ones near a point (a radius, or a box)
// into a CCPoly list for the moves' and the camera's checks.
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
        uint64_t sx(uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); }
        int64_t sd(uint64_t v) { return static_cast<int64_t>(v); }
        uint32_t &word(const Call &call, uint32_t a) { return *Ptr<uint32_t>{call.ram, a}; }
    }

    // int CCollisionMDT::PickUpNearPoly(CCPoly *, float *, float): the polygons within a radius of a point gathered.
    DC_FUNCTION(0x125540, "PickUpNearPoly__13CCollisionMDTFP6CCPolyPff", int, CCollisionMDT_PickUpNearPoly3, (Pointer<CCollisionMDT> self, int a1, Pointer<FVector> a2, Float a3))
    {
        Frame<0x30> frame;
        int i = a1;
        int vu_maxmin32 = 0;
        Float x = asFloat(a2->x);
        Float f = x + a3;
        Float y = asFloat(a2->y);
        Float f2 = y + a3;
        Float z = asFloat(a2->z);
        Float f3 = z + a3;
        Float f4 = x - a3;
        Float f5 = y - a3;
        Float f6 = z - a3;
        Pointer<MdtHeader> mdtData(self->mdtData);
        int n = mdtData.address + mdtData->vertexOffset;
        int n2 = mdtData.address + mdtData->polygonOffset + 16;
        int i2 = n2 + 8;
        int i3 = 0;
        for (;;)
        {
            if (uint32_t(i3) >= *Pointer<uint32_t>(n2 + 4))
                return vu_maxmin32;
            loopTurned();
            *Pointer<Quad>(i) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i2) << 4));
            *Pointer<Quad>(i + 16) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i2 + 4) << 4));
            *Pointer<Quad>(i + 32) = *Pointer<Quad>(n + (*Pointer<uint32_t>(i2 + 8) << 4));
            i2 += 20;
            int n3 = i + 16;
            int n4 = i + 32;
            vu_maxmin32 = vu_maxmin3(frame + 0x10, frame + 0x20, i, n3, n4);
            if (f4 <= asFloat(Pointer<FVector>(frame + 0x10)->x) && f5 <= asFloat(Member(FVector, y, frame + 0x14)) && f6 <= asFloat(Member(FVector, z, frame + 0x18)) && f >= asFloat(Pointer<FVector>(frame + 0x20)->x) && f2 >= asFloat(Member(FVector, y, frame + 0x24)) && f3 >= asFloat(Member(FVector, z, frame + 0x28)))
            {
                int vu_normal2 = vu_normal(i + 48, i, n3, n4);
                i += 80;
                vu_maxmin32 = vu_normal2 + 1;
            }
            i3++;
        }
    }

    // int CCollisionMDT::PickUpNearPoly(CCPoly *, const CBoxVu0 &): the polygons a box reaches gathered.
    DC_ROUTINE(0x1256c0, "PickUpNearPoly__13CCollisionMDTFP6CCPolyRC7CBoxVu0", leaf, v0)
    {
        auto &r = call.ctx->r;
        auto &f = call.ctx->fu;
        static constexpr std::initializer_list<Call::Save> saves = {};
        switch (call.from)
        {
        case 0x1257ec: goto L1257ec;
        default: break;
        }
        call.open(0x20, saves);
        f[1] = DC_FIELD(BoxCorners, minX, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(CCollisionMDT, bbox.maxX, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L1256e8;
        }
        r[2] = {};
        goto L125898;
    L1256e8:
        f[1] = DC_FIELD(BoxCorners, minY, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(CCollisionMDT, bbox.maxY, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L12570c;
        }
        r[2] = {};
        goto L125898;
    L12570c:
        f[1] = DC_FIELD(BoxCorners, minZ, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(CCollisionMDT, bbox.maxZ, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::le(f[1], f[0]);
            call.leaveCondition(c);
            if (c)
                goto L125730;
        }
        r[2] = {};
        goto L125898;
    L125730:
        f[2] = DC_FIELD(BoxCorners, maxX, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(CCollisionMDT, bbox.minX, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[2], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L125754;
        }
        r[2] = {};
        goto L125898;
    L125754:
        f[1] = DC_FIELD(BoxCorners, maxY, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(CCollisionMDT, bbox.minY, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L125778;
        }
        r[2] = {};
        goto L125898;
    L125778:
        f[1] = DC_FIELD(BoxCorners, maxZ, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(CCollisionMDT, bbox.minZ, call.ram, r[4].uw[0]);
        {
            const bool c = bozo::ps2f::lt(f[1], f[0]);
            call.leaveCondition(c);
            if (!c)
                goto L12579c;
        }
        r[2] = {};
        goto L125898;
    L12579c:
        r[2] = {};
        word(call, call.sp()) = f[2];
        word(call, call.sp() + 0x4) = DC_FIELD(BoxCorners, maxY, call.ram, r[6].uw[0]);
        word(call, call.sp() + 0x8) = DC_FIELD(BoxCorners, maxZ, call.ram, r[6].uw[0]);
        word(call, call.sp() + 0x10) = DC_FIELD(BoxCorners, minX, call.ram, r[6].uw[0]);
        word(call, call.sp() + 0x14) = DC_FIELD(BoxCorners, minY, call.ram, r[6].uw[0]);
        f[0] = DC_FIELD(BoxCorners, minZ, call.ram, r[6].uw[0]);
        word(call, call.sp() + 0x18) = f[0];
        r[6].ud[0] = sx(call.sp() + 0x0);
        r[3].ud[0] = sx(call.sp() + 0x10);
        lq(call.ram, r[6].uw[0], &call.ctx->vu0_vf[10]);
        lq(call.ram, r[3].uw[0], &call.ctx->vu0_vf[11]);
        r[7].ud[0] = sx(DC_FIELD(CCollisionMDT, polyList, call.ram, r[4].uw[0]));
        r[6] = {};
        goto L125888;
        for (;;)
        {
        L1257ec:
            r[8].ud[0] = sx(r[7].uw[0] + 0x50);
            r[3].ud[0] = sx(r[7].uw[0] + 0x60);
            lq(call.ram, r[8].uw[0], &call.ctx->vu0_vf[12]);
            lq(call.ram, r[3].uw[0], &call.ctx->vu0_vf[13]);
            /* vnop */
            /* vnop */
            /* vnop */
            bozo::vu0::writeControl(call.ctx, call.rt, 16, 0);
            bozo::vu0::sub(call.ctx, call.ctx->vu0_vf[25], call.ctx->vu0_vf[10], call.ctx->vu0_vf[13], 14);
            bozo::vu0::sub(call.ctx, call.ctx->vu0_vf[25], call.ctx->vu0_vf[12], call.ctx->vu0_vf[11], 14);
            /* vnop */
            /* vnop */
            /* vnop */
            /* vnop */
            /* vnop */
            r[3].ud[0] = sx(bozo::vu0::readControl(call.ctx, call.rt, 16));
            r[3].ud[0] = r[3].ud[0] & 0xc0;
            if (r[3].ud[0] == 0)
            {
                lq(call.ram, r[7].uw[0], &r[3]);
                sq(call.ram, r[5].uw[0], &r[3]);
                lq(call.ram, (r[7].uw[0] + 0x10), &r[3]);
                sq(call.ram, (r[5].uw[0] + 0x10), &r[3]);
                lq(call.ram, (r[7].uw[0] + 0x20), &r[3]);
                sq(call.ram, (r[5].uw[0] + 0x20), &r[3]);
                f[3] = word(call, r[7].uw[0] + 0x40);
                f[2] = word(call, r[7].uw[0] + 0x44);
                f[1] = word(call, r[7].uw[0] + 0x48);
                f[0] = word(call, r[7].uw[0] + 0x4c);
                word(call, r[5].uw[0] + 0x40) = f[3];
                word(call, r[5].uw[0] + 0x44) = f[2];
                word(call, r[5].uw[0] + 0x48) = f[1];
                word(call, r[5].uw[0] + 0x4c) = f[0];
                lq(call.ram, (r[7].uw[0] + 0x30), &r[3]);
                sq(call.ram, (r[5].uw[0] + 0x30), &r[3]);
                r[5].ud[0] = sx(r[5].uw[0] + 0x50);
                r[2].ud[0] = sx(r[2].uw[0] + 0x1);
            }
            r[6].ud[0] = sx(r[6].uw[0] + 0x1);
            r[7].ud[0] = sx(r[7].uw[0] + 0x70);
        L125888:
            r[3].ud[0] = sd(r[6].ud[0]) < sd(sx(DC_FIELD(CCollisionMDT, polyCount, call.ram, r[4].uw[0]))) ? 1 : 0;
            if (r[3].ud[0] == 0)
                break;
            if (call.checkpoint(32, 0x1257ec))
                return;
        }
    L125898:
        call.close(0x20, saves);
    }
    DC_RESUMES(0x1256c0, 0x1257ec);

    // int CCollisionMDT::PickUpNearPoly(CCPoly *): all the model's polygons gathered.
    DC_FUNCTION(0x1258b0, "PickUpNearPoly__13CCollisionMDTFP6CCPoly", int, CCollisionMDT_PickUpNearPoly, (Pointer<CCollisionMDT> self, int a1))
    {
        int n = 0;
        Pointer<MdtHeader> mdtData(self->mdtData);
        int n2 = mdtData.address + mdtData->vertexOffset;
        int n3 = mdtData.address + mdtData->polygonOffset + 16;
        int i = n3 + 8;
        int i2 = 0;
        for (;;)
        {
            if (uint32_t(i2) >= *Pointer<uint32_t>(n3 + 4))
                return n;
            loopTurned();
            *Pointer<Quad>(a1) = *Pointer<Quad>(n2 + (*Pointer<uint32_t>(i) << 4));
            *Pointer<Quad>(a1 + 16) = *Pointer<Quad>(n2 + (*Pointer<uint32_t>(i + 4) << 4));
            *Pointer<Quad>(a1 + 32) = *Pointer<Quad>(n2 + (*Pointer<uint32_t>(i + 8) << 4));
            i += 20;
            int vu_normal2 = vu_normal(a1 + 48, a1, a1 + 16, a1 + 32);
            a1 += 80;
            n = vu_normal2 + 1;
            i2++;
        }
    }

    // CCollisionMDT::Intersection(float *, float *, float *): it calls vu_maxmin3, sceVu0OuterProduct,
    // sceVu0InnerProduct, IntersectionPoint_line_poly3, sceVu0CopyVector.
    DC_FUNCTION(0x125120, "Intersection__13CCollisionMDTFPfPfPf", int, CCollisionMDT_Intersection, (Pointer<CCollisionMDT> self, Pointer<FVector> a1, Pointer<FVector> a2, int a3))
    {
        Frame<0x130> frame;
        int n = 0;
        Pointer<MdtHeader> mdtData(self->mdtData);
        int n2 = mdtData.address + mdtData->vertexOffset;
        int n3 = mdtData.address + mdtData->polygonOffset + 16;
        int i = n3 + 8;
        int i2 = 0;
        Float f6 = 0;
        for (;;)
        {
            if (uint32_t(i2) >= *Pointer<uint32_t>(n3 + 4))
                return n;
            loopTurned();
            int n4 = frame + 0xa0;
            *Pointer<Quad>(n4) = *Pointer<Quad>(n2 + (*Pointer<uint32_t>(i) << 4));
            int n5 = frame + 0xb0;
            *Pointer<Quad>(n5) = *Pointer<Quad>(n2 + (*Pointer<uint32_t>(i + 4) << 4));
            int n6 = frame + 0xc0;
            *Pointer<Quad>(n6) = *Pointer<Quad>(n2 + (*Pointer<uint32_t>(i + 8) << 4));
            i += 20;
            vu_maxmin3(frame + 0x110, frame + 0x120, n4, n5, n6);
            Float x = asFloat(a1->x);
            Float x2 = asFloat(Pointer<FVector>(frame + 0x120)->x);
            if (x >= x2 || asFloat(a2->x) >= x2)
            {
                Float x3 = asFloat(Pointer<FVector>(frame + 0x110)->x);
                if (x <= x3 || asFloat(a2->x) <= x3)
                {
                    Float y = asFloat(a1->y);
                    if ((y >= asFloat(Member(FVector, y, frame + 0x124)) || asFloat(a2->y) >= x2) && (y <= asFloat(Member(FVector, y, frame + 0x114)) || asFloat(a2->y) <= x3))
                    {
                        Float z = asFloat(a1->z);
                        Float z2 = asFloat(Member(FVector, z, frame + 0x128));
                        if (z >= z2 || asFloat(a2->z) >= z2)
                        {
                            Float z3 = asFloat(Member(FVector, z, frame + 0x118));
                            if (z <= z3 || asFloat(a2->z) <= z3)
                            {
                                Float x4 = asFloat(Pointer<FVector>(frame + 0xa0)->x);
                                Pointer<FVector>(frame + 0xe0)->x = (asFloat(Pointer<FVector>(frame + 0xb0)->x) - x4).bits;
                                Float y2 = asFloat(Member(FVector, y, frame + 0xa4));
                                Member(FVector, y, frame + 0xe4) = (asFloat(Member(FVector, y, frame + 0xb4)) - y2).bits;
                                Float z4 = asFloat(Member(FVector, z, frame + 0xa8));
                                Member(FVector, z, frame + 0xe8) = (asFloat(Member(FVector, z, frame + 0xb8)) - z4).bits;
                                Member(FVector, w, frame + 0xec) = 0;
                                Pointer<FVector>(frame + 0xf0)->x = (asFloat(Pointer<FVector>(frame + 0xc0)->x) - x4).bits;
                                Member(FVector, y, frame + 0xf4) = (asFloat(Member(FVector, y, frame + 0xc4)) - y2).bits;
                                Member(FVector, z, frame + 0xf8) = (asFloat(Member(FVector, z, frame + 0xc8)) - z4).bits;
                                Member(FVector, w, frame + 0xfc) = 0;
                                sceVu0OuterProduct(frame + 0x100, frame + 0xe0, frame + 0xf0);
                                Member(FVector, w, frame + 0x10c) = 0;
                                Float sceVu0InnerProduct2 = sceVu0InnerProduct(frame + 0x100, frame + 0xa0);
                                Float sceVu0InnerProduct3 = sceVu0InnerProduct(frame + 0x100, a1.address);
                                Float sceVu0InnerProduct4 = sceVu0InnerProduct(frame + 0x100, a2.address);
                                Float f = sceVu0InnerProduct2 - sceVu0InnerProduct3;
                                if ((f <= 0.0f || sceVu0InnerProduct2 - sceVu0InnerProduct4 <= 0.0f) && (f >= 0.0f || sceVu0InnerProduct2 - sceVu0InnerProduct4 >= 0.0f) && IntersectionPoint_line_poly3(a1, a2, frame + 0xa0, frame + 0xb0, frame + 0xc0, frame + 0x100, frame + 0xd0))
                                {
                                    Float f2 = asFloat(Pointer<FVector>(frame + 0xd0)->x) - asFloat(a1->x);
                                    Float f3 = asFloat(Member(FVector, y, frame + 0xd4)) - asFloat(a1->y);
                                    Float f4 = asFloat(Member(FVector, z, frame + 0xd8)) - asFloat(a1->z);
                                    Float f5 = f2 * f2 + f3 * f3 + f4 * f4;
                                    if (!n)
                                    {
                                        f6 = f5;
                                        sceVu0CopyVector(a3, frame + 0xd0);
                                        n = 1;
                                    }
                                    else
                                    {
                                        if (f5 < f6)
                                        {
                                            f6 = f5;
                                            sceVu0CopyVector(a3, frame + 0xd0);
                                        }
                                        n = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            i2++;
        }
    }

    // CCollisionMDT::GetVertexAddress(int *): a leaf (no calls).
    DC_FUNCTION(0x1254f0, "GetVertexAddress__13CCollisionMDTFPi", int, CCollisionMDT_GetVertexAddress, (Pointer<CCollisionMDT> self, int a1))
    {
        Pointer<MdtHeader> mdtData(self->mdtData);
        if (!mdtData)
            return 0;
        *Pointer<uint32_t>(a1) = mdtData->vertexCount;
        if (int(*Pointer<uint32_t>(a1)) <= 0)
            return 0;
        Pointer<MdtHeader> mdtData2(self->mdtData);
        return mdtData2.address + mdtData2->vertexOffset;
    }
}
